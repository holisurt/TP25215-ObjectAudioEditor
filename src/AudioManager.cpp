#include "AudioManager.h"
#include "AudioEngine.h"
#include "Renderer.h"
#include <AL/al.h>
#include <cmath>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include <cctype>

AudioManager::AudioManager(AudioEngine* engine, Renderer* renderer) : engine(engine), renderer(renderer) {}

AudioManager::~AudioManager() {
    for (auto &o : objects) {
        if (o.source) engine->deleteSource(o.source);
        if (o.buffer) engine->deleteBuffer(o.buffer);
    }
}

void AudioManager::update(float dt) {
    for (auto &o : objects) {
        if (o.isMoving) {
            o.x += o.speed * std::cos(o.direction) * dt;
            o.z += o.speed * std::sin(o.direction) * dt;
        }
        if (o.source) {
            alSource3f(o.source, AL_POSITION, o.x, 0.0f, o.z);
            float gain = o.isActive ? o.volume : 0.0f;
            alSourcef(o.source, AL_GAIN, gain);
        }
    }
}

void AudioManager::addObject(const AudioObject& obj) {
    objects.push_back(obj);
    AudioObject &o = objects.back();
    if (o.buffer && !o.source) {
        // create source, play immediately and loop by default for scene objects
        o.source = engine->createSource(o.buffer, true, true);
    }
}

const std::vector<AudioObject>& AudioManager::getObjects() const { return objects; }

std::vector<AudioObject>& AudioManager::getObjects() { return objects; }

void AudioManager::removeObject(size_t index) {
    if (index >= objects.size()) return;
    AudioObject &o = objects[index];
    if (o.source) engine->deleteSource(o.source);
    if (o.buffer) engine->deleteBuffer(o.buffer);
    if (o.texture && renderer) renderer->deleteTexture(o.texture);
    objects.erase(objects.begin() + index);
}

bool AudioManager::saveScene(const std::string &path) const {
    std::ofstream out(path);
    if (!out) return false;
    for (const auto &o : objects) {
        // write tab-separated fields
        out << o.name << '\t' << o.filePath << '\t' << o.imagePath << '\t'
            << o.x << '\t' << o.z << '\t' << o.volume << '\t'
            << (o.isActive ? 1 : 0) << '\t' << (o.isMoving ? 1 : 0) << '\t'
            << o.speed << '\t' << o.direction << '\t' << (o.reverb ? 1 : 0) << '\n';
    }
    return true;
}

bool AudioManager::loadScene(const std::string &path) {
    std::ifstream in(path);
    if (!in) return false;
    // clear existing
    for (auto &o : objects) {
        if (o.source) engine->deleteSource(o.source);
        if (o.buffer) engine->deleteBuffer(o.buffer);
    }
    objects.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        AudioObject o;
        std::string activeStr, movingStr, reverbStr;
        if (!std::getline(iss, o.name, '\t')) continue;
        if (!std::getline(iss, o.filePath, '\t')) continue;
        if (!std::getline(iss, o.imagePath, '\t')) continue;
        std::string tmp;
        if (!std::getline(iss, tmp, '\t')) continue; o.x = std::stof(tmp);
        if (!std::getline(iss, tmp, '\t')) continue; o.z = std::stof(tmp);
        if (!std::getline(iss, tmp, '\t')) continue; o.volume = std::stof(tmp);
        if (!std::getline(iss, activeStr, '\t')) continue; o.isActive = (activeStr == "1");
        if (!std::getline(iss, movingStr, '\t')) continue; o.isMoving = (movingStr == "1");
        if (!std::getline(iss, tmp, '\t')) continue; o.speed = std::stof(tmp);
        if (!std::getline(iss, tmp, '\t')) continue; o.direction = std::stof(tmp);
        if (!std::getline(iss, reverbStr, '\t')) o.reverb = false; else o.reverb = (reverbStr == "1");

        // try to load WAV
        if (!o.filePath.empty()) {
            ALuint buf = 0;
            if (engine->loadWavFile(o.filePath, buf)) {
                o.buffer = buf;
            }
        }
        objects.push_back(o);
        AudioObject &ref = objects.back();
        if (ref.buffer && !ref.source) ref.source = engine->createSource(ref.buffer, true, true);
    }
    return true;
}

std::vector<ObjectAsset> AudioManager::scanObjectLibrary(const std::string &dirPath) const {
    std::vector<ObjectAsset> assets;
    std::filesystem::path base(dirPath);
    if (!std::filesystem::exists(base) || !std::filesystem::is_directory(base)) return assets;
    for (auto &entry : std::filesystem::directory_iterator(base)) {
        if (!entry.is_directory()) continue;
        ObjectAsset a;
        a.folderPath = entry.path().string();
        a.name = entry.path().filename().string();
        for (auto &f : std::filesystem::directory_iterator(entry.path())) {
            if (!f.is_regular_file()) continue;
            std::string ext = f.path().extension().string();
            std::string lext;
            lext.reserve(ext.size());
            for (char c : ext) lext.push_back((char)std::tolower((unsigned char)c));
            if (lext == ".wav") a.wavPath = f.path().string();
            if (lext == ".jpg" || lext == ".jpeg" || lext == ".png" || lext == ".bmp" || lext == ".tga")
                a.imagePath = f.path().string();
        }
        assets.push_back(a);
    }
    return assets;
}

void AudioManager::addObjectFromFiles(const std::string &wavPath, const std::string &imagePath, const std::string &name, float x, float z) {
    AudioObject obj;
    if (!name.empty()) obj.name = name;
    else if (!wavPath.empty()) obj.name = std::filesystem::path(wavPath).filename().string();
    else obj.name = "Object";
    obj.filePath = wavPath;
    obj.imagePath = imagePath;
    obj.x = x;
    obj.z = z;
    obj.volume = 1.0f;
    obj.isMoving = false;
    obj.speed = 0.0f;
    obj.direction = 0.0f;
    // try load wav
    if (!wavPath.empty()) {
        ALuint buf = 0;
        if (engine->loadWavFile(wavPath, buf)) {
            obj.buffer = buf;
        }
    }
    // fallback to generated tone if no buffer
    if (!obj.buffer) {
        ALuint genBuf = 0;
        engine->generateSineBuffer(genBuf, 440.0f, 1.0f, 44100);
        obj.buffer = genBuf;
    }
    // texture
    if (renderer) {
        GLuint tex = 0;
        if (!imagePath.empty() && renderer->loadTextureFromFile(imagePath, tex)) {
            obj.texture = tex;
        } else {
            obj.texture = renderer->createIconTexture(obj.name);
        }
    }
    // create source
    if (obj.buffer) obj.source = engine->createSource(obj.buffer, true, true);
    objects.push_back(obj);
}
