// Structured rewrites of functions from 0885FAA4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Applies record `index` of `self` if 0x08866510 flags it; `selection` -1 also uses the record's word +0x24.
// Returns 1 when it was applied, else 0.
void func_0885FAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 selection = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    const u32 record = self + index * 0x50u + 0x4120u;
    call(rt, ctx, 0x088A79ACu, {header, 0u});
    construct_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x08866510u,
         {word(rt, record + 0x44u), word(rt, record + 0x48u), frame.at(8u), header, entries});
    u32 applied = 0u;
    if (s8_at(rt, frame.at(0x11u)) != 0) {
        const u32 found = call(rt, ctx, 0x088DCD28u, {word(rt, self + 0x5ACu), index});
        const u32 limit = selection == 0xFFFFFFFFu ? word(rt, record + 0x24u) : 0xFFFFFFFFu;
        call(rt, ctx, 0x0885F938u,
             {self, index, entries, found, limit, u8_at(rt, record + 0x1Bu), u8_at(rt, record + 0x18u)});
        if (selection == 0xFFFFFFFFu) {
            const u32 value = word(rt, record + 0x24u);
            const u32 object = call(rt, ctx, 0x088F8CC0u, {word(rt, self + 0x5B4u), index, value});
            call_virtual(rt, ctx, object, 0x10u, {object, 0u});
            call_virtual(rt, ctx, object, 0x1Cu, {object, 0u});
            put8(rt, object + 0xBu, 0u);
        }
        put8(rt, record + 0x19u, 1u);
        applied = 1u;
        const u32 list = word(rt, self + 0x5B4u);
        call(rt, ctx, 0x088F8A84u, {list, index, word(rt, record + 0x24u)});
    }
    destroy_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x088A7548u, {header});
    give(ctx, applied);
}

// Looks up car `index` of the owner at *self, deep-copies it into `source` when given, then rebuilds record `index`
// with its word +0x24 cleared.
void func_0885FF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xC0u);
    const u32 found = call(rt, ctx, 0x088DCD28u, {word(rt, word(rt, self) + 0x5ACu), index});
    if (found == 0u) return;
    if (source != 0u) call(rt, ctx, guest::deep_copy, {source, found + 8u});
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    call(rt, ctx, 0x088D6ECCu, {word(rt, word(rt, self) + 0x5ACu), index});
    const u32 record = word(rt, self) + index * 0x50u + 0x4120u;
    put(rt, record + 0x24u, 0u);
    call(rt, ctx, 0x088A79ACu, {header, 0u});
    construct_entries_020(rt, ctx, entries);
    const u32 request = frame.at(8u);
    call(rt, ctx, 0x08866510u, {word(rt, record + 0x44u), word(rt, record + 0x48u), request, header, entries});
    put(rt, frame.at(0xCu), 1u);
    put8(rt, frame.at(0x12u), 0u);
    put8(rt, frame.at(0x13u), 0u);
    const u32 key_high = word(rt, record + 0x48u);
    call(rt, ctx, 0x088661B8u, {word(rt, record + 0x44u), key_high, request, header, 0u, entries});
    destroy_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x088A7548u, {header});
}

// Loads record `index` of the table at *table_pointer and passes its entry `slot` to 0x08898570.
void func_08860B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 table_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0xC0u);
    const u32 header = frame.at(0u);
    const u32 entries = frame.at(0x40u);
    const u32 table = word(rt, table_pointer);
    const u32 record = table + index * 0x50u + 0x4120u;
    call(rt, ctx, 0x088A79ACu, {header, 0u});
    construct_entries_020(rt, ctx, entries);
    const u32 key_high = word(rt, record + 0x48u);
    call(rt, ctx, 0x08866510u, {word(rt, record + 0x44u), key_high, frame.at(8u), header, entries});
    call(rt, ctx, 0x08898570u, {word(rt, table + 0x5B4u), index, slot, entries + slot * 0x30u});
    destroy_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x088A7548u, {header});
}

