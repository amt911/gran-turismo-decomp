// Functions from 08A30000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Reads up to 16 member records (0x98 bytes each) of the ad hoc matching, stores four fields of each (64-bit id, text, integer, bool)
// in a new object per member through its names, and assigns the list to `result`. Returns the count when there is no member.
GT_FUNCTION(0x08A3013Cu, MPDINetwork_getAdHocMatchingMemberList, Word, (Game &game, u32 result)) {
    GT_FRAME(0xA00u);
    const u32 base = frame.at(0u);
    const Ptr<Object_08B2F44C> matching = func_08B09A04(game, g_pdi_network);
    const u32 count = get_member_list(game, matching, base + 0x20u, 0x10u, 1u, 1u);
    if (static_cast<s32>(count) <= 0) return count;
    const Ptr<u32> list = base + 0x1Cu;
    ArrayObject_make(game, list, count);

    const u32 last = count - 1u;
    Frame entries_frame(game, (last * 4u + 0x22u) & ~0xFu);
    const u32 entries = entries_frame.at(0u);
    if (last != 0xFFFFFFFFu) {
        for (u32 i = 0u; i < count; ++i) func_08A6BA44(game, entries + i * 4u);
    }

    const Ptr<u32> boolean_value = base + 8u;
    const Ptr<u32> element_value = base + 4u;
    u32 index = 0u;
    do {
        const u32 offset = index * 4u;
        const Ptr<u32> entry = entries + offset;
        const Ptr<Object_08A3013C_record> record = base + 0x20u + index * 0x98u;

        const u32 id_member = get_or_insert_value_by_text(game, entry, text_08CAC7BC);
        const Ptr<u32> id_value = base + 0x18u;
        adhoc_new_long_object(game, id_value, 0u, record->f0, record->f4);
        if (id_member != id_value) gt_core_holder_reset(game, id_member, *id_value);
        gt_core_holder_destroy(game, id_value);

        const u32 name_member = get_or_insert_value_by_text(game, entry, text_08CAC7C4);
        const Ptr<Object_08A3013C_text> text = base + 0x10u;
        const Ptr<u32> name_value = base + 0x14u;
        String_from_text(game, pointer_cast<Object_08B85EB8>(text), record + 0x10u, base + 1u);
        StringObject_make(game, name_value, pointer_cast<u32>(text));
        if (name_member != name_value) gt_core_holder_reset(game, name_member, *name_value);
        gt_core_holder_destroy(game, name_value);

        const u32 characters = text->character_count;
        const u32 string_header = characters - 0xCu;
        if (string_header != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, string_header);
        }

        const u32 number_member = get_or_insert_value_by_text(game, entry, text_08CAC7D0);
        const Ptr<u32> number_value = base + 0x0Cu;
        adhoc_new_integer_object(game, number_value, record->f8);
        if (number_member != number_value) gt_core_holder_reset(game, number_member, *number_value);
        gt_core_holder_destroy(game, number_value);

        const u32 flag_member = get_or_insert_value_by_text(game, entry, text_08CAC7D8);
        adhoc_new_bool_object(game, boolean_value, record->boolean_value);
        if (flag_member != boolean_value) gt_core_holder_reset(game, flag_member, *boolean_value);
        gt_core_holder_destroy(game, boolean_value);

        const Ptr<Object_0881B068> holder = *list;
        const u32 element = holder->interface_objects[1u].begin + offset;
        Holder_copy_3(game, element_value, entry);
        if (element != element_value) gt_core_holder_reset(game, element, *element_value);
        gt_core_holder_destroy(game, element_value);

        ++index;
    } while (index != count);

    if (result != list) gt_core_holder_reset(game, result, *list);
    const u32 end = entries + last * 4u + 4u;
    if (entries != end) {
        u32 at = end - 4u;
        while (true) {
            gt_core_holder_destroy(game, at);
            if (entries == at) break;
            at -= 4u;
        }
    }
    return gt_core_holder_destroy(game, list);
}

