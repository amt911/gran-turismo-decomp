// Structured rewrites of functions from 08B56530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B56530 {

using namespace gt::game::structured;

namespace {

// Writes one word into a VFPU scalar register (mtv).
static void move_to_867(AllegrexContext &ctx, u32 bits, u32 scalar) { ctx.set_vfpu_scalar_bits(scalar, bits); }

} // namespace

// Loads the unaligned 4x4 matrix of words at a1 into the VFPU matrix registers (S000..S033) and tail-calls 0x08B5661C with a0 as it came in.
void func_08B56530(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    for (u32 column = 0u; column < 4u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 address = source + 0x10u * column + 4u * row;
            u32 value = rt.memory().load_word_left(address + 3u, 0u);
            value = rt.memory().load_word_right(address, value);
            move_to_867(ctx, value, column + row * 0x20u);
        }
    }
    tail_call(ctx, 0x08B5661Cu, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                 argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
}

// Sets bit 1 of the graphics state's flag word (0x08D6CE00 + 0x6C, also left in v0) and tail-calls 0x08B56530(0x08D6D0E0, a0).
void func_08B565F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, hot::kGuFlags) | 2u;
    put(rt, hot::kGuFlags, flags);
    give(ctx, flags);
    tail_call(ctx, 0x08B56530u, {hot::kGuCommandBlock, argument(ctx, 0), argument(ctx, 2), argument(ctx, 3)});
}

// Dispatches a selector (a1) below 16 on object a0 through the table at 0x08C95674: some entries return a word field or an interior
// address of the object, eight tail-call a handler with a0 = object, any other entry or a selector >= 16 returns 0.
void func_08B56E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    if (selector >= 0x10u) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = word(rt, 0x08C95674u + selector * 4u);
    switch (entry) {
    case 0x08B56E50u: give(ctx, word(rt, object + 0xD00u)); return;
    case 0x08B56E58u: give(ctx, word(rt, object + 0xD04u)); return;
    case 0x08B56E60u: give(ctx, word(rt, object + 0xD08u)); return;
    case 0x08B56E68u: give(ctx, word(rt, object + 0xD0Cu)); return;
    case 0x08B56E80u: give(ctx, object + 0x700u); return;
    case 0x08B56EB8u: give(ctx, object + 0x8C0u); return;
    case 0x08B56E70u: tail_call(ctx, 0x08B56C34u, {object}); return;
    case 0x08B56E78u: tail_call(ctx, 0x08B56C94u, {object}); return;
    case 0x08B56E88u: tail_call(ctx, 0x08B56F34u, {object}); return;
    case 0x08B56E90u: tail_call(ctx, 0x08B56CF4u, {object}); return;
    case 0x08B56E98u: tail_call(ctx, 0x08B56A88u, {object}); return;
    case 0x08B56EA0u: tail_call(ctx, 0x08B56D4Cu, {object}); return;
    case 0x08B56EA8u: tail_call(ctx, 0x08B56DC0u, {object}); return;
    case 0x08B56EB0u: tail_call(ctx, 0x08B56B10u, {object}); return;
    default: give(ctx, 0u); return;
    }
}

// Ors a0 into the graphics state's word at +0x27C and sets bit 7 of its flag word at +0x6C; v0 ends at the state address.
void func_08B571D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = hot::kGuState;
    const u32 value = word(rt, state + 0x27Cu) | argument(ctx, 0);
    put(rt, state + 0x6Cu, word(rt, state + 0x6Cu) | 0x80u);
    put(rt, state + 0x27Cu, value);
    give(ctx, state);
}

// Appends one word command to the display list at a0 + 0x5C: top byte (a1 + 3 * a2) << 24 with the low 24 bits of a3; v0 is the word.
void func_08B577D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 command = ((a + b * 3u) << 24) | bit_field(c, 0u, 24u);
    const u32 cursor = word(rt, state + 0x5Cu);
    put(rt, cursor, command);
    put(rt, state + 0x5Cu, cursor + 4u);
    give(ctx, command);
}

// Moves the four float arguments f12..f15 into VFPU S000..S003 (the first also left in v0) and tail-calls 0x08B57DF4
// with a0 = z, a1 = w and a2..t3 as they came in.
void func_08B57E40(Runtime &rt, AllegrexContext &ctx) {
    const u32 x = bits_of(float_argument(ctx, 0));
    const u32 y = bits_of(float_argument(ctx, 1));
    const u32 z = bits_of(float_argument(ctx, 2));
    const u32 w = bits_of(float_argument(ctx, 3));
    move_to_867(ctx, x, 0x00u);
    move_to_867(ctx, y, 0x20u);
    move_to_867(ctx, z, 0x40u);
    move_to_867(ctx, w, 0x60u);
    give(ctx, x);
    const u32 c = argument(ctx, 2), d = argument(ctx, 3);
    const u32 e = argument(ctx, 4), f = argument(ctx, 5), g = argument(ctx, 6), h = argument(ctx, 7);
    tail_call(ctx, 0x08B57DF4u, {z, w, c, d, e, f, g, h});
}

