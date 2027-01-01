#include "app/tools.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>

#include "first_start.hpp"
#include "iso_disc.hpp"
#include "mod_manifest.hpp"

namespace gt::app {

namespace {

namespace fs = std::filesystem;

std::string text_of(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

// A new player's settings: the ones of this program, drawn with the graphics card.
std::string first_settings(const fs::path &program) {
    SettingsFile file(text_of(program / "gt_play.ini"));
    file.set("Rendering", "NativeGE", "true");
    file.set("Display", "ShowFPS", "false");
    return file.text();
}

std::vector<fs::path> manifests(const fs::path &mods) {
    std::vector<fs::path> all;
    std::error_code error;
    for (const auto &entry : fs::directory_iterator(mods, error))
        if (entry.path().filename().string().front() != '.' && fs::is_regular_file(entry.path() / "mod.toml", error)) all.push_back(entry.path() / "mod.toml");
    std::sort(all.begin(), all.end());
    return all;
}

ui::Row mod_row(const fs::path &manifest) {
    std::string error;
    const auto mod = mods::parse_manifest(text_of(manifest), error);
    ui::Row row;
    row.label = mod ? mod->name.empty() ? mod->id : mod->name : manifest.parent_path().filename().string();
    if (mod) row.kind = ui::RowKind::Toggle, row.on = mod->enabled, row.value = mod->enabled ? "ON" : "OFF";
    else row.kind = ui::RowKind::Pill, row.tone = ui::Tone::Red, row.value = "ERROR", row.hint = error;
    return row;
}

}  // namespace

std::vector<std::pair<std::string, std::string>> Places::variables() const {
    std::vector<std::pair<std::string, std::string>> all{{"PSPRECOMP_CONFIG", settings().string()}, {"GT_SAVEDATA_DIR", (data / "savedata").string()}, {"GT_MODS_DIR", mods().string()}};
    std::error_code error;
    if (fs::is_directory(program / "fonts", error)) all.emplace_back("GT_UI_FONT_DIR", (program / "fonts").string());
    return all;
}

Tools tools_for(const Places &places) {
    Tools tools;
    tools.last_disc = [places] {
        // Also when it is no longer there: the check says which file it was.
        return first_start::remembered_disc(places.data);
    };
    tools.check = [places](const fs::path &disc, const Tools::Progress &progress) {
        std::error_code error;
        fs::path decrypter = places.program / "pspdecrypt";
        if (!fs::exists(decrypter, error)) decrypter = "tools/bin/pspdecrypt";  // from a build tree
        static_cast<void>(first_start::ready(IsoDisc(disc), places.data, decrypter, progress));
    };
    tools.mods = [places] {
        std::vector<ui::Row> rows;
        for (const fs::path &manifest : manifests(places.mods())) rows.push_back(mod_row(manifest));
        return rows;
    };
    tools.change_mod = [places](std::size_t row, int) {
        const auto all = manifests(places.mods());
        if (row >= all.size()) return false;
        std::string error;
        const auto mod = mods::parse_manifest(text_of(all[row]), error);
        if (!mod) return false;
        if (!mods::write_enabled(all[row], !mod->enabled, error)) throw std::runtime_error("The mod cannot be changed: " + error);
        return true;
    };
    tools.read_settings = [places] {
        std::error_code error;
        if (!fs::exists(places.settings(), error)) save(places.settings(), first_settings(places.program));
        return text_of(places.settings());
    };
    tools.write_settings = [places](const std::string &text) { save(places.settings(), text); };
    return tools;
}

}  // namespace gt::app
