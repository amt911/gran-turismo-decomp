// Functions from 08A2C000 on, in address order.
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A2C240u, func_08A2C240, Void, (Game &)) {
}

// Registers the dynamic resource handlers on the object: formats a name on the frame, makes a 0x38-byte holder of it
// and stores it in the object, then registers seven (name, function) pairs through the object's table, checking it is non-null.
GT_FUNCTION(0x08A2C594u, register_dynamic_resource_methods, Void, (Game &game, Ptr<u32> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CAC160);
    const Ptr<hModule> holder = allocate_memory(game, 0x38u, 0x4u);
    hModule_construct(game, holder, &local_0.symbol);
    put(game, frame.at(0x4u), holder);
    Holder_copy(game, object, frame.at(0x4u));
    Symbol_release(game, &local_0.symbol);
    const std::pair<u32, u32> entries[7] = {
        {text_08CAC170, 0x08A2CF30u}, {text_08CAC180, 0x08A2CDFCu}, {text_08CAC18C, 0x08A2CCC8u},
        {text_08CAC198, 0x08A2CB48u}, {text_08CAC1A4, 0x08A2C9A4u}, {text_08CAC1B0, 0x08A2C87Cu},
        {text_08CAC1B8, 0x08A2C754u},
    };
    for (const std::pair<u32, u32> &entry : entries) {
        const Ptr<Object_08A8220C> table = *object;
        if (table == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(table), entry.first, entry.second);
    }
}

GT_FUNCTION(0x08A2D108u, mPDINetworkUserId_the_class, Word, (Game &game)) {
    return g_m_pdi_network_user_id_class;
}

GT_FUNCTION(0x08A2D114u, mPDINetworkUserId_holder_class, Word, (Game &game)) {
    return mPDINetworkUserId_the_class(game);
}

GT_FUNCTION(0x08A2D11Cu, mPDINetworkUserId_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_pdi_network_user_id_class = result;
    return result;
}

