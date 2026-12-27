// Functions from 08B5C000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B5C018 (a0 = first, a1 = other, a2 = last): splices the (a0, a2) chain into the list next to a1 (the +0/+4 links),
// doing nothing when the chain is empty. v0 = the other node's next link on the splice path.
GT_FUNCTION(0x08B5C018u, func_08B5C018, Void, (Game &game, u32 first, u32 other, u32 last)) {
    if (first == last) return;
    const u32 last_next = word(game, last + 4u);
    const u32 other_next = word(game, other + 4u);
    const u32 first_next = word(game, first + 4u);
    put(game, first + 4u, last_next);
    const u32 other_link = word(game, other + 4u);  // read again: the store above can change it
    put(game, last_next, first);
    put(game, last + 4u, other_link);
    put(game, other_next, last);
    put(game, other + 4u, first_next);
    put(game, first_next, other);
}

// func_08B5C078(node, pos): links `node` into a circular doubly linked list before `pos` (next at +0, previous at +4).
GT_FUNCTION(0x08B5C078u, func_08B5C078, Word, (Game &game, u32 node, u32 pos)) {
    const u32 previous = word(game, pos + 4u);
    put(game, node, pos);
    put(game, node + 4u, previous);
    const u32 before = word(game, pos + 4u);
    put(game, pos + 4u, node);
    put(game, before, node);
    return before;
}

// func_08B5C094(node): unlinks `node` from such a list.
GT_FUNCTION(0x08B5C094u, func_08B5C094, Void, (Game &game, u32 node)) {
    const u32 previous = word(game, node + 4u);
    const u32 next = word(game, node);
    put(game, next + 4u, previous);
    put(game, previous, next);
}

// Swaps the contents of two circular doubly linked lists given their sentinel nodes.
GT_FUNCTION(0x08B5C0A8u, func_08B5C0A8, Void, (Game &game, u32 first, u32 second)) {
    const u32 first_next = word(game, first);
    if (first == first_next) {
        const u32 next = word(game, second);
        if (second == next) return;
        const u32 previous = word(game, second + 0x4u);
        put(game, first, next);
        put(game, first + 0x4u, previous);
        put(game, previous, first);
        put(game, next + 0x4u, first);
        put(game, second, second);
        put(game, second + 0x4u, second);
        return;
    }
    const u32 second_next = word(game, second);
    if (second == second_next) {
        const u32 previous = word(game, first + 0x4u);
        put(game, second, first_next);
        put(game, second + 0x4u, previous);
        put(game, previous, second);
        put(game, first_next + 0x4u, second);
        put(game, first, first);
        put(game, first + 0x4u, first);
        return;
    }
    put(game, first, second_next);
    put(game, second, first_next);
    const u32 first_previous = word(game, first + 0x4u);
    const u32 second_previous = word(game, second + 0x4u);
    put(game, first + 0x4u, second_previous);
    put(game, second + 0x4u, first_previous);
    const u32 head = word(game, first);
    const u32 tail = word(game, first + 0x4u);
    put(game, head + 0x4u, first);
    put(game, tail, first);
    const u32 other_head = word(game, second);
    const u32 other_tail = word(game, second + 0x4u);
    put(game, other_head + 0x4u, second);
    put(game, other_tail, second);
}

GT_FUNCTION(0x08B5C144u, func_08B5C144, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

GT_FUNCTION(0x08B5C14Cu, func_08B5C14C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self, value);
}

GT_FUNCTION(0x08B5C154u, func_08B5C154, Word, (Game &game, u32 category)) {
    constexpr u32 kCategoryMask = 0x3Fu;
    constexpr u32 kBadCategoryText = 0x08CB5778u;
    Frame frame(game, 0x10u);
    if (category == 0u) return category;
    if ((category & ~kCategoryMask) != 0u) {
        // A bit outside the six category bits: the throw.
        return static_cast<u32>(func_08B5AFDC(game, kBadCategoryText));
    }
    // The low-bit mask check passes for 1..63 (and 0 above): the category is returned as given.
    return category;
}

// func_08B5C230() -> the word at 0x08D6E118, after func_08B5C218() has run when it was 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word nonzero (returns it at once; the routes always find it 0 and take the init call, so the early return is checked against the asm only).
GT_FUNCTION(0x08B5C230u, func_08B5C230, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    constexpr u32 kLazyWord = 0x08D6E118u;
    answer = word(game, kLazyWord); result = answer;
    if (answer != 0u) return result;
    {
        Frame frame(game, 0x10u);
        (void)func_08B5C218(game);
    }
    return word(game, kLazyWord);
}

// func_08B5C274() -> 0x08C95D4C.
GT_FUNCTION(0x08B5C274u, func_08B5C274, Word, (Game &)) {
    return 0x08C95D4Cu;
}

// 0x08B5C280: stores the vtable 0x08CDAE78 at *this; v0 = it.
GT_FUNCTION(0x08B5C280u, func_08B5C280, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDAE78u);
    return 0x08CDAE78u;
}

GT_FUNCTION(0x08B5C290u, func_08B5C290, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDAE78u);
    return 0x08CDAE78u;
}

GT_FUNCTION(0x08B5C2A0u, func_08B5C2A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDAE78u);
    func_08B64654(game, self);
}

// func_08B5C2B0(p) -> *p - 1, after *p = func_08B60804(0x08D6E110, 1) + 1 when *p is 0 (an id taken from a counter on first use).
GT_FUNCTION(0x08B5C2B0u, func_08B5C2B0, Word, (Game &game, u32 p)) {
    u32 id = word(game, p);
    if (id == 0u) {
        Frame frame(game, 0x10u);
        id = func_08B60804(game, 0x08D6E110u, 1u) + 1u;
        put(game, p, id);
    }
    return id - 1u;
}

