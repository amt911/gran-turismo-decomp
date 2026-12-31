// Functions from 088E4000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088E4108u, func_088E4108, Void, (Game &game, Ptr<Object_088E4108> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x088E4114u, func_088E4114, Void, (Game &game, Ptr<Object_088E4114> self, Ptr<Object_088E4114_1> second, Ptr<Object_088E4114_2> first)) {
    self->f4 = first;
    self->inner = second;
}

GT_FUNCTION(0x088E4120u, func_088E4120, Void, (Game &game, Ptr<Object_088DE24C_2> inner)) {
    const Ptr<Object_088EB410> answer = inner->f0;
    answer->f524 = 0u;
}

GT_FUNCTION(0x088E4160u, func_088E4160, Void, (Game &game)) {
    func_08B09790(game);
}

// 0x088E4168 (self = a0, area = a1, a 0x200-byte block): the object at self->[0] is asked through its virtual 0x44 to fill sp; when
// it answers, 088EF438(self->[0]->+0xAC, 0x34, word sp, 0) and then, for the signed bytes at sp+4 .. sp+7, the parameters 0x35..0x38
// with (byte, byte >> 31) in (a2, a3). The block is cleared (08B36018(start, 0, 0x200)) and virtual 0x48(object, start, -1) gives a
// count; a positive one formats each 0x10-byte record's words 0 / +4 / +8 / +0xC into area, area + 0x100 and area + 0x200 like
// 08B37640(area + 08B35F60(area), 0x08CA0AB8, word, word). Each of the three strings is terminated in the next length call's delay
// slot and handed over as 0x2B / 0x2C / 0x2D through 088EF430. v0 = the last call's.
GT_FUNCTION(0x088E4168u, format_session_result_strings, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 area, u32 a2)) {
    GT_FRAME(0x240u);
    const Ptr<Object_088EB410> node = self->f0;
    if (call_pointer(game, node->method_table->f44, {node, frame.at(0u), a2}).v0 != 0u) {
        func_088EF438(game);
        for (u32 parameter = 0x35u, offset = 4u; parameter <= 0x38u; ++parameter, ++offset) {
            func_088EF438(game);
        }
    }
    gt_libc_memset(game, frame.at(8u), 0u, 0x200u);
    const Ptr<Object_088EB410> object = self->f0;
    const s32 count = static_cast<s32>(call_pointer(game, object->method_table->f48, {object, frame.at(8u), 0xFFFFFFFFu}).v0);
    if (count > 0) {
        const u32 second = area + 0x100u;
        const u32 third = area + 0x200u;
        u32 record = frame.at(8u);
        for (s32 index = 0; index < count; ++index, record += 0x10u) {
            const u32 length0 = gt_libc_strlen(game, area);
            gt_libc_sprintf(game, area + length0, text_08CA0AB8, word(game, record), word(game, record + 4u));
            const u32 length1 = gt_libc_strlen(game, second);
            gt_libc_sprintf(game, second + length1, text_08CA0AB8, word(game, record), word(game, record + 8u));
            const u32 length2 = gt_libc_strlen(game, third);
            gt_libc_sprintf(game, third + length2, text_08CA0AB8, word(game, record), word(game, record + 0xCu));
        }
        const u32 length0 = gt_libc_strlen(game, area);
        put8(game, area + length0 - 1u, 0u);
        const u32 length1 = gt_libc_strlen(game, second);
        put8(game, second + length1 - 1u, 0u);
        const u32 length2 = gt_libc_strlen(game, third);
        put8(game, third + length2 - 1u, 0u);
          // `addu $v0, $s4, $v0`: the 088EF430 calls below leave v0 alone
        func_088EF430(game);
        func_088EF430(game);
        func_088EF430(game);
    }
}

GT_FUNCTION(0x088E4360u, func_088E4360, Void, (Game &game, Ptr<Object_088DE24C_2> session)) {
    func_088EF438(game);
}

GT_FUNCTION(0x088E436Cu, func_088E436C, Void, (Game &game, Ptr<Object_088DE24C_2> session)) {
    func_088EF430(game);
}

// func_08B2EFF0 with other constants:
GT_FUNCTION(0x088E4378u, func_088E4378, Word, (Game &game)) {
    return func_08B0A998(game, 0x21u);
}

// func_088E43C0(pointer = mode): mode + 8 is stored at the word 0x08CE9C54; mode ends as mode + 8 and v0 = 0x08CF0000 (the lui of the address pair).
GT_FUNCTION(0x088E43C0u, func_088E43C0, Void, (Game &game, u32 mode)) {
    g_text_request_buffer = mode + 8u;
}

// 0x088E4464 (a0 = a holder): while the object at *a0 answers non-zero from its vtable slot 0x4C, 0x08B1A844 is asked; a
// non-zero answer ends the loop, otherwise 0x08B2E2B8(0x7D0) runs and the object is asked again.
GT_FUNCTION(0x088E4464u, wait_while_object_busy, Void, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    GT_FRAME(0x10u);
    for (;;) {
        const Ptr<Object_088EB410> object = holder->f0;
        if (call_virtual(game, object, 0x4Cu, {object}).v0 == 0u) {
            return;
        }
        if (query_exit_game_flag(game) != 0u) return;
        sleep_microseconds(game, 0x7D0u);
    }
}

