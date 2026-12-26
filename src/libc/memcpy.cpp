// memcpy from the C library statically linked into GT's executable.
//
// Runtime 0x08B79A88 (ELF vaddr 0x375A88), 182 callers. Name evidence: behaviour — copies a2 bytes
// from a1 to a0 forwards and returns a0.
//
// The copy order is reproduced chunk by chunk, because it is observable when the buffers overlap:
//   - both pointers word-aligned: 16-byte blocks (all four words read, then written), then whole
//     words, then single bytes;
//   - otherwise: unaligned words (lwl/lwr then swl/swr), then single bytes. The count is signed in
//     this path (count / 4 words, count % 4 bytes).
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// memcpy from the C library statically linked into GT's executable: copies count bytes from from to dest forwards and returns dest.
// Runtime 0x08B79A88 (ELF vaddr 0x375A88), 182 callers. Name evidence: behaviour.
// The copy order is reproduced chunk by chunk, because it is observable when the buffers overlap:
//   - both pointers word-aligned: 16-byte blocks (all four words read, then written), then whole
//     words, then single bytes;
//   - otherwise: unaligned words (lwl/lwr then swl/swr), then single bytes. The count is signed in
//     this path (count / 4 words, count % 4 bytes).
GT_FUNCTION(0x08B79A88u, gt_libc_memcpy, Word, (Game &game, u32 dest, u32 from, u32 count)) {
    u32 to = dest;
    if (((to | from) & 3u) == 0u) {
        for (u32 block = 0; block < (count >> 4u); ++block, to += 16u, from += 16u) {
            const u32 words[4]{word(game, from), word(game, from + 4u), word(game, from + 8u), word(game, from + 12u)};
            for (u32 i = 0; i < 4u; ++i) put(game, to + 4u * i, words[i]);
        }
        for (u32 index = 0; index < ((count & 0xFu) >> 2u); ++index, to += 4u, from += 4u)
            put(game, to, word(game, from));
        for (u32 i = 0; i < (count & 3u); ++i) put8(game, to + i, u8_at(game, from + i));
    } else {
        const s32 signed_count = static_cast<s32>(count);
        for (s32 index = 0; index < signed_count / 4; ++index, to += 4u, from += 4u) {
            u8 bytes[4];
            for (u32 i = 0; i < 4u; ++i) bytes[i] = static_cast<u8>(u8_at(game, from + i));
            for (u32 i = 0; i < 4u; ++i) put8(game, to + i, bytes[i]);
        }
        for (s32 i = 0; i < signed_count % 4; ++i)
            put8(game, to + static_cast<u32>(i), u8_at(game, from + static_cast<u32>(i)));
    }
    return dest;
}

} // namespace gt::game
