// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54 {

using namespace gt::game::structured;

namespace {

// Destructor shared by two bound-callback objects: sets `vtable`, calls the member function at +0xC (virtual when bit 0 of
// +0x10 is set) on the target at +8 adjusted by +0x10 >> 1, then leaves the base vtable.
static void destroy_bound_145(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, object + 0x10u);
    put(rt, object, vtable);
    const s32 adjust = signed_of(flags) >> 1;
    const u32 target = word(rt, object + 8u) + static_cast<u32>(adjust);
    u32 function;
    if ((flags & 1u) != 0u) {
        function = word(rt, word(rt, target) + word(rt, object + 0xCu));
    } else {
        function = word(rt, object + 0xCu);
    }
    call_pointer(rt, ctx, function, {target, static_cast<u32>(adjust)});
    put(rt, object, 0x08CC52E0u);
    give(ctx, 0x08CC52E0u);
}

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

// Constructor: allocates a 0x4B0-byte object, initialises all its members with their defaults and stores it in the holder
// at a0 (object at +0, zero at +4, flag byte at +8). Returns the holder.
void func_08BCCA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x4B0u});
    call(rt, ctx, 0x08BA0210u, {object});
    call(rt, ctx, 0x08BA0140u, {object});
    call(rt, ctx, 0x08BA1C34u, {object});
    call(rt, ctx, 0x08BA2360u, {object + 4u});
    put_float(rt, object + 4u, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {object + 8u});
    put_float(rt, object + 8u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {object + 0xCu});
    put_float(rt, object + 0xCu, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {object + 0x10u});
    put_float(rt, object + 0x10u, 1.0f);
    call(rt, ctx, 0x08BA2004u, {object + 0x14u});
    put(rt, object + 0x14u, 0u);
    call(rt, ctx, 0x08BA1F14u, {object + 0x18u});
    put_float(rt, object + 0x18u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {object + 0x1Cu});
    put(rt, object + 0x1Cu, 0u);
    call(rt, ctx, 0x08BA1BA8u, {object + 4u});
    call(rt, ctx, 0x08BA1704u, {object + 0x20u});
    call(rt, ctx, 0x08BA1678u, {object + 0x30u});
    put_float(rt, object + 0x30u, 100.0f);
    call(rt, ctx, 0x08BA1588u, {object + 0x34u});
    put_float(rt, object + 0x34u, 1000.0f);
    call(rt, ctx, 0x08BA1498u, {object + 0x38u});
    put(rt, object + 0x38u, 0u);
    call(rt, ctx, 0x08BA1AB8u, {object + 0x20u});

    call(rt, ctx, 0x08BA3718u, {object + 0x3Cu});
    call(rt, ctx, 0x08B9FE44u, {object + 0x3DCu});
    call(rt, ctx, 0x08BA1964u, {object + 0x3DCu});
    call(rt, ctx, 0x08BC624Cu, {object + 0x3ECu});
    put_float(rt, object + 0x3ECu, 1.0f);
    put_float(rt, object + 0x3F0u, 1.0f);
    put_float(rt, object + 0x3F4u, 1.0f);
    put_float(rt, object + 0x3F8u, 0.5f);
    call(rt, ctx, 0x08BCC9C8u, {object + 0x3ECu});

    call(rt, ctx, 0x08BCBD68u, {object + 0x3FCu});
    call(rt, ctx, 0x08BCBCDCu, {object + 0x400u});
    call(rt, ctx, 0x08BCBBECu, {object + 0x404u});
    call(rt, ctx, 0x08BCBAFCu, {object + 0x408u});
    call(rt, ctx, 0x08BCBA0Cu, {object + 0x40Cu});
    call(rt, ctx, 0x08BCB91Cu, {object + 0x410u});
    call(rt, ctx, 0x08BCB82Cu, {object + 0x414u});
    call(rt, ctx, 0x08BCB73Cu, {object + 0x418u});
    call(rt, ctx, 0x08BCB64Cu, {object + 0x41Cu});
    call(rt, ctx, 0x08BCB55Cu, {object + 0x420u});
    put_float(rt, object + 0x420u, 0.1f);
    put_float(rt, object + 0x408u, 0.1f);
    put_float(rt, object + 0x410u, 0.1f);
    put_float(rt, object + 0x418u, 0.1f);
    put_float(rt, object + 0x41Cu, 0.5f);
    put_float(rt, object + 0x3FCu, 1.0f);
    put_float(rt, object + 0x400u, 0.5f);
    put_float(rt, object + 0x404u, 0.5f);
    put_float(rt, object + 0x40Cu, 0.5f);
    put_float(rt, object + 0x414u, 0.5f);
    call(rt, ctx, 0x08BCC93Cu, {object + 0x3FCu});

    call(rt, ctx, 0x08BC5B70u, {object + 0x424u});
    call(rt, ctx, 0x08BC5C54u, {object + 0x434u});
    put(rt, object + 0x424u, 0u);
    put_float(rt, object + 0x430u, 1.0f);
    put(rt, object + 0x428u, 0u);
    put(rt, object + 0x42Cu, 0u);
    put_float(rt, object + 0x434u, 1.0f);
    call(rt, ctx, 0x08BCC84Cu, {object + 0x424u});

    call(rt, ctx, 0x08BBA094u, {object + 0x438u});
    call(rt, ctx, 0x08BCC75Cu, {object + 0x438u});
    call(rt, ctx, 0x08BBA094u, {object + 0x448u});
    call(rt, ctx, 0x08BCC66Cu, {object + 0x448u});
    call(rt, ctx, 0x08BBA094u, {object + 0x458u});
    call(rt, ctx, 0x08BCC57Cu, {object + 0x458u});
    call(rt, ctx, 0x08BBA094u, {object + 0x468u});
    call(rt, ctx, 0x08BCC48Cu, {object + 0x468u});
    call(rt, ctx, 0x08BBA094u, {object + 0x478u});
    call(rt, ctx, 0x08BCC39Cu, {object + 0x478u});
    call(rt, ctx, 0x08BBA094u, {object + 0x488u});
    call(rt, ctx, 0x08BCC2ACu, {object + 0x488u});
    call(rt, ctx, 0x08BBA1DCu, {object + 0x498u});
    call(rt, ctx, 0x08BCC1BCu, {object + 0x498u});

    call(rt, ctx, 0x08BC52E0u, {object + 0x49Cu});
    put_float(rt, object + 0x49Cu, 100.0f);
    call(rt, ctx, 0x08BC53B0u, {object + 0x4A0u});
    put_float(rt, object + 0x4A0u, 1000.0f);
    call(rt, ctx, 0x08BC5480u, {object + 0x4A4u});
    put(rt, object + 0x4A4u, 0u);
    call(rt, ctx, 0x08BC5550u, {object + 0x4A8u});
    put8(rt, object + 0x4A8u, 0u);
    call(rt, ctx, 0x08BCC0CCu, {object + 0x49Cu});
    put(rt, object + 0x4ACu, 0u);

    put(rt, holder, 0u);
    put(rt, holder + 4u, 0u);
    put8(rt, holder + 8u, 0u);
    call(rt, ctx, 0x08BBD0E4u, {holder, object, 0u});
    put8(rt, holder + 8u, 1u);
    give(ctx, holder);
}

