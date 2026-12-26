// Structured rewrites of functions from 08A947F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets +0x18 to a1. With a1 non-zero, +0x14 is re-made by 0x08B35840 and its old value is copied into the new buffer
// and freed; with a1 zero +0x14 is freed and both fields are cleared. Finally +0x1C takes the new +0x18 when smaller.
GT_FUNCTION(0x08A947F0u, func_08A947F0, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    u32 end;
    if (value == 0u) {
        const u32 old = word(game, self + 0x14u);
        if (old != 0u) gt_libc_free(game, old);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x18u, 0u);
        end = 0u;
    } else {
        end = word(game, self + 0x18u);
        if (value != end) {
            const u32 limit = word(game, self + 0x20u);
            const u32 old = word(game, self + 0x14u);
            put(game, self + 0x18u, value);
            const u32 buffer = static_cast<u32>(gt_libc_memalign(game, limit, value));
            put(game, self + 0x14u, buffer);
            if (old != 0u) {
                const u32 cap = word(game, self + 0x1Cu);
                const u32 count = word(game, self + 0x18u);
                gt_libc_memcpy(game, buffer, old, count < cap ? count : cap);
                gt_libc_free(game, old);
            }
            end = word(game, self + 0x18u);
        }
    }
    const u32 smaller = end < word(game, self + 0x1Cu) ? 1u : 0u;
    if (smaller != 0u) put(game, self + 0x1Cu, end);
    return smaller;
}

// Converts the signed byte at self+0x14 to a double (0x08B71CE0); a negative byte has 256.0 (a3 = 0x40700000) applied
// to it by 0x08B71328. Returns the resulting double in v0/v1.
GT_FUNCTION(0x08A97534u, func_08A97534, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const s32 byte = s8_at(game, a0 + 0x14u);
    const u64 value = func_08B71CE0(game, static_cast<u32>(byte));
    if (byte < 0) {
        return func_08B71328(game, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, 0x40700000u);
    }
    return value;
}

// When mode (a2) is 1: builds a handle with 0x08A97894(&frame), checks the handle and the object at *a3, calls the object's
// virtual +0x30, stores (result != 0) at handle+0x14 and destroys the handle. v0 is that flag, or 1 for any other mode.
GT_FUNCTION(0x08A978D4u, func_08A978D4, Word, (Game &game, u32, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x20u);
    if (mode == 1u) {
        func_08A97894(game, frame.at(0u), a1);
        const u32 handle = word(game, frame.at(0u));
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = call_virtual(game, object, 0x30u, {object}).v0;
        const u32 flag = result != 0u ? 1u : 0u;
        put8(game, handle + 0x14u, flag);
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    return 1u;
}

// Tails into 0x08C2E514(begin = *(a0+0x14), begin + a1*4, end = *(a0+0x18)).
GT_FUNCTION(0x08A99680u, func_08A99680, Void, (Game &game, u32 base, u32 index)) {
    const u32 begin = word(game, base + 0x14u);
    const u32 end = word(game, base + 0x18u);
    func_08C2E514(game, begin, begin + index * 4u, end);
}

// a0 = an object: 0x08AA97D4(a0) initialises it; registers eleven (global string, vtable) entries in the map at
// a0+8 through 0x08C338D4, each with a freshly allocated 8-byte node, and releases each temporary string.
GT_FUNCTION(0x08AA9D84u, func_08AA9D84, Void, (Game &game, u32 a0)) {
    const u32 map_object = a0 + 8u;
    Frame frame(game, 0x60u);
    func_08AA97D4(game, a0);
    struct Registration {
        u32 string_global;
        u32 vtable;
        u32 slot;
        u32 byte;
    };
    const Registration registrations[] = {
        {0x08CDF804u, 0x08CD53A8u, 0x40u, 0x15u},
        {0x08CDF7FCu, 0x08CD53E8u, 0x3Cu, 0x14u},
        {0x08CDF7F8u, 0x08CD5408u, 0x38u, 0x13u},
        {0x08CDF7F4u, 0x08CD5428u, 0x34u, 0x12u},
        {0x08CDF7F0u, 0x08CD5448u, 0x30u, 0x11u},
        {0x08CDF7DCu, 0x08CD54E8u, 0x2Cu, 0x10u},
        {0x08CDF7D4u, 0x08CD5528u, 0x28u, 0x0Fu},
        {0x08CDF7D0u, 0x08CD5548u, 0x24u, 0x0Eu},
        {0x08CDF7CCu, 0x08CD5568u, 0x20u, 0x0Du},
        {0x08CDF7C8u, 0x08CD55C8u, 0x1Cu, 0x0Cu},
        {0x08CDF7C4u, 0x08CD55A8u, 0x18u, 0x0Bu},
    };
    for (const Registration &entry : registrations) {
        const u32 slot = frame.at(entry.slot);
        func_08B85EB8(game, slot, word(game, entry.string_global), frame.at(entry.byte));
        const u32 value_slot = func_08C338D4(game, map_object, slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, entry.vtable);
        put(game, node + 4u, 0u);
        put(game, value_slot, node);
        const u32 text = word(game, slot);
        const u32 representation = text - 0xCu;
        if (representation != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
            // the release gets its own stack byte, 0xB below the constructor's
            if (remaining <= 0) func_08B8542C(game, representation);
        }
    }
}

// a1 = a bag object, a2 = a holder whose word +0 is an object: writes the low byte of object->vtable[0xC]()
// into the bag's target (bag+0x1C, else the word at *(bag+0x18)+0xC).
GT_FUNCTION(0x08AAC738u, func_08AAC738, Void, (Game &game, u32, u32 bag, u32 holder)) {
    Frame frame(game, 0x10u);
    u32 target = word(game, bag + 0x1Cu);
    if (target == 0u) {
        target = word(game, bag + 0x18u);
        if (target == 0u) gt_core_null_object_check(game);
        target = word(game, target + 0xCu);
    }
    const u32 object = word(game, holder);
    if (object != 0u) {
        const u32 value = call_virtual(game, object, 0x30u, {object}).v0;
        put8(game, target, value);
    }
}

} // namespace gt::game
