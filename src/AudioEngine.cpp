#include "AudioEngine.h"
#include <vector>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>

AudioEngine::AudioEngine() : device(nullptr), context(nullptr) {}
AudioEngine::~AudioEngine() { shutdown(); }

bool AudioEngine::init() {
    device = alcOpenDevice(nullptr);
    if (!device) {
        std::cerr << "Warning: Failed to open OpenAL device\n";
        return false;
    }
    context = alcCreateContext(device, nullptr);
    if (!context) {
        std::cerr << "Warning: Failed to create OpenAL context\n";
        alcCloseDevice(device);
        device = nullptr;
        return false;
    }
    alcMakeContextCurrent(context);
    return true;
}

void AudioEngine::shutdown() {
    if (context) {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(context);
        context = nullptr;
    }
    if (device) {
        alcCloseDevice(device);
        device = nullptr;
    }
}

bool AudioEngine::generateSineBuffer(ALuint &outBuffer, float freq, float duration, int sampleRate) {
    const int channels = 1;
    const int frames = static_cast<int>(duration * sampleRate);
    if (frames <= 0) return false;
    std::vector<int16_t> samples(frames * channels);
    const double twoPiF = 2.0 * 3.14159265358979323846 * freq;
    for (int i = 0; i < frames; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        double v = sin(twoPiF * t);
        samples[i] = static_cast<int16_t>(v * 32767.0 * 0.25);
    }
    ALenum format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    alGenBuffers(1, &outBuffer);
    alBufferData(outBuffer, format, samples.data(), static_cast<ALsizei>(samples.size() * sizeof(int16_t)), sampleRate);
    return (alGetError() == AL_NO_ERROR);
}

ALuint AudioEngine::createSource(ALuint buffer, bool playImmediate, bool loop) {
    ALuint source = 0;
    alGenSources(1, &source);
    alSourcei(source, AL_BUFFER, buffer);
    alSourcef(source, AL_GAIN, 1.0f);
    alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
    alSourcei(source, AL_LOOPING, loop ? AL_TRUE : AL_FALSE);
    if (playImmediate) alSourcePlay(source);
    return source;
}

bool AudioEngine::loadWavFile(const std::string &filename, ALuint &outBuffer) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return false;
    char riff[4]; in.read(riff, 4);
    if (std::strncmp(riff, "RIFF", 4) != 0) return false;
    uint32_t chunkSize; in.read(reinterpret_cast<char*>(&chunkSize), 4);
    char wave[4]; in.read(wave, 4);
    if (std::strncmp(wave, "WAVE", 4) != 0) return false;

    uint16_t audioFormat = 0;
    uint16_t numChannels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    uint32_t dataSize = 0;
    std::streampos dataPos = 0;

    while (in.good()) {
        char chunkId[4]; in.read(chunkId, 4);
        if (!in) break;
        uint32_t csize = 0; in.read(reinterpret_cast<char*>(&csize), 4);
        if (std::strncmp(chunkId, "fmt ", 4) == 0) {
            in.read(reinterpret_cast<char*>(&audioFormat), 2);
            in.read(reinterpret_cast<char*>(&numChannels), 2);
            in.read(reinterpret_cast<char*>(&sampleRate), 4);
            uint32_t byteRate = 0; in.read(reinterpret_cast<char*>(&byteRate), 4);
            uint16_t blockAlign = 0; in.read(reinterpret_cast<char*>(&blockAlign), 2);
            in.read(reinterpret_cast<char*>(&bitsPerSample), 2);
            if (csize > 16) in.seekg(csize - 16, std::ios::cur);
        } else if (std::strncmp(chunkId, "data", 4) == 0) {
            dataSize = csize;
            dataPos = in.tellg();
            break;
        } else {
            in.seekg(csize, std::ios::cur);
        }
    }

    if (dataSize == 0 || audioFormat != 1) return false;
    in.seekg(dataPos);
    std::vector<char> data(dataSize);
    in.read(data.data(), dataSize);

    ALenum format = 0;
    if (bitsPerSample == 8) {
        if (numChannels == 1) format = AL_FORMAT_MONO8;
        else if (numChannels == 2) format = AL_FORMAT_STEREO8;
        else return false;
    } else if (bitsPerSample == 16) {
        if (numChannels == 1) format = AL_FORMAT_MONO16;
        else if (numChannels == 2) format = AL_FORMAT_STEREO16;
        else return false;
    } else return false;

    alGenBuffers(1, &outBuffer);
    alBufferData(outBuffer, format, data.data(), static_cast<ALsizei>(data.size()), sampleRate);
    return (alGetError() == AL_NO_ERROR);
}

void AudioEngine::deleteSource(ALuint source) {
    if (source) {
        alSourceStop(source);
        alDeleteSources(1, &source);
    }
}

void AudioEngine::deleteBuffer(ALuint buffer) {
    if (buffer) {
        alDeleteBuffers(1, &buffer);
    }
}

void AudioEngine::stopSource(ALuint source) {
    if (source) alSourceStop(source);
}

void AudioEngine::pauseSource(ALuint source) {
    if (source) alSourcePause(source);
}

void AudioEngine::playSource(ALuint source) {
    if (source) alSourcePlay(source);
}

int AudioEngine::getSourceState(ALuint source) {
    if (!source) return 0;
    ALint state;
    alGetSourcei(source, AL_SOURCE_STATE, &state);
    return static_cast<int>(state);
}

bool AudioEngine::isInitialized() const {
    return device != nullptr && context != nullptr;
}
