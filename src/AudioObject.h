#ifndef AUDIO_OBJECT_H
#define AUDIO_OBJECT_H

#include <string>
#include <AL/al.h>
#include <GL/gl.h>

struct AudioObject {
    std::string name;
    float x = 0.0f;
    float z = 0.0f;
    float volume = 1.0f;
    bool isActive = true;
    bool isMoving = false;
    float speed = 0.0f;
    float direction = 0.0f; // radians
    ALuint buffer = 0;
    ALuint source = 0;
    std::string filePath;
    std::string imagePath;
    bool reverb = false;
    GLuint texture = 0;
};

#endif // AUDIO_OBJECT_H
