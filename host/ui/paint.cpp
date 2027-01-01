#include "ui/paint.hpp"

#include <algorithm>
#include <cstdio>

#include "ui/theme.hpp"

namespace gt::ui {

float width_of(ImFont *font, float size, const std::string &text) {
    return text.empty() ? 0.0f : font->CalcTextSizeA(size, FLT_MAX, 0.0f, text.c_str(), text.c_str() + text.size()).x;
}

void write(ImFont *font, float size, ImVec2 at, float width, ImU32 colour, const std::string &text) {
    if (text.empty() || width <= 0.0f) return;
    ImDrawList *list = ImGui::GetWindowDrawList();
    const char *begin = text.c_str(), *end = begin + text.size();
    if (width_of(font, size, text) <= width) return list->AddText(font, size, at, colour, begin, end);
    // The longest beginning that fits. The font's own measure never cuts inside a letter.
    static const std::string kMore = "...";
    const float room = width - width_of(font, size, kMore);
    if (room <= 0.0f) return;
    const float taken = font->CalcTextSizeA(size, room, 0.0f, begin, end, &end).x;
    list->AddText(font, size, at, colour, begin, end);
    list->AddText(font, size, {at.x + taken, at.y}, colour, kMore.c_str());
}

namespace {

ImU32 tone_colour(Tone tone) {
    switch (tone) {
    case Tone::Green: return colour::kGreen;
    case Tone::Amber: return colour::kAmber;
    case Tone::Red: return colour::kRed;
    case Tone::Grey: break;
    }
    return colour::kOff;
}

// The right part of a row. `right` is where it ends; gives where it starts.
float draw_value(const Theme &theme, const Row &row, float right, float middle, float room, bool selected) {
    ImDrawList *list = ImGui::GetWindowDrawList();
    const float top = middle - theme.text * 0.5f, unit = theme.scale;
    const auto text = [&](float from_right, ImU32 colour) {
        const float width = std::min(width_of(theme.regular, theme.text, row.value), room);
        write(theme.regular, theme.text, {right - from_right - width, top}, width + 1.0f, colour, row.value);
        return right - from_right - width;
    };
    const auto pill = [&](ImU32 fill, bool outline) {
        const float width = std::min(width_of(theme.strong, theme.small, row.value), room - 28.0f * unit);
        const ImVec2 from{right - width - 28.0f * unit, middle - 16.0f * unit}, to{right, middle + 16.0f * unit};
        if (outline) list->AddRect(from, to, colour::kQuiet, 8.0f * unit);
        else list->AddRectFilled(from, to, fill, 16.0f * unit);
        write(theme.strong, theme.small, {from.x + 14.0f * unit, middle - theme.small * 0.5f}, width + 1.0f, colour::kText, row.value);
        return from.x;
    };
    const auto arrow = [&](float x, float way) {
        list->AddTriangleFilled({x + 6.0f * unit * way, middle}, {x - 4.0f * unit * way, middle - 8.0f * unit}, {x - 4.0f * unit * way, middle + 8.0f * unit},
                                selected ? colour::kAccent : colour::kOff);
    };
    switch (row.kind) {
    case RowKind::Text: return text(0.0f, colour::kQuiet);
    case RowKind::Toggle: {
        const ImVec2 from{right - 60.0f * unit, middle - 16.0f * unit}, to{right, middle + 16.0f * unit};
        list->AddRectFilled(from, to, row.on ? colour::kAccent : colour::kOff, 16.0f * unit);
        list->AddCircleFilled({row.on ? to.x - 16.0f * unit : from.x + 16.0f * unit, middle}, 12.0f * unit, colour::kText);
        return from.x;
    }
    case RowKind::Choice: {
        arrow(right - 6.0f * unit, 1.0f);
        const float from = text(24.0f * unit, colour::kText);
        arrow(from - 18.0f * unit, -1.0f);
        return from - 24.0f * unit;
    }
    case RowKind::Percent: {
        const float width = std::min(140.0f * unit, room * 0.5f), from = text(0.0f, colour::kText) - 16.0f * unit - width;
        const float part = static_cast<float>(std::clamp(row.percent, 0, 100)) / 100.0f;
        list->AddRectFilled({from, middle - 4.0f * unit}, {from + width, middle + 4.0f * unit}, colour::kOff, 4.0f * unit);
        if (part > 0.0f) list->AddRectFilled({from, middle - 4.0f * unit}, {from + width * part, middle + 4.0f * unit}, colour::kAccent, 4.0f * unit);
        return from;
    }
    case RowKind::Chip: return pill(0u, true);
    case RowKind::Submenu:
        list->PathLineTo({right - 10.0f * unit, middle - 8.0f * unit}), list->PathLineTo({right - 2.0f * unit, middle}), list->PathLineTo({right - 10.0f * unit, middle + 8.0f * unit});
        list->PathStroke(selected ? colour::kAccent : colour::kQuiet, 3.0f * unit);
        return right - 10.0f * unit;
    case RowKind::Pill: return pill(tone_colour(row.tone), false);
    }
    return right;
}

constexpr float kBetweenRows = 6.0f;

float row_height(const Theme &theme, const Row &row) { return theme.row + (row.hint.empty() ? 0.0f : theme.small * 0.9f); }

void draw_row(const Theme &theme, const Row &row, int index, bool selected, Exchange &between) {
    const bool adjusts = row.kind == RowKind::Choice || row.kind == RowKind::Percent;
    const float width = ImGui::GetContentRegionAvail().x, height = row_height(theme, row);
    const ImVec2 from = ImGui::GetCursorScreenPos(), to{from.x + width, from.y + height};
    ImGui::PushID(index);
    const bool pressed = ImGui::InvisibleButton("row", {width, height});
    ImDrawList *list = ImGui::GetWindowDrawList();
    if (selected) {
        list->AddRectFilled(from, to, colour::kSelected, theme.corner * 0.7f);
        list->AddRectFilled({from.x, from.y + height * 0.25f}, {from.x + 4.0f * theme.scale, to.y - height * 0.25f}, colour::kAccent, 2.0f * theme.scale);
    } else if (ImGui::IsItemHovered()) {
        list->AddRectFilled(from, to, colour::kHovered, theme.corner * 0.7f);
    }
    const float inside = 18.0f * theme.scale, left = from.x + inside, right = to.x - inside, middle = from.y + theme.row * 0.5f;
    const float value = draw_value(theme, row, right, middle, (right - left) * 0.55f, selected);
    write(theme.regular, theme.text, {left, middle - theme.text * 0.5f}, value - left - inside, colour::kText, row.label);
    write(theme.regular, theme.small, {left, middle + theme.text * 0.5f}, right - left, colour::kQuiet, row.hint);
    if (pressed) {
        // On the value of a row that is adjusted, its left part takes away and its right part adds.
        const float x = ImGui::GetIO().MousePos.x;
        const bool on_value = adjusts && x >= value;
        between.act({!on_value ? MenuKey::Activate : x < (value + right) * 0.5f ? MenuKey::Left : MenuKey::Right, index});
    }
    ImGui::PopID();
}

void draw_heading(const Theme &theme, const Screen &screen, float width) {
    const ImVec2 at = ImGui::GetCursorScreenPos();
    char place[32]{};
    if (screen.count > 0) std::snprintf(place, sizeof place, "%d / %d", screen.position, screen.count);
    const float taken = width_of(theme.regular, theme.small, place);
    write(theme.strong, theme.heading, at, width - taken - theme.margin, colour::kText, screen.title);
    write(theme.regular, theme.small, {at.x + width - taken, at.y + theme.heading - theme.small}, taken + 1.0f, colour::kQuiet, place);
    float height = theme.heading;
    if (!screen.crumb.empty()) {
        write(theme.regular, theme.small, {at.x, at.y + height + 4.0f * theme.scale}, width, colour::kAccent, screen.crumb);
        height += theme.small + 4.0f * theme.scale;
    }
    ImGui::Dummy({width, height + 8.0f * theme.scale});
}

void draw_message(const Theme &theme, const Screen &screen, float width) {
    if (screen.message.empty()) return;
    const ImVec2 at = ImGui::GetCursorScreenPos(), end{at.x + width, at.y + theme.row * 0.8f};
    ImGui::GetWindowDrawList()->AddRectFilled(at, end, screen.message_is_error ? colour::kRed : colour::kOff, theme.corner * 0.7f);
    write(theme.strong, theme.small, {at.x + 14.0f * theme.scale, (at.y + end.y - theme.small) * 0.5f}, width - 28.0f * theme.scale, colour::kText, screen.message);
    ImGui::Dummy({width, end.y - at.y});
}

void draw_foot(const Theme &theme, const Screen &screen, float width) {
    const ImVec2 at = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(at, {at.x + width, at.y}, colour::kLine);
    const float top = at.y + 12.0f * theme.scale, taken = std::min(width_of(theme.regular, theme.small, screen.binding), width * 0.5f);
    write(theme.regular, theme.small, {at.x, top}, width - taken - theme.margin, screen.capturing ? colour::kAccent : colour::kQuiet,
          screen.capturing ? "Press the new combination (hold O to cancel)" : "X  choose     O  back");
    write(theme.regular, theme.small, {at.x + width - taken, top}, taken + 1.0f, colour::kQuiet, screen.binding);
}

}  // namespace

PanelStyle::PanelStyle(const Theme &theme) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, theme.corner);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(theme.margin, theme.margin));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, kBetweenRows * theme.scale));
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 8.0f * theme.scale);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, colour::kPanel);
    ImGui::PushStyleColor(ImGuiCol_Border, colour::kLine);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, 0u);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, colour::kOff);
}

