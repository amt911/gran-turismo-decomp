// Structured rewrites of functions from 08AADB10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AADB10 {

using namespace gt::game::structured;

// Dispatches the selector a0 (< 67) through the jump table at 0x08C8FEA8 and returns the selected call's result
// (0 for a selector of 67 or more). The entries that build a temporary on the stack destroy it after the handler.
void func_08AADB10(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    if (selector >= 0x43u) {
        give(ctx, 0u);
        return;
    }
    constexpr u32 kState = 0x08CF6FDCu;
    constexpr u32 kOther = 0x08CF6FD0u;
    const auto with_copy = [&](u32 offset, u32 function, bool state_first, bool state_after) {
        const u32 object = frame.at(offset);
        call(rt, ctx, 0x08A75BDCu, {object, kState});
        u32 result;
        if (state_first) {
            result = call(rt, ctx, function, {kState, object});
        } else if (state_after) {
            result = call(rt, ctx, function, {object, kState, kState});
        } else {
            result = call(rt, ctx, function, {object});
        }
        call(rt, ctx, 0x08A75A88u, {object});
        give(ctx, result);
    };
    const auto with_value = [&](u32 offset, u32 function, bool state_first) {
        const u32 object = frame.at(offset);
        call(rt, ctx, 0x08A90470u, {object, 0x08CF6ED8u});
        const u32 result = state_first ? call(rt, ctx, function, {kState, object}) : call(rt, ctx, function, {object});
        call(rt, ctx, 0x08A5B9ECu, {object});
        give(ctx, result);
    };
    const auto with_text = [&](u32 offset, u32 function, u32 scratch, u32 release_scratch) {
        const u32 object = frame.at(offset);
        call(rt, ctx, 0x08B85EB8u, {object, 0x08C8FEA4u, frame.at(scratch)});
        const u32 result = call(rt, ctx, function, {object});
        const u32 characters = word(rt, object);
        if (characters - 0xCu != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {characters - 0xCu, frame.at(release_scratch)});
            }
        }
        give(ctx, result);
    };
    switch (selector) {
    case 0: call(rt, ctx, 0x08A64CC8u, {0u}); break;
    case 1: call(rt, ctx, 0x08A64D88u, {}); break;
    case 2: call(rt, ctx, 0x08A64B7Cu, {kState}); break;
    case 3: with_copy(0x70u, 0x08A64E8Cu, false, false); break;
    case 4: call(rt, ctx, 0x08A64FF0u, {kOther}); break;
    case 5: call(rt, ctx, 0x08A65154u, {kOther}); break;
    case 6: call(rt, ctx, 0x08A652B0u, {0u}); break;
    case 7: with_copy(0x64u, 0x08A653F0u, true, false); break;
    case 8: call(rt, ctx, 0x08A65584u, {}); break;
    case 9: call(rt, ctx, 0x08A65680u, {}, {0.0f}); break;
    case 10: with_value(0x18u, 0x08A64A4Cu, true); break;
    case 11: with_copy(0x58u, 0x08A657E0u, false, true); break;
    case 12: call(rt, ctx, 0x08A6598Cu, {0u}); break;
    case 13: call(rt, ctx, 0x08A65A54u, {0u}); break;
    case 14: call(rt, ctx, 0x08A65B1Cu, {0u}); break;
    case 15: call(rt, ctx, 0x08A65BE4u, {0u}); break;
    case 16: call(rt, ctx, 0x08A65CACu, {0u}); break;
    case 17: call(rt, ctx, 0x08A648D0u, {kState}); break;
    case 18: call(rt, ctx, 0x08A65D74u, {0u}); break;
    case 19: call(rt, ctx, 0x08A65E3Cu, {0u}); break;
    case 20: with_value(0x14u, 0x08A647A0u, true); break;
    case 21: with_copy(0x4Cu, 0x08A65F0Cu, false, false); break;
    case 22: call(rt, ctx, 0x08A66060u, {}); break;
    case 23: call(rt, ctx, 0x08A66110u, {}); break;
    case 24: call(rt, ctx, 0x08A66204u, {}); break;
    case 25: call(rt, ctx, 0x08A66300u, {0u}); break;
    case 26: call(rt, ctx, 0x08A663C0u, {}); break;
    case 27: call(rt, ctx, 0x08A66478u, {3u}); break;
    case 28: call(rt, ctx, 0x08A64624u, {kState}); break;
    case 29: with_text(0x10u, 0x08A66548u, 3u, 1u); break;
    case 30: call(rt, ctx, 0x08A66750u, {0u}); break;
    case 31: call(rt, ctx, 0x08A66810u, {}); break;
    case 32: call(rt, ctx, 0x08A668C8u, {0u}); break;
    case 33: call(rt, ctx, 0x08A66998u, {kOther}); break;
    case 34: call(rt, ctx, 0x08A66AFCu, {kOther}); break;
    case 35: with_copy(0x40u, 0x08A66C60u, false, false); break;
    case 36: with_copy(0x34u, 0x08A66E04u, false, false); break;
    case 37: with_copy(0x28u, 0x08A66F68u, false, false); break;
    case 38: with_copy(0x1Cu, 0x08A6710Cu, false, false); break;
    case 39: with_text(0xCu, 0x08A67270u, 2u, 0u); break;
    case 40: with_value(8u, 0x08A67480u, false); break;
    case 41: with_value(4u, 0x08A675E4u, false); break;
    case 42: call(rt, ctx, 0x08A67740u, {0u}); break;
    case 43: call(rt, ctx, 0x08A67810u, {0u, 0u}); break;
    case 44: call(rt, ctx, 0x08A678E0u, {}); break;
    case 45: call(rt, ctx, 0x08A679E4u, {0u, 0u}); break;
    case 46: call(rt, ctx, 0x08A67ABCu, {0u}); break;
    case 47: call(rt, ctx, 0x08A67B7Cu, {}); break;
    case 48: call(rt, ctx, 0x08A67C80u, {kState}); break;
    case 49: call(rt, ctx, 0x08A67DE4u, {0u, 0u}); break;
    case 50: call(rt, ctx, 0x08A67EBCu, {0u}); break;
    case 51: call(rt, ctx, 0x08A67F7Cu, {}); break;
    case 52: call(rt, ctx, 0x08A68070u, {}); break;
    case 53: call(rt, ctx, 0x08A68120u, {}); break;
    case 54: call(rt, ctx, 0x08A68214u, {}); break;
    case 55: call(rt, ctx, 0x08A68310u, {3u}); break;
    case 56: call(rt, ctx, 0x08A683D0u, {}); break;
    case 57: call(rt, ctx, 0x08A68480u, {}); break;
    case 58: call(rt, ctx, 0x08A6857Cu, {0u}); break;
    case 59: call(rt, ctx, 0x08A6864Cu, {0u, 0u}); break;
    case 60: call(rt, ctx, 0x08A6872Cu, {0u, 0u}); break;
    case 61: call(rt, ctx, 0x08A687FCu, {}); break;
    case 62: call(rt, ctx, 0x08A688F0u, {}); break;
    case 63: call(rt, ctx, 0x08A689ECu, {0u}); break;
    case 64: call(rt, ctx, 0x08A68AB4u, {0u}); break;
    case 65: call(rt, ctx, 0x08A68B7Cu, {0u}); break;
    default: call(rt, ctx, 0x08A68C3Cu, {}); break;
    }
}

