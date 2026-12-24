// Structured rewrites of functions from 089C1E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1E34 {

using namespace gt::game::structured;

namespace {

// Float argument f12 for the tail call of a function of this batch.
static void set_float_argument_12(AllegrexContext &ctx, float value) { ctx.fpr[12] = value; }

} // namespace

// When the flag 0x200 is set in the word at self+0x60: calls 0x08A0F8C8 (which reads the function's own arguments),
// stores the result at self+0x78 and tail-calls 0x089C1A1C(self, self+0x80 with f12 = 1.0f when the byte at self+0xC8
// is set, else self+0x90 with f12 = float(self+0xA0)). Otherwise leaves v0 = flags & 0x200.
void func_089C1E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flags = word(rt, self + 0x60u) & 0x200u;
    if (flags == 0u) {
        give(ctx, flags);
        return;
    }
    u32 source = 0u;
    float amount = 0.0f;
    const bool from_offset = u8_at(rt, self + 0xC8u) != 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 value = call(rt, ctx, 0x08A0F8C8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                                      argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
        put(rt, self + 0x78u, value);
    }
    if (from_offset) {
        source = self + 0x80u;
        amount = 1.0f;
    } else {
        source = self + 0x90u;
        amount = float_at(rt, self + 0xA0u);
    }
    set_float_argument_12(ctx, amount);
    tail_call(ctx, 0x089C1A1Cu, {self, source});
}

// Scales f12 by 0.017453293 (0x3C8EFA35), asks 0x08B49F68 for a factor and adds factor * (self[0], self[4]) to
// (self[0xC], self[0x10]); f0 = factor * y (psp_mul keeps inf*0 as the PSP NaN).
void func_089C3CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float angle = psp_mul(float_argument(ctx, 0), float_of(0x3C8EFA35u));
    const float scale = call_float(rt, ctx, 0x08B49F68u, {}, {angle});
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float vx = float_at(rt, self + 0xCu);
    const float vy = float_at(rt, self + 0x10u);
    const float dx = psp_mul(scale, x);
    const float dy = psp_mul(scale, y);
    put_float(rt, self + 0xCu, vx + dx);
    put_float(rt, self + 0x10u, vy + dy);
    give_float(ctx, dy);
}

// Draws the object `self` when `count` (a1) is not negative: a rich path when `flags` (t0) is set, `self[0x118]` is non-zero
// and `self[0x152]` is 1, a table-driven path when the scale at +0x170/+0x174 is positive, else the plain draw with the
// second argument (t1) passed along. a2/a3 are forwarded to the draw helpers. v0 is the last call's.
void func_089C5FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x100u);
    if (signed_of(count) < 0) return;
    if (flags == 0u || u8_at(rt, self + 0x118u) == 0u) {
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B59838u);
        call(rt, ctx, 0x089A8B20u, {self});
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
        return;
    }
    if (s8_at(rt, self + 0x152u) == 1) {
        const u32 record = 0x08C8CC54u;
        put(rt, frame.at(0xCu), word(rt, record + 0xCu));
        put(rt, frame.at(8u), word(rt, record + 8u));
        put(rt, frame.at(4u), word(rt, record + 4u));
        put(rt, frame.at(0u), word(rt, record));
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        const u32 handle = call(rt, ctx, 0x08964254u, {self + 0x160u}, {value});
        call(rt, ctx, 0x08B58874u, {0x64u});
        call(rt, ctx, 0x08B57744u, {0u, 0xFF000000u});
        call(rt, ctx, 0x08B57750u, {3u, 1u});
        call(rt, ctx, 0x08B58874u, {0x65u});
        call(rt, ctx, 0x08B57820u, {0x65u, 0u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 1u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 4u, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B57AB8u, {0x65u, 0xDu, frame.at(0u)});
        call(rt, ctx, 0x08B5730Cu, {1u, 1u, handle & 0xFF000000u});
        call(rt, ctx, 0x08B5730Cu, {1u, 4u, handle});
        call(rt, ctx, 0x08B572C8u, {1u, 0xBu}, {0.0f});
        call(rt, ctx, 0x08B58874u, {2u});
        call(rt, ctx, 0x089A8C40u, {self, 0u});
        call(rt, ctx, 0x089C5148u, {self, count, arg2, arg3, flags});
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B57750u, {3u, 0u});
        call(rt, ctx, 0x08B54FB8u, {0x65u});
        call(rt, ctx, 0x08B54FB8u, {0x64u});
        return;
    }
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x089A8C40u, {self, 0u});
    if (0.0f < float_at(rt, self + 0x170u) || 0.0f < float_at(rt, self + 0x174u)) {
        const u32 sink = call(rt, ctx, 0x08AFAA04u);
        call(rt, ctx, 0x08AFB4B4u, {frame.at(0u)});
        call(rt, ctx, 0x08AFAD8Cu, {frame.at(0u), 0x40u, 1u, 2u, 0u, 0u});
        call(rt, ctx, 0x08AFA5C0u, {frame.at(0u)});
        const u32 entry = call(rt, ctx, 0x08AFAA78u, {frame.at(0u), 0u});
        put_float(rt, entry + 0xCu, 1.0f);
        put_float(rt, entry + 8u, 1.0f);
        call(rt, ctx, 0x08B52578u, {entry});
        const u32 table = call_virtual(rt, ctx, frame.at(0u), 0x48u, {frame.at(0u), 0u, 0u, 0u, 0u});
        for (u32 i = 0u; i != 0x40u; ++i) put16(rt, table + 2u * i, 0xFFFFFFFFu);
        call(rt, ctx, 0x08B55B90u, {table + 2u * 0x40u, 0x40u, 0x40u, 0xFFFFFFFFu});
        call_virtual(rt, ctx, sink, 0x18u, {sink});
        call(rt, ctx, 0x08B57DE8u, {0xFFFFFFFFu});
        call(rt, ctx, 0x089C4810u, {self, word(rt, self + 0x184u)});
        call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
        call(rt, ctx, 0x089C5394u, {}, {0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 64.0f, 1.0f});
        call(rt, ctx, 0x08AFB0F8u, {frame.at(0u)});
        call(rt, ctx, 0x08B54FB8u, {2u});
        return;
    }
    call(rt, ctx, 0x08B59838u);
    call(rt, ctx, 0x089A8B20u, {self});
    const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
    call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
    call(rt, ctx, 0x08B54FB8u, {2u});
}

