// For the tests of what Dear ImGui draws: the library without a window, and a picture of what it was asked for.
#pragma once

#include "ui/theme.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include <imgui_impl_null.h>

namespace gt::ui::test {

inline int failures = 0;
inline void check(bool good, const std::string &what) {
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

// What was drawn is made of numbers.
inline void check_places() {
    for (const ImDrawList *list : ImGui::GetDrawData()->CmdLists)
        for (const ImDrawVert &vertex : list->VtxBuffer)
            if (!std::isfinite(vertex.pos.x) || !std::isfinite(vertex.pos.y)) return check(false, "a place that is no number");
}

// A simple drawing of what the library asks for: enough to see a page.
inline void write_picture(const char *file, int width, int height) {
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

}  // namespace gt::ui::test
