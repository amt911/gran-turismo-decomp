// The settings of the home screen (host/app/settings.hpp): only what was changed changes, and the game accepts all of it.
#include "app/settings.hpp"

#include "lcs_render_config.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {

int failures = 0;
void same(const std::string &got, const std::string &wanted, int line) {
    if (got == wanted) return;
    ++failures;
    std::cerr << "line " << line << ": got <" << got << ">, wanted <" << wanted << ">\n";
}
#define SAME(got, wanted) same((got), (wanted), __LINE__)

std::string after(std::string text, const char *section, const char *key, const char *value) {
    gt::app::SettingsFile file(std::move(text));
    file.set(section, key, value);
    return file.text();
}

void only_the_value_changes() {
    SAME(after("; mine\n[Display]\nVSync = true  ; why\nX=1\n", "Display", "VSync", "false"), "; mine\n[Display]\nVSync = false  ; why\nX=1\n");
    SAME(after("[Display]\r\nVSync=true\r\nX=1\r\n", "Display", "VSync", "false"), "[Display]\r\nVSync=false\r\nX=1\r\n");
    SAME(after("[ display ]\nvsync=true", "Display", "VSync", "false"), "[ display ]\nvsync=false");
    SAME(after("[Display]\nVSync=\n", "Display", "VSync", "true"), "[Display]\nVSync=true\n");
    SAME(after("\xEF\xBB\xBF[Display]\nVSync=true\n", "Display", "VSync", "false"), "\xEF\xBB\xBF[Display]\nVSync=false\n");
    SAME(after("[Audio]\nVSync=true\n;VSync=1\n[Display]\n#VSync=1\nVSync=true\n", "Display", "VSync", "false"),
         "[Audio]\nVSync=true\n;VSync=1\n[Display]\n#VSync=1\nVSync=false\n");
    SAME(after("[Display]\nVSync=true\nVSync=true\n", "Display", "VSync", "false"), "[Display]\nVSync=true\nVSync=false\n");
    SAME(after("[Display]\nnot a line\nVSync=true\n", "Display", "VSync", "true"), "[Display]\nnot a line\nVSync=true\n");
}

void what_is_not_there_is_added() {
    SAME(after("", "Display", "VSync", "true"), "[Display]\nVSync=true\n");
    SAME(after("[Display]\nX=1\n\n[Audio]\nVolume=10\n", "Display", "VSync", "true"), "[Display]\nX=1\nVSync=true\n\n[Audio]\nVolume=10\n");
    SAME(after("[Display]\nX=1", "Display", "VSync", "true"), "[Display]\nX=1\nVSync=true\n");
    SAME(after("[Display]\nX=1", "Audio", "Volume", "50"), "[Display]\nX=1\n\n[Audio]\nVolume=50\n");
    SAME(after("[Display]\r\nX=1\r\n", "Audio", "Volume", "50"), "[Display]\r\nX=1\r\n\r\n[Audio]\r\nVolume=50\r\n");
    SAME(after("[Display]\n[Audio]\n", "Display", "VSync", "true"), "[Display]\nVSync=true\n[Audio]\n");
}

void it_is_read_as_the_game_reads_it() {
    const gt::app::SettingsFile file("[Display]\nVSync=true\nVSYNC = off ; no\nName= two words \nQ=\"a;b\"\n");
    SAME(file.get("display", "vsync"), "off");
    SAME(file.get("Display", "Name"), "two words");
    SAME(file.get("Display", "Q"), "\"a;b\"");
    SAME(file.get("Display", "Missing"), "");
    SAME(file.get("Audio", "VSync"), "");
}

void the_game_accepts_every_choice(const std::filesystem::path &folder) {
    const auto path = folder / "settings.ini";
    for (const gt::app::Setting &setting : gt::app::settings()) {
        for (std::size_t i = 0; i < setting.choices.size(); ++i) {
            gt::app::SettingsFile file;
            file.set(setting.section, setting.key, setting.choices[i].first);
            if (gt::app::chosen(file, setting) != i) ++failures, std::cerr << setting.label << ": choice " << i << " is not read back\n";
            gt::app::save(path, file.text());
            const auto read = lcs::load_lcs_render_configuration(path);
            if (!read.loaded_from_file || !read.warnings.empty())
                ++failures, std::cerr << setting.label << " = " << setting.choices[i].first << ": " << (read.warnings.empty() ? "not read" : read.warnings[0]) << "\n";
        }
        if (gt::app::chosen(gt::app::SettingsFile("[" + setting.section + "]\n" + setting.key + "=nonsense\n"), setting) != 0) ++failures, std::cerr << setting.label << ": nonsense\n";
    }
    // The words of a file written by hand.
    const auto &all = gt::app::settings();
    for (const gt::app::Setting &setting : all)
        if (setting.key == "VSync" && setting.choices[gt::app::chosen(gt::app::SettingsFile("[Display]\nVSync=Yes\n"), setting)].first != "true") ++failures, std::cerr << "Yes is not true\n";
}

void saving(const std::filesystem::path &folder) {
    const auto path = folder / "new" / "settings.ini";
    gt::app::save(path, "one\r\n");
    gt::app::save(path, "two\r\n");
    std::ifstream file(path, std::ios::binary);
    SAME(std::string(std::istreambuf_iterator<char>(file), {}), "two\r\n");
    SAME(std::to_string(std::distance(std::filesystem::directory_iterator(path.parent_path()), {})), "1");
    try {
        gt::app::save(path / "under a file" / "x.ini", "three");
        ++failures, std::cerr << "a folder that cannot be made was not told\n";
    } catch (const std::runtime_error &) {
    }
}

}  // namespace

int main() {
    std::string name = (std::filesystem::temp_directory_path() / "gt-settings-XXXXXX").string();
    if (mkdtemp(name.data()) == nullptr) return 2;
    only_the_value_changes();
    what_is_not_there_is_added();
    it_is_read_as_the_game_reads_it();
    the_game_accepts_every_choice(name);
    saving(name);
    std::filesystem::remove_all(name);
    std::cout << (failures == 0 ? "app_settings tests passed\n" : "app_settings tests FAILED\n");
    return failures == 0 ? 0 : 1;
}