// Builds an object describing the ad-hoc matching object held at *holder_pointer (name looked up in the engine) and stores it in the
// shared holder `out`. Nothing is done when count is not positive or the lookup fails.
GT_FUNCTION(0x08A30594u, MPDINetwork_getAdHocMatchingSharedObject, Void, (Game &game, u32 out, u32, u32 count, Ptr<Object_08A30594_3> holder_pointer)) {
    GT_FRAME(0x200u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u8, local_D8, 0xD8u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08B2F44C> engine = func_08B09A04(game, g_pdi_network);
    const u32 holder = holder_pointer->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 name = call_virtual(game, holder, 0x3Cu, {holder}).v0;
    if (copy_entry_by_index(game, engine, name, frame.at(0x30u)) == 0u) return;
    GT_LOCAL(u32, builder, 0x28u);
    func_08A6BA44(game, &builder);

    const auto store_member = [&game](u32 slot, Ptr<u32> temporary) {
        if (slot != temporary) gt_core_holder_reset(game, slot, *temporary);
        gt_core_holder_destroy(game, temporary);
    };

    u32 slot = get_or_insert_value_by_text(game, &builder, text_08CAC7EC);
    adhoc_new_integer_object(game, address_of(local_24), word(game, frame.at(0x30u)));
    store_member(slot, &local_24);

    const u32 nickname = word(game, frame.at(0x34u));  // reloaded at each use, as the original does
    if (nickname != 0u) {
        slot = get_or_insert_value_by_text(game, &builder, text_08CAC7F0);
        make_holder_from_source(game, address_of(local_20), &local_D8, word(game, frame.at(0x34u)), 0x10u);
        store_member(slot, &local_20);
    } else {
        slot = get_or_insert_value_by_text(game, &builder, text_08CAC7F0);
        Holder_copy_2(game, address_of(local_1C), &g_empty_holder);
        store_member(slot, &local_1C);
    }

    slot = get_or_insert_value_by_text(game, &builder, text_08CAC7F8);
    adhoc_new_integer_object(game, address_of(local_18), word(game, frame.at(0x34u)));
    store_member(slot, &local_18);

    slot = get_or_insert_value_by_text(game, &builder, text_08CAC800);
    GT_LOCAL(u32, made, 0x10u);
    GT_LOCAL(u32, part, 0x14u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&made), frame.at(0x48u), frame.at(1u));
    StringObject_make(game, &part, &made);
    store_member(slot, &part);
    const u32 data = made;
    if (data - 0xCu != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, data - 0xCu);
    }

    slot = get_or_insert_value_by_text(game, &builder, text_08CAC80C);
    adhoc_new_long_object(game, &local_C, 0u, word(game, frame.at(0x38u)), word(game, frame.at(0x3Cu)));
    store_member(slot, &local_C);

    slot = get_or_insert_value_by_text(game, &builder, text_08CAC820);
    new_long_holder_from_words(game, &local_8, 0u, word(game, frame.at(0xD0u)), word(game, frame.at(0xD4u)));
    store_member(slot, &local_8);

    GT_LOCAL(u32, copy, 4u);
    Holder_copy_3(game, address_of(copy), &builder);
    if (out != address_of(copy)) gt_core_holder_reset(game, out, copy);
    gt_core_holder_destroy(game, &copy);
    gt_core_holder_destroy(game, &builder);
}

