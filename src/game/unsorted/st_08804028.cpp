// Structured rewrites of functions from 08804028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The object both factories build: 0x1C bytes, vtable 0x08CB8BD8, members at +0x14 and +0x18, handed to the owner
// through a frame slot.
static u32 create_object_300(Game &game, u32 owner, u32 first, u32 second) {
    GT_FRAME(0x30u);
    const u32 object = allocate_memory(game, 0x1Cu, 4u);
    SlotObject_construct(game, object);
    put(game, object, methods_of_hMapArray);
    func_08A80FA4(game, object + 0x14u, first);
    func_08A983E8(game, object + 0x18u, second);
    put(game, frame.at(0u), object);
    return Holder_copy(game, owner, frame.at(0u));
}

// Runs the static constructor list (cursor at 0x08CDC504) once, then registers 0x08C7C430 with 0x08B76A84 and sets
// the done flag at 0x08CE1400.
GT_FUNCTION(0x08804028u, run_static_constructors_once, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 done = g_static_constructors_is_ready;
    if (done != 0u) {
        return done;
    }
    Ptr<u32> cursor = g_static_constructor_cursor;
    u32 constructor = *cursor;
    while (constructor != 0u) {
        ++cursor;
        g_static_constructor_cursor = cursor;
        call_address(game, constructor, {});
        cursor = g_static_constructor_cursor;
        constructor = *cursor;
    }
    func_08B76A84(game, 0x08C7C430u);
    g_static_constructors_is_ready = 1u;
    return 1u;
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08B2AFE0 and phase 0 to 0x08B2B020, both with
// the table at 0x08CE141C.
GT_FUNCTION(0x0880451Cu, run_static_init_or_destroy, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return Class_08CDA690_construct_2(game, table_08CE141C);
    } else if (phase == 0u) {
        return Class_08CDA690_destroy(game, table_08CE141C);
    }
    return 0xFFFFu;
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08ACFA08 and phase 0 to 0x08ACFCF8, both with
// the table at 0x08CE1F38.
GT_FUNCTION(0x08805034u, initialize_or_destroy_static_object, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return Class_08CD6B38_construct_2(game, &g_08CE1F38);
    } else if (phase == 0u) {
        return Class_08CD6B38_destroy(game, &g_08CE1F38);
    }
    return 0xFFFFu;
}

// Static initialiser dispatch (phase, priority 0xFFFF): phase 1 builds the objects around 0x08CE27F4 and registers
// 0x08805238, phase 0 goes to 0x08AD09EC.
GT_FUNCTION(0x08805320u, initialize_or_destroy_static_objects, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority != 0xFFFFu) return;
        {
            GT_FRAME(0x10u);
            Class_08CD6BF8_construct_2(game, &g_08CE27F4);
            func_08AC2B20(game, data_static_object_init_data, &g_08CE27F4, data_08CDC5AC);
        }
        func_08AC2B64(game, &g_08CE27E8, 0x08805238u, 0u);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) func_08AD09EC(game, &g_08CE27F4);
    }
}