// Stores `value` in an entry of record `index`: entry `slot`, or a new one when `slot` is not below the entry count.
// Unless the record's byte +0x18 is set, its car also goes through 0x0885D868.
void func_08860FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    s32 slot = signed_of(argument(ctx, 2));
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0xC0u);
    const u32 header = frame.at(0u);
    const u32 request = frame.at(8u);
    const u32 entries = frame.at(0x40u);
    const u32 record = word(rt, self) + index * 0x50u + 0x4120u;
    call(rt, ctx, 0x088A79ACu, {header, 0u});
    construct_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x08866510u, {word(rt, record + 0x44u), word(rt, record + 0x48u), request, header, entries});
    const s32 count = s8_at(rt, frame.at(0x12u));
    if (slot >= count) {
        put8(rt, frame.at(0x12u), static_cast<u32>(count + 1));
        slot = count;
    }
    call(rt, ctx, 0x08897470u, {entries + static_cast<u32>(slot) * 0x30u, value});
    if (u8_at(rt, record + 0x18u) == 0u) {
        const u32 owner = word(rt, self);
        const s32 car_index = s16_at(rt, record + 0x1Eu);
        const u32 holder = word(rt, owner + 0x3F50u);
        const u32 car = word(rt, holder) + static_cast<u32>(car_index) * 392u;
        call(rt, ctx, 0x0885D868u, {car, static_cast<u32>(slot), value, holder});
    }
    put8(rt, frame.at(0x11u), 1u);
    const u32 key_high = word(rt, record + 0x48u);
    const u32 key_low = word(rt, record + 0x44u);
    const u32 entry_count = static_cast<u32>(s8_at(rt, frame.at(0x12u)));
    call(rt, ctx, 0x088661B8u, {key_low, key_high, request, header, entry_count, entries});
    destroy_entries_020(rt, ctx, entries);
    call(rt, ctx, 0x088A7548u, {header});
}

// Sets the owner's two names, opens a state (with `options` if given), records the manager's count and byte, and opens
// a session; on success installs the callbacks. Returns the session.
void func_088619A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 title = argument(ctx, 1);
    const u32 first_name = argument(ctx, 2);
    const u32 second_name = argument(ctx, 3);
    const u32 options = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 state = frame.at(0u);
    call(rt, ctx, 0x08894098u, {word(rt, self) + 0x3F88u, first_name});
    call(rt, ctx, 0x08893C40u, {word(rt, self) + 0x3F90u, second_name});
    call(rt, ctx, 0x088D441Cu, {state});
    if (options != 0u) call(rt, ctx, 0x088D44BCu, {state, options});
    const u32 instance = call(rt, ctx, 0x08B0979Cu);
    const u32 manager = call(rt, ctx, 0x08B0980Cu, {instance});
    if (signed_of(call(rt, ctx, 0x08B08A0Cu, {manager, 0u})) > 0) {
        put(rt, frame.at(0x7Cu), call(rt, ctx, 0x08B08A0Cu, {manager, 0u}));
    }
    const u32 flag = call(rt, ctx, 0x08B08A58u, {manager, 0u});
    const u32 owner = word(rt, self);
    put8(rt, frame.at(0x80u), flag);
    call(rt, ctx, 0x088618E8u, {owner, 0u});
    if (title != 0u) call(rt, ctx, 0x088D4824u, {word(rt, word(rt, self) + 0x5ACu) + 4u, title});
    const u32 session = call(rt, ctx, 0x088DFA68u, {word(rt, word(rt, self) + 0x5ACu), state, 1u});
    if (session != 0u) install_callbacks_020(rt, ctx, self);
    call(rt, ctx, 0x088D435Cu, {state});
    give(ctx, session);
}

// Sets the owner's two names, then asks 0x088DFB68 for a state; when non-zero installs the callbacks. Returns it.
void func_08861B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 title = argument(ctx, 1);
    const u32 first_name = argument(ctx, 2);
    const u32 second_name = argument(ctx, 3);
    const u32 options = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08894098u, {word(rt, self) + 0x3F88u, first_name});
    call(rt, ctx, 0x08893C40u, {word(rt, self) + 0x3F90u, second_name});
    const u32 owner = word(rt, self);
    const u32 found = call(rt, ctx, 0x088D6310u, {title});
    call(rt, ctx, 0x088618E8u, {owner, found});
    const u32 session = call(rt, ctx, 0x088DFB68u, {word(rt, word(rt, self) + 0x5ACu), title, options, 0u, 1u});
    if (session != 0u) install_callbacks_020(rt, ctx, self);
    give(ctx, session);
}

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

