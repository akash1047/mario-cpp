module;

#include <glad/gl.h>
#include <initializer_list>
#include <stdexcept>

export module opengl.program;

import opengl.shader;

namespace opengl {
export class program {
    public:
    program(std::initializer_list<shader> shaders) : id(glCreateProgram()) {
        if (id == 0) {
            throw std::runtime_error("failed to create shader (shader.id = 0)");
        }
        for (const auto &shader : shaders) {
            glAttachShader(id, shader.id);
        }
    }

    ~program() {
        if (id != 0) {
            glDeleteProgram(id);
            id = 0;
        }
    }

    program(const program &) = delete;
    program &operator=(const program &) = delete;

    program(program &&other) {
        if (this == &other) {
            return;
        }

        this->id = other.id;
        other.id = 0;
    }

    program &operator=(program &&other) {
        if (this == &other) {
            return *this;
        }

        this->id = other.id;
        other.id = 0;

        return *this;
    }

    unsigned int id{0};
};
} // namespace opengl
