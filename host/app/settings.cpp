#include "app/settings.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <system_error>

namespace gt::app {

namespace {

constexpr std::string_view kSpace = " \t\r\n\v\f";

std::string_view trimmed(std::string_view text) {
    const std::size_t first = text.find_first_not_of(kSpace);
    return first == std::string_view::npos ? std::string_view{} : text.substr(first, text.find_last_not_of(kSpace) - first + 1);
}

bool same_name(std::string_view a, std::string_view b) {
    return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
}

// Without the comment behind it: from a ; or # that is not between quotes.
std::string_view without_comment(std::string_view value) {
    char quote = '\0';
    for (std::size_t i = 0; i < value.size(); ++i) {
        const char c = value[i];
        if (c == '\'' || c == '"') quote = quote == '\0' ? c : quote == c ? '\0' : quote;
        else if (quote == '\0' && (c == ';' || c == '#')) return value.substr(0, i);
    }
    return value;
}

// The different words that the game takes for the same.
std::string_view meaning(std::string_view value) {
    for (const std::string_view word : {"1", "true", "yes", "on"})
        if (same_name(value, word)) return "true";
    for (const std::string_view word : {"0", "false", "no", "off"})
        if (same_name(value, word)) return "false";
    return value;
}

}  // namespace

SettingsFile::Place SettingsFile::find(std::string_view section, std::string_view key) const {
    const std::string_view all = text_;
    Place place;
    bool inside = false;
    for (std::size_t at = all.starts_with("\xEF\xBB\xBF") ? 3 : 0; at < all.size();) {
        const std::size_t newline = all.find('\n', at), next = newline == std::string_view::npos ? all.size() : newline + 1;
        const std::string_view line = trimmed(all.substr(at, next - at));
        if (line.size() >= 2 && line.front() == '[' && line.back() == ']') {
            inside = same_name(trimmed(line.substr(1, line.size() - 2)), section);
            if (inside) place.section_end = next;
        } else if (inside && !line.empty()) {
            place.section_end = next;
            const std::size_t equals = line.find('=');
            if (line.front() != ';' && line.front() != '#' && equals != std::string_view::npos && same_name(trimmed(line.substr(0, equals)), key)) {
                const std::string_view rest = without_comment(line.substr(equals + 1)), value = trimmed(rest);
                place.start = static_cast<std::size_t>((value.empty() ? rest.data() : value.data()) - all.data());
                place.end = place.start + value.size();
            }
        }
        at = next;
    }
    return place;
}

std::string SettingsFile::get(std::string_view section, std::string_view key) const {
    const Place place = find(section, key);
    return place.start == std::string::npos ? std::string() : text_.substr(place.start, place.end - place.start);
}

void SettingsFile::set(std::string_view section, std::string_view key, std::string_view value) {
    const Place place = find(section, key);
    if (place.start != std::string::npos) {
        text_.replace(place.start, place.end - place.start, value);
        return;
    }
    const std::string end = text_.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    const std::string line = std::string(key) + "=" + std::string(value) + end;
    if (!text_.empty() && text_.back() != '\n') {
        text_ += end;
        if (place.section_end != std::string::npos && place.section_end + end.size() == text_.size()) {  // the last section
            text_ += line;
            return;
        }
    }
    if (place.section_end != std::string::npos) text_.insert(place.section_end, line);
    else text_ += (text_.empty() ? "" : end) + "[" + std::string(section) + "]" + end + line;
}

void save(const std::filesystem::path &path, const std::string &text) {
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    std::filesystem::path beside = path;
    beside += ".new";
    {
        std::ofstream file(beside, std::ios::binary | std::ios::trunc);
        file << text;
        file.close();
        if (!file) {
            std::filesystem::remove(beside, error);
            throw std::runtime_error("The settings cannot be written in " + path.string());
        }
    }
    std::filesystem::rename(beside, path, error);
    if (error) throw std::runtime_error("The settings cannot be written in " + path.string() + ": " + error.message());
}

const std::vector<Setting> &settings() {
    static const std::vector<Setting> all = [] {
        const std::vector<std::pair<std::string, std::string>> off_on{{"false", "OFF"}, {"true", "ON"}};
        std::vector<Setting> list{
            {"Rendering", "NativeGE", "Draw with the graphics card", {off_on[1], off_on[0]}},
            {"Rendering", "InternalResolutionMode", "Picture detail", {{"Window", "The window's"}, {"Desktop", "The screen's"}, {"PSP", "As on the PSP"}}},
            {"Display", "Fullscreen", "Fullscreen", off_on},
            {"Display", "VSync", "Vertical sync", {off_on[1], off_on[0]}},
            {"Display", "ShowFPS", "FPS counter", off_on},
            {"Timing", "FrameRate", "Frame rate", {{"60", "60"}, {"30", "30"}}},
            {"Audio", "Volume", "Volume", {}}};
        for (int volume = 100; volume >= 0; volume -= 10) list.back().choices.emplace_back(std::to_string(volume), std::to_string(volume) + "%");
        return list;
    }();
    return all;
}

std::size_t chosen(const SettingsFile &file, const Setting &setting) {
    const std::string value = file.get(setting.section, setting.key);
    for (std::size_t i = 0; i < setting.choices.size(); ++i)
        if (same_name(value, setting.choices[i].first) || same_name(meaning(value), setting.choices[i].first)) return i;
    return 0;
}

}  // namespace gt::app
