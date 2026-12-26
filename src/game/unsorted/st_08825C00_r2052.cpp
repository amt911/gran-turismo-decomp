// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08825C00_r2052
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08825C00_r2052;

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
GT_FUNCTION(0x0887051Cu, func_0887051C, Void, (Game &game, u32 self, float angle_12, float angle_13, float angle_14)) {
    const float radians_per_degree = float_of(0x3C8EFA35u);
    Frame frame(game, 0x30u);
    const u32 object = word(game, self + 0xCu);
    const u32 x = word(game, object + 0x30u);
    const u32 y = word(game, object + 0x34u);
    const u32 z = word(game, object + 0x38u);
    const u32 w = word(game, object + 0x3Cu);
    put(game, frame.at(0u), x);
    put(game, frame.at(4u), y);
    put(game, frame.at(8u), z);
    put(game, frame.at(0xCu), w);
    func_08B4F174(game, object, angle_13 * radians_per_degree);
    func_08B4F47C(game, word(game, self + 0xCu), angle_14 * radians_per_degree);
    func_08B4F2E4(game, word(game, self + 0xCu), angle_12 * radians_per_degree);
    const u32 target = word(game, self + 0xCu);
    put(game, target + 0x30u, word(game, frame.at(0u)));
    put(game, target + 0x34u, word(game, frame.at(4u)));
    put(game, target + 0x38u, word(game, frame.at(8u)));
    put(game, target + 0x3Cu, word(game, frame.at(0xCu)));
}

// Feeds the holder's (a1) stream to self (a0) while 0x0886BAEC says 0: runs 0x08875AD8 on the cursor and skips that
// string; at the end releases the owner's current slot item and drops self's counter at +0x82C (v0 = counter - 1).
GT_FUNCTION(0x08875DB0u, func_08875DB0, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    func_0886B30C(game, word(game, self), word(game, word(game, holder) + 0x30u));
    for (;;) {
        if (func_0886BAEC(game, word(game, self)) != 0u) return;
        const u32 owner = word(game, holder);
        if (word(game, owner + 0x28u) != word(game, owner + 0x2Cu)) {
            func_08875AD8(game, self, word(game, owner + 0x28u));
            // Skips the rest of the current string and the zero bytes after it, never past the end.
            u32 stream = word(game, holder);
            u32 cursor = word(game, stream + 0x28u);
            bool in_string = true;
            for (;;) {
                put(game, stream + 0x28u, cursor + 1u);
                stream = word(game, holder);
                const bool at_zero = s8_at(game, word(game, stream + 0x28u)) == 0;
                if (in_string) {
                    in_string = !at_zero;
                } else if (!at_zero) {
                    break;
                }
                cursor = word(game, stream + 0x28u);
                if (cursor == word(game, stream + 0x2Cu)) break;
            }
            continue;
        }
        const u32 slot = owner + u8_at(game, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(game, slot + 8u);
        put(game, slot + 4u, 0u);
        put(game, slot + 8u, 0u);
        release_block(game, item);
        func_0886BB1C(game, word(game, self));
        const s32 pending = signed_of(word(game, self + 0x82Cu));
        if (pending > 0) put(game, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
GT_FUNCTION(0x08876188u, func_08876188, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3)) {
    const u32 flag = a2 & 0xFFu;
    const u32 mode = a3 & 0xFFu;
    Frame frame(game, 0x60u);
    put(game, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    const u32 first = func_08AB856C(game, values);
    const u32 second = func_08AB856C(game, values);
    const u32 third = func_08AB856C(game, values);
    const u32 third_item = func_088755B4(game, object, third);
    const u32 fourth = func_08AB856C(game, values);
    const u32 fourth_item = func_08875584(game, object, fourth);
    const u32 fifth = func_08AB856C(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 target = word(game, object);
        const u32 made = static_cast<u32>(func_08B62344(game, 0x7Cu));
        func_0887F4FC(game, made, second, target);
        func_08875418(game, object, made, third_item, fourth_item, fifth);
        func_0887EE40(game, made, first, flag, word(game, frame.at(0x20u)));
        func_0886ADEC(game, made, 1u);
        func_0886B2E8(game, word(game, object), made);
    }
    const u32 holder = word(game, values);
      // the shared empty text
    if (holder - 0xCu != 0x08D75298u) {
        if (signed_of(func_08B60804(game, holder - 0x4u, 0xFFFFFFFFu)) <= 0) {
            func_08B93554(game, holder - 0xCu);
        }
    }
}

} // namespace gt::game