// Update of the object at a0: handles the pending flag at +0x538, then sets every not yet set flag byte of the nodes in
// the list at +0x540 from 0x08BBD828.
void func_08BCF61C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 pending = word(rt, self + 0x538u);
    give(ctx, pending);
    if (pending != 0u) {
        const u32 part = self + 0x78u;
        put(rt, frame.at(0u), pending);
        call(rt, ctx, 0x08900148u, {part});
        call(rt, ctx, 0x08BCF5D8u, {frame.at(0u), part});
        call(rt, ctx, 0x08900350u, {part});
    }
    call(rt, ctx, 0x0890633Cu, {self + 0x34u, self + 0x6Cu});
    call(rt, ctx, 0x08906378u, {self + 0x34u, self + 0x6Cu});

    const u32 head = self + 0x540u;
    for (u32 node = word(rt, head); node != head; node = word(rt, node)) {
        const u32 done = u8_at(rt, node + 0xCu);
        give(ctx, done);
        if (done != 0u) continue;
        const u32 object = word(rt, node + 8u);
        const u32 answer = call_virtual(rt, ctx, object, 8u, {object});
        const u32 result = call(rt, ctx, 0x08BBD828u, {self, answer, word(rt, node + 8u)});
        put8(rt, node + 0xCu, result);
    }
}