// Builds the request for car `slot` of the owner at *self and submits it; the car's word +0x4C becomes 2, or 3 when the
// submission fails.
void func_08862150(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 request = frame.at(0u);
    const u32 owner = word(rt, self);
    const u32 holder = word(rt, owner + 0x3F50u);
    const u32 cars = word(rt, holder);
    const u32 car = cars + slot * 392u;
    const u32 found = call(rt, ctx, 0x08866434u, {owner + 0x401Cu, slot, holder, cars});
    const u32 kind = call(rt, ctx, 0x0885D5B0u, {car});
    put(rt, request, slot);
    const u32 flag = u8_at(rt, car + 0x15u);
    put8(rt, frame.at(0xAu), kind);
    put(rt, frame.at(4u), flag != 0u ? 1u : 0u);
    call(rt, ctx, 0x08866654u, {request, car + 4u});
    call(rt, ctx, 0x088666B4u, {request, car});
    put8(rt, frame.at(0xBu), word(rt, car + 0x28u));
    const u32 key_low = word(rt, car + 0x38u);
    const u32 key_high = word(rt, car + 0x3Cu);
    put(rt, frame.at(0x10u), key_low);
    put(rt, frame.at(0x14u), key_high);
    put(rt, frame.at(0x18u), word(rt, car + 0x18u));
    for (u32 i = 0u; i < 2u; ++i) put8(rt, frame.at(0x20u) + i, 0xFFu);
    if (u8_at(rt, car + 0x15u) != 0u) {
        put8(rt, frame.at(8u), 0u);
        put8(rt, frame.at(9u), 0u);
    } else {
        put8(rt, frame.at(9u), 1u);
        put8(rt, frame.at(8u), 1u);
    }
    const u32 extent = call(rt, ctx, 0x0885D54Cu, {car, frame.at(0x22u), 0xFFFFFFFFu, frame.at(0x22u)});
    put(rt, car + 0x4Cu, 2u);
    const u32 queue = call(rt, ctx, 0x08866174u);
    call(rt, ctx, 0x088661B8u, {found, queue, request, extent, kind, car + 0x58u});
    const u32 settings = word(rt, word(rt, self) + 0x5ACu);
    const u32 sender = call(rt, ctx, 0x08866174u);
    const u32 sent = call(rt, ctx, 0x088DEA1Cu, {settings, found, sender, 0u});
    if (sent == 0u) put(rt, car + 0x4Cu, 3u);
}

// Waits, up to 900 times, until no car of the owner at *self is pending. Returns 1 then, and 0 on a car in state 3,
// on a timeout, when 0x08B1A844 answers non-zero, or when online with the settings' byte +0x5BC clear.
void func_088622CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    for (u32 retries = 900u; retries != 0u; --retries) {
        if (call(rt, ctx, 0x08B1A844u) != 0u) break;
        const u32 online = call(rt, ctx, guest::online_on, {word(rt, word(rt, self) + 0x5ACu) + 4u});
        u32 owner = word(rt, self);
        if (online != 0u && u8_at(rt, word(rt, owner + 0x5ACu) + 0x5BCu) == 0u) break;
        u32 table = word(rt, owner + 0x3F50u);
        if (s32_at(rt, table + 4u) <= 0) {
            give(ctx, 1u);
            return;
        }
        bool pending = false;
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 car = word(rt, table) + offset;
            const u32 state = word(rt, car + 0x4Cu);
            if (state == 1u) {
                if (word(rt, table + 0x10u) == 0xFFFFFFFFu) {
                    if (call(rt, ctx, 0x0885D4CCu, {car}) != 0u) {
                        const u32 target = word(rt, word(rt, self) + 0x3F50u);
                        put(rt, target + 0x10u, word(rt, car + 0x1Cu));
                    }
                    owner = word(rt, self);
                }
            } else {
                pending = true;
                if (state == 3u) {
                    give(ctx, 0u);
                    return;
                }
            }
            table = word(rt, owner + 0x3F50u);
            ++index;
            offset += 0x188u;
        } while (index < s32_at(rt, table + 4u));
        if (!pending) {
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, 0x08B2E2B8u, {100000u});
    }
    give(ctx, 0u);
}

} // namespace st_0885FAA4
} // namespace gt::game

GT_DECOMP(0x0885FAA4u, gt::game::st_0885FAA4::func_0885FAA4, gt::ReturnKind::Word);
GT_DECOMP(0x0885FF1Cu, gt::game::st_0885FAA4::func_0885FF1C, gt::ReturnKind::Word);
GT_DECOMP(0x08860B3Cu, gt::game::st_0885FAA4::func_08860B3C, gt::ReturnKind::Word);
GT_DECOMP(0x08860FF8u, gt::game::st_0885FAA4::func_08860FF8, gt::ReturnKind::Word);
GT_DECOMP(0x088619A8u, gt::game::st_0885FAA4::func_088619A8, gt::ReturnKind::Word);
GT_DECOMP(0x08861B20u, gt::game::st_0885FAA4::func_08861B20, gt::ReturnKind::Word);
GT_DECOMP(0x08861FD0u, gt::game::st_0885FAA4::func_08861FD0, gt::ReturnKind::Word);
GT_DECOMP(0x08862150u, gt::game::st_0885FAA4::func_08862150, gt::ReturnKind::Word);
GT_DECOMP(0x088622CCu, gt::game::st_0885FAA4::func_088622CC, gt::ReturnKind::Word);
