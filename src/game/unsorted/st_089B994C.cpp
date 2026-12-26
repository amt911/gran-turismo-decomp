// Structured rewrites of functions from 089B994C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Installs the vtables 0x08CCA7C8 at self and 0x08CCA978 at self+0x38, calls 0x089B8884(self+0x64), then tail-calls 0x089BBAC8 with self.
GT_FUNCTION(0x089B994Cu, func_089B994C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCA7C8u);
        put(game, self + 0x38u, 0x08CCA978u);
        func_089B8884(game, self + 0x64u);
    }
    return func_089BBAC8(game, self);
}

// // a0 = 1 and a1 = 0xFFFF registers a static object: two setup calls, then six 8-byte table entries copied to
// the frame and each registered with 0x08BFE6E0. Otherwise v0 is the tested argument's 1 or 0xFFFF.
GT_FUNCTION(0x089BA75Cu, func_089BA75C, Word, (Game &game, u32 first, u32 second)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    if (first != 1u) {
        return 1u;
    }
    if (second != 0xFFFFu) {
        return 0xFFFFu;
    }
    func_08A92114(game, 0x08CF4CD0u, 0x08CA5C28u, 0x64u, 0x089BA3F0u, 0x089BE7E4u, 0x089BA414u);
    result = func_0897D534(game, 0x08CF4CC0u, 0x08CA5C28u, 0x089BCE00u, 0x089BCC98u);
    struct Entry {
        u32 table, slot, name, offset;
    };
    const Entry entries[6] = {
        {0x08C8CA30u, 0x08CF4D3Cu, 0x08CA5C30u, 0x28u}, {0x08C8CA28u, 0x08CF4D2Cu, 0x08CA5C38u, 0x20u},
        {0x08C8CA20u, 0x08CF4D1Cu, 0x08CA5C44u, 0x18u}, {0x08C8CA18u, 0x08CF4D0Cu, 0x08CA5C50u, 0x10u},
        {0x08C8CA10u, 0x08CF4CFCu, 0x08CA5C60u, 0x08u}, {0x08C8CA08u, 0x08CF4CECu, 0x08CA5C70u, 0x00u},
    };
    for (const Entry &entry : entries) {
        const u32 low = word(game, entry.table);
        const u32 high = word(game, entry.table + 4u);
        put(game, frame.at(entry.offset), low);
        put(game, frame.at(entry.offset) + 4u, high);
        result = func_08BFE6E0(game, entry.slot, entry.name, frame.at(entry.offset));
    }
    return result;
}

// // a0 = self, a1 = 0x08CF6FDC: builds the subobject 0x08A7E88C(self, 0x08CF6FDC), installs vtables at +0 and
// +0x38, clears +0x3C..+0x54, initializes +0x58 via 0x08A696E4, clears +0x5C and the low ten bits of the word at
// +0x60 (v0 = that word).
GT_FUNCTION(0x089BB87Cu, func_089BB87C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A7E88C(game, self, 0x08CF6FDCu);
    put(game, self, 0x08CB8F58u);
    put(game, self + 0x38u, 0x08CB90F4u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    func_08A696E4(game, self + 0x58u);
    put(game, self + 0x5Cu, 0u);
    const u32 flags = word(game, self + 0x60u) & ~((1u << 10) - 1u);
    put(game, self + 0x60u, flags);
    return flags;
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases the objects at +0x40 and
// +0x3C (0x08A5B930), calls 0x0897D548(self+0x38), then tail-calls 0x08A7D4E4(self).
GT_FUNCTION(0x089BBB3Cu, func_089BBB3C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB8F58u);
        put(game, self + 0x38u, 0x08CB90F4u);
        func_08A69D68(game, self + 0x58u);
        const u32 first = word(game, self + 0x40u);
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = word(game, self + 0x3Cu);
        if (second != 0u) gt_core_object_release_weak(game, second);
        func_0897D548(game, self + 0x38u);
    }
    return func_08A7D4E4(game, self);
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases +0x40 and +0x3C
// (0x08A5B930), calls 0x0897D548(self+0x38) and 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 100, 4).
GT_FUNCTION(0x089BBBB0u, func_089BBBB0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB8F58u);
        put(game, self + 0x38u, 0x08CB90F4u);
        func_08A69D68(game, self + 0x58u);
        const u32 first = word(game, self + 0x40u);
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = word(game, self + 0x3Cu);
        if (second != 0u) gt_core_object_release_weak(game, second);
        func_0897D548(game, self + 0x38u);
        func_08A7D4E4(game, self);
    }
    func_08A5BC54(game, self);
}