// Destructor of a bound-callback object (vtable 0x08CC53F8) at a0: runs its member function once.
void func_08BCF86C(Runtime &rt, AllegrexContext &ctx) {
    destroy_bound_145(rt, ctx, 0x08CC53F8u);
}

// Fires the callback of the object at a0 while holding a reference; unless its flags (or a1's +0xA8 state) say to keep it,
// releases the object at +8.
void func_08BCFFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 selector = word(rt, self + 0x34u);
    put8(rt, self + 0xCu, 1u);
    put8(rt, self + 0xEu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 target = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 function;
    if ((selector & 1u) != 0u) {
        function = word(rt, word(rt, target) + word(rt, self + 0x30u));
    } else {
        function = word(rt, self + 0x30u);
    }
    call_pointer(rt, ctx, function, {target, selector, base});

    u32 keep;
    if (word(rt, state + 0xA8u) != 0u) {
        keep = u8_at(rt, self + 0xEu);
    } else {
        keep = u8_at(rt, self + 0xDu);
        if (keep == 0u) keep = u8_at(rt, self + 0xEu);
    }
    if (keep == 0u) {
        const u32 object = word(rt, self + 8u);
        call_virtual(rt, ctx, object, 0xCu, {object, 0u});
        call(rt, ctx, 0x08AC05F4u, {self});
        put(rt, self + 8u, 0u);
    }
    release_block(rt, ctx, block);
}

// Applies 0x08AF2978 to each accepted code in [a1, a2) using the record at a3, then copies the record to a0 and returns a0.
void func_08BD32F8(Runtime &rt, AllegrexContext &ctx) {
    apply_codes_145(rt, ctx, 0x08AF2978u);
}

// Applies 0x08AF10C4 to each accepted code in [a1, a2) using the record at a3, then copies the record to a0 and returns a0.
void func_08BD344C(Runtime &rt, AllegrexContext &ctx) {
    apply_codes_145(rt, ctx, 0x08AF10C4u);
}

// Fires the callback of the object at a0 while holding a reference, and returns the word it left at +0x1C.
void func_08BD3DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 0x2Cu);
    retain_block(rt, ctx, block);
    const u32 selector = word(rt, self + 0x34u);
    put8(rt, self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 base = word(rt, self + 0x28u);
    const u32 target = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 function;
    if ((selector & 1u) != 0u) {
        function = word(rt, word(rt, target) + word(rt, self + 0x30u));
    } else {
        function = word(rt, self + 0x30u);
    }
    call_pointer(rt, ctx, function, {target, selector, base});
    const u32 result = word(rt, self + 0x1Cu);
    release_block(rt, ctx, block);
    give(ctx, result);
}

// When bit 0 of a0+0x26 is set, starts the list at a0+0xC, stores the signed byte a0+0x25 at a2+0x7334 and, if the list
// accepts it, passes its two handles to 0x08BD3088.
void func_08BD4654(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 list = self + 0xCu;
    const u32 enabled = u16_at(rt, self + 0x26u) & 1u;
    give(ctx, enabled);
    if (enabled == 0u) return;
    call(rt, ctx, 0x08909B00u, {list});
    const u32 selected = static_cast<u32>(s8_at(rt, self + 0x25u));
    give(ctx, selected);
    put(rt, out + 0x7334u, selected);
    const u32 flags = word(rt, self + 0x24u);
    const u32 owner = word(rt, self + 4u);
    if (call(rt, ctx, 0x089099A0u, {list}) == 0u) return;
    const u32 first = call(rt, ctx, 0x08909A28u, {list});
    const u32 second = call(rt, ctx, 0x08909A38u, {list});
    put(rt, frame.at(0u), out);
    put(rt, frame.at(4u), owner);
    put8(rt, frame.at(8u), bit_field(flags, 17u, 1u));
    call(rt, ctx, 0x08BD3088u, {frame.at(0x20u), first, second, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(0x28u)));
}

