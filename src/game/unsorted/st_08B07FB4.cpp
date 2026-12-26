// Structured rewrites of functions from 08B07FB4 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B08544u, func_08B08544, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const u32 vtable = word(game, object);
    put(game, object + 4u, first);
    put(game, object + 8u, second);
    frame.close();
    call_address(game, word(game, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0xC and `second` (a2) at object+0x10,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B0859Cu, func_08B0859C, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const u32 vtable = word(game, object);
    put(game, object + 0xCu, first);
    put(game, object + 0x10u, second);
    frame.close();
    call_address(game, word(game, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x14 and `second` (a2) at object+0x18,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B085F4u, func_08B085F4, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const u32 vtable = word(game, object);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    frame.close();
    call_address(game, word(game, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x1C and `second` (a2) at object+0x20,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B0864Cu, func_08B0864C, Word, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const u32 vtable = word(game, object);
    put(game, object + 0x1Cu, first);
    put(game, object + 0x20u, second);
    frame.close();
    return call_address(game, word(game, vtable + 0xD8u), {object}).v0;
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x24 and `second` (a2) at object+0x28,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
GT_FUNCTION(0x08B086A4u, func_08B086A4, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    call_virtual(game, object, 0xD4u, {object});
    const u32 vtable = word(game, object);
    put(game, object + 0x24u, first);
    put(game, object + 0x28u, second);
    frame.close();
    call_address(game, word(game, vtable + 0xD8u), {object});
}

// Allocates 0x1AC bytes with 0x08B62344, constructs the result's +0x10 part with 0x08B09F98, stores the result in the
// out pointer `out` (a0), then tail-calls 0x08B08AE0(out).
GT_FUNCTION(0x08B08B1Cu, func_08B08B1C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x1ACu));
    func_08B09F98(game, block + 0x10u);
    put(game, out, block);
    frame.close();
    func_08B08AE0(game, out);
}

// Clears 0x10 bytes at `self` (a0) with memset, then tail-calls 0x08B7C830(self, argument, 0x10) where argument is a1.
GT_FUNCTION(0x08B09660u, func_08B09660, Void, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    gt_libc_memset(game, self, 0u, 0x10u);
    frame.close();
    func_08B7C830(game, self, second, 0x10u);
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when its byte +0x29 is set and 0x08B09530(record)
// equals a1 (key), runs 0x08B09298(a2, record) and answers 1; otherwise (or after) releases the lock and answers 0.
GT_FUNCTION(0x08B09B5Cu, func_08B09B5C, Word, (Game &game, u32 object, u32 key, u32 extra)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, 0x08D473C0u);
    const u32 record = word(game, object) + 0xD4u;
    if (u8_at(game, record + 0x29u) != 0u) {
        const u32 answered = func_08B09530(game, record);
        if (answered == key) {
            func_08B09298(game, extra, record);
            gt_libc_page_heap_heap_unlock(game, 0x08D473C0u);
            return 1u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08D473C0u);
    return 0u;
}

} // namespace gt::game
