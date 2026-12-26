// Functions that share the helpers of this file.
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
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    destroy(game, header);
}

} // namespace

// Reads one value of `type` from the little-endian byte stream *stream (advancing it) into `value`, a {type token, object} pair.
// Types 0x10000 + n are records of `types` (their fields read one by one); below 16 they are scalars, strings and objects.
GT_FUNCTION(0x08BC65F4u, func_08BC65F4, Void, (Game &game, u32 types, u32 stream, u32 value, u32 type)) {
    Frame frame(game, 0x80u);
    if (signed_of(type) > 0xFFFF) {
        const u32 record = type_record(game, types, type - 0x10000u);
        if (record == 0u) return;
        const u32 fields = record + 4u;
        const u32 slot = frame.at(0x3Cu);
        for (u32 field = word(game, fields); field != word(game, fields + 4u); field += 0x10u) {
            if (word(game, field + 4u) != 2u) {
                func_08B19590(game, slot, value, word(game, field), 0u);
                func_08BC65F4(game, types, stream, slot, word(game, field + 4u));
                func_08B18A98(game, slot);
                continue;
            }
            u32 items = word(game, field + 0xCu);
            if (items == 0u) {
                items = static_cast<u32>(read_bytes(game, stream, 4u));
                if (word(game, value) != 0u) func_08B19390(game, value, word(game, field), items);
            }
            for (u32 item = 0u; signed_of(items) > 0 && item != items; ++item) {
                func_08B19590(game, slot, value, word(game, field), item);
                func_08BC65F4(game, types, stream, slot, word(game, field + 8u));
                func_08B18A98(game, slot);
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
            const u32 record = type_record(game, types, kind - 0x10000u);
            if (record != 0u) found = word(game, record);
        } else if (kind < 16u) {
            found = func_08BBC044(game, kind);
        }
        const u32 made = func_08B19030(game, found);
        const u32 token = word(game, value);
        u32 holder = 0u;
        if (token == func_08BC4EB4(game)) holder = word(game, value + 4u);
        const u32 object_slot = frame.at(0x3Cu);
        if (made != 0u && holder != 0u) {
            const u32 handle = frame.at(0x30u);
            call_virtual(game, made, 0x8u, {handle, made});
            func_08B18C3C(game, handle, holder);
            func_08B18A98(game, handle);
            call_virtual(game, made, 0xCu, {object_slot, made, holder});
        } else {
            put(game, frame.at(0x3Cu), 0u);
            put(game, frame.at(0x40u), 0u);
            put8(game, frame.at(0x44u), 0u);
        }
        func_08BC65F4(game, types, stream, object_slot, kind);
        func_08B18A98(game, object_slot);
        return;
    }
    case 3u: {
        const u32 text = frame.at(0x3Cu);
        const u32 length = static_cast<u32>(read_bytes(game, stream, 4u));
        func_08BBD380(game, text, length, 0u, frame.at(2u));
        for (u32 index = 0u; signed_of(length) > 0 && index != length; ++index) {
            if (signed_of(word(game, word(game, text) - 4u)) >= 0) func_08BAFF30(game, text);
            const u32 data = word(game, text);
            put8(game, data + index, static_cast<u32>(read_bytes(game, stream, 1u)));
        }
        const u32 token = word(game, value);
        if (token == func_08BC4D2C(game)) {
            const u32 object = word(game, value);
            call_virtual(game, object, 0x20u, {object, word(game, value + 4u), text});
        } else {
            const u32 wide = frame.at(0x1Cu);
            func_08C74A68(game, wide, word(game, text), frame.at(6u));
            const u32 again = word(game, value);
            if (again == func_08BC4BA4(game)) {
                const u32 object = word(game, value);
                call_virtual(game, object, 0x20u, {object, word(game, value + 4u), wide});
            }
            release_text(game, wide, 0x08D77498u, func_08C74884);
        }
        release_text(game, text, 0x08D75298u, func_08B93554);
        return;
    }
    case 4u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = word(game, value);
        put8(game, frame.at(5u), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC4A2C(game), frame.at(5u));
        return;
    }
    case 5u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = word(game, value);
        put8(game, frame.at(4u), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC48B4(game), frame.at(4u));
        return;
    }
    case 6u: {
        const u64 read = read_bytes(game, stream, 1u);
        const u32 token = word(game, value);
        put8(game, frame.at(3u), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC473C(game), frame.at(3u));
        return;
    }
    case 7u: {
        const u32 byte = static_cast<u32>(read_bytes(game, stream, 1u));
        func_08B19E84(game, value, static_cast<u32>(static_cast<s32>(static_cast<s8>(byte))));
        return;
    }
    case 8u: {
        const u64 read = read_bytes(game, stream, 2u);
        const u32 token = word(game, value);
        put16(game, frame.at(0xAu), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC45C4(game), frame.at(0xAu));
        return;
    }
    case 9u: {
        const u64 read = read_bytes(game, stream, 2u);
        const u32 token = word(game, value);
        put16(game, frame.at(8u), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC444C(game), frame.at(8u));
        return;
    }
    case 10u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = word(game, value);
        put(game, frame.at(0x18u), static_cast<u32>(read));
        store_scalar(game, value, token, func_08BC42D4(game), frame.at(0x18u));
        return;
    }
    case 11u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = word(game, value);
        put(game, frame.at(0x14u), static_cast<u32>(read));
        store_scalar(game, value, token, static_cast<u32>(func_08B9E8D4(game)), frame.at(0x14u));
        return;
    }
    case 12u: {
        const u64 read = read_bytes(game, stream, 4u);
        const u32 token = word(game, value);
        put(game, frame.at(0x10u), static_cast<u32>(read));
        store_scalar(game, value, token, static_cast<u32>(func_08B9DDB0(game)), frame.at(0x10u));
        return;
    }
    case 13u:
    case 14u: {
        const u64 wide = read_bytes(game, stream, 8u);
        const u32 at = type == 13u ? frame.at(0x28u) : frame.at(0x20u);
        const u32 token = word(game, value);
        put(game, at, static_cast<u32>(wide));
        put(game, at + 4u, static_cast<u32>(wide >> 32));
        const u32 expected = type == 13u ? func_08BC415C(game) : func_08BC3FE4(game);
        store_scalar(game, value, token, expected, at);
        return;
    }
    default: {  // 15
        const u64 wide = read_bytes(game, stream, 8u);
        const float converted = func_08B71EC8(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
        const u32 token = word(game, value);
        put_float(game, frame.at(0xCu), converted);
        store_scalar(game, value, token, static_cast<u32>(func_08B9DDB0(game)), frame.at(0xCu));
        return;
    }
    }
}

} // namespace gt::game
