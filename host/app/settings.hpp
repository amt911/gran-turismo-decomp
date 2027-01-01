// The settings that the home screen changes, in the file that the game reads (the format of config/gt_play.ini). Everything else in
// the file, the player's comments too, stays as it is.
#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gt::app {

class SettingsFile {
public:
    explicit SettingsFile(std::string text = {}) : text_(std::move(text)) {}

    // As the game reads it: names in any letters, the last one of a repeated key, without the comment behind it. Empty if it is not there.
    [[nodiscard]] std::string get(std::string_view section, std::string_view key) const;
    // Only the characters of the value change. A key that is not there goes at the end of its section, and a section at the end of the file.
    void set(std::string_view section, std::string_view key, std::string_view value);

    [[nodiscard]] const std::string &text() const noexcept { return text_; }

private:
    struct Place {
        std::size_t start = std::string::npos, end = 0;  // of the value
        std::size_t section_end = std::string::npos;     // where a new key of that section goes
    };
    [[nodiscard]] Place find(std::string_view section, std::string_view key) const;

    std::string text_;
};

// Beside it first, and then in its place: a start that is cut leaves the old one whole. A std::runtime_error says what failed.
void save(const std::filesystem::path &path, const std::string &text);

struct Setting {
    std::string section, key, label;
    std::vector<std::pair<std::string, std::string>> choices;  // what the file has, and what the player reads
};
[[nodiscard]] const std::vector<Setting> &settings();

// Which choice the file has; the first one if it has none of them (a value written by hand).
[[nodiscard]] std::size_t chosen(const SettingsFile &file, const Setting &setting);

}  // namespace gt::app
