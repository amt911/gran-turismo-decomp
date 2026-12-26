// Structured rewrites of functions from 08ACBFF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object self (a0): sets byte +0x305, clears +0x306 and +0x304, builds a record {0, 0x08ACE964, self, 0x800},
// gets an id from 0x08B2E314(3, 0) -> 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0x300.
GT_FUNCTION(0x08ACCCB4u, func_08ACCCB4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put8(game, self + 0x305u, 1u);
    put8(game, self + 0x306u, 0u);
    put8(game, self + 0x304u, 0u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0x800u);
    put(game, frame.at(8u), 0x08ACE964u);
    put(game, frame.at(0xCu), self);
    const u32 answer = func_08B2E314(game, 3u, 0u);
    const u32 id = func_08B2E134(game, answer);
    const u32 handle = func_08B1B92C(game, frame.at(8u), frame.at(0u), id, 0u);
    put(game, self + 0x300u, handle);
}

// Per-slot update: the slot at base + 236 * index has a flag byte at +0x41D. When set, calls 0x08ACD4F0(base, slot + 0x334)
// and 0x08ACD404(base, slot + 0x334) and clears the flag. v0 = 236 * index when nothing is done, else the last call's v0.
GT_FUNCTION(0x08ACD55Cu, func_08ACD55C, Void, (Game &game, u32 base, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 offset = index * 236u;
    const u32 slot = base + offset;
    const u32 entry = slot + 0x334u;
    const u32 flag = u8_at(game, slot + 0x41Du);
    if (flag != 0u) {
        func_08ACD4F0(game, base, entry);
        func_08ACD404(game, base, entry);
        put8(game, slot + 0x41Du, 0u);
    }
}

// Releases the pending pointer at self(a1) + 0xD0 (cleared first). When it was set: 0x08B344E0(self + 0x80), clears byte +0xD4,
// 0x08B3457C(self + 0x80) and tail-calls 0x08B1B99C(pointer).
GT_FUNCTION(0x08ACD7F4u, func_08ACD7F4, Void, (Game &game, u32, u32 self)) {
    const u32 pending = word(game, self + 0xD0u);
    put(game, self + 0xD0u, 0u);
    if (pending == 0u) return;
    u32 released;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, self + 0x80u);
        put8(game, self + 0xD4u, 0u);
        gt_libc_page_heap_heap_unlock(game, self + 0x80u);
        released = pending;
    }
    func_08B1B99C(game, released);
}

// a0 = base, a1 = index: the record at base + 240 * index has a byte at +0x4F5; when zero, returns 0. Otherwise runs
// 0x08ACD8B4(base, entry), 0x08B24278(word at record+0x4C8), 0x08ACDC00(base, entry), 0x08ACD7F4(base, entry) (entry =
// record + 0x420), clears the byte and returns the last call's v0.
GT_FUNCTION(0x08ACDC90u, func_08ACDC90, Void, (Game &game, u32 base, u32 index)) {
    const u32 record = base + index * 240u;
    const u32 entry = record + 0x420u;
    if (u8_at(game, record + 0x4F5u) == 0u) {
        return;
    }
    Frame frame(game, 0x10u);
    func_08ACD8B4(game, base, entry);
    func_08B24278(game, word(game, record + 0x4C8u));
    func_08ACDC00(game, base, entry);
    func_08ACD7F4(game, base, entry);
    put8(game, record + 0x4F5u, 0u);
}

// Object self (a1): sets byte +0xD4, builds a record {0, 0x08ACDBF4, self, 0x2800}, gets an id via 0x08B2E314(3, 0) ->
// 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0xD0.
GT_FUNCTION(0x08ACEA1Cu, func_08ACEA1C, Void, (Game &game, u32, u32 self)) {
    Frame frame(game, 0x20u);
    put8(game, self + 0xD4u, 1u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0x2800u);
    put(game, frame.at(8u), 0x08ACDBF4u);
    put(game, frame.at(0xCu), self);
    const u32 answer = func_08B2E314(game, 3u, 0u);
    const u32 id = func_08B2E134(game, answer);
    const u32 handle = func_08B1B92C(game, frame.at(8u), frame.at(0u), id, 0u);
    put(game, self + 0xD0u, handle);
}

