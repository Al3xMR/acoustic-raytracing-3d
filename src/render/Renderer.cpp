#include "render/Renderer.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <iostream>

static const char* kVertexShaderSrc = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 uMVP;
out vec3 vColor;

void main() {
    gl_Position = uMVP * vec4(aPos, 1.0);
    gl_PointSize = 7.0;
    vColor = aColor;
}
)";

static const char* kFragmentShaderSrc = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

static void appendGlyphSegments(char ch, std::vector<float>& segs) {
    auto add = [&](float x1, float y1, float x2, float y2) {
        segs.push_back(x1); segs.push_back(y1);
        segs.push_back(x2); segs.push_back(y2);
    };

    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    switch (ch) {
        case '0': add(0,0,1,0); add(1,0,1,1); add(1,1,0,1); add(0,1,0,0); add(0,1,1,0); break;
        case '1': add(0.5f,0,0.5f,1); add(0.2f,0.2f,0.5f,0); break;
        case '2': add(0,0,1,0); add(1,0,1,0.5f); add(1,0.5f,0,0.5f); add(0,0.5f,0,1); add(0,1,1,1); break;
        case '3': add(0,0,1,0); add(1,0,1,1); add(0,0.5f,1,0.5f); add(0,1,1,1); break;
        case '4': add(0,0,0,0.5f); add(0,0.5f,1,0.5f); add(1,0,1,1); break;
        case '5': add(1,0,0,0); add(0,0,0,0.5f); add(0,0.5f,1,0.5f); add(1,0.5f,1,1); add(1,1,0,1); break;
        case '6': add(1,0,0,0); add(0,0,0,1); add(0,1,1,1); add(1,1,1,0.5f); add(1,0.5f,0,0.5f); break;
        case '7': add(0,0,1,0); add(1,0,0.4f,1); break;
        case '8': add(0,0,1,0); add(1,0,1,1); add(1,1,0,1); add(0,1,0,0); add(0,0.5f,1,0.5f); break;
        case '9': add(1,0.5f,0,0.5f); add(0,0.5f,0,0); add(0,0,1,0); add(1,0,1,1); add(1,1,0,1); break;
        case 'A': add(0,1,0,0.2f); add(0,0.2f,0.5f,0); add(0.5f,0,1,0.2f); add(1,0.2f,1,1); add(0,0.55f,1,0.55f); break;
        case 'B': add(0,0,0,1); add(0,0,0.8f,0); add(0.8f,0,1,0.25f); add(1,0.25f,0.8f,0.5f); add(0,0.5f,0.8f,0.5f); add(0.8f,0.5f,1,0.75f); add(1,0.75f,0.8f,1); add(0.8f,1,0,1); break;
        case 'C': add(1,0,0,0); add(0,0,0,1); add(0,1,1,1); break;
        case 'D': add(0,0,0,1); add(0,0,0.7f,0); add(0.7f,0,1,0.3f); add(1,0.3f,1,0.7f); add(1,0.7f,0.7f,1); add(0.7f,1,0,1); break;
        case 'E': add(1,0,0,0); add(0,0,0,1); add(0,1,1,1); add(0,0.5f,0.8f,0.5f); break;
        case 'F': add(1,0,0,0); add(0,0,0,1); add(0,0.5f,0.8f,0.5f); break;
        case 'G': add(1,0,0,0); add(0,0,0,1); add(0,1,1,1); add(1,1,1,0.5f); add(1,0.5f,0.5f,0.5f); break;
        case 'H': add(0,0,0,1); add(1,0,1,1); add(0,0.5f,1,0.5f); break;
        case 'I': add(0.2f,0,0.8f,0); add(0.5f,0,0.5f,1); add(0.2f,1,0.8f,1); break;
        case 'L': add(0,0,0,1); add(0,1,1,1); break;
        case 'M': add(0,1,0,0); add(0,0,0.5f,0.5f); add(0.5f,0.5f,1,0); add(1,0,1,1); break;
        case 'N': add(0,1,0,0); add(0,0,1,1); add(1,1,1,0); break;
        case 'O': add(0,0,1,0); add(1,0,1,1); add(1,1,0,1); add(0,1,0,0); break;
        case 'P': add(0,1,0,0); add(0,0,1,0); add(1,0,1,0.5f); add(1,0.5f,0,0.5f); break;
        case 'R': add(0,1,0,0); add(0,0,1,0); add(1,0,1,0.5f); add(1,0.5f,0,0.5f); add(0.4f,0.5f,1,1); break;
        case 'S': add(1,0,0,0); add(0,0,0,0.5f); add(0,0.5f,1,0.5f); add(1,0.5f,1,1); add(1,1,0,1); break;
        case 'T': add(0,0,1,0); add(0.5f,0,0.5f,1); break;
        case 'U': add(0,0,0,1); add(0,1,1,1); add(1,1,1,0); break;
        case 'V': add(0,0,0.5f,1); add(0.5f,1,1,0); break;
        case 'X': add(0,0,1,1); add(1,0,0,1); break;
        case 'Y': add(0,0,0.5f,0.5f); add(1,0,0.5f,0.5f); add(0.5f,0.5f,0.5f,1); break;
        case ':': add(0.5f,0.25f,0.5f,0.35f); add(0.5f,0.65f,0.5f,0.75f); break;
        case '.': add(0.45f,0.9f,0.55f,1.0f); break;
        case ',': add(0.5f,0.85f,0.35f,1.05f); break;
        case '-': add(0.15f,0.5f,0.85f,0.5f); break;
        case '+': add(0.15f,0.5f,0.85f,0.5f); add(0.5f,0.15f,0.5f,0.85f); break;
        case '(': add(0.7f,0,0.3f,0.3f); add(0.3f,0.3f,0.3f,0.7f); add(0.3f,0.7f,0.7f,1); break;
        case ')': add(0.3f,0,0.7f,0.3f); add(0.7f,0.3f,0.7f,0.7f); add(0.7f,0.7f,0.3f,1); break;
        case '/': add(0.9f,0,0.1f,1); break;
        case '_': add(0,1,1,1); break;
        default: break;
    }
}