// 0x088E44BC (a0 = pair of objects (word +0 = A, word +4 = B or 0), a1 = a record): the virtual slot 0x34 of A answers non-zero (B's, when A's is
// zero): A's word +0x530 is set to 3 when it was zero (and 1 is returned either way); otherwise a state is read from A's world (0x08B089F8(A + 0xA8),
// a byte at record + 0x81 after 0x088ED3F4), 0x08B0979C / 0x08B09A7C and 0x088ECAC8 refresh A and B, and slot 0x24 of A and of B (arguments the
// 0x08B08A94 result and 0x088D4808's) and slot 0x2C (with the byte) must all answer non-zero; then the words +0x530 of both become 1 and 0x08B089DC
// closes the world. v0 = 1 on success or the early cases, else 0.
GT_FUNCTION(0x088E44BCu, prepare_pair_for_join, Word, (Game &game, Ptr<Object_088DE24C_2> pair_value, Ptr<Object_088D46B8> record)) {
    GT_FRAME(0x20u);
    Ptr<Object_088EB410> first = pair_value->f0;
    if (call_virtual(game, first, 0x34u, {first}).v0 != 0u) {
        first = pair_value->f0;
        if (first->f530 == 0u) first->f530 = 3u;
        return 1u;
    }
    const Ptr<Object_088E43D0_helper> second = pair_value->partner;
    if (second != 0u && call_virtual(game, second, 0x34u, {second}).v0 != 0u) {
        return 1u;
    }
    const Ptr<Object_08B089DC> world = pair_value->f0->children[3u].f8;
    u32 flag = 0u;
    if (func_08B089F8(game, pointer_cast<Object_08B089F8>(world)) == 0u && record != 0u) {
        are_all_records_storable(game, pair_value->f0, record);
        flag = record->f81;
    }
    const Ptr<Object_08B09A7C> clock = func_08B0979C(game);
    clear_flag_if_active(game, clock);
    func_088ECAC8(game);
    if (pair_value->partner != 0u) func_088ECAC8(game);
    const Ptr<Object_088EB410> a_object = pair_value->f0;
    const u32 a_function = a_object->method_table->f24;
    const u32 a_state = func_08B08A94(game, world);
    const u32 a_extra = func_088D4808(game);
    if (call_address(game, a_function, {a_object, a_state, a_extra}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> b_object = pair_value->partner;
    if (b_object != 0u) {
        const u32 b_function = b_object->method_table->f24;
        const u32 b_state = func_08B08A94(game, world);
        const u32 b_extra = func_088D4808(game);
        if (call_address(game, b_function, {b_object, b_state, b_extra}).v0 == 0u) {
            return 0u;
        }
    }
    first = pair_value->f0;
    if (call_virtual(game, first, 0x2Cu, {first, flag}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> other = pair_value->partner;
    if (other != 0u && call_virtual(game, other, 0x2Cu, {other, flag}).v0 == 0u) {
        return 0u;
    }
    pair_value->f0->f530 = 1u;
    if (pair_value->partner != 0u) pair_value->partner->f530 = 1u;
    func_08B089DC(game, world);
    return 1u;
}

GT_FUNCTION(0x088E4694u, func_088E4694, Word, (Game &game, Ptr<Object_088E4694> self, u32 value, u32 second, u32 third)) {
    return send_data_to_target(game, self->target, value, second, third);
}

GT_FUNCTION(0x088E4718u, func_088E4718, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 callback, Ptr<Object_08865F04_2> context)) {
    holder->f0->f4E0 = callback;
    put(game, holder->f0 + 0x4E4u, context);
}

GT_FUNCTION(0x088E472Cu, func_088E472C, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const u32 entry = self->f0 + index * 8u;
    return pair(word(game, entry + 0x468u), word(game, entry + 0x468u + 4u));
}

GT_FUNCTION(0x088E4744u, func_088E4744, Word, (Game &game, Ptr<u32> base, u32 index)) {
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, index + *base + 0x4A8u))));
}

// 0x088E47B4 (a0 = a holder, a1 = an offset): under 0x08B344E0 / 0x08B3457C on the lock at *a0 + 0x1C8, v0 is the
// signed byte at a1 + *a0 + 0x4B0.
GT_FUNCTION(0x088E47B4u, get_locked_byte, Word, (Game &game, Ptr<Object_088DE24C_2> self, u32 offset)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0x1C8u);
    const Ptr<Object_088EB410> base = self->f0;
    const s32 value = base->locked_bytes[offset];
    gt_libc_page_heap_heap_unlock(game, base + 0x1C8u);
    return static_cast<u32>(value);
}

GT_FUNCTION(0x088E4860u, func_088E4860, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const u32 entry = self->f0 + index * 8u;
    return pair(word(game, entry + 0x488u), word(game, entry + 0x488u + 4u));
}

GT_FUNCTION(0x088E4878u, func_088E4878, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 first, u32 second, u32 mapped, u32 third)) {
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 method = table->f70;
    call_address(game, method, {object, first, second, mapped, third});
}

// Address of the halfword list, 0 when it starts with -1.
GT_FUNCTION(0x088E488Cu, func_088E488C, Word, (Game &game, Ptr<Object_088E488C> self)) {
    const Ptr<Object_088E488C_base> base = self->base;
    const s32 head = base->head;
    return head == -1 ? 0u : base + 0x458u;
}

GT_FUNCTION(0x088E48A4u, func_088E48A4, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    return self->f0->ready_flag;
}

GT_FUNCTION(0x088E48DCu, func_088E48DC, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> inner = self->f0;
    return u8_at(game, inner + 1319u);
}

GT_FUNCTION(0x088E4910u, func_088E4910, Void, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> answer = self->f0;
    answer->has_flagged_pair = 0u;
    const Ptr<Object_088EB410> inner = self->f0;
    put8(game, inner + 0x527u, 0u);
}

// 0x088E4924: same shape as 0x08829320 — 0x08B0979C() makes an object, 0x08B0980C(object) prepares it, and
// 0x08B08AC0(prepared) runs as a tail call.
GT_FUNCTION(0x088E4924u, create_join_request_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B0980C> object = func_08B0979C(game);
    const Ptr<Object_08B089DC> prepared = func_08B0980C(game, object);
    frame.close();
    return func_08B08AC0(game, prepared);
}

// 0x088E49A0 (holder = outer object): the word at +0 is the object, its vtable's slot 0x30 answers (a jalr with holder kept).
GT_FUNCTION(0x088E49A0u, forward_virtual_query, Word, (Game &game, Ptr<Object_088E49A0> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E49A0_self> self = holder->self;
    const Ptr<Object_088E49A0_vtable> vtable = self->vtable;
    return call_pointer(game, vtable->method, {self}).v0;
}

GT_FUNCTION(0x088E49C8u, func_088E49C8, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E49C8_1> a1)) {
    func_088ECB0C(game, self->f0, a1);
}

GT_FUNCTION(0x088E49D0u, func_088E49D0, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 a1)) {
    func_088ECB14(game, self->f0, a1);
}

GT_FUNCTION(0x088E49D8u, func_088E49D8, Word, (Game &game, Ptr<Object_088E49D8> member)) {
    const Ptr<Object_088ECB44> inner = member->inner;
    return u8_at(game, inner + 1300u);
}

GT_FUNCTION(0x088E49E4u, func_088E49E4, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_08861CB0_1> value)) {
    write_current_header(game, self->f0, value);
}

GT_FUNCTION(0x088E4A20u, func_088E4A20, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> inner = self->f0;
    return inner->f530 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E4A58u, func_088E4A58, Word, (Game &game, Ptr<Object_088E4A58> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_088E4A58_object> object = self->f0;
        return call_pointer(game, object->vtable->f58, {object}).v0;
    }
}

