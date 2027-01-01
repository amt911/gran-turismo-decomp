// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes the next `bytes` (at most 8) of the byte stream *stream, little-endian, and advances it.
u64 read_bytes(Game &game, u32 stream, u32 bytes) {
    const u32 at = word(game, stream);
    u64 result = 0u;
    for (u32 index = 0u; index < bytes; ++index) {
        result |= static_cast<u64>(u8_at(game, at + index)) << (8u * index);
        put(game, stream, at + index + 1u);
    }
    return result;
}

// The record of class or type 0x10000 + index in `types` (0x14 bytes each from +8 to +0xC); 0 when there is none.
u32 type_record(Game &game, u32 types, u32 index) {
    if (signed_of(index) < 0) return 0u;
    const u32 count = static_cast<u32>(signed_of(word(game, types + 0xCu) - word(game, types + 8u)) >> 2) * 0xCCCCCCCDu;
    if (!(signed_of(index) < signed_of(count))) return 0u;
    return word(game, types + 8u) + index * 0x14u;
}

// Stores the scalar at `at` through slot 0x20 of the value's object when the stored type token is the expected one.
void store_scalar(Game &game, u32 value, u32 token, u32 expected, u32 at) {
    if (token != expected) return;
    const u32 object = word(game, value);
    call_virtual(game, object, 0x20u, {object, word(game, value + 4u), at});
}

// Drops a reference to the shared string held in `slot`, freeing it with `destroy` on the last one. The empty string is left alone.
void release_text(Game &game, u32 slot, u32 empty, void (*destroy)(Game &, u32)) {
    const u32 data = word(game, slot);
    const u32 header = data - 0xCu;
    if (header == empty) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    destroy(game, header);
}

} // namespace

