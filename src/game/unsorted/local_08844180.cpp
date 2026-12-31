// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 guarded_init(Game &game, u32 self, u32 argument, u32 vtable, u32 size, void (*construct)(Game &, u32, u32), u32 guard, u32 slot,
                 u32 guard_value) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, self);
    put(game, self, vtable);
    const u32 allocated = static_cast<u32>(operator_new(game, size));
    construct(game, allocated, argument);
    put(game, self + 0x14u, allocated);
    u32 result = 0x08D70000u;
    if (u8_at(game, guard) == 0u) {
        result = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (result != 0u) {
            put(game, slot, guard_value);
            result = static_cast<u32>(cxa_guard_release(game, guard));
        }
    }
    put(game, self + 0x18u, slot);
    return result;
}

} // namespace

// Constructor of an object with table 0x08CBD898: a 0x88-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x08844180u, construct_object_with_shared_static, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, methods_of_mRaceBuildParameter, 0x88u, with_words<reset_and_copy_record_block>, &g_race_build_parameter_is_ready, &g_race_build_parameter_methods, methods_08CBEC08);
}

// Constructor of an object with table 0x08CBD678: an 8-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x0884607Cu, func_0884607C, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, methods_of_mGameCondition, 0x8u, with_words<copy_condition_handle>, &g_game_condition_is_ready, &g_game_condition_methods, methods_08CBED68);
}

// Constructor of an object with table 0x08CBE6A0: a 0x28-byte member built from `argument`, and a shared static at +0x18.
GT_FUNCTION(0x08A2D930u, construct_guarded_shared_object, Word, (Game &game, u32 self, u32 argument)) {
    return guarded_init(game, self, argument, methods_of_mPDINetworkUserId, 0x28u, with_words<reset_and_copy_ten_words_2>, &g_pdi_user_is_ready, table_pdi_network_user_id, methods_08CD1E00);
}

// basic_string::resize(self, size, fill): appends size - length copies of fill, or cuts the tail down to size.
// A size above 0x3FFFFFFC is the length error (0x08B5ADDC does not return).
GT_FUNCTION(0x08B86674u, resize_byte_string_fill, Word, (Game &game, Ptr<u32> self, u32 size, u32 fill_char)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_char)));
    u32 length;
    {
        GT_FRAME(0x10u);
        length = word(game, *self - 0xCu);
        if (size > 0x3FFFFFFCu) throw_length_error(game, text_08C97C18);
    }
    if (length < size) return append_repeated_char(game, self, size - length, fill);
    if (size < length) return mutate_string_gap(game, pointer_cast<Object_08B8634C>(self), size, length - size, 0u);
    return 0u;
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place.
GT_FUNCTION(0x08B945C4u, assign_chars_2, Void, (Game &game, Ptr<Object_089F09EC_1> self, Ptr<u8> begin, u32 count)) {
    Ptr<Object_0880D054_2> data = self->string_data;
    {
        GT_FRAME(0x10u);
        u32 length = word(game, data - 0xCu);
        if (count > 0x3FFFFFFCu) length = static_cast<u32>(throw_length_error(game, text_08C9F6DC) >> 32);
        const bool outside = begin < data || data + length < begin;
        if (!outside && s32_at(game, data - 4u) <= 0) {
            const u32 offset = begin - data;
            Ptr<Object_0880D054_2> target = data;
            if (offset >= count) {
                if (count == 1u) {
                    data->buffer[0u] = *begin;
                } else {
                    gt_libc_memcpy(game, data, begin, count);
                }
                target = self->string_data;
            } else if (offset != 0u) {
                if (count == 1u) {
                    data->buffer[0u] = *begin;
                } else {
                    gt_libc_memmove(game, address_of(data->buffer[0u]), begin, count);
                }
                target = self->string_data;
            }
            put(game, target - 4u, 0u);
            put(game, target - 0xCu, count);
            target->buffer[count] = g_counted_string_terminator;
            return;
        }
    }
    replace_string_range_2(game, pointer_cast<Object_08B94540>(self), 0u, word(game, data - 0xCu), begin, count);
}

// Replaces count bytes at position in the buffer *self with the bytes at source, after reporting out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC. A source outside the buffer or a shared buffer goes to 0x08B94540; else it grows and moves the bytes.
GT_FUNCTION(0x08BAFD74u, replace_string_bytes, Void, (Game &game, Ptr<Object_088B0AA0> self, u32 position, Ptr<u8> source, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08838DA8_1> data = self->f0;
    u32 length = word(game, data - 0xCu);
    if (length < position) length = static_cast<u32>(func_08B5AEDC(game, text_08CA09E0) >> 32);
    bool before = false;
    if (0x3FFFFFFCu - length < count) {
        const u64 result = throw_length_error(game, text_08CA09E0);
        before = static_cast<u32>(result) != 0u;
        length = static_cast<u32>(result >> 32);
    } else {
        before = source < data;
    }
    if (before || data + length < source || static_cast<s32>(word(game, data - 4u)) > 0) {
        frame.close();
        replace_string_range_2(game, pointer_cast<Object_08B94540>(self), position, 0u, source, count);
        return;
    }
    const u32 distance = source - data;
    resize_string_gap(game, pointer_cast<Object_08B943A0>(self), position, 0u, count);
    const Ptr<Object_08838DA8_1> new_data = self->f0;
    const Ptr<u8> new_source = new_data + distance;
    const Ptr<u8> end = address_of(new_source[count]);
    const Ptr<Object_0880D054_2> destination = new_data + position;
    const auto move = [&](Ptr<Object_0880D054_2> to, Ptr<u8> from, u32 bytes) {
        if (bytes == 1u) {
            to->buffer[0u] = *from;
        } else {
            gt_libc_memcpy(game, to, from, bytes);
        }
    };
    if (destination >= end) {
        move(destination, new_source, count);
    } else if (new_source >= destination) {
        move(destination, end, count);
    } else {
        const u32 offset = destination - new_source;
        move(destination, new_source, offset);
        move(destination + offset, address_of(destination->buffer[count]), count - offset);
    }
}

} // namespace gt::game