// 0x088E4A80: a virtual call (slot 0x5C) on the object self points at.
GT_FUNCTION(0x088E4A80u, forward_third_virtual_query, Word, (Game &game, Ptr<Object_088E4A80> self)) {
    GT_FRAME(0x10u);
    const u32 object = self->f0;
    return call_virtual(game, object, 0x5Cu, {object}).v0;
}

GT_FUNCTION(0x088E4B34u, func_088E4B34, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 callback, Ptr<Object_08865F04_2> context)) {
    holder->f0->f4F4 = callback;
    put(game, holder->f0 + 0x4F8u, context);
}

GT_FUNCTION(0x088E4B48u, has_entry_at_index, Word, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const Ptr<Object_088EB410> object = self->f0;
    GT_FRAME(0x10u);
    return has_table_entry(game, object, index);
}

GT_FUNCTION(0x088E4B64u, func_088E4B64, Void, (Game &)) {
}

GT_FUNCTION(0x088E4B6Cu, func_088E4B6C, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 index, Ptr<Object_088E4B6C_2> entry)) {
    const Ptr<Object_088EB410> object = holder->f0;
    const u32 method = object->method_table->f60;
    call_address(game, method, {object, index, entry});
}

// 0x088E4B80: count = self->[0x124] (through object = *self); when it is set, 0x08B79A88(a1, object->[0x120], 2 * count).
// Returns count.
GT_FUNCTION(0x088E4B80u, copy_halfword_array, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_0880D054_2> arg)) {
    const Ptr<Object_088EB410> object = self->f0;
    const u32 count = object->halfword_count;
    if (count != 0u) {
        GT_FRAME(0x10u);
        gt_libc_memcpy(game, arg, pointer_cast<u8>(object->halfword_data), count << 1);
    }
}

GT_FUNCTION(0x088E4BBCu, func_088E4BBC, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 flag)) {
    const Ptr<Object_088EB410> answer = self->f0;
    answer->ordering = static_cast<u8>(flag);
}

GT_FUNCTION(0x088E4DD4u, func_088E4DD4, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 callback, Ptr<Object_08865F04_2> context)) {
    holder->f0->f1F0 = callback;
    put(game, holder->f0 + 0x1F4u, context);
}

GT_FUNCTION(0x088E4DE8u, func_088E4DE8, Void, (Game &game, Ptr<Object_088DE24C_2> holder, u32 callback, Ptr<Object_08865F04_2> context)) {
    holder->f0->f1F8 = callback;
    put(game, holder->f0 + 0x1FCu, context);
}

// 0x088E4EC0: 0x08B0979C() makes a handle; with a handle, 0x08B099A4(handle, 3) runs as a tail call; with none
// the function returns 0x5A itself.
GT_FUNCTION(0x088E4EC0u, get_timeout_or_default, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B099A4> handle = func_08B0979C(game);
    if (handle != 0u) { frame.close();
                        return get_timeout(game, handle, 3u);  }
    return 0x5Au;
}

