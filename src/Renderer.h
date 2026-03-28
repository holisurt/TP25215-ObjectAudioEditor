#ifndef RENDERER_H
#define RENDERER_H

#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <string>
#include <vector>

class Renderer {
public:
    Renderer();
    ~Renderer();
    bool init(int width, int height, const char* title = "Object-Based Audio Editor");
    void pollEvents();
    void newFrame();
    void render();
    bool shouldClose() const;
    GLFWwindow* getWindow() const { return window; }
    // create a simple procedural icon texture (fallback when real images aren't loaded)
    GLuint createIconTexture(const std::string &key);
    // attempt to load an image file into a GL texture. Returns true on success.
    bool loadTextureFromFile(const std::string &path, GLuint &outTex);
    void deleteTexture(GLuint tex);
private:
    GLFWwindow* window = nullptr;
    std::vector<GLuint> textures;
};

#endif // RENDERER_H
