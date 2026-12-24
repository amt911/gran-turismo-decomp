// Structured rewrites of functions from 08AFB360 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFB360 {

using namespace gt::game::structured;

namespace {

// v1 as the last call left it.
static u32 high_result(const AllegrexContext &ctx) { return given_high(ctx); }

} // namespace

// Initializes the object at a0: its first word is the table 0x08CD7798, the words +4..+0x20 are cleared and +0x24 is 1.0f.
// v0 = the table address.
void func_08AFB360(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CD7798u);
    put_float(rt, object + 0x24u, 1.0f);
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(rt, object + offset, 0u);
    give(ctx, 0x08CD7798u);
}

// Tail call to 0x08AFBD44 with arguments 1 and 0xFFFF.
void func_08AFBD74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AFBD44u, {1u, 0xFFFFu});
}

// True when the word at a0 is 0x53584453 (0xACB7BBAD negated) or 0x73484453 (0x8CB7BBAD negated).
void func_08AFC970(Runtime &rt, AllegrexContext &ctx) {
    const u32 tag = word(rt, argument(ctx, 0));
    const u32 first = (tag + 0xACB7BBADu) == 0u ? 1u : 0u;
    const u32 second = (tag + 0x8CB7BBADu) == 0u ? 1u : 0u;
    give(ctx, first | second);
}

// Integrates one step into self: nothing when the scale self->+0xD8->+0x60 (a float) is 0 (v0 = self->+0xD8). Otherwise
// the 64-bit 0x08C45E40(a1; f12 = scale) goes through 0x08C46718(&v, &it, high) into the vector v at frame +0x10, which
// 0x08C46508 adds to self + 0x38; a2 is added to self + 0x44; 0x08C468E4(self + 0x50, 0x08C45E2C(self + 0x5C, self + 0x44)); and
// self->+0xD4 += 0x08C460C4(&v) x t (f12).
void func_08AFEC54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float factor = float_argument(ctx, 0);
    const u32 holder = word(rt, self + 0xD8u);
    const float scale = float_at(rt, holder + 0x60u);
    give(ctx, holder);
    if (scale == 0.0f) return;
    GuestFrame frame(ctx, 0x60u);
    const u32 vector = frame.at(0x10u);
    const u32 low = call(rt, ctx, 0x08C45E40u, {first}, {scale});
    const u32 high = high_result(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x24u), high);
    put(rt, frame.at(0xCu), high);
    call(rt, ctx, 0x08C46718u, {vector, frame.at(8u), high});
    call(rt, ctx, 0x08C46508u, {self + 0x38u, vector});
    call(rt, ctx, 0x08C46508u, {self + 0x44u, second});
    const u32 low2 = call(rt, ctx, 0x08C45E2Cu, {self + 0x5Cu, self + 0x44u});
    const u32 high2 = high_result(ctx);
    put(rt, frame.at(0x20u), low2);
    put(rt, frame.at(0x24u), high2);
    put(rt, frame.at(0u), low2);
    put(rt, frame.at(4u), high2);
    call(rt, ctx, 0x08C468E4u, {self + 0x50u, low2, high2});
    const float before = float_at(rt, self + 0xD4u);
    const float rate = call_float(rt, ctx, 0x08C460C4u, {vector});
    put_float(rt, self + 0xD4u, before + psp_mul(rate, factor));
}

