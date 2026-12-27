// Functions from 088E4000 on, in address order.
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
    self->f0 = second;
}

GT_FUNCTION(0x088E4120u, func_088E4120, Void, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    Ptr<Object_088EB410> answer = 0u;
    answer = a0->f0;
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
GT_FUNCTION(0x088E4168u, func_088E4168, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E4168_1> area, u32 a2)) {
    Frame frame(game, 0x240u);
    const Ptr<Object_088EB410> node = self->f0;
    if (call_pointer(game, node->f0->f44, {node, frame.at(0u), a2}).v0 != 0u) {
        func_088EF438(game);
        for (u32 parameter = 0x35u, offset = 4u; parameter <= 0x38u; ++parameter, ++offset) {
            func_088EF438(game);
        }
    }
    gt_libc_memset(game, frame.at(8u), 0u, 0x200u);
    const Ptr<Object_088EB410> object = self->f0;
    const s32 count = static_cast<s32>(call_pointer(game, object->f0->f48, {object, frame.at(8u), 0xFFFFFFFFu}).v0);
    if (count > 0) {
        const Ptr<u8> second = address_of(area->f100);
        const Ptr<u8> third = address_of(area->f200);
        u32 record = frame.at(8u);
        for (s32 index = 0; index < count; ++index, record += 0x10u) {
            const u32 length0 = gt_libc_strlen(game, address_of(area->f0));
            gt_libc_sprintf(game, area + length0, 0x08CA0AB8u, word(game, record), word(game, record + 4u));
            const u32 length1 = gt_libc_strlen(game, second);
            gt_libc_sprintf(game, second + length1, 0x08CA0AB8u, word(game, record), word(game, record + 8u));
            const u32 length2 = gt_libc_strlen(game, third);
            gt_libc_sprintf(game, third + length2, 0x08CA0AB8u, word(game, record), word(game, record + 0xCu));
        }
        const u32 length0 = gt_libc_strlen(game, address_of(area->f0));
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

GT_FUNCTION(0x088E4360u, func_088E4360, Void, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    func_088EF438(game);
}

GT_FUNCTION(0x088E436Cu, func_088E436C, Void, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    func_088EF430(game);
}

// func_08B2EFF0 with other constants:
GT_FUNCTION(0x088E4378u, func_088E4378, Word, (Game &game)) {
    return func_08B0A998(game, 0x21u);
}

// func_088E43C0(pointer = a0): a0 + 8 is stored at the word 0x08CE9C54; a0 ends as a0 + 8 and v0 = 0x08CF0000 (the lui of the address pair).
GT_FUNCTION(0x088E43C0u, func_088E43C0, Void, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (8u);
    put(game, 0x08CE9C54u, next_a0);
}

// 0x088E4464 (a0 = a holder): while the object at *a0 answers non-zero from its vtable slot 0x4C, 0x08B1A844 is asked; a
// non-zero answer ends the loop, otherwise 0x08B2E2B8(0x7D0) runs and the object is asked again.
GT_FUNCTION(0x088E4464u, func_088E4464, Void, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    Frame frame(game, 0x10u);
    for (;;) {
        const Ptr<Object_088EB410> object = holder->f0;
        if (call_virtual(game, object, 0x4Cu, {object}).v0 == 0u) {
            return;
        }
        if (func_08B1A844(game) != 0u) return;
        func_08B2E2B8(game, 0x7D0u);
    }
}

// 0x088E44BC (a0 = pair of objects (word +0 = A, word +4 = B or 0), a1 = a record): the virtual slot 0x34 of A answers non-zero (B's, when A's is
// zero): A's word +0x530 is set to 3 when it was zero (and 1 is returned either way); otherwise a state is read from A's world (0x08B089F8(A + 0xA8),
// a byte at record + 0x81 after 0x088ED3F4), 0x08B0979C / 0x08B09A7C and 0x088ECAC8 refresh A and B, and slot 0x24 of A and of B (arguments the
// 0x08B08A94 result and 0x088D4808's) and slot 0x2C (with the byte) must all answer non-zero; then the words +0x530 of both become 1 and 0x08B089DC
// closes the world. v0 = 1 on success or the early cases, else 0.
GT_FUNCTION(0x088E44BCu, func_088E44BC, Word, (Game &game, Ptr<Object_088DE24C_2> pair_value, Ptr<Object_088D46B8> record)) {
    Frame frame(game, 0x20u);
    Ptr<Object_088EB410> first = pair_value->f0;
    if (call_virtual(game, first, 0x34u, {first}).v0 != 0u) {
        first = pair_value->f0;
        if (first->f530 == 0u) first->f530 = 3u;
        return 1u;
    }
    const Ptr<Object_088E43D0_helper> second = pair_value->f4;
    if (second != 0u && call_virtual(game, second, 0x34u, {second}).v0 != 0u) {
        return 1u;
    }
    const Ptr<Object_08B089DC> world = pair_value->f0->f28[3u].f8;
    u32 flag = 0u;
    if (func_08B089F8(game, pointer_cast<Object_08B089F8>(world)) == 0u && record != 0u) {
        func_088ED3F4(game, pair_value->f0, record);
        flag = record->f81;
    }
    const Ptr<Object_08B09A7C> clock = func_08B0979C(game);
    func_08B09A7C(game, clock);
    func_088ECAC8(game);
    if (pair_value->f4 != 0u) func_088ECAC8(game);
    const Ptr<Object_088EB410> a_object = pair_value->f0;
    const u32 a_function = a_object->f0->f24;
    const u32 a_state = func_08B08A94(game, world);
    const u32 a_extra = func_088D4808(game);
    if (call_address(game, a_function, {a_object, a_state, a_extra}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> b_object = pair_value->f4;
    if (b_object != 0u) {
        const u32 b_function = b_object->f0->f24;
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
    const Ptr<Object_088E43D0_helper> other = pair_value->f4;
    if (other != 0u && call_virtual(game, other, 0x2Cu, {other, flag}).v0 == 0u) {
        return 0u;
    }
    pair_value->f0->f530 = 1u;
    if (pair_value->f4 != 0u) pair_value->f4->f530 = 1u;
    func_08B089DC(game, world);
    return 1u;
}

GT_FUNCTION(0x088E4694u, func_088E4694, Word, (Game &game, Ptr<Object_088E4694> self, u32 a1, u32 a2, u32 a3)) {
    return func_088ECE04(game, self->f0, a1, a2, a3);
}

GT_FUNCTION(0x088E4718u, func_088E4718, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1, Ptr<Object_08865F04_2> a2)) {
    Ptr<Object_088EB410> answer = 0u;
    Ptr<Object_088EB410> kept_v1 = 0u;
    answer = a0->f0;
    answer->f4E0 = a1;
    kept_v1 = a0->f0;
    put(game, kept_v1 + 0x4E4u, a2);
}

GT_FUNCTION(0x088E472Cu, func_088E472C, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1)) {
    const u32 entry = a0->f0 + a1 * 8u;
    return pair(word(game, entry + 0x468u), word(game, entry + 0x468u + 4u));
}

GT_FUNCTION(0x088E4744u, func_088E4744, Word, (Game &game, Ptr<u32> a0, u32 a1)) {
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, a1 + *a0 + 0x4A8u))));
}

