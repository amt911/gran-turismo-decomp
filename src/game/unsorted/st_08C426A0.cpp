// Structured rewrites of functions from 08C426A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C426A0 {

using namespace gt::game::structured;

namespace {

// The script stream has no alignment: its 16-bit operands are read a byte at a time.
static u32 halfword_zr921(Runtime &rt, u32 address) {
    const u32 low = u8_at(rt, address);
    return low | u8_at(rt, address + 1u) << 8;
}

static u32 signed_halfword_zr921(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(halfword_zr921(rt, address))));
}

// Moves the script cursor to the jump entry at `entry`, then along the signed offset stored there.
static void follow_jump_zr921(Runtime &rt, u32 cursor, u32 entry) {
    put(rt, cursor, entry);
    const u32 offset = signed_halfword_zr921(rt, entry);
    put(rt, cursor, entry + 2u + offset);
}

// Reads `count` float operands from `from`, moving the script cursor past each one.
static void read_floats_zr921(Runtime &rt, u32 cursor, u32 from, float *values, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        values[i] = float_of(unaligned_word(rt, from + 4u * i));
        put(rt, cursor, from + 4u * i + 4u);
    }
}

} // namespace

// Runs one opcode of a script: `cursor` points to the script position, `context` holds the owner and the constant pool,
// `object` and `latch` are used by a few opcodes and `mode` by the built-in selectors. Returns 0 for opcode 0, else 1.
void func_08C426A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 latch = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 context = argument(ctx, 3);
    const u32 cursor = argument(ctx, 4);
    const u32 mode = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 at = word(rt, cursor);
    const u32 pool = word(rt, context + 0xCu);
    const u32 opcode = u8_at(rt, at);
    const u32 operand = at + 1u;
    put(rt, cursor, operand);
    u32 result = 1u;

    switch (opcode) {
    case 0x00:
        result = 0u;
        break;
    case 0x02: {
        const u32 value = halfword_zr921(rt, operand);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08AFA170u, {object, value, context, 0u});
        break;
    }
    case 0x03: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        call(rt, ctx, 0x08AF8BB4u, {object, value});
        break;
    }
    case 0x04: {
        const u32 value = halfword_zr921(rt, operand);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08AF8BB4u, {object, value});
        break;
    }
    case 0x3B: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08AF8BB4u, {object, value});
        break;
    }
    case 0x3C: {
        const u32 value = halfword_zr921(rt, operand);
        put(rt, cursor, at + 5u);
        call(rt, ctx, 0x08AF8BB4u, {object, value});
        break;
    }
    case 0x3E:
        call(rt, ctx, 0x08B569A0u);
        put(rt, cursor, word(rt, cursor) + 2u);
        break;
    case 0x2B: {
        const float value = float_of(unaligned_word(rt, operand));
        put(rt, cursor, at + 5u);
        call(rt, ctx, 0x08B53844u, {}, {value});
        break;
    }
    case 0x2C:
        if (u8_at(rt, latch + 8u) == 0u) {
            put8(rt, latch + 8u, 1u);
            call(rt, ctx, 0x08AF96C0u, {object, 2u, extra, context});
        }
        break;
    case 0x0B: {
        const u32 count = u8_at(rt, operand);
        const u32 table = at + 2u;
        put(rt, cursor, table + count * 12u);
        const bool taken = (word(rt, context + 0x28u) & 1u) != 0u || call(rt, ctx, 0x08B543B4u, {count, table}) != 0u;
        const u32 next = word(rt, cursor);
        if (taken) {
            put(rt, cursor, next + 2u);
        } else {
            put(rt, cursor, next + 2u + signed_halfword_zr921(rt, next));
        }
        break;
    }
    case 0x09:
        put(rt, cursor, at + 2u + u8_at(rt, operand));
        break;
    case 0x0A:
        put(rt, cursor, at + 3u + signed_halfword_zr921(rt, operand));
        break;
    case 0x05: {
        // A switch: the selector picks one of `count` jump entries.
        const u32 selector = signed_halfword_zr921(rt, operand);
        put(rt, cursor, at + 3u);
        const s32 count = signed_of(u8_at(rt, at + 3u));
        put(rt, cursor, at + 4u);
        s32 pick = 0;
        if (signed_of(selector) < 0x2710) {
            const u32 owner = word(rt, context + 4u);
            pick = signed_of(call_virtual(rt, ctx, owner, 0x10u, {owner, selector}));
        } else if (selector == 0x2710u) {
            if (word(rt, 0x08D472B0u) == 1u) {
                pick = 1;
            } else if (mode == 5u) {
                pick = 2;
            }
        } else if (selector == 0x2711u) {
            if (mode == 1u || mode == 4u) {
                pick = 1;
            } else if (mode == 2u) {
                pick = 2;
            }
        } else if (selector == 0x2712u) {
            if (word(rt, 0x08D47268u) == 0u) {
                pick = 1;
            } else if (word(rt, 0x08D47264u) == 1u) {
                pick = 2;
            }
        }
        const u32 entries = word(rt, cursor);
        if (pick < count) {
            follow_jump_zr921(rt, cursor, entries + static_cast<u32>(pick) * 2u);
        } else {
            put(rt, cursor, entries + static_cast<u32>(count) * 2u);
        }
        break;
    }
    case 0x06: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        const u32 owner = word(rt, context + 4u);
        call_virtual(rt, ctx, owner, 0x10u, {owner, value});
        break;
    }
    case 0x07: {
        const u32 value = signed_halfword_zr921(rt, operand);
        put(rt, cursor, at + 3u);
        const u32 owner = word(rt, context + 4u);
        call_virtual(rt, ctx, owner, 0x10u, {owner, value});
        break;
    }
    case 0x08: {
        // A switch on a computed level; the operands are three words and a scale.
        float level = 0.0f;
        u32 position = operand;
        if (u8_at(rt, 0x08CE0A0Du) != 0u) {
            const u32 owner = word(rt, context + 4u);
            u32 values = 0u;
            if (owner != 0u) values = call_virtual(rt, ctx, owner, 0x14u, {owner, extra}, {level});
            if (values == 0u) {
                values = frame.at(0u);
                for (u32 i = 0u; i < 3u; ++i) put(rt, values + 4u * i, unaligned_word(rt, at + 1u + 4u * i));
            }
            const u32 scale_at = at + 0xDu;
            const float scale = float_of(unaligned_word(rt, scale_at));
            const u32 table = word(rt, 0x08CE0A08u);
            const float factor = call_float(rt, ctx, 0x08B5420Cu,
                                            {values, table, u8_at(rt, scale_at + 1u) << 8, u8_at(rt, scale_at), values});
            level = psp_mul(psp_mul(factor, scale), 1000.0f);
            position = word(rt, cursor);
        }
        position += 0x10u;
        put(rt, cursor, position);
        const u32 owner = word(rt, context + 4u);
        u32 index;
        if (owner != 0u) {
            index = call_virtual(rt, ctx, owner, 0x18u, {owner}, {level});
            position = word(rt, cursor);
        } else {
            index = call(rt, ctx, 0x08AF826Cu, {0u}, {level});
        }
        const u32 count = u8_at(rt, position);
        if (!(signed_of(index) < signed_of(count))) index = count - 1u;
        follow_jump_zr921(rt, cursor, position + 1u + index * 2u);
        break;
    }
    case 0x0D: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        call(rt, ctx, 0x08B56A00u, {value});
        break;
    }
    case 0x0E:
        call(rt, ctx, 0x08B569A0u);
        break;
    case 0x0F:
        call(rt, ctx, 0x08B56940u);
        break;
    case 0x10:
        call(rt, ctx, 0x08B568DCu, {operand});
        put(rt, cursor, word(rt, cursor) + 0x40u);
        break;
    case 0x11:
        call(rt, ctx, 0x08B565F8u, {operand});
        put(rt, cursor, word(rt, cursor) + 0x40u);
        break;
    case 0x12:
    case 0x13:
    case 0x44: {
        float vector[3];
        read_floats_zr921(rt, cursor, operand, vector, 3u);
        call(rt, ctx, opcode == 0x13u ? 0x08B562E0u : 0x08B56364u, {}, {vector[0], vector[1], vector[2]});
        if (opcode == 0x44u) {
            float second[3];
            read_floats_zr921(rt, cursor, word(rt, cursor), second, 3u);
            call(rt, ctx, 0x08B562E0u, {}, {second[0], second[1], second[2]});
        }
        break;
    }
    case 0x14:
    case 0x37: {
        float vector[4];
        read_floats_zr921(rt, cursor, operand, vector, 4u);
        call(rt, ctx, opcode == 0x14u ? 0x08B56250u : 0x08B52E00u, {}, {vector[0], vector[1], vector[2], vector[3]});
        break;
    }
    case 0x15:
    case 0x16:
    case 0x17: {
        const float value = float_of(unaligned_word(rt, operand));
        put(rt, cursor, at + 5u);
        const u32 target = opcode == 0x15u ? 0x08B56128u : opcode == 0x16u ? 0x08B5606Cu : 0x08B55FB0u;
        call(rt, ctx, target, {}, {value});
        break;
    }
    case 0x38:
        put(rt, cursor, at + 0x11u);
        break;
    case 0x39: {
        // Four pool indices.
        u32 index[4];
        for (u32 i = 0u; i < 4u; ++i) {
            index[i] = halfword_zr921(rt, at + 1u + 2u * i);
            put(rt, cursor, at + 3u + 2u * i);
        }
        call(rt, ctx, 0x08B52E00u, {},
             {float_at(rt, pool + index[0] * 4u), float_at(rt, pool + index[1] * 4u), float_at(rt, pool + index[2] * 4u),
              float_at(rt, pool + index[3] * 4u)});
        break;
    }
    case 0x25:
    case 0x3A:
        put(rt, cursor, at + 9u);
        break;
    case 0x48: {
        const float unit = float_of(0x3B808081u);  // 1 / 255
        const u32 red = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        const u32 green = u8_at(rt, at + 2u);
        put(rt, cursor, at + 3u);
        const u32 blue = u8_at(rt, at + 3u);
        put(rt, cursor, at + 4u);
        call(rt, ctx, 0x08AF7E0Cu, {},
             {static_cast<float>(signed_of(red)) * unit, static_cast<float>(signed_of(green)) * unit,
              static_cast<float>(signed_of(blue)) * unit});
        break;
    }
    case 0x2D: {
        const u32 index = halfword_zr921(rt, operand);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08B565F8u, {pool + index * 4u});
        break;
    }
    case 0x2E:
    case 0x2F: {
        const u32 entry = pool + halfword_zr921(rt, operand) * 4u;
        put(rt, cursor, at + 3u);
        call(rt, ctx, opcode == 0x2Eu ? 0x08B56364u : 0x08B562E0u, {},
             {float_at(rt, entry), float_at(rt, entry + 4u), float_at(rt, entry + 8u)});
        break;
    }
    case 0x31: {
        const u32 entry = pool + halfword_zr921(rt, operand) * 4u;
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08B56250u, {},
             {float_at(rt, entry), float_at(rt, entry + 4u), float_at(rt, entry + 8u), float_at(rt, entry + 0xCu)});
        break;
    }
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35: {
        const u32 entry = pool + halfword_zr921(rt, operand) * 4u;
        put(rt, cursor, at + 3u);
        const u32 target = opcode == 0x32u   ? 0x08B56128u
                           : opcode == 0x33u ? 0x08B5606Cu
                           : opcode == 0x34u ? 0x08B55FB0u
                                             : 0x08B53844u;
        call(rt, ctx, target, {}, {float_at(rt, entry)});
        break;
    }
    case 0x36: {
        // A switch on a pool word.
        const u32 entry = pool + halfword_zr921(rt, operand) * 4u;
        put(rt, cursor, at + 3u);
        const s32 index = s32_at(rt, entry);
        const s32 count = signed_of(u8_at(rt, at + 3u));
        const u32 entries = at + 4u;
        put(rt, cursor, entries);
        if (index < count && index >= 0) {
            follow_jump_zr921(rt, cursor, entries + static_cast<u32>(index) * 2u);
        } else {
            put(rt, cursor, entries + static_cast<u32>(count) * 2u);
        }
        break;
    }
    case 0x41: {
        const u32 packed = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        const u32 value = u8_at(rt, at + 2u);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08B584D0u, {value + 0x400u, (packed & 0xFu) + 0x200u, (packed >> 4) + 0x200u});
        break;
    }
    case 0x42:
    case 0x43: {
        const u32 first = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        const u32 second = u8_at(rt, at + 2u);
        put(rt, cursor, at + 3u);
        const u32 third = u8_at(rt, at + 3u);
        put(rt, cursor, at + 5u);
        call(rt, ctx, opcode == 0x42u ? 0x08B584F4u : 0x08B583FCu, {first, second, third});
        break;
    }
    case 0x18:
        call(rt, ctx, 0x08B58874u, {0x70u});
        break;
    case 0x19:
        call(rt, ctx, 0x08B54FB8u, {0x70u});
        break;
    case 0x1A: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        call(rt, ctx, 0x08B587A8u, {value});
        break;
    }
    case 0x1B:
        call(rt, ctx, 0x08B58874u, {0x6Fu});
        break;
    case 0x1C:
        call(rt, ctx, 0x08B54FB8u, {0x6Fu});
        break;
    case 0x1D: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        const u32 amount = u8_at(rt, at + 2u);
        put(rt, cursor, at + 3u);
        call(rt, ctx, 0x08B5877Cu, {value}, {static_cast<float>(signed_of(amount)) / 255.0f});
        break;
    }
    case 0x22: {
        const u32 flags = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        call(rt, ctx, 0x08B58AD0u, {flags & 1u, bit_field(flags, 1u, 1u), bit_field(flags, 2u, 1u), bit_field(flags, 3u, 1u)});
        break;
    }
    case 0x23:
        call(rt, ctx, 0x08B58A74u, {0u});
        break;
    case 0x24:
        call(rt, ctx, 0x08B58A74u, {1u});
        break;
    case 0x26:
        call(rt, ctx, 0x08B58874u, {0x6Au});
        break;
    case 0x27:
        call(rt, ctx, 0x08B54FB8u, {0x6Au});
        break;
    case 0x28:
        call(rt, ctx, 0x08B587D0u, {2u});
        break;
    case 0x29:
        call(rt, ctx, 0x08B587D0u, {1u});
        break;
    case 0x2A: {
        const u32 inverted = call(rt, ctx, 0x08B587ECu) ^ 1u;
        call(rt, ctx, 0x08B587D0u, {inverted != 0u ? 1u : 2u});
        break;
    }
    case 0x3D:
        call(rt, ctx, 0x08B57074u, {0u});
        break;
    case 0x45: {
        const u32 value = u8_at(rt, operand);
        put(rt, cursor, at + 2u);
        call(rt, ctx, 0x08AF7CC4u, {value});
        break;
    }
    default:
        break;
    }
    give(ctx, result);
}

} // namespace st_08C426A0
} // namespace gt::game

GT_DECOMP(0x08C426A0u, gt::game::st_08C426A0::func_08C426A0, gt::ReturnKind::Word);
