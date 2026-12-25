// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08825C00_r2052 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left to the caller: the original's copies of this differ in what they put there.
static void release_text_r2052(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
void func_0887051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle_12 = float_argument(ctx, 0);
    const float angle_13 = float_argument(ctx, 1);
    const float angle_14 = float_argument(ctx, 2);
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 x = word(rt, object + 0x30u);
    const u32 y = word(rt, object + 0x34u);
    const u32 z = word(rt, object + 0x38u);
    const u32 w = word(rt, object + 0x3Cu);
    put(rt, frame.at(0u), x);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(8u), z);
    put(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x08B4F174u, {object}, {angle_13 * radians_per_degree});
    call(rt, ctx, 0x08B4F47Cu, {word(rt, self + 0xCu)}, {angle_14 * radians_per_degree});
    call(rt, ctx, 0x08B4F2E4u, {word(rt, self + 0xCu)}, {angle_12 * radians_per_degree});
    const u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x30u, word(rt, frame.at(0u)));
    put(rt, target + 0x34u, word(rt, frame.at(4u)));
    put(rt, target + 0x38u, word(rt, frame.at(8u)));
    put(rt, target + 0x3Cu, word(rt, frame.at(0xCu)));
    give(ctx, target);
}

// Feeds the holder's (a1) stream to self (a0) while 0x0886BAEC says 0: runs 0x08875AD8 on the cursor and skips that
// string; at the end releases the owner's current slot item and drops self's counter at +0x82C (v0 = counter - 1).
void func_08875DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            call(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            // Skips the rest of the current string and the zero bytes after it, never past the end.
            u32 stream = word(rt, holder);
            u32 cursor = word(rt, stream + 0x28u);
            bool in_string = true;
            for (;;) {
                put(rt, stream + 0x28u, cursor + 1u);
                stream = word(rt, holder);
                const bool at_zero = s8_at(rt, word(rt, stream + 0x28u)) == 0;
                if (in_string) {
                    in_string = !at_zero;
                } else if (!at_zero) {
                    break;
                }
                cursor = word(rt, stream + 0x28u);
                if (cursor == word(rt, stream + 0x2Cu)) break;
            }
            continue;
        }
        const u32 slot = owner + u8_at(rt, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        release_block(rt, ctx, item);
        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const s32 pending = signed_of(word(rt, self + 0x82Cu));
        give(ctx, static_cast<u32>(pending - 1));
        if (pending > 0) put(rt, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
void func_08876188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third_item = call(rt, ctx, 0x088755B4u, {object, third});
    const u32 fourth = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 fourth_item = call(rt, ctx, 0x08875584u, {object, fourth});
    const u32 fifth = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 target = word(rt, object);
        const u32 made = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887F4FCu, {made, second, target});
        call(rt, ctx, 0x08875418u, {object, made, third_item, fourth_item, fifth});
        call(rt, ctx, 0x0887EE40u, {made, first, flag, word(rt, frame.at(0x20u))});
        call(rt, ctx, 0x0886ADECu, {made, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, object), made});
    }
    const u32 holder = word(rt, values);
    give(ctx, 0x08D75298u);  // the shared empty text
    if (holder - 0xCu != 0x08D75298u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {holder - 0x4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {holder - 0xCu, frame.at(0x0u)});
        }
    }
}

} // namespace st_08825C00_r2052
} // namespace gt::game

GT_DECOMP(0x0887051Cu, gt::game::st_08825C00_r2052::func_0887051C, gt::ReturnKind::Word);
GT_DECOMP(0x08875DB0u, gt::game::st_08825C00_r2052::func_08875DB0, gt::ReturnKind::Word);
GT_DECOMP(0x08876188u, gt::game::st_08825C00_r2052::func_08876188, gt::ReturnKind::Word);
