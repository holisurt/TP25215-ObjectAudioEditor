#include "Renderer.h"
#include <iostream>
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl2.h"
#include <GL/gl.h>
#include <cstring>
#include <functional>

Renderer::Renderer() : window(nullptr) {}

Renderer::~Renderer() {
    // delete GL textures we created (ensure context still current)
    if (!textures.empty()) {
        glDeleteTextures(static_cast<GLsizei>(textures.size()), textures.data());
        textures.clear();
    }
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}

bool Renderer::init(int width, int height, const char* title) {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }
    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();

    return true;
}

void Renderer::pollEvents() {
    glfwPollEvents();
}

void Renderer::newFrame() {
    ImGui_ImplOpenGL2_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Renderer::render() {
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}

bool Renderer::shouldClose() const {
    return window ? glfwWindowShouldClose(window) : true;
}

GLuint Renderer::createIconTexture(const std::string &key) {
    const int size = 32;
    std::vector<unsigned char> pixels(size * size * 4);
    // derive a color from the key
    std::hash<std::string> hasher;
    size_t h = hasher(key);
    unsigned char r = static_cast<unsigned char>((h & 0xFF0000) >> 16);
    unsigned char g = static_cast<unsigned char>((h & 0x00FF00) >> 8);
    unsigned char b = static_cast<unsigned char>((h & 0x0000FF));
    // brighten
    r = static_cast<unsigned char>((r + 128) / 2);
    g = static_cast<unsigned char>((g + 128) / 2);
    b = static_cast<unsigned char>((b + 128) / 2);

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            int idx = (y * size + x) * 4;
            // border
            if (x == 0 || y == 0 || x == size - 1 || y == size - 1) {
                pixels[idx + 0] = static_cast<unsigned char>(r * 0.6);
                pixels[idx + 1] = static_cast<unsigned char>(g * 0.6);
                pixels[idx + 2] = static_cast<unsigned char>(b * 0.6);
                pixels[idx + 3] = 255;
            } else {
                pixels[idx + 0] = r;
                pixels[idx + 1] = g;
                pixels[idx + 2] = b;
                pixels[idx + 3] = 255;
            }
        }
    }

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glBindTexture(GL_TEXTURE_2D, 0);

    textures.push_back(tex);
    return tex;
}

void Renderer::deleteTexture(GLuint tex) {
    if (!tex) return;
    auto it = std::find(textures.begin(), textures.end(), tex);
    if (it != textures.end()) {
        glDeleteTextures(1, &tex);
        textures.erase(it);
    }
}

bool Renderer::loadTextureFromFile(const std::string &path, GLuint &outTex) {
    // Image loading not implemented in this environment yet.
    // Return false so callers will fallback to procedural icons.
    (void)path;
    outTex = 0;
    return false;
}
