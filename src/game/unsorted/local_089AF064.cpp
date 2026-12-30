// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct InsertLayout {
    u32 size;
    u32 max_count;
    u32 limit_message;
    u32 copy_range;
    u32 destroy_range;
};

void insert_element(Game &game, u32 self, u32 position, u32 value, const InsertLayout &layout) {
    const u32 size = layout.size;
    const unsigned shift = size == 4u ? 2u : 1u;
    GT_FRAME(0x30u);
    const auto load_element = [&](u32 address) { return size == 4u ? word(game, address) : static_cast<u32>(s16_at(game, address)); };
    const auto store_element = [&](u32 address, u32 element) {
        if (size == 4u) put(game, address, element);
        else put16(game, address, static_cast<u16>(element));
    };
    const u32 end = word(game, self + 0x4u);
    if (end != word(game, self + 0x8u)) {
        if (end != 0u) store_element(end, load_element(end - size));
        const u32 old_end = end;
        put(game, self + 0x4u, end + size);
        const u32 moving = (old_end - size - position) & ~(size - 1u);
        const u32 element = load_element(value);
        gt_libc_memmove(game, old_end - moving, position, moving);
        store_element(position, element);
        return;
    }
    const u32 count = static_cast<u32>(static_cast<s32>(end - word(game, self)) >> shift);
    if (count == layout.max_count) throw_length_error(game, layout.limit_message);
    u32 elements = 1u;
    u32 bytes = size;
    if (count != 0u) {
        elements = count << 1;
        if (elements < count) {
            bytes = 0u - size;
        } else {
            bytes = elements << shift;
        }
    }
    const u32 block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 slot = call_address(game, layout.copy_range, {word(game, self), position, block, frame.at(0x2u)}).v0;
    if (slot != 0u) store_element(slot, load_element(value));
    const u32 new_end = call_address(game, layout.copy_range, {position, word(game, self + 0x4u), slot + size, frame.at(0x1u)}).v0;
    call_address(game, layout.destroy_range, {word(game, self), word(game, self + 0x4u), frame.at(0x0u)});
    if (word(game, self) != 0u) gt_libc_free(game, word(game, self));
    put(game, self + 0x8u, block + bytes);
    put(game, self + 0x4u, new_end);
    put(game, self, block);
}

// The three vector inserts 0x08C47468 / 0x08C475C8 (4-byte elements) and 0x08C47EA4 (2-byte elements, the value sign-extended when read for the shift) differ only in the
// element size and in the two helper functions of the reallocation path (`copy_helper`: the range copy, `finish_helper`: the call on the old range).
// a0 = the vector (begin +0, end +4, capacity end +8), a1 = the insert position, a2 = a pointer to the value. With room (end != capacity) the last element is copied to the slot after
// it (an empty vector skips that), the end moves up by one element and the elements from the position are shifted with 0x08B79BAC(old end - bytes, position, bytes) (bytes = whole elements between
// them: (old end - element - position) rounded down), the value (read before the shift) going to the position; v0 = the shift's result. Without room the size n (elements, signed) is doubled (1 for
// an empty vector; at the maximum 0x08B5ADDC reports it with the string 0x08CB4AD4; a doubling that wraps asks for one element less than 0 bytes, one that reaches 0 allocates nothing) and
// 0x08B35DA0(bytes) allocates; `copy_helper` copies [begin, position) in front (answer: its end; a non-zero one gets the value), then [position, end) after it, `finish_helper` is called on the old range, the old
// buffer is released with 0x08B35254 and the vector becomes (buffer, the new end, buffer + bytes); v0 = buffer + bytes.
void vector_insert(Game &game, u32 vector, u32 position, u32 value_pointer, u32 element, u32 copy_helper, u32 finish_helper) {
    const unsigned shift = element == 4u ? 2u : 1u;
    GT_FRAME(0x30u);
    const auto read_value = [&](u32 address) { return element == 4u ? word(game, address) : (u16_at(game, address) | 0u); };
    const auto write_value = [&](u32 address, u32 value) {
        if (element == 4u) put(game, address, value);
        else put16(game, address, value);
    };
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        u32 old_end = 0u;
        if (end != 0u) {
            write_value(end, read_value(end - element));
            end = word(game, vector + 4u);
            old_end = end;
        }
        put(game, vector + 4u, end + element);
        const u32 bytes = (old_end - element - position) & ~(element - 1u);
        const u32 value = element == 4u ? word(game, value_pointer) : static_cast<u32>(s16_at(game, value_pointer));
        gt_libc_memmove(game, old_end - bytes, position, bytes);
        write_value(position, value);
        return;
    }
    const u32 begin = word(game, vector);
    const s32 count = static_cast<s32>(end - begin) >> shift;
    if (static_cast<u32>(count) == (element == 4u ? 0x3FFFFFFFu : 0x7FFFFFFFu)) throw_length_error(game, text_08CB4AD4);
    u32 buffer = 0u;
    u32 bytes = 0u;
    bool allocate = true;
    if (count == 0) {
        bytes = element;
    } else {
        const u32 doubled = static_cast<u32>(count) << 1;
        if (doubled < static_cast<u32>(count)) {
            bytes = 0u - element;
        } else if (doubled == 0u) {
            allocate = false;
        } else {
            bytes = doubled << shift;
        }
    }
    if (allocate) buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 copied = call_address(game, copy_helper, {word(game, vector), position, buffer, frame.at(2u)}).v0;
    if (copied != 0u) write_value(copied, read_value(value_pointer));
    const u32 second_end = call_address(game, copy_helper, {position, word(game, vector + 4u), copied + element, frame.at(1u)}).v0;
    call_address(game, finish_helper, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(game, vector);
    if (old_buffer != 0u) gt_libc_free(game, old_buffer);
    put(game, vector + 8u, buffer + bytes);
    put(game, vector + 4u, second_end);
    put(game, vector, buffer);
}

