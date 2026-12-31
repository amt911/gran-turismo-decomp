// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_0890A78C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890A78C;

// Clears the word at a1, then asks 0x08AB7EC4(global, a2) for a handle; a handle fills a0 (word 1, handle at +4, 0x20 at +8),
// stores 0x08AB7F5C(global, a2) at a1 and returns a0, otherwise returns 0.
GT_FUNCTION(0x0890AD68u, open_entry_by_key, Word, (Game &game, Ptr<Object_0890AD68> object, Ptr<Object_0890AD68_1> word_pointer, Ptr<u8> third)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    word_pointer->f0 = 0u;
    const Ptr<Object_08AB7EC4> global = g_entry_key;
    if (global == 0u) {
        return 0u;
    }
    const u32 handle = find_entry_record_by_key(game, global, third);
    if (handle == 0u) {
        return 0u;
    }
    object->f0 = 0x1u;
    object->handle = handle;
    object->f8 = 0x20u;
    const u32 value = find_entry_tag_by_key(game, g_entry_key, third);
    word_pointer->f0 = value;
    return object;
}

// Tests bit (0x0890B06C(value) & 31) of the word pointed to by the object read from *self: returns 1 when set, 0 otherwise.
GT_FUNCTION(0x0890B0B8u, is_named_bit_set, Word, (Game &game, Ptr<Object_0890B0B8> self, u32 value, u32, u32)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const Ptr<Object_0890B0B8_object> object = self->f0;
    const u32 bit = find_flag_bit_index(game, value);
    const u32 mask = 1u << (bit & 31u);
    const u32 bits = object->bits;
    return (bits & mask) != 0u ? 1u : 0u;
}

// Sets (low byte of `enable` non-zero) or clears bit (0x0890B06C(item) & 31) of the word of the object that `holder`
// pointed to before the call.
GT_FUNCTION(0x0890B0F4u, set_named_bit, Void, (Game &game, Ptr<Object_0890B0F4> holder, Ptr<s8> item, u32 enable)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 flag = enable & 0xFFu;
    const Ptr<Object_0890B0F4_object> object = holder->f0;
    const u32 bit = find_flag_bit_index(game, item);
    const u32 mask = 1u << (bit & 31u);
    object->bits = flag != 0u ? (object->bits | mask) : (object->bits & ~mask);
}

// Stores a clamped level byte at 0x08CDD81C + self*24 + index: level is 0x08B664A0() truncated to a signed byte, kept in
// -128..127 (below -128 clamps to -128, 127 or above keeps 127); returns the byte address.
GT_FUNCTION(0x089107A0u, store_clamped_level, Void, (Game &game, u32 self, u32 index, float amount)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const float value = round_float(game, amount);
    u32 level = 0x7Fu;
    if (value < -128.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(0xFFFFFF80u)));
    } else if (value < 127.0f) {
        level = static_cast<u32>(static_cast<s32>(static_cast<s8>(gt::trunc_word(value))));
    }
    const Ptr<u8> address = self * 24u + data_decibel_gain_table + index;
    *address = level;
}

} // namespace gt::game

