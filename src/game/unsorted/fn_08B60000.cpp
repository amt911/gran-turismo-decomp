// Functions from 08B60000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// Adds 1 to each of twelve 64-bit counters when called with (1, 0xFFFF).
GT_FUNCTION(0x08B601D0u, increment_twelve_counters, Word, (Game &game, u32 kind, u32 priority)) {
    if (kind != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    const auto bump = [&game](Ptr<Object_08B601D0_address_bump> address) {
        const u32 low = address->f0 + 1u;
        const u32 carry = low == 0u ? 1u : 0u;
        const u32 high = address->f4 + carry;
        address->f0 = low;
        address->f4 = high;
        return carry;
    };
    bump(&g_08D77460);
    bump(&g_08D77458);
    bump(&g_08D77450);
    bump(&g_08D77448);
    bump(&g_08D77440);
    bump(&g_08D77438);
    bump(&g_08D77430);
    bump(&g_08D77428);
    bump(&g_08D77420);
    bump(&g_08D77418);
    const u32 carry = bump(&g_08D77410);
    bump(&g_08D77408);
    return 0x08D70000u;
}

// exchange_and_add(p*, n) -> the old *p, after *p += n under suspended interrupts.
GT_FUNCTION(0x08B60804u, exchange_and_add, Word, (Game &game, Ptr<Object_08B60804> target, u32 amount)) {
    GT_FRAME(0x10u);
    const u32 state = platform::cpu_suspend_intr(game);
    const u32 old = target->reference_count;
    target->reference_count += amount;
    platform::cpu_resume_intr(game, state);
    return old;
}

GT_FUNCTION(0x08B6085Cu, func_08B6085C, Word, (Game &game, Ptr<Object_08B60804> target, u32 amount)) {
    return exchange_and_add(game, target, amount);
}

// Returns the constant word at 0x08C95FF4 by way of the stack.
GT_FUNCTION(0x08B608CCu, get_constant_word, Word, (Game &game)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = g_money_punctuation_text;
    local_0 = value;
    return value;
}

// initialize_string_table(obj): fills the table of 47 code / data addresses of obj[8] (allocated and zeroed first when it is null: p = operator_new(0xC8), p[0] = 0x08CDB7E0, the words p[4 .. 0xC0] = 0, the byte p[0xC4] = 0, obj[8] = p). The entries (offset, value) of p are the ones in kEntries (read from the stores the asm makes, the values are the relocated addresses of the lui / addiu pairs). v0 = 0x08CB5A9C and v1 = 0x08CB5AA0 at the return.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (table == 0u) {`; `for (u32 offset = 4u; offset <= 0xC0u; offset += 4u) put(rt, table + offset, 0u);`.
GT_FUNCTION(0x08B610C0u, initialize_string_table, Word, (Game &game, Ptr<Object_08B610C0> obj)) {
    GT_FRAME(0x10u);
    static constexpr u32 kEntries[][2] = {
        {0x8, text_08CB5990},  {0xC, text_08CB5990},  {0x10, text_08CB599C}, {0x14, text_08CB599C}, {0x18, data_string_table_shared_text}, {0x1C, data_string_table_shared_text}, {0x20, text_08CB59A8},
        {0x24, text_08CB59AC}, {0x28, data_string_table_shared_text}, {0x2C, text_08CB59B0}, {0x30, text_08CB59B8}, {0x34, text_08CB59C0}, {0x38, text_08CB59C8}, {0x3C, text_08CB59D4},
        {0x40, text_08CB59E0}, {0x44, text_08CB59E8}, {0x48, text_08CB59F4}, {0x4C, text_08CB59F8}, {0x50, text_08CB59FC}, {0x54, text_08CB5A00}, {0x58, text_08CB5A04},
        {0x5C, text_08CB5A08}, {0x60, text_08CB5A0C}, {0x64, text_08CB5A10}, {0x68, text_08CB5A18}, {0x6C, text_08CB5A24}, {0x70, text_08CB5A2C}, {0x74, text_08CB5A34},
        {0x78, text_08CB5A38}, {0x7C, text_08CB5A40}, {0x80, text_08CB5A48}, {0x84, text_08CB5A50}, {0x88, text_08CB5A5C}, {0x8C, text_08CB5A64}, {0x90, text_08CB5A70},
        {0x94, text_08CB5A7C}, {0x98, text_08CB5A80}, {0x9C, text_08CB5A84}, {0xA0, text_08CB5A88}, {0xA4, text_08CB5A34}, {0xA8, text_08CB5A8C}, {0xAC, text_08CB5A90},
        {0xB0, text_08CB5A94}, {0xB4, text_08CB5A98}, {0xB8, text_08CB5A9C}, {0xBC, text_08CB5AA0}, {0xC0, text_08CB5AA4},
    };
    Ptr<Object_08C5A260> table = obj->string_table;
    if (table == 0u) {
        table = static_cast<u32>(operator_new(game, 0xC8u));
        table->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
        for (u32 offset = 4u; offset <= 0xC0u; offset += 4u) put(game, table + offset, 0u);
        obj->string_table = table;
        table->fC4 = 0u;
    }
    for (const auto &entry : kEntries) put(game, table + entry[0], entry[1]);
    return text_08CB5A9C;
}

// 0x08B613D8 (code = a code; v0 = a rodata address or 0): the code masked with 0x3D and reduced by 8 indexes the 0x35-entry jump table at 0x08C95E04
// (above it the answer is 0); its ten handlers each return one rodata address, the rest of the table pointing at the handler that returns 0.
GT_FUNCTION(0x08B613D8u, get_file_open_mode, Word, (Game &, u32 code)) {
    const u32 index = (code & 0x3Du) - 0x8u;
    if (index >= 0x35u) {
        return 0u;
    }
    const u32 results[0x35] = {
        data_08CB5AB4, 0x0u,        0x0u,        0x0u,        text_08CB5AC8, 0x0u,        0x0u,        0x0u,        data_08CB5AAC, data_08CB5AB0,
        0x0u,        0x0u,        text_08CB5AC0, text_08CB5AC4, 0x0u,        0x0u,        text_08CB5AB8, 0x0u,        0x0u,        0x0u,
        text_08CB5ACC, 0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        data_08CB5AAC, 0x0u,        0x0u,        0x0u,        text_08CB5AC0, 0x0u,        0x0u,        0x0u,        text_08CB5ABC, 0x0u,
        0x0u,        0x0u,        text_08CB5AA8,
    };
    return results[index];
}

// 0x08B61484(stream, position, remaining): feeds [position, position + remaining) to func_08B7E89C until it consumed
// everything. A -1 answer asks get_thread_record, whose word at +0 must be 4 to go on, otherwise the loop ends.
// v0 = total - the bytes still unconsumed.
GT_FUNCTION(0x08B61484u, write_all_bytes, Word, (Game &game, u32 stream, u32 position, u32 remaining)) {
    const u32 total = remaining;
    GT_FRAME(0x20u);
    for (;;) {
        const u32 consumed = func_08B7E89C(game, stream, position, remaining);
        if (consumed == 0xFFFFFFFFu) {
            if (*Ptr<u32>{get_thread_record(game)} != 4u) break;
        } else {
            remaining -= consumed;
            position += consumed;
            if (remaining == 0u) break;
        }
    }
    return total - remaining;
}

GT_FUNCTION(0x08B6151Cu, func_08B6151C, Void, (Game &game, Ptr<Object_08B6151C> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08B61528u, func_08B61528, Void, (Game &game, Ptr<Object_08B61528> self)) {
    self->is_open = 0u;
    self->handle = 0u;
}

GT_FUNCTION(0x08B61534u, func_08B61534, Word, (Game &game, Ptr<u32> object)) {
    return *object != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B61540u, open_descriptor_stream_slot, Word, (Game &game, Ptr<Object_08B61540> self, u32 name, u32 mode)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B77F84_2> handle = get_file_open_mode(game, mode);
    Ptr<Object_08B61540> result = 0u;
    if (handle != 0u && func_08B61534(game, pointer_cast<u32>(self)) == 0u) {
        const Ptr<Object_08B6197C_1> file = open_descriptor_stream(game, name, handle);
        self->file = file;
        if (file != 0u) {
            self->is_open = 1u;
            if (name == 0u) set_stream_buffer_2(game, file, 0u, 2u, 0u);
            result = self;
        }
    }
    return result;
}

GT_FUNCTION(0x08B61664u, func_08B61664, Word, (Game &game, Ptr<Object_08B61664> self)) {
    return get_file_descriptor(game, self->file);
}

GT_FUNCTION(0x08B6166Cu, func_08B6166C, Word, (Game &game, Ptr<Object_08B6166C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08B61708u, func_08B61708, Void, (Game &game, Ptr<Object_08B61528> object)) {
    close_stream_slot(game, pointer_cast<Object_08B61674>(object));
}

GT_FUNCTION(0x08B61710u, func_08B61710, Word, (Game &game, u32 slot)) {
    return close_stream_slot(game, slot);
}

GT_FUNCTION(0x08B61974u, func_08B61974, Word, (Game &game, Ptr<Object_08B61974> self)) {
    return flush_stream_2(game, self->stream);
}

GT_FUNCTION(0x08B61BC8u, func_08B61BC8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0u;
}

GT_FUNCTION(0x08B61BD0u, func_08B61BD0, Word, (Game &)) {
    return 0u;
}

// 0x08B61E98 (a0 = a size): an allocation of size + 0x50 bytes (0x08B35DA0); when it fails the interrupts are suspended (platform::cpu_suspend_intr, the state
// kept at 0x08D6E198) and, for sizes up to 0x200 + 0x50, the first clear bit of the pool mask at 0x08D6E194 gives a 0x200-byte pool block at
// 0x08D6E1A0 + 512 * bit (the bit is set); the interrupts are restored (platform::cpu_resume_intr) and without a block 0x08B6459C runs. A block is counted
// (the word +4 of 0x08B62100()), cleared (0x08B36018(block, 0, 0x50)) and block + 0x50 is returned.
GT_FUNCTION(0x08B61E98u, allocate_exception, Word, (Game &game, u32 size)) {
    GT_FRAME(0x10u);
    const u32 total = size + 0x50u;
    Ptr<Object_08B61E98_block> block = static_cast<u32>(gt_libc_malloc(game, total));
    if (block == 0u) {
        const u32 state = platform::cpu_suspend_intr(game);
        g_pool_interrupt_state = state;
        if (total < 0x201u) {
            const u32 mask = g_pool_used_mask->used_mask;
            u32 remaining = mask;
            u32 bit = 0u;
            while ((remaining & 1u) != 0u) {
                ++bit;
                if (bit == 0x20u) break;
                remaining >>= 1;
            }
            if (bit != 0x20u) {
                g_pool_used_mask->used_mask = mask | (1u << bit);
                block = data_exception_pool + (bit << 9);
            }
        }
        platform::cpu_resume_intr(game, state);
        if (block == 0u) {
            return static_cast<u32>(func_08B6459C(game));
        }
    }
    const Ptr<Object_08B61E98_counters> counters = get_exception_globals(game);
    counters->f4 += 1u;
    gt_libc_memset(game, address_of(block->f0), 0u, 0x50u);
    return block + 0x50u;
}

GT_FUNCTION(0x08B61FC0u, operator_delete_array, Void, (Game &game, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08B6202Cu, func_08B6202C, Void, (Game &game)) {
    g_library_state = 0u;
}

GT_FUNCTION(0x08B62178u, get_buffer_if_flag_clear, Word, (Game &game)) {
    const u32 value = g_library_state;
    return value == 0u ? data_exception_globals.address : 0u;
}

// 0x08B62198 (a0 = a block pointer): get_exception_globals(a0) answers the list, and the block is a0 - 0x30. Its magic word
// at +0x30 is 0x432B2B00 with 0x474E5543 at +0x34 for a counted block: its count at +0x14 steps away from zero
// (count + 1, or 1 - count when negative), the list's word at +4 drops by one, and unless the block is already the
// list's head it is linked in (+0x10 = the old head, the head becomes the block). v0 = the block's word at +0x28.
// A block that is not the head and whose list is null links itself in and answers 0; anything else calls
// func_08B6459C.
GT_FUNCTION(0x08B62198u, begin_catch, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B62198_list> list = get_exception_globals(game);
    const Ptr<Object_08B62198_block> block = argument_value - 0x30u;
    const Ptr<Object_08B62198_block> head = list->head;
    if (block->magic_0 == 0x432B2B00u && block->magic_1 == 0x474E5543u) {
        const s32 count = signed_of(block->count);
        block->count = count < 0 ? 1u - static_cast<u32>(count) : static_cast<u32>(count) + 1u;
        list->count -= 1u;
        if (head != block) {
            block->f10 = head;
            list->head = block;
        }
        return block->f28;
    }
    if (head == 0u) {
        list->head = block;
        return 0u;
    }
    return static_cast<u32>(func_08B6459C(game));
}

GT_FUNCTION(0x08B62260u, end_catch, Void, (Game &game)) {
    constexpr u32 kClassLow = 0x432B2B00u;
    constexpr u32 kClassHigh = 0x474E5543u;
    Ptr<Object_08B733F0> exception = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B62178_result> top = get_buffer_if_flag_clear(game);
        const Ptr<Object_08B62260_header> header = top->f0;
        if (header == 0u) return;

        if (word(game, header + 0x30u) != kClassLow || word(game, header + 0x34u) != kClassHigh) {
            // Another language's exception: it cannot be stacked, so the stack is empty now.
            top->f0 = 0u;
        } else {
            const s32 handlers = static_cast<s32>(header->handler_count);
            if (handlers < 0) {
                // It was rethrown: count towards zero, and only leave the stack; the new throw owns the object.
                const s32 left = handlers + 1;
                header->handler_count = static_cast<u32>(left);
                if (left == 0) {
                    const Ptr<Object_08B62260_header> next = header->f10;
                    top->f0 = next;
                }
                return;
            }
            const s32 left = handlers - 1;
            if (left < 0) {
                (void)func_08B6459C(game);
                return;
            }
            if (left > 0) {
                header->handler_count = static_cast<u32>(left);
                return;
            }
            top->f0 = header->f10;
        }
        exception = address_of(header->exception);
    }
    run_exception_cleanup(game, exception);
}

GT_FUNCTION(0x08B62318u, has_uncaught_exception, Word, (Game &game)) {
    Ptr<Object_08B62318_answer> answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = get_exception_globals(game);
    }
    return answer->uncaught_exception_count != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B6233Cu, func_08B6233C, Word, (Game &game, u32 self)) {
    return word(game, self + 0xFFFFFFF8u);
}

// func_08AD9738 with other constants:
GT_FUNCTION(0x08B623ECu, func_08B623EC, Word, (Game &game, u32 value)) {
    const u32 result = g_new_handler;
    g_new_handler = value;
    return result;
}

GT_FUNCTION(0x08B623FCu, func_08B623FC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBE58;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B6240Cu, BadAlloc_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBE58;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B6241Cu, BadAlloc_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBE58;
    {
        GT_FRAME(0x10u);
        func_08B640F4(game, self);
    }
    operator_delete(game, self);
}

// 0x08B62450 (a0 = index, a1 = a record whose block starts at a1 - 0x30): index >= 2 hands the record's +0xC word to
// 0x08B64564 (which reports and does not return); otherwise the handler at +4 gets a1 + 0x20, and that same pointer is
// the tail call's a0.
GT_FUNCTION(0x08B62450u, clean_up_thrown_exception, Void, (Game &game, u32 index, u32 base)) {
    const u32 self = base + 0x20u;
    GT_FRAME(0x10u);
    if (index >= 2u) {
        end_program_after(game, word(game, base - 0x30u + 0xCu));
        return;
    }
    const u32 handler = word(game, base - 0x30u + 4u);
    if (handler != 0u) call_pointer(game, handler, {self});
    frame.close();
    free_pooled_block(game, self);
}

// 0x08B6258C: stores the vtable 0x08CDBF58 at *this; v0 = it.
GT_FUNCTION(0x08B6258Cu, func_08B6258C, Word, (Game &game, Ptr<Object_08B6258C> self)) {
    self->method_table = methods_08CDBF58;
    return methods_08CDBF58;
}

GT_FUNCTION(0x08B6259Cu, func_08B6259C, Word, (Game &game, Ptr<Object_08B6259C> self)) {
    self->method_table = methods_08CDBFA8;
    return func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
}

GT_FUNCTION(0x08B625ACu, TypeInfo_destroy, Word, (Game &game, Ptr<Object_08B6258C> self)) {
    self->method_table = methods_08CDBF58;
    return methods_08CDBF58;
}

GT_FUNCTION(0x08B625BCu, TypeInfo_destroy_and_free, Void, (Game &game, Ptr<Object_08B6258C> self)) {
    self->method_table = methods_08CDBF58;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B625CCu, func_08B625CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF78;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B625DCu, BadCast_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF78;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B625ECu, BadCast_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF78;
    {
        GT_FRAME(0x10u);
        func_08B640F4(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B62620u, func_08B62620, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF90;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B62630u, BadTypeid_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF90;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B62640u, BadTypeid_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBF90;
    {
        GT_FRAME(0x10u);
        func_08B640F4(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B62674u, TypeInfo_is_pointer_p, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6267Cu, TypeInfo_is_function_p, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B62684u, TypeInfo_do_upcast, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6268Cu, ClassTypeInfo_destroy, Word, (Game &game, Ptr<Object_08B6259C> self)) {
    self->method_table = methods_08CDBFA8;
    return func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
}

GT_FUNCTION(0x08B6269Cu, ClassTypeInfo_destroy_and_free, Void, (Game &game, Ptr<Object_08B6259C> self)) {
    self->method_table = methods_08CDBFA8;
    {
        GT_FRAME(0x10u);
        func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B626D0u, func_08B626D0, Word, (Game &game, Ptr<Object_08B626D0> self)) {
    self->method_table = methods_08CDBFD8;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B626E0u, SiClassTypeInfo_destroy, Word, (Game &game, Ptr<Object_08B626D0> self)) {
    self->method_table = methods_08CDBFD8;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B626F0u, SiClassTypeInfo_destroy_and_free, Void, (Game &game, Ptr<Object_08B626D0> self)) {
    self->method_table = methods_08CDBFD8;
    {
        GT_FRAME(0x10u);
        func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B62724u, func_08B62724, Word, (Game &game, Ptr<Object_08B62724> self)) {
    self->method_table = methods_08CDC008;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B62734u, VmiClassTypeInfo_destroy, Word, (Game &game, Ptr<Object_08B62724> self)) {
    self->method_table = methods_08CDC008;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B62744u, VmiClassTypeInfo_destroy_and_free, Void, (Game &game, Ptr<Object_08B62724> self)) {
    self->method_table = methods_08CDC008;
    {
        GT_FRAME(0x10u);
        func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
    }
    operator_delete(game, self);
}

// Whether the words at +4 of both objects are equal.
GT_FUNCTION(0x08B6278Cu, TypeInfo_do_catch, Word, (Game &game, Ptr<Object_08B6258C> self, Ptr<Object_08B6278C_1> object)) {
    const u32 left = self->f4;
    const u32 right = object->f4;
    return left == right ? 1u : 0u;
}

// 0x08B627A0: compares the words at +4 of a0 and a1 — equal returns 1; different returns 0 unless a3 is below 4, in
// which case a1's vtable entry at +0x14 is called (a0 = a1, a1 = the original a0) and its result returned.
GT_FUNCTION(0x08B627A0u, ClassTypeInfo_do_catch, Word, (Game &game, Ptr<Object_08B627A0> left, Ptr<Object_08B627A0_1> right, u32 a2, u32 a3)) {
    GT_FRAME(0x10u);
    const bool small = a3 < 4u;
    if (left->key == right->key) {
        return 1u;
    }
    if (!small) {
        low_word_before(game, 0u); return 0u;
    }
    return call_pointer(game, right->vtable->f14, {right, left, a2}).v0;
}

// 0x08B63574 (lead = a format byte, object = the object): 0x20 / 0x30 / 0x40 hand object to a reader; 0xFF, 0x00, 0x10 and 0x50
// answer 0. For 0x60 / 0x70 the format is reported once, and only if the report's answer differs is it reported again
// and the 0x40 reader tail-called (the comparison is against that answer, not the 0x10 the call overwrote).
GT_FUNCTION(0x08B63574u, get_encoded_value_base, Word, (Game &game, u32 lead, Ptr<Object_08B63574_1> object)) {
    const u32 type = lead & 0xFFu;
    if (type == 0xFFu) {
        return 0u;
    }
    GT_FRAME(0x10u);
    const u32 kind = type & 0x70u;
    switch (kind) {
    case 0x20u: frame.close();
                return func_08B726EC(game, object);
    case 0x30u: frame.close();
                return func_08B726F4(game, object);
    case 0x40u: frame.close();
                return func_08B726FC(game, object);
    case 0x00u:
    case 0x10u:
    case 0x50u: return 0u;
    default: break;
    }
    const u32 reported = static_cast<u32>(func_08B77B04(game));
    if (kind == reported) {
        return 0u;
    }
    func_08B77B04(game);
    frame.close();
    return func_08B726FC(game, object);
}

GT_FUNCTION(0x08B63648u, read_signed_varint, Word, (Game &game, u32 source, Ptr<Object_08B63648_1> object)) {
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = *Ptr<u8>{source};
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    const u32 result = source;
    object->f0 = value;
    return result;
}

// 0x08B637DC (a0 = a text, a1 = the source bytes, a2 = the output record): writes the record's pointer (+0) from a0 through
// 0x08B726FC, reads the first byte of the source through 0x08B63574 and 0x08B636A0 (unless it is 0xFF), then stores the
// bytes at +0x14 and +0x15 and the pointers at +0xC and +0x10 through 0x08B63614 (the length goes to its out slot).
GT_FUNCTION(0x08B637DCu, parse_exception_table_header, Word, (Game &game, Ptr<Object_08B63574_1> text, Ptr<Object_08B637DC_1> src, Ptr<Object_08B637DC_2> dest)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08B636A0_result> src_next = address_of(src->f1);
    u32 first = 0u;
    if (text != 0u) first = func_08B726FC(game, text);
    dest->f0 = first;
    const u32 lead = static_cast<u32>(src->lead_byte);
    Ptr<Object_08B636A0_result> pos = src_next;
    if (lead != 0xFFu) {
        const u32 mid = get_encoded_value_base(game, lead, text);
        pos = read_encoded_value(game, lead, mid, address_of(src_next->f0), dest + 4u);
    } else {
        dest->f4 = first;
    }
    const u32 nb = static_cast<u32>(pos->f0);
    const Ptr<Object_08B637DC_cursor> pos1 = pos + 1u;
    dest->count = nb;
    Ptr<Object_08B637DC_cursor> cursor = pos1;
    if (nb == 0xFFu) {
        dest->fC = 0u;
    } else {
        const Ptr<Object_08B637DC_cursor> end = read_unsigned_varint(game, address_of(pos1->f0), address_of(local_0));
        cursor = end;
        dest->fC = end + local_0;
    }
    dest->f15 = static_cast<u32>(cursor->f0);
    const u32 last = read_unsigned_varint(game, address_of(cursor->f1), address_of(local_0));
    dest->end = last + local_0;
    return last;
}

// 0x08B63924 (a0 = object with a word at +8, a length at +0xC and a kind byte at +0x14, a1 = a count): the kind (0xFF
// means no scaling) selects the scale of the count (kind & 7: 0 and 3 by 4, 2 by 2, 4 by 8; 1 and 5..7 report through
// 0x08B77B04, which the original loops on — this returns after the call) and 0x08B636A0(kind, word +8, word +0xC - scale,
// sp) fills the frame word that answers.
GT_FUNCTION(0x08B63924u, read_type_table_entry, Word, (Game &game, Ptr<Object_08B63924> self, u32 count)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 kind = self->kind;
    u32 scale = 0u;
    if (kind != 0xFFu) {
        switch (kind & 7u) {
        case 0u:
        case 3u: scale = count << 2; break;
        case 2u: scale = count << 1; break;
        case 4u: scale = count << 3; break;
        default:
            return static_cast<u32>(func_08B77B04(game));
              // the original loops on the report; it never returns
        }
    }
    read_encoded_value(game, kind, self->value_start, self->value_end - scale, address_of(local_0));
    return local_0;
}

// 0x08B63A70(self, key, value, bias) → 1 when a record matched, 0 when the walk ran out: read_unsigned_varint decodes the
// handle at self->+0xC - bias - 1 into frame+0, read_type_table_entry(class, handle) makes the object, can_catch_thrown_object(object,
// key, &value) tests it, and the decode restarts from the answer until one fails.
GT_FUNCTION(0x08B63A70u, is_allowed_by_exception_spec, Word, (Game &game, Ptr<Object_08B63924> self, u32 key, u32 value, u32 bias)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08B639D8_2, local_10, 0x10u);
    local_10.f0 = value;
    Ptr<u8> current = self->value_end - bias - 1u;
    for (;;) {
        current = read_unsigned_varint(game, current, address_of(local_0));
        const u32 handle = local_0;
        if (handle == 0u) {
            return 0u;
        }
        const u32 object = read_type_table_entry(game, self, handle);
        if (can_catch_thrown_object(game, object, key, &local_10) != 0u) {
            return 1u;
        }
    }
}

} // namespace gt::game