GT_FUNCTION(0x088E4EF8u, set_up_world_from_parameter, Word, (Game &game, Ptr<Object_088DE24C_2> pair_value, Ptr<Object_08861CB0_1> value, Ptr<Object_088D46B8> record)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B089DC> world = pair_value->f0->children[3u].f8;
    const u32 created = RaceParameter_over_entry_max(game, value);
    set_byte_if_unlocked(game, world, created);
    if (record != 0u) {
        set_second_word_if_unlocked(game, world, record->f84);
        set_second_byte_under_lock(game, world, record->f80);
        set_value_unless_skipped(game, world, 0u, record->race_key);
    }
    if (func_08B089F8(game, pointer_cast<Object_08B089F8>(world)) == 0u && record != 0u) {
        are_all_records_storable(game, pair_value->f0, record);
        const Ptr<Object_088E43D0_helper> second = pair_value->partner;
        if (second != 0u) (void)are_all_records_storable(game, second, record);
    }
    const Ptr<Object_08B09A7C> clock = func_08B0979C(game);
    clear_flag_if_active(game, clock);
    func_088ECAC8(game);
    if (pair_value->partner != 0u) (void)func_088ECAC8(game);

    const Ptr<Object_088EB410> first = pair_value->f0;
    const u32 first_slot = first->method_table->f24;
    const u32 first_state = func_08B08A94(game, world);
    const u32 first_size = func_088D4808(game);
    if (call_address(game, first_slot, {first, first_state, first_size}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> second = pair_value->partner;
    if (second != 0u) {
        const u32 second_slot = second->method_table->f24;
        const u32 second_state = func_08B08A94(game, world);
        const u32 second_size = func_088D4808(game);
        if (call_address(game, second_slot, {second, second_state, second_size}).v0 == 0u) {
            return 0u;
        }
    }
    const Ptr<u8> mode = func_08B08AC0(game, world);
    write_header_to_buffer(game, value, mode);
    const Ptr<Object_088EB410> a = pair_value->f0;
    if (call_pointer(game, a->method_table->f28, {a, 1u}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> b = pair_value->partner;
    if (b != 0u && call_pointer(game, b->method_table->f28, {b, 0u}).v0 == 0u) {
        return 0u;
    }
    pair_value->f0->f530 = 1u;
    if (pair_value->partner != 0u) pair_value->partner->f530 = 1u;
    set_byte_under_lock(game, world, 1u);
    func_08B089DC(game, world);
    return 1u;
}

GT_FUNCTION(0x088E50E8u, func_088E50E8, Word, (Game &game, Ptr<Object_088E50E8> self)) {
    return self->f0->f548;
}

// Third argument a2 == 0: clears word obj+0x124 (obj = word self) and the four halfwords of the block at obj+0x120,
// returning that block. Otherwise 0x088E511C(self, a1, a2) decides: when it is nonzero, 0x08B79A88(block, a1, a2 << 1)
// runs and obj+0x124 takes a2.
GT_FUNCTION(0x088E5148u, set_halfword_data, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<u8> source, u32 count)) {
    GT_FRAME(0x10u);
    if (count == 0u) {
        self->f0->halfword_count = 0u;
        const Ptr<Object_088EB410> object = self->f0;
        const Ptr<Object_088E5148_block> block = object->halfword_data;
        block->f6 = 0u;
        block->f0 = 0u;
        block->f2 = 0u;
        block->f4 = 0u;
        return;
    }
    if (is_match_id_confirmed_2(game, pointer_cast<u32>(self)) == 0u) return;
    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(self->f0->halfword_data), source, count << 1);
    const Ptr<Object_088EB410> object = self->f0;
    object->halfword_count = count;
}

GT_FUNCTION(0x088E51D0u, send_code_and_clear_flag, Void, (Game &game, Ptr<Object_088E49D8> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    if (is_match_id_confirmed_2(game, pointer_cast<u32>(self)) != 0u) send_code_header_to_host(game, self->inner, argument_value);
    const Ptr<Object_088ECB44> owner = self->inner;
    owner->f514 = 0u;
}

GT_FUNCTION(0x088E5218u, is_match_confirmed, Word, (Game &game, Ptr<u32> holder)) {
    GT_FRAME(0x10u);
    return is_match_id_confirmed_2(game, holder);
}

GT_FUNCTION(0x088E52CCu, store_match_confirmed_flag, Void, (Game &game, Ptr<u32> holder, Ptr<Object_088DC180> target)) {
    GT_FRAME(0x10u);
    const u32 flag = is_match_id_confirmed_2(game, holder) != 0u ? 1u : 0u;
    target->match_confirmed_flag = flag;
}

// 0x088E5750: calls the vtable slot 0x38 of *(*a0); when true and the record at **a0 has its flag set, returns 0 for the
// range test (v1 = the field at +0x548 when read), else 1.
GT_FUNCTION(0x088E5750u, check_record_match_range, Word, (Game &game, Ptr<Object_088E5750> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E5750_obj> obj = self->f0;
    const Ptr<Object_088E5750_vtable> vtable = obj->method_table;
    const u32 fn = vtable->method;
    const u32 answer = call_pointer(game, fn, {obj}).v0;
    u32 result = 1u;
    if (answer != 0u) {
        const Ptr<Object_088E5750_obj> record = self->f0;
        if (record->f523 != 0u) {
            const u32 match_id = record->match_id;
            if (match_id != 0xFFFFFFFFu && match_id == record->second_match_id) {
                result = static_cast<s32>(record->f550) >= 2 ? 0u : 1u;
            }
        }
    }
    return result;
}

// 0x088E58DC (a0 = a pair of object slots): 0x08B0979C, 0x08B09908 on its answer, then for each of the two objects (a0[0],
// a0[1]): when it exists and is not marked at +0x521 and its virtual at +8 answers non-zero, 0x088ED560(object),
// 0x088ED6F4(object, 0) and mark +0x521 = 1, +0x50C = 1. A marked object or a failing virtual goes to 0x088E57CC(self), which
// answers 0. v0 = 1 after both.
GT_FUNCTION(0x088E58DCu, activate_pending_object_pair, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B09908> answer = func_08B0979C(game);
    func_08B09908(game, answer);
    for (u32 index = 0; index != 2u; ++index) {
        const Ptr<Object_088EB410> object = self[index];
        if (object == 0u) continue;
        if (object->is_active != 0u) {
            shut_down_active_children(game, self);
            return 0u;
        }
        if (call_virtual(game, object, 8u, {object}).v0 == 0u) {
            shut_down_active_children(game, self);
            return 0u;
        }
        reset_and_configure_object(game, object);
        set_child_value(game, object, 0u);
        object->is_active = 1u;
        object->f50C = 1u;
    }
    return 1u;
}

// 0x088E5AE8 (180 B): two calls on this, an optional call into the member at +0xA4, an optional virtual call on the pointer at
// +4, then a tail call through the vtable of *this (+4); v0 = 0 when *this is null.
GT_FUNCTION(0x088E5AE8u, release_members_2, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    bool tail = false;
    Ptr<Object_088EB410> obj = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        stop_both_members(game, self);
        shut_down_active_children(game, pointer_cast<u32>(self));
        if (self->f0->children[3u].f4 != 0u) {
            sleep_microseconds(game, 0x4E20u);
            const Ptr<Object_088E5A34_child> inner = self->f0->children[3u].f4;
            if (inner != 0u) call_slot(game, inner, 0x2Cu, {inner});
            self->f0->children[3u].f4 = 0u;
        }
        const Ptr<Object_088E43D0_helper> b = self->partner;
        if (b != 0u) call_slot(game, b, 4u, {b});
        obj = self->f0;
        if (obj != 0u) {
            tail = true;
            target = obj->method_table->destroy_handler;
        }
    }
    if (tail) {
        low_word_before(game, obj->method_table);
        return call_address(game, target, {obj}).v0;
    }
    return 0u;
}

// 0x088E5DC4 (holder = a pointer to a holder, a2 = a record): 0x088E511C(*holder) answers whether the lock at holder + 0x4C8 is
// to be taken (to 1, released to 0 again) with 0 as the answer; when the answer is 0 instead and that word is 4, it stores 0
// there and answers the record's +0xC; 0 otherwise.
GT_FUNCTION(0x088E5DC4u, poll_match_id_confirmation_record, Word, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    const Ptr<Object_088EB410> self = holder->f0;
    GT_FRAME(0x10u);
    const u32 answer = is_match_id_confirmed_2(game, pointer_cast<u32>(holder));
    if (answer != 0u) {
        const Ptr<u32> lock = address_of(self->lock_state.f8);
        if (*lock == 0u) {
            *lock = 1u;
            if (*lock == 1u) *lock = 0u;
        }
        return 0u;
    }
    const Ptr<Object_088ED494> region = address_of(self->lock_state);
    if (region->f8 == 4u) {
        region->f8 = 0u;
        return region->record_buffer;
    }
    return 0u;
}

GT_FUNCTION(0x088E60B4u, process_next_queued_record, Void, (Game &game, Ptr<Object_088E60B4> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xC4u);
    if (self->f4 != 0u) gt_libc_page_heap_heap_lock(game, self->f4 + 0xC4u);
    const auto unlock = [&] {
        const Ptr<Object_088EC56C_2> other = self->f4;
        if (other != 0u) gt_libc_page_heap_heap_unlock(game, other + 0xC4u);
        gt_libc_page_heap_heap_unlock(game, self->f0 + 0xC4u);
    };
    const Ptr<Object_088ECA80_result> entry = get_current_element(game, self->f0);
    if (entry == 0u) {
        unlock();
        return;
    }
    if (entry->f8 == 0u) {
        clear_table_entry(game, self->f0, entry->f4);
        advance_current_index(game, self->f0);
        unlock();
        return;
    }
    local_0 = 0u;
    local_4 = 0u;
    u32 second = 0u;
    if (is_ring_closed(game, self->f0) == 0u) {
        const Ptr<Object_088EC56C_2> holder = self->f0;
        second = call_virtual(game, holder, 0x54u, {holder, entry, address_of(local_0), address_of(local_4)}).v0;
    }
    Ptr<Object_088EC56C_2> host = self->f0;
    if (second != 0u) {
        const u32 marker = host->current_id;
        if (marker != 0xFFFFFFFFu && marker == host->target_id) push_ring_value(game, host, marker);
        host = self->f0;
    }
    const u32 callback = host->callback;
    if (callback != 0u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), host->fC0);
        const u32 cursor = local_4;
        put(game, frame.at(0x18u), 0xFFFFFFFFu);
        put(game, frame.at(0x14u), entry->f4);
        put8(game, frame.at(0x20u), 0u);
        if (cursor == 0u || second == 0u) {
            put(game, frame.at(0x10u), entry->f0);
            put(game, frame.at(0x1Cu), 0u);
            call_pointer(game, callback, {0u, frame.at(8u), host->fBC, host});
        } else {
            put(game, frame.at(0x10u), local_0);
            put(game, frame.at(0x1Cu), cursor);
            queue_ring_request_2(game, host, second, frame.at(8u));
        }
        host = self->f0;
    }
    advance_current_index(game, host);
    unlock();
}

// Steps the state machine of the two objects at self + 0 and self + 4. With the mode (+0x50C) at 1, takes the lock at +0x508, dispatches on
// the state (+0x530) to a virtual, stores the answer as the new state (non-zero: func_088ECAC8; zero: clears +0x525) and releases the lock.
GT_FUNCTION(0x088E6250u, Class_08C89E7C_step_pair_state_machines, Word, (Game &game, Ptr<Object_088E60B4> self)) {
    GT_FRAME(0x20u);
    Ptr<Object_088EC56C_2> object = self->f0;
    for (u32 index = 0u; index < 2u; ++index) {
        if (index != 0u) object = self->f4;
        if (object == 0u) continue;
        const Ptr<u32> lock = address_of(object->pair_lock);
        if (object->f50C == 1u) {
            if (*lock == 0u) *lock = 1u;
            u32 answer = 0u;
            bool asked = false;
            switch (object->state) {
            case 1u: {
                const Ptr<Object_088E6250_table> table = object->table;
                const u32 target = table->target;
                const u32 first = index == 0u && object->f534 != 1u ? 1u : 0u;
                // v0 and v1 both hold the table at this call
                low_word_before(game, table);
                high_word_before(game, table);
                answer = call_address(game, target, {object, first}).v0;
                asked = true;
                break;
            }
            case 2u:
                answer = call_virtual(game, object, 0x94u, {object}).v0;
                asked = true;
                break;
            case 3u:
                answer = call_virtual(game, object, 0x98u, {object}).v0;
                asked = true;
                break;
            case 4u:
                answer = call_virtual(game, object, 0x9Cu, {object}).v0;
                asked = true;
                break;
            case 5u:
                answer = call_virtual(game, object, 0xA0u, {object}).v0;
                asked = true;
                break;
            case 6u: {
                asked = true;
                if (index == 0u) {
                    const Ptr<Object_088EC56C_2> second = self->f4;
                    if (second == 0u || second->state == 6u) {
                        process_next_queued_record(game, self);
                        if (process_queue_if_ready(game, object) == 0u) break;
                    }
                }
                answer = call_virtual(game, object, 0x8Cu, {object}).v0;
                break;
            }
            default: break;
            }
            object->state = answer;
            if (answer != 0u) {
                func_088ECAC8(game);
            } else if (asked) {
                object->f525 = 0u;
            }
        }
        if (*lock == 1u) *lock = 0u;
    }
    return 2u;
}

// 0x088E649C (a0 = a holder, value_word = a byte): with the lock 0x08B344E0 taken on the first object's block at +0xEC, its
// virtual at vtable +0x50 (value_word = -1) answers an object whose byte at +0xA takes the value; unlocked with 0x08B3457C.
// When the second object at +4 exists the same runs on its block, and the work continues in the tail call
// 0x08B3457C on that block. v0 = 0 on the early return (the loaded +4 word).
GT_FUNCTION(0x088E649Cu, set_record_byte_on_both, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
        const Ptr<Object_088EB410> object = self->f0;
        const Ptr<Object_088E649C_target> target = call_pointer(game, object->method_table->f50, {object, 0xFFFFFFFFu}).v0;
        if (target != 0u) target->fA = static_cast<u8>(value);
        gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
        const Ptr<Object_088E43D0_helper> second = self->partner;
        if (second == 0u) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, second + 0xECu);
        const Ptr<Object_088E43D0_helper> owner = self->partner;
        const Ptr<Object_088E649C_member> member = call_pointer(game, owner->method_table->f50, {owner, 0xFFFFFFFFu}).v0;
        if (member != 0u) member->fA = static_cast<u8>(value);
    }
    gt_libc_page_heap_heap_unlock(game, self->partner + 0xECu);
}

