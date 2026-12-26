// Structured rewrites of functions from 08AD07B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object's transform at this+0x248, zeroes the two words at this+0x360, then tail-calls the rebuild at this+0x368.
GT_FUNCTION(0x08AD07B8u, func_08AD07B8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B0CC04(game, self + 0x248u);
        put(game, self + 0x360u, 0u);
        put(game, self + 0x364u, 0u);
    }
    func_08B1A5B4(game, self + 0x368u);
}

// Tail-calls 0x08AD3558 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08AD35B0u, func_08AD35B0, Word, (Game &game)) {
    return func_08AD3558(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AD3558 with a0 = 0, a1 = 0xFFFF.
GT_FUNCTION(0x08AD35BCu, func_08AD35BC, Word, (Game &game)) {
    return func_08AD3558(game, 0u, 0xFFFFu);
}

// Looks up the table at self+0x1C (count at self+0x18) for index a1; returns the entry word or 0 when out of range.
GT_FUNCTION(0x08AD39E4u, func_08AD39E4, Word, (Game &game, u32 self, u32 index)) {
    if (signed_of(index) < 0) {
        return 0u;
    }
    if (index >= word(game, self + 0x18u)) {
        return 0u;
    }
    const u32 table = word(game, self + 0x1Cu);
    return word(game, table + index * 4u);
}

// Finds the first entry in self's list (count +0x18, entries +0x1C) whose string equals a1 per guest::strcmp; its index or -1.
GT_FUNCTION(0x08AD3A14u, func_08AD3A14, Word, (Game &game, u32 self, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 count = word(game, self + 0x18u);
    if (count != 0u) {
        u32 cursor = word(game, self + 0x1Cu);
        u32 index = 0u;
        for (;;) {
            const u32 entry = word(game, cursor);
            cursor += 4u;
            const u32 entry_text = word(game, entry);
            if (gt_libc_strcmp(game, entry_text, text) == 0u) {
                return index;
            }
            index += 1u;
            if (index == count) break;
        }
    }
    return 0xFFFFFFFFu;
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD393C(context, a0); returns 0 without a context.
GT_FUNCTION(0x08AD3B5Cu, func_08AD3B5C, Word, (Game &game, u32 value)) {
    const u32 context = word(game, 0x08D404CCu);
    if (context == 0u) {
        return 0u;
    }
    return func_08AD393C(game, context, value);
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD3970(context, a0); returns -1 without a context.
GT_FUNCTION(0x08AD3B80u, func_08AD3B80, Word, (Game &game, u32 value)) {
    const u32 context = word(game, 0x08D404CCu);
    if (context == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_08AD3970(game, context, value);
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD39E4(context, a0); returns 0 without a context.
GT_FUNCTION(0x08AD3C14u, func_08AD3C14, Word, (Game &game, u32 value)) {
    const u32 context = word(game, 0x08D404CCu);
    if (context == 0u) {
        return 0u;
    }
    return func_08AD39E4(game, context, value);
}

} // namespace gt::game
