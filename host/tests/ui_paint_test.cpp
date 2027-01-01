// The pages of the menus (host/ui/paint.hpp), drawn without a window. Dear ImGui's own assertions are on here: one that fails ends the test.
// `ui_paint_tests FONTS FILE.ppm [WIDTH HEIGHT]` writes a picture of a page, to look at it.
#include "ui/paint.hpp"
#include "ui/theme.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include <imgui_impl_null.h>

using namespace gt::ui;
using gt::MenuKey;

namespace {

int failures = 0;
void check(bool good, const std::string &what) {
    if (good) return;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    ++failures;
}

struct Library {
    explicit Library(const std::filesystem::path &fonts) {
        ImGui::CreateContext();
        ImGui::GetIO().IniFilename = nullptr;
        has_fonts = load_fonts(fonts);
        ImGui_ImplNull_Init();
    }
    ~Library() {
        ImGui_ImplNull_Shutdown();
        ImGui::DestroyContext();
    }
    bool has_fonts = false;
};

// One picture. What is drawn stays inside the window, and is made of numbers.
void frame(const Screen &screen, Exchange &between, ImVec2 size) {
    ImGui_ImplNull_NewFrame();
    ImGui::GetIO().DisplaySize = size;
    ImGui::NewFrame();
    paint(screen, between, size);
    ImGui::Render();
    for (const ImDrawList *list : ImGui::GetDrawData()->CmdLists)
        for (const ImDrawVert &vertex : list->VtxBuffer)
            if (!std::isfinite(vertex.pos.x) || !std::isfinite(vertex.pos.y)) return check(false, "a place that is no number");
}

Row row(RowKind kind, std::string label, std::string value = {}, std::string hint = {}) {
    Row made;
    made.kind = kind, made.label = std::move(label), made.value = std::move(value), made.hint = std::move(hint);
    return made;
}

Screen example() {
    Screen screen;
    screen.page = Screen::Page::Device, screen.title = "Cheats", screen.crumb = "Cheats > Race", screen.binding = "SELECT + START | F7";
    screen.rows = {row(RowKind::Submenu, "Money"), row(RowKind::Toggle, "Nitro", "ON"), row(RowKind::Toggle, "Slow motion", "OFF"), row(RowKind::Choice, "Weather", "Rain"),
                   row(RowKind::Percent, "Grip", "70%"), row(RowKind::Chip, "Reset the car", "L + Triangle"), row(RowKind::Pill, "Rollover", "ERROR", "0.3.1: made for a newer version"),
                   row(RowKind::Text, "Speed", "212 km/h")};
    screen.rows[1].on = true, screen.rows[4].percent = 70, screen.rows[6].tone = Tone::Red;
    screen.selected = 3, screen.position = 4, screen.count = 8;
    return screen;
}

// Presses the mouse at `at`, and gives what came out.
std::vector<Act> click(const Screen &screen, Exchange &between, ImVec2 size, ImVec2 at) {
    ImGui::GetIO().AddMousePosEvent(at.x, at.y);
    frame(screen, between, size), frame(screen, between, size);
    ImGui::GetIO().AddMouseButtonEvent(0, true), frame(screen, between, size);
    ImGui::GetIO().AddMouseButtonEvent(0, false), frame(screen, between, size);
    ImGui::GetIO().AddMousePosEvent(-FLT_MAX, -FLT_MAX), frame(screen, between, size);
    return between.take();
}

// Every act that comes out of clicks down the column `x`, each once.
std::vector<Act> acts_down(const Screen &screen, Exchange &between, ImVec2 size, float x) {
    std::vector<Act> all;
    for (float y = 10.0f; y < size.y; y += 14.0f)
        for (const Act &act : click(screen, between, size, {x, y}))
            if (std::find(all.begin(), all.end(), act) == all.end()) all.push_back(act);
    return all;
}

// A simple drawing of what the library asks for: enough to see a page.
void write_picture(const char *file, int width, int height) {
    std::vector<float> pixels(static_cast<std::size_t>(width * height) * 3u, 90.0f);
    const ImDrawData &data = *ImGui::GetDrawData();
    for (const ImDrawList *list : data.CmdLists)
        for (const ImDrawCmd &command : list->CmdBuffer) {
            const ImTextureData *texture = command.TexRef._TexData;
            for (unsigned first = 0; first + 2 < command.ElemCount; first += 3) {
                const ImDrawVert *v[3];
                for (unsigned k = 0; k < 3; ++k) v[k] = &list->VtxBuffer[static_cast<int>(command.VtxOffset + list->IdxBuffer[static_cast<int>(command.IdxOffset + first + k)])];
                const float area = (v[1]->pos.x - v[0]->pos.x) * (v[2]->pos.y - v[0]->pos.y) - (v[2]->pos.x - v[0]->pos.x) * (v[1]->pos.y - v[0]->pos.y);
                if (area == 0.0f) continue;
                const auto low = [&](float a, float b, float c, float d) { return static_cast<int>(std::floor(std::max(std::min({a, b, c}), d))); };
                const auto high = [&](float a, float b, float c, float d) { return static_cast<int>(std::ceil(std::min(std::max({a, b, c}), d))); };
                for (int y = low(v[0]->pos.y, v[1]->pos.y, v[2]->pos.y, std::max(0.0f, command.ClipRect.y)); y < high(v[0]->pos.y, v[1]->pos.y, v[2]->pos.y, std::min<float>(static_cast<float>(height), command.ClipRect.w)); ++y)
                    for (int x = low(v[0]->pos.x, v[1]->pos.x, v[2]->pos.x, std::max(0.0f, command.ClipRect.x)); x < high(v[0]->pos.x, v[1]->pos.x, v[2]->pos.x, std::min<float>(static_cast<float>(width), command.ClipRect.z)); ++x) {
                        const float px = static_cast<float>(x) + 0.5f, py = static_cast<float>(y) + 0.5f;
                        float part[3];
                        bool inside = true;
                        for (int k = 0; k < 3; ++k) {
                            const ImVec2 a = v[(k + 1) % 3]->pos, b = v[(k + 2) % 3]->pos;
                            part[k] = ((b.x - a.x) * (py - a.y) - (b.y - a.y) * (px - a.x)) / area;
                            // A side that two triangles share belongs to one of them.
                            const bool mine = (b.y - a.y) * area < 0.0f || (b.y == a.y && (b.x - a.x) * area > 0.0f);
                            inside = inside && (part[k] > 0.0f || (part[k] == 0.0f && mine));
                        }
                        if (!inside) continue;
                        float colour[4]{}, u = 0.0f, w = 0.0f;
                        for (int k = 0; k < 3; ++k) {
                            for (int c = 0; c < 4; ++c) colour[c] += part[k] * static_cast<float>(v[k]->col >> (8 * c) & 0xFFu);
                            u += part[k] * v[k]->uv.x, w += part[k] * v[k]->uv.y;
                        }
                        if (texture != nullptr && texture->Pixels != nullptr) {
                            const int tx = std::clamp(static_cast<int>(u * static_cast<float>(texture->Width)), 0, texture->Width - 1), ty = std::clamp(static_cast<int>(w * static_cast<float>(texture->Height)), 0, texture->Height - 1);
                            const unsigned char *texel = texture->Pixels + (ty * texture->Width + tx) * texture->BytesPerPixel;
                            colour[3] *= static_cast<float>(texel[texture->BytesPerPixel - 1]) / 255.0f;
                        }
                        float *pixel = &pixels[static_cast<std::size_t>(y * width + x) * 3u];
                        for (int c = 0; c < 3; ++c) pixel[c] += (colour[c] - pixel[c]) * colour[3] / 255.0f;
                    }
            }
        }
    std::FILE *out = std::fopen(file, "wb");
    std::fprintf(out, "P6\n%d %d\n255\n", width, height);
    for (float value : pixels) std::fputc(static_cast<int>(value), out);
    std::fclose(out);
}

}  // namespace