// 0x088E47B4 (a0 = a holder, a1 = an offset): under 0x08B344E0 / 0x08B3457C on the lock at *a0 + 0x1C8, v0 is the
// signed byte at a1 + *a0 + 0x4B0.
GT_FUNCTION(0x088E47B4u, func_088E47B4, Word, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088921E0_3> offset)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0x1C8u);
    const Ptr<Object_088EB410> base = self->f0;
    const s32 value = s8_at(game, offset + base + 0x4B0u);
    gt_libc_page_heap_heap_unlock(game, base + 0x1C8u);
    return static_cast<u32>(value);
}

GT_FUNCTION(0x088E4860u, func_088E4860, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> a0, Ptr<Object_088921E0_3> a1)) {
    const u32 entry = a0->f0 + a1 * 8u;
    return pair(word(game, entry + 0x488u), word(game, entry + 0x488u + 4u));
}

GT_FUNCTION(0x088E4878u, func_088E4878, Void, (Game &game, Ptr<Object_088DE24C_2> a0, Ptr<Object_088921E0_3> a1, u32 a2, u32 a3, u32 a4)) {
    Ptr<Object_088E444C_table> answer = 0u;
    u32 kept_r25 = 0u;
    const Ptr<Object_088EB410> object = a0->f0;
    answer = object->f0;
    kept_r25 = answer->f70;
    call_address(game, kept_r25, {object, a1, a2, a3, a4});
}

// Address of the halfword list, 0 when it starts with -1.
GT_FUNCTION(0x088E488Cu, func_088E488C, Word, (Game &game, Ptr<Object_088E488C> a0)) {
    const Ptr<Object_088E488C_base> base = a0->f0;
    const s32 head = base->f458;
    return head == -1 ? 0u : base + 0x458u;
}

GT_FUNCTION(0x088E48A4u, func_088E48A4, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    return self->f0->f200;
}

GT_FUNCTION(0x088E48DCu, func_088E48DC, Word, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    Ptr<Object_088EB410> kept_v1 = 0u;
    kept_v1 = a0->f0;
    return u8_at(game, kept_v1 + 1319u);
}

GT_FUNCTION(0x088E4910u, func_088E4910, Void, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    Ptr<Object_088EB410> answer = 0u;
    Ptr<Object_088EB410> kept_v1 = 0u;
    answer = a0->f0;
    answer->f52C = 0u;
    kept_v1 = a0->f0;
    put8(game, kept_v1 + 0x527u, 0u);
}

// 0x088E4924: same shape as 0x08829320 — 0x08B0979C() makes an object, 0x08B0980C(object) prepares it, and
// 0x08B08AC0(prepared) runs as a tail call.
GT_FUNCTION(0x088E4924u, func_088E4924, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B0980C> object = func_08B0979C(game);
    const Ptr<Object_08B089DC> prepared = func_08B0980C(game, object);
    frame.close();
    return func_08B08AC0(game, prepared);
}

// 0x088E49A0 (a0 = outer object): the word at +0 is the object, its vtable's slot 0x30 answers (a jalr with a0 kept).
GT_FUNCTION(0x088E49A0u, func_088E49A0, Word, (Game &game, Ptr<Object_088E49A0> a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_088E49A0_self> self = a0->f0;
    const Ptr<Object_088E49A0_vtable> vtable = self->f0;
    return call_pointer(game, vtable->f30, {self}).v0;
}

GT_FUNCTION(0x088E49C8u, func_088E49C8, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E49C8_1> a1)) {
    func_088ECB0C(game, self->f0, a1);
}

GT_FUNCTION(0x088E49D0u, func_088E49D0, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 a1)) {
    func_088ECB14(game, self->f0, a1);
}

GT_FUNCTION(0x088E49D8u, func_088E49D8, Word, (Game &game, Ptr<Object_088E49D8> a0)) {
    Ptr<Object_088ECB44> kept_v1 = 0u;
    kept_v1 = a0->f0;
    return u8_at(game, kept_v1 + 1300u);
}

GT_FUNCTION(0x088E49E4u, func_088E49E4, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_08861CB0_1> a1)) {
    func_088ECAD0(game, self->f0, a1);
}

GT_FUNCTION(0x088E4A20u, func_088E4A20, Word, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    const Ptr<Object_088EB410> inner = a0->f0;
    return inner->f530 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E4A58u, func_088E4A58, Word, (Game &game, Ptr<Object_088E4A58> a0)) {
    Frame frame(game, 0x10u);
    {
        Ptr<Object_088E4A58_object> object = a0->f0;
        return call_pointer(game, object->f0->f58, {object}).v0;
    }
}

// 0x088E4A80: a virtual call (slot 0x5C) on the object a0 points at.
GT_FUNCTION(0x088E4A80u, func_088E4A80, Word, (Game &game, Ptr<Object_088E4A80> a0)) {
    Frame frame(game, 0x10u);
    const u32 object = a0->f0;
    return call_virtual(game, object, 0x5Cu, {object}).v0;
}

