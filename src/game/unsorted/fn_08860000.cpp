// Functions from 08860000 on, in address order.
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08860048u, func_08860048, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08860050u, func_08860050, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// 0x0886006C (a0 = a holder): the virtual at slot 0x20 of the object's vtable, called with the object.
GT_FUNCTION(0x0886006Cu, func_0886006C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 vtable = word(game, object);
    const u32 target = word(game, vtable + 0x20u);
    low_word_before(game, vtable);
    return call_address(game, target, {object}).v0;
}

// Rebuilds the halfword entry list at object + 0x3E7C. Bit 0 of the flags picks the record (word +0x3E78, complemented when set)
// and whether preferred entries go first, sorted by their 64-bit key (+0x20); bit 1 reverses the list.
GT_FUNCTION(0x08860080u, func_08860080, Void, (Game &game, u32 object, u32 flags)) {
    const Frame fixed(game, 0x50u);
    const SavedAndReloaded saved(game, fixed,
                                 {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                  {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VariableFrame frame(game, 0u);  // the same base: only for the alloca below
    const bool primary = (flags & 1u) == 0u;
    const u32 reverse = bit_field(flags, 1u, 1u);
    const u32 side = primary ? word(game, object + 0x3E78u) : word(game, object + 0x3E78u) ^ 1u;
    const u32 record = object + side * 7224u + 0x608u;
    put(game, frame.at(4u), reverse);
    const s32 entries = signed_of(func_088D9F80(game, word(game, object + 0x5ACu)));
    const s32 name_count = s16_at(game, record + 0x1C32u);
    const u32 names = record + 0x1C2Au;
    const u32 list = object + 0x3E7Cu;
    for (u32 i = 0u; i < 4u; ++i) put16(game, list + i * 2u, 0xFFFFu);
    u32 listed = 0u;

    if (u8_at(game, record + 0x1C34u) != 0u) {
        // One halfword per entry on the stack: set when the entry is already in the list.
        const u32 used = frame.alloca_bytes(static_cast<u32>(entries) * 2u, 0x1Eu, 4u);
        put(game, frame.at(8u), used);
        for (s32 i = 0; i < entries; ++i) put16(game, used + static_cast<u32>(i) * 2u, 0u);

        if (!primary) {
            for (s32 i = 0; i < name_count; ++i) {
                const s32 name = s16_at(game, names + static_cast<u32>(i) * 2u);
                const u32 answer = func_088DC90C(game, word(game, object + 0x5ACu), static_cast<u32>(name));
                if (answer == 1u) {
                    put16(game, word(game, frame.at(8u)) + static_cast<u32>(name) * 2u, answer);
                    put16(game, list + listed * 2u, static_cast<u32>(name));
                    ++listed;
                }
            }
        } else {
            const s32 preferred_count = s16_at(game, record + 0x1C28u);
            put(game, frame.at(0u), static_cast<u32>(preferred_count));
            if (preferred_count > 0) {
                // The count and the block of marks are read back from the frame after the calls.
                for (s32 i = 0; i != s32_at(game, frame.at(0u)); ++i) {
                    const s32 index = s16_at(game, record + 0x1C20u + static_cast<u32>(i) * 2u);
                    const u32 answer = func_088DC90C(game, word(game, object + 0x5ACu), static_cast<u32>(index));
                    const u32 entry = record + static_cast<u32>(index) * 168u;
                    if (answer == 1u && u8_at(game, entry + 0x102Au) != 0u) {
                        put16(game, word(game, frame.at(8u)) + static_cast<u32>(index) * 2u, answer);
                        put16(game, list + static_cast<u32>(i) * 2u, static_cast<u32>(index));  // at the preference's own position
                        ++listed;
                    }
                }
            }
            // Exchange sort by the key at +0x20 of each entry; the byte at +0x1C35 picks the direction.
            const s32 length = signed_of(listed);
            for (s32 outer = 0; outer < length - 1; ++outer) {
                const u32 outer_slot = list + static_cast<u32>(outer) * 2u;
                s32 chosen = s16_at(game, outer_slot);
                u32 chosen_entry = record + static_cast<u32>(chosen) * 168u + 0x1018u;
                for (s32 inner = outer + 1; inner < length; ++inner) {
                    const u32 inner_slot = list + static_cast<u32>(inner) * 2u;
                    const s32 candidate = s16_at(game, inner_slot);
                    const u64 chosen_key = pair(word(game, chosen_entry + 0x20u), word(game, chosen_entry + 0x24u));
                    const u32 candidate_entry = record + static_cast<u32>(candidate) * 168u + 0x1018u;
                    const u64 candidate_key = pair(word(game, candidate_entry + 0x20u), word(game, candidate_entry + 0x24u));
                    const u32 direction = u8_at(game, record + 0x1C35u);
                    if (candidate_key != chosen_key && direction != (candidate_key < chosen_key ? 1u : 0u)) {
                        put16(game, inner_slot, static_cast<u32>(chosen));
                        chosen_entry = candidate_entry;
                        chosen = candidate;
                        put16(game, outer_slot, static_cast<u32>(candidate));
                    }
                }
            }
        }

        // Then every other entry that answers.
        if (entries > 0) {
            const u32 marks = word(game, frame.at(8u));
            u32 slot = list + listed * 2u;
            for (s32 i = 0; i < entries; ++i) {
                const u32 answer = func_088DC90C(game, word(game, object + 0x5ACu), static_cast<u32>(i));
                if (answer == 1u && s16_at(game, marks + static_cast<u32>(i) * 2u) == 0) {
                    put16(game, slot, static_cast<u32>(i));
                    ++listed;
                    slot += 2u;
                }
            }
        }
    } else if (entries > 0) {
        u32 slot = list;
        for (s32 i = 0; i < entries; ++i) {
            const u32 answer = func_088DC90C(game, word(game, object + 0x5ACu), static_cast<u32>(i));
            if (answer == 1u) {
                put16(game, slot, static_cast<u32>(i));
                ++listed;
                slot += 2u;
            }
        }
    }

    if (word(game, frame.at(4u)) == 0u) return;
    const s32 half = (static_cast<s32>(listed) + static_cast<s32>(listed >> 31)) >> 1;
    u32 front = list;
    u32 back = list + listed * 2u - 2u;
    for (s32 i = 0; i < half; ++i) {
        const u32 back_value = u16_at(game, back);
        const u32 front_value = u16_at(game, front);
        put16(game, back, front_value);
        back -= 2u;
        put16(game, front, back_value);
        front += 2u;
    }
}

// 0x08860484: sets the busy byte at *a0+0x3FDB, calls 0x08860080, then 0x088D7DFC with the object's field at +0x5AC and a3 = *a0 + 0x3E7C,
// clears the busy byte again and leaves *a0 in v1.
GT_FUNCTION(0x08860484u, func_08860484, Word, (Game &game, u32 holder, u32 a1, u32 a2_given)) {
    u32 result = 0u;
    const u32 a2 = a2_given & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 p = word(game, holder);
    put8(game, p + 0x3FDBu, static_cast<u8>(1));
    const u32 field = word(game, p + 0x5ACu);
    // The asm reloads a0 = *holder after the busy-byte store (lw a0, 0(a0)), so a store that lands on the
    // holder word is seen by the first callee: read it here, not the p cached above.
    func_08860080(game, word(game, holder), 0u);
    const u32 a3 = word(game, holder) + 0x3E7Cu;
    result = func_088D7DFC(game, field, a1, a2, a3);
    const u32 current = word(game, holder);
    put8(game, current + 0x3FDBu, static_cast<u8>(0));
    return result;
}

// 0x0886057C (a0 = self, a1 = a, a2 = 80-byte stride index, a3 = a): the entry at word(self) + 0x4120 + 80 * a2, when its
// +0x18 byte is clear, takes `a1` at +0x2C (before the call) and is handed to 0x088975C8(56 * its +0x1E half), whose
// answer sizes a stack buffer that 0x088975D0(a3, buffer) fills; 0x088D7658(word(word(self)+0x5AC), a1, a2, buffer, that
// answer) then runs.
GT_FUNCTION(0x0886057Cu, func_0886057C, Word, (Game &game, u32 self, u32 a1, u32 stride, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 owner = word(game, self);
    const u32 entry = owner + 0x4120u + stride * 80u;
    if (u8_at(game, entry + 0x18u) != 0u) {
        return entry;
    }
    const s32 index = s16_at(game, entry + 0x1Eu);
    const u32 record = word(game, word(game, owner + 0x3F50u)) + 392u * static_cast<u32>(index);
    put(game, record + 0x2Cu, a1);
    const u32 made = func_088975C8(game);
    Frame scratch(game, (made + 0x1Eu) & ~0xFu);
    func_088975D0(game, a3, scratch.at(0u));
    const u32 holder = word(game, word(game, self) + 0x5ACu);
    return func_088D7658(game, holder, a1, stride, scratch.at(0u), made);
}

// Records of 80 bytes at object + 0x4120 + 0x50 * index: a link offset at +0x24, a busy byte at +0x18 and a signed half at +0x1E
// that names a 392-byte node of the table at word(word(object + 0x3F50)). Stores the offset a2 as the link of record a1. A record
// that the old link points to (a1 when that record's index is -1) gets -1 at +0x30 of its node when it is not busy; the record
// the new link points to gets a1 at +0x30 of its node when it is not busy. v0 is that node, or the record itself when busy.
GT_FUNCTION(0x08860664u, func_08860664, Void, (Game &game, u32 object, u32 index, u32 link)) {
    const auto record = [&](u32 i) { return object + (i << 4) + (i << 6) + 0x4120u; };
    const auto node_of = [&](u32 rec) {
        const u32 table = word(game, word(game, object + 0x3F50u));
        const s32 k = s16_at(game, rec + 0x1Eu);
        return table + 392u * static_cast<u32>(k);
    };

    const u32 entry = record(index);
    const u32 neighbour = entry + word(game, entry + 0x24u);
    const s32 neighbour_index = s8_at(game, neighbour + 4u);
    const u32 first = neighbour_index == -1 ? index : static_cast<u32>(neighbour_index);
    if (u8_at(game, record(first) + 0x18u) == 0u) put(game, node_of(record(first)) + 0x30u, 0xFFFFFFFFu);

    const u32 linked = entry + link;
    const s32 target_index = s8_at(game, linked + 4u);
    const u32 second = target_index == -1 ? index : static_cast<u32>(target_index);
    const u32 second_record = record(second);
    u32 result = second_record;
    if (u8_at(game, second_record + 0x18u) == 0u) {
        result = node_of(second_record);
        put(game, result + 0x30u, index);
    }
    put(game, entry + 0x24u, link);
}

// 0x08860890 (a0 = the 0x4260-byte session): for each of four 0x50-byte slots at self+0x4120, either asks
// 088F8A14(self+0x5B4, slot) for an id and re-announces it (08860664), or (byte +0x18 clear) indexes the table at
// self+0x3F50 (count at +0x1E, 0x188-byte records) and, for each of the record's two ids at +0x44, asks
// 088DC90C(self+0x5AC, id): mode 3 builds a 0x40-byte temp plus two 0x30-byte records, folds them through 08866510 /
// 088661B8 (the second id's byte +0x20 set to -1 first) and destroys them. Then the slot's pending id at self+0x3E84 is
// flushed through 088D69D0 and the +0x3E8C flag through 088DA550.
GT_FUNCTION(0x08860890u, func_08860890, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xD0u);
    if (word(game, self + 0x3F50u) == 0u) {
        return;
    }
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const u32 entry = self + 0x4120u + slot * 0x50u;
        if (u8_at(game, entry + 0x18u) != 0u) {
            const u32 found = func_088F8A14(game, word(game, self + 0x5B4u), slot);
            if (found != 0xFFFFFFFFu && found != word(game, entry + 0x24u))
                func_08860664(game, self, slot, found);
        } else {
            const u32 table = word(game, self + 0x3F50u);
            const u32 record = word(game, table) + static_cast<u32>(s16_at(game, entry + 0x1Eu)) * 0x188u;
            if (u8_at(game, entry + 0x1Au) != 0u) {
                for (u32 which = 0u; which != 2u; ++which) {
                    const u32 id = word(game, record + 0x44u + which * 4u);
                    if (id == 0xFFFFFFFFu || id == slot) continue;
                    if (func_088DC90C(game, word(game, self + 0x5ACu), id) != 3u) continue;
                    if (word(game, entry + 0x24u) == which) func_08860740(game, self, slot, 0u);
                    func_0885D9C8(game, record, which);
                    func_088A79AC(game, frame.at(0x0u), 0u);
                    func_08897B8C(game, frame.at(0x40u));
                    func_08897B8C(game, frame.at(0x70u));
                    func_08866510(game, word(game, entry + 0x44u), word(game, entry + 0x48u), frame.at(0x8u), frame.at(0x0u), frame.at(0x40u));
                    put8(game, frame.at(0x8u) + which + 0x20u, 0xFFu);
                    func_088661B8(game, word(game, entry + 0x44u), word(game, entry + 0x48u), frame.at(0x8u), frame.at(0x0u), static_cast<u32>(s8_at(game, frame.at(0x12u))), frame.at(0x40u));
                    func_088978B4(game, frame.at(0x70u));
                    func_088978B4(game, frame.at(0x40u));
                    func_088A7548(game, frame.at(0x0u));
                }
            }
            const u32 pending = static_cast<u32>(s16_at(game, self + slot * 2u + 0x3E84u));
            if (pending != 0xFFFFFFFFu) {
                func_088D69D0(game, word(game, self + 0x5ACu), slot, pending, 1u);
                put16(game, self + slot * 2u + 0x3E84u, 0xFFFFu);
            }
            if (u8_at(game, self + slot + 0x3E8Cu) != 0u) {
                const u32 pick = word(game, entry + 0x24u);
                func_088DA550(game, word(game, self + 0x5ACu), slot, word(game, record + (pick << 2) + 0x44u), pick);
                put8(game, self + slot + 0x3E8Cu, 0u);
            }
        }
    }
}

GT_FUNCTION(0x08860AD0u, func_08860AD0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08860740(game, word(game, self + 0x00000000u), a1, a2);
}

// When the flag is clear, marks the slot picked by entry a1 as free (-1).
GT_FUNCTION(0x08860C2Cu, func_08860C2C, Word, (Game &game, u32, u32 index, u32 a2, u32 a3)) {
    const u32 flag = a2 & 0xFFu;
    const u32 base = word(game, a3);
    const u32 entry = base + index * 0x50u + 0x4120u;
    if (flag != 0u) {
        return entry;
    }
    const s32 slot = s16_at(game, entry + 0x1Eu);
    const u32 table = word(game, base + 0x3F50u);
    const u32 record = static_cast<u32>(slot) * 392u + word(game, table);
    put(game, record + 0x2Cu, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// 0x08861168
GT_FUNCTION(0x08861168u, func_08861168, Word, (Game &game, u32 self, u32 name, u32 index, u32 slot, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 exclusive = a4 & 0xFFu;
    u32 flag = exclusive ^ 1u;
    if (slot != 0u) {
        const u32 list = word(game, self + 0x3F50u);
        const s32 wanted = static_cast<s8>(u8_at(game, self + index * 0x50u + 0x4120u + slot + 4u));
        const s32 count = static_cast<s32>(word(game, list + 4u));
        flag = 0u;
        u32 record = word(game, list);
        for (s32 position = 1; position <= count; ++position, record += 0x188u) {
            const u32 primary = word(game, record + 0x2Cu);
            const u32 secondary = word(game, record + 0x1Cu);
            const u32 chosen = primary != 0xFFFFFFFFu ? primary : secondary;
            if ((primary != 0xFFFFFFFFu || secondary != 0xFFFFFFFFu) && chosen == index && static_cast<u32>(wanted) == secondary) {
                flag = 1u;
                break;
            }
        }
    }
    const u32 object = static_cast<u32>(func_08B62344(game, 0x120u));
    func_08896A08(game, object, word(game, self + 0x5F4u), index);
    if (flag != 0u) {
        const u32 first = CarDriverParameter_get_controller_port(game, name);
        const u32 second = func_0889717C(game, name);
        u32 base = 0u;
        if (second == 0u && exclusive == 0u) base = self + first * 0x268u + 0xD8u;
        func_08895E74(game, object, word(game, self + 0x5B8u), base, first);
    } else {
        func_08895E74(game, object, 0u, 0u, 0xFFFFFFFFu);
    }
    return object;
}

// Releases slot `index` of a race: stops its two sounds and views, frees its car entry, resets the HUD state and
// clears every entry that referred to the slot.
GT_FUNCTION(0x088612C0u, func_088612C0, Word, (Game &game, u32 self, u32 index, u32 options)) {
    Frame frame(game, 0x20u);
    const u32 slot = self + index * 80u + 0x4120u;
    if (word(game, options + 0xCu) != 0u) {
        for (u32 view = 0u; view != 2u; ++view) {
            const u32 object = func_088F89FC(game, word(game, self + 0x5B4u), index, view);
            if (object == 0u) continue;
            func_088F9480(game, word(game, self + 0x5B4u), 0u, index, view);
            call_pointer(game, word(game, word(game, object) + 0xCu), {object});
            call_pointer(game, word(game, word(game, object) + 4u), {object});
        }
        func_088A23EC(game, word(game, self + 0x5B0u), index);
        if (u8_at(game, slot + 0x18u) == 0u) {
            const s32 entry = s16_at(game, slot + 0x1Eu);
            const u32 table = word(game, self + 0x3F50u);
            const u32 car = word(game, table) + static_cast<u32>(entry) * 0x188u;
            put8(game, car + 0x15u, 1u);
            func_0885D478(game, car, 0u);
            func_0885DA18(game, car);
            put(game, car + 0x2Cu, 0xFFFFFFFFu);
        }
        if (func_088DA0BC(game, word(game, self + 0x5ACu)) != 0u) {
            const u32 screen = word(game, self + 0x3E78u);
            put8(game, self + screen * 0x1C38u + 0x600u + index * 0xA8u + 0xD91u, 0u);
        }
    } else {
        const s32 entry = s16_at(game, slot + 0x1Eu);
        func_08866490(game, self + 0x401Cu, static_cast<u32>(entry));
        put8(game, slot + 0x17u, 0u);
        if (func_088DA0BC(game, word(game, self + 0x5ACu)) != 0u) {
            const u32 screen = word(game, self + 0x3E78u);
            const u32 panel = self + screen * 0x1C38u + 0x608u + index * 0xA8u;
            put8(game, panel + 0x12CAu, 0u);
            put8(game, panel + 0xD89u, 0u);
            put8(game, panel + 0x1029u, 0u);
            put8(game, panel + 0x102Au, 0u);
            put8(game, panel + 0x12C9u, 0u);
        }
    }
    u32 cars = word(game, self + 0x3F50u);
    s32 total = static_cast<s32>(word(game, cars + 4u));
    if (total > 0) {
        s32 position = 0;
        u32 offset = 0u;
        do {
            const u32 car = word(game, cars) + offset;
            ++position;
            u32 owner = word(game, car + 0x2Cu);
            offset += 0x188u;
            if (owner == 0xFFFFFFFFu) owner = word(game, car + 0x1Cu);
            if (owner == index) {
                put(game, car + 0x30u, 0xFFFFFFFFu);
                put(game, car + 0x2Cu, 0xFFFFFFFFu);
                cars = word(game, self + 0x3F50u);
            }
            total = static_cast<s32>(word(game, cars + 4u));
        } while (position < total);
    }
    for (u32 byte = 0u; byte != 2u; ++byte) put8(game, slot + 4u + byte, 0xFFu);
    put(game, slot + 0x24u, 0u);
    put8(game, slot + 0x19u, 0u);
    put8(game, slot + 0x1Au, 0u);
    return slot + 2u;
}

// Calls 088612C0 with (a1's word at +8, a0, a1).
GT_FUNCTION(0x08861528u, func_08861528, Word, (Game &game, u32 first, u32 second)) {
    return func_088612C0(game, word(game, second + 0x8u), first, second);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088616A8: the table update
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// self (a0). Nothing happens when 0x088DAA84(self[0x5AC]) answers zero. R = self + 0x608 + 7224 * self[0x3E78] (56 * 129) is a
// record of 0x1C38 bytes; u = 0x088D9C50(self[0x5AC], 0, R), and a non-zero u runs 0x08861538(self, R, u). Nothing more happens
// when the byte R[0x1C34] is zero. c = the signed halfword 0x088DA160(self[0x5AC]) is stored at R[0x1C32] and, when positive,
// R[0x1C2A + 2 * k] = 0x088DA170(self[0x5AC], k) for k below the re-read R[0x1C32].
// R[0x1C28] = 0, then for the n = 0x088D9F80(self[0x5AC]) slots j (entry j of 0xA8 bytes from R): when
// 0x088DC90C(self[0x5AC], j) is below 2 and the byte at R + 0xA8 * j + 0x102A is set, j is appended as a halfword at
// R[0x1C20 + 2 * R[0x1C28]] and R[0x1C28] += 1.
// The halfword list R[0x1C20, 0x1C20 + 2 * n) is then selection-sorted by the 64-bit key (high word at +0x24, low at +0x20) of the
// record R + 0x1018 + 168 * index: for i, with the pivot the entry i, every later entry whose key is below the pivot's is swapped
// in unless the byte R[0x1C35] equals that "below" answer (an equal key is never swapped).
// v0 = 0 on every exit (the `lbu` of the guard, and the sort's own `slt` on the way out).
GT_FUNCTION(0x088616A8u, func_088616A8, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x20u);
    if (func_088DAA84(game, word(game, self + 0x5ACu)) == 0u) return;  // v0 = 0
    const u32 index = word(game, self + 0x3E78u);
    const u32 record = self + (index * 56u + (index * 56u << 7u)) + 0x608u;
    const u32 found = func_088D9C50(game, word(game, self + 0x5ACu));
    if (found != 0u) (void)func_08861538(game, self, record, found);
    if (u8_at(game, record + 0x1C34u) == 0u) {
          // the `lbu` of the test
        return;
    }
    const u32 raw_count = func_088DA160(game, word(game, self + 0x5ACu));
    const u32 stored = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_count)));            // `seh v0, v0` right after the call
    put16(game, record + 0x1C32u, stored);             // the store sits in the delay slot of the test below
                                 // the `seh` leaves it in v0 for the path that skips the loop
    if (signed_of(stored) > 0) {
        u32 k = 0u;
        do {
            const u32 value = func_088DA170(game, word(game, self + 0x5ACu), k);
            const s32 count = s16_at(game, record + 0x1C32u);  // read before the store, which reaches this halfword at k = 4
            put16(game, record + 0x1C2Au + 2u * k, value);
            ++k;
            if (signed_of(k) >= count) break;
        } while (true);
    }
    put16(game, record + 0x1C28u, 0u);
    const s32 slots = signed_of(func_088D9F80(game, word(game, self + 0x5ACu)));
    if (slots > 0) {
        for (s32 j = 0; j != slots; ++j) {
            const u32 kind = func_088DC90C(game, word(game, self + 0x5ACu), static_cast<u32>(j));
            if (kind < 2u && u8_at(game, record + 0xA8u * static_cast<u32>(j) + 0x102Au) != 0u) {
                const u32 used = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, record + 0x1C28u))));
                put16(game, record + 0x1C20u + 2u * used, static_cast<u32>(j));
                put16(game, record + 0x1C28u, used + 1u);
            }
        }
    }
    const s32 n = s16_at(game, record + 0x1C28u);
    for (s32 i = 0; i < n - 1; ++i) {  // the loop test's `slt` leaves 0 in v0 when it ends
        u32 pivot = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, record + 0x1C20u + 2u * static_cast<u32>(i))))));
        u32 pivot_record = record + 0x1018u + 168u * pivot;
        const u32 descending = u8_at(game, record + 0x1C35u);
        for (s32 j = i + 1; j < n; ++j) {
            const u32 slot = record + 0x1C20u + 2u * static_cast<u32>(j);
            const u32 other = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, slot))));
            const u32 other_record = record + 0x1018u + 168u * other;
            const u32 pivot_high = word(game, pivot_record + 0x24u), pivot_low = word(game, pivot_record + 0x20u);
            const u32 other_high = word(game, other_record + 0x24u), other_low = word(game, other_record + 0x20u);
            u32 below = 1u;
            if (other_high != pivot_high) below = other_high < pivot_high ? 1u : 0u;
            else if (other_low == pivot_low) continue;  // an equal key is never swapped
            else below = other_low < pivot_low ? 1u : 0u;
            if (descending == below) continue;
            put16(game, slot, pivot);
            put16(game, record + 0x1C20u + 2u * static_cast<u32>(i), other);
            pivot = other;
            pivot_record = other_record;
        }
    }
}

