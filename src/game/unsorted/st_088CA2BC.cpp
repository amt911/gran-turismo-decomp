// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) from `source` to `destination` sixteen bytes at a time, reading the source
// and writing the destination with unaligned word accesses; for aligned source and destination a plain word loop.
static void copy_bytes_r276(Runtime &rt, u32 destination, u32 source, u32 count) {
    const u32 end = source + count;
    if (((source | destination) & 3u) == 0u) {
        while (source != end) {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            put(rt, destination, w0);
            put(rt, destination + 4u, w1);
            put(rt, destination + 8u, w2);
            put(rt, destination + 0xCu, w3);
            source += 16u;
            destination += 16u;
        }
        return;
    }
    while (source != end) {
        const u32 w0 = unaligned_word(rt, source);
        const u32 w1 = unaligned_word(rt, source + 4u);
        const u32 w2 = unaligned_word(rt, source + 8u);
        const u32 w3 = unaligned_word(rt, source + 0xCu);
        put_unaligned(rt, destination, w0);
        put_unaligned(rt, destination + 4u, w1);
        put_unaligned(rt, destination + 8u, w2);
        put_unaligned(rt, destination + 0xCu, w3);
        source += 16u;
        destination += 16u;
    }
}

} // namespace

// (self, kind, low, high, radius, extra, point_out, normal_out): asks the world object at self + 0xC for a contact probe
// (frame + 0x38: mode 3, sub-kind 2 when kind == 4 else 0, contact kind from method +0x24 or 6) and runs its query with
// the 64-bit candidate at frame + 0x30. The listener at self + 0x14 may accept (frame + 0x2C cleared): point_out + 4
// becomes the hit y, normal_out (when given) the normal at frame + 0x18 normalised, and the accepted pair is returned;
// on rejection up to three candidates are tried (low/high, then frame + 0x58, then frame + 0x90). v0:v1 = the pair.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                       {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    put(rt, frame.at(0x94u), first_high);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            put(rt, frame.at(0x30u), word(rt, frame.at(0x90u)));
            put(rt, frame.at(0x34u), word(rt, frame.at(0x94u)));
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                put(rt, frame.at(0x3Cu), word(rt, frame.at(0x1Cu)));
                put(rt, frame.at(0x38u), word(rt, frame.at(0x18u)));
                put(rt, frame.at(0x40u), word(rt, frame.at(0x20u)));
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                put_float(rt, normal_out + 4u, float_at(rt, frame.at(0x3Cu)));
                put_float(rt, normal_out, float_at(rt, frame.at(0x38u)));
                put_float(rt, normal_out + 8u, float_at(rt, frame.at(0x40u)));
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
}

// (self, value): scales the float argument by 1/1000 then by 1/0.0167 and adds the increment at +0x154 into +0xCC
// and, multiplied by the scaled rate, into +0xD4.
void func_088CF2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float scaled = float_argument(ctx, 0);
    scaled = scaled / float_of(0x447A0000u);
    const float increment = float_at(rt, self + 0x154u);
    const float first = float_at(rt, self + 0xCCu);
    const float second = float_at(rt, self + 0xD4u);
    put_float(rt, self + 0xCCu, first + increment);
    scaled = scaled / float_of(0x3C88AB7Cu);
    put_float(rt, self + 0xD4u, second + increment * scaled);
}

// Updates the object at a0: saves the float at +0x13C to +0xE8, classifies 0x088CEF88's result over it into a mode at
// +0xE0, stores 0x088CEF98's float at +0xEC + 4 * 0x088CF6D0(), and adds +0xD4 into +0xD0.
void func_088CF6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {20u, 0x10u}});
    const float saved_value = float_at(rt, object + 0x13Cu);
    const float ratio = call_float(rt, ctx, 0x088CEF88u, {object}) / saved_value;
    put_float(rt, object + 0xE8u, saved_value);
    if (ratio < float_of(0x3D4CCCCDu)) {
        put(rt, object + 0xE0u, 0u);
    } else if (ratio < float_of(0x3DCCCCCDu)) {
        put(rt, object + 0xE0u, 1u);
    } else if (ratio < float_of(0x3E19999Au)) {
        put(rt, object + 0xE0u, 2u);
    } else if (ratio < float_of(0x3E4CCCCDu)) {
        put(rt, object + 0xE0u, 3u);
    } else {
        put(rt, object + 0xE0u, 4u);
    }
    const u32 index = call(rt, ctx, 0x088CF6D0u, {object});
    const float value = call_float(rt, ctx, 0x088CEF98u, {object});
    const float first = float_at(rt, object + 0xD0u);
    const float second = float_at(rt, object + 0xD4u);
    put_float(rt, object + 0xECu + index * 4u, value);
    put(rt, object + 0xD4u, 0u);
    put_float(rt, object + 0xD0u, first + second);
}

// If word[+0xC0] < word[+0x64] (signed) leaves v0 = 1, else calls 0x088CF978 then 0x088CF2CC(self, word[+0xB4], its
// result), stores that at +0xB4 and adds the float +0xD4 into +0xD0; always clears +0xD4 and +0xB8.
void func_088CF9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s32_at(rt, object + 0xC0u) < s32_at(rt, object + 0x64u)) {
        give(ctx, 1u);
    } else {
        call(rt, ctx, 0x088CF978u);
        const u32 result = call(rt, ctx, 0x088CF2CCu, {object, word(rt, object + 0xB4u), given(ctx)});
        put(rt, object + 0xB4u, result);
        put_float(rt, object + 0xD0u, float_at(rt, object + 0xD0u) + float_at(rt, object + 0xD4u));
    }
    put(rt, object + 0xD4u, 0u);
    put(rt, object + 0xB8u, 0u);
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
    copy_bytes_r276(rt, destination, source, 0x60u);
    source = word(rt, self);
    copy_bytes_r276(rt, destination + 0x60u, source + 0x60u, 0x20u);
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
    copy_bytes_r276(rt, word(rt, holder), source, 0x60u);
    u32 destination = word(rt, holder);
    copy_bytes_r276(rt, destination + 0x60u, source + 0x60u, 0x20u);
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    destination = word(rt, holder);
    copy_bytes_r276(rt, destination + 0x82u, source + 0x82u, 0x90u);
    put(rt, destination + 0x112u, word(rt, source + 0x112u));
    const u32 size = call(rt, ctx, 0x088D47ECu);
    give(ctx, source + size);
}

} // namespace st_088CA2BC
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC::func_088CA2BC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088CF2E0u, gt::game::st_088CA2BC::func_088CF2E0, gt::ReturnKind::Word);
GT_DECOMP(0x088CF6D8u, gt::game::st_088CA2BC::func_088CF6D8, gt::ReturnKind::Word);
GT_DECOMP(0x088CF9C4u, gt::game::st_088CA2BC::func_088CF9C4, gt::ReturnKind::Word);
GT_DECOMP(0x088D53FCu, gt::game::st_088CA2BC::func_088D53FC, gt::ReturnKind::Word);
GT_DECOMP(0x088D5588u, gt::game::st_088CA2BC::func_088D5588, gt::ReturnKind::Word);