// Maps a mode (a0) to one bit of the graphics library's dirty set, tail-calling 0x08B58814(0x08D6CE00, 1 << n) with n = mode - 0x64 for
// 0x64..0x6A and 0x6F..0x75, n = 7 for mode 2, n = 10 for 0x8002. Modes 0x77 and 0x78 set a byte and a flag word bit and return the state
// address in v0; every other mode returns v0 = 0 (0x8002 for modes above 0x78 other than 0x8002). v1 ends as the shift or the new flags.
void func_08B58874(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    auto set_bit = [&](u32 shift, u32 result) {
        give(ctx, result);
        tail_call(ctx, 0x08B58814u, {hot::kGuState, 1u << (shift & 31u), argument(ctx, 2), argument(ctx, 3)});
    };
    if (mode < 0x6Eu) {
        if (mode >= 0x6Cu) {
            set_bit(mode - 0x64u, 0u);
            return;
        }
        if (mode == 2u) {
            set_bit(7u, 0u);
            return;
        }
        const u32 shift = mode - 0x64u;
        if (mode < 2u) {
            give(ctx, 0u);
            return;
        }
        if (shift < 7u) {
            set_bit(shift, 1u);
            return;
        }
        give(ctx, 0u);
        return;
    }
    if (mode == 0x77u) {
        const u32 flags = word(rt, hot::kGuFlags);
        put8(rt, hot::kGuState + 0x148u, 1u);
        put(rt, hot::kGuFlags, flags | 8u);
        give(ctx, hot::kGuState);
        return;
    }
    if (mode < 0x78u) {
        if (mode - 0x6Fu < 7u) {
            set_bit(mode - 0x64u, 1u);
            return;
        }
        give(ctx, 0u);
        return;
    }
    if (mode == 0x78u) {
        const u32 flags = word(rt, hot::kGuFlags);
        put8(rt, hot::kGuState + 0x240u, 1u);
        put(rt, hot::kGuFlags, flags | 0x200u);
        give(ctx, hot::kGuState);
        return;
    }
    if (mode == 0x8002u) {
        set_bit(10u, 0x8002u);
        return;
    }
    give(ctx, 0x8002u);
}

// If the callback at a1 + 0x12E0 is set, tail-calls it with the same a0 and a1 = a2.
void func_08B5A2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, argument(ctx, 1) + 0x12E0u);
    if (callback != 0u) tail_call(ctx, callback, {argument(ctx, 0), argument(ctx, 2), argument(ctx, 2), argument(ctx, 3)});
}

// If the callback at a1 + 0x12E4 is set, tail-calls it with the same a0 and a1 = a2.
void func_08B5A314(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, argument(ctx, 1) + 0x12E4u);
    if (callback != 0u) tail_call(ctx, callback, {argument(ctx, 0), argument(ctx, 2), argument(ctx, 2), argument(ctx, 3)});
}

// Walks the ring of nodes starting at a0, swapping each node's next (+0) and previous (+4) links until it comes back to a0.
void func_08B5C054(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = argument(ctx, 0);
    u32 node = head;
    u32 next = 0u;
    u32 previous = 0u;
    do {
        next = word(rt, node);
        previous = word(rt, node + 4u);
        put(rt, node + 4u, next);
        put(rt, node, previous);
        node = next;
    } while (next != head);
    give(ctx, next);
}

} // namespace st_08B56530
} // namespace gt::game

GT_DECOMP(0x08B56530u, gt::game::st_08B56530::func_08B56530, gt::ReturnKind::Word);
GT_DECOMP(0x08B565F8u, gt::game::st_08B56530::func_08B565F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B56E20u, gt::game::st_08B56530::func_08B56E20, gt::ReturnKind::Word);
GT_DECOMP(0x08B571D0u, gt::game::st_08B56530::func_08B571D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B577D0u, gt::game::st_08B56530::func_08B577D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B57E40u, gt::game::st_08B56530::func_08B57E40, gt::ReturnKind::Word);
GT_DECOMP(0x08B58874u, gt::game::st_08B56530::func_08B58874, gt::ReturnKind::Word);
GT_DECOMP(0x08B5A2F8u, gt::game::st_08B56530::func_08B5A2F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B5A314u, gt::game::st_08B56530::func_08B5A314, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C054u, gt::game::st_08B56530::func_08B5C054, gt::ReturnKind::Word);
