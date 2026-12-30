// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct InsertAux {
    u32 bytes;
    u32 shift;
    u32 limit;
    u32 message;
    u32 copy;
    u32 destroy;
};

u32 insert_aux(Game &game, u32 vec, u32 position, u32 value, const InsertAux &k) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    // One element from `from` to `to`, in the order the asm copies it (2 bytes: low then high; 8 bytes: the high word first).
    auto move_one = [&](u32 from, u32 to) {
        if (k.bytes == 2u) {
            put8(game, to + 0x0u, u8_at(game, from + 0x0u));
            put8(game, to + 0x1u, u8_at(game, from + 0x1u));
        } else {
            const u32 hi = word(game, from + 0x4u);
            const u32 lo = word(game, from + 0x0u);
            put(game, to + 0x4u, hi);
            put(game, to + 0x0u, lo);
        }
    };
    u32 finish = word(game, vec + 0x4u);
    if (finish != word(game, vec + 0x8u)) {
        if (finish != 0u) {
            move_one(finish - k.bytes, finish);
            finish = word(game, vec + 0x4u);
        }
        const u32 last = finish - k.bytes;
        const u32 count = static_cast<u32>(static_cast<s32>((last - position)) >> (k.shift));
        put(game, vec + 0x4u, finish + k.bytes);
        u32 value_low;
        u32 value_high;
        if (k.bytes == 2u) {
            value_low = u8_at(game, value + 0x0u);
            value_high = u8_at(game, value + 0x1u);
        } else {
            value_low = word(game, value + 0x0u);
            value_high = word(game, value + 0x4u);
        }
        u32 to = last;
        u32 from = last;
        result = last - position;  // value_low when nothing moves; else the last word (8 bytes) or high byte (2 bytes) moved
        for (u32 i = 0u; static_cast<s32>(count) > 0 && i < count; ++i) {
            from -= k.bytes;
            move_one(from, to);
            result = k.bytes == 2u ? u8_at(game, from + 0x1u) : word(game, from + 0x0u);
            to -= k.bytes;
        }
        if (k.bytes == 2u) {
            put8(game, position + 0x0u, value_low);
            put8(game, position + 0x1u, value_high);
        } else {
            put(game, position + 0x0u, value_low);
            put(game, position + 0x4u, value_high);
        }
        return result;
    }
    const u32 size = static_cast<u32>(static_cast<s32>((finish - word(game, vec + 0x0u))) >> (k.shift));
    if (size == k.limit) throw_length_error(game, k.message);
    u32 bytes = 0u;
    u32 storage = 0u;
    bool allocate = true;
    if (size == 0u) {
        bytes = 1u << k.shift;
    } else {
        const u32 doubled = size << 1;
        if (doubled < size) {
            bytes = 0u - k.bytes;
        } else if (doubled == 0u) {
            allocate = false;
        } else {
            bytes = doubled << k.shift;
        }
    }
    if (allocate) {
        storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    u32 slot = call_address(game, k.copy, {word(game, vec + 0x0u), position, storage, frame.at(0x2u)}).v0;
    if (slot != 0u) move_one(value, slot);
    const u32 end = call_address(game, k.copy, {position, word(game, vec + 0x4u), slot + k.bytes, frame.at(0x1u)}).v0;
    call_address(game, k.destroy, {word(game, vec + 0x0u), word(game, vec + 0x4u), frame.at(0u)});
    const u32 old = word(game, vec + 0x0u);
    if (old != 0u) gt_libc_free(game, old);
    result = storage + bytes;
    put(game, vec + 0x8u, storage + bytes);
    put(game, vec + 0x4u, end);
    put(game, vec + 0x0u, storage);
    return result;
}