// Releases the two owner tables and their entries, then the six member slots, and hands the remaining member block on.
GT_FUNCTION(0x08B5CA20u, func_08B5CA20, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const auto release_entries = [&](u32 table_offset) {
        u32 index = 0u;
        while (index < word(game, self + 8u)) {
            const u32 entry = word(game, word(game, self + table_offset) + (index << 2));
            if (entry != 0u) {
                if (func_08B60804(game, entry + 4u, 0xFFFFFFFFu) == 1u) {
                    call_virtual(game, entry, 4u, {entry});
                }
            }
            ++index;
        }
        return index;
    };
    u32 table = word(game, self + 4u);
    if (table != 0u) {
        if (word(game, self + 8u) == 0u) {
            func_08B61FC0(game, table);
        } else {
            (void)release_entries(4u);
            table = word(game, self + 4u);
            if (table != 0u) func_08B61FC0(game, table);
        }
    }
    table = word(game, self + 0xCu);
    if (table != 0u) {
        if (word(game, self + 8u) == 0u) {
            func_08B61FC0(game, table);
        } else {
            (void)release_entries(0xCu);
            table = word(game, self + 0xCu);
            if (table != 0u) func_08B61FC0(game, table);
        }
    }
    u32 members = word(game, self + 0x10u);
    if (members == 0u) return;
    u32 offset = 0u;
    do {
        const u32 item = word(game, members + offset);
        offset += 4u;
        if (item != 0u) {
            func_08B61FC0(game, item);
            members = word(game, self + 0x10u);
        }
    } while (offset != 0x18u);
    if (members == 0u) return;
    frame.close();
    func_08B61FC0(game, members);
}

// Fills the registry object's two 14-entry tables, builds and registers the static objects, then looks up four names and
// stores their objects in the table at +0xC. Arguments: self = registry object, first = its first word.
void zero_words(Game &game, u32 base, u32 from, u32 to) {
    for (u32 offset = from; offset <= to; offset += 4u) put(game, base + offset, 0u);
}

GT_FUNCTION(0x08B5D788u, func_08B5D788, Word, (Game &game, u32 self, u32 first)) {
    Frame frame(game, 0x30u);
    const u32 table_b = 0x08D72644u;
    const u32 table_a = 0x08D7267Cu;
    put(game, self, first);
    put(game, self + 8u, 14u);
    put(game, self + 0x10u, 0u);
    put(game, self + 4u, table_a);
    put(game, self + 0xCu, table_b);
    for (u32 index = 0; index < 14u; ++index) {
        put(game, table_b + index * 4u, 0u);
        put(game, table_a + index * 4u, 0u);
    }
    put(game, self + 0x10u, 0x08D726C0u);
    const u32 defaults = func_08B5C274(game);
    put(game, 0x08D726C0u, 0x08D726B4u);
    put8(game, 0x08D726B4u, u8_at(game, defaults));
    put8(game, 0x08D726B4u + 1u, u8_at(game, defaults + 1u));
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) put(game, word(game, self + 0x10u) + offset, 0u);

    func_08B64CD0(game, 0x08D72424u, 0u, 0u, 1u);
    func_08B5D3DC(game, self, 0x08D721D4u, 0x08D72424u);
    func_08B647C0(game, 0x08D723F0u, 1u);
    func_08B5D3DC(game, self, 0x08D721C8u, 0x08D723F0u);

    const u32 slot_a = 0x08D7232Cu;
    const u32 slot_b = 0x08D7240Cu;
    put(game, slot_a, 0x08CDBAD8u);
    put(game, slot_b + 4u, 1u);
    put(game, slot_b + 8u, slot_a);
    put(game, slot_a + 4u, 1u);
    put(game, slot_a + 8u, 0u);
    put(game, slot_a + 0xCu, 0u);
    put8(game, slot_a + 0x10u, 0u);
    zero_words(game, slot_a, 0x14u, 0x20u);
    put8(game, slot_a + 0x24u, 0u);
    put8(game, slot_a + 0x25u, 0u);
    put8(game, slot_a + 0x64u, 0u);
    put(game, slot_b, 0x08CDB798u);
    func_08B60DB8(game, slot_b);
    func_08B5D3DC(game, self, 0x08D77484u, slot_b);

    put(game, 0x08D72404u + 4u, 1u);
    put(game, 0x08D72404u, 0x08CDB958u);
    func_08B5D3DC(game, self, 0x08D77480u, 0x08D72404u);
    put(game, 0x08D723FCu + 4u, 1u);
    put(game, 0x08D723FCu, 0x08CDB998u);
    func_08B5D3DC(game, self, 0x08D7747Cu, 0x08D723FCu);

    const u32 entry_c = 0x08D72418u;
    put(game, entry_c + 4u, 1u);
    put(game, entry_c, 0x08CDB7C0u);
    const u32 made = func_08B5C230(game);
    put(game, entry_c + 8u, made);
    func_08B5D3DC(game, self, 0x08D77468u, entry_c);

    const u32 bases[2] = {0x08D722A4u, 0x08D722E8u};
    const u32 holders[2] = {0x08D723D8u, 0x08D723E4u};
    const u32 base_types[2] = {0x08CDBAB8u, 0x08CDBAC8u};
    const u32 holder_types[2] = {0x08CDB838u, 0x08CDB800u};
    const u32 names[2] = {0x08D77494u, 0x08D77490u};
    for (int which = 0; which < 2; ++which) {
        const u32 base = bases[which];
        const u32 holder = holders[which];
        put(game, base, base_types[which]);
        put(game, holder + 4u, 1u);
        put(game, holder + 8u, base);
        put(game, base + 4u, 1u);
        put(game, base + 8u, 0u);
        put(game, base + 0xCu, 0u);
        put8(game, base + 0x10u, 0u);
        put8(game, base + 0x11u, 0u);
        put8(game, base + 0x12u, 0u);
        zero_words(game, base, 0x14u, 0x34u);
        put8(game, base + 0x43u, 0u);
        put(game, holder, holder_types[which]);
        if (which == 0) func_08B60910(game, holder);
        else func_08B60C98(game, holder);
        func_08B5D3DC(game, self, names[which], holder);
    }

    put(game, 0x08D723D0u + 4u, 1u);
    put(game, 0x08D723D0u, 0x08CDB900u);
    func_08B5D3DC(game, self, 0x08D7748Cu, 0x08D723D0u);
    put(game, 0x08D723C8u + 4u, 1u);
    put(game, 0x08D723C8u, 0x08CDB918u);
    func_08B5D3DC(game, self, 0x08D77488u, 0x08D723C8u);

    const u32 big = 0x08D721DCu;
    put(game, big + 4u, 1u);
    put(game, big, 0x08CDB7E0u);
    zero_words(game, big, 0x8u, 0xC0u);
    put8(game, big + 0xC4u, 0u);
    func_08C5DC90(game, 0x08D723B4u, big, 1u);
    func_08B5D3DC(game, self, 0x08D77478u, 0x08D723B4u);

    put(game, 0x08D723ACu + 4u, 1u);
    put(game, 0x08D723ACu, 0x08CDB9F8u);
    func_08B5D3DC(game, self, 0x08D77470u, 0x08D723ACu);
    put(game, 0x08D723A4u + 4u, 1u);
    put(game, 0x08D723A4u, 0x08CDB9C8u);
    func_08B5D3DC(game, self, 0x08D77474u, 0x08D723A4u);
    func_08C5E298(game, 0x08D72394u, 1u);
    func_08B5D3DC(game, self, 0x08D7746Cu, 0x08D72394u);

    const struct { u32 name; u32 object; } registered[4] = {
        {0x08D77484u, 0x08D7232Cu}, {0x08D77494u, 0x08D722A4u}, {0x08D77490u, 0x08D722E8u}, {0x08D77478u, 0x08D721DCu},
    };
    u32 last = 0u;
    for (const auto &entry : registered) {
        const u32 table = word(game, self + 0xCu);
        const u32 index = func_08B5C2B0(game, entry.name);
        last = (index << 2) + table;
        put(game, last, entry.object);
    }
    return last;
}