// Runs 0x08BD5B24(a0, a1, a2), then 0x08908F00 on each of the a2 64-byte entries of the table at *a1 (if any) with a0.
void func_08BD5C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08BD5B24u, {value, table, count});
    const u32 entries = word(rt, table);
    give(ctx, entries);
    if (entries == 0u) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 current = word(rt, table);
        give(ctx, current);
        call(rt, ctx, 0x08908F00u, {current + index * 64u, value});
    }
}

// Looks up the node for key a1 in the object at *a0; either queues the callback {a2[0], a2[1]} on receiver a3 in the node
// (when its byte +0x14 is set) or calls it at once. Returns 1 if it did either, else 0.
void func_08BD5F20(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 callback = argument(ctx, 2);
    const u32 receiver = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 handled = 0u;
    const u32 head = word(rt, slot);
    const u32 function_field = word(rt, callback);
    const u32 selector = word(rt, callback + 4u);
    if (head != 0u) {
        call(rt, ctx, 0x08B34888u, {head + 0x6Cu});
        const u32 node = call(rt, ctx, 0x08BD5D54u, {word(rt, slot), key});
        const u32 sentinel = word(rt, slot) + 0x98u;
        if (sentinel != node) {
            if (u8_at(rt, node + 0x14u) != 0u) {
                const u32 entry = call(rt, ctx, 0x08B62344u, {0x14u});
                const u32 list = node + 0x18u;
                put(rt, entry, 0x08CC55F8u);
                put(rt, entry + 8u, receiver);
                put(rt, entry + 0x10u, selector);
                put(rt, entry + 0xCu, function_field);
                put(rt, entry + 4u, 0u);
                const u32 tail = word(rt, list + 4u);
                put(rt, list + 4u, entry);
                if (tail != 0u) {
                    put(rt, tail + 4u, entry);
                } else {
                    put(rt, node + 0x18u, entry);
                }
                put(rt, entry + 4u, 0u);
                handled = 1u;
                put(rt, list + 8u, word(rt, list + 8u) + 1u);
            } else {
                const u32 target = receiver + static_cast<u32>(signed_of(selector) >> 1);
                u32 function = function_field;
                if ((selector & 1u) != 0u) function = word(rt, word(rt, target) + function_field);
                handled = 1u;
                call_pointer(rt, ctx, function, {target});
            }
        }
        call(rt, ctx, 0x08BBCFA0u, {slot});
    }
    give(ctx, handled);
}

// Destructor of a bound-callback object (vtable 0x08CC55F8) at a0: runs its member function once.
void func_08BD6054(Runtime &rt, AllegrexContext &ctx) {
    destroy_bound_145(rt, ctx, 0x08CC55F8u);
}

} // namespace st_08BCCA54
} // namespace gt::game

GT_DECOMP(0x08BCCA54u, gt::game::st_08BCCA54::func_08BCCA54, gt::ReturnKind::Word);
GT_DECOMP(0x08BCF61Cu, gt::game::st_08BCCA54::func_08BCF61C, gt::ReturnKind::Word);
GT_DECOMP(0x08BCF86Cu, gt::game::st_08BCCA54::func_08BCF86C, gt::ReturnKind::Word);
GT_DECOMP(0x08BCFFF8u, gt::game::st_08BCCA54::func_08BCFFF8, gt::ReturnKind::Void);
GT_DECOMP(0x08BD32F8u, gt::game::st_08BCCA54::func_08BD32F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD344Cu, gt::game::st_08BCCA54::func_08BD344C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD3DE4u, gt::game::st_08BCCA54::func_08BD3DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD4654u, gt::game::st_08BCCA54::func_08BD4654, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5C88u, gt::game::st_08BCCA54::func_08BD5C88, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5F20u, gt::game::st_08BCCA54::func_08BD5F20, gt::ReturnKind::Word);
GT_DECOMP(0x08BD6054u, gt::game::st_08BCCA54::func_08BD6054, gt::ReturnKind::Word);
