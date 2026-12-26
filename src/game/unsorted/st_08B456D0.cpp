// Structured rewrites of functions from 08B456D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B456D0 {

using namespace gt::game::structured;

// Calls 0x08B2E05C and passes its 64-bit result minus the object's field at +0x4890 (with borrow) to 0x08B6F518, which
// returns the 64-bit answer. a0 = the object.
void func_08B46270(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u64 result = call_wide(rt, ctx, 0x08B2E05Cu);
    const u64 field = static_cast<u64>(word(rt, object + 0x4894u)) << 32 | word(rt, object + 0x4890u);
    const u64 difference = result - field;
    call_full(rt, ctx, 0x08B6F518u, {static_cast<u32>(difference), static_cast<u32>(difference >> 32), 1000u, 0u});
}

} // namespace st_08B456D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B456D0;

// Calls 0x08B3F8C0(a0 + 0x76, a0 + 0x70) and returns a0 + 0x76.
GT_FUNCTION(0x08B462F8u, func_08B462F8, Word, (Game &game, u32 base)) {
    Frame frame(game, 0x10u);
    func_08B3F8C0(game, base + 0x76u, base + 0x70u);
    return base + 0x76u;
}

// a0 = self, a1 = object: when 0x08B47CE0(self, object) is non-zero, walks the eight 0x16-byte records at self + 0x489C
// until 0x08B3F910(record) answers 0 and calls 0x08B3F7CC(record, object + 0x1A). Returns the first answer.
GT_FUNCTION(0x08B46444u, func_08B46444, Word, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 found = func_08B47CE0(game, self, object);
    if (found != 0u) {
        u32 record = self + 0x489Cu;
        for (u32 index = 0u; index != 8u; ++index) {
            if (func_08B3F910(game, record) == 0u) {
                func_08B3F7CC(game, record, object + 0x1Au);
                break;
            }
            record += 0x16u;
        }
    }
    return found;
}

// Constructor of the 0x08CDAAB8 object: 0x08B485C8(self), the vtable, the parts at +0x48 and +0x76, the status from
// 0x08B2E05C stored at +0x4890..+0x4898, eight 0x16-byte records at +0x489C initialised, 0x08B1FDA4(self + 0x2C), six
// bytes at +0x70 cleared, then memset(self + 0x8D, 0, 0x4800) tail-called.
GT_FUNCTION(0x08B47588u, func_08B47588, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        func_08B485C8(game, self);
        put(game, self, 0x08CDAAB8u);
        func_08B28DCC(game, self + 0x48u);
        func_08B3FA98(game, self + 0x76u);
        put8(game, self + 0x8Cu, 0u);
        const u64 status = func_08B2E05C(game);
        put(game, self + 0x4890u, static_cast<u32>(status));
        put(game, self + 0x4894u, static_cast<u32>(status >> 32));
        put(game, self + 0x4898u, 0xFFFFFFFFu);
        u32 record = self + 0x489Cu;
        for (u32 index = 0u; index != 8u; ++index) {
            func_08B3FA98(game, record);
            record += 0x16u;
        }
        func_08B1FDA4(game, self + 0x2Cu);
        for (u32 offset = 0u; offset != 6u; ++offset) put8(game, self + 0x70u + offset, 0u);
    }
    gt_libc_memset(game, self + 0x8Du, 0u, 0x4800u);
}

// a0 = container (virtual slot 0x14 runs first, slot 0x18 last), a1 = key, a2/a3 = two contexts given the entry's blocks
// at +4 / +0x1A through 0x08B3F7CC. The list starts at container + 0x30 and follows its +8 links; the entry whose first
// word equals the key wins. Returns 1 on a hit, 0 otherwise.
GT_FUNCTION(0x08B47708u, func_08B47708, Word, (Game &game, u32 container, u32 key, u32 first_context, u32 second_context)) {
    Frame frame(game, 0x20u);
    call_virtual(game, container, 0x14u, {container});
    for (u32 node = word(game, container + 0x30u); node != 0u; node = word(game, node + 8u)) {
        const u32 entry = word(game, node);
        if (key != word(game, entry)) continue;
        if (first_context != 0u) func_08B3F7CC(game, first_context, entry + 4u);
        if (second_context != 0u) func_08B3F7CC(game, second_context, entry + 0x1Au);
        call_virtual(game, container, 0x18u, {container});
        return 1u;
          // v0 = 1 set after the call (the caller sees it either way)
    }
    call_virtual(game, container, 0x18u, {container});
    return 0u;
}

// Resets the object at a0: clears words +4, +8, +0x18..+0x24, +0x38, +0x40/+0x44 and byte +0x3C, runs 0x08B1FDA4 on
// self + 0xC and stores a1 at +0x28. Returns 1.
GT_FUNCTION(0x08B47C50u, func_08B47C50, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    func_08B1FDA4(game, self + 0xCu);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x28u, value);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x38u, 0u);
    put8(game, self + 0x3Cu, 0u);
    return 1u;
}

// If self (a0) has a function at +0x20, calls it with a1 as its first argument and self + 0x24 as its second; returns 1
// in v0 on entry, or the callee's v0 when it ran.
GT_FUNCTION(0x08B47CE0u, func_08B47CE0, Word, (Game &game, u32 self, u32 argument1)) {
    Frame frame(game, 0x10u);
    const u32 function = word(game, self + 0x20u);
    if (function == 0u) return 1u;
    return call_pointer(game, function, {argument1, word(game, self + 0x24u)}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08B46270u, gt::game::st_08B456D0::func_08B46270, gt::ReturnKind::DoubleWord);
