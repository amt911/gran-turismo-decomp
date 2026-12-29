// The record of what the graphics card gets (host/draw_log.hpp).
#include "draw_log.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {
int failures = 0;
void check(bool condition, const std::string &what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

struct Picture {
    std::vector<lcs::GeGpuBatch> draws;
    std::vector<lcs::GeGpuUploadVertex> vertices;
    std::vector<std::uint32_t> indices;
};
Picture picture() {
    Picture p;
    p.draws.resize(2);
    p.draws[0].vertex_count = 3u;
    p.draws[0].draw.texture_address = 0x04110000u;
    p.draws[1].first_vertex = 3u;
    p.draws[1].hardware_transform = true;
    p.vertices.resize(6);
    p.vertices[4].x = 1.5f;
    p.indices = {0u, 1u, 2u};
    return p;
}
std::string record(const std::vector<Picture> &pictures, long long full = -1) {
    std::FILE *file = std::tmpfile();
    gt::DrawLog log(file, full);
    std::uint64_t vblank = 100u;
    for (const Picture &p : pictures) log.add(vblank++, p.draws, p.vertices, p.indices);
    std::string text(static_cast<std::size_t>(std::ftell(file)), '\0');
    std::rewind(file);
    text.resize(std::fread(text.data(), 1u, text.size(), file));
    std::fclose(file);
    return text;
}
std::string word_after(const std::string &line, const std::string &name) {
    const std::size_t at = line.find(name + " ") + name.size() + 1u;
    const std::size_t hash = line.find(' ', at) + 1u;  // the number, and then its hash
    return line.substr(hash, line.find_first_of(" \n", hash) - hash);
}

// Each byte of T changed, one at a time: if the two are different for C++, their hashes are too. So no field can be left out, now or when one is added.
template <class T, class Place>
void every_byte_counts(const char *name, Place place) {
    const lcs::GeGpuBatch first{};
    const std::uint64_t before = gt::hash_of(first);
    std::size_t fields = 0u;
    for (std::size_t i = 0; i != sizeof(T); ++i) {
        lcs::GeGpuBatch other{};
        T &part = place(other);
        reinterpret_cast<unsigned char *>(&part)[i] ^= 1u;
        lcs::GeGpuBatch same = first;
        if (part == place(same)) {
            check(gt::hash_of(other) == before, std::string(name) + ": padding changes the hash, byte " + std::to_string(i));
            continue;
        }
        ++fields;
        check(gt::hash_of(other) != before, std::string(name) + ": byte " + std::to_string(i) + " is not in the hash");
    }
    check(fields > 100u, std::string(name) + ": hardly anything was compared");
}
} // namespace

int main() {
    const Picture base = picture();
    const std::string line = record({base});
    check(line.starts_with("0 vblank 100 draws 2 ") && line.ends_with("\n"), "one line for a picture: " + line);
    check(line == record({base}), "the same picture has the same line");
    const std::string draws = word_after(line, "draws"), vertices = word_after(line, "vertices"), indices = word_after(line, "indices");
    check(draws.size() == 16u && vertices.size() == 16u && indices.size() == 16u, "three hashes of 64 bits: " + line);

    Picture other = base;
    other.draws[1].draw.blend_enabled = true;
    std::string changed = record({other});
    check(word_after(changed, "draws") != draws && word_after(changed, "vertices") == vertices && word_after(changed, "indices") == indices, "a field of a draw changes only its hash");
    other = base;
    other.vertices[5].rgba ^= 1u;
    changed = record({other});
    check(word_after(changed, "draws") == draws && word_after(changed, "vertices") != vertices && word_after(changed, "indices") == indices, "one bit of a colour changes only the hash of the vertices");
    other = base;
    other.indices[2] = 3u;
    changed = record({other});
    check(word_after(changed, "draws") == draws && word_after(changed, "vertices") == vertices && word_after(changed, "indices") != indices, "an index changes only its hash");

    const std::string three = record({base, Picture{}, base});
    check(three.find("\n1 vblank 101 draws 0 ") != std::string::npos, "a picture without draws has its line: " + three);
    check(three.find("\n2 vblank 102 draws 2 ") != std::string::npos, "and the next one goes on counting");

    const std::string full = record({base, base}, 1);
    check(full.find("\n    draw 1:") > full.find("\n1 vblank") && full.find("\n    draw 1:") != std::string::npos, "the picture that was asked for is written in full");
    check(full.find("texture_address 04110000") != std::string::npos, "a draw is written with the names of its fields");
    check(full.find("\n    vertex 4: 3FC00000 ") != std::string::npos, "a vertex is written with the bits of its numbers");
    check(full.find("\n    draw 0:") > full.find("\n1 vblank"), "and only that one");

    every_byte_counts<lcs::GeGpuDrawDescriptor>("the draw", [](lcs::GeGpuBatch &b) -> lcs::GeGpuDrawDescriptor & { return b.draw; });
    every_byte_counts<lcs::GeGpuHardwareTransform>("its transform", [](lcs::GeGpuBatch &b) -> lcs::GeGpuHardwareTransform & { return b.transform; });
    every_byte_counts<lcs::GeGpuBatch>("the rest", [](lcs::GeGpuBatch &b) -> lcs::GeGpuBatch & { return b; });
    if (failures == 0) std::puts("draw_log: ok");
    return failures == 0 ? 0 : 1;
}