void insert_aux_void(Game &game, u32 vec, u32 position, u32 value, const InsertAux &k) {
    GT_FRAME(0x30u);
    // One element from `from` to `to`, in the order the asm copies it (2 bytes: low then high; 8 bytes: the high word first).
    auto move_one = [&](u32 from, u32 to) {
        if (k.bytes == 2u) {
            put8(game, to + 0x0u, u8_at(game, from + 0x0u));
            put8(game, to + 0x1u, u8_at(game, from + 0x1u));
        } else {
            const u32 hi = word(game, from + 0x4u);
            const u32 lo = word(game, from + 0x0u);
            put(game, to + 0x4u, hi);
            put(game, to + 0x0u, lo);
        }
    };
    u32 finish = word(game, vec + 0x4u);
    if (finish != word(game, vec + 0x8u)) {
        if (finish != 0u) {
            move_one(finish - k.bytes, finish);
            finish = word(game, vec + 0x4u);
        }
        const u32 last = finish - k.bytes;
        const u32 count = static_cast<u32>(static_cast<s32>((last - position)) >> (k.shift));
        put(game, vec + 0x4u, finish + k.bytes);
        u32 value_low;
        u32 value_high;
        if (k.bytes == 2u) {
            value_low = u8_at(game, value + 0x0u);
            value_high = u8_at(game, value + 0x1u);
        } else {
            value_low = word(game, value + 0x0u);
            value_high = word(game, value + 0x4u);
        }
        u32 to = last;
        u32 from = last;
          // value_low when nothing moves; else the last word (8 bytes) or high byte (2 bytes) moved
        for (u32 i = 0u; static_cast<s32>(count) > 0 && i < count; ++i) {
            from -= k.bytes;
            move_one(from, to);
            to -= k.bytes;
        }
        if (k.bytes == 2u) {
            put8(game, position + 0x0u, value_low);
            put8(game, position + 0x1u, value_high);
        } else {
            put(game, position + 0x0u, value_low);
            put(game, position + 0x4u, value_high);
        }
        return;
    }
    const u32 size = static_cast<u32>(static_cast<s32>((finish - word(game, vec + 0x0u))) >> (k.shift));
    if (size == k.limit) throw_length_error(game, k.message);
    u32 bytes = 0u;
    u32 storage = 0u;
    bool allocate = true;
    if (size == 0u) {
        bytes = 1u << k.shift;
    } else {
        const u32 doubled = size << 1;
        if (doubled < size) {
            bytes = 0u - k.bytes;
        } else if (doubled == 0u) {
            allocate = false;
        } else {
            bytes = doubled << k.shift;
        }
    }
    if (allocate) {
        storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    u32 slot = call_address(game, k.copy, {word(game, vec + 0x0u), position, storage, frame.at(0x2u)}).v0;
    if (slot != 0u) move_one(value, slot);
    const u32 end = call_address(game, k.copy, {position, word(game, vec + 0x4u), slot + k.bytes, frame.at(0x1u)}).v0;
    call_address(game, k.destroy, {word(game, vec + 0x0u), word(game, vec + 0x4u), frame.at(0u)});
    const u32 old = word(game, vec + 0x0u);
    if (old != 0u) gt_libc_free(game, old);
    put(game, vec + 0x8u, storage + bytes);
    put(game, vec + 0x4u, end);
    put(game, vec + 0x0u, storage);
}

} // namespace

GT_FUNCTION(0x08B8D028u, insert_single_aux_element, Void, (Game &game, Ptr<Object_08B8D028> vec, Ptr<Object_08B8D028_1> position, Ptr<Object_08B8D028_2> value)) {
    insert_aux_void(game, vec, position, value, InsertAux{2u, 1u, 0x7FFFFFFFu, text_08C9BA58, 0x08B8CFF0u, 0x08B8CFE0u});
}

GT_FUNCTION(0x08C4F48Cu, insert_into_vector, Word, (Game &game, Ptr<Object_08C4F48C> vec, Ptr<Object_08C4F48C_1> position, Ptr<Object_08C4F48C_2> value)) {
    return insert_aux(game, vec, position, value, InsertAux{8u, 3u, 0x1FFFFFFFu, text_08CB539C, 0x08C4F17Cu, 0x08C4F16Cu});
}

} // namespace gt::game