// 0x08B5E2CC (this = a0, a1 = a value stored at this + 0): fills a registry descriptor and installs the fourteen table
// entries it points at. this + 0 is the value, +4 / +0xC are the two 14-word tables, +8 is the count 14 and +0x10 the second
// table object (0x08D726C0) whose 1 fixed word and 5 zero words are filled here. Each table object below is a
// {vtable, flag = 1, one-word payload} triple whose payload gets its own initialiser (0x08B64CD0, 0x08B647C0, 0x08B60DB8,
// 0x08B60910, 0x08B60C98, 0x08C5E298, 0x08C5DC90) and is then registered by 0x08B5D3DC(this, key, object); every object is
// re-initialised here on each call, the flag word included (a stale flag made the register step count up). v0 = the address
// of the last table slot written (0x08D72644 + 4 * the last key's index), v1 = 0x08D721DC.
GT_FUNCTION(0x08B5E2CCu, func_08B5E2CC, Word, (Game &game, u32 self, u32 a1)) {
    const Frame original_frame(game, 0x30u);
    const u32 first_table = 0x08D72644u;
    const u32 second_table = 0x08D7267Cu;
    const u32 table_object = 0x08D726C0u;
    const u32 table_text = 0x08D726B4u;
    const u32 stream = 0x08D72424u;
    const u32 flag_object = 0x08D723F0u;

    put(game, self, a1);
    put(game, self + 8u, 0xEu);
    put(game, self + 0x10u, 0u);
    put(game, self + 4u, second_table);
    put(game, self + 0x0Cu, first_table);
    for (u32 i = 0u; i != 0xEu; ++i) {
        put(game, first_table + 4u * i, 0u);
        put(game, second_table + 4u * i, 0u);
    }

    // The second table object: its vtable word, then the helper's constant moved into the byte pair and five words cleared.
    put(game, self + 0x10u, table_object);
    put(game, table_object, table_text);
    const u32 text = func_08B5C274(game);
    put8(game, table_text, u8_at(game, text));
    put8(game, table_text + 1u, u8_at(game, text + 1u));
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) put(game, table_object + offset, 0u);

    // The stream-like object at 0x08D72424 (a1 = a2 = 0, a3 = 1).
    func_08B64CD0(game, stream, 0u, 0u, 1u);
    func_08B5D3DC(game, self, 0x08D721D4u, stream);
    // A flag-only object at 0x08D723F0 (a1 = 1).
    func_08B647C0(game, flag_object, 1u);
    func_08B5D3DC(game, self, 0x08D721C8u, flag_object);

    // 0x08D7240C: vtable 0x08CDB798, one-word payload at 0x08D7232C (vtable 0x08CDBAD8, flag 1, the rest cleared to +0x64).
    const u32 word_payload = 0x08D7232Cu;
    const u32 word_object = 0x08D7240Cu;
    put(game, word_payload, 0x08CDBAD8u);
    put(game, word_object + 4u, 1u);
    put(game, word_object + 8u, word_payload);
    put(game, word_payload + 4u, 1u);
    put(game, word_payload + 8u, 0u);
    put(game, word_payload + 0x0Cu, 0u);
    put8(game, word_payload + 0x10u, 0u);
    put(game, word_payload + 0x14u, 0u);
    put(game, word_payload + 0x18u, 0u);
    put(game, word_payload + 0x1Cu, 0u);
    put(game, word_payload + 0x20u, 0u);
    put8(game, word_payload + 0x24u, 0u);
    put8(game, word_payload + 0x25u, 0u);
    put8(game, word_payload + 0x64u, 0u);
    put(game, word_object, 0x08CDB798u);
    func_08B60DB8(game, word_object);
    func_08B5D3DC(game, self, 0x08D77484u, word_object);

    // Two more {vtable, flag = 1} objects.
    const u32 plain_a = 0x08D72404u;
    put(game, plain_a + 4u, 1u);
    put(game, plain_a, 0x08CDB958u);
    func_08B5D3DC(game, self, 0x08D77480u, plain_a);
    const u32 plain_b = 0x08D723FCu;
    put(game, plain_b + 4u, 1u);
    put(game, plain_b, 0x08CDB998u);
    func_08B5D3DC(game, self, 0x08D7747Cu, plain_b);

    // 0x08D72418: {vtable 0x08CDB7C0, flag 1, the shared word 0x08B5C230()}.
    const u32 shared_object = 0x08D72418u;
    put(game, shared_object + 4u, 1u);
    put(game, shared_object, 0x08CDB7C0u);
    put(game, shared_object + 8u, func_08B5C230(game));
    func_08B5D3DC(game, self, 0x08D77468u, shared_object);

    // 0x08D723D8: vtable 0x08CDB838, one-word payload at 0x08D722A4 (vtable 0x08CDBAB8, flag 1, bytes +0x10..+0x12 and
    // +0x43 and words +8..+0x34 cleared).
    const u32 byte_payload = 0x08D722A4u;
    const u32 byte_object = 0x08D723D8u;
    put(game, byte_payload, 0x08CDBAB8u);
    put(game, byte_object + 4u, 1u);
    put(game, byte_object + 8u, byte_payload);
    put(game, byte_payload + 4u, 1u);
    put(game, byte_payload + 8u, 0u);
    put(game, byte_payload + 0x0Cu, 0u);
    put8(game, byte_payload + 0x10u, 0u);
    put8(game, byte_payload + 0x11u, 0u);
    put8(game, byte_payload + 0x12u, 0u);
    put(game, byte_payload + 0x14u, 0u);
    put(game, byte_payload + 0x18u, 0u);
    put(game, byte_payload + 0x1Cu, 0u);
    put(game, byte_payload + 0x20u, 0u);
    put(game, byte_payload + 0x24u, 0u);
    put(game, byte_payload + 0x28u, 0u);
    put(game, byte_payload + 0x2Cu, 0u);
    put(game, byte_payload + 0x30u, 0u);
    put(game, byte_payload + 0x34u, 0u);
    put8(game, byte_payload + 0x43u, 0u);
    put(game, byte_object, 0x08CDB838u);
    func_08B60910(game, byte_object);
    func_08B5D3DC(game, self, 0x08D77494u, byte_object);

    // 0x08D723E4: the same shape with 0x08CDB800 / 0x08D722E8 (vtable 0x08CDBAC8).
    const u32 second_payload = 0x08D722E8u;
    const u32 second_object = 0x08D723E4u;
    put(game, second_payload, 0x08CDBAC8u);
    put(game, second_object + 4u, 1u);
    put(game, second_object + 8u, second_payload);
    put(game, second_payload + 4u, 1u);
    put(game, second_payload + 8u, 0u);
    put(game, second_payload + 0x0Cu, 0u);
    put8(game, second_payload + 0x10u, 0u);
    put8(game, second_payload + 0x11u, 0u);
    put8(game, second_payload + 0x12u, 0u);
    put(game, second_payload + 0x14u, 0u);
    put(game, second_payload + 0x18u, 0u);
    put(game, second_payload + 0x1Cu, 0u);
    put(game, second_payload + 0x20u, 0u);
    put(game, second_payload + 0x24u, 0u);
    put(game, second_payload + 0x28u, 0u);
    put(game, second_payload + 0x2Cu, 0u);
    put(game, second_payload + 0x30u, 0u);
    put(game, second_payload + 0x34u, 0u);
    put8(game, second_payload + 0x43u, 0u);
    put(game, second_object, 0x08CDB800u);
    func_08B60C98(game, second_object);
    func_08B5D3DC(game, self, 0x08D77490u, second_object);

    // Two more {vtable, flag = 1} objects.
    const u32 plain_c = 0x08D723D0u;
    put(game, plain_c + 4u, 1u);
    put(game, plain_c, 0x08CDB900u);
    func_08B5D3DC(game, self, 0x08D7748Cu, plain_c);
    const u32 plain_d = 0x08D723C8u;
    put(game, plain_d + 4u, 1u);
    put(game, plain_d, 0x08CDB918u);
    func_08B5D3DC(game, self, 0x08D77488u, plain_d);

    // 0x08D721DC: {vtable 0x08CDB7E0, flag 1, zeros to +0xC0, a zero byte at +0xC4}, then 0x08C5DC90(0x08D723B4, it, 1).
    const u32 wide_object = 0x08D721DCu;
    const u32 wide_payload = 0x08D723B4u;
    put(game, wide_object + 4u, 1u);
    put(game, wide_object, 0x08CDB7E0u);
    for (u32 offset = 8u; offset != 0xC4u; offset += 4u) put(game, wide_object + offset, 0u);
    put8(game, wide_object + 0xC4u, 0u);
    func_08C5DC90(game, wide_payload, wide_object, 1u);
    func_08B5D3DC(game, self, 0x08D77478u, wide_payload);

    // Two more {vtable, flag = 1} objects (their vtable and flag word are written here too) and the 0x08C5E298 one.
    const u32 plain_e = 0x08D723ACu;
    put(game, plain_e + 4u, 1u);
    put(game, plain_e, 0x08CDB9F8u);
    func_08B5D3DC(game, self, 0x08D77470u, plain_e);
    const u32 plain_f = 0x08D723A4u;
    put(game, plain_f + 4u, 1u);
    put(game, plain_f, 0x08CDB9C8u);
    func_08B5D3DC(game, self, 0x08D77474u, plain_f);
    const u32 last_object = 0x08D72394u;
    func_08C5E298(game, last_object, 1u);
    func_08B5D3DC(game, self, 0x08D7746Cu, last_object);

    // The four lookups: the index of each key from 0x08B5C2B0 picks the slot in this + 0xC that receives the object.
    const u32 a = func_08B5C2B0(game, 0x08D77484u);
    put(game, word(game, self + 0x0Cu) + 4u * a, word_payload);
    const u32 b = func_08B5C2B0(game, 0x08D77494u);
    put(game, word(game, self + 0x0Cu) + 4u * b, byte_payload);
    const u32 c = func_08B5C2B0(game, 0x08D77490u);
    put(game, word(game, self + 0x0Cu) + 4u * c, second_payload);
    const u32 d = func_08B5C2B0(game, 0x08D77478u);
    const u32 slot = word(game, self + 0x0Cu) + 4u * d;
    put(game, slot, wide_object);
    return slot;
}