GT_FUNCTION(0x088E4B34u, func_088E4B34, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1, Ptr<Object_08865F04_2> a2)) {
    Ptr<Object_088EB410> answer = 0u;
    Ptr<Object_088EB410> kept_v1 = 0u;
    answer = a0->f0;
    answer->f4F4 = a1;
    kept_v1 = a0->f0;
    put(game, kept_v1 + 0x4F8u, a2);
}

GT_FUNCTION(0x088E4B48u, func_088E4B48, Word, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1)) {
    const Ptr<Object_088EB410> object = a0->f0;
    Frame frame(game, 0x10u);
    return func_088ECB1C(game, object, a1);
}

GT_FUNCTION(0x088E4B64u, func_088E4B64, Void, (Game &)) {
}

GT_FUNCTION(0x088E4B6Cu, func_088E4B6C, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1, Ptr<Object_088E4B6C_2> a2)) {
    Ptr<Object_088E444C_table> answer = 0u;
    u32 kept_r25 = 0u;
    const Ptr<Object_088EB410> object = a0->f0;
    answer = object->f0;
    kept_r25 = answer->f60;
    call_address(game, kept_r25, {object, a1, a2});
}

// 0x088E4B80: count = self->[0x124] (through object = *self); when it is set, 0x08B79A88(a1, object->[0x120], 2 * count).
// Returns count.
GT_FUNCTION(0x088E4B80u, func_088E4B80, Void, (Game &game, Ptr<Object_088DE24C_2> a0, Ptr<Object_0880D054_2> arg)) {
    const Ptr<Object_088EB410> object = a0->f0;
    const u32 count = object->f124;
    if (count != 0u) {
        Frame frame(game, 0x10u);
        gt_libc_memcpy(game, arg, pointer_cast<u8>(object->f120), count << 1);
    }
}

GT_FUNCTION(0x088E4BBCu, func_088E4BBC, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1)) {
    Ptr<Object_088EB410> answer = 0u;
    answer = a0->f0;
    answer->f52A = static_cast<u8>(a1);
}

GT_FUNCTION(0x088E4DD4u, func_088E4DD4, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1, Ptr<Object_08865F04_2> a2)) {
    Ptr<Object_088EB410> answer = 0u;
    Ptr<Object_088EB410> kept_v1 = 0u;
    answer = a0->f0;
    answer->f1F0 = a1;
    kept_v1 = a0->f0;
    put(game, kept_v1 + 0x1F4u, a2);
}

GT_FUNCTION(0x088E4DE8u, func_088E4DE8, Void, (Game &game, Ptr<Object_088DE24C_2> a0, u32 a1, Ptr<Object_08865F04_2> a2)) {
    Ptr<Object_088EB410> answer = 0u;
    Ptr<Object_088EB410> kept_v1 = 0u;
    answer = a0->f0;
    answer->f1F8 = a1;
    kept_v1 = a0->f0;
    put(game, kept_v1 + 0x1FCu, a2);
}

// 0x088E4EC0: 0x08B0979C() makes a handle; with a handle, 0x08B099A4(handle, 3) runs as a tail call; with none
// the function returns 0x5A itself.
GT_FUNCTION(0x088E4EC0u, func_088E4EC0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B099A4> handle = func_08B0979C(game);
    if (handle != 0u) { frame.close();
                        return func_08B099A4(game, handle, 3u);  }
    return 0x5Au;
}

