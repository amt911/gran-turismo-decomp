// Structured rewrites of functions from 08AE0104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08AE0104
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE0104;

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE006C with the object (a0).
GT_FUNCTION(0x08AE0104u, func_08AE0104, Word, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 first = clamp_to_128_838(a1);
    const u32 second = clamp_to_128_838(a2);
    Frame frame(game, 0x10u);
    const u32 first_converted = func_08ADFC5C(game, first);
    const u32 second_converted = func_08ADFC5C(game, second);
    return func_08AE006C(game, object, first_converted, second_converted);
}

// Forwards a0-a2 to 0x08AE0830 with 0 as the fourth argument.
GT_FUNCTION(0x08AE0814u, func_08AE0814, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    return func_08AE0830(game, a0, a1, a2, 0u, a4, a5, a6, a7);
}

// Clamps the two values (a1, a2) to [-0x80, 0x80], converts each with 0x08ADFC5C and hands them to 0x08AE22E8 with the object (a0).
GT_FUNCTION(0x08AE2434u, func_08AE2434, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 first = clamp_to_128_838(a1);
    const u32 second = clamp_to_128_838(a2);
    Frame frame(game, 0x10u);
    const u32 first_converted = func_08ADFC5C(game, first);
    const u32 second_converted = func_08ADFC5C(game, second);
    func_08AE22E8(game, object, first_converted, second_converted);
}

// Clamps two floats (f12, f13) to the limits at 0x08CB6118..0x08CB6114 (NaN becomes the upper one), scales them by the float at
// 0x08CB611C and passes the truncated values to 0x08AE22E8 with the object (a0).
GT_FUNCTION(0x08AE24B0u, func_08AE24B0, Void, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32, float first, float second)) {
    Frame frame(game, 0x10u);
    const float highest = float_at(game, 0x08CB6114u);
    const float lowest = float_at(game, 0x08CB6118u);
    if (!(first < highest)) first = highest;
    else if (first < lowest) first = lowest;
    if (!(second < highest)) second = highest;
    else if (second < lowest) second = lowest;
    const float scale = float_at(game, 0x08CB611Cu);
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(second, scale)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(first, scale)));
    func_08AE22E8(game, object, first_scaled, second_scaled);
}

// Sends the pair {0x15, a1}, built on the stack, to 0x08AE85E8 for the target held at object (a0) +0x98.
GT_FUNCTION(0x08AE2980u, func_08AE2980, Word, (Game &game, u32 object, u32 value, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x50u);
    const u32 target = word(game, object + 0x98u);
    put(game, frame.at(0x0u), 0x15u);
    put(game, frame.at(0x4u), value);
    return func_08AE85E8(game, target, frame.at(0x0u));
}

// Free space of the buffer (a0): the capacity at +0x44 minus the used span from +0x40 to +0x48.
GT_FUNCTION(0x08AE30A8u, func_08AE30A8, Word, (Game &game, u32 buffer)) {
    const u32 used = word(game, buffer + 0x48u) - word(game, buffer + 0x40u);
    return word(game, buffer + 0x44u) - used;
}

// Calls 0x08ADAB0C with the signed halfword at object (a0) +0x1C.
GT_FUNCTION(0x08AE313Cu, func_08AE313C, Word, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    return func_08ADAB0C(game, static_cast<u32>(s16_at(game, object + 0x1Cu)));
}

