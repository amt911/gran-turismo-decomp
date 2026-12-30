// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct InsertPolicy {
    u32 move_tail;
    u32 copy_part;
    u32 finish;
    u32 allocate;        // (bytes) or (bytes, 4)
    bool allocate_aligned;
    u32 release;         // (block) or (block, bytes, 4)
    bool release_sized;
    u32 length_error;    // the text 0x08B5ADDC reports when the size is 0x3FFFFFFF
    bool skip_empty;     // a doubled size of 0 allocates nothing (0x08C47468 shape)
};

u32 insert_word(Game &game, u32 vector, u32 position, u32 value_pointer, const InsertPolicy &policy) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, vector + 4u);
        }
        const u32 moved_end = end;
        put(game, vector + 4u, end + 4u);
        const u32 bytes = ((moved_end - 4u) - position) & ~3u;
        const u32 value = word(game, value_pointer);
        result = call_address(game, policy.move_tail, {moved_end - bytes, position, bytes}).v0;
        put(game, position, value);
        return result;
    }
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>((static_cast<s32>((end - begin)) >> 2));
    if (size == 0x3FFFFFFFu) throw_length_error(game, policy.length_error);
    u32 bytes = 4u;
    u32 storage = 0u;
    bool allocate = true;
    if (size != 0u) {
        const u32 doubled = size << 1;
        if (doubled < size) {
            bytes = 0xFFFFFFFCu;
        } else if (policy.skip_empty && doubled == 0u) {
            bytes = 0u;
            allocate = false;
        } else {
            bytes = doubled << 2;
        }
    }
    if (allocate) {
        if (policy.allocate_aligned) storage = call_address(game, policy.allocate, {bytes, 4u}).v0;
        else storage = call_address(game, policy.allocate, {bytes}).v0;
        begin = word(game, vector);
    }
    u32 slot = call_address(game, policy.copy_part, {begin, position, storage, frame.at(2)}).v0;
    if (slot != 0u) put(game, slot, word(game, value_pointer));
    slot += 4u;
    const u32 tail_end = call_address(game, policy.copy_part, {position, word(game, vector + 4u), slot, frame.at(1)}).v0;
    call_address(game, policy.finish, {word(game, vector), word(game, vector + 4u), frame.at(0)});
    const u32 old_block = word(game, vector);
    const s32 old_units = (static_cast<s32>((word(game, vector + 8u) - old_block)) >> 2);
    if (old_block != 0u) {
        if (policy.release_sized) call_address(game, policy.release, {old_block, static_cast<u32>(old_units) << 2, 4u});
        else call_address(game, policy.release, {old_block});
    }
    const u32 limit = storage + bytes;
    put(game, vector + 8u, limit);
    put(game, vector + 4u, tail_end);
    put(game, vector, storage);
    return limit;
}

void insert_word_void(Game &game, u32 vector, u32 position, u32 value_pointer, const InsertPolicy &policy) {
    GT_FRAME(0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, vector + 4u);
        }
        const u32 moved_end = end;
        put(game, vector + 4u, end + 4u);
        const u32 bytes = ((moved_end - 4u) - position) & ~3u;
        const u32 value = word(game, value_pointer);
        call_address(game, policy.move_tail, {moved_end - bytes, position, bytes});
        put(game, position, value);
        return;
    }
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>((static_cast<s32>((end - begin)) >> 2));
    if (size == 0x3FFFFFFFu) throw_length_error(game, policy.length_error);
    u32 bytes = 4u;
    u32 storage = 0u;
    bool allocate = true;
    if (size != 0u) {
        const u32 doubled = size << 1;
        if (doubled < size) {
            bytes = 0xFFFFFFFCu;
        } else if (policy.skip_empty && doubled == 0u) {
            bytes = 0u;
            allocate = false;
        } else {
            bytes = doubled << 2;
        }
    }
    if (allocate) {
        if (policy.allocate_aligned) storage = call_address(game, policy.allocate, {bytes, 4u}).v0;
        else storage = call_address(game, policy.allocate, {bytes}).v0;
        begin = word(game, vector);
    }
    u32 slot = call_address(game, policy.copy_part, {begin, position, storage, frame.at(2)}).v0;
    if (slot != 0u) put(game, slot, word(game, value_pointer));
    slot += 4u;
    const u32 tail_end = call_address(game, policy.copy_part, {position, word(game, vector + 4u), slot, frame.at(1)}).v0;
    call_address(game, policy.finish, {word(game, vector), word(game, vector + 4u), frame.at(0)});
    const u32 old_block = word(game, vector);
    const s32 old_units = (static_cast<s32>((word(game, vector + 8u) - old_block)) >> 2);
    if (old_block != 0u) {
        if (policy.release_sized) call_address(game, policy.release, {old_block, static_cast<u32>(old_units) << 2, 4u});
        else call_address(game, policy.release, {old_block});
    }
    const u32 limit = storage + bytes;
    put(game, vector + 8u, limit);
    put(game, vector + 4u, tail_end);
    put(game, vector, storage);
}

} // namespace

GT_FUNCTION(0x08BFB9D8u, insert_word_into_pointer_vector, Void, (Game &game, Ptr<Object_089AFA10_2> vector, u32 position, Ptr<Object_08BFB9D8_2> value_pointer)) {
    insert_word_void(game, vector, position, value_pointer, {0x08B79BACu, 0x08BF91E8u, 0x08BF91D8u, 0x08A5BC20u, true, 0x08A5BC54u, true, text_08CA5140, false});
}

// 0x08C2B0D4 / 0x08BFB9D8: the same insert with the sized allocator 0x08A5BC20(bytes, 4) and release 0x08A5BC54(block, bytes, 4).
GT_FUNCTION(0x08C2B0D4u, insert_word_with_sized_allocator, Word, (Game &game, Ptr<Object_08C2B0D4> vector, Ptr<Object_08C2B0D4_1> position, Ptr<Object_08C2B0D4_2> value_pointer)) {
    return insert_word(game, vector, position, value_pointer, {0x08B79BACu, 0x08C2AAD0u, 0x08C2AAC0u, 0x08A5BC20u, true, 0x08A5BC54u, true, text_08CB1CA0, false});
}

GT_FUNCTION(0x08C47468u, insert_word_into_queue, Void, (Game &game, Ptr<Object_089AFA10_2> vector, Ptr<Object_08C47468_1> position, u32 value_pointer)) {
    insert_word_void(game, vector, position, value_pointer, {0x08B79BACu, 0x08C46FE4u, 0x08C46FD4u, 0x08B35DA0u, false, 0x08B35254u, false, text_08CB4AD4, true});
}

GT_FUNCTION(0x08C475C8u, insert_word_value, Void, (Game &game, Ptr<Object_089AFA10_2> vector, Ptr<Object_08C46F94_1> position, u32 value_pointer)) {
    insert_word_void(game, vector, position, value_pointer, {0x08B79BACu, 0x08C46F64u, 0x08BBB8F8u, 0x08B35DA0u, false, 0x08B35254u, false, text_08CB4AD4, true});
}

} // namespace gt::game
