#include <GLFW/glfw3.h>
#include <exception>
#include <glad/gl.h>
#include <stdexcept>
#include <string_view>

import utils.logger;
import application.window;
import opengl.shader;
import opengl.program;

int main() {
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    constexpr std::string_view TITLE = "Mario";

    utils::logger logger("");

    try {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize glfw.");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        application::window window{WIDTH, HEIGHT, TITLE.data()};
        window.context_current();

        if (!gladLoadGL(glfwGetProcAddress)) {
            glfwTerminate();
            throw std::runtime_error("Failed to load opengl bindings.");
        }

        glViewport(0, 0, WIDTH, HEIGHT);

        glfwSetFramebufferSizeCallback(
            window.get(), [](GLFWwindow *window, int width, int height) {
                glViewport(0, 0, width, height);
            });

        auto shader_program = opengl::program({
            opengl::vertex_shader{R"(#version 330 core
layout(location = 0) in vec3 aPos;

void main() {
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
})"},
            opengl::fragment_shader{R"(#version 330 core
out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
} )"},
        });

        while (!window.should_close()) {
            glClear(GL_COLOR_BUFFER_BIT);
            glClearColor(0, 0.5, 0.2, 0.3);
            window.swap_buffers();
            glfwPollEvents();
        }

        glfwTerminate();
    } catch (std::exception &e) {
        logger.critical("{}", e.what());
    }

    return 0;
}
