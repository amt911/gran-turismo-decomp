// Structured rewrites of functions from 08AEDC44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08AEDA20(0x08C92370) and, when it returns an object, stores the low byte of a1 into its byte at +0x3B.
GT_FUNCTION(0x08AEDC44u, func_08AEDC44, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, value = a1;
    Frame frame(game, 0x10u);
    const u32 object = func_08AEDA20(game, self, 0x08C92370u);
    if (object != 0u) put8(game, object + 0x3Bu, value);
}

// Takes the 0x08D41AD0 lock, scans the word table at +0x500 for `target` (count at +0x510), releases the lock; with a
// non-zero `wait` it signals 0x08C7AA10(+0x4FC, 1 << target) and starts over while the target is found or held at +0x514.
// Returns 1 when found (or held at +0x514), else 0.
GT_FUNCTION(0x08AEEFD4u, func_08AEEFD4, Word, (Game &game, u32 target, u32 a1)) {
    constexpr u32 kState = 0x08D41AD0u;
    const bool wait = a1 != 0u;
    Frame frame(game, 0x30u);
    u32 found = 0u;
    for (;;) {
        call_address(game, 0x08C7AA20u, {word(game, kState + 0x4F8u), 1u, 0u});
        found = 0u;
        const s32 limit = signed_of(word(game, kState + 0x510u));
        if (limit > 0) {
            const u32 base = word(game, kState + 0x50Cu);
            const u32 table = word(game, kState + 0x500u);
            const s32 divisor = signed_of(word(game, kState + 0x504u));
            u32 index = 0u;
            for (;;) {
                const s32 position = signed_of(base + index);
                const u32 slot = table + static_cast<u32>(remainder(position, divisor)) * 32u;
                index += 1u;
                if (word(game, slot) == target) {
                    found = 1u;
                    break;
                }
                if (signed_of(index) >= limit) break;
            }
        }
        const u32 answer = word(game, kState + 0x514u) == target ? 1u : found;
        call_address(game, 0x08C7AA08u, {word(game, kState + 0x4F8u), 1u});
        if (answer == 0u || !wait) {
            return answer;
        }
        call_address(game, 0x08C7AA10u, {word(game, kState + 0x4FCu), 1u << (target & 31u), 0x20u, 0u, 0u});
    }
}

// Calls 0x08AF07C8(index, value) for every entry of the 0x08D41AD0 table (count at +0x544); v0 = 0x08D41AD0 when empty,
// else the result of the last count test.
GT_FUNCTION(0x08AF0910u, func_08AF0910, Void, (Game &game, u32 value)) {
    constexpr u32 kTable = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    const s32 count = signed_of(word(game, kTable + 0x544u));
    if (count <= 0) return;
    u32 index = 0u;
    u32 more;
    do {
        func_08AF07C8(game, index, value);
        const u32 limit = word(game, kTable + 0x544u);
        index += 1u;
        more = signed_of(index) < signed_of(limit) ? 1u : 0u;
    } while (more != 0u);
}

// Once per object (byte flag at +0x310 set on entry; a set flag returns it in v0): runs the vtable +0xC of the handler at
// +0x2B0 (or 0x08B56790 with 6) and 0x08B4E734 / 0x08B507B8 on the block at +0x2C0, then stores the negated floats
// +0x20..+0x28 of the block into +0x300..+0x308 and clears +0x30C.
GT_FUNCTION(0x08AF1378u, func_08AF1378, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 flag = u8_at(game, self + 0x310u);
    if (flag != 0u) return;
    put8(game, self + 0x310u, 1u);
    const u32 block = self + 0x2C0u;
    const u32 object = word(game, self + 0x2B0u);
    if (object != 0u) {
        call_virtual(game, object, 0xCu, {frame.at(0u), object, 0u, 1u});
        func_08B4E734(game, block, frame.at(0u));
        func_08B507B8(game, block);
    } else {
        func_08B56790(game, 6u, block, 0u, 1u);
    }
    put_float(game, self + 0x300u, -float_at(game, block + 0x20u));
    put_float(game, self + 0x304u, -float_at(game, block + 0x24u));
    put(game, self + 0x30Cu, 0u);
    put_float(game, self + 0x308u, -float_at(game, block + 0x28u));
}

// Switches the graphics state around a draw: fills a 0x40-byte frame block, scales its +0x38 float by this[0x20], hands it
// back, draws through 0x08AF22A4(this, a1) between state toggles and calls 0x08B58218(4) when byte this[0x24] is set.
GT_FUNCTION(0x08AF219Cu, func_08AF219C, Word, (Game &game, u32 a0, u32 a1_given)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 self = a0, a1 = a1_given;
    Frame frame(game, 0x50u);
    func_08B56A00(game, 1u);
    func_08B569A0(game);
    func_08B567F4(game, frame.at(0u));
    const float scale = float_at(game, self + 0x20u);
    put_float(game, frame.at(0x38u), psp_mul(float_at(game, frame.at(0x38u)), scale));
    func_08B568DC(game, frame.at(0u));
    func_08B56A00(game, 0u);
    func_08AF22A4(game, self, a1);
    func_08B56A00(game, 1u);
    func_08B56940(game);
    func_08B56A00(game, 0u);
    answer = u8_at(game, self + 0x24u); result = answer;
    if (answer != 0u) return func_08B58218(game, 4u);
    return result;
}