GT_FUNCTION(0x088E4EF8u, func_088E4EF8, Word, (Game &game, Ptr<Object_088DE24C_2> pair_value, Ptr<Object_08861CB0_1> value, Ptr<Object_088D46B8> record)) {
    const Frame original_frame(game, 0x20u);
    const Ptr<Object_08B089DC> world = pair_value->f0->f28[3u].f8;
    const u32 created = RaceParameter_over_entry_max(game, value);
    func_08B08DEC(game, world, created);
    if (record != 0u) {
        func_08B08F1C(game, world, record->f84);
        func_08B08EB4(game, world, record->f80);
        func_08B090A8(game, world, 0u, record->f7C);
    }
    if (func_08B089F8(game, pointer_cast<Object_08B089F8>(world)) == 0u && record != 0u) {
        func_088ED3F4(game, pair_value->f0, record);
        const Ptr<Object_088E43D0_helper> second = pair_value->f4;
        if (second != 0u) (void)func_088ED3F4(game, second, record);
    }
    const Ptr<Object_08B09A7C> clock = func_08B0979C(game);
    func_08B09A7C(game, clock);
    func_088ECAC8(game);
    if (pair_value->f4 != 0u) (void)func_088ECAC8(game);

    const Ptr<Object_088EB410> first = pair_value->f0;
    const u32 first_slot = first->f0->f24;
    const u32 first_state = func_08B08A94(game, world);
    const u32 first_size = func_088D4808(game);
    if (call_address(game, first_slot, {first, first_state, first_size}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> second = pair_value->f4;
    if (second != 0u) {
        const u32 second_slot = second->f0->f24;
        const u32 second_state = func_08B08A94(game, world);
        const u32 second_size = func_088D4808(game);
        if (call_address(game, second_slot, {second, second_state, second_size}).v0 == 0u) {
            return 0u;
        }
    }
    const Ptr<u8> mode = func_08B08AC0(game, world);
    func_088D5028(game, value, mode);
    const Ptr<Object_088EB410> a = pair_value->f0;
    if (call_pointer(game, a->f0->f28, {a, 1u}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_088E43D0_helper> b = pair_value->f4;
    if (b != 0u && call_pointer(game, b->f0->f28, {b, 0u}).v0 == 0u) {
        return 0u;
    }
    pair_value->f0->f530 = 1u;
    if (pair_value->f4 != 0u) pair_value->f4->f530 = 1u;
    func_08B08D84(game, world, 1u);
    func_08B089DC(game, world);
    return 1u;
}

GT_FUNCTION(0x088E50E8u, func_088E50E8, Word, (Game &game, Ptr<Object_088E50E8> self)) {
    return self->f0->f548;
}

// Third argument a2 == 0: clears word obj+0x124 (obj = word self) and the four halfwords of the block at obj+0x120,
// returning that block. Otherwise 0x088E511C(self, a1, a2) decides: when it is nonzero, 0x08B79A88(block, a1, a2 << 1)
// runs and obj+0x124 takes a2.
GT_FUNCTION(0x088E5148u, func_088E5148, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<u8> source, u32 count)) {
    Frame frame(game, 0x10u);
    if (count == 0u) {
        self->f0->f124 = 0u;
        const Ptr<Object_088EB410> object = self->f0;
        const Ptr<Object_088E5148_block> block = object->f120;
        block->f6 = 0u;
        block->f0 = 0u;
        block->f2 = 0u;
        block->f4 = 0u;
        return;
    }
    if (func_088E511C(game, pointer_cast<u32>(self)) == 0u) return;
    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(self->f0->f120), source, count << 1);
    const Ptr<Object_088EB410> object = self->f0;
    object->f124 = count;
}

GT_FUNCTION(0x088E51D0u, func_088E51D0, Void, (Game &game, Ptr<Object_088E49D8> self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    if (func_088E511C(game, pointer_cast<u32>(self)) != 0u) func_088ECB44(game, self->f0, argument_value);
    const Ptr<Object_088ECB44> owner = self->f0;
    owner->f514 = 0u;
}

GT_FUNCTION(0x088E5218u, func_088E5218, Word, (Game &game, Ptr<u32> a0)) {
    Frame frame(game, 0x10u);
    return func_088E511C(game, a0);
}

GT_FUNCTION(0x088E52CCu, func_088E52CC, Void, (Game &game, Ptr<u32> a0, Ptr<Object_088DC180> target)) {
    Frame frame(game, 0x10u);
    const u32 flag = func_088E511C(game, a0) != 0u ? 1u : 0u;
    target->f19 = flag;
}

// 0x088E5750: calls the vtable slot 0x38 of *(*a0); when true and the record at **a0 has its flag set, returns 0 for the
// range test (v1 = the field at +0x548 when read), else 1.
GT_FUNCTION(0x088E5750u, func_088E5750, Word, (Game &game, Ptr<Object_088E5750> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_088E5750_obj> obj = self->f0;
    const Ptr<Object_088E5750_vtable> vtable = obj->f0;
    const u32 fn = vtable->f38;
    const u32 answer = call_pointer(game, fn, {obj}).v0;
    u32 result = 1u;
    if (answer != 0u) {
        const Ptr<Object_088E5750_obj> record = self->f0;
        if (record->f523 != 0u) {
            const u32 v3 = record->f548;
            if (v3 != 0xFFFFFFFFu && v3 == record->f54C) {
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
GT_FUNCTION(0x088E58DCu, func_088E58DC, Word, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08B09908> answer = func_08B0979C(game);
    func_08B09908(game, answer);
    for (u32 index = 0; index != 2u; ++index) {
        const Ptr<Object_088EB410> object = self[index];
        if (object == 0u) continue;
        if (object->f521 != 0u) {
            func_088E57CC(game, self);
            return 0u;
        }
        if (call_virtual(game, object, 8u, {object}).v0 == 0u) {
            func_088E57CC(game, self);
            return 0u;
        }
        func_088ED560(game, object);
        func_088ED6F4(game, object, 0u);
        object->f521 = 1u;
        object->f50C = 1u;
    }
    return 1u;
}

// 0x088E5AE8 (180 B): two calls on this, an optional call into the member at +0xA4, an optional virtual call on the pointer at
// +4, then a tail call through the vtable of *this (+4); v0 = 0 when *this is null.
GT_FUNCTION(0x088E5AE8u, func_088E5AE8, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    bool tail = false;
    Ptr<Object_088EB410> obj = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        func_088E59A0(game, self);
        func_088E57CC(game, pointer_cast<u32>(self));
        if (self->f0->f28[3u].f4 != 0u) {
            func_08B2E2B8(game, 0x4E20u);
            const Ptr<Object_088E5A34_child> inner = self->f0->f28[3u].f4;
            if (inner != 0u) call_slot(game, inner, 0x2Cu, {inner});
            self->f0->f28[3u].f4 = 0u;
        }
        const Ptr<Object_088E43D0_helper> b = self->f4;
        if (b != 0u) call_slot(game, b, 4u, {b});
        obj = self->f0;
        if (obj != 0u) {
            tail = true;
            target = obj->f0->f4;
        }
    }
    if (tail) {
        low_word_before(game, obj->f0);
        return call_address(game, target, {obj}).v0;
    }
    return 0u;
}

// 0x088E5DC4 (a0 = a pointer to a holder, a2 = a record): 0x088E511C(*a0) answers whether the lock at holder + 0x4C8 is
// to be taken (to 1, released to 0 again) with 0 as the answer; when the answer is 0 instead and that word is 4, it stores 0
// there and answers the record's +0xC; 0 otherwise.
GT_FUNCTION(0x088E5DC4u, func_088E5DC4, Word, (Game &game, Ptr<Object_088DE24C_2> a0)) {
    u32 answer = 0u;
    const Ptr<Object_088EB410> self = a0->f0;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_088E511C(game, pointer_cast<u32>(a0));
        answer = result;
    }
    if (answer != 0u) {
        const Ptr<u32> lock = address_of(self->f4C0.f8);
        if (*lock == 0u) {
            *lock = 1u;
            if (*lock == 1u) *lock = 0u;
        }
        return 0u;
    }
    const Ptr<Object_088ED494> region = address_of(self->f4C0);
    if (region->f8 == 4u) {
        region->f8 = 0u;
        return region->fC;
    }
    return 0u;
}

GT_FUNCTION(0x088E60B4u, func_088E60B4, Void, (Game &game, Ptr<Object_088E60B4> self)) {
    Frame frame(game, 0x40u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xC4u);
    if (self->f4 != 0u) gt_libc_page_heap_heap_lock(game, self->f4 + 0xC4u);
    const auto unlock = [&] {
        const Ptr<Object_088EC56C_2> other = self->f4;
        if (other != 0u) gt_libc_page_heap_heap_unlock(game, other + 0xC4u);
        gt_libc_page_heap_heap_unlock(game, self->f0 + 0xC4u);
    };
    const Ptr<Object_088ECA80_result> entry = func_088ECA80(game, self->f0);
    if (entry == 0u) {
        unlock();
        return;
    }
    if (entry->f8 == 0u) {
        func_088ECA54(game, self->f0, entry->f4);
        func_088ECAA4(game, self->f0);
        unlock();
        return;
    }
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    u32 second = 0u;
    if (func_088ECA38(game, self->f0) == 0u) {
        const Ptr<Object_088EC56C_2> holder = self->f0;
        second = call_virtual(game, holder, 0x54u, {holder, entry, frame.at(0u), frame.at(4u)}).v0;
    }
    Ptr<Object_088EC56C_2> host = self->f0;
    if (second != 0u) {
        const u32 marker = host->f548;
        if (marker != 0xFFFFFFFFu && marker == host->f54C) func_088EE154(game, host, marker);
        host = self->f0;
    }
    const u32 callback = host->fB4;
    if (callback != 0u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), host->fC0);
        const u32 cursor = word(game, frame.at(4u));
        put(game, frame.at(0x18u), 0xFFFFFFFFu);
        put(game, frame.at(0x14u), entry->f4);
        put8(game, frame.at(0x20u), 0u);
        if (cursor == 0u || second == 0u) {
            put(game, frame.at(0x10u), entry->f0);
            put(game, frame.at(0x1Cu), 0u);
            call_pointer(game, callback, {0u, frame.at(8u), host->fBC, host});
        } else {
            put(game, frame.at(0x10u), word(game, frame.at(0u)));
            put(game, frame.at(0x1Cu), cursor);
            func_088EDD5C(game, host, second, frame.at(8u));
        }
        host = self->f0;
    }
    func_088ECAA4(game, host);
    unlock();
}

// Steps the state machine of the two objects at self + 0 and self + 4. With the mode (+0x50C) at 1, takes the lock at +0x508, dispatches on
// the state (+0x530) to a virtual, stores the answer as the new state (non-zero: func_088ECAC8; zero: clears +0x525) and releases the lock.
GT_FUNCTION(0x088E6250u, func_088E6250, Word, (Game &game, Ptr<Object_088E60B4> self)) {
    Frame frame(game, 0x20u);
    Ptr<Object_088EC56C_2> object = self->f0;
    for (u32 index = 0u; index < 2u; ++index) {
        if (index != 0u) object = self->f4;
        if (object == 0u) continue;
        const Ptr<u32> lock = address_of(object->f508);
        if (object->f50C == 1u) {
            if (*lock == 0u) *lock = 1u;
            u32 answer = 0u;
            bool asked = false;
            switch (object->f530) {
            case 1u: {
                const Ptr<Object_088E6250_table> table = object->f0;
                const u32 target = table->f90;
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
                    if (second == 0u || second->f530 == 6u) {
                        func_088E60B4(game, self);
                        if (func_088EE660(game, object) == 0u) break;
                    }
                }
                answer = call_virtual(game, object, 0x8Cu, {object}).v0;
                break;
            }
            default: break;
            }
            object->f530 = answer;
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

// 0x088E649C (a0 = a holder, a1 = a byte): with the lock 0x08B344E0 taken on the first object's block at +0xEC, its
// virtual at vtable +0x50 (a1 = -1) answers an object whose byte at +0xA takes the value; unlocked with 0x08B3457C.
// When the second object at +4 exists the same runs on its block, and the work continues in the tail call
// 0x08B3457C on that block. v0 = 0 on the early return (the loaded +4 word).
GT_FUNCTION(0x088E649Cu, func_088E649C, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 a1)) {
    const u32 value = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
        const Ptr<Object_088EB410> object = self->f0;
        const Ptr<Object_088E649C_target> target = call_pointer(game, object->f0->f50, {object, 0xFFFFFFFFu}).v0;
        if (target != 0u) target->fA = static_cast<u8>(value);
        gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
        const Ptr<Object_088E43D0_helper> second = self->f4;
        if (second == 0u) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, second + 0xECu);
        const Ptr<Object_088E43D0_helper> owner = self->f4;
        const Ptr<Object_088E649C_member> member = call_pointer(game, owner->f0->f50, {owner, 0xFFFFFFFFu}).v0;
        if (member != 0u) member->fA = static_cast<u8>(value);
    }
    gt_libc_page_heap_heap_unlock(game, self->f4 + 0xECu);
}

// func_088E698C(self, value): when self->+0->+0x52F (signed byte) is not `value`: under the lock at self->+0 + 0xEC, the
// virtual slot 0x50 (with -1) answers the record whose byte +8 and self->+0->+0x52F are set to `value`; the unlock is the
// tail call. An unchanged value leaves the signed byte in v0.
GT_FUNCTION(0x088E698Cu, func_088E698C, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 value)) {
    Ptr<Object_088EB410> answer = 0u;
    Frame frame(game, 0x10u);
    const Ptr<Object_088EB410> object = self->f0;
    const u32 current = static_cast<u32>(static_cast<s32>(static_cast<s8>(object->f52F)));
    if (current == value) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, object + 0xECu);
    const Ptr<Object_088EB410> holder = self->f0;
    const u32 target = holder->f0->f50;
    const Ptr<Object_088E698C_record> record = call_pointer(game, target, {holder, 0xFFFFFFFFu}).v0;
    if (record != 0u) {
        record->f8 = value;
        answer = self->f0;
        answer->f52F = value;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
}

// 0x088E6C00: calls 0x08B344E0(*a0+0xEC), then the vtable slot 0x50 of **a0 with a1; v0 = 1 when the answer has byte+4 and byte+6
// set, else 0. Finally calls 0x08B3457C(*a0+0xEC).
GT_FUNCTION(0x088E6C00u, func_088E6C00, Word, (Game &game, Ptr<Object_088E6C00> self, u32 a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088E6C00_obj> obj = self->f0;
    const u32 fn = obj->f0->f50;
    const Ptr<Object_088E6C00_answer> answer = call_pointer(game, fn, {obj, a1}).v0;
    u32 flag = 0u;
    if (answer != 0u && answer->f4 != 0u && answer->f6 != 0u) flag = 1u;
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return flag;
}

// 0x088E6C80: the same first half as 0x088E6C00; v0 = 1 when the answer has byte+6 set, else 0.
GT_FUNCTION(0x088E6C80u, func_088E6C80, Word, (Game &game, Ptr<Object_088E6C80> self, u32 a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088E6C80_obj> obj = self->f0;
    const u32 fn = obj->f0->f50;
    const Ptr<Object_088E6C80_answer> answer = call_pointer(game, fn, {obj, a1}).v0;
    u32 flag = 0u;
    if (answer != 0u && answer->f6 != 0u) flag = 1u;
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return flag;
}

// 088E6D00: a virtual call on the object (vtable +0x50) and a count of the nonzero bytes among the first four bytes of its answer.
GT_FUNCTION(0x088E6D00u, func_088E6D00, Word, (Game &game, Ptr<Object_088E6D00> a0, u32 a1)) {
    u32 count = 0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, a0->f0 + 0xECu);
        const Ptr<Object_088E6D00_obj> obj = a0->f0;
        const Ptr<u8> answer = call_pointer(game, obj->f0->f50, {obj, a1}).v0;
        if (answer != 0u) {
            for (u32 i = 0; i < 4u; ++i) {
                if (answer[i] != 0u) ++count;
            }
        }
        gt_libc_page_heap_heap_unlock(game, a0->f0 + 0xECu);
    }
    return count;
}

// 0x088E6D90: under the lock at (*a0)+0xEC, ask the object *a0 (virtual slot 0x50, argument a1) for a record; v0:v1 = its words +0x20/+0x24 (0 when none).
GT_FUNCTION(0x088E6D90u, func_088E6D90, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, self->f0 + 0xECu);
    const Ptr<Object_088EB410> object = self->f0;
    const Ptr<Object_088E6D90_found> found = call_virtual(game, object, 0x50u, {object, argument_value}).v0;
    u32 low = 0u;
    u32 high = 0u;
    if (found != 0u) {
        low = found->f20;
        high = found->f24;
    }
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
    return pair(low, high);
}

// func_088E70B0(link, index, owner, extra): stores the three (+4, +8, +0xC).
GT_FUNCTION(0x088E70B0u, func_088E70B0, Void, (Game &game, Ptr<Object_088E70B0> a0, u32 a1, Ptr<Object_08865F04_2> a2, Ptr<Object_088DB5CC_1> a3)) {
    a0->fC = a3;
    a0->f4 = a1;
    a0->f8 = a2;
}

// func_088E70E4(link) -> func_088DB5D4(link->owner, link->index), or 0 without an owner.
GT_FUNCTION(0x088E70E4u, func_088E70E4, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    u32 result = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        result = func_088DB5D4(game, owner, link->f4);
    }
    return result;
}

