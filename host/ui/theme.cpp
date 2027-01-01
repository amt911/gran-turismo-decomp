#include "ui/theme.hpp"

#include <algorithm>

namespace gt::ui {

Theme Theme::for_window(ImVec2 size) {
    Theme theme;
    // Never so small that it cannot be read: a small window gets a larger part of it covered.
    theme.scale = std::max(size.y / 1080.0f, 0.55f);
    for (float *length : {&theme.text, &theme.small, &theme.heading, &theme.corner, &theme.margin, &theme.row}) *length *= theme.scale;
    const ImVector<ImFont *> &fonts = ImGui::GetIO().Fonts->Fonts;
    theme.regular = fonts.empty() ? nullptr : fonts[0];
    theme.strong = fonts.Size > 1 ? fonts[1] : theme.regular;
    return theme;
}

bool load_fonts(const std::filesystem::path &folder) {
    ImFontAtlas &atlas = *ImGui::GetIO().Fonts;
    std::error_code error;
    const auto regular = folder / "Barlow-Medium.ttf", strong = folder / "BarlowCondensed-SemiBold.ttf";
    atlas.Clear();
    if (!std::filesystem::is_regular_file(regular, error) || !std::filesystem::is_regular_file(strong, error) ||
        atlas.AddFontFromFileTTF(regular.string().c_str(), 26.0f) == nullptr || atlas.AddFontFromFileTTF(strong.string().c_str(), 26.0f) == nullptr) {
        atlas.Clear();
        atlas.AddFontDefault();
        return false;
    }
    return true;
}

}  // namespace gt::ui
