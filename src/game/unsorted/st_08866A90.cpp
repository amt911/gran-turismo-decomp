// Structured rewrites of functions from 08866A90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08866A90 {

using namespace gt::game::structured;

namespace {

// The destructor body that 0x088697E8 and 0x08869A10 share: it tears down the members of `self` in order and drops the
// weak reference held at +0x2C.
static void destroy_members_715(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = self + 0x1B0u;
    const u32 part = self + 0x74u;
    call(rt, ctx, 0x08869D70u, {member});
    call(rt, ctx, 0x0887B1ECu, {part});
    call(rt, ctx, 0x0886A2ECu, {member});

    const u32 buffer = word(rt, self + 0x1A4u);
    const u32 size = word(rt, self + 0x1A8u);
    put(rt, self + 0x1A0u, 0x08CD70F8u);
    give(ctx, 0x08CD70F8u);
    call(rt, ctx, 0x08B8E4D0u, {buffer, size, frame.at(0u)});
    const u32 storage = word(rt, self + 0x1A4u);
    if (storage != 0u) {
        give(ctx, 0x08CD0000u);
        call(rt, ctx, guest::free, {storage});
    }
    put(rt, self + 0x1A0u, 0x08CD7118u);
    give(ctx, 0x08CD7118u);
    call(rt, ctx, 0x0890B62Cu, {self + 0x90u});

    const u32 holder = self + 0x80u;
    const u32 object = word(rt, holder + 4u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0u, {object, word(rt, self + 0x80u)});
        put(rt, holder + 4u, 0u);
        put(rt, self + 0x80u, 0u);
    }

    call(rt, ctx, 0x0887AD7Cu, {part});
    call(rt, ctx, 0x08B28BE0u, {self + 0x48u});
    call(rt, ctx, 0x08B9355Cu, {self + 0x30u, word(rt, self + 0x38u)});

    const u32 block = word(rt, self + 0x2Cu);
    if (block != 0u && count_down(rt, ctx, block + 8u)) call_virtual(rt, ctx, block, 0xCu, {block});
    call(rt, ctx, 0x08B28DC4u, {self});
}

} // namespace

// Forwards to 0x088669F8 with fixed arguments 0 and 0xFFFF.
void func_08866A90(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088669F8u, {0u, 0xFFFFu});
}

// Wraps the difference value - origin by one period when it lies more than half a period from zero.
void func_088676B0(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    const float origin = float_argument(ctx, 1);
    const float period = float_argument(ctx, 2);
    const float half = period * 0.5f;
    float difference = value - origin;
    if (half < difference) {
        difference = difference - period;
    } else if (difference < -half) {
        difference = difference + period;
    }
    give_float(ctx, difference);
}

// Destructor body of the object in a0: releases its members and its weak reference.
void func_088697E8(Runtime &rt, AllegrexContext &ctx) {
    destroy_members_715(rt, ctx);
}

// Destructor body of the object in a0, the same code as 0x088697E8.
void func_08869A10(Runtime &rt, AllegrexContext &ctx) {
    destroy_members_715(rt, ctx);
}

// Whether 0x0886B010 returns nonzero for the member at +0x4238 of the object held at a0+4.
void func_08869E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x0886B010u, {word(rt, self + 4u) + 0x4238u});
    give(ctx, result != 0u ? 1u : 0u);
}

// Forwards to 0x0886B47C on the member at +0x4238 of the object held at a0+4, with a2 cut to a byte.
void func_08869F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 4u) + 0x4238u;
    tail_call(ctx, 0x0886B47Cu, {member, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
}

// Forwards to 0x0886B4FC on the member at +0x4238 of the object held at a0+4, with a2 cut to a halfword.
void func_08869F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 4u) + 0x4238u;
    tail_call(ctx, 0x0886B4FCu, {member, argument(ctx, 1), argument(ctx, 2) & 0xFFFFu});
}

// Constructs the object in a0: vtable, the handle for id 0x4244 at +4, and at +8 the static object at 0x08D752D8,
// which is set up once behind the guard byte at 0x08D752D0.
void func_0886A704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CBF680u);
    const u32 handle = call(rt, ctx, 0x08B62344u, {0x4244u});
    call(rt, ctx, 0x0886A5C8u, {handle});
    put(rt, self + 4u, handle);

    const u32 guard = 0x08D752D0u;
    const u32 shared_object = 0x08D752D8u;
    if (s8_at(rt, guard) != 0) {
        give(ctx, 0x08D70000u);
    } else if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared_object, 0x08CBF690u);
        give(ctx, 0x08CBF690u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, self + 8u, shared_object);
}

// Entry `index` (a1) of the eight words at +0x24 of the object in a0, or 0 when the index is out of range.
void func_0886A9C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 entry = 0u;
    if (index < 8u) entry = word(rt, object + index * 4u + 0x24u);
    give(ctx, entry);
}

// Unless the table at a0+4 is flagged at +0x68, stores a2 and a3 in entry a1 of its arrays at +0x50 and +0x58;
// a null a3 is replaced by the address table+0x60.
void func_0886AFC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1) * 4u;
    u32 table = word(rt, self + 4u);
    if (u8_at(rt, table + 0x68u) != 0u) {
        give(ctx, table);
        return;
    }
    put(rt, table + offset + 0x50u, argument(ctx, 2));
    table = word(rt, self + 4u);
    u32 second = argument(ctx, 3);
    if (second == 0u) second = table + 0x60u;
    put(rt, table + offset + 0x58u, second);
    give(ctx, table + offset);
}

// Forwards to 0x08B7C830 on the member at +0x20C of the object held at a0+4, with 0xFE as third argument.
void func_0886B30C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 4u) + 0x20Cu;
    tail_call(ctx, 0x08B7C830u, {member, argument(ctx, 1), 0xFEu});
}

// Forwards to 0x08B7C830 on the member at +0x30C of the object held at a0+4, with 0x1E as third argument.
void func_0886B328(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 4u) + 0x30Cu;
    tail_call(ctx, 0x08B7C830u, {member, argument(ctx, 1), 0x1Eu});
}

} // namespace st_08866A90
} // namespace gt::game

GT_DECOMP(0x08866A90u, gt::game::st_08866A90::func_08866A90, gt::ReturnKind::Word);
GT_DECOMP(0x088676B0u, gt::game::st_08866A90::func_088676B0, gt::ReturnKind::Float);
GT_DECOMP(0x088697E8u, gt::game::st_08866A90::func_088697E8, gt::ReturnKind::Word);
GT_DECOMP(0x08869A10u, gt::game::st_08866A90::func_08869A10, gt::ReturnKind::Word);
GT_DECOMP(0x08869E84u, gt::game::st_08866A90::func_08869E84, gt::ReturnKind::Word);
GT_DECOMP(0x08869F34u, gt::game::st_08866A90::func_08869F34, gt::ReturnKind::Word);
GT_DECOMP(0x08869F64u, gt::game::st_08866A90::func_08869F64, gt::ReturnKind::Word);
GT_DECOMP(0x0886A704u, gt::game::st_08866A90::func_0886A704, gt::ReturnKind::Word);
GT_DECOMP(0x0886A9C0u, gt::game::st_08866A90::func_0886A9C0, gt::ReturnKind::Word);
GT_DECOMP(0x0886AFC8u, gt::game::st_08866A90::func_0886AFC8, gt::ReturnKind::Word);
GT_DECOMP(0x0886B30Cu, gt::game::st_08866A90::func_0886B30C, gt::ReturnKind::Word);
GT_DECOMP(0x0886B328u, gt::game::st_08866A90::func_0886B328, gt::ReturnKind::Word);
