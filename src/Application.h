#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>

class Renderer;
class AudioEngine;
class AudioManager;

class Application {
public:
    Application();
    ~Application();
    bool init();
    void run();
private:
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<AudioEngine> audio;
    std::unique_ptr<AudioManager> manager;
};

#endif // APPLICATION_H
