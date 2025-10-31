module;

#include <GLFW/glfw3.h>
#include <string>

export module application.window;

namespace application {
export class window {
    public:
    window() = default;

    window(const int width, int height, const std::string &title) {
        glfw_window =
            glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    }

    window(window &&other) {
        if (this == &other) {
            return;
        }

        this->glfw_window = other.glfw_window;
        other.glfw_window = nullptr;
    }

    window &operator=(window &&other) {
        if (this == &other) {
            return *this;
        }

        this->glfw_window = other.glfw_window;
        other.glfw_window = nullptr;
        return *this;
    }

    window(const window &) = delete;
    window &operator=(const window &) = delete;

    ~window() {
        if (glfw_window) {
            glfwDestroyWindow(glfw_window);
            glfw_window = nullptr;
        }
    }

    GLFWwindow *get() { return glfw_window; }
    void context_current() const { glfwMakeContextCurrent(glfw_window); }
    bool should_close() const { return glfwWindowShouldClose(glfw_window); }
    void swap_buffers() const { glfwSwapBuffers(glfw_window); }

    private:
    GLFWwindow *glfw_window{nullptr};
};
} // namespace application