// Initialises the list at self + 0x24: 0x08C2AE10(head, word(head + 8)) and the ring at self + 0x28 as head's next and
// previous, clearing head + 8 and the tail word. a0 = self.
void func_08AAE288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 head = self + 0x24u;
    const u32 tail = self + 0x28u;
    call(rt, ctx, 0x08C2AE10u, {head, word(rt, head + 8u)});
    put(rt, head + 0x10u, tail);
    put(rt, head + 0x14u, 0u);
    put(rt, head + 0xCu, tail);
    put(rt, head + 8u, 0u);
}

// Takes the object at source + 0xC (null when that is null or its word(+4) is 0), stores it in a stack slot and passes
// the slot as a1 to 0x08AAE320(self, &slot); returns self. a0 = self, a1 = source.
void func_08AAE358(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    u32 object = word(rt, source + 0xCu);
    if (object != 0u && word(rt, object + 4u) == 0u) object = 0u;
    put(rt, slot, object);
    call(rt, ctx, 0x08AAE320u, {self, slot});
    give(ctx, self);
}

// Tail call to 0x08AAF50C with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_08AAF55C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AAF50Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08AAF9C8 with a0 = word(0x08CFF898) and v0 = 0x08D00000 (seen by the callee on entry).
void func_08AAFB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08CFF898u);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AAF9C8u, {table});
}

