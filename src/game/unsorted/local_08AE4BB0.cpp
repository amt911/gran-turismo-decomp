// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 evaluate(Game &game, u32 self, u32 deflt) {
    return func_08AE3DB4(game, self, deflt);
}

void keep_message(Game &game, u32 self, u32 saved) {
    put(game, self + 0x48u, saved);
    put(game, self + 0x4Cu, 0u);
}

u32 div_lo(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
}

u32 div_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
}

} // namespace

// Dispatch a SESQ message object's opcode (a0 = interpreter context, a1 = message object, a2 = unknown-message flag).
GT_FUNCTION(0x08AE4BB0u, func_08AE4BB0, Word, (Game &game, u32 context, u32 message, u32 flag)) {
    Frame frame(game, 0x50u);
    const u32 saved = word(game, message + 0x48u);  // s4: restored by the arms that keep the message

    u32 token;
    for (;;) {
        token = call_pointer(game, word(game, message + 0x34u), {message}).v0;
        if ((token & 0xF0u) >= 0xA0u) break;
        // Below 0xA0 the object is a compound message: expand it through fn_38 while it reports progress, else give up.
        if (static_cast<s32>(call_pointer(game, word(game, message + 0x38u), {message}).v0) <= 0) {
            return 0u;
        }
    }

    switch (token) {  // the original indexes the table at 0x08C91574 by token - 0xB0 (< 0x50); anything else is the default arm
    case 0xB0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        (void)evaluate(game, message, 0u);
        func_08AE4A90(game, context, message, value1, value2, value3);
        return 1u;
    }
    case 0xB1u: {
        const u32 value1 = evaluate(game, message, 0u);
        func_08AE4AFC(game, context, message, value1, 0u);
        return 1u;
    }
    case 0xB2u: {
        const u32 value1 = evaluate(game, message, 0u);
        func_08AE4AFC(game, context, message, value1, 1u);
        return 1u;
    }
    case 0xB3u: {
        const u32 value1 = evaluate(game, message, 0u);
        if (func_08AE4B68(game, context, message, value1) == 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xC0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        func_08AE4688(game, message, value1, value2, value3, value4, value5, value6);
        return 1u;
    }
    case 0xC1u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        func_08AE4778(game, message, value1, value2, value3);
        return 1u;
    }
    case 0xC2u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0xCu);
        const u32 value3 = evaluate(game, message, 0xCu);
        const u32 value4 = evaluate(game, message, 0u);
        func_08AE47C4(game, message, value1, value2, value3, value4);
        return 1u;
    }
    case 0xC3u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        const u32 value7 = evaluate(game, message, 0u);
        const u32 value8 = evaluate(game, message, 0u);
        const u32 value9 = evaluate(game, message, 0u);
        const u32 value10 = evaluate(game, message, 0u);
        const u32 value11 = evaluate(game, message, 0u);
        put(game, frame.at(0u), value8);
        put(game, frame.at(4u), value9);
        put(game, frame.at(8u), value10);
        put(game, frame.at(0xCu), value11);
        func_08AE493C(game, message, value1, value2, value3, value4, value5, value6, value7);
        return 1u;
    }
    case 0xD0u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        const u32 value4 = evaluate(game, message, 0x1000u);
        func_08AE4488(game, message, value1, value2, value3, value4);
        return 1u;
    }
    case 0xD1u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        func_08AE4634(game, message, value1, 0u, value2);
        return 1u;
    }
    case 0xD2u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        func_08AE4634(game, message, value1, 1u, value2);
        return 1u;
    }
    case 0xD3u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        if (value2 == 0u) {
            // a0 is the signed halfword at +0x1A of the message object.
            const u32 half = static_cast<u32>(s16_at(game, message + 0x1Au));
            if ((func_08AE8684(game, half, value1) & 1u) != 0u) {
                keep_message(game, message, saved);
                return 0u;
            }
            return 1u;
        }
        if (value2 != 1u) {
            return 1u;
        }
        if (func_08AE4994(game, message, value1) == 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xD4u:
    case 0xD5u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0x1000u);
        const u32 value4 = evaluate(game, message, 0x80u);
        const u32 value5 = evaluate(game, message, 0u);
        const u32 value6 = evaluate(game, message, 0u);
        const u32 value7 = evaluate(game, message, 0u);
        if (token == 0xD4u) {
            func_08AE44C8(game, message, value1, value2, value3, value4, value5, value6, value7);
        } else {
            func_08AE4518(game, message, value1, value2, value3, value4, value5, value6, value7);
        }
        return 1u;
    }
    case 0xE0u:
    case 0xE1u:
    case 0xE2u:
    case 0xE3u:
    case 0xE4u:
    case 0xE5u:
    case 0xE6u:
    case 0xE7u:
    case 0xE8u: {
        // The arithmetical message: fn_34 answer t, fn_08AE3D30(self, t & 0xF) picks the destination, and the two
        // operands come from the evaluations that follow.
        const u32 t = call_pointer(game, word(game, message + 0x34u), {message}).v0;
        const u32 destination = func_08AE3D30(game, message, t & 0xFu);
        const u32 left = evaluate(game, message, 0u);
        const u32 right = evaluate(game, message, 0u);
        const u32 kind = t & 0xF0u;
        if (kind != 0x30u && kind != 0x40u) {  // a target that is neither the sequence nor a data register
            return 1u;
        }
        u32 value = left;
        switch (token - 0xE0u) {
        case 0x0u: break;                                        // s5 alone
        case 0x1u: value = left + right; break;
        case 0x2u: value = left - right; break;
        case 0x3u: value = left * right; break;                  // mult: the low word
        case 0x4u: value = div_lo(left, func_08AE4BA4(game, right, 1u)); break;  // the divisor is func_08AE4BA4(s6, 1)
        case 0x5u: value = div_hi(left, func_08AE4BA4(game, right, 1u)); break;
        case 0x6u: value = left & right; break;
        case 0x7u: value = left | right; break;
        default: value = left ^ right; break;
        }
        if (kind == 0x30u) {
            func_08ADEA5C(game, destination, value);
        } else {
            func_08AE3C84(game, message, destination, value);
        }
        return 1u;
    }
    case 0xF0u:
        return 1u;
    case 0xF1u: {
        const u32 value1 = evaluate(game, message, 0u);
        func_08AE4144(game, message, value1);
        return 1u;
    }
    case 0xF2u: {
        const u32 value1 = evaluate(game, message, 0u);
        if (func_08AE417C(game, message, value1, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF3u: {
        const u32 value1 = evaluate(game, message, 0u);
        func_08AE3678(game, message, value1);
        return 1u;
    }
    case 0xF4u: {
        if (func_08AE3708(game, message) != 0u) {
            return 1u;
        }
        keep_message(game, message, saved);
        return 0u;
    }
    case 0xF5u:
    case 0xF6u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        // 0xF5 returns when the two differ; 0xF6 when they are equal.
        const bool same = value1 == value2;
        if (token == 0xF5u ? !same : same) {
            return 1u;
        }
        if (func_08AE417C(game, message, value3, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF7u:
    case 0xF8u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        // 0xF7 leaves when !(r1 < r2); 0xF8 leaves when r2 < r1. Both signed (`slt`).
        const bool ordered = token == 0xF7u ? static_cast<s32>(value1) < static_cast<s32>(value2)
                                         : static_cast<s32>(value2) < static_cast<s32>(value1);
        if (token == 0xF7u ? !ordered : ordered) {
            return 1u;
        }
        if (func_08AE417C(game, message, value3, saved) != 0u) {
            return 0u;
        }
        return 1u;
    }
    case 0xF9u: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 owner = word(game, message + 0x10u);
        func_08AE0CD8(game, word(game, word(game, owner + 0x10u) + 8u), value1);
        return 1u;
    }
    case 0xFAu: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        func_08AE4230(game, message, value1, value2);
        return 1u;
    }
    case 0xFBu: {
        const u32 value1 = evaluate(game, message, 0u);
        const u32 value2 = evaluate(game, message, 0u);
        const u32 value3 = evaluate(game, message, 0u);
        func_08AE430C(game, message, value1, value2, value3);
        return 1u;
    }
    case 0xFEu: {
        (void)evaluate(game, message, 0u);
        if ((word(game, 0x08CDFB3Cu) & 4u) != 0u) {  // the debug flag's bit 2 traces the message
            func_08AD8464(game, 0x08C9156Cu);
        }
        return 1u;
    }
    case 0xFFu:
        put8(game, message + 0x55u, 1u);
        return 1u;
    default: {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {  // the debug flag's bit 0 logs the unknown message
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x7FFu, 0x08C91550u);
        }
        if (flag != 0u) put8(game, message + 0x55u, 1u);
        return 1u;
    }
    }
}

} // namespace gt::game
