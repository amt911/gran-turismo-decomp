// Structured rewrites of functions from 088D0B0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0B0C {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) from `source` to `destination`, sixteen bytes at a time, as the original's
// unrolled word loop does for either alignment.
static void copy_bytes_535(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 offset = 0u; offset < count; offset += 16u) {
        const u32 w0 = word(rt, source + offset);
        const u32 w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u);
        const u32 w3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
    }
}

} // namespace

// Resets the animation state at `self` (+0x19C..+0x1CC, +0x24/+0x34/+0x5A/+0x5B/+0x28/+0x5C) from `vector`, runs the
// transform 0x08B4A8D4 on a copy of it and the step functions 0x088D0B0C, 0x088D0A14, 0x088D0A60, 0x088D12AC,
// 0x088D0AB4 (and 0x088DB0AC when it answers), 0x088D13E0, 0x088D0D78, 0x088D0DC4, 0x088D0CCC; unless byte +0x27 or
// +0x25 is 1, ends with 0x088D10E4, 0x088D1034, 0x088D0AD8. a2 = context, a3 = clock, t0 = converter, t1 = source.
void func_088D1858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 clock = argument(ctx, 3);
    const u32 converter = argument(ctx, 4);
    const u32 source = argument(ctx, 5);
    GuestFrame frame(ctx, 0x50u);
    const u32 from = self + 0x19Cu;
    const u32 target = self + 0x1ACu;
    const u32 result = self + 0x1BCu;
    put_float(rt, target, float_at(rt, self + 0x19Cu));
    put(rt, self + 0x10u, word(rt, self + 0x14u));
    put_float(rt, self + 4u, float_at(rt, self));
    put_float(rt, target + 4u, float_at(rt, from + 4u));
    put_float(rt, target + 8u, float_at(rt, from + 8u));
    put_float(rt, target + 0xCu, float_at(rt, from + 0xCu));
    put8(rt, self + 0x24u, 0u);
    put8(rt, self + 0x34u, 0u);
    put(rt, self + 0x28u, 0u);
    put8(rt, self + 0x5Au, 0u);
    put8(rt, self + 0x5Bu, 0u);
    put(rt, self + 0x5Cu, 0u);
    const u32 saved = word(rt, self + 0x2Cu);
    put_float(rt, from, float_at(rt, vector));
    put_float(rt, from + 4u, float_at(rt, vector + 4u));
    put_float(rt, frame.at(0x14u), float_at(rt, vector + 4u));
    put_float(rt, from + 8u, float_at(rt, vector + 8u));
    put_float(rt, frame.at(0x18u), float_at(rt, vector + 8u));
    put_float(rt, from + 0xCu, float_at(rt, vector + 0xCu));
    put_float(rt, frame.at(0x1Cu), float_at(rt, vector + 0xCu));
    put_float(rt, frame.at(0x10u), float_at(rt, self + 0x19Cu));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0x10u), frame.at(0x10u), target});
    put_float(rt, self + 0x1BCu, float_at(rt, frame.at(0x10u)));
    put_float(rt, result + 4u, float_at(rt, frame.at(0x14u)));
    put_float(rt, result + 8u, float_at(rt, frame.at(0x18u)));
    put_float(rt, result + 0xCu, float_at(rt, frame.at(0x1Cu)));
    put_float(rt, frame.at(0u), float_at(rt, vector));
    put_float(rt, frame.at(4u), float_at(rt, vector + 4u));
    put_float(rt, frame.at(8u), float_at(rt, vector + 8u));
    put_float(rt, frame.at(0xCu), float_at(rt, vector + 0xCu));
    call(rt, ctx, 0x088D0B0Cu, {self, frame.at(0u), clock});
    call(rt, ctx, 0x088D0A14u, {self, clock});
    call(rt, ctx, 0x088D0A60u, {self, clock});
    call(rt, ctx, 0x088D12ACu, {self, converter, source, clock});
    if (call(rt, ctx, 0x088D0AB4u, {self}) != 0u) call(rt, ctx, 0x088DB0ACu, {converter, source});
    call(rt, ctx, 0x088D13E0u, {self, source, converter, clock});
    call(rt, ctx, 0x088D0D78u, {self, source, converter});
    call(rt, ctx, 0x088D0DC4u, {self, source, converter, context, clock});
    call(rt, ctx, 0x088D0CCCu, {self, source, converter});
    if (u8_at(rt, self + 0x27u) == 1u) return;
    if (u8_at(rt, self + 0x25u) == 1u) return;
    call(rt, ctx, 0x088D10E4u, {self, context, converter, source, saved});
    call(rt, ctx, 0x088D1034u, {self, context, clock, saved});
    call(rt, ctx, 0x088D0AD8u, {self});
}

// (holder, f12 = scale): asks 0x088DB5C4(word(holder)); when that is zero returns f0 = scale, otherwise asks again and
// tail-calls 0x088FB0C8(answer, scale), with the answer still in v0.
void func_088D2BC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x088DB5C4u, {word(rt, holder)}) == 0u) {
        give_float(ctx, scale);
        return;
    }
    const u32 answer = call(rt, ctx, 0x088DB5C4u, {word(rt, holder)});
    give(ctx, answer);
    tail_call(ctx, 0x088FB0C8u, {answer});
}