GT_FUNCTION(0x08A308C0u, MPDINetwork_isAdHocMatchingRunning, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const Ptr<Object_08A308C0_record> record = func_08B09A04(game, g_pdi_network);
    adhoc_new_bool_object(game, address_of(slot), ~record->stopped >> 31);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A30D18u, MNetworkInterface_isCableConnected, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_bool_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A30E48u, MNetworkInterface_isWirelessSwitchOn, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 value = Class_08CDA730_is_wlan_switch_on(game);
    adhoc_new_bool_object(game, address_of(sp), value);
    if (slot != address_of(sp)) gt_core_holder_reset(game, slot, sp);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A30EE0u, MNetworkInterface_getUPnPConfig, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_bool_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// --- 0x08A30F24 (frame 0x70): a0 = a scope object (compared with the frame slot 0x2C). Looks a name up in a table (0x08B31D40); the three members of the
// record at +0x14 of the object built at sp + 0x2C get a flag/string pair (found) or empty values (not found), each assigned through a frame temporary.
GT_FUNCTION(0x08A30F24u, MNetworkInterface_getProxy, Word, (Game &game, u32 scope)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(Object_08B85EB8, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08B85EB8, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    local_4 = 0u;
    local_28 = 0u;
    const u32 found = Class_08CDA730_get_proxy(game, &g_network_manager, &local_4, frame.at(0x30), 0x20u, &local_28);
    ArrayObject_make(game, &local_2C, 3u);
    // assignment of a member through a frame temporary
    auto assign = [&](u32 member, u32 slot, auto &&fill) {
        fill();
        if (member != frame.at(slot)) gt_core_holder_reset(game, member, word(game, frame.at(slot)));
    };
    // drop one reference of the string whose data pointer is on the frame
    auto release_string = [&](u32 slot, u32 free_argument) {
        const u32 data = word(game, frame.at(slot));
        const u32 header = data - 0xCu;
        if (header != &g_empty_string_sentinel) {
            const u32 refs = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
            if (!(static_cast<s32>(refs) > 0)) String_free_block(game, header);
        }
    };
    u32 last_slot;
    if (found != 0u) {
        const u32 flag = local_4;
        const u32 first_member = word(game, local_2C + 0x14u);
        assign(first_member, 0x24u, [&] { adhoc_new_bool_object(game, address_of(local_24), flag); });
        gt_core_holder_destroy(game, &local_24);
        const Ptr<Object_08A30F24_record> record = local_2C;
        const u32 flag_again = local_4;
        const u32 second_member = record->proxy + 4u;
        const u32 text = flag_again != 0u ? frame.at(0x30) : table_network_interface_default_text.address;
        assign(second_member, 0x20u, [&] {
            String_from_text(game, &local_1C, text, frame.at(3));
            StringObject_make(game, &local_20, pointer_cast<u32>(&local_1C));
        });
        gt_core_holder_destroy(game, &local_20);
        release_string(0x1Cu, frame.at(1));
        const u32 flag_last = local_4;
        const u32 last_value = local_28;
        const u32 third_member = word(game, local_2C + 0x14u) + 8u;
        assign(third_member, 0x18u, [&] { adhoc_new_integer_object(game, frame.at(0x18), flag_last == 0u ? 0u : last_value); });
        last_slot = 0x18u;
    } else {
        const u32 first_member = word(game, local_2C + 0x14u);
        assign(first_member, 0x14u, [&] { adhoc_new_bool_object(game, address_of(local_14), 0u); });
        gt_core_holder_destroy(game, &local_14);
        const u32 second_member = word(game, local_2C + 0x14u) + 4u;
        assign(second_member, 0x10u, [&] {
            String_from_text(game, &local_C, table_network_interface_default_text, frame.at(2));
            StringObject_make(game, &local_10, pointer_cast<u32>(&local_C));
        });
        gt_core_holder_destroy(game, &local_10);
        release_string(0xCu, frame.at(0));
        const u32 third_member = word(game, local_2C + 0x14u) + 8u;
        assign(third_member, 0x08u, [&] { adhoc_new_integer_object(game, frame.at(0x08), 0u); });
        last_slot = 0x08u;
    }
    gt_core_holder_destroy(game, frame.at(last_slot));
    if (scope != address_of(local_2C)) gt_core_holder_reset(game, scope, local_2C);
    return gt_core_holder_destroy(game, &local_2C);
}

GT_FUNCTION(0x08A315F0u, mHttp3_the_class, Word, (Game &game)) {
    return g_m_http3_class;
}

GT_FUNCTION(0x08A315FCu, mHttp3_holder_class, Word, (Game &game)) {
    return mHttp3_the_class(game);
}

GT_FUNCTION(0x08A31604u, mHttp3_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_http3_class = result;
    return result;
}

GT_FUNCTION(0x08A31628u, mHttp3_forget_class, Word, (Game &game)) {
    g_m_http3_class = 0u;
    return ((data_http3_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A31634u, mHttp3_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_http3_class_record, text_08CAC9CC, 0x1Cu, 0x08A31604u, 0x08A31CB0u, 0x08A31628u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A31690u, mHttp3_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A31690_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mHttp3_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A316FCu, func_08A316FC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A31704u, func_08A31704, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3170Cu, func_08A3170C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A31714u, func_08A31714, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// 0x08A317C8: jal 0x08A76AB4(output, 0x08CF6ED8); then tail 0x08A3171C(output, a1).
GT_FUNCTION(0x08A317C8u, mHttp3_holder_from, Word, (Game &game, Ptr<u32> output, u32 a1)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, output, &g_empty_holder);
    }
    return mHttp3_take_or_empty(game, output, a1);
}

// 0x08A31808 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A3171C(a0, a1).
GT_FUNCTION(0x08A31808u, mHttp3_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mHttp3_take_or_empty(game, object, second);
}

GT_FUNCTION(0x08A31880u, mHttp3_construct, Void, (Game &game, Ptr<mHttp3> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mHttp3;
    }
    self->f18 = 0u;
    self->f14 = 0u;
}

GT_FUNCTION(0x08A31908u, mHttp3_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mHttp3> object = allocate_memory(game, 0x1Cu, 0x4u);
    mHttp3_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A31A88u, mHttp3_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mHttp3_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A31AC8u, MHttp3_init, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        adhoc_new_integer_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A31CBCu, mNetworkPlatform_the_class, Word, (Game &game)) {
    return g_m_network_platform_class;
}

GT_FUNCTION(0x08A31CC8u, mNetworkPlatform_holder_class, Word, (Game &game)) {
    return mNetworkPlatform_the_class(game);
}

GT_FUNCTION(0x08A31CD0u, mNetworkPlatform_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_network_platform_class = result;
    return result;
}

GT_FUNCTION(0x08A31CF4u, mNetworkPlatform_forget_class, Word, (Game &game)) {
    g_m_network_platform_class = 0u;
    return ((data_network_platform_class_id) & 0xFFFF0000u);
}

// 0x08A31D00: 0x08A76ACC(a0) then the vtable 0x08CD15D0 at +0.
GT_FUNCTION(0x08A31D00u, mNetworkPlatform_construct_2, Word, (Game &game, Ptr<mNetworkPlatform> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mNetworkPlatform;
    return methods_of_mNetworkPlatform;
}

GT_FUNCTION(0x08A31D30u, mNetworkPlatform_construct, Void, (Game &game, Ptr<mNetworkPlatform> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mNetworkPlatform;
}

GT_FUNCTION(0x08A31D60u, func_08A31D60, Void, (Game &)) {
}

GT_FUNCTION(0x08A31D68u, mNetworkPlatform_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_network_platform_class_record, text_08CACACC, 0x14u, 0x08A31CD0u, 0x08A320B8u, 0x08A31CF4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A31DC4u, mNetworkPlatform_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A31DC4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mNetworkPlatform_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A31EDCu, func_08A31EDC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A31EE4u, func_08A31EE4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A31EECu, func_08A31EEC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A31EF4u, func_08A31EF4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A31EFCu, mNetworkPlatform_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mNetworkPlatform_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A31F3Cu, mNetworkPlatform_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mNetworkPlatform_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A31F7Cu, func_08A31F7C, Word, (Game &game, Ptr<mNetworkPlatform> self)) {
    self->method_table = methods_of_mNetworkPlatform;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A31F8Cu, mNetworkPlatform_destroy, Word, (Game &game, Ptr<mNetworkPlatform> self)) {
    self->method_table = methods_of_mNetworkPlatform;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A31F9Cu, mNetworkPlatform_destroy_and_free, Void, (Game &game, Ptr<mNetworkPlatform> self)) {
    self->method_table = methods_of_mNetworkPlatform;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// get_network_platform_instance with other constants:
GT_FUNCTION(0x08A320C4u, get_network_platform_holder, Word, (Game &game, Ptr<u32> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (g_network_platform_instance == 0u) {
        const Ptr<mNetworkPlatform> created = allocate_memory(game, 0x14u, 0x4u);
        mNetworkPlatform_construct(game, created);
        g_network_platform_instance = created;
        gt_core_object_retain(game, created);
        acquire_initialized_instance(game, address_of(local_0));
        const Ptr<Object_08A9BACC> first = local_0;
        if (first == 0u) gt_core_null_object_check(game);
        append_node_locked(game, first, 0x08C1AA80u);
        gt_core_holder_destroy(game, &local_0);
    }
    put(game, frame.at(4u), g_network_platform_instance);
    return Holder_copy(game, destination, frame.at(4u));
}

// 0x08A32174 (a0 = the destination): the global at 0x08D77158 is created on first use (0x08A5BC20 of 0x14 bytes, 0x08A31D30 on it,
// stored, 0x08A5BA28, 0x08A9DD14 into a frame slot; that slot, when zero, gets 0x08A5BB7C with 0x08CACB38; 0x08A9BACC with 0x08C1AA80;
// then 0x08A5B9EC). Its word is then copied into a frame slot and 0x08A76AB4 answers with the destination.
GT_FUNCTION(0x08A32174u, get_network_platform_instance, Void, (Game &game, Ptr<u32> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (g_network_platform_instance == 0u) {
        const Ptr<mNetworkPlatform> created = allocate_memory(game, 0x14u, 0x4u);
        mNetworkPlatform_construct(game, created);
        g_network_platform_instance = created;
        gt_core_object_retain(game, created);
        acquire_initialized_instance(game, address_of(local_0));
        const Ptr<Object_08A9BACC> first = local_0;
        if (first == 0u) gt_core_null_object_check(game);
        append_node_locked(game, first, 0x08C1AA80u);
        gt_core_holder_destroy(game, &local_0);
    }
    put(game, frame.at(4u), g_network_platform_instance);
    Holder_copy(game, destination, frame.at(4u));
}

GT_FUNCTION(0x08A32224u, assign_network_platform_instance, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    get_network_platform_instance(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A32264u, mXml_the_class, Word, (Game &game)) {
    return g_m_xml_class;
}

GT_FUNCTION(0x08A32270u, mXml_holder_class, Word, (Game &game)) {
    return mXml_the_class(game);
}

GT_FUNCTION(0x08A32278u, mXml_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_xml_class = result;
    return result;
}

GT_FUNCTION(0x08A3229Cu, mXml_forget_class, Word, (Game &game)) {
    g_m_xml_class = 0u;
    return ((data_xml_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3233Cu, func_08A3233C, Word, (Game &game, Ptr<Object_08A3233C> self)) {
    const u32 value = static_cast<s32>(self->count) > 0 ? 1u : 0u;
    return value != 0u ? self + 8u : 0u;
}

// parse_document_with_callbacks(this, a, b) -> whether a fresh 3108-byte object (operator_new, Class_08CDAC58_construct_2(a, b)) kept
// at +0x42C, set up with +0x18 and the callbacks 0x08A32D14 / 0x08A32F9C / 0x08A32618 (func_08B51740),
// gets 0 from parse_markup_document; the object is then deleted (virtual +0x4) and +0x42C cleared.
GT_FUNCTION(0x08A32350u, parse_document_with_callbacks, Void, (Game &game, Ptr<Object_08A32350> self, u32 a, u32 b)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B51508> object = static_cast<u32>(operator_new(game, 3108u));
    (void)Class_08CDAC58_construct_2(game, object, a, b);
    self->f42C = object;
    (void)func_08B51740(game, object, self + 24u, 0x08A32D14u, 0x08A32F9Cu, 0x08A32618u);
    const bool done = parse_markup_document(game, self->f42C) == 0u;
    const Ptr<Object_08B51508> kept = self->f42C;
    if (kept != 0u) (void)call_slot(game, kept, 4u, {kept});
    self->f42C = 0u;
}

GT_FUNCTION(0x08A32404u, mXml_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_xml_class_record, text_08CACB74, 0x430u, 0x08A32278u, 0x08A32D08u, 0x08A3229Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A32460u, mXml_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A32460_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mXml_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A324CCu, func_08A324CC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A324D4u, func_08A324D4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A324DCu, func_08A324DC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A324E4u, func_08A324E4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A32598u, mXml_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mXml_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A325D8u, mXml_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mXml_take_or_empty(game, object, argument_value);
}

// append_text_holding_reference(this, source, length): a temporary holder (on the stack) is filled by func_08A40C24(holder, this[0x40C] - 4), append_to_text_buffer(this, source, length) runs and gt_core_holder_destroy(holder) destroys the holder;
// v0 is that last call's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08A32618u, append_text_holding_reference, Word, (Game &game, Ptr<Object_08A322A8> self, Ptr<u8> source, u32 length)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    func_08A40C24(game, address_of(local_0), self->f40C - 4u);
    append_to_text_buffer(game, self, source, length);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A327A4u, mXml_result, Void, (Game &game, u32 out, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mXml_holder_from(game, &local_0, a1);
    const Ptr<Object_08A327A4_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A40C24(game, frame.at(4u), address_of(object->f14));
    {
        u32 source = frame.at(4u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)gt_core_holder_destroy(game, &local_0);
}

// mXml_destroy_and_free(this): deleting destructor — vtable 0x08CB8AC8, the owned object +0x42C (virtual +0x4), the
// vector +0x420 (destroy_dom_holder_range, freed), the holder +0x14, base SlotObject_destroy, 1072 bytes.
GT_FUNCTION(0x08A32824u, mXml_destroy_and_free, Void, (Game &game, Ptr<mXml> self)) {
    self->method_table = methods_of_mXml;
    GT_FRAME(0x20u);
    const Ptr<Object_08A32824_owned> owned = self->owned_object;
    if (owned != 0u) (void)call_slot(game, owned, 4u, {owned});
    self->owned_object = 0u;
    (void)destroy_dom_holder_range(game, self->array.f0, self->array.f4, frame.at(0u));
    const u32 begin = self->array.f0;
    if (begin != 0u)
        (void)free_memory(game, begin);
    (void)gt_core_holder_destroy(game, address_of(self->dom_node));
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// 0x08A328D4 (a0 = self): stores its vtable, deletes the owned object at +0x42C through the vtable's slot 4, then
// clears the vector at +0x420 (the storage at +0x420 is released through 0x08B876E0 and 0x08A5BC54) and finishes
// with 0x08A5B9EC on +0x14 and 0x08A780B0 on self. v0 = the last call's answer.
GT_FUNCTION(0x08A328D4u, mXml_destroy_2, Word, (Game &game, Ptr<mXml> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mXml;
    const Ptr<Object_08A32824_owned> owned = self->owned_object;
    if (owned != 0u) {
        const Ptr<Object_08A328D4_vtable> vtable = owned->method_table;
        low_word_before(game, vtable); call_address(game, vtable->destroy_method, {owned});
    }
    self->owned_object = 0u;
    destroy_dom_holder_range(game, self->array.f0, self->array.f4, frame.at(0u));
    const u32 begin = self->array.f0;
    if (begin != 0u) free_memory(game, begin);
    gt_core_holder_destroy(game, address_of(self->dom_node));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A32974 (a0 = object): store the vtable, release a0+0x42C through its second virtual, free the
// a0+0x420 array, release a0+0x14 and call 0x08A780B0(a0); v0 = that last call's result.
GT_FUNCTION(0x08A32974u, mXml_destroy, Word, (Game &game, Ptr<mXml> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mXml;
    const Ptr<Object_08A32824_owned> inner = self->owned_object;
    if (inner != 0u) call_slot(game, inner, 4u, {inner});
    self->owned_object = 0u;
    const Ptr<Object_08A32974_array> array = address_of(self->array);
    destroy_dom_holder_range(game, array->f0, array->f4, frame.at(0));
    const u32 base = array->f0;
    if (base != 0u) free_memory(game, base);
    gt_core_holder_destroy(game, address_of(self->dom_node));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A32A40u, mXml_construct, Void, (Game &game, Ptr<mXml> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mXml;
    mDomNode_new_object(game, address_of(self->dom_node));
    construct_mxml_member(game, self + 0x18u, address_of(self->dom_node));
    self->owned_object = 0u;
}

GT_FUNCTION(0x08A32A94u, mXml_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mXml> object = allocate_memory(game, 0x430u, 0x4u);
    mXml_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A32AE4u, mXml_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mXml_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Fills a set from a list of key/value name pairs (0-terminated), then appends the finished entry to the vector at self+0x408
// and marks self ready.
GT_FUNCTION(0x08A32D14u, append_name_value_set, Word, (Game &game, Ptr<Object_08A32D14> self, u32 name, u32 pairs)) {
    GT_FRAME(0x60);
    const u32 sp = frame.at(0);
    const Ptr<Object_08A32D14_list> list = address_of(self->name_value_list);
    put(game, sp + 0x20, self);
    put(game, sp + 0x24, list);
    func_08A40C24(game, sp + 0x14, list->f4 - 4);
    mDomNode_new_object(game, sp + 0x18);
    const Ptr<mDomNode> set = word(game, sp + 0x14);
    if (set == 0) gt_core_null_object_check(game);
    const auto release = [&](Ptr<Object_08A32D14_holder_release> holder, u32 flag) {
        const u32 text = holder->f0;
        if (text - 0xC != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xC);
    };
    String_from_text(game, sp + 0x10, name, sp + 5);
    push_or_erase_by_key(game, set, sp + 0x10, sp + 0x18);
    release(sp + 0x10, sp + 2);
    for (u32 offset = 0; word(game, pairs + offset) != 0; offset += 8) {
        mDomNode_new_object(game, sp + 0x1C);
        const Ptr<Object_08A32D14_entry> entry = word(game, sp + 0x1C);
        if (entry == 0) gt_core_null_object_check(game);
        String_from_text(game, sp + 0xC, word(game, pairs + offset + 4), sp + 4);
        String_assign(game, address_of(entry->f44), sp + 0xC);
        release(sp + 0xC, sp + 1);
        const Ptr<Object_08A430A8> target = word(game, sp + 0x18);
        if (target == 0) gt_core_null_object_check(game);
        String_from_text(game, sp + 8, word(game, pairs + offset), sp + 3);
        set_or_erase_entry(game, target, sp + 8, sp + 0x1C);
        release(sp + 8, sp);
        gt_core_holder_destroy(game, sp + 0x1C);
    }
    const Ptr<Object_08A32D14_vector> vector = word(game, sp + 0x24);
    u32 end = vector->end;
    const u32 capacity = vector->f8;
    const Ptr<Object_08A32D14_owner> owner = word(game, sp + 0x20);
    if (end != capacity) {
        if (end != 0) {
            func_08A40C24(game, end, sp + 0x18);
            end = word(game, word(game, sp + 0x24) + 4);
        }
        put(game, word(game, sp + 0x24) + 4, end + 4);
    } else {
        insert_holder_into_vector(game, word(game, sp + 0x24), owner->holder_vector, sp + 0x18);
    }
    const Ptr<Object_08A32D14_done> done = word(game, sp + 0x20);
    done->f0 = 1;
    done->f8 = 0;
    done->f4 = 0;
    gt_core_holder_destroy(game, sp + 0x18);
    return gt_core_holder_destroy(game, sp + 0x14);
}

GT_FUNCTION(0x08A3309Cu, mTime_the_class, Word, (Game &game)) {
    return g_m_time_class;
}

GT_FUNCTION(0x08A330A8u, mTime_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_time_class = result;
    return result;
}

GT_FUNCTION(0x08A330CCu, mTime_forget_class, Word, (Game &game)) {
    g_m_time_class = 0u;
    return ((data_time_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A330D8u, mTime_holder_class, Word, (Game &game)) {
    return mTime_the_class(game);
}

// 0x08A330E0: 0x08A76ACC(self), then the 0x08CD1900 vtable is installed (left in v0) and self+0x14..self+0x1F are cleared.
GT_FUNCTION(0x08A330E0u, mTime_construct, Void, (Game &game, Ptr<mTime> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08A330E0_tail> tail = address_of(self->tail);  // the asm's a0: the eight bytes at self+0x14 are cleared through it
    self->method_table = methods_of_mTime;
    put8(game, tail + 3u, 0u);
    self->f1C = 0u;
    tail->f0 = 0u;
    tail->f4 = 0u;
    tail->f2 = 0u;
    tail->f6 = 0u;
}

GT_FUNCTION(0x08A33140u, func_08A33140, Void, (Game &)) {
}

// Leaf, a0 = record: returns a time-like sum of the bytes at +0x18 (x 0x36EE80), +0x19 (x 0xEA60, added to a 64-bit
// accumulator), +0x17 (x 0x05265C00), the word at +0x1C (x 0x10624DD3) and the byte at +0x1A (x 1016), all as signed 64-bit
// products (Allegrex mult / madd), folded into v0 as the emitter does it.
GT_FUNCTION(0x08A33148u, get_total_milliseconds, Word, (Game &game, Ptr<Object_08A33148> record)) {
    const u32 a = record->hour;
    const s32 w = static_cast<s32>(record->millisecond);
    const u32 b = record->f1A;
    const u32 c = record->minute;
    const u32 d = record->day;
    const u64 product_a = static_cast<u64>(a) * 0x0036EE80u;
    const u32 low_a = static_cast<u32>(product_a);
    const s64 product_w = static_cast<s64>(w) * static_cast<s64>(0x10624DD3u);
    const u32 high_w = static_cast<u32>(static_cast<u64>(product_w) >> 32);
    const u32 scaled = ((b << 7) - (b << 2) + b) << 3;
    const u64 acc1 = ((static_cast<u64>(high_w) << 32) | scaled) + static_cast<u64>(c) * 0xEA60u;
    const u32 low1 = static_cast<u32>(acc1);
    const u32 high1 = static_cast<u32>(acc1 >> 32);
    const u64 acc2 = ((static_cast<u64>(high1) << 32) | low_a) + static_cast<u64>(d) * 0x05265C00u;
    const u32 low2 = static_cast<u32>(acc2);
    const u32 sign = static_cast<u32>(w >> 31);
    const u32 high_term = static_cast<u32>(static_cast<s32>(high_w) >> 6);
    return high_term - sign + low1 + low2;
}

GT_FUNCTION(0x08A331CCu, func_08A331CC, Word, (Game &game, Ptr<Object_08A33148> record)) {
    return get_total_milliseconds(game, record);
}

// 0x08A33228 (self = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence: the dividend minus 7 times the quotient the 0x92492493 magic and the two arithmetic shifts give.
GT_FUNCTION(0x08A33228u, get_day_of_week, Word, (Game &game, Ptr<Object_08A33228> self)) {
    GT_FRAME(0x10u);
    const u32 dividend = func_08B1B40C(game, address_of(self->time)) + 0x2u;
    const s64 product = static_cast<s64>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<u64>(product) >> 32);
    const u32 quotient = static_cast<u32>(static_cast<s32>((high + dividend)) >> 2u) - static_cast<u32>(static_cast<s32>(dividend) >> 31u);
    return dividend - ((quotient << 3) - quotient);
}

GT_FUNCTION(0x08A33274u, mTime_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_time_class_record, text_08CACCA4, 0x20u, 0x08A330A8u, 0x08A33FA0u, 0x08A330CCu);
    }
    return 0xFFFFu;
}

// 0x08A332D0 (record = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence and the remainder indexes the word table at 0x08CDED2C.
GT_FUNCTION(0x08A332D0u, get_weekday_table_entry, Word, (Game &game, Ptr<Object_08A331D4> record)) {
    GT_FRAME(0x10u);
    const u32 dividend = func_08B1B40C(game, address_of(record->date_time)) + 0x2u;
    const s64 product = static_cast<s64>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<u64>(product) >> 32);
    const u32 quotient = static_cast<u32>(static_cast<s32>((high + dividend)) >> 2u) - static_cast<u32>(static_cast<s32>(dividend) >> 31u);
    const u32 remainder = dividend - ((quotient << 3) - quotient);
    return table_weekday_entries[remainder];
}

// 0x08A33330 (a0 = output object, a1 = value): a leaf that splits the value into the fixed-point digits the asm computes with the
// multu / msub pairs (multiplies by 0x31B5D43B, 0x95217CB1, 0x45E7B273 and 0x10624DD3 and subtracts 0x05265C00, 0x0036EE80, 0xEA60).
// It stores 0x76C (halfword) at +0x14, the quotients at +0x17 / +0x18 / +0x19 / +0x1A, a zero byte at +0x16 and 1000 * remainder
// at +0x1C. v0 = 1000 * remainder and v1 = the last quotient, as the asm leaves them.
GT_FUNCTION(0x08A33330u, set_from_milliseconds, Word, (Game &game, Ptr<Object_08A33330> self, u32 value)) {
    // HI:LO after `msub`: the high word of the previous product with the low word replaced, minus q * divisor (signed).
    auto msub = [](u64 accumulator, u32 quotient, u32 multiplier) {
        return accumulator - static_cast<u64>(static_cast<s64>(static_cast<s32>(quotient)) * static_cast<s32>(multiplier));
    };
    const u64 first = static_cast<u64>(value) * 0x31B5D43Bu;
    const u32 q_a = static_cast<u32>(first >> 32) >> 24;
    const u32 low_a = static_cast<u32>(msub((first & 0xFFFFFFFF00000000ull) | value, q_a, 0x05265C00u));
    self->year = 0x76Cu;
    const u64 second = static_cast<u64>(low_a) * 0x95217CB1u;
    self->f17 = q_a;
    const u32 q_b = static_cast<u32>(second >> 32) >> 21;
    const u32 low_b = static_cast<u32>(msub((second & 0xFFFFFFFF00000000ull) | low_a, q_b, 0x0036EE80u));
    self->hour = q_b;
    const u64 third = static_cast<u64>(low_b) * 0x45E7B273u;
    self->f16 = 0u;
    const u32 q_c = static_cast<u32>(third >> 32) >> 14;
    const u32 low_c = static_cast<u32>(msub((third & 0xFFFFFFFF00000000ull) | low_b, q_c, 0x0000EA60u));
    self->f19 = q_c;
    const u64 fourth = static_cast<u64>(low_c) * 0x10624DD3u;
    const u32 q_d = static_cast<u32>(fourth >> 32) >> 6;
    const u32 remainder = low_c - ((((q_d << 7) - (q_d << 2)) + q_d) << 3);
    const u32 scaled = (((remainder << 7) - (remainder << 2)) + remainder) << 3;
    self->millisecond = scaled;
    self->f1A = q_d;
    return scaled;
}

GT_FUNCTION(0x08A33408u, func_08A33408, Word, (Game &game, Ptr<Object_08A33330> self, u32 value)) {
    return set_from_milliseconds(game, self, value);
}

// 0x08A3346C (a0 = self): 0x08A76ACC(self, a1, a2, a3); vtable 0x08CD1900; clears +0x17, +0x19..+0x1B, +0x18, the
// halves +0x14 / +0x16 / +0x18 / +0x1A and the word +0x1C, in the asm's order. v0 = the vtable (the earlier draft left
// the base constructor's 0x08CD3C58).
GT_FUNCTION(0x08A3346Cu, mTime_construct_2, Word, (Game &game, Ptr<mTime> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    // The asm keeps self+0x14 in a0 and self+0x18 in v1 and addresses the bytes / halves off those two.
    const Ptr<Object_08A330E0_tail> low = address_of(self->tail);
    const Ptr<Object_08A3346C_high> high = self + 0x18u;
    self->method_table = methods_of_mTime;
    put8(game, low + 3u, 0u);
    high->f3 = 0u;
    high->f1 = 0u;
    high->f2 = 0u;
    put8(game, self + 0x18u, 0u);
    self->tail.f0 = 0u;
    self->f1C = 0u;
    low->f6 = 0u;
    low->f2 = 0u;
    low->f4 = 0u;
    return methods_of_mTime;
}

GT_FUNCTION(0x08A33538u, func_08A33538, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A33540u, func_08A33540, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A33548u, func_08A33548, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A33550u, func_08A33550, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A33558u, mTime_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A33558_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mTime_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A33718u, mTime_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mTime_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A337A8u, mTime_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mTime> object = allocate_memory(game, 0x20u, 0x4u);
    mTime_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// 0x08A337F8 (a0 = self, a1 = source): buffer at sp+1 (0x40 bytes) filled by 0x08ABE090 from 0x08A33148(source); then
// 0x08B85EB8(self, buffer, sp). v0 = self.
GT_FUNCTION(0x08A337F8u, make_time_string, Word, (Game &game, u32 self, Ptr<Object_08A33148> source)) {
    GT_FRAME(0x60u);
    const u32 value = get_total_milliseconds(game, source);
    GT_LOCAL(u8, buffer, 1u);
    format_time(game, value, &buffer, 0x40u);
    String_from_text(game, self, &buffer, frame.at(0u));
    return self;
}

// 0x08A33850: a0 = self, a1 = record. 0x08B1B668 (a0 = record + 0x14) gives two words; their OR decides the path. Zero: 0x08B85EB8
// (a0 = self, a1 = 0x08C8E69C, a2 = frame + 0x11) and v0 = self. Otherwise 0x08A332D0 (a0 = record, a1 = 0x08C8E69C, a2 = frame + 0x11)
// gives s0; 0x08A331D4 (record) gives t0; the signed half at record + 0x14 and the byte at record + 0x1A go to the frame at +4 and +0
// for 0x08B3767C (a0 = frame + 0x12, a1 = 0x80, a2 = 0x08CACD28, a3 = s0, t0 = t0); then 0x08B85EB8 (self, frame + 0x12, frame + 0x10).
// v0 = self in both cases.
GT_FUNCTION(0x08A33850u, format_date_time, Void, (Game &game, u32 self, Ptr<Object_08A331D4> record)) {
    GT_SHARED_FRAME(0xC0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 flag_slot = frame.at(0x11u);
    GT_LOCAL(u8, cursor, 0x12u);
    const u32 text = &g_date_time_text;
    const u64 both = get_total_seconds(game, address_of(record->date_time));
    const u32 combined = static_cast<u32>(both) | static_cast<u32>(both >> 32);
    if (combined == 0u) {
        String_from_text(game, self, text, flag_slot);
        return;
    }
    const u32 s0v = get_weekday_table_entry(game, record);
    const u32 answer_2 = get_month_table_entry(game, record);
    local_0 = record->date_time.time.f2;
    local_4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(record->date_time.year)));
    gt_libc_snprintf(game, address_of(cursor), 0x80u, text_08CACD28, s0v, answer_2, u32(record->date_time.day), u32(record->date_time.time.hours), u32(record->date_time.time.minutes));
    String_from_text(game, self, &cursor, frame.at(0x10u));
}

GT_FUNCTION(0x08A33920u, func_08A33920, Word, (Game &game, Ptr<mTime> self)) {
    self->method_table = methods_of_mTime;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A33930u, mTime_destroy, Word, (Game &game, Ptr<mTime> self)) {
    self->method_table = methods_of_mTime;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A33940u, mTime_destroy_and_free, Void, (Game &game, Ptr<mTime> self)) {
    self->method_table = methods_of_mTime;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// The adder, written out on its own: every callee's v0 / v1 / f0 is carried on, the combined pair is also stored in
// the frame, and v0..a3 hold what the ins/ext sequence leaves when the last two calls are made. s0..s6 hold the
// original's values at each call.
GT_FUNCTION(0x08A3397Cu, MTime_toLocal, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[5], local_4, 4u);
    const u64 left = get_local_time_offset(game);
    mTime_holder_from(game, &local_0, source);
    const Ptr<Object_08A3397C_holder> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u64 right = get_total_seconds(game, address_of(holder->time));
    gt_core_holder_destroy(game, &local_0);
    mTime_new_object_2(game, &local_4[0]);
    const Ptr<Object_08A3397C_target> target = local_4[0];
    if (target == 0u) gt_core_null_object_check(game);
    const u32 low = static_cast<u32>(left) + static_cast<u32>(right);
    const u32 high = (low < static_cast<u32>(left) ? 1u : 0u) + (static_cast<u32>(left >> 32) + static_cast<u32>(right >> 32));
    const u64 sum = convert_seconds_to_date_time(game, low, high);
    // Each answer word is rebuilt from its two halves (net value: the word itself); v0 / v1 end as the high halves.
    high_word_before(game, static_cast<u32>(sum >> 32) >> 16u);
    local_4[3] = static_cast<u32>(sum);
    local_4[4] = static_cast<u32>(sum >> 32);
    local_4[1] = static_cast<u32>(sum);
    local_4[2] = static_cast<u32>(sum >> 32);
    target->f18 = static_cast<u32>(sum >> 32);
    target->f14 = static_cast<u32>(sum);
    if (self != address_of(local_4[0])) gt_core_holder_reset(game, self, local_4[0]);
    return gt_core_holder_destroy(game, &local_4[0]);
}

GT_FUNCTION(0x08A33FACu, MTime_ctime, Word, (Game &game, u32 out, u32 self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    mTime_holder_from(game, &local_4, self);
    const Ptr<Object_08A331D4> object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    format_date_time(game, frame.at(8u), object);
    StringObject_make(game, &local_C, frame.at(8u));
    u32 release_arg = frame.at(8u);
    if (out != address_of(local_C)) {
        release_arg = local_C;
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, &local_C);
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    return gt_core_holder_destroy(game, &local_4);
}

} // namespace gt::game
