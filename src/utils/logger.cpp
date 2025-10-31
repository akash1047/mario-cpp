module;

#include <format>
#include <print>
#include <string>
#include <string_view>

export module utils.logger;

namespace utils {

export class logger {
    public:
    enum class level : int {
        debug = 0,
        info,
        warning,
        error,
        critical,
    };

    static std::string_view level_string[];

    logger(const std::string &name) : name(name) {}

    template <class... Args>
    void log(level lvl, std::format_string<Args...> fmt, Args &&...args) {
        const std::string prefix =
            std::format("{} [{}]", name, level_string[static_cast<int>(lvl)]);

        std::print("{} [{}]: ", name, level_string[static_cast<int>(lvl)]);
        std::println(fmt, std::forward<Args>(args)...);
    }

    template <class... Args>
    void debug(std::format_string<Args...> fmt, Args &&...args) {
        log(level::debug, fmt, std::forward<Args>(args)...);
    }

    template <class... Args>
    void info(std::format_string<Args...> fmt, Args &&...args) {
        log(level::info, fmt, std::forward<Args>(args)...);
    }

    template <class... Args>
    void warning(std::format_string<Args...> fmt, Args &&...args) {
        log(level::warning, fmt, std::forward<Args>(args)...);
    }

    template <class... Args>
    void error(std::format_string<Args...> fmt, Args &&...args) {
        log(level::error, fmt, std::forward<Args>(args)...);
    }

    template <class... Args>
    void critical(std::format_string<Args...> fmt, Args &&...args) {
        log(level::critical, fmt, std::forward<Args>(args)...);
    }

    private:
    std::string name;
};

std::string_view logger::level_string[] = {
    "Debug", "Info", "Warning", "Error", "Critical",
};

} // namespace utils
