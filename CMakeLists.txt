cmake_minimum_required(VERSION 3.16)
project(TP25215_ObjectAudioEditor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(OpenAL REQUIRED)

include(FetchContent)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.3.8
)

FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.89.8
)

FetchContent_MakeAvailable(glfw imgui)

set(IMGUI_DIR ${imgui_SOURCE_DIR})

file(GLOB IMGUI_SRC
  ${IMGUI_DIR}/*.cpp
  ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl2.cpp
)

add_library(imgui STATIC ${IMGUI_SRC})
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)


file(GLOB_RECURSE PROJECT_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
add_executable(ObjectAudioEditor ${PROJECT_SRC})
target_include_directories(ObjectAudioEditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(ObjectAudioEditor PRIVATE imgui glfw OpenGL::GL OpenAL::OpenAL)

option(BUILD_EXAMPLES "Build example executables" ON)