// // a0 = self, a1 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x7C of the object at self+0x264 with
// value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BEA14u, func_089BEA14, Word, (Game &game, u32 self, u32 value)) {
    const u32 base = self + 0x2B0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = word(game, self + 0x264u);
        if (object != 0u) call_virtual(game, object, 0x7Cu, {object, value});
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, base));
}

// // a0 = self: calls 0x089E20D0(self), installs vtables at +0 and +0x38, calls 0x08A19CC0(self+0x22C) and
// 0x089C15FC(self+0x264, 0x08CF6ED8), sets +0x2A8 to -1 and byte +0x2AC to 0, calls 0x08B28DCC(self+0x2B0),
// clears byte +0x268 and words +0x2D8/+0x2DC.
GT_FUNCTION(0x089BEC50u, func_089BEC50, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089E20D0(game, self);
    put(game, self, 0x08CCA568u);
    put(game, self + 0x38u, 0x08CCA7A8u);
    func_08A19CC0(game, self + 0x22Cu);
    func_089C15FC(game, self + 0x264u, 0x08CF6ED8u);
    put(game, self + 0x2A8u, 0xFFFFFFFFu);
    put8(game, self + 0x2ACu, 0u);
    func_08B28DCC(game, self + 0x2B0u);
    put8(game, self + 0x268u, 0u);
    put(game, self + 0x2D8u, 0u);
    put(game, self + 0x2DCu, 0u);
}

// a0 = self: locks and unlocks self+0x2B0 (0x08B344E0, 0x08B3457C); returns self+0x264 in v0.
GT_FUNCTION(0x089BF170u, func_089BF170, Word, (Game &game, u32 self)) {
    const u32 member = self + 0x2B0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, member);
    gt_libc_page_heap_heap_unlock(game, member);
    return self + 0x264u;
}

// // a0 = self, a1 = value (low byte kept): locks self+0x2B0 (0x08B344E0), calls virtual +0x60 of the object at
// self+0x264 with value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF39Cu, func_089BF39C, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = a1 & 0xFFu;
    const u32 base = self + 0x2B0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = word(game, self + 0x264u);
        if (object != 0u) call_virtual(game, object, 0x60u, {object, value});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self, f12 = scale: locks self+0x2B0 (0x08B344E0), stores scale at self+0x244, calls virtual +0x6C of
// the object at self+0x264 with f12 = scale when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF568u, func_089BF568, Void, (Game &game, u32 self, float scale)) {
    const u32 base = self + 0x2B0u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, base);
        put_float(game, self + 0x244u, scale);
        const u32 held = word(game, self + 0x264u);
        if (held != 0u) call_virtual(game, held, 0x6Cu, {held}, {scale});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self, f12 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x70 of the object at self+0x264 with
// f12 = value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF5D0u, func_089BF5D0, Void, (Game &game, u32 self, float value)) {
    const u32 base = self + 0x2B0u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = word(game, self + 0x264u);
        if (object != 0u) call_virtual(game, object, 0x70u, {object}, {value});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self: calls 0x089E0288(self), locks self+0x2B0 (0x08B344E0); when self+0x264 is zero, moves the record
// at self+0x22C to the stack (0x089C5680), updates self+0x264 via 0x08A5BAD8 when it is not the temporary,
// releases the temporary (0x08A5B9EC); then unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BFB70u, func_089BFB70, Word, (Game &game, u32 self, u32 a1)) {
    const u32 base = self + 0x2B0u;
    Frame frame(game, 0x20u);
    func_089E0288(game, self, a1);
    gt_libc_page_heap_heap_lock(game, base);
    if (word(game, self + 0x264u) == 0u) {
        func_089C5680(game, frame.at(0u), self + 0x22Cu);
        const u32 slot = self + 0x264u;
        if (slot != frame.at(0u)) gt_core_holder_reset(game, slot, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, base));
}

} // namespace gt::game
