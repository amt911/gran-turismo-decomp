// Structured rewrites of functions from 08C426A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C426A0 {

using namespace gt::game::structured;

namespace {

// The script stream has no alignment: its 16-bit operands are read a byte at a time.
static u32 halfword_zr921(Game &game, u32 address) {
    const u32 low = u8_at(game, address);
    return low | u8_at(game, address + 1u) << 8;
}

static u32 signed_halfword_zr921(Game &game, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(halfword_zr921(game, address))));
}

// Moves the script cursor to the jump entry at `entry`, then along the signed offset stored there.
static void follow_jump_zr921(Game &game, u32 cursor, u32 entry) {
    put(game, cursor, entry);
    const u32 offset = signed_halfword_zr921(game, entry);
    put(game, cursor, entry + 2u + offset);
}

// Reads `count` float operands from `from`, moving the script cursor past each one.
static void read_floats_zr921(Game &game, u32 cursor, u32 from, float *values, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        values[i] = float_of(unaligned_word(game, from + 4u * i));
        put(game, cursor, from + 4u * i + 4u);
    }
}

} // namespace

} // namespace st_08C426A0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C426A0;

// Runs one opcode of a script: `cursor` points to the script position, `context` holds the owner and the constant pool,
// `object` and `latch` are used by a few opcodes and `mode` by the built-in selectors. Returns 0 for opcode 0, else 1.
GT_FUNCTION(0x08C426A0u, execute_script_opcode, Word, (Game &game, Ptr<Object_088853F0_1> object, Ptr<Object_08C426A0_1> latch, u32 extra, Ptr<Object_08AF7FF8_1> context, Ptr<Object_08C426A0_4> cursor, u32 mode)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C426A0_at_> at = cursor->at;
    const Ptr<float> pool = context->float_pool;
    const u32 opcode = at->opcode;
    const Ptr<Object_08C426A0_at_> operand = at + 1u;
    cursor->at = operand;
    u32 result = 1u;

    switch (opcode) {
    case 0x00:
        result = 0u;
        break;
    case 0x02: {
        const u32 value = halfword_zr921(game, operand);
        cursor->at = at + 3u;
        run_one_or_all_track_entries(game, object, value, context, 0u);
        break;
    }
    case 0x03: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        draw_entry(game, object, value);
        break;
    }
    case 0x04: {
        const u32 value = halfword_zr921(game, operand);
        cursor->at = at + 3u;
        draw_entry(game, object, value);
        break;
    }
    case 0x3B: {
        const u32 value = operand->opcode;
        cursor->at = at + 3u;
        draw_entry(game, object, value);
        break;
    }
    case 0x3C: {
        const u32 value = halfword_zr921(game, operand);
        cursor->at = at + 5u;
        draw_entry(game, object, value);
        break;
    }
    case 0x3E:
        render::push_matrix(game);
        cursor->at = cursor->at + 2u;
        break;
    case 0x2B: {
        const float value = float_of(unaligned_word(game, operand));
        cursor->at = at + 5u;
        render::set_morph(game, value);
        break;
    }
    case 0x2C:
        if (latch->f8 == 0u) {
            latch->f8 = 1u;
            run_script_for_entry(game, object, 2u, extra, context);
        }
        break;
    case 0x0B: {
        const u32 count = operand->opcode;
        const Ptr<Object_08C426A0_at_> table = at + 2u;
        cursor->at = table + count * 12u;
        const bool taken = (context->flags & 1u) != 0u || render::any_point_visible(game, count, table) != 0u;
        const Ptr<Object_08C426A0_at_> next = cursor->at;
        if (taken) {
            cursor->at = next + 2u;
        } else {
            cursor->at = next + 2u + signed_halfword_zr921(game, next);
        }
        break;
    }
    case 0x09:
        cursor->at = at + 2u + operand->opcode;
        break;
    case 0x0A:
        cursor->at = at + 3u + signed_halfword_zr921(game, operand);
        break;
    case 0x05: {
        // A switch: the selector picks one of `count` jump entries.
        const u32 selector = signed_halfword_zr921(game, operand);
        cursor->at = at + 3u;
        const s32 count = signed_of(at->count);
        cursor->at = at + 4u;
        s32 pick = 0;
        if (signed_of(selector) < 0x2710) {
            const Ptr<Object_08AF6474_2> owner = context->bytecode;
            pick = signed_of(call_virtual(game, owner, 0x10u, {owner, selector}).v0);
        } else if (selector == 0x2710u) {
            if (g_script_mode == 1u) {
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
            if (g_range_high == 0u) {
                pick = 1;
            } else if (g_range_low == 1u) {
                pick = 2;
            }
        }
        const Ptr<Object_08C426A0_at_> entries = cursor->at;
        if (pick < count) {
            follow_jump_zr921(game, cursor, entries + static_cast<u32>(pick) * 2u);
        } else {
            cursor->at = entries + static_cast<u32>(count) * 2u;
        }
        break;
    }
    case 0x06: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        const Ptr<Object_08AF6474_2> owner = context->bytecode;
        call_virtual(game, owner, 0x10u, {owner, value});
        break;
    }
    case 0x07: {
        const u32 value = signed_halfword_zr921(game, operand);
        cursor->at = at + 3u;
        const Ptr<Object_08AF6474_2> owner = context->bytecode;
        call_virtual(game, owner, 0x10u, {owner, value});
        break;
    }
    case 0x08: {
        // A switch on a computed level; the operands are three words and a scale.
        float level = 0.0f;
        u32 position = operand;
        if (g_display_command_flag != 0u) {
            const Ptr<Object_08AF6474_2> owner = context->bytecode;
            Ptr<u32> values = 0u;
            if (owner != 0u) values = call_virtual(game, owner, 0x14u, {owner, extra}, {level}).v0;
            if (values == 0u) {
                values = frame.at(0u);
                for (u32 i = 0u; i < 3u; ++i) put(game, values + 4u * i, unaligned_word(game, at + 1u + 4u * i));
            }
            const u32 scale_at = at + 0xDu;
            const float scale = float_of(unaligned_word(game, scale_at));
            const u32 table = g_size_on_screen_scale;
            const float factor = render::size_on_screen_with(game, values, table);
            level = psp_mul(psp_mul(factor, scale), 1000.0f);
            position = cursor->at;
        }
        position += 0x10u;
        cursor->at = position;
        const Ptr<Object_08AF6474_2> owner = context->bytecode;
        u32 index;
        if (owner != 0u) {
            index = call_virtual(game, owner, 0x18u, {owner}, {level}).v0;
            position = cursor->at;
        } else {
            index = get_threshold_band(game, level);
        }
        const u32 count = u8_at(game, position);
        if (!(signed_of(index) < signed_of(count))) index = count - 1u;
        follow_jump_zr921(game, cursor, position + 1u + index * 2u);
        break;
    }
    case 0x0D: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        render::select_matrices(game, value);
        break;
    }
    case 0x0E:
        render::push_matrix(game);
        break;
    case 0x0F:
        render::pop_matrix(game);
        break;
    case 0x10:
        render::load_matrix(game, operand);
        cursor->at = cursor->at + 0x40u;
        break;
    case 0x11:
        render::multiply_matrix_unaligned(game, operand);
        cursor->at = cursor->at + 0x40u;
        break;
    case 0x12:
    case 0x13:
    case 0x44: {
        float vector[3];
        read_floats_zr921(game, cursor, operand, vector, 3u);
        call_address(game, opcode == 0x13u ? 0x08B562E0u : 0x08B56364u, {}, {vector[0], vector[1], vector[2]});
        if (opcode == 0x44u) {
            float second[3];
            read_floats_zr921(game, cursor, cursor->at, second, 3u);
            render::scale(game, second[0], second[1], second[2]);
        }
        break;
    }
    case 0x14:
    case 0x37: {
        float vector[4];
        read_floats_zr921(game, cursor, operand, vector, 4u);
        call_address(game, opcode == 0x14u ? 0x08B56250u : 0x08B52E00u, {}, {vector[0], vector[1], vector[2], vector[3]});
        break;
    }
    case 0x15:
    case 0x16:
    case 0x17: {
        const float value = float_of(unaligned_word(game, operand));
        cursor->at = at + 5u;
        const u32 target = opcode == 0x15u ? 0x08B56128u : opcode == 0x16u ? 0x08B5606Cu : 0x08B55FB0u;
        call_address(game, target, {}, {value});
        break;
    }
    case 0x38:
        cursor->at = at + 0x11u;
        break;
    case 0x39: {
        // Four pool indices.
        u32 index[4];
        for (u32 i = 0u; i < 4u; ++i) {
            index[i] = halfword_zr921(game, at + 1u + 2u * i);
            cursor->at = at + 3u + 2u * i;
        }
        render::set_mesh_ambient_low(game, pool[index[0]], pool[index[1]], pool[index[2]], pool[index[3]]);
        break;
    }
    case 0x25:
    case 0x3A:
        cursor->at = at + 9u;
        break;
    case 0x48: {
        const float unit = float_of(0x3B808081u);  // 1 / 255
        const u32 red = operand->opcode;
        cursor->at = at + 2u;
        const u32 green = at->green;
        cursor->at = at + 3u;
        const u32 blue = at->count;
        cursor->at = at + 4u;
        set_scaled_fog_colour(game, static_cast<float>(signed_of(red)) * unit, static_cast<float>(signed_of(green)) * unit, static_cast<float>(signed_of(blue)) * unit);
        break;
    }
    case 0x2D: {
        const u32 index = halfword_zr921(game, operand);
        cursor->at = at + 3u;
        render::multiply_matrix_unaligned(game, pool + index * 4u);
        break;
    }
    case 0x2E:
    case 0x2F: {
        const u32 entry = pool + halfword_zr921(game, operand) * 4u;
        cursor->at = at + 3u;
        call_address(game, opcode == 0x2Eu ? 0x08B56364u : 0x08B562E0u, {}, {float_at(game, entry), float_at(game, entry + 4u), float_at(game, entry + 8u)});
        break;
    }
    case 0x31: {
        const u32 entry = pool + halfword_zr921(game, operand) * 4u;
        cursor->at = at + 3u;
        render::rotate(game, float_at(game, entry), float_at(game, entry + 4u), float_at(game, entry + 8u), float_at(game, entry + 0xCu));
        break;
    }
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35: {
        const Ptr<float> entry = address_of(pool[halfword_zr921(game, operand)]);
        cursor->at = at + 3u;
        const u32 target = opcode == 0x32u   ? 0x08B56128u
                           : opcode == 0x33u ? 0x08B5606Cu
                           : opcode == 0x34u ? 0x08B55FB0u
                                             : 0x08B53844u;
        call_address(game, target, {}, {*entry});
        break;
    }
    case 0x36: {
        // A switch on a pool word.
        const Ptr<float> entry = address_of(pool[halfword_zr921(game, operand)]);
        cursor->at = at + 3u;
        const s32 index = signed_of(bits(*entry));
        const s32 count = signed_of(at->count);
        const Ptr<Object_08C426A0_at_> entries = at + 4u;
        cursor->at = entries;
        if (index < count && index >= 0) {
            follow_jump_zr921(game, cursor, entries + static_cast<u32>(index) * 2u);
        } else {
            cursor->at = entries + static_cast<u32>(count) * 2u;
        }
        break;
    }
    case 0x41: {
        const u32 packed = operand->opcode;
        cursor->at = at + 2u;
        const u32 value = at->green;
        cursor->at = at + 3u;
        render::set_blend(game, value + 0x400u, (packed & 0xFu) + 0x200u, (packed >> 4) + 0x200u);
        break;
    }
    case 0x42:
    case 0x43: {
        const u32 first = operand->opcode;
        cursor->at = at + 2u;
        const u32 second = at->green;
        cursor->at = at + 3u;
        const u32 third = at->count;
        cursor->at = at + 5u;
        call_address(game, opcode == 0x42u ? 0x08B584F4u : 0x08B583FCu, {first, second, third});
        break;
    }
    case 0x18:
        render::enable(game, 0x70u);
        break;
    case 0x19:
        render::disable(game, 0x70u);
        break;
    case 0x1A: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        render::set_depth_test(game, value);
        break;
    }
    case 0x1B:
        render::enable(game, 0x6Fu);
        break;
    case 0x1C:
        render::disable(game, 0x6Fu);
        break;
    case 0x1D: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        const u32 amount = at->green;
        cursor->at = at + 3u;
        render::set_alpha_test_scaled(game, value, static_cast<float>(signed_of(amount)) / 255.0f);
        break;
    }
    case 0x22: {
        const u32 flags = operand->opcode;
        cursor->at = at + 2u;
        render::set_colour_written(game, flags & 1u, bit_field(flags, 1u, 1u), bit_field(flags, 2u, 1u), bit_field(flags, 3u, 1u));
        break;
    }
    case 0x23:
        render::set_depth_written(game, 0u);
        break;
    case 0x24:
        render::set_depth_written(game, 1u);
        break;
    case 0x26:
        render::enable(game, 0x6Au);
        break;
    case 0x27:
        render::disable(game, 0x6Au);
        break;
    case 0x28:
        render::set_culled_side(game, 2u);
        break;
    case 0x29:
        render::set_culled_side(game, 1u);
        break;
    case 0x2A: {
        const u32 inverted = render::culled_side(game) ^ 1u;
        render::set_culled_side(game, inverted != 0u ? 1u : 2u);
        break;
    }
    case 0x3D:
        func_08B57074(game);
        break;
    case 0x45: {
        const u32 value = operand->opcode;
        cursor->at = at + 2u;
        bind_sprite_texture(game, value);
        break;
    }
    default:
        break;
    }
    return result;
}

} // namespace gt::game
