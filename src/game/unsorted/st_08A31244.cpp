// Structured rewrites of functions from 08A31244 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A31244 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (header 12 bytes before) and frees it on the last one.
static void release_text_583(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
} // namespace

} // namespace st_08A31244
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A31244;

// Constructs the object: base constructor, vtable 0x08CD1B20, the member at +0x18 built and +0x14, +0x1C, +0x20 cleared.
static u32 construct_583(Game &game, u32 object) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, object);
    constexpr u32 vtable = methods_of_mThread;
    put(game, object, vtable);
    put(game, object + 0x14u, 0u);
    result = Holder_copy_2(game, object + 0x18u, &g_empty_holder);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x1Cu, 0u);
    return result;
}

// Assigns to the string holder `out` a text made of the 6 bytes 0x08B31C14 reads and/or the object the holder at a2 answers
// (only when flag a1 > 0). Without the bytes: an object made from 0, or the fixed text at 0x08C8E67C.
GT_FUNCTION(0x08A31244u, MNetworkInterface_getMacAddress, Void, (Game &game, u32 out, s32 flag, Ptr<Object_08A31244_2> source_slot)) {
    GT_SHARED_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    u32 object = 0u;
    if (flag > 0) {
        const u32 source = source_slot->mac_address;
        if (source == 0u) gt_core_null_object_check(game);
        object = call_virtual(game, source, 0x30u, {source}).v0;
    }
    const u32 bytes = frame.at(0x2Cu);
    for (u32 i = 0u; i < 6u; ++i) put8(game, bytes + i, 0u);
    if (Class_08CDA730_get_mac_address(game, &g_network_manager, bytes, 6u) != 0u) {
        if (object != 0u) {
            u64 value = 0u;
            for (u32 i = 0u; i < 6u; ++i) value = (value | u8_at(game, bytes + i)) << 8;
            GT_LOCAL(u32, made, 0x28u);
            adhoc_new_long_object(game, &made, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
            if (out != address_of(made)) gt_core_holder_reset(game, out, made);
            gt_core_holder_destroy(game, &made);
            return;
        }
        GT_LOCAL(u8, buffer, 0x32u);
        gt_libc_memset(game, &buffer, 0u, 0x12u);
        const u32 byte0 = u8_at(game, bytes);
        const u32 byte1 = u8_at(game, bytes + 1u);
        const u32 byte2 = u8_at(game, bytes + 2u);
        const u32 byte3 = u8_at(game, bytes + 3u);
        const u32 byte4 = u8_at(game, bytes + 4u);
        const u32 byte5 = u8_at(game, bytes + 5u);
        local_0 = byte5;  // ninth argument
        gt_libc_snprintf(game, address_of(buffer), 0x12u, text_08CAC968, byte0, byte1, byte2, byte3, byte4);
        GT_LOCAL(u32, text, 0x20u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), &buffer, frame.at(0x13u));
        GT_LOCAL(u32, made, 0x24u);
        StringObject_make(game, &made, &text);
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        release_text_583(game.rt, game.ctx, text, frame.at(0x11u));
        return;
    }
    if (object != 0u) {
        GT_LOCAL(u32, made, 0x1Cu);
        adhoc_new_long_object(game, &made, 0u, 0u, 0u);
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return;
    }
    GT_LOCAL(u32, text, 0x14u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), table_network_interface_default_text, frame.at(0x12u));
    GT_LOCAL(u32, made, 0x18u);
    StringObject_make(game, &made, &text);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, &made);
    release_text_583(game.rt, game.ctx, text, frame.at(0x10u));
}

// Constructor of the object in a0: base constructor, vtable 0x08CB8AC8, the member at +0x14, the one at +0x18 built from it.
GT_FUNCTION(0x08A32B74u, mXml_construct_2, Word, (Game &game, Ptr<Object_08A32B74> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    constexpr u32 vtable = methods_of_mXml;
    object->f0 = vtable;
    mDomNode_new_object(game, address_of(object->dom_node));
    const u32 result = construct_mxml_member(game, object + 0x18u, address_of(object->dom_node));
    object->f42C = 0u;
    return result;
}

// Pops the stack whose end pointer is at object+0x40C: if 0x08A3233C answers a text, the top element's object gets it at +0x44.
// Then clears the object's state (+0, +4, +8) and destroys the removed holder.
GT_FUNCTION(0x08A32F9Cu, pop_stack_entry, Word, (Game &game, Ptr<Object_08A3233C> object)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A32F9C_end_slot> end_slot = address_of(object->end_slot);
    const u32 answer = func_08A3233C(game, object);
    if (answer != 0u) {
        GT_LOCAL(u32, holder, 8u);
        func_08A40C24(game, address_of(holder), end_slot->end - 4u);
        const Ptr<Object_08A32F9C_element> element = holder;
        if (element == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 4u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), answer, frame.at(0x1u));
        String_assign(game, address_of(element->text), &text);
        release_text_583(game.rt, game.ctx, text, frame.at(0x0u));
        gt_core_holder_destroy(game, &holder);
    }
    object->f0 = 0u;
    object->f8 = 0u;
    object->count = 0u;
    const Ptr<u32> end = end_slot->end - 4u;
    end_slot->end = end;
    return gt_core_holder_destroy(game, end);
}

