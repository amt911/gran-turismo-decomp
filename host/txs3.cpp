#include "txs3.hpp"

#include <algorithm>
#include <cstring>
#include <optional>

namespace gt::txs3 {
namespace {

constexpr std::uint32_t kMagic = 0x54585333u;  // "3SXT" read little-endian
constexpr std::uint32_t kInfoSize = 0x98u;
constexpr std::uint32_t kImageSize = 0x20u;
constexpr std::uint32_t kPaletteSize = 0x0Cu;

std::uint32_t u32(std::span<const std::uint8_t> f, std::size_t at) {
    std::uint32_t v;
    std::memcpy(&v, f.data() + at, 4);
    return v;
}
std::uint16_t u16(std::span<const std::uint8_t> f, std::size_t at) {
    std::uint16_t v;
    std::memcpy(&v, f.data() + at, 2);
    return v;
}
bool inside(std::span<const std::uint8_t> f, std::uint64_t at, std::uint64_t length) {
    return at <= f.size() && length <= f.size() - at;
}

struct Image {
    std::uint32_t pixels, bytes, width, height;
};
struct Palette {
    std::uint32_t colors, offset;
};

std::optional<std::vector<Texture>> read_set(std::span<const std::uint8_t> f, std::uint32_t at) {
    if (!inside(f, at, 0x40u)) return std::nullopt;
    const std::uint32_t own = u32(f, at + 0x08u);
    if (own > at) return std::nullopt;
    const std::uint64_t origin = at - own;
    const std::uint32_t infos = u16(f, at + 0x14u), images = u16(f, at + 0x16u), palettes = u16(f, at + 0x26u);
    const std::uint64_t info_at = origin + u32(f, at + 0x18u), image_at = origin + u32(f, at + 0x1Cu);
    const std::uint64_t palette_at = origin + u32(f, at + 0x2Cu);
    if (infos == 0u || !inside(f, info_at, std::uint64_t{infos} * kInfoSize) ||
        !inside(f, image_at, std::uint64_t{images} * kImageSize) ||
        !inside(f, palette_at, std::uint64_t{palettes} * kPaletteSize))
        return std::nullopt;

    std::vector<Image> image_list;
    for (std::uint32_t i = 0; i < images; ++i) {
        const std::uint64_t p = image_at + std::uint64_t{i} * kImageSize;
        const std::uint64_t pixels = origin + u32(f, p);
        const std::uint32_t bytes = u32(f, p + 4u);
        if (!inside(f, pixels, bytes)) return std::nullopt;
        image_list.push_back({static_cast<std::uint32_t>(pixels), bytes, u16(f, p + 12u), u16(f, p + 14u)});
    }
    std::vector<Palette> palette_list;
    for (std::uint32_t i = 0; i < palettes; ++i) {
        const std::uint64_t p = palette_at + std::uint64_t{i} * kPaletteSize;
        const std::uint64_t offset = origin + u32(f, p + 4u);
        if (offset > f.size()) return std::nullopt;
        palette_list.push_back({u16(f, p + 2u), static_cast<std::uint32_t>(offset)});
    }

    std::vector<Texture> out;
    for (std::uint32_t i = 0; i < infos; ++i) {
        const std::uint64_t p = info_at + std::uint64_t{i} * kInfoSize;
        Texture t;
        t.set_offset = at;
        // Words 6-16: the GE commands TMAP TSHADE TMODE TPF CLOAD CLUT TFILTER TWRAP TLEVEL TFUNC TEC.
        for (std::uint32_t w = 6; w <= 16; ++w) {
            const std::uint32_t command = u32(f, p + 4u * w);
            const std::uint32_t data = command & 0x00FFFFFFu;
            switch (command >> 24u) {
                case 0xC2u: t.tmode = data; break;
                case 0xC3u: t.tpf = data; break;
                case 0xC4u: t.cload = data; break;
                case 0xC5u: t.clut = data; break;
                default: break;
            }
        }
        // Word 19: level 0's buffer width (bits 0-15), log2 width (16-23), log2 height (24-28).
        const std::uint32_t level0 = u32(f, p + 4u * 19u);
        t.buffer_width = level0 & 0xFFFFu;
        t.dim = (((level0 >> 24u) & 0xFu) << 8u) | ((level0 >> 16u) & 0xFu);
        const auto palette = static_cast<std::int16_t>(u16(f, p + 0x8Au));
        const std::uint16_t image = u16(f, p + 0x8Eu);
        if (image >= image_list.size()) continue;
        t.pixels = image_list[image].pixels;
        t.image_bytes = image_list[image].bytes;
        t.image_width = image_list[image].width;
        t.image_height = image_list[image].height;
        const std::uint32_t format = t.tpf & 0xFu;
        if (format >= 4u && format <= 7u) {  // indexed: CLUT4 CLUT8 CLUT16 CLUT32
            if (palette < 0 || static_cast<std::size_t>(palette) >= palette_list.size()) continue;
            t.has_palette = true;
            t.palette = palette_list[static_cast<std::size_t>(palette)].offset;
            t.palette_colors = palette_list[static_cast<std::size_t>(palette)].colors;
        }
        out.push_back(t);
    }
    return out;
}

}  // namespace

bool is_pack(std::span<const std::uint8_t> file) {
    return file.size() >= 0x50u && std::memcmp(file.data(), "PACL", 4) == 0;
}

std::vector<std::vector<std::uint8_t>> pack_objects(std::span<const std::uint8_t> file) {
    std::vector<std::vector<std::uint8_t>> objects;
    if (!is_pack(file)) return objects;
    const std::uint32_t count = u32(file, 0x3Cu);
    if (count == 0u || !inside(file, 0x40u, std::uint64_t{count} * 0x10u)) return objects;
    struct Section {
        std::uint32_t offset, size;
    };
    std::vector<Section> sections;
    for (std::uint32_t i = 0; i < count; ++i) {
        const Section s{u32(file, 0x40u + 0x10u * i + 8u), u32(file, 0x40u + 0x10u * i + 12u)};
        if (!inside(file, s.offset, s.size)) return objects;
        sections.push_back(s);
    }
    const std::uint64_t base = sections[0].offset, end = base + sections[0].size;
    // The object table runs from section 0's start up to its first object.
    std::vector<std::uint64_t> starts;
    std::uint64_t first = end;
    for (std::uint64_t at = base; at + 4u <= first && at + 4u <= end; at += 4u) {
        const std::uint32_t entry = u32(file, at);
        if (entry == 0u) continue;
        if (base + entry >= end) return objects;
        starts.push_back(base + entry);
        first = std::min(first, base + entry);
    }
    std::sort(starts.begin(), starts.end());
    starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
    std::size_t next_section = 1u;
    for (std::size_t i = 0; i < starts.size(); ++i) {
        const std::uint64_t at = starts[i], room = (i + 1u < starts.size() ? starts[i + 1u] : end) - at;
        if (room < 8u || (std::memcmp(file.data() + at, "3LDM", 4) != 0 && std::memcmp(file.data() + at, "3SXT", 4) != 0))
            continue;
        const std::uint32_t size = u32(file, at + 4u);
        std::vector<std::uint8_t> object(file.begin() + static_cast<std::ptrdiff_t>(at),
                                         file.begin() + static_cast<std::ptrdiff_t>(at + room));
        if (size > room) {
            while (next_section < sections.size() && sections[next_section].size != size - room) ++next_section;
            if (next_section == sections.size()) continue;  // no section holds its tail: left out
            const Section tail = sections[next_section++];
            object.insert(object.end(), file.begin() + tail.offset, file.begin() + tail.offset + tail.size);
        }
        objects.push_back(std::move(object));
    }
    return objects;
}

std::vector<Texture> find_textures(std::span<const std::uint8_t> file) {
    std::vector<Texture> all;
    for (std::size_t at = 0; at + 0x40u <= file.size(); at += 4u) {
        if (u32(file, at) != kMagic) continue;
        if (auto set = read_set(file, static_cast<std::uint32_t>(at))) all.insert(all.end(), set->begin(), set->end());
    }
    return all;
}

}  // namespace gt::txs3
