#include "texture_coverage.hpp"

#include <algorithm>
#include <cmath>

namespace gt::texture_coverage {

Mask::Mask(std::uint32_t width, std::uint32_t height)
    : width_(width), height_(height), covered_(std::size_t{width} * height, 0u) {}

bool Mask::mark(const std::array<float, 4> &rect) {
    for (const float value : rect)
        if (std::isnan(value)) return mark_all();
    const float w = static_cast<float>(width_), h = static_cast<float>(height_);
    if (rect[0] < -1.0f || rect[1] < -1.0f || rect[2] > w + 1.0f || rect[3] > h + 1.0f) return mark_all();
    if (width_ == 0u || height_ == 0u) return false;
    const auto first = [](float value) { return std::max(0l, static_cast<long>(std::floor(value)) - 1l); };
    const auto last = [](float value, std::uint32_t size) {
        return std::min(static_cast<long>(size) - 1l, static_cast<long>(std::ceil(value)));
    };
    const long x0 = first(rect[0]), y0 = first(rect[1]);
    const long x1 = last(rect[2], width_), y1 = last(rect[3], height_);
    const std::size_t before = marked_;
    for (long y = y0; y <= y1; ++y)
        for (long x = x0; x <= x1; ++x) {
            std::uint8_t &texel = covered_[static_cast<std::size_t>(y) * width_ + static_cast<std::size_t>(x)];
            if (texel == 0u) {
                texel = 1u;
                ++marked_;
            }
        }
    return marked_ != before;
}

bool Mask::mark_all() {
    if (full()) return false;
    std::fill(covered_.begin(), covered_.end(), std::uint8_t{1});
    marked_ = covered_.size();
    return true;
}

void Mask::apply(std::span<std::byte> rgba8) const {
    if (full()) return;
    const std::size_t texels = std::min(covered_.size(), rgba8.size() / 4u);
    for (std::size_t i = 0; i < texels; ++i)
        if (covered_[i] == 0u) std::fill_n(rgba8.begin() + static_cast<std::ptrdiff_t>(i * 4u), 4, std::byte{0});
}

}  // namespace gt::texture_coverage