GT_FUNCTION(0x08B5E940u, func_08B5E940, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

GT_FUNCTION(0x08B5E948u, func_08B5E948, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

GT_FUNCTION(0x08B5E9F8u, func_08B5E9F8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDAEC8u);
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5EA48u, func_08B5EA48, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDAEC8u);
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5EA98u, func_08B5EA98, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 4u);
        const u32 rep = characters - 0xCu;
        put(game, self, 0x08CDAEC8u);
        if (rep != 0x08D77498u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, self);
    }
}

GT_FUNCTION(0x08B5EB38u, func_08B5EB38, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAD50u);
    return 0x08CDAD50u;
}

GT_FUNCTION(0x08B5EB68u, func_08B5EB68, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAD50u);
    return 0x08CDAD50u;
}

GT_FUNCTION(0x08B5EB98u, func_08B5EB98, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAD88u);
    return 0x08CDAD88u;
}

GT_FUNCTION(0x08B5EBC8u, func_08B5EBC8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAD88u);
    return 0x08CDAD88u;
}

GT_FUNCTION(0x08B5EBF8u, func_08B5EBF8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDADC8u);
    return 0x08CDADC8u;
}

GT_FUNCTION(0x08B5EC28u, func_08B5EC28, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDADC8u);
    return 0x08CDADC8u;
}

