// Structured rewrites of functions from 08B6E52C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6E52C {

using namespace gt::game::structured;

namespace {

static u32 low_200(u64 pair) { return static_cast<u32>(pair); }
static u32 high_200(u64 pair) { return static_cast<u32>(pair >> 32); }
// (value + bias) - bias through the soft-float add (0x08B71328) and subtract (0x08B712B0), with the bias picked by the sign.
static u64 round_by_bias_200(Runtime &rt, AllegrexContext &ctx, u32 sign, u32 low, u32 high) {
    const u32 bias = 0x08C966A0u + sign * 8u;
    const u32 bias_low = word(rt, bias), bias_high = word(rt, bias + 4u);
    const u64 sum = call_wide(rt, ctx, 0x08B71328u, {bias_low, bias_high, low, high});
    return call_wide(rt, ctx, 0x08B712B0u, {low_200(sum), high_200(sum), bias_low, bias_high});
}
// The interpreter's state is 0x99C bytes.
static void copy_state_200(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x99Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Rounds the double in a0 (low) / a1 (high) to an integral value, halves going to even (rint), and returns it in v0 / v1.
// An exponent of 0x400 (infinity or NaN) returns the value added to itself.
void func_08B6E52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 sign = high >> 31;
    const u32 field = bit_field(high, 20u, 11u);
    const s32 exponent = signed_of(field) - 0x3FF;
    if (exponent >= 0x14) {
        if (exponent >= 0x34) {
            if (exponent != 0x400) {
                give_pair(ctx, low, high);
                return;
            }
            const u64 doubled = call_wide(rt, ctx, 0x08B71328u, {low, high, low, high});
            give_pair(ctx, low_200(doubled), high_200(doubled));
            return;
        }
        // The fraction bits are all in the low word.
        const u32 shift = field - 0x413u;
        u32 mask = 0xFFFFFFFFu >> (shift & 31u);
        if ((low & mask) == 0u) {
            give_pair(ctx, low, high);
            return;
        }
        mask >>= 1;
        u32 kept_low = low;
        if ((low & mask) != 0u) kept_low = (low & ~mask) | static_cast<u32>(0x40000000 >> (shift & 31u));
        const u64 rounded = round_by_bias_200(rt, ctx, sign, kept_low, high);
        give_pair(ctx, low_200(rounded), high_200(rounded));
        return;
    }
    if (exponent < 0) {
        if ((low | with_bit_field(high, 0u, 31u, 1u)) == 0u) {
            give_pair(ctx, low, high);
            return;
        }
        u32 fraction = low | with_bit_field(high, 0u, 20u, 12u);
        fraction |= 0u - fraction;
        const u32 marked_high = ((fraction >> 12) & 0x80000u) | with_bit_field(high, 0u, 0u, 17u);
        const u64 rounded = round_by_bias_200(rt, ctx, sign, low, marked_high);
        give_pair(ctx, low_200(rounded), with_bit_field(high_200(rounded), 0u, 31u, 1u) | (sign << 31));
        return;
    }
    u32 mask = static_cast<u32>(0xFFFFF >> (exponent & 31));
    if ((low | (mask & high)) == 0u) {
        give_pair(ctx, low, high);
        return;
    }
    mask >>= 1;
    u32 kept_low = low;
    u32 kept_high = high;
    if ((low | (high & mask)) != 0u) {
        if (exponent == 0x13) {
            kept_low = 0x40000000u;
        } else {
            kept_high = (high & ~mask) | static_cast<u32>(0x20000 >> (exponent & 31));
        }
    }
    const u64 rounded = round_by_bias_200(rt, ctx, sign, kept_low, kept_high);
    give_pair(ctx, low_200(rounded), high_200(rounded));
}

// Converts the double in a0 / a1 to an unsigned 32-bit integer: below the limit at 0x08CB6910 it converts directly, otherwise it
// subtracts the limit first and adds 0x80000000 to the result.
void func_08B6F110(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 limit_low = word(rt, 0x08CB6910u), limit_high = word(rt, 0x08CB6914u);
    if (signed_of(call(rt, ctx, 0x08B71B30u, {low, high, limit_low, limit_high})) < 0) {
        call(rt, ctx, 0x08B71DC8u, {low, high, limit_low, limit_high});
        return;
    }
    const u64 reduced = call_wide(rt, ctx, 0x08B712B0u, {low, high, limit_low, limit_high});
    const u32 converted = call(rt, ctx, 0x08B71DC8u, {low_200(reduced), high_200(reduced)});
    give(ctx, converted + 0x80000000u);
}

// Converts the double in a0 / a1 to an unsigned 64-bit integer (v0 low, v1 high): the high word is the value times 2^-32, the
// low word what is left after taking that word times 2^32 away.
void func_08B6F1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const u32 down_low = word(rt, 0x08CB6918u), down_high = word(rt, 0x08CB691Cu);
    GuestFrame frame(ctx, 0x20u);
    const u64 scaled = call_wide(rt, ctx, 0x08B71394u, {low, high, down_low, down_high});
    const u32 upper = call(rt, ctx, 0x08B6F110u, {low_200(scaled), high_200(scaled)});
    u64 upper_value = call_wide(rt, ctx, 0x08B71CE0u, {upper});
    if (signed_of(upper) < 0) {
        const u32 wrap_low = word(rt, 0x08CB6920u), wrap_high = word(rt, 0x08CB6924u);
        upper_value = call_wide(rt, ctx, 0x08B71328u, {low_200(upper_value), high_200(upper_value), wrap_low, wrap_high});
    }
    const u32 up_low = word(rt, 0x08CB6928u), up_high = word(rt, 0x08CB692Cu);
    const u64 product = call_wide(rt, ctx, 0x08B71394u, {low_200(upper_value), high_200(upper_value), up_low, up_high});
    const u64 rest = call_wide(rt, ctx, 0x08B71328u, {low, high, low_200(product), high_200(product)});
    const u32 lower = call(rt, ctx, 0x08B6F110u, {low_200(rest), high_200(rest)});
    give_pair(ctx, lower, upper);
}