// (self, value): lets the object at self->vtable[0x14C] answer virtual slot 0x2C(self, value); when that answer is
// non-null its virtual slot 0x18(answer, value) is the result, otherwise 0.
void func_088D2C30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, word(rt, self) + 0x14Cu);
    const u32 answer = call_virtual(rt, ctx, helper, 0x2Cu, {helper, value});
    u32 result = 0u;
    if (answer != 0u) result = call_virtual(rt, ctx, answer, 0x18u, {answer, value});
    give(ctx, result);
}

// (self, value, f12 = scale): f0 = 0 when 0x088DB5C4(word(self)) is zero; otherwise 0x088FAC80(&pair, second answer, value)
// with the scale, and f0 is the pair's word +4 clamped at zero from below.
void func_088D2C8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x088DB5C4u, {word(rt, self)}) == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 second = call(rt, ctx, 0x088DB5C4u, {word(rt, self)});
    call(rt, ctx, 0x088FAC80u, {frame.at(0u), second, value}, {scale});
    const float raw = float_at(rt, frame.at(4u));
    give_float(ctx, raw < 0.0f ? 0.0f : raw);
}

// (self): calls 0x08B09298(self + slot * 40) for slot = s8(self + 0x79) (wrapping to 0 and clearing it when it is 3 or
// more), then advances byte +0x79 and, while byte +0x78 is below 3, byte +0x78; v0 = the new +0x79.
void func_088D45D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 pick = s8_at(rt, self + 0x79u);
    u32 index = static_cast<u32>(pick);
    if (pick >= 3) {
        put8(rt, self + 0x79u, 0u);
        index = 0u;
    }
    call(rt, ctx, 0x08B09298u, {self + index * 40u});
    const s32 count = s8_at(rt, self + 0x78u);
    const u32 next = u8_at(rt, self + 0x79u) + 1u;
    put8(rt, self + 0x79u, next);
    if (count < 3) put8(rt, self + 0x78u, static_cast<u32>(count + 1));
    give(ctx, next);
}

// (self, destination): size = 0x088D4808(self); when size > 0x60 memset(destination, 0, size); copies the 0x60 bytes at
// *(self) to destination; v0 = destination + size.
void func_088D5028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4808u, {self});
    if (signed_of(size - 0x60u) > 0) call(rt, ctx, guest::memset, {destination, 0u, size});
    copy_bytes_535(rt, destination, word(rt, self), 0x60u);
    give(ctx, destination + size);
}

// (self, destination): size = 0x088D4800(self); when size > 0x82 memset(destination, 0, size); copies 0x60 bytes, then
// (after re-reading *(self)) 0x20 bytes and two bytes from *(self) to destination; v0 = destination + size.
void func_088D53FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4800u, {self});
    if (signed_of(size - 0x82u) > 0) call(rt, ctx, guest::memset, {destination, 0u, size});
    u32 source = word(rt, self);
    copy_bytes_535(rt, destination, source, 0x60u);
    source = word(rt, self);
    copy_bytes_535(rt, destination + 0x60u, source + 0x60u, 0x20u);
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    give(ctx, destination + size);
}

// (holder, source): copies 0x60 bytes, then (after re-reading *holder) 0x20 bytes and two bytes from source to *holder,
// then (after re-reading *holder) 0x90 bytes and four bytes; v0 = source + 0x088D47EC().
void func_088D5588(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    copy_bytes_535(rt, word(rt, holder), source, 0x60u);
    u32 destination = word(rt, holder);
    copy_bytes_535(rt, destination + 0x60u, source + 0x60u, 0x20u);
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    destination = word(rt, holder);
    copy_bytes_535(rt, destination + 0x82u, source + 0x82u, 0x90u);
    put(rt, destination + 0x112u, word(rt, source + 0x112u));
    const u32 size = call(rt, ctx, 0x088D47ECu);
    give(ctx, source + size);
}

} // namespace st_088D0B0C
} // namespace gt::game

GT_DECOMP(0x088D1858u, gt::game::st_088D0B0C::func_088D1858, gt::ReturnKind::Word);
GT_DECOMP(0x088D2BC8u, gt::game::st_088D0B0C::func_088D2BC8, gt::ReturnKind::Float);
GT_DECOMP(0x088D2C30u, gt::game::st_088D0B0C::func_088D2C30, gt::ReturnKind::Word);
GT_DECOMP(0x088D2C8Cu, gt::game::st_088D0B0C::func_088D2C8C, gt::ReturnKind::Float);
GT_DECOMP(0x088D45D8u, gt::game::st_088D0B0C::func_088D45D8, gt::ReturnKind::Word);
GT_DECOMP(0x088D5028u, gt::game::st_088D0B0C::func_088D5028, gt::ReturnKind::Word);
GT_DECOMP(0x088D53FCu, gt::game::st_088D0B0C::func_088D53FC, gt::ReturnKind::Word);
GT_DECOMP(0x088D5588u, gt::game::st_088D0B0C::func_088D5588, gt::ReturnKind::Word);
