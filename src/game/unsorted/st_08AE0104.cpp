// Structured rewrites of functions from 08AE0104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE0104 {

using namespace gt::game::structured;

namespace {

// The value limited to [-0x80, 0x80], both ends included.
static u32 clamp_to_128_838(u32 value) {
    const s32 number = signed_of(value);
    if (number < -0x80) return static_cast<u32>(-0x80);
    return number < 0x80 ? value : 0x80u;
}

// A list node whose word at +8 is negative ends its list: the node, or 0 for such a node. v0 keeps the sign test.
static u32 live_node_838(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

} // namespace

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE006C with the object (a0).
void func_08AE0104(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = clamp_to_128_838(argument(ctx, 1));
    const u32 second = clamp_to_128_838(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 first_converted = call(rt, ctx, 0x08ADFC5Cu, {first, first});
    const u32 second_converted = call(rt, ctx, 0x08ADFC5Cu, {second});
    call(rt, ctx, 0x08AE006Cu, {object, first_converted, second_converted});
}

// Forwards a0-a2 to 0x08AE0830 with 0 as the fourth argument.
void func_08AE0814(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AE0830u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), 0u});
}

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE22E8 with the object (a0).
void func_08AE2434(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = clamp_to_128_838(argument(ctx, 1));
    const u32 second = clamp_to_128_838(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 first_converted = call(rt, ctx, 0x08ADFC5Cu, {first, first});
    const u32 second_converted = call(rt, ctx, 0x08ADFC5Cu, {second});
    call(rt, ctx, 0x08AE22E8u, {object, first_converted, second_converted});
}

// Clamps two floats (f12, f13) to the limits at 0x08CB6118..0x08CB6114 (NaN becomes the upper one), scales them by the float at
// 0x08CB611C and passes the truncated values to 0x08AE22E8 with the object (a0).
void func_08AE24B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float highest = float_at(rt, 0x08CB6114u);
    const float lowest = float_at(rt, 0x08CB6118u);
    float first = float_argument(ctx, 0);
    if (!(first < highest)) first = highest;
    else if (first < lowest) first = lowest;
    float second = float_argument(ctx, 1);
    if (!(second < highest)) second = highest;
    else if (second < lowest) second = lowest;
    const float scale = float_at(rt, 0x08CB611Cu);
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(second, scale)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(first, scale)));
    call(rt, ctx, 0x08AE22E8u, {object, first_scaled, second_scaled});
}

// Sends the pair {0x15, a1}, built on the stack, to 0x08AE85E8 for the target held at object (a0) +0x98.
void func_08AE2980(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 target = word(rt, object + 0x98u);
    put(rt, frame.at(0x0u), 0x15u);
    put(rt, frame.at(0x4u), value);
    give(ctx, 0x15u);
    call(rt, ctx, 0x08AE85E8u, {target, frame.at(0x0u)});
}

// Free space of the buffer (a0): the capacity at +0x44 minus the used span from +0x40 to +0x48.
void func_08AE30A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 used = word(rt, buffer + 0x48u) - word(rt, buffer + 0x40u);
    give(ctx, word(rt, buffer + 0x44u) - used);
}

// Calls 0x08ADAB0C with the signed halfword at object (a0) +0x1C.
void func_08AE313C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ADAB0Cu, {static_cast<u32>(s16_at(rt, object + 0x1Cu))});
}

// Calls 0x08AE34A8 on every node of the list at object (a0) +0x18; the next node is read before each call.
void func_08AE3568(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = live_node_838(rt, ctx, word(rt, object + 0x18u));
    while (node != 0u) {
        const u32 next = live_node_838(rt, ctx, word(rt, node + 4u));
        call(rt, ctx, 0x08AE34A8u, {node});
        node = next;
    }
}

// Calls 0x08AE3604 with a0 and the word at a1 +4.
void func_08AE3AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AE3604u, {object, word(rt, source + 4u)});
}

// Flags (byte +0x5A) entries of the list at 0x08D40938: every entry of a node whose head matches (id at *(a0+0x24), a1, a2),
// and in other nodes the entries that match those three themselves.
void func_08AE4230(Runtime &rt, AllegrexContext &ctx) {
    const u32 query = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 first_node = word(rt, 0x08D40938u);
    const u32 id_address = word(rt, query + 0x24u);
    u32 node = live_node_838(rt, ctx, first_node);
    const u32 id = static_cast<u32>(s16_at(rt, id_address));
    while (node != 0u) {
        const u32 head = word(rt, node + 0x10u);
        bool node_matches = false;
        if (head != 0u && static_cast<u32>(s16_at(rt, head + 0x12u)) == id && word(rt, head + 0x14u) == key) {
            node_matches = word(rt, head + 0x18u) == extra;
        }
        for (u32 entry = live_node_838(rt, ctx, word(rt, node + 0x18u)); entry != 0u;
             entry = live_node_838(rt, ctx, word(rt, entry + 4u))) {
            if (node_matches || (static_cast<u32>(s16_at(rt, entry + 0x18u)) == id &&
                                 static_cast<u32>(s16_at(rt, entry + 0x1Eu)) == key &&
                                 static_cast<u32>(s16_at(rt, entry + 0x20u)) == extra)) {
                put8(rt, entry + 0x5Au, 1u);
            }
        }
        node = live_node_838(rt, ctx, word(rt, node + 4u));
    }
}

