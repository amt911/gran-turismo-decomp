// Structured rewrites of functions from 0883A49C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// One-shot shutdown: if the global flag at 0x08CE2C20 is set, calls 0x08930908 and 0x08930910 and clears the flag.
// v0 is the flag byte (unchanged when clear; 0x08930910's result when set).
GT_FUNCTION(0x0883A49Cu, MSpecDB_unloadMenuInfo, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kFlag = &g_menu_info_is_loaded;
    GT_FRAME(0x10u);
    const u32 flag = u8_at(game, kFlag);
    if (flag != 0u) {
        func_08930908(game);
        result = func_08930910(game);
        put8(game, kFlag, 0u);
    } else {
        return flag;
    }
    return result;
}

// destination (a0) is a holder slot, count (a1) a positive count, key (a2) a lookup key: builds an integer object for the
// price of `key` (through 0x0883B848 and guest::get_car_sell_price) and moves it into the destination holder.
GT_FUNCTION(0x0883D988u, MSpecDB_getCarSellPrice, Void, (Game &game, u32 destination, s32 count, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count > 0) {
        const u64 pair = get_code_from_value(game, key);
        const u32 value = SpecDB_get_car_sell_price(game, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
        adhoc_new_integer_object(game, address_of(local_0), value);
        if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

// Copy-constructs `out` (a0) from `source` (a1) with the 0x08CF6ED8 constructor and then tail-calls 0x08841808(out, source).
GT_FUNCTION(0x088418B4u, mReplayInfo_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    Holder_copy(game, out, &g_empty_holder);
    frame.close();
    mReplayInfo_take_or_empty(game, out, source);
}

// Sets the vtable of self (a0) to 0x08CBD678, destroys and clears the owned object at self+0x18 (passing the word at
// self+0x14), then tail-calls 0x08A780B0(self). v0 is 0x08CBD678 when there was nothing to destroy.
GT_FUNCTION(0x08845A78u, mGameCondition_destroy_2, Word, (Game &game, Ptr<mGameCondition> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mGameCondition;
        const Ptr<Object_08845A78_owned> owned = pointer_cast<Object_08845A78_owned>(self->member.f4);
        if (owned != 0u) {
            call_pointer(game, *owned->method_table, {owned, self->member.f0});
            self->member.f4 = 0u;
            self->member.f0 = 0u;
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// self (a0), holder (a1) a pointer to an object pointer: builds a name object (0x08C9D04C) and calls the object's
// virtual +0x9C with it (sp+0x18); if the type the result reports (virtual +0x3C) equals 0x088D47E4, builds a second
// name (0x08C9D054), calls +0x9C again (sp+0x1C) and passes its virtual +0xDC(0) to 0x088D5588 on 0x08846E50(self).
GT_FUNCTION(0x0884C244u, mRaceParameter_deserialize_from_map, Word, (Game &game, Ptr<mRaceParameter> self, Ptr<Object_0884C244_1> holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<Object_0884C244_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 fill = object->method_table->f9C;
    Symbol_from_text(game, &local_8, text_08C9D04C);
    const Ptr<hSymbol> created = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(created));
    created->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(created->symbol_value), &local_8.symbol);
    local_C = created;
    Holder_copy(game, &local_14, address_of(local_C));
    Symbol_release(game, &local_8.symbol);
    call_pointer(game, fill, {address_of(local_18), object, address_of(local_14)});
    gt_core_holder_destroy(game, &local_14);
    const u32 type_holder = local_18;
    if (type_holder == 0u) gt_core_null_object_check(game);
    const u32 type = call_virtual(game, type_holder, 0x3Cu, {type_holder}).v0;
    const u32 expected = func_088D47E4(game);
    if (type == expected) {
        const Ptr<Object_0884C244_object> second = holder->f0;
        if (second == 0u) gt_core_null_object_check(game);
        const u32 fill2 = second->method_table->f9C;
        Symbol_from_text(game, &local_0, text_08C9D054);
        const Ptr<hSymbol> created2 = allocate_memory(game, 0x18u, 4u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(created2));
        created2->method_table = pointer_cast<u8>(methods_of_hSymbol);
        Symbol_copy(game, address_of(created2->symbol_value), &local_0.symbol);
        local_4 = created2;
        Holder_copy(game, &local_10, address_of(local_4));
        Symbol_release(game, &local_0.symbol);
        call_pointer(game, fill2, {address_of(local_1C), second, address_of(local_10)});
        gt_core_holder_destroy(game, &local_10);
        const Ptr<Object_088D5588> destination = func_08846E50(game, pointer_cast<Object_08846E50>(self));
        const u32 source_holder = local_1C;
        if (source_holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088D5588_1> source = call_virtual(game, source_holder, 0xDCu, {source_holder, 0u}).v0;
        unpack_from_buffer(game, destination, source);
        gt_core_holder_destroy(game, &local_1C);
    }
    return gt_core_holder_destroy(game, &local_18);
}

// Constructor: 0x08A76ACC(self, a1, a2, a3); sets vtable 0x08CBD348, +0x18 = a2, +0x1C = a3, half +0x20 = t0, half +0x22 = 0.
GT_FUNCTION(0x0884C52Cu, mCarThin_construct_5, Word, (Game &game, Ptr<mCarThin> self, u32 first, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCarThin;
    self->f18 = second;
    self->f1C = third;
    self->f20 = fourth;
    self->f22 = 0u;
    return methods_of_mCarThin;
}

// Constructor: 0x08A76ACC(self); sets vtable 0x08CBD348, +0x18 = a2, +0x1C = a3, half +0x20 = t0, half +0x22 = t1.
GT_FUNCTION(0x0884C5F4u, mCarThin_construct_6, Word, (Game &game, Ptr<mCarThin> self, u32, u32 second, u32 third, u32 fourth, u32 fifth)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f22 = fifth;
    self->method_table = methods_of_mCarThin;
    self->f18 = second;
    self->f1C = third;
    self->f20 = fourth;
    return methods_of_mCarThin;
}

// Allocates a 0x28-byte record, fills it with 0x0884C590(record, a1, a2, a3, t0), stores it in the stack word and hands
// that word to 0x08A76AB4(object, &word).
GT_FUNCTION(0x0884CB98u, assign_new_car_thin, Word, (Game &game, Ptr<u32> object, u32, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x30u);
    const Ptr<mCarThin> record = allocate_memory(game, 0x28u, 4u);
    mCarThin_construct_2(game, record, 4u, second, third, fourth);
    put(game, frame.at(0u), record);
    return Holder_copy(game, object, frame.at(0u));
}

// a0 and a1 (a slot) go to 0x0884D3D8 to get a container; the object in the slot (assert 0x08C9D158 when null) gives
// its virtual +0xDC(object, 0), and the pair (container, that value) is tail-called to 0x088972BC.
GT_FUNCTION(0x0884D550u, mCarDriverParameter_load_from_script_buffer, Word, (Game &game, Ptr<mCarDriverParameter> first, Ptr<Object_0884D550_1> slot)) {
    u32 container;
    u32 value;
    {
        GT_FRAME(0x10u);
        container = func_0884D3D8(game, pointer_cast<Object_0884D3D8>(first));
        const u32 object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    }
    return load_from_buffer(game, container, value);
}

// Copy-constructs `out` (a0) from `source` (a1) with the 0x08CF6ED8 constructor and then tail-calls 0x08858784(out, source).
GT_FUNCTION(0x08858830u, mCarObject_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    Holder_copy(game, out, &g_empty_holder);
    frame.close();
    mCarObject_take_or_empty(game, out, source);
}

// Locks the member at self+8 (guest::heap_lock), calls 0x088619A8(word(self+4), vtable+0x7C, +0x80, +0x84, and the word at
// vtable+0x88 when the byte at vtable+0x19 is set, else 0), unlocks the member and returns that call's result.
GT_FUNCTION(0x0885BDA8u, join_race_under_lock, Word, (Game &game, Ptr<Object_0885BDA8> self)) {
    GT_FRAME(0x10u);
    const u32 member = self + 8u;
    gt_libc_page_heap_heap_lock(game, member);
    const Ptr<Object_0885BDA8_vtable> vtable = self->f0;
    const Ptr<Object_08844478_1> fifth = vtable->has_extra != 0u ? Ptr<Object_08844478_1>(vtable->extra) : nullptr;
    const u32 result = join_race_session(game, self->organizer, vtable->race_parameter, vtable->game_condition, vtable->gadget_condition, fifth);
    gt_libc_page_heap_heap_unlock(game, member);
    return result;
}

} // namespace gt::game