// One integration step on self; nothing when the scale self->+0xD8->+0x60 is zero (v0 = self->+0xD8). The 64-bit
// 0x08C45E40(self + 0x80; scale), 0x08C45FB8(&that, a1) and 0x08C45DC0(&that; f12 = dt) build a step through 0x08C46718 /
// 0x08BAE2FC into frame vectors that 0x08C46508 adds to self + 0x38; 0x08C45E40(self + 0x8C; dt) through 0x08C46718 is added
// to self + 0x44; 0x08C468E4(self + 0x50, 0x08C45E2C(self + 0x5C, self + 0x44)); then the floats self + 0x80..+0x94 are cleared.
void func_08AFF62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const float step = float_argument(ctx, 0);
    const u32 force = self + 0x80u;
    const u32 torque = self + 0x8Cu;
    const u32 holder = word(rt, self + 0xD8u);
    const float scale = float_at(rt, holder + 0x60u);
    give(ctx, holder);
    if (scale == 0.0f) return;
    GuestFrame frame(ctx, 0xA0u);
    const auto keep_pair = [&](u32 slot, u32 low, u32 high) {
        put(rt, frame.at(slot), low);
        put(rt, frame.at(slot + 4u), high);
        put(rt, frame.at(0x50u), low);
        put(rt, frame.at(0x54u), high);
    };
    u32 low = call(rt, ctx, 0x08C45E40u, {force}, {scale});
    keep_pair(0x10u, low, high_result(ctx));
    low = call(rt, ctx, 0x08C45FB8u, {frame.at(0x10u), second});
    keep_pair(0x18u, low, high_result(ctx));
    low = call(rt, ctx, 0x08C45DC0u, {frame.at(0x18u)}, {step});
    const u32 handle = high_result(ctx);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), handle);
    put(rt, frame.at(0x24u), handle);
    const u32 first = word(rt, handle);
    call(rt, ctx, 0x08C46718u, {frame.at(0x40u), first, word(rt, first + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x34u), frame.at(0x40u), word(rt, handle + 4u)});
    call(rt, ctx, 0x08C46718u, {frame.at(0x28u), frame.at(0x20u), frame.at(0x34u)});
    call(rt, ctx, 0x08C46508u, {self + 0x38u, frame.at(0x28u)});
    low = call(rt, ctx, 0x08C45E40u, {torque}, {step});
    const u32 high = high_result(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), high);
    put(rt, frame.at(0xCu), high);
    call(rt, ctx, 0x08C46718u, {frame.at(0x40u), frame.at(8u), high});
    call(rt, ctx, 0x08C46508u, {self + 0x44u, frame.at(0x40u)});
    low = call(rt, ctx, 0x08C45E2Cu, {self + 0x5Cu, self + 0x44u});
    const u32 low_high = high_result(ctx);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), low_high);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), low_high);
    call(rt, ctx, 0x08C468E4u, {self + 0x50u, low, low_high});
    for (const u32 offset : {0u, 8u, 4u}) put_float(rt, force + offset, 0.0f);
    for (const u32 offset : {0u, 8u, 4u}) put_float(rt, torque + offset, 0.0f);
}