GT_FUNCTION(0x08B5EC58u, func_08B5EC58, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAE00u);
    return 0x08CDAE00u;
}

GT_FUNCTION(0x08B5EC88u, func_08B5EC88, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5E9F8(game, self, a1);
    put(game, self, 0x08CDAE00u);
    return 0x08CDAE00u;
}

GT_FUNCTION(0x08B5ECB8u, func_08B5ECB8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 4u);
        const u32 rep = characters - 0xCu;
        put(game, self, 0x08CDAEC8u);
        if (rep != 0x08D77498u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, self);
    }
}

GT_FUNCTION(0x08B5EE00u, func_08B5EE00, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDAEE0u);
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5EE50u, func_08B5EE50, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDAEE0u);
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5EEA0u, func_08B5EEA0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 4u);
        const u32 rep = characters - 0xCu;
        put(game, self, 0x08CDAEE0u);
        if (rep != 0x08D77498u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, self);
    }
}

GT_FUNCTION(0x08B5EF40u, func_08B5EF40, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDACA8u);
    return 0x08CDACA8u;
}

GT_FUNCTION(0x08B5EF70u, func_08B5EF70, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDACA8u);
    return 0x08CDACA8u;
}

GT_FUNCTION(0x08B5EFA0u, func_08B5EFA0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDACE0u);
    return 0x08CDACE0u;
}

GT_FUNCTION(0x08B5EFD0u, func_08B5EFD0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDACE0u);
    return 0x08CDACE0u;
}

GT_FUNCTION(0x08B5F000u, func_08B5F000, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDAD18u);
    return 0x08CDAD18u;
}

GT_FUNCTION(0x08B5F030u, func_08B5F030, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B5EE00(game, self, a1);
    put(game, self, 0x08CDAD18u);
    return 0x08CDAD18u;
}

// 0x08B5F060: destructor of a shared-string holder (vtable 0x08CDAEE0, string at +4): releases the string unless it is the empty one, then 0x08B640F4 on self (the empty one 0x08D77498; a count <= 0 goes to 0x08C74884).
GT_FUNCTION(0x08B5F060u, func_08B5F060, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        put(game, self, 0x08CDAEE0u);
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        if (header != 0x08D77498u) {
            const u32 count = func_08B60804(game, characters - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) func_08C74884(game, header);
        }
        return func_08B640F4(game, self);
    }
}

// func_08B5F100(node) -> the next node in order of a red-black tree (parent +4, left +8, right +12; the header's right is the leftmost):
// the leftmost node of the right subtree, else up while the node is its parent's right child (the node itself for the end).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a node that is not its parent's right child and has
// no parent (answers the node itself).
GT_FUNCTION(0x08B5F100u, func_08B5F100, Word, (Game &game, u32 node)) {
    const u32 right = word(game, node + 12u);
    if (right != 0u) {
        u32 leftmost = right;
        for (u32 left = word(game, leftmost + 8u); left != 0u; left = word(game, leftmost + 8u)) leftmost = left;
        return leftmost;
    }
    u32 parent = word(game, node + 4u);
    if (word(game, parent + 12u) != node) {
        // The node is not its parent's right child: the answer is the parent, or the node itself when it has none.
        return parent == 0u ? node : parent;
    }
    u32 child = parent;
    parent = word(game, child + 4u);
    while (word(game, parent + 12u) == child) {
        child = parent;
        parent = word(game, child + 4u);
    }
    // The header case: the climb ends on a node whose right child is the parent itself.
    return word(game, child + 12u) == parent ? child : parent;
}

GT_FUNCTION(0x08B5F16Cu, func_08B5F16C, Word, (Game &game, u32 a0)) {
    return func_08B5F100(game, a0);
}

// func_08B5F174(node) -> the node before `node` in a red-black tree (std::_Rb_tree_decrement; nodes {color, parent, left, right}, red = 0): the
// right child of the header when node is the red header, else the rightmost node of the left subtree, else the first ancestor reached from a right
// side.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the red header (the right child answers).
GT_FUNCTION(0x08B5F174u, func_08B5F174, Word, (Game &game, u32 node)) {
    if (word(game, node) == 0u && word(game, word(game, node + 4u) + 4u) == node) {
        return word(game, node + 12u);
    }
    const u32 left = word(game, node + 8u);
    if (left != 0u) {
        u32 rightmost = left;
        for (u32 next = word(game, rightmost + 12u); next != 0u; next = word(game, rightmost + 12u)) rightmost = next;
        return rightmost;
    }
    u32 parent = word(game, node + 4u);
    if (node == word(game, parent + 8u)) {
        u32 child = parent;
        for (;;) {
            parent = word(game, child + 4u);
            if (child != word(game, parent + 8u)) break;
            child = parent;
        }
    }
    return parent;
}

