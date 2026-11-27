#include <GL/glew.h>     // Must be included before GLFW
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <array>
#include <cmath>
#include <iostream>
#include <vector>

static glm::vec3 hsvToRgb(float h, float s, float v) {
    float c = v * s;
    float hp = std::fmod(h * 6.0f, 6.0f);
    float x = c * (1.0f - std::fabs(std::fmod(hp, 2.0f) - 1.0f));
    float m = v - c;

    glm::vec3 rgb(0.0f);
    if (hp < 1.0f)      rgb = {c, x, 0.0f};
    else if (hp < 2.0f) rgb = {x, c, 0.0f};
    else if (hp < 3.0f) rgb = {0.0f, c, x};
    else if (hp < 4.0f) rgb = {0.0f, x, c};
    else if (hp < 5.0f) rgb = {x, 0.0f, c};
    else                rgb = {c, 0.0f, x};

    return rgb + glm::vec3(m);
}

// Builds 20 equilateral triangular faces (60 vertices) with distinct pastel colors.
static std::vector<float> buildIcosahedronVertices(float radius) {
    const float phi = (1.0f + std::sqrt(5.0f)) * 0.5f;

    const std::array<glm::vec3, 12> baseVertices = {{
        {-1.0f,  phi,  0.0f}, { 1.0f,  phi,  0.0f}, {-1.0f, -phi,  0.0f}, { 1.0f, -phi,  0.0f},
        { 0.0f, -1.0f,  phi}, { 0.0f,  1.0f,  phi}, { 0.0f, -1.0f, -phi}, { 0.0f,  1.0f, -phi},
        { phi,  0.0f, -1.0f}, { phi,  0.0f,  1.0f}, {-phi,  0.0f, -1.0f}, {-phi,  0.0f,  1.0f},
    }};

    const std::array<std::array<int, 3>, 20> faces = {{
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
        {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1},
    }};

    std::vector<float> data;
    data.reserve(faces.size() * 3 * 6);

    for (std::size_t i = 0; i < faces.size(); ++i) {
        // Golden-ratio hue stepping keeps adjacent faces visually distinct.
        float hue = std::fmod(static_cast<float>(i) * 0.61803398875f, 1.0f);
        glm::vec3 color = hsvToRgb(hue, 0.36f, 0.94f);

        for (int idx : faces[i]) {
            glm::vec3 pos = glm::normalize(baseVertices[idx]) * radius;
            data.push_back(pos.x);
            data.push_back(pos.y);
            data.push_back(pos.z);
            data.push_back(color.r);
            data.push_back(color.g);
            data.push_back(color.b);
        }
    }
    return data;
}

static const char* kVertexShaderSrc = R"glsl(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 vColor;
uniform mat4 uMVP;

void main() {
    gl_Position = uMVP * vec4(aPos, 1.0);
    vColor = aColor;
}
)glsl";

static const char* kFragmentShaderSrc = R"glsl(
#version 330 core
in vec3 vColor;
uniform float uAlpha;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, uAlpha);
}
)glsl";

static GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "Shader compilation error:\n" << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static GLuint createShaderProgram(const char* vertSrc, const char* fragSrc) {
    GLuint vert = compileShader(GL_VERTEX_SHADER, vertSrc);
    GLuint frag = compileShader(GL_FRAGMENT_SHADER, fragSrc);
    if (!vert || !frag) {
        glDeleteShader(vert);
        glDeleteShader(frag);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char log[512];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::cerr << "Program link error:\n" << log << '\n';
        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vert);
    glDeleteShader(frag);
    return program;
}

static void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(960, 600, "OpenGL Two Icosahedra", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW\n";
        glfwTerminate();
        return 1;
    }

    GLuint program = createShaderProgram(kVertexShaderSrc, kFragmentShaderSrc);
    if (!program) {
        glfwTerminate();
        return 1;
    }

    const std::vector<float> vertices = buildIcosahedronVertices(0.85f);
    const GLsizei vertexCount = static_cast<GLsizei>(vertices.size() / 6);

    GLuint vao = 0, vbo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    // Color attribute (location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLint mvpLoc = glGetUniformLocation(program, "uMVP");
    GLint alphaLoc = glGetUniformLocation(program, "uAlpha");

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        int width = 0, height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        float aspect = (height > 0) ? static_cast<float>(width) / static_cast<float>(height) : 1.0f;

        float angle = static_cast<float>(glfwGetTime());
        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -4.5f));
        glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

        glm::mat4 opaqueModel = glm::rotate(
            glm::translate(glm::mat4(1.0f), glm::vec3(-1.1f, 0.0f, 0.0f)),
            angle, glm::vec3(0.5f, 1.0f, 0.0f));
        glm::mat4 transparentModel = glm::rotate(
            glm::translate(glm::mat4(1.0f), glm::vec3(1.1f, 0.0f, 0.0f)),
            -angle, glm::vec3(1.0f, 0.4f, 0.3f));

        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);

        // 1. Draw opaque polyhedron first with depth writes enabled.
        glDepthMask(GL_TRUE);
        glDisable(GL_CULL_FACE);
        glUniform1f(alphaLoc, 1.0f);
        glm::mat4 mvpOpaque = proj * view * opaqueModel;
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvpOpaque));
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);

        // 2. Draw transparent convex polyhedron back-to-front via two-pass face culling.
        glDepthMask(GL_FALSE);
        glEnable(GL_CULL_FACE);
        glUniform1f(alphaLoc, 0.45f);
        glm::mat4 mvpTransparent = proj * view * transparentModel;
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvpTransparent));

        glCullFace(GL_FRONT);
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);

        glCullFace(GL_BACK);
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);

        // Restore depth writes before the next frame's glClear(GL_DEPTH_BUFFER_BIT).
        glDisable(GL_CULL_FACE);
        glDepthMask(GL_TRUE);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(program);
    glfwTerminate();
    return 0;
}
