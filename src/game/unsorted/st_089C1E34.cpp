// Structured rewrites of functions from 089C1E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1E34 {

using namespace gt::game::structured;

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
        call(rt, ctx, 0x08B53978u, {count, bits_of(value), arg2, arg3, flags, extra});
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
    call(rt, ctx, 0x08B53978u, {count, bits_of(value), arg2, arg3, flags, extra});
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
            call_virtual(rt, ctx, member, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
        call(rt, ctx, 0x08978B04u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x4D0u, 4u});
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

// Initialises a session object from a parameter block and runs it to completion. Writes to *result 0 or the session's
// answer at +0x84; returns 0, the error of 0x08A1CB1C, or 14 when `check` is set and the answer is not accepted.
void func_08A1CECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 parameters = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    const u32 result = argument(ctx, 4);
    const u32 check = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 session = object + 8u;
    const u32 first_text = word(rt, parameters);
    const u32 second_text = word(rt, parameters + 4u);
    const u32 third_text = word(rt, parameters + 8u);
    const u32 field_10 = word(rt, parameters + 0x10u);
    const u32 field_0C = word(rt, parameters + 0xCu);
    put(rt, frame.at(0u), result);
    put(rt, frame.at(4u), check);
    call(rt, ctx, 0x08A1CDBCu, {session});
    put(rt, session + 0x30u, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x44u, first_text, 0xDu});
    call(rt, ctx, 0x08B7C830u, {object + 0x54u, second_text, 0x14u});
    put(rt, session + 0x60u, option);
    call(rt, ctx, 0x08B7C830u, {object + 0x6Cu, third_text, 0xDu});

    const u32 source = 0x08C8E450u, key = object + 0x5E4u;
    const u32 key_0 = word(rt, source);
    const u32 key_1 = word(rt, source + 4u);
    const u32 key_2 = word(rt, source + 8u);
    const u32 key_3 = word(rt, source + 0xCu);
    put_unaligned(rt, key, key_0);
    put_unaligned(rt, key + 4u, key_1);
    put_unaligned(rt, key + 8u, key_2);
    put(rt, session + 0x74u, field_0C);
    put(rt, session + 0x78u, field_10);
    put(rt, session + 0x5ECu, 0u);
    put_unaligned(rt, key + 0xCu, key_3);
    give(ctx, key);
    call(rt, ctx, 0x08ACB5B4u, {object, session, key_0, key_1, key_3, key_2});

    while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
    }
    const u32 error = call(rt, ctx, 0x08A1CB1Cu, {object});
    if (error != 0u) {
        put(rt, result, 0u);
        give(ctx, error);
        return;
    }
    const u32 answer = word(rt, session + 0x7Cu);
    if (check != 0u && answer != 0x7530u && (word(rt, session + 0x34u) & 3u) != 1u) {
        put(rt, result, 0u);
        give(ctx, 0xEu);
        return;
    }
    put(rt, result, answer);
    give(ctx, 0u);
}

} // namespace st_089C1E34
} // namespace gt::game

GT_DECOMP(0x089C5FE0u, gt::game::st_089C1E34::func_089C5FE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C6AB4u, gt::game::st_089C1E34::func_089C6AB4, gt::ReturnKind::Word);
GT_DECOMP(0x089E02C4u, gt::game::st_089C1E34::func_089E02C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CECCu, gt::game::st_089C1E34::func_08A1CECC, gt::ReturnKind::Word);