// Destructor: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual unless it is the
// inline object at this+0x4D0, destroys this+0x208, calls 0x08978B04(this), then tail-calls
// 0x08A5BC54(this, 0x4D0, 4).
void func_089C6AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inline_member = self + 0x4D0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != inline_member) {
            const u32 object = word(rt, member);
            call_virtual(rt, ctx, object, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
        call(rt, ctx, 0x08978B04u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x4D0u, 4u});
}

// Sum of the three floats at +0xC, +0x10 and +0x14 of the item vtable[0x1D0](self, index); with the byte at self+0x8C
// set the index counts from the end (count is vtable[0x1C8](self)). Returns the sum in f0.
void func_089DA838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 item_at = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call_pointer(rt, ctx, word(rt, table + 0x1C8u), {self});
        index = count - index - 1u;
    }
    const u32 item = call_pointer(rt, ctx, item_at, {self, index});
    const float x = float_at(rt, item + 0xCu);
    const float y = float_at(rt, item + 0x10u);
    const float z = float_at(rt, item + 0x14u);
    give_float(ctx, (x + y) + z);
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
void func_089E02C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const float width = float_at(rt, source + 0x18u);
    const float height = float_at(rt, source + 0x1Cu);
    call(rt, ctx, 0x089A8B68u, {object});
    const float first = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = psp_mul(width, float_at(rt, settings + 0x1E8u));
    const float bottom = psp_mul(height, float_at(rt, settings + 0x1FCu));
    const float right = psp_mul(width, float_at(rt, settings + 0x1F8u));
    const float top = psp_mul(height, float_at(rt, settings + 0x1ECu));
    const u32 table = word(rt, object);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), first);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0x14u), top);
    put_float(rt, frame.at(0x18u), right);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_pointer(rt, ctx, word(rt, table + 0x110u), {object, extra, table});
    put8(rt, object + 0x118u, 1u);
    const u32 flags = word(rt, settings + 0x1B0u);
    put8(rt, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(rt, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(rt, object + 0x152u, bit_field(flags, 9u, 1u));
    call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
    put(rt, object + 0x170u, word(rt, settings + 0x1E0u));
    put(rt, object + 0x11Cu, source);
    put(rt, object + 0x174u, word(rt, settings + 0x1E4u));
    call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x089A8C24u, {object});
    call_virtual(rt, ctx, object, 0x114u, {object});
}

} // namespace st_089C1E34
} // namespace gt::game

GT_DECOMP(0x089C1E34u, gt::game::st_089C1E34::func_089C1E34, gt::ReturnKind::Word);
GT_DECOMP(0x089C3CF0u, gt::game::st_089C1E34::func_089C3CF0, gt::ReturnKind::Word);
GT_DECOMP(0x089C5FE0u, gt::game::st_089C1E34::func_089C5FE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C6AB4u, gt::game::st_089C1E34::func_089C6AB4, gt::ReturnKind::Word);
GT_DECOMP(0x089DA838u, gt::game::st_089C1E34::func_089DA838, gt::ReturnKind::Float);
GT_DECOMP(0x089E02C4u, gt::game::st_089C1E34::func_089E02C4, gt::ReturnKind::Word);
