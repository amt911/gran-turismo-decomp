// Structured rewrites of functions from 08B07FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+4 and `second` (a2) at object+8,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B08544u, set_first_callback, Void, (Game &game, Ptr<Object_08B08544> object, u32 first, Ptr<Object_088EB964> second)) {
    GT_FRAME(0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const Ptr<Object_08B08544_vtable> vtable = object->method_table;
    object->first_callback_id = first;
    object->first_callback = second;
    frame.close();
    call_address(game, vtable->callback, {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0xC and `second` (a2) at object+0x10,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B0859Cu, set_second_callback, Void, (Game &game, Ptr<Object_08B08544> object, u32 first, Ptr<Object_088EB964> second)) {
    GT_FRAME(0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const Ptr<Object_08B08544_vtable> vtable = object->method_table;
    object->second_callback_id = first;
    object->second_callback = second;
    frame.close();
    call_address(game, vtable->callback, {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x14 and `second` (a2) at object+0x18,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B085F4u, set_third_callback, Void, (Game &game, Ptr<Object_08B08544> object, u32 first, Ptr<Object_088EB964> second)) {
    GT_FRAME(0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const Ptr<Object_08B08544_vtable> vtable = object->method_table;
    object->third_callback_id = first;
    object->third_callback = second;
    frame.close();
    call_address(game, vtable->callback, {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x1C and `second` (a2) at object+0x20,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B0864Cu, set_fourth_callback, Word, (Game &game, Ptr<Object_08B0864C> object, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const Ptr<Object_08B0864C_vtable> vtable = object->method_table;
    object->f1C = first;
    object->second_arg = second;
    frame.close();
    return call_address(game, vtable->fourth_callback, {object}).v0;
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x24 and `second` (a2) at object+0x28,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B086A4u, set_fifth_callback, Void, (Game &game, Ptr<Object_08B08544> object, u32 first, Ptr<Object_088EB964> second)) {
    GT_FRAME(0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const Ptr<Object_08B08544_vtable> vtable = object->method_table;
    object->fifth_callback_id = first;
    object->fifth_callback = second;
    frame.close();
    call_address(game, vtable->callback, {object});
}

// Allocates 0x1AC bytes with 0x08B62344, constructs the result's +0x10 part with 0x08B09F98, stores the result in the
// out pointer `out` (a0), then tail-calls 0x08B08AE0(out).
GT_FUNCTION(0x08B08B1Cu, func_08B08B1C, Void, (Game &game, Ptr<Object_08B08AE0> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B08AE0_object> block = static_cast<u32>(operator_new(game, 0x1ACu));
    func_08B09F98(game, address_of(block->f10));
    out->block = block;
    frame.close();
    clear_network_game_information(game, out);
}

// Clears 0x10 bytes at `self` (a0) with memset, then tail-calls 0x08B7C830(self, argument, 0x10) where argument is a1.
GT_FUNCTION(0x08B09660u, copy_string_to_16_bytes, Void, (Game &game, Ptr<u8> self, Ptr<u8> second)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, self, 0u, 0x10u);
    frame.close();
    libc_strncpy(game, self, second, 0x10u);
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when its byte +0x29 is set and 0x08B09530(record)
// equals a1 (key), runs 0x08B09298(a2, record) and answers 1; otherwise (or after) releases the lock and answers 0.
GT_FUNCTION(0x08B09B5Cu, copy_record_if_key_matches, Word, (Game &game, Ptr<Object_08B09B5C> object, u32 key, Ptr<Object_088D4768_1> extra)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_record_mutex);
    const Ptr<Object_08B09B5C_record> record = address_of(object->f0->fD4);
    if (record->is_pending != 0u) {
        const u32 answered = func_08B09530(game, address_of(record->f0));
        if (answered == key) {
            copy_ten_words(game, extra, record);
            gt_libc_page_heap_heap_unlock(game, &g_record_mutex);
            return 1u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_record_mutex);
    return 0u;
}

} // namespace gt::game
