// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds the display text of self into self+0xC and sums every appended part into self+4.
// self is the object, name the optional name string (default when null).
GT_FUNCTION(0x089377C4u, func_089377C4, Void, (Game &game, u32 self, u32 name)) {
    Frame frame(game, 0x10u);
    const u32 text = self + 0xCu;
    auto add = [&](u32 part) {
        const u32 previous = word(game, self + 4u);
        put(game, self + 4u, part + previous);
    };
    func_08B7B9AC(game, text, name != 0u ? name : 0x08CA21A8u);
    func_08B7B9AC(game, text, 0x08CA221Cu);
    put(game, self + 4u, 0u);
    for (u32 index = 0u; index != 0x2Cu; ++index) add(func_0893769C(game, self, index));
    u32 cursor = 0x08CDDEF0u;
    s32 byte = s8_at(game, cursor);
    while (byte != ',') {
        add(func_08937574(game, self, static_cast<u32>(byte)));
        byte = s8_at(game, ++cursor);
    }
    add(func_08937460(game, self));
    add(func_08937098(game, self));
    add(func_089371B0(game, self));
}

// Moves the held object of self+0x68 through the holder: swaps in the new holder under the lock,
// releases the old reference and updates the cached kind at self+0x6C.
GT_FUNCTION(0x089ABDCCu, func_089ABDCC, Void, (Game &game, u32 self, u32 holder)) {
    constexpr u32 kHeldLock = 0x08CF4ACCu;
    Frame frame(game, 0x30u);
    const u32 previous = frame.at(4u);
    const u32 slot = self + 0x68u;
    func_089A6A7C(game, previous);
    gt_libc_page_heap_heap_lock(game, kHeldLock);
    if (previous != slot) gt_core_holder_reset(game, previous, word(game, self + 0x68u));
    const u32 held = word(game, frame.at(4u));
    if (held != 0u) put8(game, self + 0x6Cu, func_089A7120(game, held));
    func_089A7644(game, frame.at(0u), 0u);
    if (slot != frame.at(0u)) gt_core_holder_reset(game, slot, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    gt_libc_page_heap_heap_unlock(game, kHeldLock);
    func_08B1C47C(game);
    u32 old = word(game, frame.at(4u));
    if (old != 0u) {
        func_089A81C4(game, old, self);
        old = word(game, frame.at(4u));
    }
    u32 next = word(game, holder);
    if (next != 0u) {
        if (old == 0u) {
            gt_core_null_object_check(game);
            next = word(game, holder);
        }
        if (next == 0u) gt_core_null_object_check(game);
        const u32 value = func_089A70D4(game, next);
        func_089A6C20(game, old, value);
    } else {
        if (old == 0u) gt_core_null_object_check(game);
        func_089A6C20(game, old, 0u);
    }
    const u32 current = word(game, frame.at(4u));
    if (current != 0u) func_089A71C8(game, current, self);
    gt_libc_page_heap_heap_lock(game, kHeldLock);
    if (slot != previous) gt_core_holder_reset(game, slot, word(game, frame.at(4u)));
    gt_libc_page_heap_heap_unlock(game, kHeldLock);
    gt_core_holder_destroy(game, previous);
}

} // namespace gt::game
