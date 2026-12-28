// The header of a film made for the tests, field by field: no game data.
#pragma once

#include <cstdint>
#include <vector>

inline void put_be32(std::vector<std::uint8_t> &b, std::size_t at, std::uint32_t v) {
    b[at] = static_cast<std::uint8_t>(v >> 24u);
    b[at + 1u] = static_cast<std::uint8_t>(v >> 16u);
    b[at + 2u] = static_cast<std::uint8_t>(v >> 8u);
    b[at + 3u] = static_cast<std::uint8_t>(v);
}

// One AVC stream (480x272, 3 EP entries at 0x100) and one ATRAC stream.
inline std::vector<std::uint8_t> sample_header() {
    std::vector<std::uint8_t> b(2048u, 0u);
    b[0] = 'P'; b[1] = 'S'; b[2] = 'M'; b[3] = 'F';
    b[4] = '0'; b[5] = '0'; b[6] = '1'; b[7] = '5';
    put_be32(b, 0x08u, 0x800u);      // stream data offset
    put_be32(b, 0x0Cu, 0x123000u);   // stream data size
    b[0x54u + 5u] = 0x90u;           // first timestamp: 90000 = 0x015F90
    b[0x54u + 4u] = 0x5Fu;
    b[0x54u + 3u] = 0x01u;
    b[0x5Au + 5u] = 0x90u;           // last timestamp: 0x0A0000 + 0x90
    b[0x5Au + 3u] = 0x0Au;
    b[0x80u] = 0u; b[0x81u] = 2u;    // two streams
    const std::size_t video = 0x82u;
    b[video] = 0xE0u;
    put_be32(b, video + 4u, 0x100u); // EP map offset
    put_be32(b, video + 8u, 3u);     // EP entries
    b[video + 12u] = 480u / 16u;
    b[video + 13u] = 272u / 16u;
    const std::size_t audio = 0x92u;
    b[audio] = 0xBDu;
    b[audio + 1u] = 0x00u;           // ATRAC, channel 0
    b[audio + 14u] = 2u;
    b[audio + 15u] = 2u;
    for (std::uint32_t i = 0; i < 3u; ++i) {  // EP map: index, pic offset, pts, offset
        const std::size_t at = 0x100u + 10u * i;
        b[at] = static_cast<std::uint8_t>(i);
        b[at + 1u] = static_cast<std::uint8_t>(0x10u + i);
        put_be32(b, at + 2u, 90000u + 45000u * i);
        put_be32(b, at + 6u, 0x800u * i);
    }
    return b;
}
