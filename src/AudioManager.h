#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <vector>
#include "AudioObject.h"

#include <string>

class Renderer;

class AudioEngine;

class AudioManager {
public:
    AudioManager(AudioEngine* engine, Renderer* renderer);
    ~AudioManager();
    void update(float dt);
    void addObject(const AudioObject& obj);
    const std::vector<AudioObject>& getObjects() const;
    std::vector<AudioObject>& getObjects();
    void removeObject(size_t index);
private:
    AudioEngine* engine;
    Renderer* renderer = nullptr;
    std::vector<AudioObject> objects;
public:
    bool saveScene(const std::string &path) const;
    bool loadScene(const std::string &path);
};

#endif // AUDIO_MANAGER_H
