// Structured rewrites of functions from 088E8A0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Increments the counter at +0x2A4 of the table entry `index` (a1) of `table` (a0); returns the new count.
GT_FUNCTION(0x088E8A0Cu, func_088E8A0C, Void, (Game &game, u32 table, u32 index)) {
    const u32 entry = table + index * 4u;
    const u32 count = word(game, entry + 0x2A4u) + 1u;
    put(game, entry + 0x2A4u, count);
}

// Sets the bytes at +0x2B7 and +0x12 of `self` (a0) and, when +0x1C is clear and the record at +0x2E4 exists with
// +4 == 1, the record's byte +3; then tail-jumps to 0x088E7F1C(self).
GT_FUNCTION(0x088E8C88u, func_088E8C88, Void, (Game &game, u32 self)) {
    put8(game, self + 0x2B7u, 1u);
    put8(game, self + 0x12u, 1u);
    if (word(game, self + 0x1Cu) == 0u) {
        const u32 record = word(game, self + 0x2E4u);
        if (record != 0u && word(game, self + 4u) == 1u) put8(game, record + 3u, 1u);
    }
    func_088E7F1C(game, self);
}

// Calls the virtual +0x44 of the component at self+0x538; returns 1.
GT_FUNCTION(0x088EB35Cu, func_088EB35C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 component = word(game, self + 0x538u);
    call_virtual(game, component, 0x44u, {component});
    return 1u;
}

// Under the lock at block+0xEC: clears `count` (a2) bytes at `first` (a1) and, when the object at block+index*4+0x5A8
// exists, copies min(count-1, 0x10) bytes of object+0xB there; then tail-jumps to the unlock.
GT_FUNCTION(0x088EC28Cu, func_088EC28C, Word, (Game &game, u32 index, u32 first, u32 count, u32 block)) {
    Frame frame(game, 0x20u);
    const u32 region = block + 0xECu;
    gt_libc_page_heap_heap_lock(game, region);
    const u32 object = word(game, block + index * 4u + 0x5A8u);
    if (object != 0u) {
        gt_libc_memset(game, first, 0u, count);
        func_08B7C830(game, first, object + 0xBu, count < 0x11u ? count - 1u : 0x10u);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, region));
}

// True when the signed half at table (self+0x11C) + index*2 is not -1; false when the table is null.
GT_FUNCTION(0x088ECB1Cu, func_088ECB1C, Word, (Game &game, u32 self, u32 index)) {
    const u32 table = word(game, self + 0x11Cu);
    if (table == 0u) {
        return 1u;
    }
    const u32 value = static_cast<u32>(s16_at(game, table + index * 2u)) + 1u;
    return value != 0u ? 1u : 0u;
}

// Packs `second` (a2), `third` (a3) and the 4 bytes at self+0x4AC into a frame block and passes it to the virtual
// +0xF4 of the component at self+0x538 as (component, 0, -1, 0xC, block, 0x10).
GT_FUNCTION(0x088ECC74u, func_088ECC74, Word, (Game &game, u32 self, u32, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), second);
    put(game, frame.at(4u), third);
    for (u32 i = 0u; i != 4u; ++i) put8(game, frame.at(8u) + i, u8_at(game, self + 0x4ACu + i));
    const u32 component = word(game, self + 0x538u);
    return call_virtual(game, component, 0xF4u, {component, 0u, 0xFFFFFFFFu, 0xCu, frame.at(0u), 0x10u}).v0;
}

// Destructor: sets the vtable at self to 0x08CC3970, frees the objects at +0x120 and +0x544, releases +0x118 and +0xAC,
// calls the virtual +4 of +0x114, then resets the holders at +0x1C8 and +0xEC and tail-jumps to reset +0xC4.
GT_FUNCTION(0x088ED12Cu, func_088ED12C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x120u);
        put(game, self, 0x08CC3970u);
        if (first != 0u) func_08B61FC0(game, first);
        const u32 second = word(game, self + 0x544u);
        if (second != 0u) func_08B61FC0(game, second);
        const u32 first_owned = word(game, self + 0x118u);
        if (first_owned != 0u) {
            func_088EF034(game, first_owned);
            func_08B64654(game, first_owned);
        }
        const u32 listener = word(game, self + 0x114u);
        if (listener != 0u) call_virtual(game, listener, 4u, {listener});
        const u32 second_owned = word(game, self + 0xACu);
        if (second_owned != 0u) {
            func_088EF428(game);
            func_08B64654(game, second_owned);
        }
        func_08B28DC4(game, self + 0x1C8u);
        func_08B28DC4(game, self + 0xECu);
    }
    return func_08B28DC4(game, self + 0xC4u);
}

} // namespace gt::game
