// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 virtual_call(Game &game, u32 object, u32 slot) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second, u32 third) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second, third}).v0;
}

void release_string(Game &game, u32 data, u32 holder, u32 sink, u32 free_function, bool v0_is_holder = false) {
    const u32 header = data - 0xCu;
    if (header == holder) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) > 0) return;
    call_address(game, free_function, {header, sink});
}

} // namespace

// 0x0883FB1C (a0 = out, a1 = mode, value = pair of objects): nothing for mode < 2. Otherwise the count is the first object's virtual
// +0x7C; the second object's virtual +0xC fills a list at sp+4 (then 0x08A98A70(sp+8)). For each index below the count the first
// object's virtual +0x84 builds a value at sp+0xC, 0x0883B7F8 and 0x08B85EB8 make a string at sp+0x10 and 0x08B36170 compares it
// with the list's: when it answers 0 and the lengths agree, the entry of the object at sp+8 is assigned (0x08B8A03C) or appended
// (0x08A76ABC). Then the object at a0 is assigned from sp+8 (0x08A5BAD8) and the list released.
GT_FUNCTION(0x0883FB1Cu, MSpecDB_getCarLabelListByTunerLabel, Void, (Game &game, u32 out, s32 mode, Ptr<Object_0883FB1C_2> value)) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const Ptr<Object_0883FB1C_2> pair_value = value;  // s5
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode < 2) return;
    put(game, frame.at(0x20u), out);
    Ptr<Object_0883FB1C_object> object = pair_value->f0;  // s0
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = virtual_call(game, object, 0x7Cu);  // s6
    object = pair_value->f4;
    if (object == 0u) gt_core_null_object_check(game);
    {
        const Ptr<Object_0883FB1C_vtable> vtable = object->method_table;
        const u32 function = vtable->fC;
        call_pointer(game, function, {address_of(local_4), object});
    }
    GT_LOCAL(u32, slot_8, 8u);     // s7
    GT_LOCAL(u32, scratch, 0xCu);  // s4
    hArray_new_object(game, &slot_8);
    if (count != 0u) {
        u32 index = 0u;  // s3
        do {
            object = pair_value->f0;
            if (object == 0u) gt_core_null_object_check(game);
            {
                const Ptr<Object_0883FB1C_vtable> vtable = object->method_table;
                const u32 function = vtable->f84;
                call_pointer(game, function, {address_of(scratch), object, index});
            }
            const u32 key = get_tuner_for_slot(game, 1u, address_of(scratch));
            String_from_text(game, frame.at(0x10u), key, frame.at(2u));
            const Ptr<Object_08838DA8_1> listed = local_4;  // a0
            Ptr<Object_08838DA8_1> candidate = word(game, frame.at(0x10u));  // s2
            Ptr<Object_0883FB1C_listed_length> listed_length = word(game, listed - 0xCu);       // s1
            put(game, frame.at(0x14u), listed_length);
            u32 candidate_length = word(game, candidate - 0xCu);  // s0
            const Ptr<Object_0883FB1C_shorter> shorter = (candidate_length < listed_length) ? frame.at(0x18u) : frame.at(0x14u);  // a3 (movz)
            put(game, frame.at(0x18u), candidate_length);
            const u32 answer = gt_libc_memcmp(game, listed, candidate, shorter->length);
            if (answer == 0u) {
                const Ptr<Object_0883FB1C_listed_length> previous_length = listed_length;
                listed_length = slot_8;  // s1 (the delay slot loads it on both paths)
                if (previous_length == candidate_length) {
                    if (listed_length == 0u) gt_core_null_object_check(game);
                    const Ptr<Object_08B8A03C> entry = address_of(listed_length->f14);  // s0
                    Ptr<Object_08B859C4_1> end = entry->end;
                    const u32 limit = entry->capacity;
                    if (end == limit) {
                        insert_into_holder_vector(game, entry, listed_length->f14.end, &scratch);
                    } else {
                        if (end != 0u) {
                            Holder_copy_3(game, end, &scratch);
                            end = entry->end;
                        }
                        entry->end = end + 4u;
                    }
                    candidate = word(game, frame.at(0x10u));
                }
            }
            const u32 header = candidate - 0xCu;  // s0
            if (header != kEmptyString) {
                const u32 references = exchange_and_add(game, candidate - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) String_free_block(game, header);
            }
            ++index;
            gt_core_holder_destroy(game, &scratch);
        } while (count != index);
    }
    const u32 saved_out = word(game, frame.at(0x20u));
    if (saved_out != address_of(slot_8)) gt_core_holder_reset(game, saved_out, slot_8);
    gt_core_holder_destroy(game, &slot_8);
    release_string(game, local_4, kEmptyString, frame.at(0u), 0x08B8542Cu);
}

} // namespace gt::game
