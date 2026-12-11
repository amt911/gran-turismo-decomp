// PPSSPP 1.20.4 texture pack names (host/texture_name.hpp). The rules come from PPSSPP's source; whether our names
// match PPSSPP's real dumps is checked end to end by tools/texture_dump_check.sh.
#include "texture_name.hpp"

#define XXH_INLINE_ALL
#include "xxhash.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

using namespace gt::texture_name;

void xxhash_is_the_reference_one() {
    // Reference values from the xxHash specification (empty input, seed 0).
    check(XXH64("", 0, 0) == 0xEF46DB3751D8E999ull, "XXH64 of nothing");
    check(XXH32("", 0, 0) == 0x02CC5D05u, "XXH32 of nothing");
}

void clut_load_sizes() {
    check(clut_load_bytes(0x01) == 32, "one block");
    check(clut_load_bytes(0x3F) == 0x3F * 32, "63 blocks");
    check(clut_load_bytes(0x40) == 0x40 * 32, "0x40 is 64 blocks (Misshitsu no Sacrifice)");
    check(clut_load_bytes(0x7F) == 0x3F * 32, "0x7F keeps the low 6 bits");
    check(clut_load_bytes(0x41) == 32, "0x41 keeps the low 6 bits");
}

void clut_loads_and_hash() {
    ClutState state;
    std::vector<std::uint8_t> palette(64);
    for (std::size_t i = 0; i < palette.size(); ++i) palette[i] = static_cast<std::uint8_t>(i + 1);

    load_clut(state, palette.data(), 64, 64);
    check(state.total_bytes == 64 && state.max_bytes == 64, "a 64-byte load");
    load_clut(state, palette.data(), 32, 32);
    check(state.total_bytes == 32 && state.max_bytes == 64, "a smaller load keeps the largest size");
    load_clut(state, nullptr, 0, 0);
    check(state.total_bytes == 32, "a load of nothing changes nothing");

    // 16-bit palette, start index 0: hash the last load's 32 bytes; the command word is XORed in.
    const std::uint32_t c5 = 0x00FF00u | 1u;  // mask 0xFF, 16-bit 5551
    check(clut_hash(state, c5) == (XXH32(state.raw.data(), 32, 0xC0108888u) ^ (0xC5000000u | c5)),
          "palette hash over the last load");
    // Start index 1 (16 entries of 2 bytes) adds 32 bytes, up to the largest load.
    const std::uint32_t c5_start = c5 | (1u << 16u);
    check(clut_hash(state, c5_start) == (XXH32(state.raw.data(), 64, 0xC0108888u) ^ (0xC5000000u | c5_start)),
          "the start index widens the hashed bytes");
    // 32-bit palette, start index 1: 16 entries of 4 bytes = 64 more, capped at the largest load (64).
    const std::uint32_t c5_32 = 0x00FF00u | 3u | (1u << 16u);
    check(clut_hash(state, c5_32) == (XXH32(state.raw.data(), 64, 0xC0108888u) ^ (0xC5000000u | c5_32)),
          "capped at the largest load");

    // Bytes past readable memory read as zero.
    load_clut(state, palette.data(), 8, 32);
    bool zeros = true;
    for (int i = 8; i < 32; ++i) zeros = zeros && state.raw[i] == 0;
    check(zeros && state.raw[0] == 1, "past readable memory is zero");
}

void texture_hashes() {
    std::vector<std::uint8_t> memory(64 * 1024);
    for (std::size_t i = 0; i < memory.size(); ++i) memory[i] = static_cast<std::uint8_t>(i * 7 + 3);

    // CLUT8 64x32, buffer width 64: contiguous, 64 * 32 bytes.
    const std::uint32_t dim = 0x506;  // w = 1 << 6, h = 1 << 5
    check(texture_hash_span(64, dim, 5) == 64 * 32, "contiguous span");
    check(texture_hash(memory.data(), memory.size(), 64, dim, 5) ==
              static_cast<std::uint32_t>(XXH64(memory.data(), 64 * 32, 0xBACD7814u)),
          "contiguous hash");

    // 5650 16x4 in a 32-texel buffer: rows of 32 bytes every 64 bytes.
    const std::uint32_t dim16 = 0x204;
    check(texture_hash_span(32, dim16, 0) == 3 * 64 + 32, "row span");
    std::uint32_t expected = 0;
    for (int y = 0; y < 4; ++y)
        expected = (expected * 11u) ^ static_cast<std::uint32_t>(XXH64(memory.data() + y * 64, 32, 0xBACD7814u));
    check(texture_hash(memory.data(), memory.size(), 32, dim16, 0) == expected, "row hash");

    // Buffer width 0 means 16 bytes' worth: CLUT4 -> 32 texels, so a 16x8 CLUT4 texture hashes rows.
    check(texture_hash_span(0, 0x304, 4) == 7 * 16 + 8, "CLUT4 buffer width 0 is 32 texels");
    // The 16-byte alignment drops low bits of the buffer width: CLUT8 width 20 -> 16.
    check(texture_hash_span(20, 0x304, 5) == 16 * 8, "CLUT8 width 20 is aligned down to 16");

    // Not enough readable memory: PPSSPP gives 0.
    check(texture_hash(memory.data(), 100, 64, dim, 5) == 0u, "short memory hashes to 0");
    check(texture_hash(nullptr, 0, 64, dim, 5) == 0u, "no memory hashes to 0");

    // 512 tall, drawn in 2D: PPSSPP hashes 272 rows (maxSeenV); in 3D, all 512.
    std::vector<std::uint8_t> big(512 * 512);
    for (std::size_t i = 0; i < big.size(); ++i) big[i] = static_cast<std::uint8_t>(i * 13 + 1);
    check(max_seen_v(0x909, true) == 272 && max_seen_v(0x909, false) == 512 && max_seen_v(0x808, true) == 0,
          "maxSeenV only for 512 and taller");
    check(texture_hash(big.data(), big.size(), 512, 0x909, 5, 272) ==
              static_cast<std::uint32_t>(XXH64(big.data(), 512 * 272, 0xBACD7814u)),
          "2D 512-tall hashes 272 rows");
    check(texture_hash(big.data(), big.size(), 512, 0x909, 5, 512) ==
              static_cast<std::uint32_t>(XXH64(big.data(), 512 * 512, 0xBACD7814u)),
          "3D 512-tall hashes every row");

    check(texture_format(0x3) == 3 && texture_format(0xB) == 0 && texture_format(0xF) == 0, "formats 11-15 are 5650");
}

void names() {
    check(file_stem(0x808, 5, 0x12345678u, 0xDEADBEEFu) == std::string("00000000") + "12345e70" + "deadbeef",
          "indexed: dim XOR palette hash");
    check(file_stem(0x808, 3, 0x12345678u, 0x0000BEEFu) == "000000000000080800" "00beef",
          "direct colour: dim alone");
    check(file_stem(0xF0F808, 8, 0, 1) == "00000000000008080000" "0001", "dim keeps 0xF0F only");
}

}  // namespace

int main() {
    xxhash_is_the_reference_one();
    clut_load_sizes();
    clut_loads_and_hash();
    texture_hashes();
    names();
    if (failures == 0) std::puts("texture_name: all checks passed");
    return failures == 0 ? 0 : 1;
}