GT_FUNCTION(0x08A2D140u, mPDINetworkUserId_forget_class, Word, (Game &game)) {
    g_m_pdi_network_user_id_class = 0u;
    return ((data_pdi_userid_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A2D14Cu, func_08A2D14C, Word, (Game &game, Ptr<Object_08A2D14C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A2D154u, func_08A2D154, Void, (Game &)) {
}

GT_FUNCTION(0x08A2D15Cu, mPDINetworkUserId_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_pdi_network_user_id_class_record, text_08CAC268, 0x1Cu, 0x08A2D11Cu, 0x08A2D758u, 0x08A2D140u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A2D1B8u, func_08A2D1B8, Word, (Game &game, Ptr<Object_08A2D1B8> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A2D2D8u, func_08A2D2D8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2D2E0u, func_08A2D2E0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2D2E8u, func_08A2D2E8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2D2F0u, func_08A2D2F0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2D2F8u, mPDINetworkUserId_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mPDINetworkUserId_take_or_empty(game, out, source);
}

// Builds a temporary from a3, converts it through a virtual, drops the string it returned.
GT_FUNCTION(0x08A2D764u, copy_network_user_id, Void, (Game &game, u32, u32 out, s32 count, Ptr<Object_08A2D764_3> holder)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    if (count <= 0) return;
    const Ptr<Object_08A2D764_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->fC;
    call_pointer(game, method, {sp + 8u, object});
    mPDINetworkUserId_holder_from_2(game, sp + 4u, out);
    const Ptr<Object_08A2D1B8> converted = word(game, sp + 4u);
    if (converted == 0u) gt_core_null_object_check(game);
    const Ptr<u8> found = func_08A2D1B8(game, converted);
    copy_string_to_16_bytes(game, found, word(game, sp + 8u));
    gt_core_holder_destroy(game, sp + 4u);
    const u32 text = word(game, sp + 8u);
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
}

// Constructor: vtable 0x08CBE6A0u at +0; a member of 0x28u bytes from 0x08B62344, built by 0x08B09F98u, at +0x14u.
// Its function-local static at 0x08D77150u (guard byte 0x08D77148u; first use: 0x08B6441C takes the guard, then vtable 0x08CD1E00u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08A2D9E8u, mPDINetworkUserId_construct, Void, (Game &game, Ptr<mPDINetworkUserId> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mPDINetworkUserId;
    const Ptr<Object_088D4768_1> member = static_cast<u32>(operator_new(game, 0x28u));
    func_08B09F98(game, member);
    self->member.f0 = member;
    const Ptr<Object_08A2D9E8_handle> handle = address_of(self->member);
    const Ptr<s8> guard = pointer_cast<s8>(&g_pdi_user_is_ready);
    const Ptr<u32> object = table_pdi_network_user_id;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CD1E00;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08A2DA98u, mPDINetworkUserId_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mPDINetworkUserId> object = allocate_memory(game, 0x1Cu, 0x4u);
    mPDINetworkUserId_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A2DAE8u, mPDINetworkUserId_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mPDINetworkUserId_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A2DCE0: allocates a 0x1C-byte object filled with 4 (0x08A5BC20), builds it with 0x08A2DC28(allocated, second), then hands it to
// 0x08A76AB4(self, &allocated).
GT_FUNCTION(0x08A2DCE0u, mPDINetworkUserId_new_object_for, Void, (Game &game, Ptr<u32> self, Ptr<Object_088D45D8_1> second)) {
    GT_FRAME(0x20u);
    const Ptr<mPDINetworkUserId> allocated = allocate_memory(game, 0x1Cu, 4u);
    mPDINetworkUserId_construct_2(game, allocated, second);
    put(game, frame.at(0u), allocated);
    Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A2DDA0u, mPDINetwork_the_class, Word, (Game &game)) {
    return g_m_pdi_network_class;
}

GT_FUNCTION(0x08A2DDACu, mPDINetwork_holder_class, Word, (Game &game)) {
    return mPDINetwork_the_class(game);
}

GT_FUNCTION(0x08A2DDB4u, mPDINetwork_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_pdi_network_class = result;
    return result;
}

GT_FUNCTION(0x08A2DDD8u, mPDINetwork_forget_class, Word, (Game &game)) {
    g_m_pdi_network_class = 0u;
    return ((data_pdi_network_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A2DE58u, func_08A2DE58, Word, (Game &game)) {
    return g_pdi_network;
}

// 0x08A2DED0 (a0 = the object): 0x08A76ACC runs on the object and its vtable 0x08CBE590 goes to +0; the shared object at
// 0x08CF6648 is then built once (8 bytes from 0x08B62344, handed to 0x08B0ACDC) and its 0x08CF664C flag byte set. v0 is the global
// when it already existed and 0x08CF0000 when this call built it.
GT_FUNCTION(0x08A2DED0u, mPDINetwork_construct, Void, (Game &game, Ptr<mPDINetwork> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mPDINetwork;
    const u32 shared = g_pdi_network;
    if (shared == 0u) {
        const Ptr<Object_08B0ACDC> created = static_cast<u32>(operator_new(game, 0x8u));
        create_and_register_manager(game, created);
        g_pdi_network = created;
        g_pdi_network_is_constructed = 1u;
    }
}

GT_FUNCTION(0x08A2DFF0u, MPDINetwork_clearError, Word, (Game &game)) {
    return func_08B0A9E0(game);
}

GT_FUNCTION(0x08A2DFF8u, MPDINetwork_getFirstErrorPacked, Word, (Game &game)) {
    return func_08B0ABAC(game);
}

GT_FUNCTION(0x08A2E000u, MPDINetwork_getLastErrorPacked, Word, (Game &game)) {
    return func_08B0A1B8(game);
}

GT_FUNCTION(0x08A2E02Cu, mPDINetwork_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_pdi_network_class_record, text_08CAC348, 0x14u, 0x08A2DDB4u, 0x08A2EDD8u, 0x08A2DDD8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A2E088u, func_08A2E088, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2E090u, func_08A2E090, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2E098u, func_08A2E098, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2E0A0u, func_08A2E0A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2E0A8u, MPDINetwork_setUseLAN, Void, (Game &game, u32, u32, s32 count, Ptr<Object_08A2E0A8_3> argument_value)) {
    // With a positive count, forwards the first argument_value object's text to the global sink.
    GT_FRAME(0x10);
    if (count <= 0) return;
    const Ptr<Object_08B089DC> sink = func_08B0980C(game, g_pdi_network);
    const Ptr<Object_08A2E0A8_object> object = argument_value->f0;
    if (object == 0) gt_core_null_object_check(game);
    const Ptr<Object_08A2E0A8_table> table = object->method_table;
    const u32 text = call_pointer(game, table->f30, {object}).v0;
    frame.close();
    set_use_lan(game, sink, text);
}

GT_FUNCTION(0x08A2E574u, mPDINetwork_holder_from, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mPDINetwork_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A2E5B4u, mPDINetwork_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mPDINetwork_take_or_empty(game, slot, object);
}

// Formats a string and hands it to the logger (a2 <= 0: a fixed message).
GT_FUNCTION(0x08A2EDE4u, MPDINetwork_initialize, Void, (Game &game, u32, u32, s32 count, Ptr<Object_08A2EDE4_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = &g_empty_string_table;
    if (count > 0) {
        const Ptr<Object_08A2EDE4_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A2EDE4_table> table = object->method_table;
        const u32 method = table->method;
        call_address(game, method, {address_of(local_4), object});
        String_assign(game, &local_8, &local_4);
        const u32 text = local_4;
        const u32 header = text - 0xCu;
        if (header != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
    }
    func_08B09804(game, g_pdi_network);
    const u32 text = local_8;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08A2EEDC (a0 = destination, a1 = argument of the work object, a2 = count, a3 = key source): builds the work object at
// sp+0x88 (0x08B09F98), clears and fills the descriptor at sp+8 / sp+0x38 / sp+0x58 twice (the same fill: halfword +0x5A = 0, bytes +0x5D = 1, +0x5E = 1,
// +0x5F = 0, words +0x60 = +0x68 = +0x74 = 0x4000, +0x64 = 0x100000, +0x6C = +0x70 = 0xC000, +0x78 = +0x7C = 0, +0x80 = -1,
// +0x84 = 0) with 0x08B09264 in between, and runs the key source through 0x08A6BA34 into the string at sp+4. Five keys of the
// table 0x08CAC5B4 / 0x08CAC780 / 0x08CAC788 / 0x08CAC794 are looked up (0x08A6BE64 finds, 0x08A6BBE8 loads the element, a
// null element reports 0x08CAC378), and the element's virtual slot 0x30 / 0x3C answer fills the descriptor's +0x84, +0x5E,
// +0x80 and +0x78. Then 0x08B0A52C(*(0x08CF6648), sp+8) and 0x08A97A6C(sp, answer) make a holder, which is assigned to the
// destination unless it is the frame itself; both temporaries and the work object are released. v0: the last release's,
// never read back — registered Void.
GT_FUNCTION(0x08A2EEDCu, MPDINetwork_initializeCommunicator, Void,
            (Game &game, u32 destination, u32 argument_value, s32 count, u32 key_source)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_8, 8u);
    if (count <= 0) return;
    put(game, frame.at(0xB0u), destination);
    const u32 work = frame.at(0x88u);
    func_08B09F98(game, work);
    GT_LOCAL(Object_08A6BE64, text, 4u);
    const auto fill = [&] {
        gt_libc_memset(game, &local_8, 0u, 0x30u);
        gt_libc_memset(game, frame.at(0x38u), 0u, 0x20u);
        put16(game, frame.at(0x5Au), 0u);
        put8(game, frame.at(0x5Du), 1u);
        put8(game, frame.at(0x5Eu), 1u);
        put8(game, frame.at(0x5Fu), 0u);
        put(game, frame.at(0x60u), 0x4000u);
        put(game, frame.at(0x64u), 0x100000u);
        put(game, frame.at(0x68u), 0x4000u);
        put(game, frame.at(0x6Cu), 0xC000u);
        put(game, frame.at(0x70u), 0xC000u);
        put(game, frame.at(0x74u), 0x4000u);
        put(game, frame.at(0x78u), 0u);
        put(game, frame.at(0x7Cu), 0u);
        put(game, frame.at(0x80u), 0xFFFFFFFFu);
        put(game, frame.at(0x84u), 0u);
    };
    fill();
    clear_ten_words(game, work);
    fill();
    clear_ten_words(game, work);
    func_08A6BA34(game, address_of(text), key_source);
    // Each key is read only when the source holds it (0x08A6BE64), through the element 0x08A6BBE8 finds; its vtable is read
    // even when the element is null (the delay slot of the `bne`), and the null path reports and reads it again.
    const auto lookup = [&](u32 key, u32 method, auto &&store) {
        if (call_method_with_name(game, &text, key) == 0u) return;
        const Ptr<Object_08A2EEDC_element> element = Ptr<Object_08A2EEDC_given>(get_or_insert_value_by_text(game, pointer_cast<u32>(&text), key))->f0;
        u32 vtable = element->f0;
        if (element == 0u) {
            gt_core_null_object_check(game);
            vtable = element->f0;
        }
        store(call_pointer(game, word(game, vtable + method), {element}).v0);
    };
    lookup(text_08CAC5B4, 0x30u, [&](u32 value) { put(game, frame.at(0x84u), value); });
    lookup(text_08CAC780, 0x30u, [&](u32 value) { put8(game, frame.at(0x5Eu), value); });
    lookup(text_08CAC788, 0x3Cu, [&](u32 value) { put(game, frame.at(0x80u), value); });
    lookup(text_08CAC794, 0x3Cu, [&](u32 value) { put(game, frame.at(0x78u), value); });
    const u32 answer = check_keyed_object_record(game, g_pdi_network, pointer_cast<Object_08B0A52C_1>(&local_8), 0u);
    adhoc_new_bool_object(game, address_of(local_0), answer);
    const u32 target = word(game, frame.at(0xB0u));
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, pointer_cast<u32>(&text));
    func_08B09290(game);
}

GT_FUNCTION(0x08A2F29Cu, MPDINetwork_getClientName, Void, (Game &game, u32 destination)) {
    u32 first_argument = g_pdi_network;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = func_08B09974(game, first_argument);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A2F34Cu, MPDINetwork_getRegionName, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    GT_LOCAL(u32, text, 4u);
    const u32 integer = func_08B09504(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), integer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    {
        u32 data = text;
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

GT_FUNCTION(0x08A2F494u, MPDINetwork_getNetworkTime, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u64 pair = get_network_time(game, g_pdi_network);
    new_long_holder_from_words(game, &slot, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A2F4E8u, MPDINetwork_getLastError, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = func_08B0AA68(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08A2F530u, MPDINetwork_getFirstError, Void, (Game &game, u32 self, u32, u32 count, Ptr<Object_08A2F530_3> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08A2F530_object> object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    const u32 converted = func_08B0AB0C(game, value);
    adhoc_new_integer_object(game, address_of(local_0), converted);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Scratch-record query through 0x08B09438 (helper scratch_query).
GT_FUNCTION(0x08A2F5B0u, MPDINetwork_getMyUserId, Void, (Game &game, u32 out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D45D8_1, scratch, 4u);
    GT_LOCAL(u32, slot, 0u);
    {
        func_08B09F98(game, pointer_cast<Object_088D4768_1>(&scratch));
    }
    const u32 found = func_08B09438(game);
    if (found != 0u) {
        mPDINetworkUserId_new_object_for(game, &slot, &scratch);
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        gt_core_holder_destroy(game, &slot);
    }
    func_08B09290(game);
}

// Scratch-record query through 0x08B09528 (helper scratch_query).
GT_FUNCTION(0x08A2F628u, MPDINetwork_getMyUserIdExtra, Void, (Game &game, u32 out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D45D8_1, scratch, 4u);
    GT_LOCAL(u32, slot, 0u);
    {
        func_08B09F98(game, pointer_cast<Object_088D4768_1>(&scratch));
    }
    const u32 found = func_08B09528(game);
    if (found != 0u) {
        mPDINetworkUserId_new_object_for(game, &slot, &scratch);
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        gt_core_holder_destroy(game, &slot);
    }
    func_08B09290(game);
}

// Fills a value at frame+4 for count > 0 (0x08A2D338, a0 = frame+4, a1 = source), converts it through 0x08A2D1B8 and 0x08B09C78 (global at
// 0x08CF6648; the fallback string 0x08CAC7A8 is built by 0x08A5BB7C when the value is zero), stores the result at frame+0 (0x08A97A6C),
// copies it into a0 unless a0 is that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
GT_FUNCTION(0x08A2F6A0u, MPDINetwork_addUserList, Void, (Game &game, u32 target, u32, u32 count, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 4u);
    GT_LOCAL(u32, temp, 0u);
    if (static_cast<s32>(count) > 0) {
        mPDINetworkUserId_holder_from_2(game, &slot, source);
        const Ptr<Object_08A2D1B8> value = slot;
        const Ptr<Object_08B09C78> global = g_pdi_network;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 first = func_08A2D1B8(game, value);
        const u32 second = store_record_if_free_or_same(game, global, first);
        adhoc_new_bool_object(game, address_of(temp), second);
        if (target != address_of(temp)) gt_core_holder_reset(game, target, temp);
        gt_core_holder_destroy(game, &temp);
        gt_core_holder_destroy(game, &slot);
    }
}

// Fills a value at frame+4 for count > 0 (0x08A2D338), converts it through 0x08A2D1B8 and 0x08B09D50 (global at 0x08CF6648; the
// fallback string 0x08CAC7A8 is built by 0x08A5BB7C when the value is zero), stores the result at frame+0 (0x08A97A6C), copies it into
// a0 unless a0 is that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
GT_FUNCTION(0x08A2F750u, MPDINetwork_removeUserList, Void, (Game &game, u32 target, u32, u32 count, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 4u);
    GT_LOCAL(u32, temp, 0u);
    if (static_cast<s32>(count) > 0) {
        mPDINetworkUserId_holder_from_2(game, &slot, source);
        const Ptr<Object_08A2D1B8> value = slot;
        const Ptr<Object_08B09D50> global = g_pdi_network;
        if (value == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08838DA8_1> first = func_08A2D1B8(game, value);
        const u32 second = clear_record_if_matching(game, global, first);
        adhoc_new_bool_object(game, address_of(temp), second);
        if (target != address_of(temp)) gt_core_holder_reset(game, target, temp);
        gt_core_holder_destroy(game, &temp);
        gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A2F800u, MPDINetwork_isLAN, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 first = func_08B0980C(game, g_pdi_network);
    adhoc_new_bool_object(game, address_of(slot), func_08B089F8(game, first));
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A2FB84 (a0 = the output holder, a1 = unused, a2 = the argument count, a3 = a four-pointer record):
// with fewer than two arguments it answers 1. The record's first object's slot 0x50 gives the pair
// (v0, v1) the manager call takes as a2 / a3, its +8 object's slot 0x3C gives t2 (with three arguments)
// and its +0xC object's slot 0x30 gives t3 (with four, else 1). The record's +4 object is looked up twice
// (0x08A443E0, then 0x08A6BF34) and 0x08A76F20 decides between them:
//   - hit on the first: 0x08A449B8 fills a temporary from the record at +4; the manager 0x08B30660 runs
//     (t1 = its word +0x18, t0 = its word +0x14, two zero stack arguments), its result goes through
//     0x08A97A6C into a second temporary that is assigned to the output holder, and both temporaries are
//     released;
//   - hit on the second: the object's virtual at +0xC fills the temporary, the manager runs (t0 = the
//     temporary's word, t1 = word(t0 - 0xC)), the result is assigned as above, and the temporary's pointer
//     is released through the intrusive header at -0xC / -4 (0x08B60804, then 0x08B8542C at its frame+0x10);
//   - neither: 0x08A97A6C's empty value is assigned and released.
GT_FUNCTION(0x08A2FB84u, MPDINetwork_sendAdHocMatchingData, Void, (Game &game, u32 self, u32, u32 count, Ptr<Object_08A2FB84_3> record)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(count) < 2) return;
    const auto require = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    Ptr<Object_08A2FB84_object> object = record->f0;
    require(object);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult first = call_pointer(game, object->f0->f50, {object});
    const u32 target_low = first.v0;
    const u32 target_high = first.v1;
    u32 arg_t2 = 0u;
    if (static_cast<s32>(count) >= 3) {
        const Ptr<Object_08A2FB84_object_8> object_8 = record->object_8;
        require(object_8);
        arg_t2 = call_pointer(game, object_8->method_table->f3C, {object_8}).v0;
    }
    u32 arg_t3 = 1u;
    if (static_cast<s32>(count) >= 4) {
        const Ptr<Object_08A2FB84_object_c> object_c = record->fC;
        require(object_c);
        arg_t3 = call_pointer(game, object_c->method_table->f30, {object_c}).v0;
    }
    const Ptr<Object_08A2FB84_lookup> lookup = record->lookup;
    require(lookup);
    const auto manager = [&](Ptr<Object_08B2F44C> matching_manager, Ptr<u8> data, u32 data_size) {
        local_0 = 0u;
        local_4 = 0u;
        // a1 (the argument beside a0) is never read by 0x08B30660: it zeroes it at entry.
        return send_matching_data(game, matching_manager, 0u, target_low, target_high, data, data_size, arg_t2, arg_t3);
    };
    if (gt_game_isInstanceOf(game, lookup, mBlob_the_class(game)) != 0u) {
        GT_LOCAL(u32, temporary, 0x20u);
        mBlob_holder_from_2(game, &temporary, record + 4u);
        const Ptr<Object_08B2F44C> matching_manager = func_08B09A04(game, g_pdi_network);
        Ptr<Object_08A2FB84_item> item = temporary;
        require(item);
        item = temporary;
        const Ptr<u8> link = item->f14;
        require(item);
        const u32 made = manager(matching_manager, link, item->f18);
        GT_LOCAL(u32, result, 0x1Cu);
        adhoc_new_bool_object(game, address_of(result), made);
        if (self != address_of(result)) gt_core_holder_reset(game, self, result);
        gt_core_holder_destroy(game, &result);
        gt_core_holder_destroy(game, &temporary);
        return;
    }
    const Ptr<Object_08A2FB84_lookup> lookup_again = record->lookup;
    require(lookup_again);
    if (gt_game_isInstanceOf(game, lookup_again, hString_the_class(game)) != 0u) {
        const Ptr<Object_08A2FB84_lookup> object_4 = record->lookup;
        require(object_4);
        const u32 temporary = frame.at(0x20u);
        call_pointer(game, object_4->f0->fC, {temporary, object_4});
        const Ptr<Object_08B2F44C> matching_manager = func_08B09A04(game, g_pdi_network);
        const Ptr<u8> item = word(game, temporary);
        const u32 made = manager(matching_manager, item, word(game, item - 0x0Cu));
        GT_LOCAL(u32, result, 0x18u);
        adhoc_new_bool_object(game, address_of(result), made);
        if (self != address_of(result)) gt_core_holder_reset(game, self, result);
        gt_core_holder_destroy(game, &result);
        const u32 holder = word(game, temporary);
        const u32 base = holder - 0x0Cu;
        if (base != &g_empty_string_sentinel) {
            if (static_cast<s32>(exchange_and_add(game, holder - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, base);
            }
        }
        return;
    }
    GT_LOCAL(u32, empty, 0x14u);
    adhoc_new_bool_object(game, address_of(empty), 0u);
    if (self != address_of(empty)) gt_core_holder_reset(game, self, empty);
    gt_core_holder_destroy(game, &empty);
}

// 0x08A2FE90 (a0 = out string, a2 = count, a3 = arguments: object pointers at +0 / +4 / +8): count <= 0 does nothing. The
// second and third arguments' virtuals (+0x3C, +0x30) give two numbers (0 and 1 by default). A string conversion through
// 0x08B308FC follows in one of the two shapes the first argument selects (0x08A76F20 against 0x08A443E0 / 0x08A6BF34): a
// string made by 0x08A449B8 or by the object's virtual +0xC, a formatting call 0x08B308FC and 0x08A97A6C into a temporary,
// which is assigned to the out string (0x08A5BAD8) and destroyed (0x08A5B9EC); with neither, an empty result (0x08A97A6C(tmp, 0)).
GT_FUNCTION(0x08A2FE90u, MPDINetwork_sendAdHocMatchingDataAll, Void, (Game &game, u32 out, u32, s32 count, Ptr<Object_08A2FE90_3> arguments)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    u32 number_a = 0u;
    u32 number_b = 1u;
    if (count >= 2) {
        const Ptr<Object_08A2FE90_object> object = arguments->f4;
        if (object == 0u) gt_core_null_object_check(game);
        number_a = call_pointer(game, object->f0->f3C, {object}).v0;
    }
    if (count >= 3) {
        const Ptr<Object_08A2FE90_object_v2> object = arguments->f8;
        if (object == 0u) gt_core_null_object_check(game);
        number_b = call_pointer(game, object->f0->f30, {object}).v0;
    }
    Ptr<Object_08A2FE90_first> first = arguments->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 expected = mBlob_the_class(game);
    const u32 matches = gt_game_isInstanceOf(game, first, expected);
    GT_LOCAL(u32, temp_a, 0x10u);
    GT_LOCAL(u32, temp_b, 0xCu);
    GT_LOCAL(u32, temp_c, 8u);
    GT_LOCAL(u32, temp_d, 4u);
    if (matches != 0u) {
        mBlob_holder_from_2(game, &temp_a, arguments);
        const Ptr<Object_08B2F44C> formatter = func_08B09A04(game, g_pdi_network);
        const Ptr<Object_08A2FE90_first_text> first_text = temp_a;
        Ptr<Object_08A2FE90_first_text> text = first_text;
        if (text == 0u) {
            gt_core_null_object_check(game);
            text = temp_a;
        }
        const Ptr<u8> data = first_text->f14;
        if (text == 0u) gt_core_null_object_check(game);
        const u32 length = text->f18;
        const u32 formatted = send_data_to_entries(game, formatter, data, length, number_a, number_b, 0u);
        adhoc_new_bool_object(game, address_of(temp_b), formatted);
        if (out != address_of(temp_b)) gt_core_holder_reset(game, out, temp_b);
        gt_core_holder_destroy(game, &temp_b);
        gt_core_holder_destroy(game, &temp_a);
        return;
    }
    first = arguments->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 other = hString_the_class(game);
    const u32 other_matches = gt_game_isInstanceOf(game, first, other);
    if (other_matches == 0u) {
        adhoc_new_bool_object(game, address_of(temp_d), 0u);
        if (out != address_of(temp_d)) gt_core_holder_reset(game, out, temp_d);
        gt_core_holder_destroy(game, &temp_d);
        return;
    }
    first = arguments->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, first->f0->fC, {address_of(temp_a), first});
    const Ptr<Object_08B2F44C> formatter = func_08B09A04(game, g_pdi_network);
    const Ptr<u8> text = temp_a;
    const u32 formatted = send_data_to_entries(game, formatter, text, word(game, text - 0xCu), number_a, number_b, 0u);
    adhoc_new_bool_object(game, address_of(temp_c), formatted);
    if (out != address_of(temp_c)) gt_core_holder_reset(game, out, temp_c);
    gt_core_holder_destroy(game, &temp_c);
    const Ptr<Object_08A2FE90_head> head = temp_a - 0xCu;
    if (head == &g_empty_string_sentinel) {
        return;
    }
    const s32 references = static_cast<s32>(exchange_and_add(game, address_of(head->reference_count), 0xFFFFFFFFu));
    if (references > 0) return;
    String_free_block(game, head);
}

} // namespace gt::game