Renderer::Renderer(int width, int height, const char* title)
    : width(width),
      height(height),
      baseTitle(title),
      window(nullptr),
      room(nullptr),
      reflections(),
      maxReflections(5),
      currentFaces(20),
      inputBuffer("20"),
      inputFocused(true),
      paused(false),
      speedMultiplier(1.0f),
      traveledDistance(0.0f),
      lastFrameTime(0.0),
      shaderProgram(0),
      vao(0),
      vbo(0),
      yaw(0.65f),
      pitch(0.42f),
      distance(8.5f),
      dragging(false),
      lastX(0.0),
      lastY(0.0) {
    updateLayout();
}

Renderer::~Renderer() {
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (vao != 0) glDeleteVertexArrays(1, &vao);
    if (shaderProgram != 0) glDeleteProgram(shaderProgram);
    if (window != nullptr) glfwDestroyWindow(window);
    glfwTerminate();
}

void Renderer::updateLayout() {
    panelBox      = {16.0f, 16.0f, 290.0f, 305.0f};
    btnMinus      = {30.0f, 82.0f, 34.0f, 32.0f};
    inputBox      = {70.0f, 82.0f, 94.0f, 32.0f};
    btnPlus       = {170.0f, 82.0f, 34.0f, 32.0f};
    btnApply      = {212.0f, 82.0f, 80.0f, 32.0f};

    btnSpeedDown  = {30.0f, 152.0f, 34.0f, 32.0f};
    btnSpeedUp    = {170.0f, 152.0f, 34.0f, 32.0f};
    btnSpeedReset = {212.0f, 152.0f, 80.0f, 32.0f};

    btnPause      = {30.0f, 198.0f, 128.0f, 32.0f};
    btnReset      = {166.0f, 198.0f, 126.0f, 32.0f};
}

bool Renderer::init() {
    if (!glfwInit()) {
        std::cerr << "Error al inicializar GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, baseTitle.c_str(), nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Error al crear ventana GLFW\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetCharCallback(window, charCallback);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Error al inicializar GLAD\n";
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE);

    shaderProgram = createShaderProgram();
    if (shaderProgram == 0) {
        return false;
    }

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    lastFrameTime = glfwGetTime();

    return true;
}

void Renderer::bindSimulation(Room* roomPtr, int maxRefl) {
    room = roomPtr;
    maxReflections = maxRefl;
    rebuildRays(currentFaces);
}

void Renderer::rebuildRays(int faces) {
    if (room == nullptr) return;
    if (faces < 12) faces = 12;

    currentFaces = faces;
    inputBuffer = std::to_string(currentFaces);
    room->s.generateSphericalFaces(currentFaces);
    reflections = room->rayTracing(maxReflections);
    traveledDistance = 0.0f;
}

void Renderer::applyInputBuffer() {
    if (inputBuffer.empty()) {
        rebuildRays(12);
        return;
    }
    int requested = std::stoi(inputBuffer);
    rebuildRays(requested);
}

void Renderer::adjustSpeed(float delta) {
    speedMultiplier += delta;
    if (speedMultiplier < 0.1f) speedMultiplier = 0.1f;
    if (speedMultiplier > 10.0f) speedMultiplier = 10.0f;
}

std::string Renderer::formatSpeedText() const {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.1fX", speedMultiplier);
    return std::string(buf);
}

