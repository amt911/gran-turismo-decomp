// Structured rewrites of functions from 0885FAA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885FAA4 {

using namespace gt::game::structured;

namespace {

// The two 0x30-byte records several functions keep on their stack: built in order, destroyed in reverse.
static void construct_entries_020(Runtime &rt, AllegrexContext &ctx, u32 entries) {
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08897B8Cu, {entries + i * 0x30u});
}
static void destroy_entries_020(Runtime &rt, AllegrexContext &ctx, u32 entries) {
    for (u32 i = 2u; i-- > 0u;) call(rt, ctx, 0x088978B4u, {entries + i * 0x30u});
}

// Marks the owner's byte +0x5A9, puts `self` and its four callbacks into the object at +0x5B8, then runs 0x0885E7DC.
static void install_callbacks_020(Runtime &rt, AllegrexContext &ctx, u32 self) {
    // The owner and its object are reloaded between the stores, as a store may alias them.
    put8(rt, word(rt, self) + 0x5A9u, 1u);
    put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x30u, self);
    put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x2Cu, 0x08860B3Cu);
    const u32 menu = word(rt, word(rt, self) + 0x5B8u);
    put(rt, menu + 0x24u, 0x0885F550u);
    put(rt, menu + 0x20u, 0x08861FD0u);
    const u32 owner = word(rt, self);
    put(rt, word(rt, owner + 0x5B8u) + 0x28u, 0x08860C2Cu);
    call(rt, ctx, 0x0885E7DCu, {self, owner, menu});
}

} // namespace

// Commits the four records of the owner at *self into the unused one of its two blocks and makes that block current.
void func_08861FD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self);
    if (u8_at(rt, owner + 0x3FDBu) != 0u) {
        call(rt, ctx, 0x08861CB0u,
             {self, word(rt, owner + 0x5ACu) + 4u, u8_at(rt, owner + 0x3FD8u), u8_at(rt, owner + 0x3FD9u),
              u8_at(rt, owner + 0x3FDAu), 1u});
    }
    for (u32 i = 0u; i < 8u; ++i) put8(rt, owner + 0x3E98u + i * 0x18u, 0xFFu);
    const u32 side = word(rt, owner + 0x3E78u) ^ 1u;
    const u32 settings = word(rt, owner + 0x5ACu);
    put(rt, owner + 0x3E78u, side);
    const u32 base = owner + side * 7224u + 0x600u;
    const u32 block = base + 8u;
    call(rt, ctx, 0x0888AB4Cu, {block, u8_at(rt, settings + 0x27u) ^ 1u, settings});
    put(rt, word(rt, owner + 0x5B8u) + 0x34u, block);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 record = owner + 0x4120u + i * 0x50u;
        const u32 target = base + 0x1578u + i * 0x1B0u;
        if (u8_at(rt, record + 0x17u) == 0u) continue;
        u32 key_low = 0xFFFFFFFFu;
        u32 key_high = 0xFFFFFFFFu;
        if (u8_at(rt, record + 0x1Au) != 0u) {
            key_low = word(rt, record + 0x30u);
            key_high = word(rt, record + 0x34u);
        }
        // a3 and, below, a1 are not set here: they pass on as the last call left them.
        call(rt, ctx, 0x0888A9B8u, {block, i, record + 6u, argument(ctx, 3), key_low, key_high, 1u});
        put_unaligned(rt, target + 8u, unaligned_word(rt, record));
        const u32 first = word(rt, record + 0x38u);
        const u32 second = word(rt, record + 0x3Cu);
        put(rt, target, first);
        put(rt, target + 4u, second);
        const u32 object = call(rt, ctx, 0x0885E41Cu, {self, argument(ctx, 1), first, second});
        put16(rt, object + 0xAu, 0u);
        put8(rt, object + 8u, i);
    }
    put16(rt, block + 0x1C32u, call(rt, ctx, 0x0885E4B8u, {self}));
}

} // namespace st_0885FAA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885FAA4;