GT_FUNCTION(0x08B5F1F0u, func_08B5F1F0, Word, (Game &game, u32 a0)) {
    return func_08B5F174(game, a0);
}

GT_FUNCTION(0x08B5F1F8u, func_08B5F1F8, Void, (Game &game, u32 node, u32 head_slot)) {
    const u32 replacement = word(game, node + 0xCu);
    const u32 inner = word(game, replacement + 8u);
    put(game, node + 0xCu, inner);
    if (inner != 0u) put(game, inner + 4u, node);
    const u32 parent = word(game, node + 4u);
    put(game, replacement + 4u, parent);
    const u32 head = word(game, head_slot);
    if (node == head) {
        put(game, head_slot, replacement);
    } else {
        const u32 parent_child = word(game, parent + 8u);
        if (node == parent_child) put(game, parent + 8u, replacement);
        else put(game, parent + 0xCu, replacement);
    }
    put(game, node + 4u, replacement);
    put(game, replacement + 8u, node);
}

GT_FUNCTION(0x08B5F258u, func_08B5F258, Void, (Game &game, u32 node, u32 head_slot)) {
    const u32 replacement = word(game, node + 8u);
    const u32 inner = word(game, replacement + 0xCu);
    put(game, node + 8u, inner);
    if (inner != 0u) put(game, inner + 4u, node);
    const u32 parent = word(game, node + 4u);
    put(game, replacement + 4u, parent);
    const u32 head = word(game, head_slot);
    if (node == head) {
        put(game, head_slot, replacement);
    } else {
        const u32 parent_child = word(game, parent + 0xCu);
        if (node == parent_child) put(game, parent + 0xCu, replacement);
        else put(game, parent + 8u, replacement);
    }
    put(game, node + 4u, replacement);
    put(game, replacement + 0xCu, node);
}

// func_08B5F2B8(side = a0 & 0xFF, node = a1, parent = a2, header = a3): the insert-and-rebalance of a red-black tree whose header holds root / leftmost / rightmost at +4 / +8 / +0xC and whose nodes hold colour / parent / left / right at +0 / +4 / +8 / +0xC
// (colour 0 = red). The new node is linked under `parent` (right child when side == 0, else left; the header's leftmost / rightmost / root are updated), then the red-parent fix-ups run with the two rotations func_08B5F1F8 / func_08B5F258 (a0 = grandparent, a1 = &header[4]) until
// the node is the root or its parent is black. The root ends black; v0 = 1 on every path.
// Branches the routes do not take: none (all 13 branch outcomes of the coverage run were taken).
GT_FUNCTION(0x08B5F2B8u, func_08B5F2B8, Void, (Game &game, u32 a0, u32 node, u32 parent, u32 header)) {
    const Frame original_frame(game, 0x20u);
    const u32 side = a0 & 0xFFu;
    const u32 root_ref = header + 4u;
    put(game, node + 4u, parent);
    put(game, node + 8u, 0u);
    put(game, node + 0xCu, 0u);
    put(game, node, 0u);
    u32 root;  // a0
    if (side == 0u) {
        put(game, parent + 0xCu, node);
        root = word(game, header + 4u);  // the delay slot of the bne
        if (word(game, header + 0xCu) == parent) put(game, header + 0xCu, node);
    } else {
        put(game, parent + 8u, node);  // the delay slot of the beq: both paths
        if (header == parent) {
            root = node;
            put(game, parent + 0xCu, node);
            put(game, parent + 4u, node);
        } else {
            const u32 leftmost = word(game, header + 8u);
            root = word(game, header + 4u);  // the delay slot of the beq below
            if (parent == leftmost) put(game, header + 8u, node);
        }
    }
    u32 current = node;  // s2
    while (current != root) {
        u32 s0 = word(game, current + 4u);
        if (word(game, s0) != 0u) break;
        const u32 s1 = word(game, s0 + 4u);
        const bool left = (s0 == word(game, s1 + 8u));
        const u32 uncle = word(game, s1 + (left ? 0xCu : 8u));
        if (uncle != 0u && word(game, uncle) == 0u) {
            put(game, s0, 1u);
            put(game, uncle, 1u);
            put(game, s1, 0u);
            current = s1;
            continue;
        }
        const u32 first_rotation = left ? 0x08B5F1F8u : 0x08B5F258u;
        const u32 second_rotation = left ? 0x08B5F258u : 0x08B5F1F8u;
        if (current == word(game, s0 + (left ? 0xCu : 8u))) {
            call_address(game, first_rotation, {s0, root_ref});
            current = s0;
            s0 = word(game, s0 + 4u);
        }
        put(game, s0, 1u);
        put(game, s1, 0u);  // the delay slot of the rotation's jal
        call_address(game, second_rotation, {s1, root_ref});
        root = word(game, root_ref);
    }
    put(game, root, 1u);
}

