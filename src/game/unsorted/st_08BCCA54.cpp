// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54 {

using namespace gt::game::structured;

namespace {

// For every halfword code in [a1, a2) that 0x089063A8 accepts, looks it up, reads its float from the table of the record
// at a3 and hands both to `apply`; then copies the five-word record to a0, which is returned.
static void apply_codes_145(Runtime &rt, AllegrexContext &ctx, u32 apply) {
    const u32 destination = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 owner = word(rt, record);
    const u32 field_10 = word(rt, record + 0x10u);
    const u32 table = word(rt, record + 0xCu);
    const u32 field_4 = word(rt, record + 4u);
    const u32 filter = word(rt, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(rt, cursor);
        const u32 accepted = call(rt, ctx, 0x089063A8u, {table, filter, code});
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(rt, frame.at(0u), code);
        const u32 found = call(rt, ctx, 0x08BD32A8u, {field_4, frame.at(0u)});
        const u32 entry = word(rt, table + 0x30u) + code * 48u + 4u;
        const float value = call_float(rt, ctx, 0x08906304u, {field_10, entry});
        call(rt, ctx, apply, {owner, found}, {value});
    }
    put(rt, destination + 0x10u, field_10);
    put(rt, destination + 4u, field_4);
    put(rt, destination + 8u, filter);
    put(rt, destination, owner);
    put(rt, destination + 0xCu, table);
    give(ctx, destination);
}

} // namespace

} // namespace st_08BCCA54
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54;

// Destructor shared by two bound-callback objects: sets `vtable`, calls the member function at +0xC (virtual when bit 0 of
// +0x10 is set) on the target at +8 adjusted by +0x10 >> 1, then leaves the base vtable.
static u32 destroy_bound_145(Game &game, u32 object, u32 vtable) {
    Frame frame(game, 0x10u);
    const u32 flags = word(game, object + 0x10u);
    put(game, object, vtable);
    const s32 adjust = signed_of(flags) >> 1;
    const u32 target = word(game, object + 8u) + static_cast<u32>(adjust);
    u32 function;
    if ((flags & 1u) != 0u) {
        function = word(game, word(game, target) + word(game, object + 0xCu));
    } else {
        function = word(game, object + 0xCu);
    }
    call_pointer(game, function, {target, static_cast<u32>(adjust)});
    put(game, object, 0x08CC52E0u);
    return 0x08CC52E0u;
}

// Update of the object at a0: handles the pending flag at +0x538, then sets every not yet set flag byte of the nodes in
// the list at +0x540 from 0x08BBD828.
GT_FUNCTION(0x08BCF61Cu, func_08BCF61C, Word, (Game &game, u32 self)) {
    u32 returned = 0u;
    Frame frame(game, 0x30u);
    const u32 pending = word(game, self + 0x538u);
    if (pending != 0u) {
        const u32 part = self + 0x78u;
        put(game, frame.at(0u), pending);
        func_08900148(game, part);
        func_08BCF5D8(game, frame.at(0u), part);
        func_08900350(game, part);
    }
    func_0890633C(game);
    returned = func_08906378(game, self + 0x34u);

    const u32 head = self + 0x540u;
    for (u32 node = word(game, head); node != head; node = word(game, node)) {
        const u32 done = u8_at(game, node + 0xCu);
        returned = done;
        if (done != 0u) continue;
        const u32 object = word(game, node + 8u);
        const u32 answer = call_virtual(game, object, 8u, {object}).v0;
        const u32 result = func_08BBD828(game, self, answer, word(game, node + 8u)); returned = result;
        put8(game, node + 0xCu, result);
    }
    return returned;
}

// Destructor of a bound-callback object (vtable 0x08CC53F8) at a0: runs its member function once.
GT_FUNCTION(0x08BCF86Cu, func_08BCF86C, Word, (Game &game, u32 object)) {
    return destroy_bound_145(game, object, 0x08CC53F8u);
}

// Fires the callback of the object at a0 while holding a reference, and returns the word it left at +0x1C.
GT_FUNCTION(0x08BD3DE4u, func_08BD3DE4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x2Cu);
    retain_block(game, block);
    const u32 selector = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 target = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 function;
    if ((selector & 1u) != 0u) {
        function = word(game, word(game, target) + word(game, self + 0x30u));
    } else {
        function = word(game, self + 0x30u);
    }
    call_pointer(game, function, {target, selector, base});
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, block);
    return result;
}