// func_088E711C(link) -> func_088DA424(link->owner, link->index), or 0 without an owner.
GT_FUNCTION(0x088E711Cu, func_088E711C, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    u32 result = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        result = func_088DA424(game, owner, link->f4);
    }
    return result;
}

// func_088E71E8(link): func_088D09CC(the slot body func_088DF13C(link->owner, link->index)) when the
// link has an owner (+8).
GT_FUNCTION(0x088E71E8u, func_088E71E8, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    if (owner == 0u) return 0u;
    u32 body;
    {
        Frame frame(game, 0x10u);
        body = func_088DF13C(game, owner, link->f4);
    }
    return func_088D09CC(game, body);
}

// func_088E7284(this) -> func_088DF324(owner, +0x4, func_08917888(owner's +0x5C8)) for owner +0x8; 0 without.
GT_FUNCTION(0x088E7284u, func_088E7284, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    u32 answer = 0u;
    const Ptr<Object_08865F04_2> owner = self->f8;
    if (owner == 0u) return 0u;
    const u32 second = self->f4;
    {
        Frame frame(game, 0x10u);
        answer = func_08917888(game, owner->f5C8);
    }
    return func_088DF324(game, owner, second, answer);
}

GT_FUNCTION(0x088E72E0u, func_088E72E0, Word, (Game &game, Ptr<Object_088E70C0> self, u32 index)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    const Ptr<Object_08865F04_2> owner = self->f8;
    if (owner != 0u) {
        const Ptr<Object_088E72E0_table> table = func_088DF13C(game, owner, self->f4);
        result = table->f144[index];
    }
    return result;
}