// The first argument, or the second one when the first is zero.
void func_08AE4BA4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 preferred = argument(ctx, 0);
    give(ctx, preferred != 0u ? preferred : argument(ctx, 1));
}

// Handles the next code byte of a stream object (a1): the high nibble picks the command, the low one is its operand.
// a0 goes to the 0x80 / 0x90 commands; a non-zero a2 sets byte +0x55 on an unknown command. Returns 0 only when 0xB0 fails.
void func_08AE5D60(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 read_method = word(rt, object + 0x2Cu);
    const u32 previous_position = word(rt, object + 0x48u);
    u32 code;
    if ((call_pointer(rt, ctx, read_method, {object}) & 0x80u) != 0u) {
        const u32 fetched = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
        code = fetched & 0xFFu;
        put8(rt, object + 0x54u, fetched);
    } else {
        code = u8_at(rt, object + 0x54u);
    }
    const u32 command = code & 0xF0u;
    const u32 operand = code & 0xFu;
    if (command >= u8_at(rt, object + 0x84u) && command <= u8_at(rt, object + 0x85u) && operand >= u8_at(rt, object + 0x86u) &&
        operand <= u8_at(rt, object + 0x87u)) {
        const u32 high_byte = call_pointer(rt, ctx, word(rt, object + 0x30u), {object, 1u}) << 8;
        const u32 peek_method = word(rt, object + 0x30u);
        give(ctx, high_byte);
        const u32 low_byte = call(rt, ctx, peek_method, {object, 0u});
        const u32 packed = code << 16 | high_byte | low_byte;
        const u32 table = word(rt, word(rt, object + 0x10u) + 0x10u);
        call(rt, ctx, 0x08AE0CD8u, {word(rt, table + 8u), packed});
    }
    switch (command) {
    case 0x80u:
        call(rt, ctx, 0x08AE577Cu, {value, object, operand, 0u});
        break;
    case 0x90u:
        call(rt, ctx, 0x08AE577Cu, {value, object, operand, 1u});
        break;
    case 0xA0u:
        call(rt, ctx, 0x08AE5BA8u, {object, operand});
        break;
    case 0xB0u:
        if (call(rt, ctx, 0x08AE5878u, {object, operand}) == 0u) {
            put(rt, object + 0x48u, previous_position);
            put(rt, object + 0x4Cu, 0u);
            give(ctx, 0u);
            return;
        }
        break;
    case 0xC0u:
        call(rt, ctx, 0x08AE5B50u, {object, operand});
        break;
    case 0xD0u:
        call(rt, ctx, 0x08AE5BDCu, {object, operand});
        break;
    case 0xE0u:
        call(rt, ctx, 0x08AE5BFCu, {object, operand});
        break;
    case 0xF0u:
        call(rt, ctx, 0x08AE5C60u, {object, operand});
        break;
    default:
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x9AAu, 0x08C918ECu, code});
        }
        if (flag != 0u) put8(rt, object + 0x55u, 1u);
        call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
        break;
    }
    give(ctx, 1u);
}

} // namespace st_08AE0104
} // namespace gt::game

GT_DECOMP(0x08AE0104u, gt::game::st_08AE0104::func_08AE0104, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0814u, gt::game::st_08AE0104::func_08AE0814, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2434u, gt::game::st_08AE0104::func_08AE2434, gt::ReturnKind::Word);
GT_DECOMP(0x08AE24B0u, gt::game::st_08AE0104::func_08AE24B0, gt::ReturnKind::Void);
GT_DECOMP(0x08AE2980u, gt::game::st_08AE0104::func_08AE2980, gt::ReturnKind::Word);
GT_DECOMP(0x08AE30A8u, gt::game::st_08AE0104::func_08AE30A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE313Cu, gt::game::st_08AE0104::func_08AE313C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3568u, gt::game::st_08AE0104::func_08AE3568, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3AECu, gt::game::st_08AE0104::func_08AE3AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4230u, gt::game::st_08AE0104::func_08AE4230, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4BA4u, gt::game::st_08AE0104::func_08AE4BA4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5D60u, gt::game::st_08AE0104::func_08AE5D60, gt::ReturnKind::Word);
