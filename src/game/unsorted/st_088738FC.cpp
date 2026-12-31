// Structured rewrites of functions from 088738FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088738FC {

using namespace gt::game::structured;

namespace {

// The word of the current 8-byte slot of a table: the slot index is the byte at +0x25.
static u32 current_entry_024(Runtime &rt, u32 table) {
    return word(rt, table + u8_at(rt, table + 0x25u) * 8u + 0x14u);
}

// Drops a reference-counted string (`text` points at its characters, the header is 0xC bytes before): unless it is the shared
// empty one, the count at text - 4 goes down and with none left the header is freed. v0 is the empty header or the last call's.
static void release_string_024(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = data_shared_empty_cell;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

} // namespace

} // namespace st_088738FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088738FC;

// Script command (a0 = the object, text = the script arguments): converts the first two arguments to floats and passes the first
// and 60 times the second (and 0) to 0x0886B130 on the object's target.
GT_FUNCTION(0x08876C7Cu, start_transition_command, Void, (Game &game, Ptr<Object_08876C7C> object, u32 text)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08AB85F0, values, 4u);
    Tokenizer_start(game, &values, text);
    const u64 first = func_08B77BF4(game, Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&values)));
    const u64 second = func_08B77BF4(game, Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&values)));
    const float start = double_to_float(game, static_cast<u32>(first), static_cast<u32>(first >> 32));
    const float seconds = double_to_float(game, static_cast<u32>(second), static_cast<u32>(second >> 32));
    start_value_transition(game, object->target, start, seconds * 60.0f, 0.0f);
    release_string_024(game.rt, game.ctx, values.f0, frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads one float and, if the named item of the object is found,
// stores it at +0x44 of the item.
GT_FUNCTION(0x08876E04u, set_item_value_from_text, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x30u);
    const u32 values = frame.at(8u);
    GT_LOCAL(float, number, 4u);
    Tokenizer_start(game, values, text);
    parse_float_list(game, self, &number, values, 1u);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        if (find_by_name_and_qualifier(game, self, text_08CA0070, text_08CA0074) != 0u) {
            const Ptr<Object_08876E04_item> item = find_named_child_two(game, self, text_08CA0074);
            if (item != 0u) item->f44 = number;
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads three floats and, if the named item of the object is
// found, passes their negation to 0x088723B8 on it.
GT_FUNCTION(0x08876F98u, set_item_negated_vector, Void, (Game &game, Ptr<Object_088756F0> object, u32 text)) {
    GT_FRAME(0x30u);
    const u32 values = frame.at(0x10u);
    GT_LOCAL(Vector3, vector, 4u);
    Tokenizer_start(game, values, text);
    parse_float_list(game, object, &vector.x, values, 3u);
    if (s32_at(game, frame.at(0x18u)) >= 3) {
        if (find_by_name_and_qualifier(game, object, text_08CA0070, text_08CA0074) != 0u) {
            const Ptr<Object_088723B8> item = find_named_child_two(game, object, text_08CA0074);
            if (item != 0u) {
                const float x = vector.x;
                const float y = vector.y;
                const float z = vector.z;
                vector.x = -x;
                vector.y = -y;
                vector.z = -z;
                set_block_vector(game, item, &vector);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads a vector and a switch, normalises the vector and passes
// it to 0x0887CA78 (switch zero) or 0x0887C930 on the object found from the target.
GT_FUNCTION(0x08877FB0u, set_target_direction, Void, (Game &game, Ptr<Object_08877FB0> self, u32 text)) {
    GT_FRAME(0x50u);
    const u32 values = frame.at(0x10u);
    const u32 vector = frame.at(0x20u);
    Tokenizer_start(game, values, text);
    parse_float_list(game, self, vector, values, 3u);
    put(game, frame.at(0x2Cu), 0u);
    const u32 kind = func_08B77BFC(game, Tokenizer_next_word(game, values));
    if (s32_at(game, frame.at(0x18u)) >= 3) {
        GT_LOCAL(Vector3, copy, 4u);
        bits(copy.x) = word(game, vector);
        bits(copy.y) = word(game, vector + 4u);
        bits(copy.z) = word(game, vector + 8u);
        const float length_squared = get_squared_length_vector3(game, &copy);
        scale_vector3(game, &copy.x, 1.0f / std::sqrt(length_squared));
        const u32 target = self->target;
        put(game, vector, bits(copy.x));
        put(game, vector + 4u, bits(copy.y));
        put(game, vector + 8u, bits(copy.z));
        const Ptr<Object_08877FB0_found> found = func_0886AFA8(game, target);
        if (kind == 0u) {
            copy_three_words_to_member(game, address_of(found->direction), vector);
        } else {
            func_0887C930(game);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): turns the first argument into an index (0x08A517A4) and passes it
// to 0x0886F8AC on part 5 of the named item of the object.
GT_FUNCTION(0x088780E8u, set_named_item_part_five, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x30u);
    const u32 values = frame.at(4u);
    Tokenizer_start(game, values, text);
    Tokenizer_next_word(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 index = func_08A517A4(game);
        if (signed_of(index) >= 0) {
            const u32 item = find_by_name_and_qualifier(game, self, text_08CA0084, text_08CA0074);
            if (item != 0u) {
                const u32 part = get_child(game, item, 5u);
                if (part != 0u) func_0886F8AC(game);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads a float and passes it to 0x08881D04 on part 2 of every
// child of the object's target for which 0x0886A950 says it has one.
GT_FUNCTION(0x088783D4u, set_value_on_all_children_command, Void, (Game &game, Ptr<Object_088783D4> object, u32 text)) {
    GT_FRAME(0x50u);
    const u32 values = frame.at(4u);
    Tokenizer_start(game, values, text);
    const u64 number = func_08B77BF4(game, Tokenizer_next_word(game, values));
    const float value = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const s32 count = signed_of(func_0886B2E0(game, object->f0));
        for (s32 i = 0; i < count; ++i) {
            const u32 child = get_node_value_at_index_2(game, object->f0, static_cast<u32>(i));
            if (child != 0u && compare_object_tag_string(game, child, text_08CA0088) != 0u) {
                const Ptr<Object_0887E1B0> part = get_child(game, child, 2u);
                func_08881D04(game, part, value);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads a float and a second value and passes the float to
// 0x08881D04 on part 2 of the named item of the object.
GT_FUNCTION(0x088784F0u, set_value_on_named_item_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x40u);
    const u32 values = frame.at(4u);
    Tokenizer_start(game, values, text);
    const u64 number = func_08B77BF4(game, Tokenizer_next_word(game, values));
    const float value = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    const Ptr<u8> extra = Tokenizer_next_word(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 item = find_by_name_and_qualifier(game, self, text_08CA0088, extra);
        if (item != 0u) {
            const Ptr<Object_0887E1B0> part = get_child(game, item, 2u);
            if (part != 0u) func_08881D04(game, part, value);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads an item, four floats and a last value, and passes the four
// floats (or null when the item was not found) to 0x088824F8 on part 2 of the named item of the object.
GT_FUNCTION(0x088785C8u, set_override_values_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x40u);
    const u32 values = frame.at(4u);
    const u32 numbers = frame.at(0x14u);
    Tokenizer_start(game, values, text);
    const u32 wanted = parse_text_or_one(game, self, Tokenizer_next_word(game, values));
    for (u32 i = 0u; i < 4u; ++i) {
        const u64 number = func_08B77BF4(game, Tokenizer_next_word(game, values));
        put_float(game, numbers + i * 4u, double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32)));
    }
    const Ptr<u8> extra = Tokenizer_next_word(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 item = find_by_name_and_qualifier(game, self, text_08CA0088, extra);
        if (item != 0u) {
            const u32 part = get_child(game, item, 2u);
            if (part != 0u) set_four_override_values(game, part, wanted != 0u ? numbers : 0u);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, text = the script arguments): reads a float, clamped to zero when negative or missing, and
// passes it to 0x0886F89C on part 5 of every child of the object's target.
GT_FUNCTION(0x08878B68u, apply_float_to_all_child_parts, Void, (Game &game, Ptr<Object_08878B68> self, u32 text)) {
    GT_FRAME(0x40u);
    const u32 values = frame.at(4u);
    Tokenizer_start(game, values, text);
    const u64 number = func_08B77BF4(game, Tokenizer_next_word(game, values));
    float value = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (s32_at(game, frame.at(0xCu)) <= 0 || value < 0.0f) value = 0.0f;
    const s32 count = signed_of(func_0886B2E0(game, self->f0));
    for (s32 i = 0; i < count; ++i) {
        const u32 child = get_node_value_at_index_2(game, self->f0, static_cast<u32>(i));
        if (child != 0u) {
            const u32 part = get_child(game, child, 5u);
            if (part != 0u) func_0886F89C(game);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

} // namespace gt::game

