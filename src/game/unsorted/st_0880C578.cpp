// Structured rewrites of functions from 0880C578 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the object held by the global at 0x08CE2994 to 0x0880C3A8.
GT_FUNCTION(0x0880C578u, func_0880C578, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return func_0880C3A8(game, word(game, 0x08CE2994u));
}

// Calls 0x0880D6E8(1, 0xFFFF).
GT_FUNCTION(0x0880D738u, func_0880D738, Word, (Game &game)) {
    return func_0880D6E8(game, 1u, 0xFFFFu);
}

// Hands the object held by the global at 0x08CE29CC to 0x0880DA5C.
GT_FUNCTION(0x0880DB3Cu, func_0880DB3C, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return func_0880DA5C(game, word(game, 0x08CE29CCu));
}

// (table, index < 10): sets flag 0x4000 at +0xE0 of the entry's object; then, if the float at +0x90 of the first object of its
// group of three is <= 0 or its virtual 0x1A4 returns non-zero, calls virtual 0x1A8 and 0x08A0F0CC on each of the three.
GT_FUNCTION(0x0880DC94u, func_0880DC94, Void, (Game &game, u32 table, s32 index)) {
    u32 last_object;
    {
        Frame frame(game, 0x10u);
        if (index >= 10) {
            return;
        }
        u32 first_of_group = 0u;
        u32 entry = 0x2Eu;
        if (index >= 0) {
            first_of_group = static_cast<u32>(index) * 3u;
            entry = static_cast<u32>(index) + 0x2Eu;
        }
        const u32 flagged = word(game, table + entry * 4u + 0x24u);
        const u32 group = table + (first_of_group + 5u) * 4u + 0x180u;
        const u32 flags = word(game, flagged + 0xE0u) | 0x4000u;
        put(game, flagged + 0xE0u, flags);
        const u32 leader = word(game, group);
        if (!(float_at(game, leader + 0x90u) <= 0.0f) && call_virtual(game, leader, 0x1A4u, {leader}).v0 == 0u) return;
        for (u32 member = 0u;; ++member) {
            const u32 slot = group + member * 4u;
            const u32 object = word(game, slot);
            call_virtual(game, object, 0x1A8u, {object, 0u});
            last_object = word(game, slot);
            if (member == 2u) break;
            func_08A0F0CC(game, last_object);
        }
    }
    func_08A0F0CC(game, last_object);
}

// Calls 0x0880DDC0(1, 0xFFFF).
GT_FUNCTION(0x0880DE34u, func_0880DE34, Word, (Game &game)) {
    return func_0880DDC0(game, 1u, 0xFFFFu);
}

// Hands the object held by the global at 0x08CE29E8 to 0x0880FA20.
GT_FUNCTION(0x0880FBF4u, func_0880FBF4, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return func_0880FA20(game, word(game, 0x08CE29E8u));
}

// Returns the entry of the four-word table at 0x08CDC5FC selected by the object's byte at +4, or 0 when it is out of range.
GT_FUNCTION(0x08817934u, func_08817934, Word, (Game &game, u32 object)) {
    const u32 kind = u8_at(game, object + 4u);
    u32 value = 0u;
    if (kind < 4u) value = word(game, 0x08CDC5FCu + kind * 4u);
    return value;
}

// Calls 0x08817A68(1, 0xFFFF).
GT_FUNCTION(0x08817AFCu, func_08817AFC, Word, (Game &game)) {
    return func_08817A68(game, 1u, 0xFFFFu);
}

// Calls 0x08817A54, then virtual 0xDC(object, 0) of the object held at argument 1, and hands both results to 0x08817C2C.
GT_FUNCTION(0x08817EBCu, func_08817EBC, Word, (Game &game, u32 a0, u32 holder)) {
    u32 first, second;
    {
        Frame frame(game, 0x10u);
        first = func_08817A54(game, a0);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    }
    return func_08817C2C(game, first, second);
}

// Appends the 0x94-byte record at argument 1 to the array of the container at argument 0 + 4 (count at +4, records from +0x10),
// after calling 0x08B89DAC when the word at +0xC is 0x64; ends in 0x08B89DD4(container, 1).
GT_FUNCTION(0x08818168u, func_08818168, Void, (Game &game, u32 a0, u32 source)) {
    const u32 container = a0 + 4u;
    u32 final_word;
    {
        Frame frame(game, 0x10u);
        if (word(game, container + 0xCu) == 0x64u) func_08B89DAC(game, container, 1u);
        const u32 count = word(game, container + 4u);
        const u32 record = container + count * 0x94u + 0x10u;
        for (u32 offset = 0u; offset != 0x90u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put(game, record + offset, word0);
            put(game, record + offset + 4u, word1);
            put(game, record + offset + 8u, word2);
            put(game, record + offset + 0xCu, word3);
        }
        final_word = word(game, source + 0x90u);
        put(game, record + 0x90u, final_word);
    }
    func_08B89DD4(game, container, 1u);
}

// Hands the object held by the global at 0x08CE2A94 to 0x08818A04.
GT_FUNCTION(0x08818C2Cu, func_08818C2C, Word, (Game &game)) {
      // high half of the global's address, still in v0 when the callee starts
    return func_08818A04(game, word(game, 0x08CE2A94u));
}

// Calls 0x0881AB64 with the object and its member at +0x1C4.
GT_FUNCTION(0x0881AC30u, func_0881AC30, Void, (Game &game, u32 object, u32, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x10u);
    func_0881AB64(game, object, object + 0x1C4u, a2, a3, a4);
}

} // namespace gt::game