// Applies record `index` of `self` if 0x08866510 flags it; `selection` -1 also uses the record's word +0x24.
// Returns 1 when it was applied, else 0.
GT_FUNCTION(0x0885FAA4u, func_0885FAA4, Word, (Game &game, u32 self, u32 index, u32 selection)) {
    Frame frame(game, 0xD0u);
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    const u32 record = self + index * 0x50u + 0x4120u;
    func_088A79AC(game, header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    func_08866510(game, word(game, record + 0x44u), word(game, record + 0x48u), frame.at(8u), header, entries);
    u32 applied = 0u;
    if (s8_at(game, frame.at(0x11u)) != 0) {
        const u32 found = func_088DCD28(game, word(game, self + 0x5ACu), index);
        const u32 limit = selection == 0xFFFFFFFFu ? word(game, record + 0x24u) : 0xFFFFFFFFu;
        func_0885F938(game, self, index, entries, found, limit, u8_at(game, record + 0x1Bu), u8_at(game, record + 0x18u));
        if (selection == 0xFFFFFFFFu) {
            const u32 value = word(game, record + 0x24u);
            const u32 object = func_088F8CC0(game, word(game, self + 0x5B4u), index, value);
            call_virtual(game, object, 0x10u, {object, 0u});
            call_virtual(game, object, 0x1Cu, {object, 0u});
            put8(game, object + 0xBu, 0u);
        }
        put8(game, record + 0x19u, 1u);
        applied = 1u;
        const u32 list = word(game, self + 0x5B4u);
        func_088F8A84(game, list, index, word(game, record + 0x24u));
    }
    destroy_entries_020(game.rt, game.ctx, entries);
    func_088A7548(game, header);
    return applied;
}

// Looks up car `index` of the owner at *self, deep-copies it into `source` when given, then rebuilds record `index`
// with its word +0x24 cleared.
GT_FUNCTION(0x0885FF1Cu, func_0885FF1C, Void, (Game &game, u32 self, u32 index, u32 source)) {
    Frame frame(game, 0xC0u);
    const u32 found = func_088DCD28(game, word(game, word(game, self) + 0x5ACu), index);
    if (found == 0u) return;
    if (source != 0u) CarParameter_deep_copy(game, source, found + 8u);
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    func_088D6ECC(game, word(game, word(game, self) + 0x5ACu), index);
    const u32 record = word(game, self) + index * 0x50u + 0x4120u;
    put(game, record + 0x24u, 0u);
    func_088A79AC(game, header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    const u32 request = frame.at(8u);
    func_08866510(game, word(game, record + 0x44u), word(game, record + 0x48u), request, header, entries);
    put(game, frame.at(0xCu), 1u);
    put8(game, frame.at(0x12u), 0u);
    put8(game, frame.at(0x13u), 0u);
    const u32 key_high = word(game, record + 0x48u);
    func_088661B8(game, word(game, record + 0x44u), key_high, request, header, 0u, entries);
    destroy_entries_020(game.rt, game.ctx, entries);
    func_088A7548(game, header);
}

// Loads record `index` of the table at *table_pointer and passes its entry `slot` to 0x08898570.
GT_FUNCTION(0x08860B3Cu, func_08860B3C, Word, (Game &game, u32 index, u32 slot, u32 table_pointer)) {
    Frame frame(game, 0xC0u);
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    const u32 table = word(game, table_pointer);
    const u32 record = table + index * 0x50u + 0x4120u;
    func_088A79AC(game, header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    const u32 key_high = word(game, record + 0x48u);
    func_08866510(game, word(game, record + 0x44u), key_high, frame.at(8u), header, entries);
    func_08898570(game, word(game, table + 0x5B4u), index, slot, entries + slot * 0x30u);
    destroy_entries_020(game.rt, game.ctx, entries);
    return func_088A7548(game, header);
}

// Stores `value` in an entry of record `index`: entry `slot`, or a new one when `slot` is not below the entry count.
// Unless the record's byte +0x18 is set, its car also goes through 0x0885D868.
GT_FUNCTION(0x08860FF8u, func_08860FF8, Void, (Game &game, u32 self, u32 index, s32 slot, u32 value)) {
    Frame frame(game, 0xC0u);
    const u32 header = frame.at(0u);
    const u32 request = frame.at(8u);
    const u32 entries = frame.at(0x40u);
    const u32 record = word(game, self) + index * 0x50u + 0x4120u;
    func_088A79AC(game, header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    func_08866510(game, word(game, record + 0x44u), word(game, record + 0x48u), request, header, entries);
    const s32 count = s8_at(game, frame.at(0x12u));
    if (slot >= count) {
        put8(game, frame.at(0x12u), static_cast<u32>(count + 1));
        slot = count;
    }
    func_08897470(game, entries + static_cast<u32>(slot) * 0x30u, value);
    if (u8_at(game, record + 0x18u) == 0u) {
        const u32 owner = word(game, self);
        const s32 car_index = s16_at(game, record + 0x1Eu);
        const u32 holder = word(game, owner + 0x3F50u);
        const u32 car = word(game, holder) + static_cast<u32>(car_index) * 392u;
        func_0885D868(game, car, static_cast<u32>(slot), value);
    }
    put8(game, frame.at(0x11u), 1u);
    const u32 key_high = word(game, record + 0x48u);
    const u32 key_low = word(game, record + 0x44u);
    const u32 entry_count = static_cast<u32>(s8_at(game, frame.at(0x12u)));
    func_088661B8(game, key_low, key_high, request, header, entry_count, entries);
    destroy_entries_020(game.rt, game.ctx, entries);
    func_088A7548(game, header);
}

// Sets the owner's two names, opens a state (with `options` if given), records the manager's count and byte, and opens
// a session; on success installs the callbacks. Returns the session.
GT_FUNCTION(0x088619A8u, func_088619A8, Word, (Game &game, u32 self, u32 title, u32 first_name, u32 second_name, u32 options)) {
    Frame frame(game, 0xB0u);
    const u32 state = frame.at(0u);
    func_08894098(game, word(game, self) + 0x3F88u, first_name);
    func_08893C40(game, word(game, self) + 0x3F90u, second_name);
    func_088D441C(game, state);
    if (options != 0u) func_088D44BC(game, state, options);
    const u32 instance = func_08B0979C(game);
    const u32 manager = func_08B0980C(game, instance);
    if (signed_of(func_08B08A0C(game, manager, 0u)) > 0) {
        put(game, frame.at(0x7Cu), func_08B08A0C(game, manager, 0u));
    }
    const u32 flag = func_08B08A58(game, manager);
    const u32 owner = word(game, self);
    put8(game, frame.at(0x80u), flag);
    func_088618E8(game, owner, 0u);
    if (title != 0u) func_088D4824(game, word(game, word(game, self) + 0x5ACu) + 4u, title);
    const u32 session = func_088DFA68(game, word(game, word(game, self) + 0x5ACu), state, 1u);
    if (session != 0u) install_callbacks_020(game.rt, game.ctx, self);
    func_088D435C(game, state);
    return session;
}

// Sets the owner's two names, then asks 0x088DFB68 for a state; when non-zero installs the callbacks. Returns it.
GT_FUNCTION(0x08861B20u, func_08861B20, Word, (Game &game, u32 self, u32 title, u32 first_name, u32 second_name, u32 options)) {
    Frame frame(game, 0x20u);
    func_08894098(game, word(game, self) + 0x3F88u, first_name);
    func_08893C40(game, word(game, self) + 0x3F90u, second_name);
    const u32 owner = word(game, self);
    const u32 found = func_088D6310(game, title);
    func_088618E8(game, owner, found);
    const u32 session = func_088DFB68(game, word(game, word(game, self) + 0x5ACu), title, options, 0u, 1u);
    if (session != 0u) install_callbacks_020(game.rt, game.ctx, self);
    return session;
}

// Builds the request for car `slot` of the owner at *self and submits it; the car's word +0x4C becomes 2, or 3 when the
// submission fails.
GT_FUNCTION(0x08862150u, func_08862150, Word, (Game &game, u32 self, u32 slot)) {
    Frame frame(game, 0x60u);
    const u32 request = frame.at(0u);
    const u32 owner = word(game, self);
    const u32 holder = word(game, owner + 0x3F50u);
    const u32 cars = word(game, holder);
    const u32 car = cars + slot * 392u;
    const u32 found = func_08866434(game, owner + 0x401Cu, slot);
    const u32 kind = func_0885D5B0(game, car);
    put(game, request, slot);
    const u32 flag = u8_at(game, car + 0x15u);
    put8(game, frame.at(0xAu), kind);
    put(game, frame.at(4u), flag != 0u ? 1u : 0u);
    func_08866654(game, request, car + 4u);
    func_088666B4(game, request, car);
    put8(game, frame.at(0xBu), word(game, car + 0x28u));
    const u32 key_low = word(game, car + 0x38u);
    const u32 key_high = word(game, car + 0x3Cu);
    put(game, frame.at(0x10u), key_low);
    put(game, frame.at(0x14u), key_high);
    put(game, frame.at(0x18u), word(game, car + 0x18u));
    for (u32 i = 0u; i < 2u; ++i) put8(game, frame.at(0x20u) + i, 0xFFu);
    if (u8_at(game, car + 0x15u) != 0u) {
        put8(game, frame.at(8u), 0u);
        put8(game, frame.at(9u), 0u);
    } else {
        put8(game, frame.at(9u), 1u);
        put8(game, frame.at(8u), 1u);
    }
    const u32 extent = func_0885D54C(game, car);
    put(game, car + 0x4Cu, 2u);
    const u32 queue = func_08866174(game);
    func_088661B8(game, found, queue, request, extent, kind, car + 0x58u);
    const u32 settings = word(game, word(game, self) + 0x5ACu);
    const u32 sender = func_08866174(game);
    const u32 sent = func_088DEA1C(game, settings, found, sender, 0u);
    if (sent == 0u) put(game, car + 0x4Cu, 3u);
    return sent;
}

// Waits, up to 900 times, until no car of the owner at *self is pending. Returns 1 then, and 0 on a car in state 3,
// on a timeout, when 0x08B1A844 answers non-zero, or when online with the settings' byte +0x5BC clear.
GT_FUNCTION(0x088622CCu, func_088622CC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    for (u32 retries = 900u; retries != 0u; --retries) {
        if (func_08B1A844(game) != 0u) break;
        const u32 online = RaceParameter_online_on(game, word(game, word(game, self) + 0x5ACu) + 4u);
        u32 owner = word(game, self);
        if (online != 0u && u8_at(game, word(game, owner + 0x5ACu) + 0x5BCu) == 0u) break;
        u32 table = word(game, owner + 0x3F50u);
        if (s32_at(game, table + 4u) <= 0) {
            return 1u;
        }
        bool pending = false;
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 car = word(game, table) + offset;
            const u32 state = word(game, car + 0x4Cu);
            if (state == 1u) {
                if (word(game, table + 0x10u) == 0xFFFFFFFFu) {
                    if (func_0885D4CC(game, car) != 0u) {
                        const u32 target = word(game, word(game, self) + 0x3F50u);
                        put(game, target + 0x10u, word(game, car + 0x1Cu));
                    }
                    owner = word(game, self);
                }
            } else {
                pending = true;
                if (state == 3u) {
                    return 0u;
                }
            }
            table = word(game, owner + 0x3F50u);
            ++index;
            offset += 0x188u;
        } while (index < s32_at(game, table + 4u));
        if (!pending) {
            return 1u;
        }
        func_08B2E2B8(game, 100000u);
    }
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08861FD0u, gt::game::st_0885FAA4::func_08861FD0, gt::ReturnKind::Word);
