// Structured rewrites of functions from 089178AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the word at +0x18 of the object pointed to by the global at 0x08CFFAAC to 1.
GT_FUNCTION(0x089178ACu, func_089178AC, Void, (Game &game)) {
    const u32 object = word(game, 0x08CFFAACu);
    put(game, object + 0x18u, 1u);
      // the upper half of the global's address
}

// Passes element `index` of the word array at owner + 8 on to 0x08927B04.
GT_FUNCTION(0x08917A58u, func_08917A58, Word, (Game &game, u32 owner, u32 index, float f0)) {
    const u32 slot = owner + index * 4u;
    return func_08927B04(game, word(game, slot + 8u), f0);
}

// Passes element `index` (the third argument) of the word array at owner + 8 on to 0x089281E4.
GT_FUNCTION(0x08917E70u, func_08917E70, Void, (Game &game, u32 owner, u32 a1, u32 index)) {
    const u32 slot = owner + index * 4u;
    func_089281E4(game, word(game, slot + 8u), a1);
}

// Forwards the object at owner + 8 to 0x089281E4 when the third argument is negative, else to 0x08927550.
GT_FUNCTION(0x08917ECCu, func_08917ECC, Void, (Game &game, u32 owner, u32 a1, s32 selector)) {
    const u32 object = word(game, owner + 8u);
    if (selector < 0) {
        func_089281E4(game, object, a1);
    } else {
        func_08927550(game, object, a1, static_cast<u32>(selector));
    }
}

// Clears the byte at +0x2180 of the object at owner + 8, then passes that object to 0x08927278.
GT_FUNCTION(0x08917F44u, func_08917F44, Void, (Game &game, u32 owner)) {
    const u32 object = word(game, owner + 8u);
    put8(game, object + 0x2180u, 0u);
    func_08927278(game, word(game, owner + 8u));
}

// Returns 0x10 past what 0x089277B4 gives for element `index` of the word array at owner + 8.
GT_FUNCTION(0x08918040u, func_08918040, Word, (Game &game, u32 owner, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 slot = owner + index * 4u;
    const u32 result = func_089277B4(game, word(game, slot + 8u));
    return result + 0x10u;
}

// Whether the byte at +0xC0 of what 0x089277A4 gives for (owner's word +0xC, 3) is set.
GT_FUNCTION(0x08918148u, func_08918148, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x10u);
    const u32 entry = func_089277A4(game, word(game, owner + 0xCu), 3u);
    return u8_at(game, entry + 0xC0u) != 0u ? 1u : 0u;
}

// With the byte +0x2180 of the object at self + 8 set and index <= 0: whether virtual +0x24 (self, 0, index)
// returns `expected`. Otherwise 0.
GT_FUNCTION(0x08918438u, func_08918438, Word, (Game &game, u32 self, u32 expected, s32 index)) {
    Frame frame(game, 0x10u);
    bool matches = false;
    if (u8_at(game, word(game, self + 8u) + 0x2180u) != 0u && index <= 0) {
        matches = call_virtual(game, self, 0x24u, {self, 0u, static_cast<u32>(index), self}).v0 == expected;
    }
    return matches ? 1u : 0u;
}

// Stores (first, second) at object +0x1F8 / +0x1FC, resets its state, then searches the table `first` (count at +0x20,
// 0x7C-byte entries at +0x24, three word pointers at +0x34) for a word equal to 0x64; sets byte 0x08CF212C if none.
GT_FUNCTION(0x089191DCu, func_089191DC, Word, (Game &game, u32 object, u32 first, u32 second)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 block = word(game, object + 0x204u);
    put(game, object + 0x1F8u, first);
    put(game, object + 0x1FCu, second);
    put(game, object + 0x200u, 0u);
    func_089262EC(game, block);
    put(game, object + 0x208u, 0u);
    put8(game, 0x08CF212Cu, 0u);
    const u32 table = word(game, object + 0x1F8u);
    const s32 count = s32_at(game, table + 0x20u);
    result = table;
    s32 index = 0;
    if (count > 0) {
        const u32 entries = word(game, table + 0x24u);
        for (; index < count; ++index) {
            const u32 entry = entries + static_cast<u32>(index) * 0x7Cu;
            const u32 pointer_34 = word(game, entry + 0x34u);
            if (word(game, pointer_34) == 0x64u) {
                return 0x64u;
            }
            const u32 pointer_38 = word(game, entry + 0x38u);
            if (word(game, pointer_38) == 0x64u) {
                return pointer_38;
            }
            const u32 pointer_3c = word(game, entry + 0x3Cu);
            if (word(game, pointer_3c) == 0x64u) {
                // The first entry's third test leaves the word in v0, the later entries the pointer.
                return index == 0 ? 0x64u : pointer_3c;
            }
        }
    }
    if (index == count) {
        result = 1u;
        put8(game, 0x08CF212Cu, 1u);
    }
    return result;
}

} // namespace gt::game