// When bit 0 of a0+0x26 is set, starts the list at a0+0xC, stores the signed byte a0+0x25 at a2+0x7334 and, if the list
// accepts it, passes its two handles to 0x08BD3088.
GT_FUNCTION(0x08BD4654u, func_08BD4654, Word, (Game &game, u32 self, u32 a1, u32 out)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const u32 list = self + 0xCu;
    const u32 enabled = u16_at(game, self + 0x26u) & 1u;
    if (enabled == 0u) return enabled;
    func_08909B00(game, list, a1);
    const u32 selected = static_cast<u32>(s8_at(game, self + 0x25u));
    put(game, out + 0x7334u, selected);
    const u32 flags = word(game, self + 0x24u);
    const u32 owner = word(game, self + 4u);
    if ((result = func_089099A0(game, list)) == 0u) return result;
    const u32 first = func_08909A28(game, list);
    const u32 second = func_08909A38(game, list);
    put(game, frame.at(0u), out);
    put(game, frame.at(4u), owner);
    put8(game, frame.at(8u), bit_field(flags, 17u, 1u));
    func_08BD3088(game, frame.at(0x20u), first, second, frame.at(0u));
    return u8_at(game, frame.at(0x28u));
}

// Runs 0x08BD5B24(a0, a1, a2), then 0x08908F00 on each of the a2 64-byte entries of the table at *a1 (if any) with a0.
GT_FUNCTION(0x08BD5C88u, func_08BD5C88, Void, (Game &game, u32 value, u32 table, u32 count)) {
    Frame frame(game, 0x20u);
    func_08BD5B24(game, value, table);
    const u32 entries = word(game, table);
    if (entries == 0u) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 current = word(game, table);
        func_08908F00(game, current + index * 64u, value);
    }
}

// Looks up the node for key a1 in the object at *a0; either queues the callback {a2[0], a2[1]} on receiver a3 in the node
// (when its byte +0x14 is set) or calls it at once. Returns 1 if it did either, else 0.
GT_FUNCTION(0x08BD5F20u, func_08BD5F20, Void, (Game &game, u32 slot, u32 key, u32 callback, u32 receiver)) {
    Frame frame(game, 0x20u);
    const u32 head = word(game, slot);
    const u32 function_field = word(game, callback);
    const u32 selector = word(game, callback + 4u);
    if (head != 0u) {
        func_08B34888(game, head + 0x6Cu);
        const u32 node = func_08BD5D54(game, word(game, slot), key);
        const u32 sentinel = word(game, slot) + 0x98u;
        if (sentinel != node) {
            if (u8_at(game, node + 0x14u) != 0u) {
                const u32 entry = static_cast<u32>(func_08B62344(game, 0x14u));
                const u32 list = node + 0x18u;
                put(game, entry, 0x08CC55F8u);
                put(game, entry + 8u, receiver);
                put(game, entry + 0x10u, selector);
                put(game, entry + 0xCu, function_field);
                put(game, entry + 4u, 0u);
                const u32 tail = word(game, list + 4u);
                put(game, list + 4u, entry);
                if (tail != 0u) {
                    put(game, tail + 4u, entry);
                } else {
                    put(game, node + 0x18u, entry);
                }
                put(game, entry + 4u, 0u);
                put(game, list + 8u, word(game, list + 8u) + 1u);
            } else {
                const u32 target = receiver + static_cast<u32>(signed_of(selector) >> 1);
                u32 function = function_field;
                if ((selector & 1u) != 0u) function = word(game, word(game, target) + function_field);
                call_pointer(game, function, {target});
            }
        }
        func_08BBCFA0(game, slot);
    }
}

// Destructor of a bound-callback object (vtable 0x08CC55F8) at a0: runs its member function once.
GT_FUNCTION(0x08BD6054u, func_08BD6054, Word, (Game &game, u32 object)) {
    return destroy_bound_145(game, object, 0x08CC55F8u);
}

} // namespace gt::game