// Calls 0x08AE3604 with a0 and the word at a1 +4.
GT_FUNCTION(0x08AE3AECu, func_08AE3AEC, Word, (Game &game, u32 object, u32 source, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    return func_08AE3604(game, object, word(game, source + 4u));
}

// Flags (byte +0x5A) entries of the list at 0x08D40938: every entry of a node whose head matches (id at *(a0+0x24), a1, a2),
// and in other nodes the entries that match those three themselves.
GT_FUNCTION(0x08AE4230u, func_08AE4230, Void, (Game &game, u32 query, u32 key, u32 extra)) {
    const u32 first_node = word(game, 0x08D40938u);
    const u32 id_address = word(game, query + 0x24u);
    u32 node = live_node_838(game.rt, game.ctx, first_node);
    const u32 id = static_cast<u32>(s16_at(game, id_address));
    while (node != 0u) {
        const u32 head = word(game, node + 0x10u);
        bool node_matches = false;
        if (head != 0u && static_cast<u32>(s16_at(game, head + 0x12u)) == id && word(game, head + 0x14u) == key) {
            node_matches = word(game, head + 0x18u) == extra;
        }
        for (u32 entry = live_node_838(game.rt, game.ctx, word(game, node + 0x18u)); entry != 0u;
             entry = live_node_838(game.rt, game.ctx, word(game, entry + 4u))) {
            if (node_matches || (static_cast<u32>(s16_at(game, entry + 0x18u)) == id &&
                                 static_cast<u32>(s16_at(game, entry + 0x1Eu)) == key &&
                                 static_cast<u32>(s16_at(game, entry + 0x20u)) == extra)) {
                put8(game, entry + 0x5Au, 1u);
            }
        }
        node = live_node_838(game.rt, game.ctx, word(game, node + 4u));
    }
}

// The first argument, or the second one when the first is zero.
GT_FUNCTION(0x08AE4BA4u, func_08AE4BA4, Word, (Game &, u32 preferred, u32 a1)) {
    return preferred != 0u ? preferred : a1;
}

// Handles the next code byte of a stream object (a1): the high nibble picks the command, the low one is its operand.
// a0 goes to the 0x80 / 0x90 commands; a non-zero a2 sets byte +0x55 on an unknown command. Returns 0 only when 0xB0 fails.
GT_FUNCTION(0x08AE5D60u, func_08AE5D60, Word, (Game &game, u32 value, u32 object, u32 flag)) {
    Frame frame(game, 0x30u);
    const u32 read_method = word(game, object + 0x2Cu);
    const u32 previous_position = word(game, object + 0x48u);
    u32 code;
    if ((call_pointer(game, read_method, {object}).v0 & 0x80u) != 0u) {
        const u32 fetched = call_pointer(game, word(game, object + 0x34u), {object}).v0;
        code = fetched & 0xFFu;
        put8(game, object + 0x54u, fetched);
    } else {
        code = u8_at(game, object + 0x54u);
    }
    const u32 command = code & 0xF0u;
    const u32 operand = code & 0xFu;
    if (command >= u8_at(game, object + 0x84u) && command <= u8_at(game, object + 0x85u) && operand >= u8_at(game, object + 0x86u) &&
        operand <= u8_at(game, object + 0x87u)) {
        const u32 high_byte = call_pointer(game, word(game, object + 0x30u), {object, 1u}).v0 << 8;
        const u32 peek_method = word(game, object + 0x30u);
        const u32 low_byte = call_address(game, peek_method, {object, 0u}).v0;
        const u32 packed = code << 16 | high_byte | low_byte;
        const u32 table = word(game, word(game, object + 0x10u) + 0x10u);
        func_08AE0CD8(game, word(game, table + 8u), packed);
    }
    switch (command) {
    case 0x80u:
        func_08AE577C(game, value, object, operand, 0u);
        break;
    case 0x90u:
        func_08AE577C(game, value, object, operand, 1u);
        break;
    case 0xA0u:
        func_08AE5BA8(game, object, operand);
        break;
    case 0xB0u:
        if (func_08AE5878(game, object, operand) == 0u) {
            put(game, object + 0x48u, previous_position);
            put(game, object + 0x4Cu, 0u);
            return 0u;
        }
        break;
    case 0xC0u:
        func_08AE5B50(game, object, operand);
        break;
    case 0xD0u:
        func_08AE5BDC(game, object, operand);
        break;
    case 0xE0u:
        func_08AE5BFC(game, object, operand);
        break;
    case 0xF0u:
        func_08AE5C60(game, object, operand);
        break;
    default:
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x9AAu, 0x08C918ECu, code);
        }
        if (flag != 0u) put8(game, object + 0x55u, 1u);
        call_pointer(game, word(game, object + 0x34u), {object});
        break;
    }
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x08AE3568u, gt::game::st_08AE0104::func_08AE3568, gt::ReturnKind::Word);
