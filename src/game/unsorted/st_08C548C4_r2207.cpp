// Structured rewrites of functions from 08C548C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// The entry `index` of the registry `owner` points at (count at +8, entry array at +4); 0 when out of range.
static u32 table_entry_r2207(Game &game, u32 owner, u32 index) {
    const u32 registry = word(game, owner);
    if (index >= word(game, registry + 8u)) return 0u;
    return word(game, word(game, registry + 4u) + index * 4u);
}

} // namespace

// Looks up three names in the registry of a1 and keeps the entries in the object a0 at +0x7C, +0x80 and +0x84
// (0 when missing). A name that is found but whose second lookup finds nothing raises through 0x08B5A9FC; should that
// come back, the original code after the call runs.
GT_FUNCTION(0x08C548C4u, func_08C548C4, Word, (Game &game, u32 object, u32 owner)) {
    Frame frame(game, 0x10u);
    Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});

    u32 index = LocaleId_index_of(game, &g_locale_facet_2);
    if (table_entry_r2207(game, owner, index) != 0u) {
        put(game, object + 0x7Cu, get_entry_for_locale_id(game, owner));
    } else {
        put(game, object + 0x7Cu, 0u);
    }

    index = LocaleId_index_of(game, &g_locale_facet_plain_b);
    if (table_entry_r2207(game, owner, index) != 0u) {
        const GuestResult found = call_address(game, 0x08B5C2B0u, {&g_locale_facet_plain_b});
        index = found.v0;
        const u32 entry = table_entry_r2207(game, owner, index);
        if (entry == 0u) {
            leave_through(game, frame, throw_bad_cast_address, 0x08C54A58u, {});
            return 0u;
        }
        put(game, object + 0x80u, entry);
    } else {
        put(game, object + 0x80u, 0u);
    }

    index = LocaleId_index_of(game, &g_locale_facet_plain_a);
    if (table_entry_r2207(game, owner, index) == 0u) {
        put(game, object + 0x84u, 0u);
        return 0u;
    }
    const GuestResult found = call_address(game, 0x08B5C2B0u, {&g_locale_facet_plain_a});
    index = found.v0;
    const u32 entry = table_entry_r2207(game, owner, index);
    if (entry == 0u) {
        leave_through(game, frame, throw_bad_cast_address, 0x08C54A58u, {});
        return 0u;
    }
    put(game, object + 0x84u, entry);
    return entry;
}

// The signed byte setting a1 of the object a0, cached in the table at a0+0x7C (+0x11D); when it is 0 the table's virtual
// +0x20 is asked with the default a2 and an answer other than the default is cached. A missing table raises through
// 0x08B5A9FC with v0 = the setting, then runs on into 0x08C54E74.
GT_FUNCTION(0x08C54DE4u, func_08C54DE4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 selector = static_cast<u32>(static_cast<s8>(a1));
    const u32 fallback = static_cast<u32>(static_cast<s8>(a2));
    const u32 table = word(game, a0 + 0x7Cu);
    if (table == 0u) {
        leave_through(game, frame, throw_bad_cast_address, 0x08C54E74u, {});
        return selector;
    }
    const u32 slot = table + (selector & 0xFFu);
    const s32 stored = s8_at(game, slot + 0x11Du);
    if (stored != 0) {
        return static_cast<u32>(stored);
    }
    const u32 answer = call_virtual(game, table, 0x20u, {table, selector, fallback}).v0;
    if (answer != fallback) put8(game, slot + 0x11Du, answer);
    return static_cast<u32>(static_cast<s8>(answer));
}

} // namespace gt::game