int main(int argc, char **argv) {
    const std::filesystem::path fonts = argc > 1 ? argv[1] : "";
    Library library(fonts);
    Exchange between;
    if (argc > 2) {
        const int width = argc > 4 ? std::atoi(argv[3]) : 1920, height = argc > 4 ? std::atoi(argv[4]) : 1080;
        const ImVec2 size(static_cast<float>(width), static_cast<float>(height));
        Screen screen = example();
        if (argc > 5) screen.message = "Refused: F7 opens this menu", screen.message_is_error = true;
        for (int i = 0; i < 3; ++i) frame(screen, between, size);
        write_picture(argv[2], width, height);
        return 0;
    }

    const ImVec2 hd(1920.0f, 1080.0f);
    frame({}, between, hd);
    check(ImGui::GetDrawData()->TotalVtxCount == 0, "nothing is drawn with the menus closed");
    for (const ImVec2 size : {ImVec2(640.0f, 360.0f), hd, ImVec2(3840.0f, 2160.0f), ImVec2(300.0f, 900.0f)})
        for (const Screen::Page page : {Screen::Page::Device, Screen::Page::Mods, Screen::Page::Settings})
            for (const int rows : {0, 1, 200}) {
                Screen screen = example();
                screen.page = page, screen.rows.resize(static_cast<std::size_t>(rows), row(RowKind::Toggle, std::string(500u, 'W'), "ON", std::string(500u, 'i')));
                screen.title = std::string(500u, 'M'), screen.message = std::string(500u, 'm'), screen.selected = rows - 1, screen.capturing = rows == 1;
                frame(screen, between, size), frame(screen, between, size);
                check(ImGui::GetDrawData()->TotalVtxCount > 0, "a page is drawn");
            }

    const Screen screen = example();
    // By the left of the panel every row is chosen, in order; the values of those that are adjusted go down and up.
    std::vector<Act> wanted;
    for (int i = 0; i < 8; ++i) wanted.push_back({MenuKey::Activate, i});
    check(acts_down(screen, between, hd, 1220.0f) == wanted, "a click chooses its row");
    const std::vector<Act> right = acts_down(screen, between, hd, 1850.0f), left = acts_down(screen, between, hd, 1775.0f);
    check(std::find(right.begin(), right.end(), Act{MenuKey::Right, 3}) != right.end() && std::find(right.begin(), right.end(), Act{MenuKey::Right, 4}) != right.end(), "the right of a value adds");
    check(std::find(left.begin(), left.end(), Act{MenuKey::Left, 3}) != left.end(), "its left takes away");
    check(acts_down(screen, between, hd, 400.0f).empty(), "a click outside is none of the menu's");

    // The cursor is always seen, also in a long list: a click where it is drawn is a click on it.
    Screen many = example();
    many.rows.assign(200u, row(RowKind::Toggle, "One of many", "OFF"));
    for (const int selected : {199, 100, 0}) {
        many.selected = selected;
        frame(many, between, hd), frame(many, between, hd), frame(many, between, hd);
        const std::vector<Act> acts = acts_down(many, between, hd, 1220.0f);
        check(std::find(acts.begin(), acts.end(), Act{MenuKey::Activate, selected}) != acts.end(), "the cursor is seen at " + std::to_string(selected));
    }

    if (failures == 0) std::printf("ui_paint tests passed (%s)\n", library.has_fonts ? "Barlow" : "the library's font");
    return failures != 0;
}