// 0x089AF064 and 0x089AF1CC share this body (their last call differs, `final_call`). extra_argument must be 1, else v0 = 1 and nothing runs. Otherwise:
// 0x089AB370 fills the frame's slot 4, 0x089FD934 and 0x08BF9104 find an entry (stored at slot 0), an object of 12 bytes comes from 0x08B62344
// (and 0x08BF99BC when the entry needs it), its vtable words are set, and 0x08A76ABC, 0x08A5BB7C (when slot 4 is zero), `final_call`,
// 0x08A5B9EC, 0x089FD82C and 0x08A5B9EC run with the registers the asm passes.
u32 build_then_call(Game &game, u32 object_holder, u32 argument_count, u32 argument_holder, u32 final_call) {
    GT_FRAME(0x50u);
    if (argument_count != 1u) {
        return 1u;
    }
    const u32 slot0 = frame.at(0x0u);
    GT_LOCAL(u32, slot4, 4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot10 = frame.at(0x10u);
    const u32 slot14 = frame.at(0x14u);
    GT_LOCAL(u32[5], slot18, 0x18u);
    GT_LOCAL(u32, slot2c, 0x2Cu);
    u32 call_argument = object_holder;
    u32 extra_argument = 1u;
    mRenderContext_holder_from(game, &slot4, call_argument);
    put(game, slot10, methods_08CCFD88);
    slot18[4] = 0u;
    slot18[0] = 0u;
    slot18[1] = 0u;
    slot18[2] = address_of(slot18[0]);
    slot18[3] = address_of(slot18[0]);
    const u32 entry = mEvent_the_class(game);
    put(game, slot0, entry);
    call_argument = slot0;
    const u32 found = find_event_tree_lower_bound(game, slot14, call_argument);
    call_argument = found;
    u32 entry_node = found;
    const bool fresh = found == address_of(slot18[0]) || word(game, slot0) < word(game, found + 0x10u);
    if (fresh) {
        put(game, slot8, word(game, slot0));
        put(game, frame.at(0xCu), 0u);
        extra_argument = slot8;
        entry_node = hint_insert_first_tree_family(game, slot14, call_argument, extra_argument);
    }
    const u32 obj = static_cast<u32>(operator_new(game, 0xCu));
    put(game, obj, methods_08CCED78);
    put(game, obj + 0x4u, 0x08BFAD84u);
    put(game, obj + 0x8u, 0u);
    put(game, entry_node + 0x14u, obj);
    call_argument = argument_holder;
    put(game, slot10, methods_08CCED68);
    Holder_copy_3(game, address_of(slot2c), call_argument);
    const u32 target_object = slot4;
    if (target_object == 0u) gt_core_null_object_check(game);
    call_address(game, final_call, {word(game, target_object + 0x14u), slot10, extra_argument, argument_holder});
    put(game, slot10, methods_08CCED68);
    gt_core_holder_destroy(game, &slot2c);
    destroy_tree_object_registry(game, slot10);
    return gt_core_holder_destroy(game, &slot4);
}

} // namespace

// 0x089AF064: see build_then_call.
GT_FUNCTION(0x089AF064u, MRenderContext_filterEvent, Word, (Game &game, u32, u32 object_holder, u32 argument_count, u32 argument_holder)) {
    return build_then_call(game, object_holder, argument_count, argument_holder, 0x0897C0E4u);
}

// 0x089AF1CC: see build_then_call (the same body as 0x089AF064, with the call 0x0897876C last).
GT_FUNCTION(0x089AF1CCu, MRenderContext_flushEvent, Word, (Game &game, u32, u32 object_holder, u32 argument_count, u32 argument_holder)) {
    return build_then_call(game, object_holder, argument_count, argument_holder, 0x0897876Cu);
}

GT_FUNCTION(0x08C3F648u, insert_word_element, Void, (Game &game, Ptr<Object_08C3F648> self, u32 position, Ptr<Object_08C3F648_2> value)) {
    insert_element(game, self, position, value, {4u, 0x3FFFFFFFu, text_08CB4AAC, 0x08C3F618u, 0x08C3F588u});
}

GT_FUNCTION(0x08C47EA4u, insert_halfword, Void, (Game &game, Ptr<Object_089AFA10_2> vector, Ptr<Object_08C47EA4_1> position, Ptr<Object_08C47EA4_2> value_pointer)) {
    vector_insert(game, vector, position, value_pointer, 2u, 0x08C46FA4u, 0x08C46F94u);
}

} // namespace gt::game
