// Functions from 08B08000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CE8.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B081F0 (a0 = base of a table of 0x70-byte records, a1 = count): for every pair (i, j) of records, four masked tests
// of the word at +0x6C; each test that matches calls 0x08BBBEC4 on a pair of sub-records. v0 and v1 are those of the last
// pair's fourth test; untouched when the count is <= 0.
GT_FUNCTION(0x08B081F0u, process_matching_record_pairs, Void, (Game &game, Ptr<Object_08B081F0> base, s32 count)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08B081F0> p = base + 0x70u * static_cast<u32>(i);
        for (s32 j = 0; j < count; ++j) {
            const Ptr<Object_08B081F0> q = base + 0x70u * static_cast<u32>(j);
            // Test 1: bits 12..21 of the word at +0x6C agree (mask 0x003FF000).
            if ((p->match_key & 0x003FF000u) == (q->match_key & 0x003FF000u)) {
                func_08BBBEC4(game, address_of(p->f30), address_of(q->f0));
                func_08BBBEC4(game, address_of(p->f3C), address_of(q->fC));
            }
            // Test 2: bits 12..21 of p agree with the top ten bits of q.
            if (((p->match_key >> 12) & 0x3FFu) == (q->match_key >> 22)) {
                func_08BBBEC4(game, address_of(p->f30), address_of(q->f18));
                func_08BBBEC4(game, address_of(p->f3C), address_of(q->f24));
            }
            // Test 3: the top ten bits of p agree with bits 12..21 of q.
            if ((p->match_key >> 22) == ((q->match_key >> 12) & 0x3FFu)) {
                func_08BBBEC4(game, address_of(p->f48), address_of(q->f0));
                func_08BBBEC4(game, address_of(p->f54), address_of(q->fC));
            }
            // Test 4: the top ten bits agree (low 22 bits cleared on both sides). v0 = masked q, v1 = masked p at the test.
            const u32 answer = q->match_key & 0xFFC00000u;
            const u32 value = p->match_key & 0xFFC00000u;
            if (value == answer) {
                func_08BBBEC4(game, address_of(p->f48), address_of(q->f18));
                func_08BBBEC4(game, address_of(p->f54), address_of(q->f24));
            }
        }
    }
}

GT_FUNCTION(0x08B08340u, func_08B08340, Word, (Game &game, Ptr<Object_088A10B4> self)) {
    self->method_table = pointer_cast<Object_088A0EB4>(methods_08CD79E0);
    return LightMutex_delete_mutex(game, self + 4u);
}

GT_FUNCTION(0x08B08354u, Class_08CD79E0_destroy, Word, (Game &game, Ptr<Object_088A10B4> self)) {
    self->method_table = pointer_cast<Object_088A0EB4>(methods_08CD79E0);
    return LightMutex_delete_mutex(game, self + 4u);
}

GT_FUNCTION(0x08B08368u, Class_08CD79E0_destroy_and_free, Void, (Game &game, Ptr<Object_088A10B4> self)) {
    self->method_table = pointer_cast<Object_088A0EB4>(methods_08CD79E0);
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x4u);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B083A0u, func_08B083A0, Void, (Game &)) {
}

// Class_08CD79E0_construct(this): constructor — vtable 0x08CD79E0, the lock +0x4 (LightMutex_create), then
// func_08C4C3E0(+0x2C, this).
GT_FUNCTION(0x08B083E4u, Class_08CD79E0_construct, Void, (Game &game, Ptr<Object_088A10B4> self)) {
    self->method_table = pointer_cast<Object_088A0EB4>(methods_08CD79E0);
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, address_of(self->mutex));
    }
    func_08C4C3E0(game, self + 44u, self);
}

GT_FUNCTION(0x08B08420u, func_08B08420, Word, (Game &game, Ptr<Object_08B08420> self)) {
    self->method_table = methods_08CD79F8;
    return methods_08CD79F8;
}

GT_FUNCTION(0x08B08430u, Class_08CD79F8_destroy, Word, (Game &game, Ptr<Object_08B08420> self)) {
    self->method_table = methods_08CD79F8;
    return methods_08CD79F8;
}

GT_FUNCTION(0x08B08440u, Class_08CD79F8_destroy_and_free, Void, (Game &game, Ptr<Object_08B08420> self)) {
    self->method_table = methods_08CD79F8;
    operator_delete(game, self);
}

// Class_08CD79F8_construct_2 with other constants:
GT_FUNCTION(0x08B086FCu, Class_08CD79F8_construct, Void, (Game &game, Ptr<Object_08B08420> self)) {
    self->method_table = methods_08CD79F8;
    for (u32 offset = 4u; offset <= 40u; offset += 4u) put(game, self + offset, 0u);
    for (u32 k = 0u; k < 16u; ++k) {
        self->f2C[k].f0 = 0u;
        self->f2C[k].f4 = 0u;
    }
    self->fAC = 0u;
}

// 0x08B08754 (a0 = the object, a1 = a value): the object's virtual +0xD4 is called; over its 16 entries (8 bytes each from
// +0x20) every entry whose +0xC equals a1 has +0xC and +0x10 cleared, and the object's virtual +0xD8 is the tail call (a1 keeps
// the 0x10 the loop left in it).
GT_FUNCTION(0x08B08754u, remove_handler, Void, (Game &game, Ptr<Object_08B08754> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        call_pointer(game, self->f0->fD4, {self});
        for (u32 index = 0u; index < 0x10u; ++index) {
            if (self->f2C[index].f0 == value) {
                self->f2C[index].f0 = 0u;
                self->f2C[index].f4 = 0u;
            }
        }
    }
    call_slot(game, self, 0xD8u, {self, 0x10u});
}

// Class_08CD79F8_construct_2(this): vtable 0x08CD79F8, the words +0x4..+0x2B and the 16 pairs from +0x2C cleared, byte +0xAC = 0.
GT_FUNCTION(0x08B08840u, Class_08CD79F8_construct_2, Void, (Game &game, Ptr<Object_08B08420> self)) {
    self->method_table = methods_08CD79F8;
    for (u32 offset = 4u; offset <= 40u; offset += 4u) put(game, self + offset, 0u);
    for (u32 k = 0u; k < 16u; ++k) {
        self->f2C[k].f0 = 0u;
        self->f2C[k].f4 = 0u;
    }
    self->fAC = 0u;
}

