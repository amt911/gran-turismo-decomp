// The game, as a program of its own: each time it starts clean, and if it fails the home screen is still there to say so.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <sys/types.h>
#include <utility>
#include <vector>

namespace gt::app {

class Process {
public:
    Process() = default;
    ~Process() = default;  // the program goes on by itself: closing the home screen does not close the game
    Process(const Process &) = delete;
    Process &operator=(const Process &) = delete;

    // `variables` are added to this program's own, or take their place. Everything gets there as it is: there is no shell. Throws a
    // std::runtime_error if it cannot be started.
    void start(const std::filesystem::path &program, const std::vector<std::string> &arguments, const std::vector<std::pair<std::string, std::string>> &variables);
    [[nodiscard]] bool running() const noexcept { return child_ != 0; }
    // Its exit code, or 128 and the number of the signal that ended it; given once. Nothing while it runs.
    [[nodiscard]] std::optional<int> ended();

private:
    pid_t child_ = 0;
};

}  // namespace gt::app