void Renderer::appendSphereWireframe(std::vector<Vertex>& out, const Point& center, float radius, int rings, int sectors, float r, float g, float b) {
    const float pi = 3.14159265359f;
    for (int i = 0; i < rings; i++) {
        float lat0 = pi * (-0.5f + static_cast<float>(i) / rings);
        float lat1 = pi * (-0.5f + static_cast<float>(i + 1) / rings);
        for (int j = 0; j < sectors; j++) {
            float lon0 = 2.0f * pi * static_cast<float>(j) / sectors;
            float lon1 = 2.0f * pi * static_cast<float>(j + 1) / sectors;

            Point p00(center.x + radius * std::cos(lat0) * std::cos(lon0), center.y + radius * std::sin(lat0), center.z + radius * std::cos(lat0) * std::sin(lon0));
            Point p10(center.x + radius * std::cos(lat1) * std::cos(lon0), center.y + radius * std::sin(lat1), center.z + radius * std::cos(lat1) * std::sin(lon0));
            Point p01(center.x + radius * std::cos(lat0) * std::cos(lon1), center.y + radius * std::sin(lat0), center.z + radius * std::cos(lat0) * std::sin(lon1));

            out.push_back({static_cast<float>(p00.x), static_cast<float>(p00.y), static_cast<float>(p00.z), r, g, b});
            out.push_back({static_cast<float>(p10.x), static_cast<float>(p10.y), static_cast<float>(p10.z), r, g, b});
            out.push_back({static_cast<float>(p00.x), static_cast<float>(p00.y), static_cast<float>(p00.z), r, g, b});
            out.push_back({static_cast<float>(p01.x), static_cast<float>(p01.y), static_cast<float>(p01.z), r, g, b});
        }
    }
}