GT_FUNCTION(0x088E732Cu, func_088E732C, Word, (Game &game, Ptr<Object_088E70C0> self, u32 argument_value)) {
    const Ptr<Object_08865F04_2> group = self->f8;
    if (group == 0u) return 0u;
    Ptr<Object_0888C228_1> found = 0u;
    {
        Frame frame(game, 0x10u);
        found = func_088DF13C(game, group, self->f4);
    }
    return func_088D09A8(game, found, argument_value);
}

// func_088E73F8(link) -> func_088E1B90(link->owner (+8), link->index (+4)), 0 without an owner
// (as func_088E74A0).
GT_FUNCTION(0x088E73F8u, func_088E73F8, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    u32 value = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        value = func_088E1B90(game, owner, link->f4);
    }
    return value;
}

// func_088E7430(link) -> the virtual +0x3C of the object at +0xC with the link's index, or 0 without it.
GT_FUNCTION(0x088E7430u, func_088E7430, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_088E7430_object> object = link->fC;
    u32 value = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        value = call_pointer(game, object->f0->f3C, {object, link->f4}).v0;
    }
    return value;
}

// func_088E74A0(link) -> func_088DB67C(link->owner (+8), link->index (+4)), 0 without an owner.
GT_FUNCTION(0x088E74A0u, func_088E74A0, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    u32 value = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        value = func_088DB67C(game, owner, link->f4);
    }
    return value;
}

// func_088E74D8(link) -> the first float of the link's slot body (func_088DF13C), 0.0 without an owner.
GT_FUNCTION(0x088E74D8u, func_088E74D8, Float, (Game &game, Ptr<Object_088E70C0> link)) {
    const Ptr<Object_08865F04_2> owner = link->f8;
    if (owner == 0u) return 0.0f;
    Frame frame(game, 0x10u);
    const Ptr<float> body = func_088DF13C(game, owner, link->f4);
    return *body;
}

