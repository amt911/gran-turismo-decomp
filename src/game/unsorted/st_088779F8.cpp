// Structured rewrites of functions from 088779F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088779F8 {

using namespace gt::game::structured;

namespace {

// The counted string whose characters are at `text`: unless it is the shared empty one (header 0x08D75298), a use is
// dropped (0x08B60804) and the last one frees it (0x08B93554); `scratch` is the stack byte handed to the free.
static void release_string_312(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

// A float as an unsigned word, truncated (values from 2^31 up get the top bit back).
static u32 unsigned_word_312(float value) {
    if (2147483648.0f <= value) return static_cast<u32>(gt::trunc_word(value - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

} // namespace

} // namespace st_088779F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088779F8;

// Reads a list of floats from the stream `a1` into a temporary array and, with 2 or more arguments, hands it to
// 0x0890AF90 of the thing 0x08875878 finds for the object `a0`. The array and the reader's string are freed.
GT_FUNCTION(0x088779F8u, apply_float_list_command, Void, (Game &game, Ptr<Object_08875878> object, u32 input)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B9A5C4_2, local_4, 4u);
    const u32 owner = resolve_target_from_bound_object(game, object);
    if (owner == 0u) return;

    const u32 reader = frame.at(0x14u);
    Tokenizer_start(game, reader, input);
    Tokenizer_next_word(game, reader);
    put(game, frame.at(8u), 0u);     // the array: start,
    put(game, frame.at(0xCu), 0u);   // end,
    put(game, frame.at(0x10u), 0u);  // end of storage
    while (true) {
        const Ptr<u8> item = Tokenizer_next_word(game, reader);
        if (item == 0u || s8(*item) == 0) break;
        const u64 both = func_08B77BF4(game, item);
        const u32 low = static_cast<u32>(both);
        const float value = double_to_float(game, low, static_cast<u32>(both >> 32));
        const Ptr<float> end = word(game, frame.at(0xCu));
        const u32 limit = word(game, frame.at(0x10u));
        local_4.float_bits = bits_of(value);
        if (end == limit) {
            insert_word_into_growing_vector(game, frame.at(8u), pointer_cast<Object_08B9A5C4_1>(end), &local_4);
        } else if (end == 0u) {
            put(game, frame.at(0xCu), end + 4u);
        } else {
            *end = value;
            put(game, frame.at(0xCu), word(game, frame.at(0xCu)) + 4u);
        }
    }

    if (s32_at(game, frame.at(0x1Cu)) >= 2) {
        func_0890AF90(game);
    }
    func_08B9A574(game, word(game, frame.at(8u)), word(game, frame.at(0xCu)));
    if (word(game, frame.at(8u)) != 0u) gt_libc_free(game, word(game, frame.at(8u)));

    const u32 text = word(game, frame.at(0x14u));
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads from the stream `stream`: a first name gives (through 0x088755B4 of `a0`) a value that, with arguments left, is
// passed to 0x08881D28 of part 2 of the thing the second name finds.
GT_FUNCTION(0x088782F8u, apply_parsed_value_to_part_two, Void, (Game &game, Ptr<Object_088756F0> self, u32 stream)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, stream);
    const Ptr<u8> first = Tokenizer_next_word(game, reader);
    const u32 kept = parse_text_or_one(game, self, first);
    const Ptr<u8> name = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 found = find_by_name_and_qualifier(game, self, text_08CA0088, name);
        if (found != 0u) {
            const u32 part = get_child(game, found, 2u);
            if (part != 0u) func_08881D28(game, part, kept);
        }
    }
    const u32 text = word(game, frame.at(4u));
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads two names from the stream `stream`; with arguments left, the first becomes an index (0x08A517A4) that is passed to
// 0x0886F8AC of part 5 of the thing the second name finds in `a0`.
GT_FUNCTION(0x08878E14u, set_named_object_part_five, Void, (Game &game, Ptr<Object_088756F0> self, u32 stream)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, stream);
    Tokenizer_next_word(game, reader);
    const Ptr<u8> second = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const s32 index = signed_of(func_08A517A4(game));
        if (index >= 0) {
            const u32 found = find_by_name_and_qualifier(game, self, 0u, second);
            if (found != 0u) {
                const u32 part = get_child(game, found, 5u);
                if (part != 0u) func_0886F8AC(game);
            }
        }
    }
    const u32 text = word(game, frame.at(4u));
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads a value and a name from the stream `stream`; with arguments left, the value goes to 0x0886F84C of what
// 0x08B9A72C makes of part 1 of the thing the name finds in `a0`.
GT_FUNCTION(0x088790C0u, apply_parsed_value_to_part_one, Void, (Game &game, Ptr<Object_088756F0> self, u32 stream)) {
    GT_FRAME(0x30u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, stream);
    const Ptr<s8> token = Tokenizer_next_word(game, reader);
    func_08B77BFC(game, token);
    const Ptr<u8> name = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 found = find_by_name_and_qualifier(game, self, 0u, name);
        if (found != 0u) {
            const u32 part = get_child(game, found, 1u);
            const u32 target = cast_to_static_type_3(game, part);
            if (target != 0u) func_0886F84C(game);
        }
    }
    const u32 text = word(game, frame.at(4u));
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads from the stream `stream` and decodes a string of hex digits into single bits (digit i gives bit i & 3 of its
// value), stored from a start position on into part 2 of an item of `a0`; a negative position sets them all instead.
GT_FUNCTION(0x08879190u, set_bits_from_hex_string, Void, (Game &game, Ptr<Object_08879190> self, u32 stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 reader = frame.at(0xCu);
    Tokenizer_start(game, reader, stream);
    const u32 start = g_bit_start;
    const u32 length = g_bit_length;
    local_4 = start;
    local_8 = length;
    read_values_from_tokens(game, self, &local_4, reader, 2u);
    const Ptr<s8> digits = Tokenizer_next_word(game, reader);

    if (s32_at(game, frame.at(0x14u)) >= 2) {
        const u32 object = func_0886B2F4(game, self->object_id);
        if (object != 0u && compare_object_tag_string(game, object, text_08CA008C) != 0u) {
            const Ptr<Object_088852C4> target = get_child(game, object, 2u);
            if (s32_at(game, address_of(local_4)) < 0) {
                func_088852C4(game, target, local_8 != 0u ? 1u : 0u);
            } else if (s32_at(game, address_of(local_8)) > 0) {
                s32 index = 0;
                s32 character = *digits;
                while (character != 0) {
                    const u32 position = local_4 + static_cast<u32>(index);
                    const u32 code = static_cast<u32>(character);
                    const bool is_digit = code - '0' < 10u;
                    const bool is_hex = is_digit || code - 'A' < 6u || code - 'a' < 6u;
                    const u32 bit = static_cast<u32>(index) & 3u;
                    ++index;
                    if (is_hex) {
                        u32 value = code - '0';
                        if (!is_digit) {
                            const u32 case_offset = code - 'a' < 26u ? 0x20u : 0u;
                            value = code - case_offset - 0x37u;
                        }
                        const u32 flag = static_cast<u32>(signed_of(value) >> bit) & 1u;
                        func_088852D0(game, target, position, flag);
                    }
                    if (index >= s32_at(game, address_of(local_8))) break;
                    character = s8_at(game, digits + static_cast<u32>(index / 4));
                }
            }
        }
    }
    const u32 text = word(game, reader);
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads a value from the stream `stream`; with arguments left, every element of the list of `a0` gets it through
// 0x088758FC.
GT_FUNCTION(0x088794DCu, apply_value_to_all_items, Void, (Game &game, Ptr<Object_088758FC> self, u32 stream)) {
    GT_FRAME(0x40u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, stream);
    const Ptr<s8> token = Tokenizer_next_word(game, reader);
    const u32 value = func_08B77BFC(game, token);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const s32 count = signed_of(func_0886B2E0(game, self->f0));
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                const u32 element = get_node_value_at_index_2(game, self->f0, static_cast<u32>(index));
                forward_queried_object(game, self, element, value);
            }
        }
    }
    const u32 text = word(game, reader);
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads an id and two numbers from the stream `stream`; with arguments left, both numbers become fixed point (x 2^20,
// at most 0x800000) and go with the id to the handler of `a0` (virtual +8). One argument means zero for both, two
// mean zero for the second.
GT_FUNCTION(0x08879B00u, send_fixed_point_values_command, Void, (Game &game, Ptr<Object_08879B00> owner, u32 stream)) {
    GT_FRAME(0x50u);
    const u32 reader = frame.at(4u);
    Tokenizer_start(game, reader, stream);
    const Ptr<s8> name = Tokenizer_next_word(game, reader);
    const u32 id = func_08B77BFC(game, name);
    const Ptr<u8> first_token = Tokenizer_next_word(game, reader);
    const u64 both = func_08B77BF4(game, first_token);
    const u32 first_low = static_cast<u32>(both);
    const float first = double_to_float(game, first_low, static_cast<u32>(both >> 32));
    const Ptr<u8> second_token = Tokenizer_next_word(game, reader);
    const u64 both_2 = func_08B77BF4(game, second_token);
    const u32 second_low = static_cast<u32>(both_2);
    const float second = double_to_float(game, second_low, static_cast<u32>(both_2 >> 32));

    const s32 arguments = s32_at(game, frame.at(0xCu));
    if (arguments > 0) {
        u32 x = unsigned_word_312(first * 1024.0f) << 10;
        u32 y = unsigned_word_312(second * 1024.0f) << 10;
        if (arguments < 3) y = 0u;
        if (arguments == 1) {
            x = 0u;
        } else {
            if (0x00800000u < y) y = 0x00800000u;
            if (0x00800000u < x) x = 0x00800000u;
        }
        const u32 handler = func_0886B080(game, owner->f0);
        if (handler != 0u) call_virtual(game, handler, 8u, {handler, id, x, y});
    }
    const u32 text = word(game, reader);
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads two words from the stream `a1` and applies the second to `a0` (0x088757EC), then lets 0x08879E14 read the
// rest of the stream into `a0`.
GT_FUNCTION(0x0887A038u, reload_named_record, Void, (Game &game, Ptr<Object_088756F0> destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, reader, 4u);
    Tokenizer_start(game, &reader, source);
    Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    shut_down_named_object(game, destination, name);
    read_record_with_source_setter(game, destination, source);
    const u32 text = reader.f0;
    release_string_312(game.rt, game.ctx, text, frame.at(0u));
}

// Reads two names from the stream `text`; with arguments left, builds a new 0x7C-byte item from the second, configures
// its part 3, connects it to the description 0x0886C798 makes of the first name and adds it to `a0`.
GT_FUNCTION(0x0887A28Cu, add_item_from_text, Void, (Game &game, Ptr<Object_0887A28C> self, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0886C798, local_4, 4u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, text);
    const u32 first = Tokenizer_next_word(game, reader);
    const Ptr<u8> second = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        const Ptr<Object_0886AF24> owner = self->owner;
        const Ptr<Object_0887F704> block = static_cast<u32>(operator_new(game, 0x7Cu));
        construct_pair_holder_2(game, block, second, owner);
        const Ptr<Object_0887A28C_part> part = get_child(game, pointer_cast<Object_0886A9A0>(block), 3u);
        if (part != 0u) {
            const u32 flags = part->flags;
            part->fC = 0x24u;
            part->flags = with_bit_field(flags | 3u, 0u, 2u, 1u);
        }
        build_source_text_string(game, &local_4, self->owner, first);
        set_member_source_from_text(game, block, local_4.text);
        apply_member_parts(game, pointer_cast<Object_0886ADEC>(block), 1u);
        func_0886B2E8(game, pointer_cast<Object_0886B2E8>(self->owner), block);
        const u32 described = local_4.text;
        release_string_312(game.rt, game.ctx, described, frame.at(1u));
    }
    release_string_312(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Reads a name from the stream `text`; with arguments left, the thing 0x088756F0 finds in `a0` gets (0x0886DF90) the
// description 0x0886C798 makes of that name.
GT_FUNCTION(0x0887A830u, set_named_item_source, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0886C798, local_4, 4u);
    const u32 reader = frame.at(8u);
    Tokenizer_start(game, reader, text);
    const u32 name = Tokenizer_next_word(game, reader);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        const Ptr<Object_0886DF90> found = find_by_name_and_qualifier(game, self, text_08CA0084, text_08CA0074);
        if (found != 0u) {
            build_source_text_string(game, &local_4, self->owner, name);
            set_source_or_remove_child(game, found, local_4.text);
            const u32 described = local_4.text;
            release_string_312(game.rt, game.ctx, described, frame.at(1u));
        }
    }
    release_string_312(game.rt, game.ctx, word(game, reader), frame.at(0u));
}

// Destructor of `a0`: releases the object at +8 (virtual +0, with the word at +4), clears both, sets the base table
// and continues in 0x08B64654.
GT_FUNCTION(0x0887AC44u, Class_08CBFDA8_destroy_and_free, Void, (Game &game, Ptr<Object_08869D28_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBFDA8;
        const Ptr<u32> child = self->child;
        if (child != 0u) {
            call_virtual(game, child, 0u, {child, self->entry_store});
            self->child = 0u;
            self->entry_store = 0u;
        }
        self->method_table = methods_08CBFDE8;
    }
    operator_delete(game, self);
}

} // namespace gt::game