void Renderer::renderScene3D() {
    if (room == nullptr) return;

    glEnable(GL_DEPTH_TEST);

    std::vector<Vertex> lines;
    std::vector<Vertex> heads;

    for (int P = 0; P < room->NP; P++) {
        const Plane& plane = room->p[P];
        if (plane.NT > 0 && plane.t != nullptr) {
            for (int T = 0; T < plane.NT; T++) {
                const Triangle& tri = plane.t[T];
                lines.push_back({static_cast<float>(tri.p0.x), static_cast<float>(tri.p0.y), static_cast<float>(tri.p0.z), 0.24f, 0.28f, 0.35f});
                lines.push_back({static_cast<float>(tri.p1.x), static_cast<float>(tri.p1.y), static_cast<float>(tri.p1.z), 0.24f, 0.28f, 0.35f});

                lines.push_back({static_cast<float>(tri.p1.x), static_cast<float>(tri.p1.y), static_cast<float>(tri.p1.z), 0.24f, 0.28f, 0.35f});
                lines.push_back({static_cast<float>(tri.p2.x), static_cast<float>(tri.p2.y), static_cast<float>(tri.p2.z), 0.24f, 0.28f, 0.35f});

                lines.push_back({static_cast<float>(tri.p2.x), static_cast<float>(tri.p2.y), static_cast<float>(tri.p2.z), 0.24f, 0.28f, 0.35f});
                lines.push_back({static_cast<float>(tri.p0.x), static_cast<float>(tri.p0.y), static_cast<float>(tri.p0.z), 0.24f, 0.28f, 0.35f});
            }
        }

        if (plane.NP >= 2 && plane.p != nullptr) {
            for (int i = 0; i < plane.NP; i++) {
                const Point& a = plane.p[i];
                const Point& b = plane.p[(i + 1) % plane.NP];
                lines.push_back({static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z), 0.72f, 0.76f, 0.82f});
                lines.push_back({static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z), 0.72f, 0.76f, 0.82f});
            }
        }
    }

    appendSphereWireframe(lines, room->s.p, 0.16f, 6, 10, 1.0f, 0.85f, 0.15f);
    appendSphereWireframe(lines, room->r.c, static_cast<float>(room->r.receptionRadius), 8, 12, 0.2f, 0.95f, 0.45f);

    const float keepFactor = static_cast<float>(1.0 - (room->NP > 0 ? room->p[0].absorption : 0.33));

    for (int r = 0; r < reflections.nRays; r++) {
        int count = reflections.bounceCounts[r];
        float remaining = traveledDistance;

        for (int b = 0; b + 1 < count && remaining > 0.0f; b++) {
            const Point& a = reflections.points[r][b];
            const Point& c = reflections.points[r][b + 1];
            Vector seg = c - a;
            float segLen = static_cast<float>(seg.magnitude());
            if (segLen <= 1e-6f) continue;

            float energyScale = std::pow(keepFactor, static_cast<float>(b));
            float brightness = 0.25f + 0.75f * energyScale;
            float t0 = static_cast<float>(b) / static_cast<float>(maxReflections);
            float t1 = static_cast<float>(b + 1) / static_cast<float>(maxReflections);

            float r0 = t0 * brightness;
            float g0 = (0.9f * (1.0f - t0) + 0.25f * t0) * brightness;
            float b0 = (1.0f - t0) * brightness;

            float r1 = t1 * brightness;
            float g1 = (0.9f * (1.0f - t1) + 0.25f * t1) * brightness;
            float b1 = (1.0f - t1) * brightness;

            if (remaining >= segLen) {
                lines.push_back({static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z), r0, g0, b0});
                lines.push_back({static_cast<float>(c.x), static_cast<float>(c.y), static_cast<float>(c.z), r1, g1, b1});
                remaining -= segLen;

                if (reflections.hitPlanes != nullptr && reflections.hitTriangles != nullptr) {
                    int hp = reflections.hitPlanes[r][b + 1];
                    int ht = reflections.hitTriangles[r][b + 1];
                    if (hp >= 0 && hp < room->NP && ht >= 0 && ht < room->p[hp].NT && room->p[hp].t != nullptr) {
                        const Triangle& hitTri = room->p[hp].t[ht];
                        lines.push_back({static_cast<float>(hitTri.p0.x), static_cast<float>(hitTri.p0.y), static_cast<float>(hitTri.p0.z), 1.0f, 0.45f, 0.15f});
                        lines.push_back({static_cast<float>(hitTri.p1.x), static_cast<float>(hitTri.p1.y), static_cast<float>(hitTri.p1.z), 1.0f, 0.45f, 0.15f});

                        lines.push_back({static_cast<float>(hitTri.p1.x), static_cast<float>(hitTri.p1.y), static_cast<float>(hitTri.p1.z), 1.0f, 0.45f, 0.15f});
                        lines.push_back({static_cast<float>(hitTri.p2.x), static_cast<float>(hitTri.p2.y), static_cast<float>(hitTri.p2.z), 1.0f, 0.45f, 0.15f});

                        lines.push_back({static_cast<float>(hitTri.p2.x), static_cast<float>(hitTri.p2.y), static_cast<float>(hitTri.p2.z), 1.0f, 0.45f, 0.15f});
                        lines.push_back({static_cast<float>(hitTri.p0.x), static_cast<float>(hitTri.p0.y), static_cast<float>(hitTri.p0.z), 1.0f, 0.45f, 0.15f});
                    }
                }

                if (b + 2 == count) {
                    heads.push_back({static_cast<float>(c.x), static_cast<float>(c.y), static_cast<float>(c.z), brightness, 0.4f * brightness, 0.2f * brightness});
                }
            } else {
                float frac = remaining / segLen;
                Point tip = a + seg * static_cast<double>(frac);
                float tTip = t0 + (t1 - t0) * frac;
                float rTip = tTip * brightness;
                float gTip = (0.9f * (1.0f - tTip) + 0.25f * tTip) * brightness;
                float bTip = (1.0f - tTip) * brightness;

                lines.push_back({static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z), r0, g0, b0});
                lines.push_back({static_cast<float>(tip.x), static_cast<float>(tip.y), static_cast<float>(tip.z), rTip, gTip, bTip});
                heads.push_back({static_cast<float>(tip.x), static_cast<float>(tip.y), static_cast<float>(tip.z), brightness, brightness, brightness});
                remaining = 0.0f;
            }
        }
    }

    std::vector<Vertex> combined;
    combined.reserve(lines.size() + heads.size());
    combined.insert(combined.end(), lines.begin(), lines.end());
    combined.insert(combined.end(), heads.begin(), heads.end());

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, combined.size() * sizeof(Vertex), combined.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    float eyeX = distance * std::cos(pitch) * std::sin(yaw);
    float eyeY = distance * std::sin(pitch);
    float eyeZ = distance * std::cos(pitch) * std::cos(yaw);

    float aspect = (height > 0) ? static_cast<float>(width) / static_cast<float>(height) : 1.0f;
    float proj[16];
    float view[16];
    float mvp[16];

    buildPerspective(0.785398f, aspect, 0.1f, 100.0f, proj);
    buildLookAt(Point(eyeX, eyeY, eyeZ), Point(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), view);
    multiplyMat4(proj, view, mvp);

    glUseProgram(shaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uMVP"), 1, GL_FALSE, mvp);

    if (!lines.empty()) {
        glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(lines.size()));
    }
    if (!heads.empty()) {
        glDrawArrays(GL_POINTS, static_cast<GLsizei>(lines.size()), static_cast<GLsizei>(heads.size()));
    }
    glBindVertexArray(0);
}

void Renderer::pushQuad2D(std::vector<Vertex>& tris, float x, float y, float w, float h, float r, float g, float b) {
    tris.push_back({x, y, 0.0f, r, g, b});
    tris.push_back({x + w, y, 0.0f, r, g, b});
    tris.push_back({x + w, y + h, 0.0f, r, g, b});

    tris.push_back({x, y, 0.0f, r, g, b});
    tris.push_back({x + w, y + h, 0.0f, r, g, b});
    tris.push_back({x, y + h, 0.0f, r, g, b});
}

