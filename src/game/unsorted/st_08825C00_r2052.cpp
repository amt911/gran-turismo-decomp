// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08825C00_r2052
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08825C00_r2052;

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
GT_FUNCTION(0x0887051Cu, set_rotation_from_angles, Void, (Game &game, Ptr<Object_0887051C> self, float angle_12, float angle_13, float angle_14)) {
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_0886CBE8_1> object = self->fC;
    const u32 x = bits(object->rotation_vector.position[0u]);
    const u32 y = bits(object->rotation_vector.position[1u]);
    const u32 z = bits(object->rotation_vector.position[2u]);
    const u32 w = bits(object->rotation_w);
    local_0 = x;
    local_4 = y;
    local_8 = z;
    local_C = w;
    build_rotation_y(game, object, angle_13 * radians_per_degree);
    rotate_about_z(game, self->fC, angle_14 * radians_per_degree);
    rotate_about_x(game, self->fC, angle_12 * radians_per_degree);
    const Ptr<Object_0886CBE8_1> target = self->fC;
    bits(target->rotation_vector.position[0u]) = local_0;
    bits(target->rotation_vector.position[1u]) = local_4;
    bits(target->rotation_vector.position[2u]) = local_8;
    bits(target->rotation_w) = local_C;
}

// Feeds the holder's (a1) stream to self (a0) while 0x0886BAEC says 0: runs 0x08875AD8 on the cursor and skips that
// string; at the end releases the owner's current slot item and drops self's counter at +0x82C (v0 = counter - 1).
GT_FUNCTION(0x08875DB0u, run_script_stream, Void, (Game &game, Ptr<Object_08875974> self, Ptr<Object_08875DB0_1> holder)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    func_0886B30C(game, self->f0, holder->f0->f30);
    for (;;) {
        if (func_0886BAEC(game, pointer_cast<Object_0886B120>(self->f0)) != 0u) return;
        const Ptr<Object_088758C0> owner = holder->f0;
        if (owner->start != owner->end) {
            run_script_commands(game, self, owner->start);
            // Skips the rest of the current string and the zero bytes after it, never past the end.
            Ptr<Object_088758C0> stream = holder->f0;
            Ptr<Object_088758C0_start> cursor = stream->start;
            bool in_string = true;
            for (;;) {
                stream->start = cursor + 1u;
                stream = holder->f0;
                const bool at_zero = stream->start->f0 == 0;
                if (in_string) {
                    in_string = !at_zero;
                } else if (!at_zero) {
                    break;
                }
                cursor = stream->start;
                if (cursor == stream->end) break;
            }
            continue;
        }
        const u32 slot = owner + u8_at(game, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(game, slot + 8u);
        put(game, slot + 4u, 0u);
        put(game, slot + 8u, 0u);
        release_block(game, item);
        decrement_second_count(game, self->f0);
        const s32 pending = signed_of(self->entries.count);
        if (pending > 0) self->entries.count = static_cast<u32>(pending - 1);
        return;
    }
}

// Script command (the object, its word +0 the target; the script arguments; two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
GT_FUNCTION(0x08876188u, create_child_from_arguments, Void, (Game &game, Ptr<Object_08875418> object, u32 arguments, u32 flag_argument, u32 mode_argument)) {
    const u32 flag = flag_argument & 0xFFu;
    const u32 mode = mode_argument & 0xFFu;
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    Tokenizer_start(game, values, arguments);
    const u32 first = Tokenizer_next_word(game, values);
    const Ptr<u8> second = Tokenizer_next_word(game, values);
    const Ptr<u8> third = Tokenizer_next_word(game, values);
    const u32 third_item = parse_text_or_one(game, object, third);
    const Ptr<u8> fourth = Tokenizer_next_word(game, values);
    const u32 fourth_item = parse_text_or_zero(game, object, fourth);
    const Ptr<u8> fifth = Tokenizer_next_word(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 target = object->target;
        const Ptr<Object_08875418_1> made = static_cast<u32>(operator_new(game, 0x7Cu));
        construct_argument_child(game, made, second, target);
        configure_child_from_options(game, object, made, third_item, fourth_item, fifth);
        start_item_if_targeted(game, made, first, flag, word(game, frame.at(0x20u)));
        apply_member_parts(game, pointer_cast<Object_0886ADEC>(made), 1u);
        func_0886B2E8(game, object->target, made);
    }
    const u32 characters = word(game, values);
    // release the text unless it is the shared empty one
    if (characters - 0xCu != data_shared_empty_cell) {
        if (signed_of(exchange_and_add(game, characters - 0x4u, 0xFFFFFFFFu)) <= 0) {
            free_memory_3(game, characters - 0xCu);
        }
    }
}

} // namespace gt::game