// func_08B5F444(z = a0, header = a1): the erase-and-rebalance of the red-black tree whose header holds root / leftmost / rightmost at +4 / +8 / +0xC and whose nodes hold colour / parent / left / right at +0 / +4 / +8 / +0xC (red = 0, black = 1) - the library routine that unlinks node z.
// y = z when z has at most one child (x = that child), else y = the leftmost node of z's right subtree (x = y's right child). When y != z, y takes z's place (links, colour swapped with z) and y = z afterwards; when y == z, x takes its place under z's parent and the header's leftmost / rightmost are fixed (z's parent when it has no
// other child on that side, else the minimum / maximum below x). When the removed colour is black the fix-up loop runs (x is the node that is one black short, x_parent its parent): sibling red -> recolour and rotate (func_08B5F1F8 = rotate left, func_08B5F258 = rotate right, a0 = node, a1 = &header[4]);
// both nephews black -> sibling red and climb; else the far-nephew arm with at most one extra rotation; then x is painted black. v0 = the removed node (z).
// Branches the routes do not take (checked against the asm by hand): the weakest proof of the batch (84 compared cases in the batch gates, 3,000 dense cases of the race route all equal with memory changed, but the coverage run lists most arms as never taken): z with a single left child, a successor deeper than z's right child (the y_parent / x_parent arm), z being the root, the leftmost / rightmost fix-ups, and in the fix-up loop the red-sibling arm, the inner rotation and most of the mirror (right-child) arm. Each was checked against the asm by hand (the layout is libstdc++'s erase-and-rebalance).
GT_FUNCTION(0x08B5F444u, func_08B5F444, Word, (Game &game, u32 z, u32 header)) {
    u32 result = 0u;
    const Frame original_frame(game, 0x20u);
    const u32 root_ref = header + 4u;
    const u32 leftmost_ref = header + 8u;
    const u32 rightmost_ref = header + 0xCu;
    auto parent_of = [&](u32 node) { return word(game, node + 4u); };
    auto left_of = [&](u32 node) { return word(game, node + 8u); };
    auto right_of = [&](u32 node) { return word(game, node + 0xCu); };
    auto rotate_left = [&](u32 node) { (void)func_08B5F1F8(game, node, root_ref); };
    auto rotate_right = [&](u32 node) { (void)func_08B5F258(game, node, root_ref); };
    u32 y = z;
    u32 x;
    u32 x_parent;
    const u32 z_left = left_of(z);
    if (z_left == 0u) {
        x = right_of(z);
    } else if (right_of(z) == 0u) {
        x = z_left;
    } else {
        y = right_of(z);
        while (left_of(y) != 0u) y = left_of(y);
        x = right_of(y);
    }
    if (y != z) {
        const u32 z_right = right_of(z);
        put(game, z_left + 4u, y);
        put(game, y + 8u, z_left);
        if (y != z_right) {
            x_parent = parent_of(y);
            if (x != 0u) put(game, x + 4u, x_parent);
            const u32 y_parent = parent_of(y);
            put(game, y + 0xCu, z_right);
            const u32 z_right_again = right_of(z);
            put(game, y_parent + 8u, x);
            put(game, z_right_again + 4u, y);
        } else {
            x_parent = y;
        }
        const u32 z_parent = parent_of(z);
        if (word(game, root_ref) == z) {
            put(game, root_ref, y);
        } else if (left_of(z_parent) == z) {
            put(game, z_parent + 8u, y);
        } else {
            put(game, z_parent + 0xCu, y);
        }
        const u32 y_colour = word(game, y);
        const u32 z_colour = word(game, z);
        put(game, y + 4u, z_parent);
        put(game, y, z_colour);
        put(game, z, y_colour);
        y = z;
    } else {
        x_parent = parent_of(y);
        if (x != 0u) put(game, x + 4u, x_parent);
        if (word(game, root_ref) == z) {
            put(game, root_ref, x);
        } else {
            const u32 z_parent = parent_of(z);
            if (left_of(z_parent) == z) put(game, z_parent + 8u, x); else put(game, z_parent + 0xCu, x);
        }
        if (word(game, leftmost_ref) == z) {
            if (right_of(z) == 0u) {
                put(game, leftmost_ref, parent_of(z));
            } else {
                u32 node = x;
                while (left_of(node) != 0u) node = left_of(node);
                put(game, leftmost_ref, node);
            }
        }
        if (word(game, rightmost_ref) == z) {
            if (left_of(z) == 0u) {
                put(game, rightmost_ref, parent_of(z));
            } else {
                u32 node = x;
                while (right_of(node) != 0u) node = right_of(node);
                put(game, rightmost_ref, node);
            }
        }
    }
    result = y;
    if (word(game, y) == 0u) return result;  // the removed node was red
    for (;;) {
        if (word(game, root_ref) == x) break;
        if (x != 0u && word(game, x) != 1u) break;
        if (x == left_of(x_parent)) {
            u32 w = right_of(x_parent);
            if (word(game, w) == 0u) {
                put(game, w, 1u);
                put(game, x_parent, 0u);
                rotate_left(x_parent);
                w = right_of(x_parent);
            }
            const u32 wl = left_of(w);
            const u32 wr = right_of(w);
            if ((wl == 0u || word(game, wl) == 1u) && (wr == 0u || word(game, wr) == 1u)) {
                put(game, w, 0u);
                x = x_parent;
                x_parent = parent_of(x_parent);
                continue;
            }
            if (wr == 0u || word(game, wr) == 1u) {
                put(game, wl, 1u);
                put(game, w, 0u);
                rotate_right(w);
                w = right_of(x_parent);
            }
            const u32 colour = word(game, x_parent);
            const u32 far_nephew = right_of(w);
            put(game, w, colour);
            put(game, x_parent, 1u);
            if (far_nephew != 0u) put(game, far_nephew, 1u);
            rotate_left(x_parent);
            break;
        }
        u32 w = left_of(x_parent);
        if (word(game, w) == 0u) {
            put(game, w, 1u);
            put(game, x_parent, 0u);
            rotate_right(x_parent);
            w = left_of(x_parent);
        }
        const u32 wr = right_of(w);
        const u32 wl = left_of(w);
        if ((wr == 0u || word(game, wr) == 1u) && (wl == 0u || word(game, wl) == 1u)) {
            put(game, w, 0u);
            x = x_parent;
            x_parent = parent_of(x_parent);
            continue;
        }
        if (wl == 0u || word(game, wl) == 1u) {
            put(game, wr, 1u);
            put(game, w, 0u);
            rotate_left(w);
            w = left_of(x_parent);
        }
        const u32 colour = word(game, x_parent);
        const u32 far_nephew = left_of(w);
        put(game, w, colour);
        put(game, x_parent, 1u);
        if (far_nephew != 0u) put(game, far_nephew, 1u);
        rotate_right(x_parent);
        break;
    }
    if (x != 0u) put(game, x, 1u);
    return y;
}