// 0x088618E8: resets the state block at a0 (a1 & 0xFF is the mode: 1 runs one extra setup call first).
GT_FUNCTION(0x088618E8u, func_088618E8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 mode = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    func_0888B208(game, word(game, self + 0x5B8u));
    func_088DAFBC(game, word(game, self + 0x5ACu), word(game, self + 0x5B8u));
    if (mode == 1u) (void)func_08891534(game, self + 0x3F80u);
    u32 cell = self + 0x608u;
    for (u32 i = 0u; i != 2u; ++i) {
        func_0888AB4C(game, cell, 0u);
        cell += 0x1C38u;
    }
    for (u32 i = 0u; i != 4u; ++i) {
        put16(game, self + 0x3E84u + 2u * i, 0xFFFFu);
        put8(game, self + i + 0x3E8Cu, 0u);
    }
    put(game, self + 0x3E78u, 0u);
    put(game, self + 0x3FD4u, 0u);
    put8(game, self + 0x3FDBu, 0u);
}

// Fills a wall record from a request, optionally mirrors it to a partner slot, and registers it through the engine.
// Arguments are the object base, the slot index and the request record.
GT_FUNCTION(0x08862438u, func_08862438, Word, (Game &game, u32 self, u32 slot, u32 request)) {
    Frame frame(game, 0xE0u);
    const u32 base = frame.at(0u);
    const u32 elements = frame.at(0x48u);
    const u32 info = frame.at(0x10u);
    func_088A79AC(game, base, 0u);
    func_08897B8C(game, elements);
    func_08897B8C(game, elements + 0x30u);
    func_08866510(game, word(game, request + 8u), word(game, request + 0xCu), info, base, elements);

    auto destroy = [&]() -> u32 {
        func_088978B4(game, elements + 0x30u);
        func_088978B4(game, elements);
        return call_address(game, 0x088A7548u, {base}).v0;
    };
    if (static_cast<s32>(slot) < 0) {
        return destroy();
    }
    const u32 record = self + slot * 80u + 0x4120u;
    put8(game, record + 0x17u, 1u);
    const u32 name = record + 6u;
    const u32 kind = word(game, request);
    put8(game, record + 0x19u, 0u);
    put8(game, record + 0x18u, kind != 0u ? 1u : 0u);
    put8(game, record + 0x1Au, 0u);
    put(game, record + 0x44u, word(game, request + 8u));
    const u32 number = word(game, frame.at(0x10u));
    const u32 sign = static_cast<u32>(s8_at(game, frame.at(0x1Bu)));
    put(game, record + 0x48u, word(game, request + 0xCu));
    const u32 value_a = word(game, frame.at(0x20u));
    const u32 value_b = word(game, frame.at(0x24u));
    const u32 value_c = word(game, frame.at(0x28u));
    const u32 extra = word(game, request + 0x14u);
    put16(game, record + 0x1Eu, number);
    put(game, record + 0x24u, sign);
    put(game, record + 0x38u, value_a);
    put(game, record + 0x3Cu, value_b);
    put(game, record + 0x40u, value_c);
    put(game, record + 0x28u, extra);
    put8(game, record + 0x1Bu, 0u);
    put8(game, record + 0x1Cu, 0u);
    func_08B7C830(game, name, frame.at(0x32u), 0x10u);
    func_08B7C830(game, record, frame.at(0x2Cu), 4u);
    put8(game, record + 0x16u, 0u);
    put8(game, record + 4u, static_cast<u32>(-1));
    put8(game, record + 5u, static_cast<u32>(-1));

    if (u8_at(game, record + 0x18u) == 0u) {
        const s32 which = s16_at(game, record + 0x1Eu);
        const u32 table = word(game, self + 0x3F50u);
        const u32 units = (static_cast<u32>(which) << 6) - (static_cast<u32>(which) << 3);
        const u32 target = word(game, table) + (units << 3) - units;  // 0x188-byte entries
        func_0885D508(game, target, slot);
        put8(game, target + 0x15u, word(game, frame.at(0x14u)) != 0u ? 1u : 0u);
    }
    func_088DAA40(game, word(game, self + 0x5ACu), slot, word(game, record + 0x40u));
    const u32 entry = func_0885DDD8(game, self, slot, word(game, record + 0x38u), word(game, record + 0x3Cu));
    put(game, entry + 0xCu, word(game, record + 0x40u));

    if (word(game, frame.at(0x14u)) != 0u) {
        const u32 bank = word(game, self + 0x3E78u);
        const u32 units = (bank << 6) - (bank << 3);
        const u32 target = units + (units << 7) + self + 0x608u;  // 7224-byte banks
        func_0888A9B8(game, target, slot, name, word(game, record + 0x3Cu), 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
        return destroy();
    }
    if (u8_at(game, request + 0x18u) != 0u) {
        func_08860C80(game, self, slot, 0u, 0xFFFFFFFFu);
        return destroy();
    }
    const s32 partner = static_cast<s32>(word(game, request + 0x10u));
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    s32 slots = 1;
    put(game, frame.at(8u), slot);
    if (partner >= 0) {
        const u32 twin = self + static_cast<u32>(partner) * 80u + 0x4120u;
        const u32 twin_name = twin + 6u;
        u8 text[16];
        for (u32 k = 0u; k < 16u; ++k) text[k] = static_cast<u8>(u8_at(game, name + k));
        const u32 flag18 = u8_at(game, record + 0x18u);
        const u32 half1e = u16_at(game, record + 0x1Eu);
        const u32 word24 = word(game, record + 0x24u);
        const u32 word28 = word(game, record + 0x28u);
        const u32 word44 = word(game, record + 0x44u);
        const u32 word48 = word(game, record + 0x48u);
        const u32 half20 = u16_at(game, record + 0x20u);
        put(game, frame.at(0xCu), static_cast<u32>(partner));
        slots = 2;
        put8(game, twin + 0x18u, flag18);
        put16(game, twin + 0x1Eu, half1e);
        put(game, twin + 0x24u, word24);
        put(game, twin + 0x28u, word28);
        put(game, twin + 0x44u, word44);
        put(game, twin + 0x48u, word48);
        put16(game, twin + 0x20u, half20);
        put8(game, twin + 0x19u, 0u);
        put8(game, twin + 0x1Au, 0u);
        put8(game, twin + 0x1Bu, 0u);
        for (u32 k = 0u; k < 16u; ++k) put8(game, twin_name + k, text[k]);
        const u32 last = u8_at(game, name + 0x10u);
        u8 head[4];
        for (u32 k = 0u; k < 4u; ++k) head[k] = static_cast<u8>(u8_at(game, record + k));
        put8(game, twin_name + 0x10u, last);
        for (u32 k = 0u; k < 4u; ++k) put8(game, twin + k, head[k]);
    }
    if (RaceParameter_with_ghost(game, word(game, self + 0x5ACu) + 4u) != 0u) {
        func_088DC784(game, word(game, self + 0x5ACu), 1u);
    }
    for (s32 i = 0; i < slots; ++i) {
        const u32 value = word(game, frame.at(8u + 4u * static_cast<u32>(i)));
        func_08860C80(game, self, value, base, i != 0 ? slot : 0xFFFFFFFFu);
    }
    return destroy();
}

// func_08861528 with other constants:
GT_FUNCTION(0x088627E4u, func_088627E4, Word, (Game &game, u32 first, u32 second)) {
    return func_08862438(game, word(game, second + 0x4u), first, second);
}

// --- 0x088627F4 ---
// a0 = owner. state = word(owner) + 0x3F80; two probes (0x08891608, 0x08891544) must answer non-zero. 0x088915C8
// and 0x088915D4 answer two objects, three 8-byte temporaries are built at sp+0/8/0x10 and handed to 0x08861B20;
// the record count is the byte-reversed word at state+0xD8 (also written to the state's +4) and the walk over it runs
// 0x188-byte records: the two 0x30-byte temporaries at sp+0x28/0x58 are built, filled from slots 0..1 when the index
// is below 0x0888FE78's answer, copied out through 0x0885DBF4, and destroyed. When 0x08862150 answers 0 for an index
// the walk stops with v0 = 0; otherwise v0 = 0x088622CC(owner).
GT_FUNCTION(0x088627F4u, func_088627F4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xD0u);
    u32 state = word(game, self) + 0x3F80u;
    if (func_08891608(game, state) == 0u) {
        return;
    }
    if (func_08891544(game, state) == 0u) {
        return;
    }
    const u32 list = func_088915C8(game, state);
    state = func_088915D4(game, state);
    func_088D65DC(game, frame.at(0x0u));
    func_08890478(game, list, frame.at(0x0u));
    func_08894444(game, frame.at(0x8u));
    func_08890448(game, list, frame.at(0x8u));
    func_08893F7C(game, frame.at(0x10u));
    func_08890418(game, list, frame.at(0x10u));
    func_08861B20(game, self, frame.at(0x0u), frame.at(0x8u), frame.at(0x10u), 0u);
    const u32 table = word(game, word(game, self) + 0x3F50u);
    const s32 count = static_cast<s32>(__builtin_bswap32(word(game, state + 0xD8u)));
    put(game, frame.at(0x94u), static_cast<u32>(count));
    put(game, table + 0x4u, static_cast<u32>(count));
    const u32 temp = frame.at(0x18u);
    u32 result = 0u;
    bool stopped = false;
    if (count > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        put(game, frame.at(0x90u), 0u);
        for (;;) {
            func_088A79AC(game, temp, 0u);
            func_088902EC(game, list, index, temp);
            const u32 elements = func_0888FE78(game, list, index);
            for (u32 i = 0u; i != 2u; ++i) func_08897B8C(game, frame.at(0x28u + i * 0x30u));
            for (u32 i = 0u; i != 2u; ++i) {
                const u32 slot = frame.at(0x28u + i * 0x30u);
                if (static_cast<s32>(i) < static_cast<s32>(elements)) {
                    func_08890330(game, list, index, i, slot);
                    put(game, frame.at(0x20u + i * 0x4u), slot);
                } else {
                    put(game, frame.at(0x20u + i * 0x4u), 0u);
                }
            }
            const u32 block = word(game, word(game, self) + 0x3F50u);
            const u32 destination = word(game, block) + offset;
            const u32 source = CarParameter_target(game, temp);
            func_0885DBF4(game, destination, source, temp, frame.at(0x20u));
            const bool accepted = func_08862150(game, self, index) != 0u;
            // The two temporaries are destroyed from the top down: sp+0x88 - 0x30, then sp+0x28.
            func_088978B4(game, frame.at(0x88u - 0x30u));
            func_088978B4(game, frame.at(0x28u));
            func_088A7548(game, temp);
            if (!accepted) {
                stopped = true;
                result = 0u;
                break;
            }
            offset += 0x188u;
            ++index;
            put(game, frame.at(0x90u), offset);
            if (index == static_cast<u32>(count)) {
                result = func_088622CC(game, self);
                break;
            }
        }
    }
    if (!stopped && count <= 0) result = func_088622CC(game, self);
    func_08893CC0(game, frame.at(0x10u));
    func_08894028(game, frame.at(0x8u));
    func_088D5CF0(game, frame.at(0x0u));
}

