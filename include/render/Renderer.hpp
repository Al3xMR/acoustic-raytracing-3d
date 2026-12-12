#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>
#include "scene/Reflection.hpp"
#include "scene/Room.hpp"
#include "scene/Triangle.hpp"

struct Vertex {
    float x, y, z;
    float r, g, b;
};

struct UiRect {
    float x, y, w, h;
    bool contains(float px, float py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

class Renderer {
public:
    Renderer(int width, int height, const char* title);
    ~Renderer();

    bool init();
    void bindSimulation(Room* roomPtr, int maxReflections);
    void rebuildRays(int faces);
    void run();

private:
    int width;
    int height;
    std::string baseTitle;
    GLFWwindow* window;

    Room* room;
    Reflection reflections;
    int maxReflections;
    int currentFaces;
    std::string inputBuffer;
    bool inputFocused;

    bool paused;
    float speedMultiplier;
    float traveledDistance;
    double lastFrameTime;

    UiRect panelBox;
    UiRect inputBox;
    UiRect btnMinus;
    UiRect btnPlus;
    UiRect btnApply;
    UiRect btnSpeedDown;
    UiRect btnSpeedUp;
    UiRect btnSpeedReset;
    UiRect btnPause;
    UiRect btnReset;

    GLuint shaderProgram;
    GLuint vao;
    GLuint vbo;

    float yaw;
    float pitch;
    float distance;
    bool dragging;
    double lastX;
    double lastY;

    void updateLayout();
    void applyInputBuffer();
    void adjustSpeed(float delta);
    std::string formatSpeedText() const;
    void renderScene3D();
    void renderHud2D();

    void appendSphereWireframe(std::vector<Vertex>& out, const Point& center, float radius, int rings, int sectors, float r, float g, float b);
    void pushQuad2D(std::vector<Vertex>& tris, float x, float y, float w, float h, float r, float g, float b);
    void pushRectOutline2D(std::vector<Vertex>& lines, float x, float y, float w, float h, float r, float g, float b);
    void pushText2D(std::vector<Vertex>& lines, float x, float y, float scale, const std::string& text, float r, float g, float b);

    GLuint compileShader(GLenum type, const char* source);
    GLuint createShaderProgram();
    void buildPerspective(float fovRad, float aspect, float nearPlane, float farPlane, float* out) const;
    void buildOrtho(float left, float right, float bottom, float top, float* out) const;
    void buildLookAt(const Point& eye, const Point& target, const Vector& up, float* out) const;
    void multiplyMat4(const float* a, const float* b, float* out) const;

    static void framebufferSizeCallback(GLFWwindow* win, int w, int h);
    static void mouseButtonCallback(GLFWwindow* win, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow* win, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* win, double xoffset, double yoffset);
    static void charCallback(GLFWwindow* win, unsigned int codepoint);
    static void keyCallback(GLFWwindow* win, int key, int scancode, int action, int mods);
};