// Constructor of the large record self (a0): stores vtable 0x08CD6B28 at word(self), sets up the sub-objects at +4, +0x18,
// +0x2C and +0x40, clears bytes +0x160 and +0x162, initialises the blocks from +0x164 on, links +0x244 = self + 0x240,
// zeroes +0x300..+0x330, sets +0x510 = 4, +0x514 = -1, +0x518 = 0, releases +4/+0x18/+0x2C (0x08B2EEB8), calls
// 0x08C7AD70() and clears word(self + 0x240). v0 = 0x08C7AD70's answer.
GT_FUNCTION(0x08ACECFCu, func_08ACECFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CD6B28u);
    func_08B2EE10(game, self + 4u, 2u, 0x300u);
    func_08B2EE10(game, self + 0x18u, 2u, 0x303u);
    func_08B2EDD4(game, self + 0x2Cu, 0x08CB49D4u);
    func_08B0CC04(game, self + 0x40u);
    put8(game, self + 0x160u, 0u);
    put8(game, self + 0x162u, 0u);
    func_08B28DCC(game, self + 0x164u);
    put(game, self + 0x244u, self + 0x240u);
    put(game, self + 0x300u, 0u);
    put(game, self + 0x30Cu, 0u);
    put(game, self + 0x314u, 0u);
    put(game, self + 0x31Cu, 0u);
    put(game, self + 0x328u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x330u, 0u);
    func_08B28D34(game, self + 0x334u);
    func_08B28D34(game, self + 0x360u);
    func_08B28D34(game, self + 0x38Cu);
    func_08B28DCC(game, self + 0x3B8u);
    func_08B28DCC(game, self + 0x420u);
    func_08B28D34(game, self + 0x448u);
    func_08B28D34(game, self + 0x474u);
    func_08B28DCC(game, self + 0x4A0u);
    put(game, self + 0x510u, 4u);
    put(game, self + 0x514u, 0xFFFFFFFFu);
    put(game, self + 0x518u, 0u);
    func_08B2EEB8(game, self + 4u);
    func_08B2EEB8(game, self + 0x18u);
    func_08B2EEB8(game, self + 0x2Cu);
    call_address(game, 0x08C7AD70u, {});
    put(game, self + 0x240u, 0u);
}

// Fills the settings record self (a0): this[0] = -2, words +0x420/+0x424/+0x428 = 1, float +0x42C = 4.0f, bytes +0x10
// and +0xC = 1, word +8 = 0x20, bytes +4, +6, +0xD, +0xE, +0xF and words +0x414, +0x418, +0x41C, +0x430 = 0; formats the
// name at +0x11 via 0x08B2DE38(buf, 0x20) and 0x08B37640(self + 0x11, 0x08CB49E0, buf); copies the 5 bytes at 0x08CB4A00
// to self + 0x211. v0 = first four source bytes, v1 = the fifth.
GT_FUNCTION(0x08AD04ACu, func_08AD04AC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0xFFFFFFFEu);
    put(game, self + 0x428u, 1u);
    put(game, self + 0x420u, 1u);
    put(game, self + 0x424u, 1u);
    put8(game, self + 0x10u, 1u);
    put_float(game, self + 0x42Cu, 4.0f);
    put8(game, self + 0xCu, 1u);
    put(game, self + 8u, 0x20u);
    put8(game, self + 4u, 0u);
    put8(game, self + 6u, 0u);
    put8(game, self + 0xDu, 0u);
    put8(game, self + 0xEu, 0u);
    put8(game, self + 0xFu, 0u);
    put(game, self + 0x414u, 0u);
    put(game, self + 0x418u, 0u);
    put(game, self + 0x41Cu, 0u);
    put(game, self + 0x430u, 0u);
    func_08B2DE38(game, frame.at(0u), 0x20u);
    gt_libc_sprintf(game, self + 0x11u, 0x08CB49E0u, frame.at(0u));
    const u32 first = unaligned_word(game, 0x08CB4A00u);
    put_unaligned(game, self + 0x211u, first);
    const u32 fifth = u8_at(game, 0x08CB4A04u);
    put8(game, self + 0x215u, fifth);
}

// Resets the record self (a0), leaf: zeroes the 12-byte blocks at +0x40, +0x4C, +0x58, +0x64 except floats 1.0 at +0x54
// and +0x5C; word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
GT_FUNCTION(0x08AD1098u, func_08AD1098, Void, (Game &game, u32 self)) {
    put(game, self + 0x70u, 0u);
    put_float(game, self + 0x74u, 1.0f);
    put8(game, self + 0x78u, 0u);
    put8(game, self + 0x79u, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    put_float(game, self + 0x54u, 1.0f);
    put(game, self + 0x58u, 0u);
    put_float(game, self + 0x5Cu, 1.0f);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
}

// Same reset as 0x08AD1098 (self in a0): zeroes the blocks at +0x40, +0x4C, +0x58, +0x64 with floats 1.0 at +0x54 and
// +0x5C, word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
GT_FUNCTION(0x08AD1168u, func_08AD1168, Word, (Game &game, u32 self)) {
    put(game, self + 0x70u, 0u);
    put_float(game, self + 0x74u, 1.0f);
    put8(game, self + 0x78u, 0u);
    put8(game, self + 0x79u, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    put_float(game, self + 0x54u, 1.0f);
    put(game, self + 0x58u, 0u);
    put_float(game, self + 0x5Cu, 1.0f);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    return self + 0x40u;
}

} // namespace gt::game
