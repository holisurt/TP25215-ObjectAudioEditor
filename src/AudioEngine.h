#ifndef AUDIO_ENGINE_H
#define AUDIO_ENGINE_H

#include <AL/al.h>
#include <AL/alc.h>
#include <string>

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    bool init();
    void shutdown();
    bool generateSineBuffer(ALuint &outBuffer, float freq, float duration, int sampleRate);
    bool loadWavFile(const std::string &filename, ALuint &outBuffer);
    ALuint createSource(ALuint buffer, bool playImmediate = true, bool loop = false);
    void deleteSource(ALuint source);
    void deleteBuffer(ALuint buffer);
    void stopSource(ALuint source);
    void pauseSource(ALuint source);
    void playSource(ALuint source);
    int getSourceState(ALuint source);
    bool isInitialized() const;
private:
    ALCdevice* device = nullptr;
    ALCcontext* context = nullptr;
};

#endif // AUDIO_ENGINE_H