// set_current_record_value(self, value): when self->+0->+0x52F (signed byte) is not `value`: under the lock at self->+0 + 0xEC, the
// virtual slot 0x50 (with -1) answers the record whose byte +8 and self->+0->+0x52F are set to `value`; the unlock is the
// tail call. An unchanged value leaves the signed byte in v0.
GT_FUNCTION(0x088E698Cu, set_current_record_value, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088EB410> object = self->f0;
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s8>(object->current_record_value)));
    if (current == value) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, object + 0xECu);
    const Ptr<Object_088EB410> holder = self->f0;
    const u32 target = holder->method_table->f50;
    const Ptr<Object_088E698C_record> record = call_pointer(game, target, {holder, 0xFFFFFFFFu}).v0;
    if (record != 0u) {
        record->f8 = value;
        const Ptr<Object_088EB410> answer = self->f0;
        answer->current_record_value = value;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
}

// 0x088E6C00: calls 0x08B344E0(*a0+0xEC), then the vtable slot 0x50 of **a0 with a1; v0 = 1 when the answer has byte+4 and byte+6
// set, else 0. Finally calls 0x08B3457C(*a0+0xEC).
GT_FUNCTION(0x088E6C00u, check_vtable_answer_pair_flags, Word, (Game &game, Ptr<Object_088E6C00> self, u32 a1)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088E6C00_obj> obj = self->f0;
    const u32 fn = obj->f0->f50;
    const Ptr<Object_088E6C00_answer> answer = call_pointer(game, fn, {obj, a1}).v0;
    u32 flag = 0u;
    if (answer != 0u && answer->f4 != 0u && answer->is_marked != 0u) flag = 1u;
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return flag;
}

