#include "app/process.hpp"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <spawn.h>
#include <stdexcept>
#include <string_view>
#include <sys/wait.h>

extern char **environ;

namespace gt::app {

void Process::start(const std::filesystem::path &program, const std::vector<std::string> &arguments, const std::vector<std::pair<std::string, std::string>> &variables) {
    if (running()) throw std::runtime_error("the game is already open");
    std::vector<std::string> words{program.string()}, world;
    words.insert(words.end(), arguments.begin(), arguments.end());
    for (char **variable = environ; *variable != nullptr; ++variable) {
        const std::string_view whole = *variable, name = whole.substr(0, whole.find('='));
        if (std::none_of(variables.begin(), variables.end(), [&](const auto &other) { return other.first == name; })) world.emplace_back(whole);
    }
    for (const auto &[name, value] : variables) world.push_back(name + "=" + value);
    const auto pointers = [](std::vector<std::string> &texts) {
        std::vector<char *> all;
        for (std::string &text : texts) all.push_back(text.data());
        all.push_back(nullptr);
        return all;
    };
    pid_t child = 0;
    if (const int error = posix_spawn(&child, words[0].c_str(), nullptr, nullptr, pointers(words).data(), pointers(world).data()); error != 0)
        throw std::runtime_error("The game cannot be started: " + words[0] + ": " + std::strerror(error));
    child_ = child;
}

std::optional<int> Process::ended() {
    if (!running()) return std::nullopt;
    int status = 0;
    const pid_t got = waitpid(child_, &status, WNOHANG);
    if (got == 0 || (got < 0 && errno == EINTR)) return std::nullopt;
    child_ = 0;
    if (got < 0) return 255;  // nobody knows how it ended
    return WIFSIGNALED(status) ? 128 + WTERMSIG(status) : WEXITSTATUS(status);
}

}  // namespace gt::app