// Builds `out` (a0) with 0x08A76AB4 and hands it with the source (a1) to 0x08A33558.
GT_FUNCTION(0x08A33604u, mTime_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    mTime_take_or_empty(game, out, source);
}

// When the count a2 is positive: converts the 64-bit value the object at *a3 answers (virtual +0x40) with 0x08B1B740, builds an
// object from the value a1 and stores the two words at its +0x14 and +0x18.
GT_FUNCTION(0x08A33644u, MTime_setBySecond, Void, (Game &game, u32, u32 value, s32 count, Ptr<Object_08A33644_3> source_slot)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 source = source_slot->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, source, 0x40u, {source});
    const u32 raw_low = both.v0;
    const u32 raw_high = both.v1;
    const u64 converted = convert_seconds_to_date_time(game, raw_low, raw_high);
    const u32 low = static_cast<u32>(converted);
    const u32 high = static_cast<u32>(converted >> 32);
    put(game, frame.at(0x4u), low);
    put(game, frame.at(0x8u), high);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    const u32 holder = frame.at(0x0u);
    mTime_holder_from(game, holder, value);
    const Ptr<Object_08A33644_made> made = word(game, holder);
    if (made == 0u) gt_core_null_object_check(game);
    const u32 second = word(game, frame.at(0x8u));
    const u32 first = word(game, frame.at(0x4u));
    made->seconds_high = second;
    made->seconds_low = first;
    gt_core_holder_destroy(game, holder);
}

// After 0x08B2E924, passes a temporary holder to the object's virtual +0xCC (with two zeroes) and destroys it.
GT_FUNCTION(0x08A340DCu, call_method_with_empty_holder, Word, (Game &game, Ptr<Object_08A340DC> object)) {
    GT_FRAME(0x20u);
    func_08B2E924(game);
    GT_LOCAL(u32, holder, 0u);
    Holder_make_empty(game, address_of(holder));
    const Ptr<Object_08A340DC_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    call_address(game, method, {object, address_of(holder), 0u, 0u});
    return gt_core_holder_destroy(game, &holder);
}

// Constructor of the object in a0 (vtable 0x08CD1B20); same code as 0x08A342CC.
GT_FUNCTION(0x08A34280u, func_08A34280, Word, (Game &game, Ptr<Object_08A34280> object)) {
    return construct_583(game, object);
}

// Constructor of the object in a0: vtable 0x08CD1B20, the member at +0x18 built, +0x14, +0x1C and +0x20 cleared.
GT_FUNCTION(0x08A342CCu, mThread_construct, Void, (Game &game, Ptr<Object_08A34280> object)) {
    construct_583(game, object);
}

// Destructor of the object in a0: passes the member at +0x14 (if set) to 0x08B2E28C, destroys +0x18, then the base destructor.
GT_FUNCTION(0x08A34B04u, mThread_destroy, Word, (Game &game, Ptr<mThread> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f14;
        constexpr u32 vtable = methods_of_mThread;
        object->method_table = vtable;
        if (member != 0u) destroy_and_delete_thread(game, member);
        gt_core_holder_destroy(game, address_of(object->core_holder));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Deleting destructor of the object in a0: as 0x08A34B04, then hands the 0x24-byte object to 0x08A5BC54 (kind 4).
GT_FUNCTION(0x08A34B50u, mThread_destroy_and_free, Void, (Game &game, Ptr<mThread> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f14;
        constexpr u32 vtable = methods_of_mThread;
        object->method_table = vtable;
        if (member != 0u) destroy_and_delete_thread(game, member);
        gt_core_holder_destroy(game, address_of(object->core_holder));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
    }
    free_memory(game, object);
}

// Replaces the object held at a0+0x20: releases the old one and, for an owner a1 that 0x08ABC430 accepts, creates a new one
// set up with the three floats f12, f13, f14.
GT_FUNCTION(0x08A34DBCu, replace_held_sound, Void, (Game &game, Ptr<mSound> self, u32 owner, float first, float second, float third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08ABBEF8> old = word(game, self + 0x20u);
    if (old != 0u) {
        set_held_object_flag(game, old, 0u);
        put(game, self + 0x20u, 0u);
    }
    if (owner == 0u) return;
    if (get_values_for_key(game, owner, &local_0, &local_4) == 0u) return;
    const Ptr<Object_08ABBEF8> object = get_voice_from_holder(game, local_0, local_4);
    if (object == 0u) return;
    set_volume(game, pointer_cast<Object_08ABBFAC>(object), first);
    set_pan(game, pointer_cast<Object_08ABBF54>(object), second, 1.0f);
    set_pitch(game, pointer_cast<Object_08ABBF80>(object), third);
    start_voice_playback(game, object);
    put(game, self + 0x20u, object);
}

// Runs the member at a0+0x18 through 0x08A3A788, running the null-object check first when it is null.
GT_FUNCTION(0x08A34F08u, is_playing_2, Word, (Game &game, Ptr<Object_08A34F08> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A3A788> member = object->f18;
    if (member == 0u) gt_core_null_object_check(game);
    return is_playing(game, member);
}

} // namespace gt::game