// 0x088E6C80: the same first half as 0x088E6C00; v0 = 1 when the answer has byte+6 set, else 0.
GT_FUNCTION(0x088E6C80u, is_record_marked, Word, (Game &game, Ptr<Object_088E6C80> self, u32 a1)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088E6C80_obj> obj = self->f0;
    const u32 fn = obj->method_table->f50;
    const Ptr<Object_088E6C80_answer> answer = call_pointer(game, fn, {obj, a1}).v0;
    u32 flag = 0u;
    if (answer != 0u && answer->is_marked != 0u) flag = 1u;
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return flag;
}

// 088E6D00: a virtual call on the object (vtable +0x50) and a count of the nonzero bytes among the first four bytes of its answer.
GT_FUNCTION(0x088E6D00u, count_set_record_bytes, Word, (Game &game, Ptr<Object_088E6D00> self, u32 a1)) {
    u32 count = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
        const Ptr<Object_088E6D00_obj> obj = self->f0;
        const Ptr<u8> answer = call_pointer(game, obj->method_table->f50, {obj, a1}).v0;
        if (answer != 0u) {
            for (u32 i = 0; i < 4u; ++i) {
                if (answer[i] != 0u) ++count;
            }
        }
        gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    }
    return count;
}

// 0x088E6D90: under the lock at (*a0)+0xEC, ask the object *a0 (virtual slot 0x50, argument a1) for a record; v0:v1 = its words +0x20/+0x24 (0 when none).
GT_FUNCTION(0x088E6D90u, get_record_double_word, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E6D90_found> found = call_virtual(game, object, 0x50u, {object, argument_value}).v0;
    u32 low = 0u;
    u32 high = 0u;
    if (found != 0u) {
        low = found->low_word;
        high = found->high_word;
    }
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return pair(low, high);
}

// func_088E70B0(link, index, owner, extra): stores the three (+4, +8, +0xC).
GT_FUNCTION(0x088E70B0u, func_088E70B0, Void, (Game &game, Ptr<Object_088E70B0> link, u32 index, Ptr<Object_08865F04_2> owner, Ptr<Object_088DB5CC_1> extra)) {
    link->extra = extra;
    link->index = index;
    link->owner = owner;
}

// Class_08CC3778_is_type_one_slot_flagged(link) -> is_type_one_slot_flagged(link->owner, link->index), or 0 without an owner.
GT_FUNCTION(0x088E70E4u, Class_08CC3778_is_type_one_slot_flagged, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = is_type_one_slot_flagged(game, owner, link->entry_index);
    }
    return result;
}

// Class_08CC3778_is_slot_flag_set(link) -> is_slot_flag_set(link->owner, link->index), or 0 without an owner.
GT_FUNCTION(0x088E711Cu, Class_08CC3778_is_slot_flag_set, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = is_slot_flag_set(game, owner, link->entry_index);
    }
    return result;
}

// Class_08CC3778_get_linked_entry_time(link): get_time_if_flagged(the slot body get_entry_data(link->owner, link->index)) when the
// link has an owner (+8).
GT_FUNCTION(0x088E71E8u, Class_08CC3778_get_linked_entry_time, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    if (owner == 0u) return 0u;
    u32 body;
    {
        GT_FRAME(0x10u);
        body = get_entry_data(game, owner, link->entry_index);
    }
    return get_time_if_flagged(game, body);
}

// Class_08CC3778_get_best_lap_time(this) -> get_best_lap_time(owner, +0x4, func_08917888(owner's +0x5C8)) for owner +0x8; 0 without.
GT_FUNCTION(0x088E7284u, Class_08CC3778_get_best_lap_time, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    u32 answer = 0u;
    const Ptr<Object_08865F04_2> owner = self->owner;
    if (owner == 0u) return 0u;
    const u32 second = self->entry_index;
    {
        GT_FRAME(0x10u);
        answer = func_08917888(game, owner->observer);
    }
    return get_best_lap_time(game, owner, second, answer);
}

GT_FUNCTION(0x088E72E0u, Class_08CC3778_get_linked_table_value, Word, (Game &game, Ptr<Object_088E70C0> self, u32 index)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    const Ptr<Object_08865F04_2> owner = self->owner;
    if (owner != 0u) {
        const Ptr<Object_088E72E0_table> table = get_entry_data(game, owner, self->entry_index);
        result = table->f144[index];
    }
    return result;
}

GT_FUNCTION(0x088E732Cu, Class_08CC3778_get_linked_entry_difference, Word, (Game &game, Ptr<Object_088E70C0> self, u32 argument_value)) {
    const Ptr<Object_08865F04_2> group = self->owner;
    if (group == 0u) return 0u;
    Ptr<Object_0888C228_1> found = 0u;
    {
        GT_FRAME(0x10u);
        found = get_entry_data(game, group, self->entry_index);
    }
    return get_entry_difference(game, found, argument_value);
}

// Class_08CC3778_is_owner_entry_ready(link) -> is_entry_ready(link->owner (+8), link->index (+4)), 0 without an owner
// (as Class_08CC3778_get_owner_indexed_value).
GT_FUNCTION(0x088E73F8u, Class_08CC3778_is_owner_entry_ready, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    u32 value = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        value = is_entry_ready(game, owner, link->entry_index);
    }
    return value;
}

// Class_08CC3778_get_indexed_object_value(link) -> the virtual +0x3C of the object at +0xC with the link's index, or 0 without it.
GT_FUNCTION(0x088E7430u, Class_08CC3778_get_indexed_object_value, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_088E7430_object> object = link->indexed_object;
    u32 value = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        value = call_pointer(game, object->method_table->f3C, {object, link->entry_index}).v0;
    }
    return value;
}

// Class_08CC3778_get_owner_indexed_value(link) -> get_race_entry_by_index(link->owner (+8), link->index (+4)), 0 without an owner.
GT_FUNCTION(0x088E74A0u, Class_08CC3778_get_owner_indexed_value, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    u32 value = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        value = get_race_entry_by_index(game, owner, link->entry_index);
    }
    return value;
}

// Class_08CC3778_get_linked_first_float(link) -> the first float of the link's slot body (get_entry_data), 0.0 without an owner.
GT_FUNCTION(0x088E74D8u, Class_08CC3778_get_linked_first_float, Float, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->owner;
    if (owner == 0u) return 0.0f;
    GT_FRAME(0x10u);
    const Ptr<float> body = get_entry_data(game, owner, link->entry_index);
    return *body;
}