void Renderer::pushRectOutline2D(std::vector<Vertex>& lines, float x, float y, float w, float h, float r, float g, float b) {
    lines.push_back({x, y, 0.0f, r, g, b});         lines.push_back({x + w, y, 0.0f, r, g, b});
    lines.push_back({x + w, y, 0.0f, r, g, b});     lines.push_back({x + w, y + h, 0.0f, r, g, b});
    lines.push_back({x + w, y + h, 0.0f, r, g, b}); lines.push_back({x, y + h, 0.0f, r, g, b});
    lines.push_back({x, y + h, 0.0f, r, g, b});     lines.push_back({x, y, 0.0f, r, g, b});
}

void Renderer::pushText2D(std::vector<Vertex>& lines, float x, float y, float scale, const std::string& text, float r, float g, float b) {
    float cursorX = x;
    float glyphW = 7.0f * scale;
    float glyphH = 11.0f * scale;
    float spacing = 3.0f * scale;

    std::vector<float> segs;
    for (char ch : text) {
        if (ch == ' ') {
            cursorX += glyphW + spacing;
            continue;
        }
        segs.clear();
        appendGlyphSegments(ch, segs);
        for (size_t i = 0; i + 3 < segs.size(); i += 4) {
            float x1 = cursorX + segs[i] * glyphW;
            float y1 = y + segs[i + 1] * glyphH;
            float x2 = cursorX + segs[i + 2] * glyphW;
            float y2 = y + segs[i + 3] * glyphH;
            lines.push_back({x1, y1, 0.0f, r, g, b});
            lines.push_back({x2, y2, 0.0f, r, g, b});
        }
        cursorX += glyphW + spacing;
    }
}