PanelStyle::~PanelStyle() {
    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(5);
}

float height_of(const Theme &theme, const std::vector<Row> &rows) {
    float height = 0.0f;
    for (const Row &row : rows) height += row_height(theme, row) + kBetweenRows * theme.scale;
    return height;
}

void paint_rows(const Theme &theme, const std::vector<Row> &rows, int selected, int page, float height, Exchange &between) {
    const float inside = ImGui::GetContentRegionAvail().x;
    if (ImGui::BeginChild("rows", {inside, height}, ImGuiChildFlags_None, ImGuiWindowFlags_NoNav)) {
        // The cursor moved, or the page is another: it has to be seen. Otherwise the wheel decides.
        ImGuiStorage &kept = *ImGui::GetStateStorage();
        const int place = selected + 1 + page * 100000;
        const bool moved = kept.GetInt(ImGui::GetID("place")) != place;
        kept.SetInt(ImGui::GetID("place"), place);
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            draw_row(theme, rows[static_cast<std::size_t>(i)], i, i == selected, between);
            if (moved && i == selected) ImGui::SetScrollHereY();
        }
        if (rows.empty()) write(theme.regular, theme.text, ImGui::GetCursorScreenPos(), inside, colour::kQuiet, "Nothing here yet");
    }
    ImGui::EndChild();
}