// Class_08CC3778_check_slot_entry_virtual_enabled(this) -> whether entry +0x4 of the owner's (+0x8) list at +0x14C answers its virtual
// +0x58, unless get_entry_control_type(owner, +0x4) holds.
GT_FUNCTION(0x088E75A0u, Class_08CC3778_check_slot_entry_virtual_enabled, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> owner = self->owner;
    if (owner == 0u) return 0u;
    const Ptr<Object_08865F04_2> list = word(game, owner + 0x14Cu);
    if (list == 0u) return 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_088E75A0_entry> entry = get_slot_entry_2(game, list, self->entry_index, 0u);
    u32 result = 0u;
    if (entry != 0u && get_entry_control_type(game, self->owner, self->entry_index) == 0u &&
        call_pointer(game, entry->method_table->f58, {entry}).v0 != 0u)
        result = 1u;
    return result;
}

GT_FUNCTION(0x088E7624u, func_088E7624, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC37E8;
    return methods_08CC37E8;
}

GT_FUNCTION(0x088E7634u, func_088E7634, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC37E8;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x088E7644u, func_088E7644, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC37E8;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x088E7654u, Class_08CC37E8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC37E8;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088E7688u, func_088E7688, Void, (Game &)) {
}

GT_FUNCTION(0x088E7690u, func_088E7690, Void, (Game &)) {
}

GT_FUNCTION(0x088E7698u, func_088E7698, Void, (Game &)) {
}

GT_FUNCTION(0x088E76A0u, func_088E76A0, Void, (Game &)) {
}

GT_FUNCTION(0x088E76A8u, func_088E76A8, Void, (Game &)) {
}

GT_FUNCTION(0x088E76B0u, func_088E76B0, Void, (Game &)) {
}

GT_FUNCTION(0x088E76B8u, func_088E76B8, Void, (Game &)) {
}

GT_FUNCTION(0x088E76C0u, func_088E76C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC37E8;
    return methods_08CC37E8;
}