// Takes the double that 0x08B70F28 returns and converts it to an unsigned 64-bit integer (v0 low, v1 high) after scaling by
// the constants at 0x08CB6930 (down) and 0x08CB6940 (up).
void func_08B6F37C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u64 value = call_wide(rt, ctx, 0x08B70F28u);
    const u32 down_low = word(rt, 0x08CB6930u), down_high = word(rt, 0x08CB6934u);
    const u64 scaled = call_wide(rt, ctx, 0x08B71394u, {low_200(value), high_200(value), down_low, down_high});
    const u32 upper = call(rt, ctx, 0x08B6F110u, {low_200(scaled), high_200(scaled)});
    u64 upper_value = call_wide(rt, ctx, 0x08B71CE0u, {upper});
    if (signed_of(upper) < 0) {
        const u32 wrap_low = word(rt, 0x08CB6938u), wrap_high = word(rt, 0x08CB693Cu);
        upper_value = call_wide(rt, ctx, 0x08B71328u, {low_200(upper_value), high_200(upper_value), wrap_low, wrap_high});
    }
    const u32 up_low = word(rt, 0x08CB6940u), up_high = word(rt, 0x08CB6944u);
    const u64 product = call_wide(rt, ctx, 0x08B71394u, {low_200(upper_value), high_200(upper_value), up_low, up_high});
    const u64 rest = call_wide(rt, ctx, 0x08B71328u, {low_200(value), high_200(value), low_200(product), high_200(product)});
    const u32 lower = call(rt, ctx, 0x08B6F110u, {low_200(rest), high_200(rest)});
    give_pair(ctx, lower, upper);
}

