// A list that copies a texture into the chip's memory, and the sizes and levels in the block of a texture.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

// PspLists_make_palette_copies(a0, a1, bytes, count): writes a command run into the graphics library's display list (pointer D_08D6CE5C): n = (bytes + 3) & ~3 rounded to words / 4; D_08D6CDE4 = the list pointer + 8; each of the `count` entries stores the words {0xEB000000 | (offset & 0x3FF), 0xEC000000 | ((i & 0x3FF) << 10), 0xEE000000 | ((n - 1) & 0x3FF), 0xEA000000} at the list pointer + 8 + 16 * i
// (the offset grows by n); a jump word {0x10000000 | (end >> 24) << 16, 0x08000000 | (end & 0xFFFFFF)} opens the run and 0x0B000000 closes it; D_08D6CE5C = end. Then PspLists_set_texture(0, a0, 4, 0x40), func_08B55860(a1, 3, 0x10), PspLists_set_texture_size(0, 0x20, 0x20), PspLists_set_texture_offset(0.0f, 0.0f), PspLists_set_texture_scale(n0 * D_08CB6198, count * D_08CB6198) with the float of `bytes` rounded and of `count`, ten PspLists_set_texture_option(state, value) calls and a tail call to PspLists_send_pending.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `const u32 words = static_cast<u32>(signed_of(signed_of(aligned) < 0 ? aligned + 3u : align`; `if (signed_of(count) > 0)`
GT_FUNCTION(0x08B544B0u, PspLists_make_palette_copies, Void, (Game &game, u32 target, u32 second, u32 bytes, u32 count)) {
    GT_FRAME(0x10u);
    const u32 aligned = (bytes + 3u) & ~3u;  // s0
    const Ptr<render::List> list = render_state->list;   // t3
    const u32 words = static_cast<u32>(signed_of(signed_of(aligned) < 0 ? aligned + 3u : aligned) >> 2);  // bytes
    g_08D6CDE4 = list + 8u;
    u32 offset = 3u;       // t0
    u32 closing = 2u;      // v0
    if (signed_of(count) > 0) {
        u32 at = list;       // a1
        u32 position = 0u;   // t0
        for (u32 i = 0u; i != count; ++i, at += 0x10u) {
            put(game, at + 8u, render::command(Command::CopyFromPlace, position & 0x3FFu));
            put(game, at + 0xCu, render::command(Command::CopyToPlace, (i & 0x3FFu) << 10u));
            position += words;
            put(game, at + 0x10u, render::command(Command::CopySize, (words - 1u) & 0x3FFu));
            put(game, at + 0x14u, render::command(Command::CopyStart));
        }
        offset = (count << 2) + 3u;
        closing = (count << 2) + 2u;
    }
    const u32 end = list + (offset << 2);  // t0
    list->word[closing] = render::command(Command::Return);
    list->word[1u] = render::command(Command::Jump, end);
    list->word[0u] = render::base_of(end);
    render_state->list = end;  // the delay slot of the jal
    PspLists_set_texture(game, 0u, target, 4u, 0x40u);
    func_08B55860(game, second, 3u, 0x10u);
    PspLists_set_texture_size(game, 0u, 0x20u, 0x20u);
    PspLists_set_texture_offset(game, 0.0f, 0.0f);
    const float scale = g_08CB6198;
    const float aligned_byte_count = static_cast<float>(signed_of(aligned)), copy_count = static_cast<float>(signed_of(count));
    PspLists_set_texture_scale(game, hot::psp_mul(aligned_byte_count, scale), hot::psp_mul(copy_count, scale));
    for (const auto [state, value] : {std::pair<u32, u32>{9u, 0u}, {0xDu, 0u}, {8u, 0u}, {0x10u, 0u}, {0xEu, 0u}, {0xFu, 0xFFu}, {5u, 1u}, {6u, 1u}, {4u, 1u}, {3u, 1u}})
        PspLists_set_texture_option(game, state, value);
    PspLists_send_pending(game);
}

