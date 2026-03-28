#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <vector>
#include "AudioObject.h"

#include <string>
#include <filesystem>

class Renderer;

class AudioEngine;

struct ObjectAsset {
    std::string name;
    std::string folderPath;
    std::string wavPath;
    std::string imagePath;
};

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
    // scan an `objects/` directory for available object asset folders
    std::vector<ObjectAsset> scanObjectLibrary(const std::string &dirPath) const;
    // add object by specifying wav/image files (name optional)
    void addObjectFromFiles(const std::string &wavPath, const std::string &imagePath, const std::string &name = "", float x = 0.0f, float z = 0.0f);
    bool saveScene(const std::string &path) const;
    bool loadScene(const std::string &path);
};

#endif // AUDIO_MANAGER_H
