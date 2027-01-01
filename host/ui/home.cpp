#include "ui/home.hpp"

#include <algorithm>
#include <cstdio>

#include "ui/paint.hpp"

namespace gt::ui {

namespace {

// The whole window covered by the picture, which keeps its shape, and darker where the text is.
void draw_art(ImVec2 size, ImTextureID art, ImVec2 art_size) {
    ImDrawList *list = ImGui::GetBackgroundDrawList();
    list->AddRectFilled({0.0f, 0.0f}, size, IM_COL32(15, 17, 23, 255));
    if (art_size.x <= 0.0f || art_size.y <= 0.0f) return;
    const float scale = std::max(size.x / art_size.x, size.y / art_size.y), width = art_size.x * scale, height = art_size.y * scale;
    const ImVec2 from{(size.x - width) * 0.5f, (size.y - height) * 0.5f};
    list->AddImage(art, from, {from.x + width, from.y + height});
    constexpr ImU32 kDark = IM_COL32(15, 17, 23, 225), kLight = IM_COL32(15, 17, 23, 40);
    list->AddRectFilledMultiColor({0.0f, 0.0f}, size, kDark, kLight, kLight, kDark);
}

void paragraph(const Theme &theme, float size, ImU32 colour, const std::string &text) {
    if (text.empty()) return;
    const float width = ImGui::GetContentRegionAvail().x;
    const ImVec2 at = ImGui::GetCursorScreenPos(), taken = theme.regular->CalcTextSizeA(size, FLT_MAX, width, text.c_str());
    ImGui::GetWindowDrawList()->AddText(theme.regular, size, at, colour, text.c_str(), nullptr, width);
    ImGui::Dummy({width, taken.y + theme.text * 0.5f});
}

void draw_progress(const Theme &theme, float part) {
    const float width = ImGui::GetContentRegionAvail().x, height = 10.0f * theme.scale, done = std::clamp(part, 0.0f, 1.0f);
    char percent[8];
    std::snprintf(percent, sizeof percent, "%d%%", static_cast<int>(done * 100.0f));
    const float text = width_of(theme.regular, theme.text, "100%") + theme.margin, line = width - text;
    const ImVec2 at = ImGui::GetCursorScreenPos(), from{at.x, at.y + (theme.text - height) * 0.5f};
    ImDrawList *list = ImGui::GetWindowDrawList();
    list->AddRectFilled(from, {from.x + line, from.y + height}, colour::kOff, height * 0.5f);
    if (done > 0.0f) list->AddRectFilled(from, {from.x + std::max(line * done, height), from.y + height}, colour::kAccent, height * 0.5f);
    write(theme.regular, theme.text, {from.x + line + theme.margin, at.y}, text, colour::kText, percent);
    ImGui::Dummy({width, theme.text * 1.5f});
}

void draw_notice(const Theme &theme, const app::View &view) {
    if (view.message.empty()) return;
    // As many lines as it needs: it says which disc is the good one.
    const float width = ImGui::GetContentRegionAvail().x, edge = 14.0f * theme.scale, room = width - 2.0f * edge;
    const ImVec2 at = ImGui::GetCursorScreenPos(), text = theme.regular->CalcTextSizeA(theme.small, FLT_MAX, room, view.message.c_str());
    ImGui::GetWindowDrawList()->AddRectFilled(at, {at.x + width, at.y + text.y + 2.0f * edge}, view.message_is_error ? colour::kRed : colour::kOff, theme.corner * 0.7f);
    ImGui::GetWindowDrawList()->AddText(theme.regular, theme.small, {at.x + edge, at.y + edge}, colour::kText, view.message.c_str(), nullptr, room);
    ImGui::Dummy({width, text.y + 2.0f * edge + theme.text * 0.4f});
}

}  // namespace

void paint_home(const app::View &view, Exchange &clicks, ImVec2 size, ImTextureID art, ImVec2 art_size) {
    const Theme theme = Theme::for_window(size);
    draw_art(size, art, art_size);
    const float edge = theme.margin * 2.0f, width = std::min(std::max(size.x * 0.42f, theme.text * 24.0f), size.x - 2.0f * theme.margin);
    ImGui::SetNextWindowPos({std::min(edge, (size.x - width) * 0.5f), 0.0f});
    ImGui::SetNextWindowSize({width, size.y});
    const PanelStyle style(theme);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    if (ImGui::Begin("home", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav)) {
        const bool first = view.page == app::Page::Home || view.page == app::Page::AskDisc;
        const float heading = theme.heading * (first ? 2.0f : 1.4f), inside = ImGui::GetContentRegionAvail().x;
        if (first) ImGui::Dummy({inside, std::max((size.y - 720.0f * theme.scale) * 0.3f, 0.0f)});
        write(theme.strong, heading, ImGui::GetCursorScreenPos(), inside, colour::kText, view.title);
        ImGui::Dummy({inside, heading + theme.text * 0.6f});
        paragraph(theme, theme.text, colour::kText, view.text);
        if (view.page == app::Page::Checking) draw_progress(theme, view.progress);
        draw_notice(theme, view);
        const float foot = theme.small + theme.margin;
        if (!view.rows.empty()) paint_rows(theme, view.rows, view.selected, static_cast<int>(view.page), -foot, clicks);
        write(theme.regular, theme.small, {ImGui::GetCursorScreenPos().x, size.y - theme.margin - theme.small}, inside, colour::kQuiet, first ? "X  choose" : "X  choose     O  back");
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

}  // namespace gt::ui
