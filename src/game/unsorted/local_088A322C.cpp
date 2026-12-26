// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 virtual_call(Game &game, u32 object, u32 slot) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second, u32 third) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second, third}).v0;
}

} // namespace

// 0x088A322C (a0 = object): teardown. The word +0x1C is cleared; the objects at +0x54 (after 0x0894CE2C), +0x3C and +0x44 (with byte
// +0x40) are released through their virtual +4 and cleared; the one at +0x58's second word (+0x5C) through its virtual +0, then +0x58
// is cleared and +0x5C gets the shared object 0x08D75F20 (built on first use behind the guard byte 0x08D75F18: vtable 0x08CC28B0,
// 0x08B6441C / 0x08B64494); +0x50 gets its virtual +0xC then +4 (and +0x24 .. +0x30 cleared); the blocks at +0x10, +0xC, +0x20 are
// freed (0x08B61FC0), the array of 0x430-byte objects at +8 destroyed from the end (virtual +0) and freed, then +0x4C, and the array of
// 0x14-byte records at +0x60 (0x0892C0B8 each) freed, with +0x14 cleared.
GT_FUNCTION(0x088A322Cu, func_088A322C, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 self = a0;  // s2
    Frame frame(game, 0x20u);
    u32 current = word(game, self + 0x54u);  // a0
    put(game, self + 0x1Cu, 0u);
    if (current != 0u) {
        func_0894CE2C(game, current);
        current = word(game, self + 0x54u);
        if (current != 0u) virtual_call(game, current, 4u);
        put(game, self + 0x54u, 0u);
    }
    current = word(game, self + 0x3Cu);
    if (current != 0u) {
        virtual_call(game, current, 4u);
        put(game, self + 0x3Cu, 0u);
    }
    current = word(game, self + 0x44u);
    if (current != 0u) {
        virtual_call(game, current, 4u);
        put(game, self + 0x44u, 0u);
        put8(game, self + 0x40u, 0u);
    }
    u32 other = word(game, self + 0x58u);  // a1
    if (other != 0u) {
        const u32 shared = 0x08D75F20u;  // s3
        const u32 guard = 0x08D75F18u;   // s1
        current = word(game, self + 0x5Cu);
        if (current != 0u) {
            virtual_call(game, current, 0u);
            put(game, self + 0x5Cu, 0u);
            put(game, self + 0x58u, 0u);
        }
        put(game, self + 0x58u, 0u);
        answer = static_cast<u32>(s8_at(game, guard));
        if (answer != 0u) {
        } else if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, shared, 0x08CC28B0u);
            func_08B64494(game, guard);
        }
        put(game, self + 0x5Cu, shared);
    }
    current = word(game, self + 0x50u);
    if (current != 0u) {
        virtual_call(game, current, 0xCu);
        current = word(game, self + 0x50u);
        if (current != 0u) virtual_call(game, current, 4u);
        put(game, self + 0x50u, 0u);
        put(game, self + 0x24u, 0u);
        put(game, self + 0x28u, 0u);
        put(game, self + 0x2Cu, 0u);
        put(game, self + 0x30u, 0u);
    }
    for (const u32 offset : {0x10u, 0xCu, 0x20u}) {
        current = word(game, self + offset);
        if (current != 0u) {
            func_08B61FC0(game, current);
            put(game, self + offset, 0u);
        }
    }
    u32 array = word(game, self + 8u);  // a1
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        u32 end = array + count * 0x430u;  // s0
        u32 last = end - 0x430u;           // v1
        if (array != end) {
            u32 cursor = last;  // s1
            for (;;) {
                const u32 vtable = word(game, cursor);
                end = last;
                const u32 function = word(game, vtable);
                cursor -= 0x430u;
                call_address(game, function, {last});
                const u32 start = word(game, self + 8u);
                last = end - 0x430u;
                if (end == start) break;
            }
        }
        func_08B61FC0(game, end - 0x10u);
        put(game, self + 8u, 0u);
    }
    current = word(game, self + 0x4Cu);
    if (current != 0u) {
        func_08B61FC0(game, current);
        put(game, self + 0x4Cu, 0u);
    }
    array = word(game, self + 0x60u);  // a1
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        u32 end = array + count * 0x14u;  // s0
        if (array != end) {
            do {
                end -= 0x14u;
                func_0892C0B8(game, end);
            } while (end != word(game, self + 0x60u));
        }
        func_08B61FC0(game, end - 4u);
        put(game, self + 0x60u, 0u);
    }
    put(game, self + 0x14u, 0u);
}

} // namespace gt::game
