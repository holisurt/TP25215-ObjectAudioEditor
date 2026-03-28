#include "Application.h"
#include "Renderer.h"
#include "AudioEngine.h"
#include "AudioManager.h"

#include "imgui.h"
#include <AL/al.h>
#include <memory>
#include <chrono>
#include <iostream>
#include <fstream>
#include <random>
#include <filesystem>
#include <string>
#include <cmath>

Application::Application() = default;
Application::~Application() = default;

bool Application::init() {
    renderer = std::make_unique<Renderer>();
    if (!renderer->init(1280, 720, "Object-Based Audio Editor")) {
        return false;
    }
    audio = std::make_unique<AudioEngine>();
    audio->init();
    manager = std::make_unique<AudioManager>(audio.get(), renderer.get());
    return true;
}

void Application::run() {
    using clock = std::chrono::high_resolution_clock;
    auto last = clock::now();

    float testFreq = 440.0f;
    float testDuration = 2.0f;
    int testSampleRate = 44100;
    ALuint testBuffer = 0;
    ALuint testSource = 0;
    bool sourceCreated = false;
    static bool showAddWindow = false;
    static char wavPath[1024] = "";
    static char imgPath[1024] = "";
    static bool showSaveWindow = false;
    static bool showLoadWindow = false;
    static char scenePath[1024] = "scene.txt";
    static std::mt19937 rng((unsigned)std::chrono::system_clock::now().time_since_epoch().count());
    int selectedIndex = -1;
    int dragIndex = -1;
    ImVec2 dragOffset(0.0f, 0.0f);

    while (!renderer->shouldClose()) {
        renderer->pollEvents();
        renderer->newFrame();

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Add Audio")) {
                    showAddWindow = true;
                }
                if (ImGui::MenuItem("Save Scene")) {
                    showSaveWindow = true;
                }
                if (ImGui::MenuItem("Load Scene")) {
                    showLoadWindow = true;
                }
                if (ImGui::MenuItem("Spawn Demo")) {
                    // spawn a quick demo of 3 objects with sine tones
                    for (int i = 0; i < 3; ++i) {
                        AudioObject obj;
                        obj.name = "Demo" + std::to_string(i+1);
                        float angle = i * 2.0f * 3.14159265358979323846f / 3.0f;
                        obj.x = std::cos(angle) * 3.0f;
                        obj.z = std::sin(angle) * 3.0f;
                        obj.volume = 0.8f;
                        obj.isMoving = false;
                        float freq = 220.0f * (i+1);
                        ALuint buf = 0;
                        audio->generateSineBuffer(buf, freq, 2.0f, 44100);
                        obj.buffer = buf;
                        obj.texture = renderer->createIconTexture(obj.name);
                        manager->addObject(obj);
                    }
                }
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Scene canvas: top-down view
        ImGui::Begin("Scene");
        ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
        ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
        if (canvas_sz.x < 50 || canvas_sz.y < 50) {
            ImGui::Text("Scene area too small");
            ImGui::End();
        } else {
            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            ImU32 bg_col = IM_COL32(30, 34, 40, 255);
            draw_list->AddRectFilled(canvas_p0, ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y), bg_col);

            ImGui::InvisibleButton("scene_canvas", canvas_sz, ImGuiButtonFlags_MouseButtonLeft);
            ImVec2 mousePosInCanvas = ImGui::GetIO().MousePos;
            ImVec2 origin(canvas_p0.x + canvas_sz.x * 0.5f, canvas_p0.y + canvas_sz.y * 0.5f);
            const float worldToPixel = 40.0f;
            const float listenerRadius = 8.0f;
            const float hearingWorld = 8.0f;

            // draw listener
            draw_list->AddCircleFilled(origin, listenerRadius, IM_COL32(200, 200, 80, 255));
            draw_list->AddCircle(origin, hearingWorld * worldToPixel, IM_COL32(255, 255, 255, 64), 64, 2.0f);

            auto &objs = manager->getObjects();
            int hovered = -1;
                for (int i = 0; i < (int)objs.size(); ++i) {
                auto &o = objs[i];
                ImVec2 pos(origin.x + o.x * worldToPixel, origin.y - o.z * worldToPixel);
                float r = 10.0f;
                    ImU32 col = (selectedIndex == i) ? IM_COL32(255, 200, 60, 255) : (o.isActive ? IM_COL32(100, 200, 250, 255) : IM_COL32(120, 120, 120, 255));
                    if (o.texture) {
                        ImVec2 a(pos.x - r, pos.y - r);
                        ImVec2 b(pos.x + r, pos.y + r);
                        draw_list->AddImage((void*)(intptr_t)o.texture, a, b);
                    } else {
                        draw_list->AddCircleFilled(pos, r, col);
                    }
                    draw_list->AddText(ImVec2(pos.x + 12, pos.y - 6), IM_COL32(255, 255, 255, 200), o.name.c_str());
                float dx = mousePosInCanvas.x - pos.x;
                float dy = mousePosInCanvas.y - pos.y;
                if (dx * dx + dy * dy <= r * r) hovered = i;
            }

            // click / drag logic
            if (!ImGui::IsAnyItemActive()) {
                if (ImGui::IsMouseClicked(0)) {
                    if (hovered >= 0) {
                        selectedIndex = hovered;
                        dragIndex = hovered;
                        ImVec2 pos(origin.x + objs[dragIndex].x * worldToPixel, origin.y - objs[dragIndex].z * worldToPixel);
                        dragOffset = ImVec2(pos.x - mousePosInCanvas.x, pos.y - mousePosInCanvas.y);
                    } else {
                        selectedIndex = -1;
                    }
                }
            }

            if (dragIndex >= 0 && ImGui::IsMouseDown(0)) {
                ImVec2 p = ImGui::GetIO().MousePos;
                float newX = (p.x + dragOffset.x - origin.x) / worldToPixel;
                float newZ = (origin.y - (p.y + dragOffset.y)) / worldToPixel;
                objs[dragIndex].x = newX;
                objs[dragIndex].z = newZ;
                if (objs[dragIndex].source) alSource3f(objs[dragIndex].source, AL_POSITION, newX, 0.0f, newZ);
            } else if (dragIndex >= 0 && ImGui::IsMouseReleased(0)) {
                dragIndex = -1;
            }

            if (hovered >= 0) ImGui::SetTooltip("%s", objs[hovered].name.c_str());

            ImGui::End();

            // Properties panel
            ImGui::Begin("Properties");
            if (selectedIndex >= 0 && selectedIndex < (int)objs.size()) {
                AudioObject &sel = objs[selectedIndex];
                ImGui::Text("%s", sel.name.c_str());
                ImGui::SliderFloat("Volume", &sel.volume, 0.0f, 2.0f);
                ImGui::Checkbox("Active (unmute)", &sel.isActive);
                ImGui::Checkbox("Reverb", &sel.reverb);
                ImGui::Checkbox("Moving", &sel.isMoving);
                ImGui::SliderFloat("Speed", &sel.speed, 0.0f, 10.0f);
                ImGui::SliderFloat("Direction", &sel.direction, 0.0f, 2.0f * 3.14159265358979323846f);
                if (ImGui::Button("Remove")) {
                    manager->removeObject((size_t)selectedIndex);
                    selectedIndex = -1;
                }
            } else {
                ImGui::Text("No object selected");
            }
            ImGui::End();
        }

        if (showAddWindow) {
            ImGui::Begin("Add Audio", &showAddWindow, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::InputText("WAV Path", wavPath, sizeof(wavPath));
            ImGui::InputText("Image Path (optional)", imgPath, sizeof(imgPath));
            if (ImGui::Button("Load & Spawn")) {
                if (audio->isInitialized()) {
                    ALuint buf = 0;
                    std::string wavStr(wavPath);
                    if (!wavStr.empty() && audio->loadWavFile(wavStr, buf)) {
                        AudioObject obj;
                        obj.name = std::filesystem::path(wavStr).filename().string();
                        obj.filePath = wavStr;
                        obj.imagePath = std::string(imgPath);
                        std::uniform_real_distribution<float> dist(-8.0f, 8.0f);
                        obj.x = dist(rng);
                        obj.z = dist(rng);
                        obj.volume = 1.0f;
                        obj.buffer = buf;
                        // try to load user-provided image as texture, fallback to procedural icon
                        GLuint tex = 0;
                        std::string imgStr(imgPath);
                        if (!imgStr.empty() && renderer->loadTextureFromFile(imgStr, tex)) {
                            obj.texture = tex;
                        } else {
                            obj.texture = renderer->createIconTexture(obj.name);
                        }
                        obj.isMoving = false;
                        manager->addObject(obj);
                        wavPath[0] = '\0'; imgPath[0] = '\0';
                        showAddWindow = false;
                    } else {
                        // failed to load
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) { showAddWindow = false; }
            ImGui::End();
        }

        // Object Library: scan `objects/` subfolders and allow spawning
        ImGui::Begin("Object Library");
        static char objectsDirBuf[1024] = "objects";
        ImGui::InputText("Objects Dir", objectsDirBuf, sizeof(objectsDirBuf));
        ImGui::SameLine();
        if (ImGui::Button("Refresh")) { /* will refresh on next frame */ }
        auto assets = manager->scanObjectLibrary(std::string(objectsDirBuf));
        if (assets.empty()) {
            ImGui::Text("No objects found in '%s'", objectsDirBuf);
            if (ImGui::Button("Create demo folder")) {
                std::filesystem::path od(objectsDirBuf);
                od /= "demo";
                std::error_code ec;
                std::filesystem::create_directories(od, ec);
                if (!ec) {
                    std::ofstream readme((od / "README.txt").string());
                    if (readme) {
                        readme << "Place a WAV file and an image (jpg/png) in this folder.\n";
                        readme.close();
                    }
                }
            }
        } else {
            for (const auto &asset : assets) {
                ImGui::Text("%s", asset.name.c_str());
                ImGui::SameLine();
                std::string btnId = std::string("Spawn##") + asset.name;
                if (ImGui::Button(btnId.c_str())) {
                    manager->addObjectFromFiles(asset.wavPath, asset.imagePath, asset.name);
                }
                ImGui::Separator();
            }
        }
        ImGui::End();

        if (showSaveWindow) {
            ImGui::Begin("Save Scene", &showSaveWindow, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::InputText("Path", scenePath, sizeof(scenePath));
            if (ImGui::Button("Save")) {
                if (manager->saveScene(std::string(scenePath))) {
                    showSaveWindow = false;
                }
            }
            ImGui::SameLine(); if (ImGui::Button("Cancel")) showSaveWindow = false;
            ImGui::End();
        }

        if (showLoadWindow) {
            ImGui::Begin("Load Scene", &showLoadWindow, ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::InputText("Path", scenePath, sizeof(scenePath));
            if (ImGui::Button("Load")) {
                if (manager->loadScene(std::string(scenePath))) {
                    showLoadWindow = false;
                }
            }
            ImGui::SameLine(); if (ImGui::Button("Cancel")) showLoadWindow = false;
            ImGui::End();
        }

        ImGui::Begin("Audio Test");
        if (audio->isInitialized()) {
            ImGui::Text("OpenAL: OK");
            ImGui::SliderFloat("Frequency", &testFreq, 50.0f, 2000.0f);
            ImGui::SliderFloat("Duration", &testDuration, 0.1f, 10.0f);
            if (!sourceCreated) {
                if (ImGui::Button("Generate & Play Tone")) {
                    if (testBuffer) { audio->deleteBuffer(testBuffer); testBuffer = 0; }
                    if (testSource) { audio->deleteSource(testSource); testSource = 0; sourceCreated = false; }
                    if (audio->generateSineBuffer(testBuffer, testFreq, testDuration, testSampleRate)) {
                        testSource = audio->createSource(testBuffer, true, false);
                        sourceCreated = true;
                    } else {
                        ImGui::Text("Failed to create buffer");
                    }
                }
            } else {
                if (ImGui::Button("Stop")) {
                    audio->stopSource(testSource);
                    audio->deleteSource(testSource);
                    testSource = 0;
                    if (testBuffer) { audio->deleteBuffer(testBuffer); testBuffer = 0; }
                    sourceCreated = false;
                }
                int state = audio->getSourceState(testSource);
                const char* st = (state == AL_PLAYING) ? "Playing" : (state == AL_PAUSED ? "Paused" : "Stopped");
                ImGui::Text("State: %s", st);
            }
        } else {
            ImGui::Text("OpenAL: Not available");
        }
        ImGui::End();

        // update audio objects
        auto now = clock::now();
        std::chrono::duration<float> diff = now - last;
        last = now;
        float dt = diff.count();
        manager->update(dt);

        renderer->render();
    }

    if (testSource) { audio->stopSource(testSource); audio->deleteSource(testSource); testSource = 0; }
    if (testBuffer) { audio->deleteBuffer(testBuffer); testBuffer = 0; }
}
