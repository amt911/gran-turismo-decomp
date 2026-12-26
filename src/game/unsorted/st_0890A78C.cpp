// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890A78C {

using namespace gt::game::structured;

namespace {

// Lowers the count at block+0x2C; when it hits zero, takes the child (+0x34) and extra (+0x38) out and drops them, then
// unlocks the block (0x08B34B24) and disposes of the taken pair through their tables.
static void lower_block_count_549(Runtime &rt, AllegrexContext &ctx, u32 block, u32 &child, u32 &extra) {
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) - 1u);
    child = 0u;
    extra = 0u;
    if (word(rt, block + 0x2Cu) == 0u) {
        if (word(rt, block + 0x34u) != 0u) {
            extra = word(rt, block + 0x38u);
            child = word(rt, block + 0x34u);
            put(rt, block + 0x34u, 0u);
            put(rt, block + 0x38u, 0u);
        }
        if (u8_at(rt, block + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {block});
    }
    call(rt, ctx, 0x08B34B24u, {block});
    if (child != 0u) call_pointer(rt, ctx, word(rt, word(rt, child) + 8u), {child});
    if (extra != 0u) call_pointer(rt, ctx, word(rt, word(rt, extra)), {extra, child});
}

// Unlocks the block (0x08B34B24), drops the child at +0x38 through slot 0 of its table (passing the +0x34 word as a1),
// then tears the block down with 0x08B28BE0 and 0x08B64654.
static void unlock_and_drop_549(Runtime &rt, AllegrexContext &ctx, u32 block) {
    call(rt, ctx, 0x08B34B24u, {block});
    const u32 child = word(rt, block + 0x38u);
    if (child != 0u) {
        call_pointer(rt, ctx, word(rt, word(rt, child)), {child, word(rt, block + 0x34u)});
        put(rt, block + 0x38u, 0u);
        put(rt, block + 0x34u, 0u);
    }
    call(rt, ctx, 0x08B28BE0u, {block});
    call(rt, ctx, 0x08B64654u, {block});
}

} // namespace

// Builds two names for the object: source->vtable[0x108](source) and source->vtable[0x10C](source) (low 2 bits stored at
// self+0x31); formats them through 0x08B3767C ("%s/%s/rtext.rt2" at 0x08CA19BC, name table 0x08CDD8E4 at 0x08CA19D4) and
// calls 0x08BC0808(self+0x34, a2, text, a1, 0x10, out) then 0x08BC0808(self+0x3C, ...), releasing each holder.
void func_08911B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 extra_arg = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    Saved saved(rt, ctx, frame, {{31u, 0x50u}, {23u, 0x4Cu}, {22u, 0x48u}, {21u, 0x44u}, {20u, 0x40u},
                                 {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 out = frame.at(0x10u);
    const u32 first = call_virtual(rt, ctx, source, 0x108u, {source});
    const u32 second = call_virtual(rt, ctx, source, 0x10Cu, {source});
    put8(rt, self + 0x31u, second & 3u);
    call(rt, ctx, 0x08B3767Cu, {out, 0x20u, 0x08CA19BCu, first, 0x08C8A5F8u, extra_arg});
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08BC0808u, {self + 0x34u, argument2, out, argument1, 0x10u, frame.at(8u), 0u});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    const u32 kind_name = word(rt, 0x08CDD8E4u + second * 4u);
    call(rt, ctx, 0x08B3767Cu, {out, 0x20u, 0x08CA19D4u, kind_name, first, 0x08C8A5F8u, extra_arg});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08BC0808u, {self + 0x3Cu, argument2, out, argument1, 0x10u, frame.at(0u), 0u});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

} // namespace st_0890A78C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890A78C;

// Clears the word at a1, then asks 0x08AB7EC4(global, a2) for a handle; a handle fills a0 (word 1, handle at +4, 0x20 at +8),
// stores 0x08AB7F5C(global, a2) at a1 and returns a0, otherwise returns 0.
GT_FUNCTION(0x0890AD68u, func_0890AD68, Word, (Game &game, u32 object, u32 word_pointer, u32 third)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    put(game, word_pointer, 0u);
    const u32 global = word(game, 0x08CE9F68u);
    if (global == 0u) {
        return 0u;
    }
    const u32 handle = func_08AB7EC4(game, global, third);
    if (handle == 0u) {
        return 0u;
    }
    put(game, object, 0x1u);
    put(game, object + 0x4u, handle);
    put(game, object + 0x8u, 0x20u);
    const u32 value = func_08AB7F5C(game, word(game, 0x08CE9F68u), third);
    put(game, word_pointer, value);
    return object;
}

// Tests bit (0x0890B06C(a1) & 31) of the word pointed to by the object read from *a0: returns 1 when set, 0 otherwise.
GT_FUNCTION(0x0890B0B8u, func_0890B0B8, Word, (Game &game, u32 a0, u32 a1, u32, u32)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = word(game, a0);
    const u32 bit = func_0890B06C(game, a1);
    const u32 mask = 1u << (bit & 31u);
    const u32 bits = word(game, object);
    return (bits & mask) != 0u ? 1u : 0u;
}

// Sets (low byte of a2 non-zero) or clears bit (0x0890B06C(a1) & 31) of the word pointed to by the object read from *a0
// before the call; returns the updated word.
GT_FUNCTION(0x0890B0F4u, func_0890B0F4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 flag = a2 & 0xFFu;
    const u32 object = word(game, a0);
    const u32 index = func_0890B06C(game, a1);
    const u32 mask = 1u << (index & 31u);
    const u32 updated = flag != 0u ? (word(game, object) | mask) : (word(game, object) & ~mask);
    put(game, object, updated);
}

// Stores a clamped level byte at 0x08CDD81C + self*24 + index: level is 0x08B664A0() truncated to a signed byte, kept in
// -128..127 (below -128 clamps to -128, 127 or above keeps 127); returns the byte address.
GT_FUNCTION(0x089107A0u, func_089107A0, Void, (Game &game, u32 self, u32 index, float f0)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const float value = func_08B664A0(game, f0);
    u32 level = 0x7Fu;
    if (value < -128.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(0xFFFFFF80u)));
    } else if (value < 127.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(gt::trunc_word(value))));
    }
    const u32 address = self * 24u + 0x08CDD81Cu + index;
    put8(game, address, level);
}

} // namespace gt::game

GT_DECOMP(0x08911B80u, gt::game::st_0890A78C::func_08911B80, gt::ReturnKind::Word);
