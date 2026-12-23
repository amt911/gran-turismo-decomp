// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C {

using namespace gt::game::structured;

// Initialises the object (a0): constants at +4..+0x10 and vtable 0x08CD72C0 at +0, three calls (0x08AF42FC with f12=0,
// f13=1, f14=0; 0x08AF430C with f12=f13=f14=0; 0x08AF431C with f12=30, f13=10, f14=0), then constants at +0x38..+0x4C.
// Returns the vtable pointer 0x08CD72C0 in v0 (the last call's result is overwritten by the final constants).
void func_08AF464C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, 1.0f, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {float_of(0x41F00000u), float_of(0x41200000u), 0.0f});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    give(ctx, 0x08CD72C0u);
}

// Initialises the object (a0) like 0x08AF464C: constants at +4..+0x10 and vtable 0x08CD72C0 at +0, the same three calls
// (0x08AF42FC, 0x08AF430C, 0x08AF431C), then constants at +0x38..+0x4C. Returns 0x08CD72C0 in v0.
void func_08AF474C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, 0x42700000u);
    put(rt, self + 8u, 0x3DCCCCCDu);
    put(rt, self + 0xCu, 0x459C4000u);
    put(rt, self + 0x10u, 0x3FE38E39u);
    put(rt, self, 0x08CD72C0u);
    call(rt, ctx, 0x08AF42FCu, {self}, {0.0f, 1.0f, 0.0f});
    call(rt, ctx, 0x08AF430Cu, {self}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08AF431Cu, {self}, {float_of(0x41F00000u), float_of(0x41200000u), 0.0f});
    put(rt, self + 0x4Cu, 0x45ABE000u);
    put(rt, self + 0x38u, 0x41200000u);
    put(rt, self + 0x3Cu, 0x41000000u);
    put(rt, self + 0x40u, 0x3A83126Fu);
    put(rt, self + 0x44u, 0x3D0F5C29u);
    put(rt, self + 0x48u, 0x3F800000u);
    give(ctx, 0x08CD72C0u);
}

// a0 = pointer to an object o: resets each of o's four tables that is full (its count word equals the number of
// elements between begin and end: 240-byte elements at [o+0, o+4) against o+0x10, 8-byte at [o+0x44, o+0x48) against
// o+0x54, 84-byte at [o+0x60, o+0x64) against o+0x70 and 6-byte at [o+0x7C, o+0x80) against o+0x8C), writing 0xFFFF in
// the halfwords at group + 2 and group + 0 and 0 in the count at group + 4 (groups at o+0xC, o+0x50, o+0x6C, o+0x88),
// then runs the table's callee: 0x08C49A28, 0x08C49B00, 0x08C49C28, and 0x08C49D08 as a tail call for the last.
void func_08B03A48(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, pointer);
        const s32 first_begin = signed_of(word(rt, object) - word(rt, object + 4u));
        const u32 first_count = static_cast<u32>(first_begin >> 4) * 0xEEEEEEEFu;
        if (word(rt, object + 0x10u) == first_count) {
            put16(rt, object + 0xEu, 0xFFFFu);
            put(rt, object + 0x10u, 0u);
            put16(rt, object + 0xCu, 0xFFFFu);
            call(rt, ctx, 0x08C49A28u, {object, word(rt, object), word(rt, object + 4u)});
        }
        const s32 second_begin = signed_of(word(rt, object + 0x44u) - word(rt, object + 0x48u));
        if (word(rt, object + 0x54u) == static_cast<u32>(second_begin >> 3)) {
            put16(rt, object + 0x52u, 0xFFFFu);
            put(rt, object + 0x54u, 0u);
            put16(rt, object + 0x50u, 0xFFFFu);
            call(rt, ctx, 0x08C49B00u, {object + 0x44u, word(rt, object + 0x44u), word(rt, object + 0x48u)});
        }
        const s32 third_begin = signed_of(word(rt, object + 0x60u) - word(rt, object + 0x64u));
        const u32 third_count = static_cast<u32>(third_begin >> 2) * 0x3CF3CF3Du;
        if (word(rt, object + 0x70u) == third_count) {
            put16(rt, object + 0x6Eu, 0xFFFFu);
            put(rt, object + 0x70u, 0u);
            put16(rt, object + 0x6Cu, 0xFFFFu);
            call(rt, ctx, 0x08C49C28u, {object + 0x60u, word(rt, object + 0x60u), word(rt, object + 0x64u)});
        }
        const s32 fourth_begin = signed_of(word(rt, object + 0x7Cu) - word(rt, object + 0x80u));
        const u32 fourth_count = static_cast<u32>(fourth_begin >> 1) * 0xAAAAAAABu;
        if (word(rt, object + 0x8Cu) == fourth_count) {
            put16(rt, object + 0x8Au, 0xFFFFu);
            put(rt, object + 0x8Cu, 0u);
            put16(rt, object + 0x88u, 0xFFFFu);
            give(ctx, fourth_count);  // v0 still holds the count multiplier 0xAAAAAAAB
            tail_call(ctx, 0x08C49D08u, {object + 0x7Cu, word(rt, object + 0x7Cu), word(rt, object + 0x80u)});
            return;
        }
        give(ctx, 0xAAAAAAABu);  // the failed fourth test leaves the multiplier in v0
    }
}

} // namespace st_08AF464C
} // namespace gt::game

GT_DECOMP(0x08AF464Cu, gt::game::st_08AF464C::func_08AF464C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF474Cu, gt::game::st_08AF464C::func_08AF474C, gt::ReturnKind::Word);
GT_DECOMP(0x08B03A48u, gt::game::st_08AF464C::func_08B03A48, gt::ReturnKind::Word);