// Tail call to 0x08AAFED0 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_08AAFF20(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AAFED0u, {1u, 0xFFFFu});
}

// Tail call to 0x08AB102C with a0 = word(0x08CFF8B4) and v0 = 0x08D00000 (seen by the callee on entry).
void func_08AB11CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08CFF8B4u);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB102Cu, {table});
}

// Tail call to 0x08AB1654 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_08AB16A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB1654u, {1u, 0xFFFFu});
}

// Tail call to 0x08AB27D8 with a0 = word(0x08CFF8D0) and v0 = 0x08D00000 (seen by the callee on entry).
void func_08AB2978(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08CFF8D0u);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB27D8u, {table});
}

// Tail call to 0x08AB2C0C with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_08AB2C5C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB2C0Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08AB3034 with a0 = word(0x08CFF8EC) and v0 = 0x08D00000 (seen by the callee on entry).
void func_08AB315C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, 0x08CFF8ECu);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB3034u, {table});
}

// Appends to the string a0 the characters read from a1 with 0x08AB2B50(a1) until it returns -1; the string is grown
// with 0x08B864EC(string, length + 1) when its capacity is too small or its reference count is positive, and each
// appended byte is followed by the terminator byte at 0x08CB7430. Returns the string.
void func_08AB3258(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    put(rt, string, 0x08D74FD0u + 0xCu);
    for (;;) {
        const u32 character = call(rt, ctx, 0x08AB2B50u, {source});
        if (character == 0xFFFFFFFFu) break;
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        const u32 data = word(rt, string);
        const u32 new_length = word(rt, data - 0xCu) + 1u;
        if (word(rt, data - 8u) < new_length || signed_of(word(rt, data - 4u)) > 0) {
            call(rt, ctx, 0x08B864ECu, {string, new_length});
        }
        u32 current = word(rt, string);
        const u32 length = word(rt, current - 0xCu);
        const u32 terminator = u8_at(rt, 0x08CB7430u);
        put8(rt, current + length, byte);
        current = word(rt, string);
        put(rt, current - 4u, 0u);
        put(rt, current - 0xCu, new_length);
        put8(rt, current + new_length, terminator);
    }
    give(ctx, string);
}

} // namespace st_08AADB10
} // namespace gt::game

GT_DECOMP(0x08AADB10u, gt::game::st_08AADB10::func_08AADB10, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE288u, gt::game::st_08AADB10::func_08AAE288, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE358u, gt::game::st_08AADB10::func_08AAE358, gt::ReturnKind::Word);
GT_DECOMP(0x08AAF55Cu, gt::game::st_08AADB10::func_08AAF55C, gt::ReturnKind::Word);
GT_DECOMP(0x08AAFB68u, gt::game::st_08AADB10::func_08AAFB68, gt::ReturnKind::Word);
GT_DECOMP(0x08AAFF20u, gt::game::st_08AADB10::func_08AAFF20, gt::ReturnKind::Word);
GT_DECOMP(0x08AB11CCu, gt::game::st_08AADB10::func_08AB11CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB16A4u, gt::game::st_08AADB10::func_08AB16A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AB2978u, gt::game::st_08AADB10::func_08AB2978, gt::ReturnKind::Word);
GT_DECOMP(0x08AB2C5Cu, gt::game::st_08AADB10::func_08AB2C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB315Cu, gt::game::st_08AADB10::func_08AB315C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3258u, gt::game::st_08AADB10::func_08AB3258, gt::ReturnKind::Word);
