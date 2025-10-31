module;

#include "glad/gl.h"
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <stdexcept>

export module opengl.shader;

namespace opengl {

export class shader {
    public:
    template <int ShaderType>
    static shader from_file(std::filesystem::path filepath) {
        std::ifstream file(filepath);
        if (!file) {
            throw std::runtime_error(
                std::format("failed to read file ({})", filepath.c_str()));
        }

        std::string content = std::string(std::istreambuf_iterator<char>(file),
                                          std::istreambuf_iterator<char>());
        return {ShaderType, content};
    }

    shader(int shader_type, const std::string &source) {
        id = glCreateShader(shader_type);
        if (id == 0) {
            throw std::runtime_error("failed to create shader (shader.id = 0)");
        }
        const char *source_ptr = source.c_str();
        glShaderSource(id, 1, &source_ptr, nullptr);
        glCompileShader(id);
        int success;
        std::string info_log(512, '\0');
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(id, info_log.capacity(), nullptr,
                               info_log.data());
            throw std::runtime_error(
                std::format("Failed to compile shader\n{}", info_log));
        }
    };
    virtual ~shader() {
        if (id != 0) {
            glDeleteShader(id);
            id = 0;
        }
    }

    unsigned int id{0};
};

export class vertex_shader : public shader {
    public:
    vertex_shader(const std::string &source)
        : shader(GL_VERTEX_SHADER, source) {}
};

export class fragment_shader : public shader {
    public:
    fragment_shader(const std::string &source)
        : shader(GL_FRAGMENT_SHADER, source) {}
};

export class compute_shader : public shader {
    public:
    compute_shader(const std::string &source)
        : shader(GL_COMPUTE_SHADER, source) {}
};

} // namespace opengl