GT_FUNCTION(0x08B08898u, func_08B08898, Word, (Game &game, Ptr<Object_08B08898> entry)) {
    const Ptr<Object_08B08898_kept_v1> inner = entry->f0;
    return (inner->f1A8 ^ 2u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B08990u, func_08B08990, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B08998u, func_08B08998, Word, (Game &, u32 record, u32 type)) {
    const u32 type_byte = type & 0xFFu;
    return type_byte != 0u ? record + 0x44u : 0u;
}

// Stores `value` when the low byte of `type` is not zero.
GT_FUNCTION(0x08B089A8u, func_08B089A8, Void, (Game &game, Ptr<Object_08B089A8> self, u32 value, u32 type)) {
    const u32 type_byte = type & 0xFFu;
    if (type_byte != 0u) self->f40 = value;
}

GT_FUNCTION(0x08B089D4u, func_08B089D4, Word, (Game &)) {
    return 428u;
}

GT_FUNCTION(0x08B089DCu, func_08B089DC, Void, (Game &game, Ptr<Object_08B089DC> world)) {
    const Ptr<Object_08B089DC_inner> inner = world->inner;
    inner->lock.state = 2u;
}

GT_FUNCTION(0x08B089ECu, func_08B089EC, Word, (Game &game, Ptr<Object_08B089EC> self)) {
    const Ptr<Object_08B089EC_kept_v1> inner = self->inner;
    return inner->f8;
}

GT_FUNCTION(0x08B089F8u, func_08B089F8, Word, (Game &game, Ptr<Object_08B089F8> self)) {
    const Ptr<u32> inner = self->inner;
    return (*inner ^ 1u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B08A24u, func_08B08A24, Word, (Game &game, Ptr<Object_08B08A24> self)) {
    const Ptr<Object_08B08A24_inner> inner = self->inner;
    return inner->fA;
}

GT_FUNCTION(0x08B08A30u, func_08B08A30, Word, (Game &game, Ptr<Object_08B08A30> self)) {
    return self->f0->fC;
}

GT_FUNCTION(0x08B08A58u, func_08B08A58, Word, (Game &game, Ptr<Object_08B08A58> self)) {
    const Ptr<Object_08B08A58_kept_v1> inner = self->inner;
    return inner->f9;
}

// func_088A5D24 with other constants:
GT_FUNCTION(0x08B08A64u, func_08B08A64, Word, (Game &game, Ptr<Object_08B08A64> self)) {
    const Ptr<Object_08B08A64_kept_v1> inner = self->inner;
    return static_cast<u32>(inner->f38);
}

GT_FUNCTION(0x08B08A70u, func_08B08A70, Word, (Game &game, Ptr<Object_08B089DC> self)) {
    const Ptr<Object_08B089DC_inner> inner = self->inner;
    return static_cast<u32>(inner->f39);
}

GT_FUNCTION(0x08B08A7Cu, func_08B08A7C, Word, (Game &game, Ptr<Object_08B08A7C> self)) {
    const Ptr<Object_08B08A7C_kept_v1> inner = self->inner;
    return static_cast<u32>(inner->f3A);
}

GT_FUNCTION(0x08B08A88u, func_08B08A88, Word, (Game &game, Ptr<Object_08B089DC> self)) {
    return self->inner->f4;
}

GT_FUNCTION(0x08B08A94u, func_08B08A94, Word, (Game &game, Ptr<Object_08B089DC> self)) {
    return self->inner->f0;
}

GT_FUNCTION(0x08B08AA0u, func_08B08AA0, Word, (Game &game, Ptr<Object_08B089DC> self)) {
    return func_08B09658(game, self->inner + 0x10u);
}

GT_FUNCTION(0x08B08AB8u, func_08B08AB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B08AC0u, func_08B08AC0, Word, (Game &game, Ptr<Object_08B089DC> self)) {
    return self->inner + static_cast<std::uint32_t>(228);
}

GT_FUNCTION(0x08B08ACCu, func_08B08ACC, Word, (Game &game, Ptr<Object_08B08ACC> self)) {
    const Ptr<Object_08B08ACC_kept_v1> inner = self->f0;
    return inner->f1A4;
}

GT_FUNCTION(0x08B08AD8u, func_08B08AD8, Word, (Game &)) {
    return 192u;
}

// 0x08B08AE0: clears 0x1AC bytes of the object (*self) at offset 0, then the word at +0x1A8; returns 0.
GT_FUNCTION(0x08B08AE0u, clear_network_game_information, Word, (Game &game, Ptr<Object_08B08AE0> self)) {
    {
        GT_FRAME(0x10u);
        gt_libc_memset(game, address_of(self->block->f0), 0u, 0x1ACu);
    }
    const Ptr<Object_08B08AE0_object> object = self->block;
    object->f1A8 = 0u;
    return 0u;
}

// 0x08B08D84: store_byte_under_lock at +0x8.
GT_FUNCTION(0x08B08D84u, set_byte_under_lock, Void, (Game &game, Ptr<Object_08B089DC> self, u32 value_word)) {
    const Ptr<Object_08B089DC_inner> object = self->inner;
    const Ptr<Object_08B08D54_flag> lock = address_of(object->lock);
    const u32 value = value_word & 0xFFu;
    if (lock->state == 0u) {
        lock->state = 1u;
        object->f8 = value;
        if (lock->state == 1u) lock->state = 0u;
    }
}

// 0x08B08EB4: store_byte_under_lock at +0x9.
GT_FUNCTION(0x08B08EB4u, set_second_byte_under_lock, Void, (Game &game, Ptr<Object_08B089DC> world, u32 value_word)) {
    const Ptr<Object_08B089DC_inner> object = world->inner;
    const Ptr<Object_08B08D54_flag> lock = address_of(object->lock);
    const u32 value = value_word & 0xFFu;
    if (lock->state == 0u) {
        lock->state = 1u;
        object->f9 = value;
        if (lock->state == 1u) lock->state = 0u;
    }
}

// Takes the flag at +0x1A8 if free and releases it again (ll/sc pairs; threads here are cooperative).
GT_FUNCTION(0x08B08FE4u, take_and_release_lock, Word, (Game &game, Ptr<Object_08B08FE4> self)) {
    const Ptr<u32> flag = address_of(self->f0->f1A8);
    if (*flag == 0u) {
        *flag = 1u;
        const Ptr<u32> again = address_of(self->f0->f1A8);
        if (*again == 1u) *again = 0u;
    }
    return 1u;
}

GT_FUNCTION(0x08B090A8u, set_value_unless_skipped, Void, (Game &game, Ptr<Object_08B089DC> object, u32 skip_flag, u32 half)) {
    if (skip_flag != 0u) return;
    const Ptr<Object_08B08D54_flag> lock = address_of(object->inner->lock);
    if (lock->state != 0u) return;
    lock->state = 1u;
    object->inner->f3C = half;
    const Ptr<Object_08B08D54_flag> again = address_of(object->inner->lock);
    if (again->state != 1u) return;
    again->state = 0u;
}

// set_byte_under_lock with other constants:
GT_FUNCTION(0x08B09110u, set_third_byte_under_lock, Word, (Game &game, Ptr<Object_08B09110> self, u32 value_word)) {
    const Ptr<Object_08B09110_object> object = self->f0;
    const Ptr<u32> lock = address_of(object->lock);
    const u32 value = value_word & 0xFFu;
    if (*lock == 0u) {
        *lock = 1u;
        object->fA = value;
        if (*lock == 1u) *lock = 0u;
    }
    return 1u;
}

// ---- 0x08B091DC: obj = this->+0; when set, 0x08B09290(obj + 0x10) then tail 0x08B64654(obj); else v0 stays. ----
GT_FUNCTION(0x08B091DCu, delete_held_object_2, Void, (Game &game, Ptr<Object_08B091DC> self)) {
    GT_FRAME(0x10u);
    const u32 object = self->held_object;
    if (object == 0u) return;
    func_08B09290(game);
    frame.close();
    operator_delete(game, object);
}

GT_FUNCTION(0x08B09264u, clear_ten_words, Void, (Game &game, Ptr<Object_088D4768_1> self)) {
    self->f24 = 0u;
    for (const u32 offset : {0u, 4u, 8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B09290u, func_08B09290, Void, (Game &)) {
}

GT_FUNCTION(0x08B092E4u, func_08B092E4, Void, (Game &game, u32 value)) {
    g_08CE0A28 = value;
}

GT_FUNCTION(0x08B092F0u, func_08B092F0, Word, (Game &game)) {
    return g_08CE0A28;
}

GT_FUNCTION(0x08B092FCu, func_08B092FC, Void, (Game &game, u32 value)) {
    g_08D47450 = value;
}

GT_FUNCTION(0x08B09308u, func_08B09308, Word, (Game &game)) {
    return g_08D47450;
}

GT_FUNCTION(0x08B09314u, func_08B09314, Word, (Game &game)) {
    return g_current_manager;
}

GT_FUNCTION(0x08B09320u, clear_eleven_words, Void, (Game &game, u32 destination)) {
    for (u32 offset = 0u; offset < 0x2Cu; offset += 4u) put(game, (destination + 0xD4u) + offset, 0u);
}

GT_FUNCTION(0x08B09354u, func_08B09354, Word, (Game &)) {
    return text_08CB4B38;
}

GT_FUNCTION(0x08B09394u, func_08B09394, Void, (Game &game, Ptr<Object_08B09360> self)) {
    update_network_up_flag(game, self);
}

GT_FUNCTION(0x08B0939Cu, func_08B0939C, Void, (Game &)) {
}

GT_FUNCTION(0x08B093C8u, func_08B093C8, Word, (Game &game, u32, u32 value)) {
    g_default_parameter = value;
    return ((data_08CE8A24) & 0xFFFF0000u);
}

GT_FUNCTION(0x08B09438u, func_08B09438, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B09440u, func_08B09440, Word, (Game &)) {
    return 0u;
}

// 0x08B09448 (callback_argument stored in the record at sp + 0xC): a four-word record {0, 0x2000, 0x08B098A8, callback_argument} is built on the
// stack, 0x08B2E314(3, -6) and 0x08B2E134 feed 0x08B2E7DC(record + 8, record, size), and its result is stored to the
// global 0x08D4744C and handed to 0x08B2E214 (the store happens before that call). v0 = the last call's result.
GT_FUNCTION(0x08B09448u, create_and_start_thread_2, Word, (Game &game, u32 callback_argument)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0xCu), callback_argument);
    put(game, frame.at(4u), 0x2000u);
    put(game, frame.at(8u), 0x08B098A8u);
    put(game, frame.at(0u), 0u);
    const u32 first = get_ranged_priority(game, 3u, 0xFFFFFFFAu);
    const u32 second = func_08B2E134(game, first);
    const Ptr<Object_08B1BA0C> third = create_thread_record(game, frame.at(8u), frame.at(0u), second);
    g_thread_flag = third;
    return func_08B2E214(game, address_of(third->thread));
}

// 0x08B094AC: releases the object in 0x08D4744C (its slot is cleared first) and the one in 0x08D47448, clearing both.
// v0 = the 0x08B35254 call's.
GT_FUNCTION(0x08B094ACu, release_global_objects, Void, (Game &game)) {
    const u32 first = g_thread_flag;
    GT_FRAME(0x10u);
    g_thread_flag = 0u;
      // `lui` of the slots: kept when the release writes no v0
    if (first != 0u) destroy_and_delete_global_thread(game, first);
    gt_libc_free(game, g_global_objects_memory);
    g_global_objects_memory = 0u;
}

GT_FUNCTION(0x08B094F4u, func_08B094F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B094FCu, func_08B094FC, Void, (Game &)) {
}

GT_FUNCTION(0x08B09504u, func_08B09504, Word, (Game &)) {
    return text_08CB4B40;
}

GT_FUNCTION(0x08B09510u, func_08B09510, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B09518u, func_08B09518, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B09520u, func_08B09520, Void, (Game &)) {
}

GT_FUNCTION(0x08B09528u, func_08B09528, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B09530u, func_08B09530, Word, (Game &game, Ptr<Object_088D4768_1> self)) {
    return self->f24;
}

GT_FUNCTION(0x08B09564u, func_08B09564, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B0956Cu, func_08B0956C, Void, (Game &)) {
}

GT_FUNCTION(0x08B09574u, func_08B09574, Word, (Game &)) {
    return 0u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B0957C (a0 = destination, a1 = source): copy 0x24 bytes (nine words) forward from a1 to a0. The original picks
// an unaligned `lwl`/`lwr` path when either pointer is not word-aligned; both paths copy the same bytes, so only the
// result matters. v0 = the last word read (the one at source + 0x20). No branches, no calls.
GT_FUNCTION(0x08B0957Cu, copy_nine_words, Word, (Game &game, Ptr<Object_088D4768_1> destination, u32 source)) {
    u32 last = 0u;
    for (u32 offset = 0u; offset <= 0x20u; offset += 4u) {
        last = word(game, source + offset);
        put(game, destination + offset, last);
    }
    return last;
}

GT_FUNCTION(0x08B09650u, func_08B09650, Void, (Game &)) {
}

GT_FUNCTION(0x08B09658u, func_08B09658, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B096A4u, func_08B096A4, Void, (Game &game, Ptr<Object_08B096A4> self, u32 value)) {
    self->f24 = value;
}

GT_FUNCTION(0x08B096ACu, func_08B096AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B096B4u, func_08B096B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B096BCu, are_36_bytes_equal, Word, (Game &game, Ptr<Object_08838DA8_1> block, Ptr<Object_08838DA8_1> other_block)) {
    GT_FRAME(0x10u);
    {
        const u32 result = gt_libc_memcmp(game, block, other_block, 0x24u);
        return result == 0u ? 1u : 0u;
    }
}

GT_FUNCTION(0x08B096DCu, is_equal_to_3, Word, (Game &game, Ptr<Object_08838DA8_1> object, Ptr<Object_08838DA8_1> other_object)) {
    GT_FRAME(0x10u);
    return are_36_bytes_equal(game, object, other_object);
}

// 0x08B096F8: 0x08B36170(caller's left_record, right_record, 0x28) — the delay slot sets a2 — and v0 = (v0 < 1) (unsigned, `sltiu v0, v0, 1`).
GT_FUNCTION(0x08B096F8u, are_40_bytes_equal, Word, (Game &game, Ptr<Object_08838DA8_1> left_record, Ptr<Object_08838DA8_1> right_record, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 answer = gt_libc_memcmp(game, left_record, right_record, 0x28u);
    return answer < 1u ? 1u : 0u;
}

// 0x08B09718: 0x08B35FD8(caller's left_string, right_string) and v0 = (v0 < 1) (unsigned, `sltiu v0, v0, 1`).
GT_FUNCTION(0x08B09718u, are_strings_equal, Word, (Game &game, Ptr<u8> left_string, Ptr<u8> right_string)) {
    GT_FRAME(0x10u);
    const u32 answer = gt_libc_strcmp(game, left_string, right_string);
    return answer < 1u ? 1u : 0u;
}

GT_FUNCTION(0x08B09738u, func_08B09738, Void, (Game &game, Ptr<Object_08B09738> self)) {
    const Ptr<Object_08B09738> answer = self;
    self->f0 = 0u;
    const Ptr<Object_08ACD7F4_1> subobject = address_of(self->subobject);
    answer->f4 = 0u;
    LightMutex_create(game, subobject);
}

// func_08B09738 with other constants:
GT_FUNCTION(0x08B0974Cu, func_08B0974C, Word, (Game &game, Ptr<Object_08B0974C> self)) {
    const Ptr<Object_08B0974C> answer = self;
    self->f0 = 0u;
    const Ptr<Object_08ACD7F4_1> subobject = address_of(self->subobject);
    answer->f4 = 0u;
    return LightMutex_create(game, subobject);
}

GT_FUNCTION(0x08B09760u, func_08B09760, Void, (Game &game)) {
    gt_libc_page_heap_heap_lock(game, &g_session_mutex);
}

GT_FUNCTION(0x08B09790u, func_08B09790, Void, (Game &game)) {
    gt_libc_page_heap_heap_unlock(game, &g_session_mutex);
}

GT_FUNCTION(0x08B0979Cu, func_08B0979C, Word, (Game &game)) {
    return func_08B09314(game);
}

GT_FUNCTION(0x08B097A4u, func_08B097A4, Void, (Game &game, u32, u32 a1)) {
    func_08B09520(game);
}

GT_FUNCTION(0x08B097ACu, release_member_and_clear_current, Void, (Game &game, Ptr<Object_08B097AC> self)) {
    constexpr u32 kCurrent = &g_current_manager;
    GT_FRAME(0x10u);
    u32 current = word(game, kCurrent);
    if ((current ^ self) == 0u) current = 0u;
    put(game, kCurrent, current);
      // the `lui` half of kCurrent, left in v0 when there is no member to release
    const Ptr<Object_08B097AC_member> member = self->member;
    if (member != 0u) {
        call_pointer(game, *member->f0, {member, self->f0});
        self->f0 = 0u;
        self->member = 0u;
    }
}

GT_FUNCTION(0x08B09804u, func_08B09804, Void, (Game &game, Ptr<Object_08B09804> self)) {
    clear_eleven_words(game, self->block);
}

GT_FUNCTION(0x08B0980Cu, func_08B0980C, Word, (Game &game, Ptr<Object_08B0980C> self)) {
    return self->owner + 256u;
}

GT_FUNCTION(0x08B09818u, func_08B09818, Word, (Game &game, Ptr<Object_08B09818> self)) {
    const Ptr<Object_08B09818_kept_v1> inner = self->inner;
    return inner->f11D;
}

// 0x08B09824: calls 0x08B344E0(0x08D473E8), 0x08B09394(*a0), 0x08B3177C(*a0+0x120); when *(*a0+0x110) is set calls its vtable
// slot 0x20 on it; when *a0's byte 0x11C is set calls 0x08B093D4(a0). Tail-calls 0x08B3457C(0x08D473E8).
GT_FUNCTION(0x08B09824u, update_session_under_lock, Void, (Game &game, Ptr<Object_08B09824> self)) {
    const u32 lock = pointer_cast<u32>(&g_session_mutex);
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        func_08B09394(game, self->session);
        update_matching_session(game, address_of(self->session->f120));
        const Ptr<Object_08B09824_obj> obj = self->session->f110;
        if (obj != 0u) {
            const u32 fn = obj->f0->f20;
            call_address(game, fn, {obj});
        }
        if (self->session->f11C != 0u) call_method_on_all_objects_2(game);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

GT_FUNCTION(0x08B09908u, func_08B09908, Void, (Game &game, Ptr<Object_08B09908> answer)) {
    const Ptr<Object_08B09908_inner> inner = answer->f0;
    inner->f11C = 1u;
}

GT_FUNCTION(0x08B09918u, func_08B09918, Void, (Game &game, Ptr<Object_08B09918> self)) {
    const Ptr<Object_08B09918_answer> answer = self->f0;
    answer->f11C = 0u;
}

GT_FUNCTION(0x08B09974u, func_08B09974, Word, (Game &game, u32 self)) {
    return func_08B09354(game);
}

GT_FUNCTION(0x08B099C8u, func_08B099C8, Word, (Game &game, Ptr<Object_08B099C8> self)) {
    return self->f0->fB4;
}

GT_FUNCTION(0x08B099D4u, func_08B099D4, Word, (Game &game, Ptr<Object_08B099D4> self)) {
    return self->f0->fB4;
}

GT_FUNCTION(0x08B099E0u, func_08B099E0, Word, (Game &game, Ptr<Object_08B099E0> self)) {
    return self->f0->fB8;
}

GT_FUNCTION(0x08B099ECu, func_08B099EC, Word, (Game &game, Ptr<Object_08B099EC> self)) {
    return self->f0->fBC;
}

GT_FUNCTION(0x08B099F8u, func_08B099F8, Word, (Game &game, Ptr<Object_08B099F8> self)) {
    return self->f0->fC0;
}

GT_FUNCTION(0x08B09A04u, func_08B09A04, Word, (Game &game, Ptr<Object_08B0980C> self)) {
    return self->owner + static_cast<std::uint32_t>(288);
}

// 0x08B09A10 (a0 = an object): under the lock 0x08D473C0 the word the object points at has its +0xD4 cleared and the ten words
// after it (+0xD8 to +0xFC) zeroed, and the lock is released (tail call 0x08B3457C).
GT_FUNCTION(0x08B09A10u, clear_user_list, Word, (Game &game, Ptr<Object_08B09A10> self)) {
    const u32 lock = pointer_cast<u32>(&g_record_mutex);
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_08B09A10_block> block = self->block;
        block->fD4 = 0u;
        for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, block + 0xD4u + offset, 0u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// 08B09AD0: one call on the global, then (when the object's flags allow) a call on the sub-object and the flag is set.
GT_FUNCTION(0x08B09AD0u, take_pending_record, Word, (Game &game, Ptr<Object_08B09AD0> self, Ptr<Object_088D4768_1> to)) {
    constexpr u32 kGlobal = &g_record_mutex;
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, kGlobal);
        const Ptr<Object_08B09AD0_p> p = address_of(self->f0->fD4);
        if (p->is_pending == 0u || p->is_taken != 0u) {
            gt_libc_page_heap_heap_unlock(game, kGlobal);
        } else {
            copy_ten_words(game, to, p);
            p->is_taken = 1u;
            gt_libc_page_heap_heap_unlock(game, kGlobal);
            result = 1u;
        }
    }
    return result;
}

// 0x08B09BF4: this = global 0x08D473E8 for the first call; this->+0x114 = value and this->+0x118 = a2, then tail call 0x08B3457C.
GT_FUNCTION(0x08B09BF4u, set_two_words_under_lock, Word, (Game &game, Ptr<Object_08B09BF4> self, u32 value, u32 a2)) {
    const u32 global = &g_session_mutex;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, global);
        self->f0->f114 = value;
        self->f0->f118 = a2;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, global));
}

GT_FUNCTION(0x08B09E70u, clear_flag_if_matching, Word, (Game &game, Ptr<Object_08B09E70> self, Ptr<Object_08838DA8_1> arg)) {
    const u32 lock = pointer_cast<u32>(&g_record_mutex);
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B09E70_obj> obj = address_of(self->owner->fD4);
    if (obj->f29 != 0u) {
        const u32 r = is_equal_to_3(game, pointer_cast<Object_08838DA8_1>(obj), arg);
        if (r != 0u) {
            obj->f28 = 0u;
            gt_libc_page_heap_heap_unlock(game, lock);
            return 1u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return 0u;
}

GT_FUNCTION(0x08B09EF4u, copy_record_if_matching, Word, (Game &game, Ptr<Object_08B09EF4> self, Ptr<Object_08838DA8_1> key, Ptr<Object_088D4768_1> to)) {
    const u32 lock = pointer_cast<u32>(&g_record_mutex);
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B09EF4_obj> obj = address_of(self->owner->fD4);
    if (obj->is_active != 0u && is_equal_to_3(game, pointer_cast<Object_08838DA8_1>(obj), key) != 0u) {
        copy_ten_words(game, to, obj);
        gt_libc_page_heap_heap_unlock(game, lock);
        return 1u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return 0u;
}

GT_FUNCTION(0x08B09F90u, func_08B09F90, Void, (Game &game, Ptr<Object_088D4768_1> self)) {
    clear_ten_words(game, self);
}

GT_FUNCTION(0x08B09F98u, func_08B09F98, Void, (Game &game, Ptr<Object_088D4768_1> self)) {
    clear_ten_words(game, self);
}

GT_FUNCTION(0x08B0A094u, reset_and_copy_ten_words, Word, (Game &game, Ptr<Object_088D4768_1> self, Ptr<Object_088D45D8_1> arg)) {
    {
        GT_FRAME(0x10u);
        clear_ten_words(game, self);
    }
    return copy_ten_words(game, self, arg);
}

GT_FUNCTION(0x08B0A104u, reset_and_copy_nine_words_2, Word, (Game &game, Ptr<Object_088D4768_1> self, u32 arg)) {
    {
        GT_FRAME(0x10u);
        clear_ten_words(game, self);
    }
    return copy_nine_words(game, self, arg);
}

GT_FUNCTION(0x08B0A1B8u, func_08B0A1B8, Word, (Game &game)) {
    return pack_ring_bytes(game, pointer_cast<Object_08B0A13C>(&g_ring_buffer));
}

GT_FUNCTION(0x08B0A1C4u, func_08B0A1C4, Word, (Game &game)) {
    return func_08B0A1B8(game);
}

GT_FUNCTION(0x08B0A338u, func_08B0A338, Void, (Game &)) {
}

// 0x08B0A3A4 (a0 = ?, a1 = a value): with the flag word at 0x08D47348 zero nothing happens; otherwise a block on the frame is filled with
// (2, 0, 0, -1, -1, the value, 4, 0) and 0x08B09538(block) is called. The value is kept at sp + 0x20, which is the block's sixth word.
GT_FUNCTION(0x08B0A3A4u, send_type_two_event, Void, (Game &game, u32, u32 value)) {
    GT_FRAME(0x40u);
    put(game, frame.at(0x20u), value);
    if (g_08D47348 == 0u) {
        // the asm's `lui v0` half still holds the address's high half
        return;
    }
    const u32 block = frame.at(0u);
    put(game, block, 0x2u);
    put(game, block + 0x4u, 0u);
    put(game, block + 0x8u, 0u);
    put(game, block + 0xCu, 0xFFFFFFFFu);
    put(game, block + 0x10u, 0xFFFFFFFFu);
    put(game, block + 0x14u, frame.at(0x20u));
    put(game, block + 0x18u, 0x4u);
    put(game, block + 0x1Cu, 0u);
    invoke_global_handler(game, block);
}

// Copies the object's own state as a clear: when the cell still holds `self`, it is zeroed; then the object's
// vtable slot 0 is called with (object, the cell's first word), and both words of `self` are cleared.
GT_FUNCTION(0x08B0A400u, release_member_and_clear_current_2, Word, (Game &game, Ptr<Object_08B0A400> self)) {
    constexpr u32 kHi0x08D4 = 0x08D40000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D4;
    const u32 old = g_current_manager;
    g_current_manager = old == self ? 0u : old;
    const Ptr<Object_08B0A400_object> object = self->f4;
    if (object != 0u) {
        const Ptr<u32> vtable = object->f0;
        result = call_pointer(game, *vtable, {object, self->f0}).v0;
        self->f0 = 0u;
        self->f4 = 0u;
    }
    return result;
}

// 0x08B0A458 (a0 = an owner, a1 = a kind): 0x08B344E0 locks the global, a zero kind reads the global default; kind 5
// answers the object the owner's +0x110 holds (creating a 0x20CE0-byte one when empty, if its virtual at +0x18 also
// answers 5); 0x08B3457C unlocks; v0 = the answer.
GT_FUNCTION(0x08B0A458u, get_object_for_kind, Word, (Game &game, Ptr<Object_08B0980C> self, u32 kind)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_session_mutex);
    if (kind == 0u) kind = g_default_parameter;
    const Ptr<Object_08B08450> held = self->owner->f110;
    Ptr<Object_08B08450> result = 0u;
    if (kind == 5u) {
        if (held != 0u) {
            if (call_pointer(game, held->method_table->f18, {held}).v0 == kind) result = held;
        } else {
            const Ptr<Object_08B0A458_owner> owner = self->owner;
            const Ptr<Object_08B08450> created = static_cast<u32>(operator_new(game, (0x2u << 16) | 0xCE0u));
            Class_08CDA9A0_construct_2(game, created);
            owner->f110 = created;
            result = self->owner->f110;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_session_mutex);
    return result;
}

// Looks up the target of `obj` and, when there is one, calls its method at slot +0xF0. With `kind` 2 the method at slot +0xCC
// runs first and its result is passed on.
GT_FUNCTION(0x08B0A650u, call_flagged_object_method, Word, (Game &game, Ptr<Object_08B0A5F0> obj, u32 kind, u32 value, u32 extra)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08B0A5F0_result> target = get_object_if_flagged(game, obj);
        if (target != 0u) {
            u32 argument = 0xFFFFFFFFu;
            if (kind == 2u) {
                argument = call_pointer(game, target->f0->fCC, {target, value, 0xFFFFFFFFu, extra}).v0;
            }
            result = call_pointer(game, target->f0->fF0, {target, argument, extra, extra}).v0;
        }
    }
    return result;
}

// 0x08B0A744: 0x08B0A5F0() returns an object; its vtable entry at +0x8C is called with (object, 0) and the pair
// (result, vtable) is returned — or (-1, -1) when the object is null or both the result and the vtable word are 0.
GT_FUNCTION(0x08B0A744u, get_network_time, DoubleWord, (Game &game, Ptr<Object_08B0A5F0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B0A5F0_result> object = get_object_if_flagged(game, self);
    if (object == 0u) {
        low_word_before(game, 0xFFFFFFFFu); return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    const GuestResult found = call_virtual(game, object, 0x8Cu, {object, 0u});  // a 64-bit value
    if ((found.v0 | found.v1) == 0u) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return pair(found.v0, found.v1);
}

GT_FUNCTION(0x08B0A988u, func_08B0A988, Word, (Game &game, u32 item)) {
    return push_ring_item(game, pointer_cast<Object_08B0A910>(&g_ring_buffer), item);
}

GT_FUNCTION(0x08B0A998u, func_08B0A998, Word, (Game &game, u32 item)) {
    return func_08B0A988(game, item);
}

// Under the lock at +0x48, keeps the current value as the previous one.
GT_FUNCTION(0x08B0A9A0u, discard_ring_entries, Word, (Game &game, Ptr<Object_08B0A9A0> self)) {
    const u32 lock = self + 0x48u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 current = self->head;
        self->tail = current;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08B0A9E0u, func_08B0A9E0, Word, (Game &game)) {
    return discard_ring_entries(game, pointer_cast<Object_08B0A9A0>(&g_ring_buffer));
}

GT_FUNCTION(0x08B0A9ECu, func_08B0A9EC, Word, (Game &game)) {
    return func_08B0A9E0(game);
}

GT_FUNCTION(0x08B0AA68u, func_08B0AA68, Word, (Game &game)) {
    return get_newest_ring_item(game, pointer_cast<Object_08B0A9F4>(&g_ring_buffer));
}

GT_FUNCTION(0x08B0AA74u, func_08B0AA74, Word, (Game &game)) {
    return func_08B0AA68(game);
}

GT_FUNCTION(0x08B0AB0Cu, func_08B0AB0C, Word, (Game &game, u32 a0)) {
    return peek_ring_entry(game, pointer_cast<Object_08B0AA7C>(&g_ring_buffer), a0);
}

GT_FUNCTION(0x08B0AB1Cu, func_08B0AB1C, Word, (Game &game, u32 object)) {
    return func_08B0AB0C(game, object);
}

GT_FUNCTION(0x08B0AB24u, pop_bytes_as_word, Word, (Game &game, Ptr<Object_08B0AB24> self)) {
    // Under the queue's lock, pops bytes from the 16-entry ring until the top byte of the word is filled or it is empty.
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self + 0x48u);
    u32 value = 0u;
    u32 index = self->tail;
    const u32 end = self->head;
    if (index != end) {
        do {
            const u32 byte = self->f8[index].f0;
            value = (value << 8) | byte;
            index = (index + 1u) & 0xFu;
        } while (index != end && (value & 0xFF000000u) == 0u);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x48u);
    return value;
}

GT_FUNCTION(0x08B0ABACu, func_08B0ABAC, Word, (Game &game)) {
    return pop_bytes_as_word(game, pointer_cast<Object_08B0AB24>(&g_ring_buffer));
}

GT_FUNCTION(0x08B0ABB8u, func_08B0ABB8, Word, (Game &game)) {
    return func_08B0ABAC(game);
}

// set_event_callback(_, a, b): under the lock 0x08D473E8 (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): 0x08D47348 = a, 0x08D47344 = b.
GT_FUNCTION(0x08B0ABC0u, set_event_callback, Void, (Game &game, u32, u32 a, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, &g_session_mutex);
    }
    g_08D47348 = a;
    g_08D47344 = b;
    gt_libc_page_heap_heap_unlock(game, &g_session_mutex);
}

// create_and_register_manager(holder): a manager object m = operator_new(0x2A450) is built: m[0] = 0, m[0xB4..0xC0] = 0, func_08B09F98(m + 0xD4), func_08B08B1C(m + 0x100), the words m[0x104..0x118] and the bytes m[0x11C], m[0x11D] = 0, Class_08CDA720_construct_2(m + 0x120), Class_08CDA9A0_construct_2(m + 0x9770); the bytes m[4..0x17] are cleared, gt_libc_memset(m + 0x18, 0, 0x18) and gt_libc_memset(m + 0x30, 0, 0x80);
// m[0xCC] = 0x1E, m[0xC8] = m[0xC4] = 0x3C, m[0xD0] = 0x5A, m[0x110] = m + 0x9770, the bytes m[0xB0..0xB2] = 0; holder[0] = m. The guarded static at D_08D77340 (cxa_guard_acquire / cxa_guard_release; first time: D_08D77348 = D_08CD7B20) is read into holder[4] = D_08D77348; D_08D473BC takes `holder` when it was zero. v0 = the new D_08D473BC.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, guard) == 0u)`; `if (call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u)`; `if (current == 0u) current = holder;`
GT_FUNCTION(0x08B0ACDCu, create_and_register_manager, Void, (Game &game, Ptr<Object_08B0ACDC> holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B0ACDC_manager> manager = static_cast<u32>(operator_new(game, 0x2A450u));
    const Ptr<Object_08B08450> tail = address_of(manager->embedded_subobject);
    manager->f0 = 0u;
    manager->fB4 = 0u;
    manager->fB8 = 0u;
    manager->fBC = 0u;
    manager->fC0 = 0u;  // the delay slot of the jal
    func_08B09F98(game, address_of(manager->fD4));
    func_08B08B1C(game, address_of(manager->f100));
    manager->f104 = 0u;
    manager->f108 = 0u;
    manager->f10C = 0u;
    manager->f114 = 0u;
    manager->f118 = 0u;
    manager->f11C = 0u;
    manager->f11D = 0u;  // the delay slot of the jal
    Class_08CDA720_construct_2(game, address_of(manager->f120));
    Class_08CDA9A0_construct_2(game, tail);
    manager->f4[0u] = 0u;
    manager->fE[0u] = 0u;
    for (unsigned i = 1u; i <= 9u; ++i) manager->fE[i] = 0u;
    for (unsigned i = 1u; i <= 9u; ++i) manager->f4[i] = 0u;  // the last one in the delay slot of the jal
    gt_libc_memset(game, address_of(manager->f18), 0u, 0x18u);
    gt_libc_memset(game, address_of(manager->f30), 0u, 0x80u);
    manager->fCC = 0x1Eu;
    manager->fB0 = 0u;
    manager->fC8 = 0x3Cu;
    manager->fD0 = 0x5Au;
    manager->subobject = tail;
    manager->fB2 = 0u;
    manager->fB1 = 0u;
    manager->fC4 = 0x3Cu;
    holder->f0 = manager;
    constexpr Ptr<u8> guard = table_manager_registration_is_ready;
    constexpr Ptr<u32> instance = table_manager_registration_instance;
    if (*guard == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
            *instance = methods_08CD7B20;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    holder->instance = instance;
    Ptr<Object_08B0ACDC> current = g_current_manager;
    if (current == 0u) current = holder;  // movz v0, s2, v0
    g_current_manager = current;
}

// Constructs an object of 0x9770+ bytes behind a static guard, fills the 0x30 table and returns the head of the registry.
GT_FUNCTION(0x08B0AE94u, create_manager_and_get_registered, Word, (Game &game, Ptr<Object_08B0AE94> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B0AE94_obj> obj = static_cast<u32>(operator_new(game, 0x2A450u));
    const Ptr<Object_08B08450> subobject = address_of(obj->embedded_subobject);
    obj->f0 = 0u;
    obj->fB4 = 0u;
    obj->fB8 = 0u;
    obj->fBC = 0u;
    obj->fC0 = 0u;
    func_08B09F98(game, address_of(obj->fD4));
    func_08B08B1C(game, address_of(obj->f100));
    obj->f104 = 0u;
    obj->f108 = 0u;
    obj->f10C = 0u;
    obj->f114 = 0u;
    obj->f118 = 0u;
    obj->f11C = 0u;
    obj->f11D = 0u;
    Class_08CDA720_construct_2(game, address_of(obj->f120));
    Class_08CDA9A0_construct_2(game, subobject);
    for (u32 off = 0x4u; off <= 0x17u; ++off) {
        put8(game, obj + off, 0u);
    }
    gt_libc_memset(game, address_of(obj->f18), 0u, 0x18u);
    gt_libc_memset(game, address_of(obj->f30), 0u, 0x80u);
    obj->fCC = 0x1Eu;
    obj->fB0 = 0u;
    obj->fC8 = 0x3Cu;
    obj->fD0 = 0x5Au;
    obj->f110 = subobject;
    obj->fB2 = 0u;
    obj->fB1 = 0u;
    obj->fC4 = 0x3Cu;
    out->f0 = obj;

    const Ptr<u8> guard = table_manager_registration_is_ready;
    const Ptr<u32> slot = table_manager_registration_instance;
    if (*guard == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
        *slot = methods_08CD7B20;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    out->slot = slot;

    Ptr<Object_08B0AE94> cur = g_current_manager;
    if (cur == 0u) {
        cur = out;
    }
    g_current_manager = cur;
    return cur;
}

// reset_08 with other constants:
GT_FUNCTION(0x08B0B04Cu, func_08B0B04C, Void, (Game &game, Ptr<Object_08B0B04C> self)) {
    for (const u32 offset : {0x18u, 0x0u, 0x4u}) put(game, self + offset, 0u);
    self->f8 = 0u;
    for (const u32 offset : {0xCu, 0x10u, 0x14u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08B0B06Cu, reset_08, Void, (Game &game, Ptr<Object_08B0B06C> self)) {
    for (const u32 offset : {0x18u, 0x0u, 0x4u}) put(game, self + offset, 0u);
    self->f8 = 0u;
    for (const u32 offset : {0xCu, 0x10u, 0x14u}) put(game, self + offset, 0u);
}

// Initialises a record from a pair of words.
GT_FUNCTION(0x08B0B08Cu, func_08B0B08C, Void, (Game &game, Ptr<Object_08B0B08C> self, Ptr<Object_08B0B08C_1> source)) {
    const u32 second = source->f4;
    const u32 first = source->f0;
    self->f18 = 0u;
    self->f4 = second;
    self->f0 = first;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

// func_08B0B08C with other constants:
GT_FUNCTION(0x08B0B0B4u, func_08B0B0B4, Void, (Game &game, Ptr<Object_08B0B0B4> self, Ptr<Object_08B0B0B4_1> source)) {
    const u32 second = source->f4;
    const u32 first = source->f0;
    self->f18 = 0u;
    self->f4 = second;
    self->f0 = first;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
}

// Copies a pair; returns the destination.
GT_FUNCTION(0x08B0B0DCu, func_08B0B0DC, Word, (Game &game, Ptr<Object_08B0B0DC> self, Ptr<Object_08B0B0DC_1> object)) {
    const u32 second = object->f4;
    const u32 first = object->f0;
    self->f4 = second;
    self->f0 = first;
    return self;
}

GT_FUNCTION(0x08B0B0F4u, func_08B0B0F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B0B0FCu, func_08B0B0FC, Void, (Game &)) {
}

GT_FUNCTION(0x08B0B104u, has_magic_number, Word, (Game &game, Ptr<Object_0880D054_2> self)) {
    const u32 answer = u32(self->buffer[0u]) | (u32(self->buffer[1u]) << 8) | (u32(self->buffer[2u]) << 16) | (u32(self->buffer[3u]) << 24);
    const u32 value = 0x8113Bu;
    return (answer + value) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B0B1D8u, relocate_swapped_offset, Void, (Game &game, Ptr<Object_08B0B1D8> entry, u32 addend)) {
    const u32 answer = __builtin_bswap32(entry->offset);
    const u32 relocated_value = addend + answer;
    const u32 value = __builtin_bswap32(relocated_value);
    if (answer != 0u) entry->offset = value;
}

// Looks `key` up in the member at +4; 0 when there is no member.
GT_FUNCTION(0x08B0B34Cu, lookup_member_entry_by_key, Word, (Game &game, Ptr<Object_08B0B34C> self, u32 key, Ptr<u32> out)) {
    const Ptr<Object_08B0B2E0> member = self->member;
    if (member == 0u) return 0u;
    return search_entry_by_key(game, member, key, out);
}

GT_FUNCTION(0x08B0B428u, has_entry, Word, (Game &game, u32 self, u32 key)) {
    GT_FRAME(0x10u);
    return lookup_member_entry_by_key(game, self, key, 0u) != 0u ? 1u : 0u;
}

// When the word at +0 is zero and there is an object at +4, the result of 0x08B0B448 on that object; otherwise 0.
GT_FUNCTION(0x08B0B4CCu, replace_data_by_key, Word, (Game &game, Ptr<Object_08B0B4CC> self, u32 key, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->f0 == 0u) {
        const Ptr<Object_08B0B448> inner = self->inner;
        if (inner != 0u) result = replace_entry_data(game, inner, key, first, second);
    }
    return result;
}

// 0x08B0B6E8 (a0 = object, a1 = record): 0x08B0B630(a0, a1); with a1 null v0 = 0x33620000 (only the lui ran), else
// the byte-reversed magic at *a1 is compared with 0x33627067 and a match hands a1 to 0x08B0B1F8 before storing it at
// +4 of the object with a zero at +0.
GT_FUNCTION(0x08B0B6E8u, attach_table_if_valid, Word, (Game &game, Ptr<Object_08B0B6E8> self, Ptr<Object_08B0B1F8> record)) {
    GT_FRAME(0x10u);
    release_decoded_buffer(game, pointer_cast<Object_08A3D710>(self));
    if (record == 0u) {
        return 0x33620000u;
    }
    const u32 value = __builtin_bswap32(record->header[0u]);
    if (value != 0x33627067u) return 0x33627067u;
    const u32 result = relocate_swapped_table(game, record, record);
    self->record = record;
    self->f0 = 0u;
    return result;
}

// 0x08B0B748 (a0 = list object, a1 = callback): when the callback exists, calls it with each of the byte-swapped words at
// +0x24 + 16 * i, i below the byte-swapped count at +0xC. v0: the incoming one with no callback, else the raw count, else the last result.
GT_FUNCTION(0x08B0B748u, for_each_entry_word, Void, (Game &game, Ptr<Object_08B0B748> object, u32 callback)) {
    GT_FRAME(0x20u);
    if (callback == 0u) return;
    const u32 raw_count = object->count;
    const s32 count = static_cast<s32>(__builtin_bswap32(raw_count));
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = object->entries[index].f0;
        call_pointer(game, callback, {__builtin_bswap32(entry)});
    }
}

// load_gpb_file(self, source): release_decoded_buffer(self); the reader object in the frame (Class_08CD7B80_construct(reader, source)) is
// opened. Word frame+0x54 (the reader's status) ends it: on 0, the first 16 bytes (forward_value_with_flag) must read as
// 0x33627067 after a byte swap; a second 16-byte header follows into frame+0x3C, its byte-swapped size (frame+0x44) is
// allocated by allocate_aligned_with_retry(0x10, size) and the 32 header bytes from frame+0x2C..0x48 are stored there byte-reversed
// (the original's swl/swr pairs). The rest of the block (size - 0x20) is read into block+0x20 (forward_value_with_flag),
// allocate_entry_buffers(block) runs, then for each of the signed byte-swapped count at block+0xC an (tag, size rounded up to 16)
// pair is read (forward_value_with_flag). relocate_swapped_table(block, block); self+4 = block, self+0 = 0. Then close_and_release_file(reader) and,
// when self+0 and self+4 are not both zero and self+0x14 (the callback) is set, the callback runs as (self, i) for every i
// below the count (self+0's +0xC when set, else the byte-swapped +0xC of self+4) read again each time. Ends with
// Class_08CD7B80_destroy(reader), whose v0/v1 are the result.
GT_FUNCTION(0x08B0B8CCu, load_gpb_file, Word, (Game &game, Ptr<Object_08A3D710> self, u32 source)) {
    GT_FRAME(0x190u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 reader = frame.at(0x50u);
    release_decoded_buffer(game, self);
    Class_08CD7B80_construct(game, reader);
    if (self->f8 != 0u) {
        GT_LOCAL(Object_08AC04B4_4, record, 0x20u);
        const u32 last = self->f10;
        record.f0 = 1u;
        record.f4 = self->fC;
        record.f8 = last;
        func_08B0C9AC(game, reader, source, &record);
    } else {
        func_08B0C99C(game, reader, source, 0u, 0u);
    }
    if (word(game, frame.at(0x54u)) != 0u) {
        return Class_08CD7B80_destroy(game, reader);
    }
    GT_LOCAL(u32[4], header, 0x2Cu);
    GT_LOCAL(u32[2], request, 0x18u);
    request[0] = address_of(header[0]);
    request[1] = 0x10u;
    forward_value_with_flag(game, reader, address_of(request[0]));
    if (__builtin_bswap32(header[0]) == 0x33627067u) {
        const u32 second = frame.at(0x3Cu);
        GT_LOCAL(u32[2], request2, 0x10u);
        request2[0] = second;
        request2[1] = 0x10u;
        forward_value_with_flag(game, reader, address_of(request2[0]));
        u32 size = __builtin_bswap32((word(game, frame.at(0x44u))));
        const Ptr<Object_08B0B1F8> block = allocate_aligned_with_retry(game, 0x10u, size);
        const u32 values[8] = {header[0], header[1], header[2],
                               header[3], word(game, frame.at(0x3Cu)), word(game, frame.at(0x40u)),
                               word(game, frame.at(0x44u)), word(game, frame.at(0x48u))};
        // The original's swl/swr pairs at +3 / +0: on the little-endian guest both store the word as-is.
        for (u32 index = 0u; index < 8u; ++index) block->header[index] = values[index];
        Ptr<Object_08B0B1D8> entry = address_of(block->entry);
        size -= 0x20u;
        local_8[1] = size;
        local_8[0] = entry;
        forward_value_with_flag(game, reader, address_of(local_8[0]));
        allocate_entry_buffers(game, block);
        for (s32 index = 0; index < signed_of(__builtin_bswap32(block->header[3u])); ++index) {
            const u32 amount = __builtin_bswap32(entry->size);
            const u32 tag = __builtin_bswap32(entry->key);
            ++entry;
            local_0[0] = tag;
            local_0[1] = (amount + 0xFu) & ~0xFu;
            forward_value_with_flag(game, reader, address_of(local_0[0]));
        }
        relocate_swapped_table(game, block, block);
        self->block = block;
        self->table = 0u;
    }
    close_and_release_file(game, reader);
    if (self->table == 0u && self->block == 0u) {
        return Class_08CD7B80_destroy(game, reader);
    }
    if (self->f14 == 0u) {
        return Class_08CD7B80_destroy(game, reader);
    }
    for (u32 index = 0u;; ++index) {
        const Ptr<Object_08B0B630_table> current = self->table;
        const u32 count = current != 0u ? current->count
                                        : __builtin_bswap32((self->block->header[3u]));
        if (!(signed_of(index) < signed_of(count))) break;
        const u32 callback = self->f14;
        call_pointer(game, callback, {self, index});
    }
    return Class_08CD7B80_destroy(game, reader);
}

} // namespace gt::game