void paint(const Screen &screen, Exchange &between, ImVec2 size) {
    if (screen.page == Screen::Page::None) return;
    const Theme theme = Theme::for_window(size);
    const float width = std::min(std::max(size.x * 0.40f, theme.text * 22.0f), size.x - 2.0f * theme.margin);
    const float foot = theme.small + 14.0f * theme.scale;
    ImGui::SetNextWindowPos({size.x - width - theme.margin, theme.margin});
    // As high as what it shows, up to the window's height: over a race it covers no more than it needs.
    const float gap = kBetweenRows * theme.scale;
    float height = 2.0f * theme.margin + theme.heading + 8.0f * theme.scale + gap + foot + gap;
    if (!screen.crumb.empty()) height += theme.small + 4.0f * theme.scale;
    if (!screen.message.empty()) height += theme.row * 0.8f + gap;
    if (screen.rows.empty()) height += theme.row;
    height += height_of(theme, screen.rows);
    ImGui::SetNextWindowSize({width, std::min(height, size.y - 2.0f * theme.margin)});
    const PanelStyle style(theme);
    if (ImGui::Begin("menu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav)) {
        const float inside = ImGui::GetContentRegionAvail().x;
        draw_heading(theme, screen, inside);
        draw_message(theme, screen, inside);
        paint_rows(theme, screen.rows, screen.selected, static_cast<int>(screen.page), -foot, between);
        draw_foot(theme, screen, inside);
    }
    ImGui::End();
}

}  // namespace gt::ui
