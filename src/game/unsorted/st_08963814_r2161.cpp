// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814_r2161 {

using namespace gt::game::structured;

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
void func_0898564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    put(rt, data, 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), text);
    put(rt, text_object, 0x08CCD978u);
    call_virtual(rt, ctx, stream, 8u, {stream, text_object});
    const u32 payload = word(rt, data);
    put(rt, text_object, 0x08CCD990u);
    const u32 owner = payload - 0xCu;
    if (owner != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {payload - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
        }
    }
    const u32 flag = word(rt, text);
    const float value = flag == 0u ? 1.0f : 0.0f;
    give(ctx, flag);
    give_float(ctx, value);
    put_float(rt, self + 0x70u, value);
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
    const float first = call_float(rt, ctx, 0x089A8B68u, {object});
    const float second = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = width * float_at(rt, settings + 0x1E8u);
    const float bottom = height * float_at(rt, settings + 0x1FCu);
    const float right = width * float_at(rt, settings + 0x1F8u);
    const float top = height * float_at(rt, settings + 0x1ECu);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), second);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0x14u), top);
    put_float(rt, frame.at(0x18u), right);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_virtual(rt, ctx, object, 0x110u, {object, extra});
    put8(rt, object + 0x118u, 1u);
    const u32 flags = word(rt, settings + 0x1B0u);
    put8(rt, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(rt, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(rt, object + 0x152u, bit_field(flags, 9u, 1u));
    call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
    put_float(rt, object + 0x170u, float_at(rt, settings + 0x1E0u));
    put(rt, object + 0x11Cu, source);
    put_float(rt, object + 0x174u, float_at(rt, settings + 0x1E4u));
    call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x089A8C24u, {object});
    call_virtual(rt, ctx, object, 0x114u, {object});
}

} // namespace st_08963814_r2161
} // namespace gt::game

GT_DECOMP(0x0898564Cu, gt::game::st_08963814_r2161::func_0898564C, gt::ReturnKind::Word);
GT_DECOMP(0x089E02C4u, gt::game::st_08963814_r2161::func_089E02C4, gt::ReturnKind::Word);