// fill_default_words with other constants:
GT_FUNCTION(0x088E76D0u, reset_words_to_defaults, Void, (Game &game, Ptr<Object_088E76D0> self)) {
    for (u32 offset = 0u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
    self->f20 = 0x481907FFu;
    self->f2C = 0x481907FFu;
    self->f28 = 0x481907FFu;
    self->f24 = 0u;
    for (u32 k = 0u; k < 20u; ++k) self->f30[k] = 0x481907FFu;
}

// fill_default_words(this): the words +0x0..+0x1C = 0, +0x20 = +0x2C = +0x28 = 0x481907FF, +0x24 = 0, and the 20 words from +0x30 =
// 0x481907FF.
GT_FUNCTION(0x088E7730u, fill_default_words, Void, (Game &game, Ptr<Object_088E7730> self)) {
    for (u32 offset = 0u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
    self->f20 = 0x481907FFu;
    self->f2C = 0x481907FFu;
    self->f28 = 0x481907FFu;
    self->f24 = 0u;
    for (u32 k = 0u; k < 20u; ++k) self->f30[k] = 0x481907FFu;
}

GT_FUNCTION(0x088E77A4u, func_088E77A4, Void, (Game &game, Ptr<Object_088E7790> self, u32 value)) {
    self->entry_index = value;
}

GT_FUNCTION(0x088E77ACu, func_088E77AC, Void, (Game &)) {
}

// Getters and tests.
GT_FUNCTION(0x088E77B4u, func_088E77B4, Word, (Game &game, Ptr<Object_088E7790> self)) {
    return (static_cast<s32>(self->countdown) > 0) ? 1u : 0u;
}

GT_FUNCTION(0x088E77C0u, func_088E77C0, Void, (Game &)) {
}

GT_FUNCTION(0x088E77C8u, func_088E77C8, Void, (Game &)) {
}

// 0x088E7A04 (a0 = an object with the world at +0, a1 = a value): get_start_pose_by_kind(sp, [world] + 0x620, value, 2)
// fills the frame; a clear byte at sp + 0x20 takes set_up_slot_at_distance(a0, value, sp), else set_up_slot_with_speed(a0, value, sp,
// sp + 0xC) with two zero floats. Then [world] + 0x14C's get_selected_slot_object(value) answer has its virtual +0x1C and
// then +0x10 called with (it, 1); v0 = the last of them.
GT_FUNCTION(0x088E7A04u, place_entry_at_start_pose, Void, (Game &game, Ptr<Object_088E7790> self, u32 argument_value)) {
    GT_FRAME(0x40u);
    get_start_pose_by_kind(game, frame.at(0u), pointer_cast<Object_088D2A74>(self->owner->race_session.channel.first_node), argument_value, 2u);
    if (u8_at(game, frame.at(0x20u)) == 0u) {
        // The asm's delay slot of `beqz` sets $a3 = sp + 0xC before both branches.
        set_up_slot_at_distance(game, self, argument_value, 0.0f, 0.0f);
    } else {
        set_up_slot_with_speed(game, self, argument_value, frame.at(0u), frame.at(0xCu), 0.0f);
    }
    const Ptr<Object_088E7A04_object> object = get_selected_slot_object(game, word(game, self->owner + 0x14Cu), argument_value);
    call_pointer(game, object->method_table->f1C, {object, 1u});
    call_pointer(game, object->method_table->f10, {object, 1u});
}

// 0x088E7BEC (a0 = this): two countdowns. The one at +0x14, when it reaches 0 (from above 0): looks up three entries in the table
// object *this (0x088DCD28 with +0x10, word +0x1C + 1 and word +0x1C), sets the first two up through their virtuals, 0x088E7A04(this, i),
// then computes two floats from 0x088DA788 / 0x088D61E0 / the first entry's virtual +0x14 (x 0.8) and passes them to 0x088E798C twice and
// 0x088D07F0, stores 0x78 at +0x18 and calls virtual +0x80 of the object at +8; with no second entry it returns at once. The
// countdown at +0x18, reaching 0 (from above 0): 0x088F8D58(*(*this + 0x14C), +0x10) .virtual(+0x1C)(.., 0), byte 1 at *(*this + 0x618), and a tail
// call of virtual +0x7C of the object at +8 with (it, word +0x10).
GT_FUNCTION(0x088E7BECu, update_entry_switch_countdowns, Void, (Game &game, Ptr<Object_088E7790> self)) {
    {
        GT_FRAME(0x30u);
        s32 first_counter = static_cast<s32>(self->countdown);
        bool run_first = false;
        if (first_counter > 0) {
            --first_counter;
            self->countdown = static_cast<u32>(first_counter);
            run_first = first_counter == 0;
        }
        if (run_first) {
            func_08917E80(game, pointer_cast<Object_08917E80>(self->owner->observer), 0u, 0u, 0u);
            const u32 entry_index = self->slot_index;
            const u32 entry_next = entry_index + 1u;
            const Ptr<Object_088E7BEC_table_first> table_first = get_entry_vehicle(game, self->owner, self->entry_index);
            const Ptr<Object_088E7BEC_second> second = get_entry_vehicle(game, self->owner, entry_next);
            const Ptr<Object_088E7BEC_third> third = get_entry_vehicle(game, self->owner, entry_index);
            if (second == 0u) {
                return;
            }
            call_pointer(game, second->method_table->f50, {second, 0u});
            call_pointer(game, second->method_table->f74, {second, 1u});
            call_pointer(game, second->method_table->f5C, {second});
            call_pointer(game, third->method_table->f50, {third, 1u});
            call_pointer(game, third->method_table->f74, {third, 0u});
            call_pointer(game, third->method_table->f60, {third});
            place_entry_at_start_pose(game, self, entry_index);
            const Ptr<Object_088E7BEC_current> current = get_slot_subobject(game, self->owner, self->entry_index);
            const float base = current->base;
            float extent = get_table_entry_as_float(game, address_of(self->owner->course_codes[0u]), entry_next);
            if (extent == 0.0f) extent = float_of(0x42480000u);
            extent = extent + base;
            float_before(game, 0.0f);
            const float measured = call_pointer(game, table_first->method_table->f14, {table_first}).f0;
            const float scaled = hot::psp_mul(measured, float_of(0x3F4CCCCDu));
            set_up_slot_at_distance(game, self, self->entry_index, base, scaled);
            set_up_slot_at_distance(game, self, entry_next, extent, scaled);
            const Ptr<Object_0888C228_1> next_entry = get_slot_subobject(game, self->owner, entry_next);
            const u32 value = current->f18;
            const u32 radius = func_088DB5C4(game, self->owner);
            set_wrapped_value_and_lap(game, next_entry, value, radius, extent);
            const Ptr<Object_0888B208> owner = self->next;
            self->f18 = 0x78u;
            call_pointer(game, owner->method_table->f80, {owner, entry_next});
        }
        s32 second_counter = static_cast<s32>(self->f18);
        if (second_counter <= 0) {
            return;
        }
        --second_counter;
        self->f18 = static_cast<u32>(second_counter);
        if (second_counter != 0) {
            return;
        }
        const Ptr<Object_08865F04_2> player = self->owner;
        const u32 index = self->entry_index;
        const Ptr<Object_088E7BEC_found> found = get_selected_slot_object(game, word(game, player + 0x14Cu), index);
        call_pointer(game, found->method_table->f1C, {found, 0u});
        put8(game, self->owner->race_session.channel.head, 1u);
    }
    const Ptr<Object_0888B208> owner = self->next;
    call_slot(game, owner, 0x7Cu, {owner, self->entry_index});
}

GT_FUNCTION(0x088E7E94u, func_088E7E94, Void, (Game &game, Ptr<Object_088E7E94> self, u32 first, u32 second)) {
    self->linked_value = second;
    self->linked_entry_id = first;
}

GT_FUNCTION(0x088E7EA0u, get_sum_if_set, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 value = self->linked_entry_id;
    if (value != 0u) return value + self->linked_value;
    return 0u;
}

GT_FUNCTION(0x088E7F14u, func_088E7F14, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    return self->mirrored_index;
}

// enter_state_three(this): when the state at +0x2C4 isn't 3, moves it to +4 and sets it to 3 (state 1
// also sets the byte at +0x19).
GT_FUNCTION(0x088E7F1Cu, enter_state_three, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 state = self->state;
    if (state == 3u) return;
    self->state = 3u;
    self->entry_type = state;
    if (state == 1u) self->f19 = static_cast<u8>(state);
}

// 0x088E7F48 (a0 = object, flag = a byte): with the word at +0x1C zero, stores the byte at +0x22 and, when the object at +0x2E4 exists, at its +1.
GT_FUNCTION(0x088E7F48u, set_mirrored_byte, Void, (Game &game, Ptr<Object_088E7F48> object, u32 flag)) {
    const auto value = static_cast<u8>(flag);
    const u32 locked = object->lock_state;
    if (locked != 0u) return;
    const Ptr<Object_088E7F48_child> child = object->child;
    object->mirrored_byte = value;
    if (child != 0u) child->mirrored_byte = value;
}

GT_FUNCTION(0x088E7F94u, func_088E7F94, Void, (Game &game, Ptr<Object_088E7E94> self, u32 first, Ptr<Object_088DB990> driver, u32 second)) {
    self->f2C = second;
    self->is_player = first;
    self->attached_vector = driver;
}

// set_attached_vector(this, const float v[3], const float *w): this->ptr2E4's floats +0x20..+0x28 = v
// and +0x2C = w[1]; nothing without ptr2E4.
GT_FUNCTION(0x088E7FA4u, set_attached_vector, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<u32> v, Ptr<Object_088E7FA4_2> object)) {
    if (self->attached_vector == 0u) return;
    for (u32 k = 0u; k < 3u; ++k)
        bits(self->attached_vector->vector[k]) = v[k];
    bits(self->attached_vector->component) = object->component_bits;
}

// a0 = self, a1 = floats out, a2 = ints out: when self+0x2E4 holds a record whose byte +3 is set, three floats (+0x20 + 4k) go to a1 and
// zeros to a2, then the record's float +0x2C goes to a2+4 and v0 = 1; otherwise six words of zero are written and v0 = 0.
GT_FUNCTION(0x088E7FECu, get_attached_vector, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<float> floats_out, Ptr<float> ints_out)) {
    float component = 0.0f;
    const Ptr<Object_088DB990> first = self->attached_vector;
    bool copy = false;
    if (first != 0u) copy = first->f3 != 0u;
    if (copy) {
        Ptr<Object_088DB990> source = first;
        for (u32 k = 0u; k < 3u; ++k) {
            if (k != 0u) source = self->attached_vector;
            component = source->vector[k];
            floats_out[k] = component;
            ints_out[k] = 0.0f;
        }
        const Ptr<Object_088DB990> record = self->attached_vector;
        component = record->component;
        ints_out[1u] = component;
    } else {
        for (u32 i = 0u; i < 12u; i += 4u) {
            put(game, floats_out + i, 0u);
            put(game, ints_out + i, 0u);
        }
    }
}

} // namespace gt::game