// Reads one value of `type` from the little-endian byte stream *stream (advancing it) into `value`, a {type token, object} pair.
// Types 0x10000 + n are records of `types` (their fields read one by one); below 16 they are scalars, strings and objects.
GT_FUNCTION(0x08BC65F4u, deserialize_typed_value, Void, (Game &game, Ptr<Object_08BC65F4> types, Ptr<Object_08BC65F4_1> stream, Ptr<Object_08BC65F4_2> value, u32 type)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u8, local_3, 3u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(u8, local_5, 5u);
    GT_LOCAL(u16, local_8, 8u);
    GT_LOCAL(u16, local_A, 0xAu);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    if (signed_of(type) > 0xFFFF) {
        const Ptr<Object_08BC65F4_record> record = type_record(game, types, type - 0x10000u);
        if (record == 0u) return;
        const Ptr<Object_08BC65F4_fields> fields = address_of(record->f4);
        GT_LOCAL(Object_08B18A58, slot, 0x3Cu);
        for (Ptr<Object_08BC65F4_field> field = fields->begin; field != fields->end; ++field) {
            if (field->type != 2u) {
                find_and_fill_record(game, pointer_cast<Object_08B194E0>(&slot), value, field->f0, 0u);
                deserialize_typed_value(game, types, stream, pointer_cast<Object_08BC65F4_2>(&slot), field->type);
                release_active_handle(game, &slot);
                continue;
            }
            u32 items = field->fC;
            if (items == 0u) {
                items = static_cast<u32>(read_bytes(game, stream, 4u));
                if (value->name != 0u) find_and_invoke_by_name(game, pointer_cast<Object_08B18BCC>(value), field->f0, items);
            }
            for (u32 item = 0u; signed_of(items) > 0 && item != items; ++item) {
                find_and_fill_record(game, pointer_cast<Object_08B194E0>(&slot), value, field->f0, item);
                deserialize_typed_value(game, types, stream, pointer_cast<Object_08BC65F4_2>(&slot), field->f8);
                release_active_handle(game, &slot);
            }
        }
        return;
    }
    if (type >= 16u) return;
    switch (type) {
    case 0u:
    case 2u: return;
    case 1u: {
        const u32 kind = static_cast<u32>(read_bytes(game, stream, 4u));
        if (kind == 0u) return;
        u32 found = 0u;
        if (signed_of(kind) > 0xFFFF) {
            const Ptr<Object_08BC65F4_record_v2> record = type_record(game, types, kind - 0x10000u);
            if (record != 0u) found = record->f0;
        } else if (kind < 16u) {
            found = func_08BBC044(game, kind);
        }
        const u32 made = find_entry_by_name_suffix(game, found);
        const u32 token = value->name;
        u32 holder = 0u;
        if (token == func_08BC4EB4(game)) holder = value->f4;
        const u32 object_slot = frame.at(0x3Cu);
        if (made != 0u && holder != 0u) {
            GT_LOCAL(Object_08B18A58, handle, 0x30u);
            call_virtual(game, made, 0x8u, {address_of(handle), made});
            invoke_held_object(game, pointer_cast<Object_08B18C3C>(&handle), holder);
            release_active_handle(game, &handle);
            call_virtual(game, made, 0xCu, {object_slot, made, holder});
        } else {
            put(game, frame.at(0x3Cu), 0u);
            put(game, frame.at(0x40u), 0u);
            put8(game, frame.at(0x44u), 0u);
        }
        deserialize_typed_value(game, types, stream, object_slot, kind);
        release_active_handle(game, object_slot);
        return;
    }
    case 3u: {
        GT_LOCAL(Object_08BAFF30, text, 0x3Cu);
        const u32 length = static_cast<u32>(read_bytes(game, stream, 4u));
        construct_signed_filled_string(game, pointer_cast<Object_08BBD380>(&text), length, 0u, frame.at(2u));
        for (u32 index = 0u; signed_of(length) > 0 && index != length; ++index) {
            if (signed_of(word(game, text.string_data - 4u)) >= 0) make_string_unshareable(game, &text);
            const Ptr<u8> data = text.string_data;
            put8(game, data + index, static_cast<u32>(read_bytes(game, stream, 1u)));
        }
        const u32 token = value->name;
        if (token == func_08BC4D2C(game)) {
            const u32 object = value->name;
            call_virtual(game, object, 0x20u, {object, value->f4, address_of(text)});
        } else {
            GT_LOCAL(u32, wide, 0x1Cu);
            construct_string_from_c_string_2(game, &wide, text.string_data, frame.at(6u));
            const u32 again = value->name;
            if (again == func_08BC4BA4(game)) {
                const u32 object = value->name;
                call_virtual(game, object, 0x20u, {object, value->f4, address_of(wide)});
            }
            release_text(game, address_of(wide), &g_empty_string_rep, func_08C74884);
        }
        release_text(game, address_of(text), data_shared_empty_cell, free_memory_3);
        return;
    }
    case 4u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = value->name;
        local_5 = static_cast<u32>(read);
        store_scalar(game, value, token, func_08BC4A2C(game), address_of(local_5));
        return;
    }
    case 5u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = value->name;
        local_4 = static_cast<u32>(read);
        store_scalar(game, value, token, get_unsigned_char_type(game), address_of(local_4));
        return;
    }
    case 6u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = value->name;
        local_3 = static_cast<u32>(read);
        store_scalar(game, value, token, get_signed_char_type(game), address_of(local_3));
        return;
    }
    case 7u: {
        const u32 byte = static_cast<u32>(read_bytes(game, stream, 1u));
        set_value_from_int_2(game, value, static_cast<u32>(static_cast<s32>(static_cast<s8>(byte))));
        return;
    }
    case 8u: {
        const u64 read = read_bytes(game, stream, 2u);
        const u32 token = value->name;
        local_A = static_cast<u32>(read);
        store_scalar(game, value, token, get_signed_short_type(game), address_of(local_A));
        return;
    }
    case 9u: {
        const u64 read = read_bytes(game, stream, 2u);
        const u32 token = value->name;
        local_8 = static_cast<u32>(read);
        store_scalar(game, value, token, func_08BC444C(game), address_of(local_8));
        return;
    }
    case 10u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = value->name;
        local_18 = static_cast<u32>(read);
        store_scalar(game, value, token, get_signed_int_type(game), address_of(local_18));
        return;
    }
    case 11u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = value->name;
        local_14 = static_cast<u32>(read);
        store_scalar(game, value, token, static_cast<u32>(func_08B9E8D4(game)), address_of(local_14));
        return;
    }
    case 12u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = value->name;
        local_10 = static_cast<u32>(read);
        store_scalar(game, value, token, static_cast<u32>(get_holding_thread_record(game)), address_of(local_10));
        return;
    }
    case 13u:
    case 14u: {
        const u64 wide = read_bytes(game, stream, 8u);
        const Ptr<Object_08BC65F4_at_> at = type == 13u ? frame.at(0x28u) : frame.at(0x20u);
        const u32 token = value->name;
        at->f0 = static_cast<u32>(wide);
        at->f4 = static_cast<u32>(wide >> 32);
        const u32 expected = type == 13u ? func_08BC415C(game) : func_08BC3FE4(game);
        store_scalar(game, value, token, expected, at);
        return;
    }
    default: {  // 15
        const u64 wide = read_bytes(game, stream, 8u);
        const float converted = double_to_float(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
        const u32 token = value->name;
        local_C = converted;
        store_scalar(game, value, token, static_cast<u32>(get_holding_thread_record(game)), address_of(local_C));
        return;
    }
    }
}

} // namespace gt::game