// Recomputes the bounding box this + 0x98 (minimum, FLT_MAX) / this + 0xA4 (maximum, -FLT_MAX) of the mesh at a0: the
// transform at frame +0x44 is built by 0x08C45F08(a0, a0 + 0x20) and 0x08C46184(frame + 0x44, pair). For each block of
// 0x200 bytes at pool + 0x80 (pool = a0->+0xD8; pool +0x7E halfwords of them; count = word +0x1FC bits 8-11) and each
// 16-byte entry, 0x08C45D84 / 0x08C45F1C build the (transform, entry) pair, 0x08C46A5C(frame + 0x34, transform, entry)
// transforms the entry, its three floats go to frame + 0x28, and 0x08C45E6C / 0x08C46594 fold them into the minimum while
// 0x08C45E58 / 0x08C4653C fold them into the maximum. v0 = the end of the block table.
void func_08AFFCF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xE0u);
    const u32 self = argument(ctx, 0);
    const u32 minimum = self + 0x98u;
    const u32 maximum = self + 0xA4u;
    const u32 pair_low = call(rt, ctx, 0x08C45F08u, {self, self + 0x20u});
    const u32 pair_high = high_result(ctx);
    put(rt, frame.at(0x90u), pair_low);
    put(rt, frame.at(0x94u), pair_high);
    put(rt, frame.at(0x20u), pair_low);
    put(rt, frame.at(0x24u), pair_high);
    call_full(rt, ctx, 0x08C46184u, {frame.at(0x44u), pair_low, pair_high});
    put(rt, self + 0x98u, 0x7F7FFFFFu);
    put(rt, minimum + 8u, 0x7F7FFFFFu);
    put(rt, minimum + 4u, 0x7F7FFFFFu);
    put(rt, self + 0xA4u, 0xFF7FFFFFu);
    put(rt, maximum + 8u, 0xFF7FFFFFu);
    put(rt, maximum + 4u, 0xFF7FFFFFu);
    const u32 pool = word(rt, self + 0xD8u);
    u32 block = pool + 0x80u;
    const u32 end = block + (u16_at(rt, pool + 0x7Eu) << 9);
    put(rt, frame.at(0xA0u), end);
    give(ctx, end);
    if (block == end) return;
    for (;;) {
        const u32 last = block + bit_field(word(rt, block + 0x1FCu), 8u, 4u) * 16u;
        put(rt, frame.at(4u), block);
        if (last != block) {
            do {
                const u32 element = call(rt, ctx, 0x08C45D84u, {frame.at(4u)});
                const u32 entry_low = call(rt, ctx, 0x08C45F1Cu, {frame.at(0x44u), element});
                const u32 entry_high = high_result(ctx);
                put(rt, frame.at(0u), frame.at(0x18u));
                const u32 source = word(rt, frame.at(0u));
                put(rt, frame.at(0x18u), entry_low);
                put(rt, frame.at(0x1Cu), entry_high);
                put(rt, frame.at(0x90u), entry_low);
                put(rt, frame.at(0x94u), entry_high);
                call(rt, ctx, 0x08C46A5Cu, {frame.at(0x34u), word(rt, source), word(rt, source + 4u)});
                put(rt, frame.at(0x28u), word(rt, frame.at(0x34u)));
                put(rt, frame.at(0x2Cu), word(rt, frame.at(0x38u)));
                put(rt, frame.at(0x30u), word(rt, frame.at(0x3Cu)));
                const u32 low = call(rt, ctx, 0x08C45E6Cu, {minimum, frame.at(0x28u)});
                const u32 low_high = high_result(ctx);
                put(rt, frame.at(0x10u), low);
                put(rt, frame.at(0x14u), low_high);
                put(rt, frame.at(0x90u), low);
                put(rt, frame.at(0x94u), low_high);
                call(rt, ctx, 0x08C46594u, {minimum, word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u))});
                const u32 high = call(rt, ctx, 0x08C45E58u, {maximum, frame.at(0x28u)});
                const u32 high_extra = high_result(ctx);
                put(rt, frame.at(8u), high);
                put(rt, frame.at(0xCu), high_extra);
                put(rt, frame.at(0x90u), high);
                put(rt, frame.at(0x94u), high_extra);
                call(rt, ctx, 0x08C4653Cu, {maximum, word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
                put(rt, frame.at(4u), word(rt, frame.at(4u)) + 0x10u);
            } while (last != word(rt, frame.at(4u)));
        }
        give(ctx, word(rt, frame.at(0xA0u)));
        block += 0x200u;
        if (block == word(rt, frame.at(0xA0u))) break;
    }
}

} // namespace st_08AFB360
} // namespace gt::game

GT_DECOMP(0x08AFB360u, gt::game::st_08AFB360::func_08AFB360, gt::ReturnKind::Word);
GT_DECOMP(0x08AFBD74u, gt::game::st_08AFB360::func_08AFBD74, gt::ReturnKind::Word);
GT_DECOMP(0x08AFC970u, gt::game::st_08AFB360::func_08AFC970, gt::ReturnKind::Word);
GT_DECOMP(0x08AFEC54u, gt::game::st_08AFB360::func_08AFEC54, gt::ReturnKind::Word);
GT_DECOMP(0x08AFF62Cu, gt::game::st_08AFB360::func_08AFF62C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFFCF4u, gt::game::st_08AFB360::func_08AFFCF4, gt::ReturnKind::Word);