// PspLists_copy_palettes(a0, a1): appends seven command words to the list: 0xB2/0xB3 and 0xB4/0xB5 pairs carrying a0 and a1 (24 low bits in the first of each
// pair, the top byte of the argument in bits 16-23 of the second, 0x100 and 0x10 in the low bits), 0x10 / 0x0A words built from the word at 0x08D6CDE4
// (top byte, low 24 bits) and the terminating 0xCC000000. v0 = 0xCC000000, v1 = the new write pointer.
// Branches the routes do not take (checked against the asm by hand): none, the function is straight-line.
GT_FUNCTION(0x08B54694u, PspLists_copy_palettes, Void, (Game &game, u32 from, u32 to)) {
    const u32 copy_list = g_08D6CDE4;
    const Ptr<render::List> list = render_state->list;
    const u32 second = render::command(Command::CopyFromWidth, ((from >> 24) << 16) | 0x100u);
    const u32 fourth = render::command(Command::CopyToWidth, ((to >> 24) << 16) | 0x10u);
    const u32 fifth = render::base_of(copy_list);
    const u32 sixth = render::command(Command::Call, copy_list);
    const u32 first = render::command(Command::CopyFrom, from);
    const u32 third = render::command(Command::CopyTo, to);
    list->word[0] = first;
    list->word[1] = second;
    list->word[2] = third;
    list->word[3] = fourth;
    list->word[4] = fifth;
    list->word[5] = sixth;
    list->word[6] = render::command(Command::TextureSync);
    render_state->list = list + 0x1Cu;
}

GT_FUNCTION(0x08B54720u, func_08B54720, Void, (Game &game, Ptr<Object_08B54720> self, u32 value)) {
    self->f24 = value;
}

GT_FUNCTION(0x08B54728u, func_08B54728, Word, (Game &game, Ptr<Object_08B54720> self)) {
    return self->f24;
}

// func_08B54730(table, index, width, height): the two bytes at table + index * 8 + 0x4E / 0x4F get 32 - clz(width - 1) and 32 - clz(height - 1) (the bit lengths of the
// last values). v0 = the first byte.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B54730u, func_08B54730, Void, (Game &game, Ptr<Object_08B52308> self, u32 buffer, u32 width, u32 height)) {
    const u32 low = 32u - static_cast<u32>(std::countl_zero(width - 1u));
    const u32 high = 32u - static_cast<u32>(std::countl_zero(height - 1u));
    self->f48[buffer].f7 = static_cast<u8>(high);
    self->f48[buffer].f6 = static_cast<u8>(low);
}

// func_08B54760(table, a, b): for entries 0 to 7 (8 bytes each) the bytes +78 and +79 take the bit lengths of a - 1 and b - 1
// (32 - clz), each decreasing by one per entry down to 0. Leaves the last (length - 1) values in v0 and v1.
GT_FUNCTION(0x08B54760u, func_08B54760, Void, (Game &game, u32 entry, u32 width, u32 height)) {
    auto first = static_cast<s32>(32 - std::countl_zero(width - 1u));
    auto second = static_cast<s32>(32 - std::countl_zero(height - 1u));
    for (int i = 0; i < 8; ++i) {
        put8(game, entry + 78u, static_cast<u8>(first));
        put8(game, entry + 79u, static_cast<u8>(second));
        first = first - 1 > 0 ? first - 1 : 0;
        second = second - 1 > 0 ? second - 1 : 0;
        entry += 8u;
    }
}

// Initialises the object at a0: the float 0x08CB619C at +8 and +0xC, zero words at +0, +0x10 and +0x14, the words i << 24 for
// i = 0xC0..0xCA at +0x18 onwards, the byte at +0x15 = 0xFF and at +0xD = 1. v0 = -1, v1 = 1, f0 = the float.
GT_FUNCTION(0x08B547B4u, func_08B547B4, Void, (Game &game, Ptr<Object_08AF6D2C_1> self)) {
    const Ptr<Object_08B5596C_2> table = address_of(self->f18);
    const float constant = g_08CB619C;
    self->fC = constant;
    self->f0 = 0u;
    self->f8 = constant;
    self->f10 = 0u;
    self->f14 = 0u;
    u32 index = 0xC0u;
    u32 cell = table;
    do {
        put(game, cell, render::command(Command(index)));
        index += 1u;
        cell += 4u;
    } while (index != 0xCBu);
    put8(game, table + 0x15u, 0xFFFFFFFFu);
    put8(game, table + 0xDu, 1u);
}

GT_FUNCTION(0x08B54808u, func_08B54808, Void, (Game &game, Ptr<Object_08AF6D2C_1> self)) {
    func_08B547B4(game, self);
}

} // namespace gt::game