// Bytecode interpreter: runs the code in [a0, a1) into the state block a3 while its clock (+0x9AC) is below the limit at
// a2+0x4D0. Opcodes fill the 8-byte {value, type} entries at the start of the block; 10 / 11 push and pop the whole block.
void func_08B73410(Runtime &rt, AllegrexContext &ctx) {
    u32 position = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 limits = argument(ctx, 2);
    const u32 state = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 locals = frame.at(0u);  // fixed: pushing a block moves sp
    // Stack blocks made by opcode 10; they stay until the function returns.
    std::vector<std::unique_ptr<GuestFrame>> stack_blocks;
    put(rt, state + 0x998u, 0u);
    if (!(position < end)) {
        give(ctx, 0u);
        return;
    }
    u32 clock = word(rt, state + 0x9ACu);
    if (!(clock < word(rt, limits + 0x4D0u))) {
        give(ctx, 0u);
        return;
    }
    u32 spare_block = 0u;
    for (;;) {
        const u32 opcode = u8_at(rt, position);
        const u32 family = opcode & 0xC0u;
        u32 next = position + 1u;
        if (family == 0x40u) {
            put(rt, state + 0x9ACu, clock + (opcode & 0x3Fu) * word(rt, state + 0x9B8u));
        } else if (family == 0x80u) {
            const u32 slot = opcode & 0x3Fu;
            put(rt, locals, slot);
            next = call(rt, ctx, 0x08B727A4u, {next, locals + 4u, slot});
            const u32 value = word(rt, state + 0x9B4u) * word(rt, locals + 4u);
            const u32 entry = state + word(rt, locals) * 8u;
            put(rt, entry + 4u, 1u);
            put(rt, entry, value);
        } else if (family == 0xC0u) {
            const u32 slot = opcode & 0x3Fu;
            put(rt, state + slot * 8u + 4u, 0u);
            put(rt, locals, slot);
        } else if (opcode >= 0x30u) {
            call(rt, ctx, 0x08B77B04u, {0u, end, clock, state});
            return;
        } else {
            switch (opcode) {
            case 0u:
                break;
            case 1u: {
                const u32 mode = u8_at(rt, state + 0x9C0u);
                const u32 found = call(rt, ctx, 0x08B72704u, {mode, limits});
                next = call(rt, ctx, 0x08B72830u, {mode, found, next, state + 0x9ACu});
                break;
            }
            case 2u:
                put(rt, state + 0x9ACu, clock + u8_at(rt, next) * word(rt, state + 0x9B8u));
                next = position + 2u;
                break;
            case 3u: {
                const u32 delta = u8_at(rt, next) | (u8_at(rt, next + 1u) << 8);
                put(rt, state + 0x9ACu, clock + delta * word(rt, state + 0x9B8u));
                next = position + 3u;
                break;
            }
            case 4u: {
                const u32 scale = word(rt, state + 0x9B8u);
                put(rt, state + 0x9ACu, clock + unaligned_word(rt, next) * scale);
                next = position + 5u;
                break;
            }
            case 5u:
            case 47u: {
                const u32 after_slot = call(rt, ctx, 0x08B727A4u, {next, locals});
                next = call(rt, ctx, 0x08B727A4u, {after_slot, locals + 4u});
                const u32 product = word(rt, state + 0x9B4u) * word(rt, locals + 4u);
                const u32 entry = state + word(rt, locals) * 8u;
                put(rt, entry + 4u, 1u);
                put(rt, entry, opcode == 47u ? 0u - product : product);
                break;
            }
            case 6u:
            case 7u:
            case 8u:
                next = call(rt, ctx, 0x08B727A4u, {next, locals});
                put(rt, state + word(rt, locals) * 8u + 4u, 0u);
                break;
            case 9u: {
                const u32 after_slot = call(rt, ctx, 0x08B727A4u, {next, locals});
                next = call(rt, ctx, 0x08B727A4u, {after_slot, locals + 0xCu});
                const u32 entry = state + word(rt, locals) * 8u;
                put(rt, entry, word(rt, locals + 0xCu));
                put(rt, entry + 4u, 2u);
                break;
            }
            case 10u: {
                u32 block = spare_block;
                if (block != 0u) {
                    spare_block = word(rt, block + 0x998u);
                } else {
                    stack_blocks.push_back(std::make_unique<GuestFrame>(ctx, 0x9B0u));
                    block = stack_blocks.back()->at(0u);
                }
                copy_state_200(rt, block, state);
                put(rt, state + 0x998u, block);
                break;
            }
            case 11u: {
                const u32 block = word(rt, state + 0x998u);
                copy_state_200(rt, state, block);
                put(rt, block + 0x998u, spare_block);
                spare_block = block;
                break;
            }
            case 12u: {
                const u32 after_first = call(rt, ctx, 0x08B727A4u, {next, state + 0x9A0u});
                next = call(rt, ctx, 0x08B727A4u, {after_first, locals + 4u});
                const u32 value = word(rt, locals + 4u);
                put(rt, state + 0x9A8u, 1u);
                put(rt, state + 0x99Cu, value);
                break;
            }
            case 13u:
                next = call(rt, ctx, 0x08B727A4u, {next, state + 0x9A0u});
                put(rt, state + 0x9A8u, 1u);
                break;
            case 14u:
                next = call(rt, ctx, 0x08B727A4u, {next, locals + 4u});
                put(rt, state + 0x99Cu, word(rt, locals + 4u));
                break;
            case 15u: {
                put(rt, state + 0x9A4u, next);
                put(rt, state + 0x9A8u, 2u);
                const u32 after = call(rt, ctx, 0x08B727A4u, {next, locals + 4u});
                next = after + word(rt, locals + 4u);
                break;
            }
            case 16u: {
                const u32 data = call(rt, ctx, 0x08B727A4u, {next, locals});
                const u32 entry = state + word(rt, locals) * 8u;
                put(rt, entry + 4u, 3u);
                put(rt, entry, data);
                const u32 after = call(rt, ctx, 0x08B727A4u, {data, locals + 4u});
                next = after + word(rt, locals + 4u);
                break;
            }
            case 17u: {
                const u32 after_slot = call(rt, ctx, 0x08B727A4u, {next, locals});
                next = call(rt, ctx, 0x08B727D8u, {after_slot, locals + 8u});
                const u32 value = word(rt, state + 0x9B4u) * word(rt, locals + 8u);
                const u32 entry = state + word(rt, locals) * 8u;
                put(rt, entry + 4u, 1u);
                put(rt, entry, value);
                break;
            }
            case 18u: {
                const u32 after_first = call(rt, ctx, 0x08B727A4u, {next, state + 0x9A0u});
                next = call(rt, ctx, 0x08B727D8u, {after_first, state + 0x99Cu});
                put(rt, state + 0x9A8u, 1u);
                break;
            }
            case 19u:
                next = call(rt, ctx, 0x08B727D8u, {next, state + 0x99Cu});
                break;
            case 45u:
                // Entries 0x10..0x1F become 0, 4, 8, ... of type 1.
                for (u32 index = 0x10u; index < 0x20u; ++index) {
                    put(rt, state + index * 8u, (index - 0x10u) * 4u);
                    put(rt, state + index * 8u + 4u, 1u);
                    put(rt, locals, index + 1u);
                }
                break;
            case 46u:
                next = call(rt, ctx, 0x08B727A4u, {next, limits + 0x4E4u});
                break;
            default:
                // Unknown opcodes 0x14..0x2C: a0 still holds the jump table's target.
                call(rt, ctx, 0x08B77B04u, {0x08B73498u, end, clock, state});
                return;
            }
        }
        if (!(next < end)) break;
        clock = word(rt, state + 0x9ACu);
        if (!(clock < word(rt, limits + 0x4D0u))) break;
        position = next;
    }
    give(ctx, 0u);
}

} // namespace st_08B6E52C
} // namespace gt::game

GT_DECOMP(0x08B6E52Cu, gt::game::st_08B6E52C::func_08B6E52C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6F110u, gt::game::st_08B6E52C::func_08B6F110, gt::ReturnKind::Word);
GT_DECOMP(0x08B6F1B8u, gt::game::st_08B6E52C::func_08B6F1B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B6F37Cu, gt::game::st_08B6E52C::func_08B6F37C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B73410u, gt::game::st_08B6E52C::func_08B73410, gt::ReturnKind::Word);
