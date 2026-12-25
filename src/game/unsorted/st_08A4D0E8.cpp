// Structured rewrites of functions from 08A4D0E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4D0E8 {

using namespace gt::game::structured;

// Lays out `lines` (a3) lines of `text` (a1) with `printer` (a0): each line is copied to the stack, measured, aligned by the low bits
// of +0x58 and, unless `measure_only` (t1), drawn at `scale` (f12); `color` (a2) and `style` (t0) go to the drawing calls.
void func_08A4D0E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 printer = argument(ctx, 0);
    u32 text = argument(ctx, 1);
    const u32 color = argument(ctx, 2);
    const s32 lines = signed_of(argument(ctx, 3));
    const u32 style = argument(ctx, 4) & 0xFFu;
    const u32 measure_only = argument(ctx, 5) & 0xFFu;
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const SavedAndReloaded callers(rt, ctx, frame,
                        {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                         {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters registers(ctx);
    put_float(rt, frame.at(0x50u), float_argument(ctx, 8));  // the caller's f20
    gt::GuestVarFrame buffers(ctx, 0u);  // the line buffers, one below the other
    const u32 locals = buffers.base();
    // Both stay in memory: the line buffers lie right below, and the original reloads them after each line.
    put(rt, locals, static_cast<u32>(lines));
    put(rt, locals + 4u, measure_only);
    if (lines <= 0) return;
    // The callees see the caller's s-registers.
    registers.set(0, printer);
    registers.set(4, text);
    registers.set(6, style);
    registers.set(7, color);
    registers.set(8, locals);
    u32 line = 0u;
    do {
        registers.set(5, line);
        u32 length = 0u;
        if (text != 0u) {
            const s32 first = s8_at(rt, text);
            if (first != 0 && first != '\n') {
                u32 cursor = text + 1u;
                s32 character;
                do {
                    character = s8_at(rt, cursor);
                    ++cursor;
                    ++length;
                } while (character != 0 && character != '\n');
            }
        }
        registers.set(1, length);
        registers.set(3, length);
        const u32 buffer = buffers.alloca_bytes(length + 1u, 0x1Eu, 4);
        call(rt, ctx, 0x08B7C830u, {buffer, text, length + 1u});
        put(rt, printer + 0x28u, 0u);
        put8(rt, buffer + length, 0u);
        text += length + 1u;
        registers.set(4, text);
        call(rt, ctx, 0x08A4CFCCu, {printer, buffer, color, style, 1u});
        registers.set(2, buffer);
        const float width = float_at(rt, printer + 0x28u);
        if (float_at(rt, printer + 0x34u) < width) put_float(rt, printer + 0x34u, width);
        const u32 alignment = u8_at(rt, printer + 0x58u) & 3u;
        const float room = float_at(rt, printer + 0x50u) - float_at(rt, printer + 0x48u);
        if (alignment == 1u) {
            put_float(rt, printer + 0x28u, (room - width) * 0.5f);
        } else if (alignment == 2u) {
            put_float(rt, printer + 0x28u, room - width);
        }
        if (word(rt, locals + 4u) == 0u) call(rt, ctx, 0x08A4CFCCu, {printer, buffer, color, style, 0u}, {scale});
        ++line;
        registers.set(5, line);
        call(rt, ctx, 0x08A4CF24u, {printer}, {scale});
    } while (word(rt, locals) != line);
    give(ctx, word(rt, locals));  // v0 is the line count the exit test loads
}

} // namespace st_08A4D0E8
} // namespace gt::game

GT_DECOMP(0x08A4D0E8u, gt::game::st_08A4D0E8::func_08A4D0E8, gt::ReturnKind::Word);