void Renderer::renderHud2D() {
    glDisable(GL_DEPTH_TEST);

    std::vector<Vertex> tris;
    std::vector<Vertex> lines;

    pushQuad2D(tris, panelBox.x, panelBox.y, panelBox.w, panelBox.h, 0.12f, 0.14f, 0.19f);
    pushRectOutline2D(lines, panelBox.x, panelBox.y, panelBox.w, panelBox.h, 0.35f, 0.42f, 0.55f);

    pushText2D(lines, 30.0f, 30.0f, 1.0f, "PROPAGACION OMNIDIRECCIONAL", 0.95f, 0.97f, 1.0f);
    pushText2D(lines, 30.0f, 56.0f, 0.9f, "CARAS ORIGEN (MIN 12):", 0.72f, 0.78f, 0.88f);

    pushQuad2D(tris, btnMinus.x, btnMinus.y, btnMinus.w, btnMinus.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnMinus.x, btnMinus.y, btnMinus.w, btnMinus.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnMinus.x + 12.0f, btnMinus.y + 10.0f, 1.1f, "-", 1.0f, 1.0f, 1.0f);

    pushQuad2D(tris, inputBox.x, inputBox.y, inputBox.w, inputBox.h, 0.07f, 0.09f, 0.12f);
    if (inputFocused) {
        pushRectOutline2D(lines, inputBox.x, inputBox.y, inputBox.w, inputBox.h, 0.25f, 0.85f, 0.95f);
    } else {
        pushRectOutline2D(lines, inputBox.x, inputBox.y, inputBox.w, inputBox.h, 0.45f, 0.52f, 0.66f);
    }
    std::string shownText = inputBuffer + (inputFocused ? "_" : "");
    pushText2D(lines, inputBox.x + 10.0f, inputBox.y + 10.0f, 1.05f, shownText, 1.0f, 0.95f, 0.4f);

    pushQuad2D(tris, btnPlus.x, btnPlus.y, btnPlus.w, btnPlus.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnPlus.x, btnPlus.y, btnPlus.w, btnPlus.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnPlus.x + 12.0f, btnPlus.y + 10.0f, 1.1f, "+", 1.0f, 1.0f, 1.0f);

    pushQuad2D(tris, btnApply.x, btnApply.y, btnApply.w, btnApply.h, 0.16f, 0.52f, 0.72f);
    pushRectOutline2D(lines, btnApply.x, btnApply.y, btnApply.w, btnApply.h, 0.35f, 0.82f, 0.98f);
    pushText2D(lines, btnApply.x + 11.0f, btnApply.y + 11.0f, 0.9f, "APLICAR", 1.0f, 1.0f, 1.0f);

    pushText2D(lines, 30.0f, 128.0f, 0.9f, "VELOCIDAD DEL SONIDO:", 0.72f, 0.78f, 0.88f);

    pushQuad2D(tris, btnSpeedDown.x, btnSpeedDown.y, btnSpeedDown.w, btnSpeedDown.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnSpeedDown.x, btnSpeedDown.y, btnSpeedDown.w, btnSpeedDown.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnSpeedDown.x + 12.0f, btnSpeedDown.y + 10.0f, 1.1f, "-", 1.0f, 1.0f, 1.0f);

    pushQuad2D(tris, 70.0f, 152.0f, 94.0f, 32.0f, 0.07f, 0.09f, 0.12f);
    pushRectOutline2D(lines, 70.0f, 152.0f, 94.0f, 32.0f, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, 92.0f, 162.0f, 1.05f, formatSpeedText(), 0.45f, 0.95f, 0.75f);

    pushQuad2D(tris, btnSpeedUp.x, btnSpeedUp.y, btnSpeedUp.w, btnSpeedUp.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnSpeedUp.x, btnSpeedUp.y, btnSpeedUp.w, btnSpeedUp.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnSpeedUp.x + 12.0f, btnSpeedUp.y + 10.0f, 1.1f, "+", 1.0f, 1.0f, 1.0f);

    pushQuad2D(tris, btnSpeedReset.x, btnSpeedReset.y, btnSpeedReset.w, btnSpeedReset.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnSpeedReset.x, btnSpeedReset.y, btnSpeedReset.w, btnSpeedReset.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnSpeedReset.x + 25.0f, btnSpeedReset.y + 11.0f, 0.9f, "1.0X", 0.95f, 0.97f, 1.0f);

    pushQuad2D(tris, btnPause.x, btnPause.y, btnPause.w, btnPause.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnPause.x, btnPause.y, btnPause.w, btnPause.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnPause.x + 16.0f, btnPause.y + 11.0f, 0.9f, paused ? "REANUDAR" : "PAUSAR", 0.95f, 0.97f, 1.0f);

    pushQuad2D(tris, btnReset.x, btnReset.y, btnReset.w, btnReset.h, 0.22f, 0.26f, 0.34f);
    pushRectOutline2D(lines, btnReset.x, btnReset.y, btnReset.w, btnReset.h, 0.45f, 0.52f, 0.66f);
    pushText2D(lines, btnReset.x + 22.0f, btnReset.y + 11.0f, 0.9f, "REINICIAR", 0.95f, 0.97f, 1.0f);

    pushQuad2D(tris, 30.0f, 244.0f, 10.0f, 10.0f, 1.0f, 0.85f, 0.15f);
    pushText2D(lines, 48.0f, 244.0f, 0.82f, "FUENTE: (1.5, 0, 1)", 0.82f, 0.86f, 0.92f);

    pushQuad2D(tris, 30.0f, 266.0f, 10.0f, 10.0f, 0.2f, 0.95f, 0.45f);
    pushText2D(lines, 48.0f, 266.0f, 0.82f, "RECEPTOR: (-1.5, 0, -1)", 0.82f, 0.86f, 0.92f);

    pushText2D(lines, 30.0f, 292.0f, 0.82f, "RAYOS: " + std::to_string(currentFaces) + " | PERDIDA PARED: 0.33", 0.45f, 0.88f, 0.98f);

    if (room != nullptr && room->r.eR != nullptr && room->r.iT > 0) {
        float chartW = std::max(360.0f, static_cast<float>(width) - 32.0f);
        float chartH = 155.0f;
        float chartX = 16.0f;
        float chartY = static_cast<float>(height) - chartH - 16.0f;

        pushQuad2D(tris, chartX, chartY, chartW, chartH, 0.10f, 0.12f, 0.16f);
        pushRectOutline2D(lines, chartX, chartY, chartW, chartH, 0.35f, 0.42f, 0.55f);

        const double soundSpeed = 343.0;
        const double timeStep = 0.002;
        int currentBin = static_cast<int>((static_cast<double>(traveledDistance) / soundSpeed) / timeStep);

        double maxEnergy = 0.01;
        double arrivedTotal = 0.0;
        int arrivedHits = 0;
        int lastNonZeroBin = 40;

        for (int i = 0; i < room->r.iT; i++) {
            if (room->r.eR[i] > maxEnergy) {
                maxEnergy = room->r.eR[i];
            }
            if (room->r.eR[i] > 0.0) {
                lastNonZeroBin = std::max(lastNonZeroBin, i + 5);
                if (i <= currentBin) {
                    arrivedTotal += room->r.eR[i];
                    if (room->r.hitBins != nullptr) {
                        arrivedHits += room->r.hitBins[i];
                    }
                }
            }
        }

        int visibleBins = std::min(room->r.iT, lastNonZeroBin);
        char headerBuf[128];
        std::snprintf(headerBuf, sizeof(headerBuf), "ENERGIA EN RECEPTOR: %.2f | IMPACTOS: %d / %d", arrivedTotal, arrivedHits, room->r.hitCount);
        pushText2D(lines, chartX + 14.0f, chartY + 12.0f, 0.88f, headerBuf, 0.92f, 0.96f, 1.0f);

        float plotX = chartX + 16.0f;
        float plotY = chartY + 36.0f;
        float plotW = chartW - 32.0f;
        float plotH = chartH - 56.0f;

        lines.push_back({plotX, plotY, 0.0f, 0.45f, 0.52f, 0.65f});
        lines.push_back({plotX, plotY + plotH, 0.0f, 0.45f, 0.52f, 0.65f});
        lines.push_back({plotX, plotY + plotH, 0.0f, 0.45f, 0.52f, 0.65f});
        lines.push_back({plotX + plotW, plotY + plotH, 0.0f, 0.45f, 0.52f, 0.65f});

        float binW = plotW / static_cast<float>(visibleBins);
        for (int i = 0; i < visibleBins; i++) {
            double val = room->r.eR[i];
            if (val <= 0.0) continue;

            float barH = static_cast<float>((val / maxEnergy) * (plotH - 4.0f));
            float bx = plotX + i * binW;
            float by = plotY + plotH - barH;
            float bw = std::max(2.5f, binW - 1.5f);

            if (i <= currentBin) {
                pushQuad2D(tris, bx, by, bw, barH, 0.22f, 0.92f, 0.48f);
            } else {
                pushQuad2D(tris, bx, by, bw, barH, 0.24f, 0.28f, 0.35f);
            }
        }

        if (currentBin >= 0 && currentBin < visibleBins) {
            float cursorX = plotX + (static_cast<float>(currentBin) + 0.5f) * binW;
            lines.push_back({cursorX, plotY, 0.0f, 1.0f, 0.85f, 0.2f});
            lines.push_back({cursorX, plotY + plotH, 0.0f, 1.0f, 0.85f, 0.2f});
        }

        pushText2D(lines, plotX, chartY + chartH - 15.0f, 0.72f, "TIEMPO DE LLEGADA (MS) ->", 0.65f, 0.72f, 0.84f);
    }

    std::vector<Vertex> combined;
    combined.reserve(tris.size() + lines.size());
    combined.insert(combined.end(), tris.begin(), tris.end());
    combined.insert(combined.end(), lines.begin(), lines.end());

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, combined.size() * sizeof(Vertex), combined.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    float ortho[16];
    buildOrtho(0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f, ortho);

    glUseProgram(shaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uMVP"), 1, GL_FALSE, ortho);

    if (!tris.empty()) {
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(tris.size()));
    }
    if (!lines.empty()) {
        glDrawArrays(GL_LINES, static_cast<GLsizei>(tris.size()), static_cast<GLsizei>(lines.size()));
    }
    glBindVertexArray(0);
}