// (unused, a1 = key, a2 = count, a3 = object slot): if count > 0, asks the object for an index (virtual +0x3C) and
// writes it, with its word of the table at 0x08C87CEC, into the record found for the key.
GT_FUNCTION(0x08806558u, adhoc_init_0021D8_setRank, Void, (Game &game, u32, u32 key, s32 count, Ptr<Object_08806558_3> object_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 index = call_virtual(game, object, 0x3Cu, {object}).v0;
    stRecord_holder_from_2(game, &local_0, key);
    Ptr<Object_08806558_entry> entry = local_0;
    if (entry == 0u) gt_core_null_object_check(game);
    Ptr<Object_08806558_record> record = entry->f1C;
    if (record == 0u) {
        entry = entry->next;
        if (entry == 0u) gt_core_null_object_check(game);
        record = entry->record;
    }
    gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_08806558_table_entry> table_entry = data_rank_table + index * 4u;
    const u32 value = table_entry->f0;
    record->index = index;
    record->f4 = value;
}

// (result, a1 = pointer to text): builds a 60-byte value from the text; if its copy starts with a nonzero word,
// assigns the string 0x08CF6ED8 to result, else assigns what 0x08A32350 produces. Returns result.
GT_FUNCTION(0x08808690u, get_xml_file_text, Void, (Game &game, u32 result, Ptr<Object_08808690_1> text_slot)) {
    GT_FRAME(0xA0u);
    const u32 built = frame.at(0x50u);
    const u32 copy = frame.at(8u);
    GT_LOCAL(u32, holder, 0u);
    request_file_with_zero_pair_2(game, built, text_slot->text, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, copy + offset, word(game, built + offset));
    if (word(game, copy) != 0u) {
        func_08A40C14(game, result, &g_empty_holder);
        return;
    }
    mXml_new_object(game, &holder);
    const Ptr<Object_08A32350> source = holder;
    u32 item = word(game, frame.at(0x28u));
    if (source == 0u) {
        gt_core_null_object_check(game);
        item = word(game, frame.at(0x28u));
    }
    parse_document_with_callbacks(game, source, item, word(game, frame.at(0x18u)));
    gt_libc_free(game, item);
    const Ptr<Object_08808690_published> published = holder;
    if (published == 0u) gt_core_null_object_check(game);
    func_08A40C24(game, result, address_of(published->f14));
    gt_core_holder_destroy(game, &holder);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
GT_FUNCTION(0x08808948u, create_object_for_owner, Void, (Game &game, u32 owner, u32 first, u32 second)) {
    create_object_300(game, owner, first, second);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
GT_FUNCTION(0x08808CC8u, create_object_for_owner_2, Word, (Game &game, u32 owner, u32 first, u32 second)) {
    return create_object_300(game, owner, first, second);
}

// Initialises self: sends it the text 0x08C98334 (virtual +0x108), installs a new weakly retained object at +0x38 and
// registers its handlers.
GT_FUNCTION(0x0880AFACu, mSpectatorDisplayFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 handler = self->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08C98334, frame.at(1u));
    call_pointer(game, handler, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
    const Ptr<Object_08808D54> object = mWidget_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, object);
    register_method_by_symbol(game, self, &g_method_symbol, 0x0880B53Cu);
    register_native_method(game, self, text_08C9839C, 0x0880AD64u);
    register_native_method(game, self, text_08C983A4, 0x0880B2D8u);
    register_native_method(game, self, text_08C983AC, 0x0880AE0Cu);
    return register_native_method(game, self, text_08C983B0, 0x0880B0F8u);
}

// Constructs self: vtables, a zeroed 28-byte block at +0xE8 and at +0xEC the global at 0x08D75000, which is set up
// when 0x08B6441C answers non-zero for the guard byte at 0x08D74FF8.
GT_FUNCTION(0x0880B41Cu, mSpectatorDisplayFace_construct, Void, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mSpectatorDisplayFace;
    self->second_method_table = methods_08CBA5D8;
    const Ptr<Object_0880B41C_block> block = static_cast<u32>(operator_new(game, 0x1Cu));
    block->f0 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    for (u32 i = 0u; i < 4u; ++i) block->fC[i] = 0u;
    self->inner_object.f0 = pointer_cast<Object_0880B34C_allocated>(block);
    const Ptr<s8> guard = pointer_cast<s8>(&g_spectator_display_face_is_ready);
    const Ptr<u32> global = &g_spectator_display_face_methods;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *global = methods_08CBCBD0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->inner_object.method_table = global;
}

// (self, value): runs 0x0886923C and 0x088692E8 on the member at +0x30, then stores value at +0x200.
GT_FUNCTION(0x0880B5E8u, set_up_children_and_store_value, Word, (Game &game, Ptr<Object_0880B5E8> self, u32 value)) {
    GT_FRAME(0x10u);
    func_0886923C(game);
    const u32 result = set_up_child_objects(game, self + 0x30u);
    self->f200 = value;
    return result;
}

} // namespace gt::game
