// Structured rewrites of functions from 08878C78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08878C78 {

using namespace gt::game::structured;

namespace {

// Drops a string by the address of its text (its header is 0xC below): the shared empty one is left alone, any other loses
// a use through 0x08B60804 and is freed by 0x08B93554 (with a scratch byte) when that answers zero or less.
static void release_string_025(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

} // namespace st_08878C78
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08878C78;

// Script command on self (a0) with the argument list a1: the first argument is converted to a float, clamped to [0, 10]
// and passed with self's first word to 0x0886B0EC.
GT_FUNCTION(0x08878C78u, set_clamped_value_command, Void, (Game &game, Ptr<Object_08878C78> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, arguments);
    const Ptr<u8> entry = Tokenizer_next_word(game, reader);
    const u64 number = func_08B77BF4(game, entry);
    float value = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (s32_at(game, frame.at(0xCu)) > 0) {
        if (value < 0.0f) {
            value = 0.0f;
        } else if (10.0f < value) {
            value = 10.0f;
        }
        func_0886B0EC(game, self->f0, value);
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: with arguments present, builds a new 0x78-byte object from the
// first two and hands it to the object in self's first word.
GT_FUNCTION(0x08878EECu, replace_object_command, Void, (Game &game, Ptr<Object_08878EEC> self, u32 arguments)) {
    GT_FRAME(0x40u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, arguments);
    const Ptr<Object_08838DA8_1> first = Tokenizer_next_word(game, reader);
    const Ptr<u8> second = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const Ptr<Object_0886AB7C> current = func_0886B9A4(game, self->f0, text_08CA0090, 0u);
        if (current != 0u) shut_down_2(game, current);
        const u32 owner = self->f0;
        const Ptr<Object_0887E8F0> object = static_cast<u32>(operator_new(game, 0x78u));
        construct_replacement_object(game, object, second, owner);
        func_0887E8F0(game, object, first);
        apply_member_parts(game, pointer_cast<Object_0886ADEC>(object), 1u);
        func_0886B2E8(game, self->f0, object);
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: looks an object up by the second argument, converts it and, when
// that succeeds, gives it the first argument through 0x0886F844.
GT_FUNCTION(0x08878FF8u, pass_argument_to_named_part_one, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, arguments);
    Tokenizer_next_word(game, reader);
    const Ptr<u8> second = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 found = find_by_name_and_qualifier(game, self, 0u, second);
        if (found != 0u) {
            const u32 part = get_child(game, found, 1u);
            const u32 target = cast_to_static_type_3(game, part);
            if (target != 0u) func_0886F844(game);
        }
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: the first argument is an index, the second names an object; the
// index is passed to 0x088852DC on that object's part 2.
GT_FUNCTION(0x08879410u, set_optional_index_from_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, arguments);
    const Ptr<s8> entry = Tokenizer_next_word(game, reader);
    const u32 index = func_08B77BFC(game, entry);
    const Ptr<u8> key = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 found = find_by_name_and_qualifier(game, self, text_08CA008C, key);
        if (found != 0u) {
            const Ptr<Object_0886AAA4_1> part = get_child(game, found, 2u);
            if (part != 0u) set_optional_index(game, part, index);
        }
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// For a non-empty C string a1: 0x0886C798 builds a string from it for self (a0), 0x08876850 uses it and it is dropped.
GT_FUNCTION(0x08879D98u, set_source_from_string, Void, (Game &game, Ptr<Object_08875974> self, Ptr<s8> source)) {
    GT_FRAME(0x20u);
    if (*source == 0) {
        return;
    }
    GT_LOCAL(Object_0886C798, text, 4u);
    build_source_text_string(game, &text, self->f0, source);
    set_slot_source_from_spec(game, self, text.text);
    release_string_025(game.rt, game.ctx, text.text, frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds an object by the second argument and calls 0x0887F7E8 on it
// with a string made from the first.
GT_FUNCTION(0x0887A400u, run_add_entry_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, arguments);
    const u32 first = Tokenizer_next_word(game, reader);
    const Ptr<u8> second = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        const Ptr<Object_0887F704> object = func_08875860(game, self, second);
        if (object != 0u) {
            GT_LOCAL(Object_0886C798, text, 4u);
            build_source_text_string(game, &text, self->owner, first);
            add_entry_to_list(game, object, text.text, 0u);
            release_string_025(game.rt, game.ctx, text.text, frame.at(1u));
            release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
            return;
        }
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: makes a string from the first argument and passes it to
// 0x0886B180 on the object in self's first word.
GT_FUNCTION(0x0887A518u, run_fill_record_command, Void, (Game &game, Ptr<Object_0887A518> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, arguments);
    const u32 key = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        GT_LOCAL(Object_0886C798, text, 4u);
        build_source_text_string(game, &text, self->source, key);
        fill_record_from_text(game, self->source, text.text);
        release_string_025(game.rt, game.ctx, text.text, frame.at(1u));
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds an object by the second argument (null if it is empty) and
// calls 0x0887EE68 on it with a string made from the first.
GT_FUNCTION(0x0887A600u, run_attach_child_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, reader, 8u);
    Tokenizer_start(game, &reader, arguments);
    const u32 first = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    if (name != 0u && s8(*name) == 0) name = 0u;
    const Ptr<Object_08875418_1> object = find_by_name_and_qualifier(game, self, text_08CA0088, name);
    if (object != 0u) {
        GT_LOCAL(Object_0886C798, text, 4u);
        build_source_text_string(game, &text, self->owner, first);
        attach_child_or_remove(game, object, text.text, 0u);
        release_string_025(game.rt, game.ctx, text.text, frame.at(1u));
    }
    release_string_025(game.rt, game.ctx, reader.f0, frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds the object named by 0x08CA0084 / 0x08CA0074 and calls
// 0x0886DF08 on it with a string made from the first argument.
GT_FUNCTION(0x0887A70Cu, apply_string_to_named_object, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, arguments);
    const u32 key = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        const Ptr<Object_0886DE00> object = find_by_name_and_qualifier(game, self, text_08CA0084, text_08CA0074);
        if (object != 0u) {
            GT_LOCAL(Object_0886C798, text, 4u);
            build_source_text_string(game, &text, self->owner, key);
            forward_text_to_active_part(game, object, text.text, 0u);
            release_string_025(game.rt, game.ctx, text.text, frame.at(1u));
        }
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds the object named by 0x08CA0070 / 0x08CA0074 and calls
// 0x0886EB48 on it with a string made from the first argument.
GT_FUNCTION(0x0887A950u, apply_string_to_named_child_five, Void, (Game &game, Ptr<Object_088756F0> self, u32 arguments)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, arguments);
    const u32 key = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        const Ptr<Object_0886E980> object = find_by_name_and_qualifier(game, self, text_08CA0070, text_08CA0074);
        if (object != 0u) {
            GT_LOCAL(Object_0886C798, text, 4u);
            build_source_text_string(game, &text, self->owner, key);
            set_child_five_pair(game, object, text.text, 0u);
            release_string_025(game.rt, game.ctx, text.text, frame.at(1u));
        }
    }
    release_string_025(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Constructor of the holder a0: a new 0x368-byte table (word 0 = a1, two runs of 12-byte slots, two halfwords) goes to
// +4, and the static object at 0x08D75400, set up on first use, to +8.
GT_FUNCTION(0x0887C6ACu, func_0887C6AC, Word, (Game &game, Ptr<Object_0887C4B4> self, Ptr<Object_08854CAC> value)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    self->method_table = methods_08CBFE88;
    const Ptr<Object_0887C2BC> table = static_cast<u32>(operator_new(game, 0x368u));
    table->owner = value;
    u32 slot = table + 4u;
    for (u32 i = 0u; i < 0x18u; ++i, slot += 0xCu) func_08AC26A4(game, address_of(Ptr<Object_0887C6AC_slot>(slot)->f8), 0u);
    slot = table + 0x124u;
    for (u32 i = 0u; i < 0x30u; ++i, slot += 0xCu) func_08AC26A4(game, address_of(Ptr<Object_0887C6AC_slot_v2>(slot)->f8), 0u);
    table->value_count = 0u;
    table->object_count = 0u;
    self->f4 = table;
    const Ptr<s8> guard = table_08D753F8;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        g_static_instance_methods = methods_08CBFED8;
        result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
    } else {
        result = 0x08D70000u;
    }
    self->instance = &g_static_instance_methods;
    return result;
}

// Returns 1 when 0x08B19E4C accepts each of the a1 floats at a2 for the entry of the same index that 0x08B196B8 looks up in
// table a3 (through the object at a0 + 4); 0 at the first missing entry or rejected value.
GT_FUNCTION(0x0887CCA8u, store_float_values_by_path, Void, (Game &game, Ptr<Object_0887CCA8> self, s32 count, Ptr<float> values, Ptr<s8> table)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B18A58, scratch, 0u);
    GT_LOCAL(Object_08B18A58, outer, 0xCu);
    GT_LOCAL(Object_08B19E4C, holder, 0x18u);
    construct_handle(game, pointer_cast<Object_08B9BD70>(&outer), self->f4);
    if (count > 0) {
        s32 index = 0;
        do {
            copy_handle_and_notify(game, &scratch, &outer);
            resolve_dotted_path(game, pointer_cast<Object_08B18A58>(&holder), &scratch, table, static_cast<u32>(index));
            release_active_handle(game, &scratch);
            const u32 found = holder.id;
            ++index;
            bool accepted = false;
            if (found != 0u) {
                const float value = *values;
                ++values;
                accepted = store_float_value(game, &holder, value) != 0u;
            }
            release_active_handle(game, pointer_cast<Object_08B18A58>(&holder));
            if (!accepted) {
                break;
            }
        } while (count != index);
    }
    release_active_handle(game, &outer);
}

} // namespace gt::game