// func_088E75A0(this) -> whether entry +0x4 of the owner's (+0x8) list at +0x14C answers its virtual
// +0x58, unless func_088DC858(owner, +0x4) holds.
GT_FUNCTION(0x088E75A0u, func_088E75A0, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> owner = self->f8;
    if (owner == 0u) return 0u;
    const Ptr<Object_08865F04_2> list = word(game, owner + 0x14Cu);
    if (list == 0u) return 0u;
    Frame frame(game, 0x10u);
    const Ptr<Object_088E75A0_entry> entry = func_088F8D0C(game, list, self->f4, 0u);
    u32 result = 0u;
    if (entry != 0u && func_088DC858(game, self->f8, self->f4) == 0u &&
        call_pointer(game, entry->f0->f58, {entry}).v0 != 0u)
        result = 1u;
    return result;
}

GT_FUNCTION(0x088E7624u, func_088E7624, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC37E8u;
    return 0x08CC37E8u;
}

GT_FUNCTION(0x088E7634u, func_088E7634, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC37E8u;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x088E7644u, func_088E7644, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC37E8u;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x088E7654u, func_088E7654, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC37E8u;
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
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

GT_FUNCTION(0x088E76C0u, func_088E76C0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC37E8u;
    return 0x08CC37E8u;
}

// func_088E7730 with other constants:
GT_FUNCTION(0x088E76D0u, func_088E76D0, Void, (Game &game, Ptr<Object_088E76D0> self)) {
    for (u32 offset = 0u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
    self->f20 = 0x481907FFu;
    self->f2C = 0x481907FFu;
    self->f28 = 0x481907FFu;
    self->f24 = 0u;
    for (u32 k = 0u; k < 20u; ++k) self->f30[k] = 0x481907FFu;
}

// func_088E7730(this): the words +0x0..+0x1C = 0, +0x20 = +0x2C = +0x28 = 0x481907FF, +0x24 = 0, and the 20 words from +0x30 =
// 0x481907FF.
GT_FUNCTION(0x088E7730u, func_088E7730, Void, (Game &game, Ptr<Object_088E7730> self)) {
    for (u32 offset = 0u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
    self->f20 = 0x481907FFu;
    self->f2C = 0x481907FFu;
    self->f28 = 0x481907FFu;
    self->f24 = 0u;
    for (u32 k = 0u; k < 20u; ++k) self->f30[k] = 0x481907FFu;
}

GT_FUNCTION(0x088E77A4u, func_088E77A4, Void, (Game &game, Ptr<Object_088E7790> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x088E77ACu, func_088E77AC, Void, (Game &)) {
}

// Getters and tests.
GT_FUNCTION(0x088E77B4u, func_088E77B4, Word, (Game &game, Ptr<Object_088E7790> a0)) {
    return (static_cast<s32>(a0->f14) > 0) ? 1u : 0u;
}

GT_FUNCTION(0x088E77C0u, func_088E77C0, Void, (Game &)) {
}

GT_FUNCTION(0x088E77C8u, func_088E77C8, Void, (Game &)) {
}

// 0x088E7A04 (a0 = an object with the world at +0, a1 = a value): func_088D414C(sp, [world] + 0x620, value, 2)
// fills the frame; a clear byte at sp + 0x20 takes func_088E798C(a0, value, sp), else func_088E7894(a0, value, sp,
// sp + 0xC) with two zero floats. Then [world] + 0x14C's func_088F8D58(value) answer has its virtual +0x1C and
// then +0x10 called with (it, 1); v0 = the last of them.
GT_FUNCTION(0x088E7A04u, func_088E7A04, Void, (Game &game, Ptr<Object_088E7790> self, u32 argument_value)) {
    Frame frame(game, 0x40u);
    func_088D414C(game, frame.at(0u), pointer_cast<Object_088D2A74>(self->f0->f5E8.f28.f10), argument_value, 2u);
    if (u8_at(game, frame.at(0x20u)) == 0u) {
        // The asm's delay slot of `beqz` sets $a3 = sp + 0xC before both branches.
        func_088E798C(game, self, argument_value, 0.0f, 0.0f);
    } else {
        func_088E7894(game, self, argument_value, frame.at(0u), frame.at(0xCu), 0.0f);
    }
    const Ptr<Object_088E7A04_object> object = func_088F8D58(game, word(game, self->f0 + 0x14Cu), argument_value);
    call_pointer(game, object->f0->f1C, {object, 1u});
    call_pointer(game, object->f0->f10, {object, 1u});
}

// 0x088E7BEC (a0 = this): two countdowns. The one at +0x14, when it reaches 0 (from above 0): looks up three entries in the table
// object *this (0x088DCD28 with +0x10, word +0x1C + 1 and word +0x1C), sets the first two up through their virtuals, 0x088E7A04(this, i),
// then computes two floats from 0x088DA788 / 0x088D61E0 / the first entry's virtual +0x14 (x 0.8) and passes them to 0x088E798C twice and
// 0x088D07F0, stores 0x78 at +0x18 and calls virtual +0x80 of the object at +8; with no second entry it returns at once. The
// countdown at +0x18, reaching 0 (from above 0): 0x088F8D58(*(*this + 0x14C), +0x10) .virtual(+0x1C)(.., 0), byte 1 at *(*this + 0x618), and a tail
// call of virtual +0x7C of the object at +8 with (it, word +0x10).
GT_FUNCTION(0x088E7BECu, func_088E7BEC, Void, (Game &game, Ptr<Object_088E7790> self)) {
    {
        Frame frame(game, 0x30u);
        s32 first_counter = static_cast<s32>(self->f14);
        bool run_first = false;
        if (first_counter > 0) {
            --first_counter;
            self->f14 = static_cast<u32>(first_counter);
            run_first = first_counter == 0;
        }
        if (run_first) {
            func_08917E80(game, pointer_cast<Object_08917E80>(self->f0->f5C8), 0u, 0u, 0u);
            const u32 entry_index = self->f1C;
            const u32 entry_next = entry_index + 1u;
            const Ptr<Object_088E7BEC_table_first> table_first = func_088DCD28(game, self->f0, self->f10);
            const Ptr<Object_088E7BEC_second> second = func_088DCD28(game, self->f0, entry_next);
            const Ptr<Object_088E7BEC_third> third = func_088DCD28(game, self->f0, entry_index);
            if (second == 0u) {
                return;
            }
            call_pointer(game, second->f0->f50, {second, 0u});
            call_pointer(game, second->f0->f74, {second, 1u});
            call_pointer(game, second->f0->f5C, {second});
            call_pointer(game, third->f0->f50, {third, 1u});
            call_pointer(game, third->f0->f74, {third, 0u});
            call_pointer(game, third->f0->f60, {third});
            func_088E7A04(game, self, entry_index);
            const Ptr<Object_088E7BEC_current> current = func_088DA788(game, self->f0, self->f10);
            const float base = current->f0;
            float extent = func_088D61E0(game, address_of(self->f0->f4[0u]), entry_next);
            if (extent == 0.0f) extent = float_of(0x42480000u);
            extent = extent + base;
            const float measured = call_pointer(game, table_first->f0->f14, {table_first}).f0;
            const float scaled = hot::psp_mul(measured, float_of(0x3F4CCCCDu));
            func_088E798C(game, self, self->f10, base, scaled);
            func_088E798C(game, self, entry_next, extent, scaled);
            const Ptr<Object_0888C228_1> next_entry = func_088DA788(game, self->f0, entry_next);
            const u32 value = current->f18;
            const u32 radius = func_088DB5C4(game, self->f0);
            func_088D07F0(game, next_entry, value, radius, extent);
            const Ptr<Object_0888B208> owner = self->f8;
            self->f18 = 0x78u;
            call_pointer(game, owner->f0->f80, {owner, entry_next});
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
        const Ptr<Object_08865F04_2> player = self->f0;
        const u32 index = self->f10;
        const Ptr<Object_088E7BEC_found> found = func_088F8D58(game, word(game, player + 0x14Cu), index);
        call_pointer(game, found->f0->f1C, {found, 0u});
        put8(game, self->f0->f5E8.f28.f8, 1u);
    }
    const Ptr<Object_0888B208> owner = self->f8;
    call_slot(game, owner, 0x7Cu, {owner, self->f10});
}

GT_FUNCTION(0x088E7E94u, func_088E7E94, Void, (Game &game, Ptr<Object_088E7E94> a0, u32 a1, u32 a2)) {
    a0->f28 = a2;
    a0->f24 = a1;
}

GT_FUNCTION(0x088E7EA0u, func_088E7EA0, Word, (Game &game, Ptr<Object_088E7E94> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = a0->f24;
    if (kept_v1 != 0u) return kept_v1 + a0->f28;
    return 0u;
}

GT_FUNCTION(0x088E7F14u, func_088E7F14, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    return self->f2B8;
}

// func_088E7F1C(this): when the state at +0x2C4 isn't 3, moves it to +4 and sets it to 3 (state 1
// also sets the byte at +0x19).
GT_FUNCTION(0x088E7F1Cu, func_088E7F1C, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 state = self->f2C4;
    if (state == 3u) return;
    self->f2C4 = 3u;
    self->f4 = state;
    if (state == 1u) self->f19 = static_cast<u8>(state);
}

// 0x088E7F48 (a0 = object, a1 = a byte): with the word at +0x1C zero, stores the byte at +0x22 and, when the object at +0x2E4 exists, at its +1.
GT_FUNCTION(0x088E7F48u, func_088E7F48, Void, (Game &game, Ptr<Object_088E7F48> object, u32 a1)) {
    const auto value = static_cast<u8>(a1);
    const u32 locked = object->f1C;
    if (locked != 0u) return;
    const Ptr<Object_088E7F48_child> child = object->f2E4;
    object->f22 = value;
    if (child != 0u) child->f1 = value;
}

GT_FUNCTION(0x088E7F94u, func_088E7F94, Void, (Game &game, Ptr<Object_088E7E94> a0, u32 a1, Ptr<Object_088DB990> a2, u32 a3)) {
    a0->f2C = a3;
    a0->f1C = a1;
    a0->f2E4 = a2;
}

// func_088E7FA4(this, const float v[3], const float *w): this->ptr2E4's floats +0x20..+0x28 = v
// and +0x2C = w[1]; nothing without ptr2E4.
GT_FUNCTION(0x088E7FA4u, func_088E7FA4, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<u32> v, Ptr<Object_088E7FA4_2> a2)) {
    if (self->f2E4 == 0u) return;
    for (u32 k = 0u; k < 3u; ++k)
        bits(self->f2E4->f20[k]) = v[k];
    bits(self->f2E4->f2C) = a2->f4;
}

// a0 = self, a1 = floats out, a2 = ints out: when self+0x2E4 holds a record whose byte +3 is set, three floats (+0x20 + 4k) go to a1 and
// zeros to a2, then the record's float +0x2C goes to a2+4 and v0 = 1; otherwise six words of zero are written and v0 = 0.
GT_FUNCTION(0x088E7FECu, func_088E7FEC, Void, (Game &game, Ptr<Object_088E7E94> self, Ptr<float> floats_out, Ptr<float> ints_out)) {
    float kept_f0 = 0.0f;
    const Ptr<Object_088DB990> first = self->f2E4;
    bool copy = false;
    if (first != 0u) copy = first->f3 != 0u;
    if (copy) {
        Ptr<Object_088DB990> source = first;
        for (u32 k = 0u; k < 3u; ++k) {
            if (k != 0u) source = self->f2E4;
            kept_f0 = source->f20[k];
            floats_out[k] = kept_f0;
            ints_out[k] = 0.0f;
        }
        const Ptr<Object_088DB990> record = self->f2E4;
        kept_f0 = record->f2C;
        ints_out[1u] = kept_f0;
    } else {
        for (u32 i = 0u; i < 12u; i += 4u) {
            put(game, floats_out + i, 0u);
            put(game, ints_out + i, 0u);
        }
    }
}

} // namespace gt::game