void Renderer::run() {
    const float baseVisualSpeed = 3.43f;

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastFrameTime);
        lastFrameTime = now;

        if (!paused) {
            traveledDistance += baseVisualSpeed * speedMultiplier * dt;
        }

        glClearColor(0.07f, 0.08f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        renderScene3D();
        renderHud2D();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

GLuint Renderer::compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Error compilando shader: " << infoLog << "\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint Renderer::createShaderProgram() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, kVertexShaderSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, kFragmentShaderSrc);
    if (vs == 0 || fs == 0) return 0;

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint success = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(prog, 512, nullptr, infoLog);
        std::cerr << "Error enlazando programa: " << infoLog << "\n";
        glDeleteProgram(prog);
        prog = 0;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

void Renderer::buildPerspective(float fovRad, float aspect, float nearPlane, float farPlane, float* out) const {
    for (int i = 0; i < 16; i++) out[i] = 0.0f;
    float f = 1.0f / std::tan(fovRad * 0.5f);
    out[0] = f / aspect;
    out[5] = f;
    out[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
    out[11] = -1.0f;
    out[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
}

void Renderer::buildOrtho(float left, float right, float bottom, float top, float* out) const {
    for (int i = 0; i < 16; i++) out[i] = 0.0f;
    out[0] = 2.0f / (right - left);
    out[5] = 2.0f / (top - bottom);
    out[10] = -1.0f;
    out[12] = -(right + left) / (right - left);
    out[13] = -(top + bottom) / (top - bottom);
    out[15] = 1.0f;
}

void Renderer::buildLookAt(const Point& eye, const Point& target, const Vector& up, float* out) const {
    Vector f = (target - eye).normalize();
    Vector s = (f / up).normalize();
    Vector u = s / f;

    out[0] = static_cast<float>(s.x);
    out[1] = static_cast<float>(u.x);
    out[2] = static_cast<float>(-f.x);
    out[3] = 0.0f;

    out[4] = static_cast<float>(s.y);
    out[5] = static_cast<float>(u.y);
    out[6] = static_cast<float>(-f.y);
    out[7] = 0.0f;

    out[8] = static_cast<float>(s.z);
    out[9] = static_cast<float>(u.z);
    out[10] = static_cast<float>(-f.z);
    out[11] = 0.0f;

    out[12] = static_cast<float>(-(s * (eye - Point(0, 0, 0))));
    out[13] = static_cast<float>(-(u * (eye - Point(0, 0, 0))));
    out[14] = static_cast<float>(f * (eye - Point(0, 0, 0)));
    out[15] = 1.0f;
}

void Renderer::multiplyMat4(const float* a, const float* b, float* out) const {
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            out[col * 4 + row] =
                a[0 * 4 + row] * b[col * 4 + 0] +
                a[1 * 4 + row] * b[col * 4 + 1] +
                a[2 * 4 + row] * b[col * 4 + 2] +
                a[3 * 4 + row] * b[col * 4 + 3];
        }
    }
}