// Calls vtable[0x10](object, a1, a2) on every object pointer in the list [self+4, self+8).
GT_FUNCTION(0x08AF2500u, func_08AF2500, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, arg1 = a1, arg2 = a2;
    Frame frame(game, 0x20u);
    const u32 end = word(game, self + 8u);
    for (u32 cursor = word(game, self + 4u); cursor != end; cursor += 4u) {
        const u32 object = word(game, cursor);
        call_virtual(game, object, 0x10u, {object, arg1, arg2});
    }
}

// Calls vtable[0xC](object, a1, a2) on every object pointer in the list [self+4, self+8).
GT_FUNCTION(0x08AF25D0u, func_08AF25D0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, arg1 = a1, arg2 = a2;
    Frame frame(game, 0x20u);
    const u32 end = word(game, self + 8u);
    for (u32 cursor = word(game, self + 4u); cursor != end; cursor += 4u) {
        const u32 object = word(game, cursor);
        call_virtual(game, object, 0xCu, {object, arg1, arg2});
    }
}

// Stores a1 into a0, gets a 16-byte record from 0x08AF296C(a1) and tail-calls 0x08BD3210(record, record[0], record[4]).
GT_FUNCTION(0x08AF2B70u, func_08AF2B70, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, value = a1;
    {
        Frame frame(game, 0x10u);
        put(game, self, value);
        const u32 record = func_08AF296C(game, value);
        const u32 first = word(game, record), second = word(game, record + 4u);
        frame.close();
        func_08BD3210(game, record, first, second);
    }
}

// Allocates a 0xA8-byte record with 0x08B62344 and fills it with a, b, 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50,
// +0x58, +0x5C, bytes 1 at +0x4C, +0x54, +0x55 and zero elsewhere; out[0] = record. The guarded static at 0x08D77280 is
// acquired once (0x08B6441C / 0x08B64494, setting 0x08D77288 = 0x08CD7138); out[4] = 0x08D77288.
GT_FUNCTION(0x08AF2ECCu, func_08AF2ECC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    const u32 out = a0, first = a1, second = a2;
    constexpr u32 kGuard = 0x08D77280u, kInstance = 0x08D77288u;
    Frame frame(game, 0x20u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0xA8u));
    put(game, record + 0x40u + 8u, 0u);
    put(game, record + 0x40u + 4u, 0u);
    put(game, record, first);
    put(game, record + 4u, second);
    put_float(game, record + 0x18u, 0.5f);
    put_float(game, record + 0x60u, 2000.0f);
    put8(game, record + 0x54u, 1u);
    put_float(game, record + 0x50u, 1.0f);
    put(game, record + 0x40u, 0u);
    for (const u32 offset : {8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u, 0x34u}) put(game, record + offset, 0u);
    put8(game, record + 0x55u, 1u);
    put_float(game, record + 0x58u, 1.0f);
    put_float(game, record + 0x5Cu, 1.0f);
    put(game, record + 0x38u, 0u);
    put(game, record + 0x3Cu, 0u);
    put8(game, record + 0x4Cu, 1u);
    put(game, record + 0xA4u, 0u);
    put(game, record + 0x28u, 0u);
    put(game, record + 0x2Cu, 0u);
    put(game, record + 0x30u, 0u);
    put(game, out, record);
    answer = static_cast<u32>(s8_at(game, kGuard));
    if (answer == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, kGuard));
        if (acquired != 0u) {
            put(game, kInstance, 0x08CD7138u);
            func_08B64494(game, kGuard);
        }
    }
    put(game, out + 4u, kInstance);
}

// Lets the handler at object[4] (or object[8]) fill a frame block through its vtable +0xC, lowers the frame's +0x30
// float by object[0xC] and passes the block to 0x08B4E734(self, block); with no handler 0x08AF4088(self, object) runs.
// v0 = self.
GT_FUNCTION(0x08AF3000u, func_08AF3000, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, object = a1;
    Frame frame(game, 0x50u);
    u32 handler = word(game, object + 4u);
    if (handler == 0u) handler = word(game, object + 8u);
    if (handler == 0u) {
        func_08AF4088(game, self, object);
    } else {
        call_virtual(game, handler, 0xCu, {frame.at(0u), handler});
        const float lowered = float_at(game, frame.at(0x30u)) - float_at(game, object + 0xCu);
        put_float(game, frame.at(0x30u), lowered);
        func_08B4E734(game, self, frame.at(0u));
    }
    return self;
}

// Calls 0x08AF43B4(this) and 0x08AF43D0(this, a2), then tail-calls 0x08AF43EC(this, a3).
GT_FUNCTION(0x08AF4408u, func_08AF4408, Void, (Game &game, u32 a0, u32 a1, u32 a2_given, u32 a3_given)) {
    const u32 self = a0, a2 = a2_given, a3 = a3_given;
    {
        Frame frame(game, 0x10u);
        func_08AF43B4(game, self, a1);
        func_08AF43D0(game, self, a2);
        frame.close();
        func_08AF43EC(game, self, a3);
    }
}

} // namespace gt::game