// Counts the list nodes up to the given one whose first word is 1.
GT_FUNCTION(0x08B5F7BCu, func_08B5F7BC, Word, (Game &game, u32 node, u32 last)) {
    u32 count = 0u;
    if (node != 0u) {
        for (;;) {
            if (word(game, node) == 1u) ++count;
            if (node == last) break;
            node = word(game, node + 0x4u);
        }
    }
    return count;
}

// 0x08B5F7EC (a0 = stream, a1 = string, a2 = delimiter): the C++ library's getline(stream, string, delimiter). The
// sentry (0x08C55FDC) not ok sets flag 4 and answers the stream, otherwise the string is cleared (0x08C74B68) and the
// streambuf window at +8 / +0xC is scanned in chunks of min(0x3FFFFFFC - consumed, available, signed): 0x08B79998
// finds the delimiter and 0x08C75AF8 appends the run before it. A chunk under two bytes appends the current character
// itself (size at data - 0xC, capacity at data - 8, flag at data - 4, 0x08C75840 grows, the terminator comes from
// 0x08CDBE28) and reads the next one. The end marker (-1) ends the line with flag 2, the delimiter consumes one byte and
// ends it, more than 0x3FFFFFFB consumed ends it with flag 4, and a line with nothing consumed ORs 4 in. Slot 0x28 fills
// and peeks, 0x24 reads and advances. v0 = the stream on every exit.
GT_FUNCTION(0x08B5F7ECu, func_08B5F7EC, Word, (Game &game, u32 stream, u32 out, u32 a2)) {
    const u32 delimiter = static_cast<u32>(static_cast<s32>(static_cast<s8>(a2)));  // seb s7, a2
    const u32 delimiter_byte = delimiter & 0xFFu;                                                    // andi s6, s7, 0xFF
    Frame frame(game, 0x50u);
    func_08C55FDC(game, frame.at(0u), stream, 1u);
    if (u8_at(game, frame.at(0u)) == 0u) {
        const u32 base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, base, word(game, base + 0x14u) | 4u);
        return stream;
    }
    func_08C74B68(game, out, 0u, word(game, word(game, out) - 0xCu), 0u);
    const u32 buffer = word(game, stream + word(game, word(game, stream) - 0xCu) + 0x78u);
    const u32 terminator = u8_at(game, 0x08CDBE28u);
    const auto read_advance = [&]() { return call_pointer(game, word(game, word(game, buffer) + 0x24u), {buffer}).v0; };
    const auto fill_peek = [&]() { return call_pointer(game, word(game, word(game, buffer) + 0x28u), {buffer}).v0; };
    const auto window_empty = [&]() { return word(game, buffer + 8u) >= word(game, buffer + 0xCu); };
    u32 current = window_empty() ? read_advance() : u8_at(game, word(game, buffer + 8u));
    u32 consumed = 0u;  // s5
    u32 finish = 0u;    // v1 at the shared exit 08B5F9A0
    // The delimiter: one byte consumed and counted, the window advanced or refilled through slot 0x28.
    const auto take_delimiter = [&]() {
        ++consumed;
        if (window_empty()) {
            fill_peek();
        } else {
            put(game, buffer + 8u, word(game, buffer + 8u) + 1u);
        }
    };
    for (;;) {
        if (current == 0xFFFFFFFFu) {
            finish = 2u;
            break;
        }
        if (delimiter_byte == current) {
            take_delimiter();
            finish = 0u;
            break;
        }
        const u32 start = word(game, buffer + 8u);
        const u32 available = word(game, buffer + 0xCu) - start;
        const u32 budget = 0x3FFFFFFCu - consumed;
        const u32 chunk = static_cast<s32>(budget) < static_cast<s32>(available) ? budget : available;
        if (static_cast<s32>(chunk) < 2) {
            // Fewer than two bytes left in the window: append the current character, then pull the next one.
            const u32 data = word(game, out);
            const u32 size = word(game, data - 0xCu);
            const u32 capacity = word(game, data - 8u);
            const u32 grown = size + 1u;
            if (capacity < grown || static_cast<s32>(word(game, data - 4u)) > 0)
                func_08C75840(game, out, grown);
            const u32 base = word(game, out);
            put8(game, base + word(game, base - 0xCu), static_cast<u8>(current));
            put(game, base - 4u, 0u);
            put(game, base - 0xCu, grown);
            put8(game, base + grown, static_cast<u8>(terminator));
            ++consumed;
            if (start < word(game, buffer + 0xCu)) {
                const u32 byte = u8_at(game, start);
                put(game, buffer + 8u, start + 1u);
                if (byte + 1u == 0u) {
                    current = 0xFFFFFFFFu;
                } else {
                    current = window_empty() ? read_advance() : u8_at(game, word(game, buffer + 8u));
                }
            } else {
                const u32 peeked = fill_peek();
                if (peeked == 0xFFFFFFFFu) {
                    current = 0xFFFFFFFFu;
                } else {
                    current = window_empty() ? read_advance() : u8_at(game, word(game, buffer + 8u));
                }
            }
        } else {
            // 0x08B79998 takes the sign-extended character and 0x08C75AF8 appends the run before the delimiter.
            const u32 found = func_08B79998(game, start, delimiter, chunk);
            const u32 taken = found != 0u ? found - start : chunk;
            func_08C75AF8(game, out, start, taken);
            consumed += taken;
            const u32 at = word(game, buffer + 8u) + taken;
            put(game, buffer + 8u, at);
            current = at < word(game, buffer + 0xCu) ? u8_at(game, at) : read_advance();
        }
        if (0x3FFFFFFBu < consumed) {  // out of budget: the end marker, the delimiter or a line too long
            if (current == 0xFFFFFFFFu) {
                finish = 2u;
                break;
            }
            if (delimiter_byte == current) {
                take_delimiter();
                finish = 0u;
                break;
            }
            finish = 4u;
            break;
        }
    }
    if (consumed == 0u) finish |= 4u;
    if (finish != 0u) {
        const u32 base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, base, word(game, base + 0x14u) | finish);
    }
    return stream;
}

} // namespace gt::game