void Renderer::framebufferSizeCallback(GLFWwindow* win, int w, int h) {
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self != nullptr) {
        self->width = w;
        self->height = h;
    }
    glViewport(0, 0, w, h);
}

void Renderer::mouseButtonCallback(GLFWwindow* win, int button, int action, int mods) {
    (void)mods;
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self == nullptr) return;

    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        double xpos = 0.0, ypos = 0.0;
        glfwGetCursorPos(win, &xpos, &ypos);
        float mx = static_cast<float>(xpos);
        float my = static_cast<float>(ypos);

        if (action == GLFW_PRESS) {
            if (self->panelBox.contains(mx, my)) {
                self->dragging = false;
                self->inputFocused = self->inputBox.contains(mx, my);

                if (self->btnMinus.contains(mx, my)) {
                    self->rebuildRays(std::max(12, self->currentFaces - 10));
                } else if (self->btnPlus.contains(mx, my)) {
                    self->rebuildRays(self->currentFaces + 10);
                } else if (self->btnApply.contains(mx, my)) {
                    self->applyInputBuffer();
                } else if (self->btnSpeedDown.contains(mx, my)) {
                    self->adjustSpeed(-0.2f);
                } else if (self->btnSpeedUp.contains(mx, my)) {
                    self->adjustSpeed(0.2f);
                } else if (self->btnSpeedReset.contains(mx, my)) {
                    self->speedMultiplier = 1.0f;
                } else if (self->btnPause.contains(mx, my)) {
                    self->paused = !self->paused;
                } else if (self->btnReset.contains(mx, my)) {
                    self->traveledDistance = 0.0f;
                }
                return;
            }

            self->inputFocused = false;
            self->dragging = true;
            self->lastX = xpos;
            self->lastY = ypos;
        } else if (action == GLFW_RELEASE) {
            self->dragging = false;
        }
    }
}

void Renderer::cursorPosCallback(GLFWwindow* win, double xpos, double ypos) {
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self != nullptr && self->dragging) {
        float dx = static_cast<float>(xpos - self->lastX);
        float dy = static_cast<float>(ypos - self->lastY);
        self->lastX = xpos;
        self->lastY = ypos;

        self->yaw -= dx * 0.008f;
        self->pitch += dy * 0.008f;
        if (self->pitch > 1.5f) self->pitch = 1.5f;
        if (self->pitch < -1.5f) self->pitch = -1.5f;
    }
}

void Renderer::scrollCallback(GLFWwindow* win, double xoffset, double yoffset) {
    (void)xoffset;
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self != nullptr) {
        self->distance -= static_cast<float>(yoffset) * 0.6f;
        if (self->distance < 1.5f) self->distance = 1.5f;
        if (self->distance > 40.0f) self->distance = 40.0f;
    }
}

void Renderer::charCallback(GLFWwindow* win, unsigned int codepoint) {
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self == nullptr) return;

    if (codepoint >= '0' && codepoint <= '9' && self->inputBuffer.size() < 5) {
        self->inputFocused = true;
        self->inputBuffer.push_back(static_cast<char>(codepoint));
    }
}

void Renderer::keyCallback(GLFWwindow* win, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    auto* self = static_cast<Renderer*>(glfwGetWindowUserPointer(win));
    if (self == nullptr || action != GLFW_PRESS) return;

    if (key == GLFW_KEY_ESCAPE) {
        glfwSetWindowShouldClose(win, GLFW_TRUE);
    } else if (key == GLFW_KEY_SPACE) {
        self->paused = !self->paused;
    } else if (key == GLFW_KEY_R) {
        self->traveledDistance = 0.0f;
    } else if (key == GLFW_KEY_UP) {
        self->adjustSpeed(0.2f);
    } else if (key == GLFW_KEY_DOWN) {
        self->adjustSpeed(-0.2f);
    } else if (key == GLFW_KEY_BACKSPACE && !self->inputBuffer.empty()) {
        self->inputFocused = true;
        self->inputBuffer.pop_back();
    } else if (key == GLFW_KEY_ENTER || key == GLFW_KEY_KP_ENTER) {
        self->applyInputBuffer();
    }
}