// 0x08862BF8 (a0 = an object): when 0x08862A90(a0) is not zero, the word at +0x3F80 of *a0 goes to 0x088915D4 and
// its word at +0xE0 (its bytes reversed by `wsbw`) is the second argument of 0x088DADAC, whose first is the word at
// +0x5AC of *a0. v0 = v1 = 1 when that ran, 0 otherwise.
GT_FUNCTION(0x08862BF8u, func_08862BF8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_08862A90(game, self) != 0u) {
        const u32 found = func_088915D4(game, word(game, self) + 0x3F80u);
        const u32 reversed = __builtin_bswap32(word(game, found + 0xE0u));
        func_088DADAC(game, word(game, word(game, self) + 0x5ACu), reversed);
        result = 1u;
    }
    return result;
}

// ---- 0x08862C4C: when this->+4 exists, call its vtable word 0 with (object, *this) and clear both words; v0 is the
// callee's (untouched when there is no +4). ----
GT_FUNCTION(0x08862C4Cu, func_08862C4C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 4u);
    if (inner == 0u) return;
    const u32 vtable = word(game, inner);
    const u32 target = word(game, vtable);
    call_pointer(game, target, {inner, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// Creates the sub-objects of a screen (a0) and connects them to each other.
GT_FUNCTION(0x08862C90u, func_08862C90, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x60u);
    func_08866908(game);
    u32 resource = func_08ABF3CC(game, 0x08C9F5ACu, 8u);
    put(game, self + 0x90u, resource);
    u32 method = word(game, word(game, resource) + 0xCu);
    put(game, frame.at(0x20u), self + 0x3F80u);
    call_pointer(game, method, {resource});
    resource = func_08ABF3CC(game, 0x08C9F5C8u, 8u);
    put(game, self + 0x94u, resource);
    call_pointer(game, word(game, word(game, resource) + 0xCu), {resource});
    resource = word(game, self + 0x94u);
    call_pointer(game, word(game, word(game, resource) + 0x30u), {resource, 0u});
    resource = word(game, self + 0x90u);
    call_pointer(game, word(game, word(game, resource) + 0x30u), {resource, 0u});

    u32 created = static_cast<u32>(func_08B62344(game, 0x110u));
    func_0890BD30(game, created);
    put(game, self + 0x98u, created);
    put8(game, self + 0x9Cu, 0u);
    put(game, self + 0x58u, self + 0xA0u);
    const u32 shared = func_0885DDC8(game);
    func_0892BAA8(game, self + 0xD8u, self + 0xA0u, shared, 0u);
    const u32 handle = func_0892B71C(game, 0u);
    put(game, self + 0x36Cu, func_08B21938(game, handle));
    put(game, self + 0x5BCu, self);
    func_08896CC8(game, self + 0x5BCu, 0u, 0x088612B8u);
    func_08896CC8(game, self + 0x5BCu, 1u, 0x0885DEE8u);
    func_08896CC8(game, self + 0x5BCu, 2u, 0x0885DEF0u);

    created = static_cast<u32>(func_08B62344(game, 0x788u));
    func_088E29DC(game, created, word(game, self + 0x90u));
    put(game, self + 0x5ACu, created);
    func_088D9C34(game, created, 0u, 0x1C38u);
    created = static_cast<u32>(func_08B62344(game, 0x64u));
    func_088A31B4(game, created, 4u);
    put(game, self + 0x5B0u, created);
    created = static_cast<u32>(func_08B62344(game, 0x44u));
    func_088982C4(game, created);
    const u32 pool = word(game, self + 0x5B0u);
    put(game, self + 0x5B4u, created);
    func_08898664(game, created, word(game, pool + 0x54u));
    func_088914B4(game, word(game, frame.at(0x20u)), word(game, self + 0x5ACu), word(game, self + 0x5B0u), word(game, self + 0x5B4u), self + 0x3F88u, self + 0x3F90u);
    func_0889364C(game, self + 0x600u);
    func_08865F04(game, self + 0x3F58u, self + 0xD8u, word(game, self + 0x5ACu), word(game, self + 0x5B4u), self + 0x600u);
    u32 view = word(game, self + 0x5ACu);
    const u32 mode = func_08866174(game);
    func_088DA0AC(game, view, mode);
    func_088DAEB0(game, word(game, self + 0x5ACu), word(game, self + 0x5B0u));
    func_088DAF70(game, word(game, self + 0x5ACu), word(game, self + 0x5B4u));
    func_088DA770(game, word(game, self + 0x5ACu), 0x088627E4u, self);
    func_088DA77C(game, word(game, self + 0x5ACu), 0x08861528u, self);
    func_08896CB8(game);
    func_08917EE4(game, self + 0x5CCu);
    func_08917E44(game, self + 0x5CCu, self + 0xD8u);
    func_088D9E60(game, word(game, self + 0x5ACu), self + 0x5CCu);

    const u32 first = func_088C53C8(game);
    u32 list = word(game, self + 0x5B4u);
    put(game, self + 0x5F0u, first);
    func_0889867C(game, list, first);
    view = word(game, self + 0x5ACu);
    const u32 provider = func_088B1340(game);
    const u32 second = func_088B1350(game, frame.at(1u), provider, view);
    list = word(game, self + 0x5B4u);
    put(game, self + 0x5F4u, second);
    func_08898684(game, list, second);
    const u32 third = func_088EF7B4(game);
    put(game, self + 0x5F8u, third);
    if (third != 0u) {
        const u32 owner_view = word(game, self + 0x5ACu);
        const u32 owner_first = word(game, self + 0x5F0u);
        const u32 owner_second = word(game, self + 0x5F4u);
        put(game, frame.at(0xCu), owner_view);
        put(game, frame.at(0x10u), owner_first);
        put(game, frame.at(0x14u), owner_second);
        method = word(game, word(game, third) + 8u);
        call_pointer(game, method, {third, frame.at(0xCu), owner_second, third});
    }
    const u32 attached = word(game, self + 0x5F8u);
    func_088DB5CC(game, word(game, self + 0x5ACu), attached);

    created = static_cast<u32>(func_08B62344(game, 8u));
    func_0889DA58(game, created, 4u);
    const u32 entry = word(game, self + 0x5F4u);
    put(game, self + 0x5FCu, created);
    func_0889D8A0(game, created, entry, 0x088B1550u);
    const u32 extra = word(game, self + 0x5F8u);
    if (extra != 0u) func_0889D8A0(game, word(game, self + 0x5FCu), extra, 0x08B8E500u);
    func_088A1408(game, word(game, self + 0x5B0u), 0x0889D738u, word(game, self + 0x5FCu));
    func_088DAF80(game, word(game, self + 0x5ACu), self + 0x3FDCu);
    func_088DAF78(game, word(game, self + 0x5ACu), self + 0x3FE4u);
    func_088663A0(game, self + 0x401Cu);

    const u32 final_view = word(game, self + 0x5ACu);
    put(game, self + 0x45D8u, final_view);
    put(game, frame.at(8u), final_view);
    put(game, frame.at(4u), 0x08CBF368u);
    created = static_cast<u32>(func_08B62344(game, 0x38u));
    result = func_0888E7BC(game, created, word(game, self + 0x5ACu), self + 0x5CCu, self + 0x3F88u, self + 0x3F90u, word(game, frame.at(0x20u)), self + 0x600u);
    put(game, self + 0x5B8u, created);
    return result;
}

// Forwards with the object +0x0: func_08863094 (func_08862C90), Organizer::set_no_input_limit_second-style ones (tail calls);
// CarParameter::begin_parts_change / end_parts_change do the same in src/game/car/car_parameter.cpp.
GT_FUNCTION(0x08863094u, func_08863094, Word, (Game &game, u32 a0)) {
    return func_08862C90(game, word(game, a0));
}

// Tears down a screen: releases its owned objects and the four cached slots at self+0x3FE0, then resets its two views.
GT_FUNCTION(0x0886309Cu, func_0886309C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40);
    const u32 sp = frame.at(0);
    const auto virtual_call = [&](u32 object, u32 slot) {
        call_pointer(game, word(game, word(game, object) + slot), {object});
    };
    const u32 listener = word(game, self + 0x5B8);
    if (listener != 0) virtual_call(listener, 4);
    func_088663EC(game, self + 0x401C);
    const u32 worker = word(game, self + 0x5FC);
    if (worker != 0) {
        func_0889D674(game, worker);
        func_08B64654(game, worker);
    }
    u32 resource = word(game, self + 0x5F8);
    put(game, self + 0x5FC, 0);
    func_088EF7EC(game, sp + 2, resource);
    resource = word(game, self + 0x5F4);
    put(game, self + 0x5F8, 0);
    func_088B13A4(game, sp + 1, resource);
    resource = word(game, self + 0x5F0);
    put(game, self + 0x5F4, 0);
    func_088C53FC(game, sp, resource);
    const u32 child = word(game, self + 0x5AC);
    put(game, self + 0x5F0, 0);
    func_088D9E60(game, child, 0);
    func_08917E54(game, self + 0x5CC);
    func_08917F44(game, self + 0x5CC);
    func_08896CC0(game);
    func_08865F30(game, self + 0x3F58);
    func_08891708(game, self + 0x3F80);
    func_08893654(game);
    const u32 owned = word(game, self + 0x5B0);
    if (owned != 0) {
        put(game, self + 0x5B0, 0);
        virtual_call(owned, 4);
    }
    const u32 scene = word(game, self + 0x5AC);
    if (scene != 0) {
        put(game, self + 0x5AC, 0);
        func_088E379C(game, scene);
        func_08B64654(game, scene);
    }
    func_0892B9DC(game, self + 0xD8, self + 0xA0);
    const u32 second = word(game, self + 0x94);
    put(game, self + 0x58, 0);
    put8(game, self + 0x9C, 0);
    call_pointer(game, word(game, word(game, second) + 0x30), {second, 0, second});
    const u32 first = word(game, self + 0x90);
    call_pointer(game, word(game, word(game, first) + 0x30), {first, 0});
    const u32 extra = word(game, self + 0x98);
    if (extra != 0) {
        func_0890B62C(game, extra);
        func_08B64654(game, extra);
    }
    put(game, self + 0x98, 0);
    for (u32 i = 0; i != 4; ++i) {
        const u32 entry = self + 0x3FE0 + i * 8;
        const u32 size = word(game, entry + 0xC);
        if (size == 0) continue;
        const u32 cached = word(game, entry + 0x10);
        if (cached != 0) {
            call_pointer(game, word(game, word(game, cached)), {cached, size});
            put(game, entry + 0x10, 0);
            put(game, entry + 0xC, 0);
        }
        put(game, entry + 0xC, 0);
        // The shared empty object, made on first use.
        if (s8_at(game, 0x08D75220u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75220u)) != 0) {
            put(game, 0x08D7525Cu, 0x08CBF338u);
            func_08B64494(game, 0x08D75220u);
        }
        put(game, entry + 0x10, 0x08D7525Cu);
    }
    virtual_call(word(game, self + 0x94), 0x10);
    virtual_call(word(game, self + 0x94), 0);
    virtual_call(word(game, self + 0x90), 0x10);
    virtual_call(word(game, self + 0x90), 0);
    func_08866910(game);
}

