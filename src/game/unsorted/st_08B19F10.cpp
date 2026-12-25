// Structured rewrites of functions from 08B19F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B19F10 {

using namespace gt::game::structured;

// One-time setup of `obj` (a0): if the flag byte at +0x60 is clear it is set to 1 and the object built by 0x08B1B92C
// from a callback record (0x08B1A284, obj) and a1, a2, 0 is stored at +0x5C; either way v0 is the flag byte's old value.
void func_08B19F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 obj = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = u8_at(rt, obj + 0x60u);
    if (flag != 0u) {
        give(ctx, flag);
        return;
    }
    put8(rt, obj + 0x60u, 1u);
    put(rt, frame.at(0u), 0x08B1A284u);
    put(rt, frame.at(4u), obj);
    put(rt, obj + 0x5Cu, call(rt, ctx, 0x08B1B92Cu, {frame.at(0u), first, second, 0u}));
}

// Tail call of 0x08B1A5E8 with a0 = 0 and a1 = 0xFFFF.
void func_08B1A62C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1A5E8u, {0u, 0xFFFFu});
}

// Tail call of 0x08B1A5E8 with a0 = 1 and a1 = 0xFFFF.
void func_08B1A638(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1A5E8u, {1u, 0xFFFFu});
}

// Tail call of 0x08B1A904 with a0 = 1 and a1 = 0xFFFF.
void func_08B1A9AC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1A904u, {1u, 0xFFFFu});
}

// Tail call of 0x08B1A904 with a0 = 0 and a1 = 0xFFFF.
void func_08B1A9B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1A904u, {0u, 0xFFFFu});
}

// Decodes the UTF-8 character at the cursor *a0: its byte length comes from the table at 0x08C9316C indexed by the
// lead byte, and the code point is returned in v0 (lead & 0x7F for 1 byte, the two-byte or three-byte form otherwise,
// 0 for an unknown length). When a1's low byte is nonzero the cursor advances by that length.
void func_08B1AE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 cursor = argument(ctx, 0), advance = argument(ctx, 1) & 0xFFu;
    const u32 text = word(rt, cursor);
    const u32 lead = u8_at(rt, text);
    const s32 length = s8_at(rt, 0x08C9316Cu + lead);
    u32 code;
    if (length == 2) {
        code = ((lead & 0x1Fu) << 6) | (u8_at(rt, text + 1u) & 0x3Fu);
    } else if (length == 3) {
        code = ((lead & 0xFu) << 12) | ((u8_at(rt, text + 1u) & 0x3Fu) << 6) | (u8_at(rt, text + 2u) & 0x3Fu);
    } else {
        code = length == 1 ? (lead & 0x7Fu) : 0u;
    }
    if (advance != 0u) put(rt, cursor, text + static_cast<u32>(length));
    give(ctx, code);
}

// Linear combination of three inputs: (a0 * 0xF0) * 15 + a1 * 60 + a2, all 32-bit.
void func_08B1B5E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), second = argument(ctx, 1), third = argument(ctx, 2);
    const u32 scaled = (first << 8) - (first << 4);
    const u32 other = (second << 6) - (second << 2);
    give(ctx, ((scaled << 4) - scaled) + other + third);
}

// Splits a0 (seconds) into three byte fields: hours = a0 / 3600, minutes = (a0 mod 3600) / 60, seconds = the rest
// (signed divisions by multiply-high and shift). Answers hours | minutes << 8 | seconds << 16.
void func_08B1B6A8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const s32 total = signed_of(argument(ctx, 0));
    const s32 hours = total / 3600;
    const s32 rest = total - hours * 3600;
    const s32 minutes = rest / 60;
    const s32 seconds = rest - minutes * 60;
    give(ctx, (static_cast<u32>(hours) & 0xFFu) | ((static_cast<u32>(minutes) & 0xFFu) << 8) |
                  ((static_cast<u32>(seconds) & 0xFFu) << 16));
}

// Tail call of 0x08B1C388 with a0 = 1 and a1 = 0xFFFF.
void func_08B1C3CC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C388u, {1u, 0xFFFFu});
}

// Tail call of 0x08B1C388 with a0 = 0 and a1 = 0xFFFF.
void func_08B1C3D8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C388u, {0u, 0xFFFFu});
}

// Tail call of 0x08B1C40C with a0 = 1 and a1 = 0xFFFF.
void func_08B1C450(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C40Cu, {1u, 0xFFFFu});
}

} // namespace st_08B19F10
} // namespace gt::game

GT_DECOMP(0x08B19F10u, gt::game::st_08B19F10::func_08B19F10, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A62Cu, gt::game::st_08B19F10::func_08B1A62C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A638u, gt::game::st_08B19F10::func_08B1A638, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A9ACu, gt::game::st_08B19F10::func_08B1A9AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A9B8u, gt::game::st_08B19F10::func_08B1A9B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1AE1Cu, gt::game::st_08B19F10::func_08B1AE1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B5E0u, gt::game::st_08B19F10::func_08B1B5E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B6A8u, gt::game::st_08B19F10::func_08B1B6A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C3CCu, gt::game::st_08B19F10::func_08B1C3CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C3D8u, gt::game::st_08B19F10::func_08B1C3D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C450u, gt::game::st_08B19F10::func_08B1C450, gt::ReturnKind::Word);