// 0x08863340 (a0 = object): the whole body is `j 0x0886309C` with `lw $a0, 0x0($a0)` in the delay slot, so the word at
// +0 of the object becomes the callee's a0. v0 is left alone.
GT_FUNCTION(0x08863340u, func_08863340, Void, (Game &game, u32 self)) {
    func_0886309C(game, word(game, self));
}

// 0x08863348 (self, a1, a2): 0x089624FC(self + 0x44BC) non-zero answers at once; otherwise 0x08963418 builds two
// reference-counted pairs on the frame and they are assigned to self + 0x44BC/+0x44C0 and self + 0x44C4/+0x44C8. An
// assignment increments the new count (+4), decrements the old one and, on the last use, runs the old object's virtual
// +8 then its +0xC. The two temporaries at frame +0xC and +0x14 are released the same way.
GT_FUNCTION(0x08863348u, func_08863348, Word, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    Frame frame(game, 0x40u);
    const u32 first = self + 0x44BCu;
    const u32 second = self + 0x44C0u;
    const u32 third = self + 0x44C4u;
    const u32 fourth = self + 0x44C8u;
    const u32 check = func_089624FC(game, first);
    if (check != 0u) {
        return check;
    }
    put(game, frame.at(0u), arg1);
    put(game, frame.at(4u), arg2);
    func_08963418(game, frame.at(8u), frame.at(0u));
    const u32 first_data = word(game, frame.at(8u));
    const u32 first_ctrl = word(game, frame.at(0xCu));
    put(game, first, first_data);
    // The first assignment (its v0 is overwritten by the second block's 0x10 load below).
    if (first_ctrl != word(game, second)) {
        if (first_ctrl != 0u) put(game, first_ctrl + 4u, word(game, first_ctrl + 4u) + 1u);
        const u32 old = word(game, second);
        if (old != 0u && word(game, old + 4u) == 1u) {
            put(game, old + 4u, 0u);
            call_pointer(game, word(game, word(game, old) + 8u), {old});
            if (word(game, old + 8u) == 1u) {
                put(game, old + 8u, 0u);
                call_pointer(game, word(game, word(game, old) + 0xCu), {old});
            } else {
                put(game, old + 8u, word(game, old + 8u) - 1u);
            }
        } else if (old != 0u) {
            put(game, old + 4u, word(game, old + 4u) - 1u);
        }
        put(game, second, first_ctrl);
    }
    const u32 second_data = word(game, frame.at(0x10u));
    const u32 second_ctrl = word(game, frame.at(0x14u));
    put(game, third, second_data);
    u32 v0 = second_data;
    if (second_ctrl != word(game, fourth)) {
        if (second_ctrl != 0u) {
            put(game, second_ctrl + 4u, word(game, second_ctrl + 4u) + 1u);
            v0 = 1u;  // the sc of the increment
        }
        const u32 old = word(game, fourth);
        if (old != 0u) {
            v0 = 1u;
            if (word(game, old + 4u) == 1u) {
                put(game, old + 4u, 0u);
                v0 = call_pointer(game, word(game, word(game, old) + 8u), {old}).v0;
                if (word(game, old + 8u) == 1u) {
                    put(game, old + 8u, 0u);
                    v0 = call_pointer(game, word(game, word(game, old) + 0xCu), {old}).v0;
                } else {
                    put(game, old + 8u, word(game, old + 8u) - 1u);
                    v0 = 1u;
                }
            } else {
                put(game, old + 4u, word(game, old + 4u) - 1u);
            }
        }
        put(game, fourth, second_ctrl);
    }
    // Release the pair's second control block, then its first.
    if (second_ctrl != 0u) {
        v0 = 1u;
        if (word(game, second_ctrl + 4u) == 1u) {
            put(game, second_ctrl + 4u, 0u);
            v0 = call_pointer(game, word(game, word(game, second_ctrl) + 8u), {second_ctrl}).v0;
            if (word(game, second_ctrl + 8u) == 1u) {
                put(game, second_ctrl + 8u, 0u);
                v0 = call_pointer(game, word(game, word(game, second_ctrl) + 0xCu), {second_ctrl}).v0;
            } else {
                put(game, second_ctrl + 8u, word(game, second_ctrl + 8u) - 1u);
                v0 = 1u;
            }
        } else {
            put(game, second_ctrl + 4u, word(game, second_ctrl + 4u) - 1u);
        }
    }
    if (first_ctrl != 0u) {
        v0 = 1u;
        if (word(game, first_ctrl + 4u) == 1u) {
            put(game, first_ctrl + 4u, 0u);
            v0 = call_pointer(game, word(game, word(game, first_ctrl) + 8u), {first_ctrl}).v0;
            if (word(game, first_ctrl + 8u) == 1u) {
                put(game, first_ctrl + 8u, 0u);
                v0 = call_pointer(game, word(game, word(game, first_ctrl) + 0xCu), {first_ctrl}).v0;
            } else {
                put(game, first_ctrl + 8u, word(game, first_ctrl + 8u) - 1u);
                v0 = 1u;
            }
        } else {
            put(game, first_ctrl + 4u, word(game, first_ctrl + 4u) - 1u);
        }
    }
    return v0;
}

// func_088635CC(this): func_08863348(the object +0x0), then func_088D8B20(the member +0x5AC, the object + 0x44BC) (tail call).
GT_FUNCTION(0x088635CCu, func_088635CC, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08863348(game, word(game, self), a1, a2);
    }
    const u32 object = word(game, self);
    func_088D8B20(game, word(game, object + 1452u), object + 17596u);
}

// 0x088638A8 (a0 = object): the whole body is `lw a0, 0x0(a0); j 0x08863630` — the member at +0 goes on to 0x08863630.
GT_FUNCTION(0x088638A8u, func_088638A8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08863630(game, word(game, a0), a1);
}

GT_FUNCTION(0x08863D58u, func_08863D58, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_088638B0(game, word(game, self));
    }
    const u32 child = word(game, self);
    func_088D8CA8(game, word(game, child + 0x5ACu), child + 0x44DCu);
}

} // namespace gt::game
