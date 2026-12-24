// Structured rewrites of functions from 08A4E084 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E084 {

using namespace gt::game::structured;

// With a positive count: walks the entries from `first` through 0x08A4DF6C, putting each next entry into object->+0x20's
// +0x70, summing the sizes, making a 6-byte reference with 0x08A4F5C0 and handing it to 0x08A4F3CC (nonzero returns -1
// at once); clears the +0x70 at the end. Returns the size sum, or -1 on failure.
void func_08A4E084(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x50u);
    if (count <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 cursor = frame.at(0u);
    put(rt, cursor, first);
    u32 current = call(rt, ctx, 0x08A4DF6Cu, {cursor, cursor + 4u});
    u32 total = word(rt, cursor + 4u);
    while (current != 0u) {
        const u32 next = call(rt, ctx, 0x08A4DF6Cu, {cursor, cursor + 8u});
        const u32 target = word(rt, self + 0x20u);
        const u32 size = word(rt, cursor + 8u);
        put(rt, target + 0x70u, next);
        total += size;
        const u32 owner = word(rt, self + 0x20u);
        const u64 made = call_wide(rt, ctx, 0x08A4F5C0u, {current});
        const u32 low = static_cast<u32>(made);
        put16(rt, cursor + 0x24u, static_cast<u32>(made >> 32));
        const u32 flag = u8_at(rt, self + 0x24u);
        const u32 high = u16_at(rt, cursor + 0x24u);
        put(rt, cursor + 0xCu, low);
        put16(rt, cursor + 0x10u, high);
        put(rt, cursor + 0x20u, low);
        const u32 stop = call(rt, ctx, 0x08A4F3CCu, {owner, cursor + 0xCu, flag, low});
        if (stop != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        put(rt, cursor + 4u, word(rt, cursor + 8u));
        current = next;
    }
    put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
    give(ctx, total);
}

// Registers a handler (a1) with 0x08B0C5C0(a1, 0, a2, 0) and answers 0; a null a1 is ignored and answers 0x80460008.
void func_08A50250(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x80460008u);
    if (handler == 0u) return;
    call(rt, ctx, 0x08B0C5C0u, {handler, 0u, extra, 0u});
    give(ctx, 0u);
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
void func_08A50288(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (u16_at(rt, reference + 4u) == 0u) {
        u32 target = word(rt, object + 0x10u);
        give(ctx, target);
        if (target == 0u) target = word(rt, object + 8u);
        call(rt, ctx, 0x08A4F73Cu, {target, reference});
        return;
    }
    const u32 child = word(rt, object + 0xCu);
    give(ctx, child);
    if (child != 0u) {
        call(rt, ctx, 0x08A50F48u, {child, reference});
        return;
    }
    const u32 list = word(rt, object + 8u);
    const u64 made = call_wide(rt, ctx, 0x08A4F5C0u, {0x20u, reference});
    const u32 low = static_cast<u32>(made);
    put16(rt, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(rt, frame.at(0x14u));
    put(rt, frame.at(0u), low);
    put16(rt, frame.at(4u), high);
    put(rt, frame.at(0x10u), low);
    give(ctx, high);
    call(rt, ctx, 0x08A4F73Cu, {list, frame.at(0u), low});
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
void func_08A50328(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (u16_at(rt, reference + 4u) == 0u) {
        u32 target = word(rt, object + 0x10u);
        give(ctx, target);
        if (target == 0u) target = word(rt, object + 8u);
        call(rt, ctx, 0x08A4F750u, {target, reference});
        return;
    }
    const u32 child = word(rt, object + 0xCu);
    give(ctx, child);
    if (child != 0u) {
        call(rt, ctx, 0x08A510B4u, {child, reference});
        return;
    }
    const u32 list = word(rt, object + 8u);
    const u64 made = call_wide(rt, ctx, 0x08A4F5C0u, {0x20u, reference});
    const u32 low = static_cast<u32>(made);
    put16(rt, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(rt, frame.at(0x14u));
    put(rt, frame.at(0u), low);
    put16(rt, frame.at(4u), high);
    put(rt, frame.at(0x10u), low);
    give(ctx, high);
    call(rt, ctx, 0x08A4F750u, {list, frame.at(0u), low});
}

// The map at a0+0x14: with a name (a1) erases the first node whose value has that name; with a null name destroys every value
// and empties the map.
void func_08A508E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 map = owner + 0x14u;
    const u32 header = map + 4u;
    const u32 size = word(rt, map + 0x14u);
    give(ctx, size);
    if (size == 0u) return;
    if (name != 0u) {
        for (u32 node = word(rt, map + 0xCu); node != header; node = call(rt, ctx, 0x08B5F16Cu, {node})) {
            const u32 value = word(rt, node + 0x10u);
            if (call(rt, ctx, guest::strcmp, {word(rt, value), name}) != 0u) continue;
            if (value != 0u) {
                call(rt, ctx, 0x08A4FC60u, {value});
                call(rt, ctx, 0x08B64654u, {value});
            }
            put(rt, frame.at(0u), node);
            const u32 unlinked = call(rt, ctx, 0x08B5F444u, {node, header});
            call(rt, ctx, guest::free, {unlinked});
            const u32 remaining = word(rt, map + 0x14u) - 1u;
            put(rt, map + 0x14u, remaining);
            give(ctx, remaining);
            return;
        }
        return;
    }
    for (u32 node = word(rt, map + 0xCu); node != header; node = call(rt, ctx, 0x08B5F16Cu, {node})) {
        const u32 value = word(rt, node + 0x10u);
        if (value != 0u) {
            call(rt, ctx, 0x08A4FC60u, {value});
            call(rt, ctx, 0x08B64654u, {value});
        }
    }
    call(rt, ctx, 0x08C1CC2Cu, {map, word(rt, map + 8u)});
    put(rt, map + 0x10u, header);
    put(rt, map + 0xCu, header);
    put(rt, map + 8u, 0u);
    put(rt, map + 0x14u, 0u);
    // An empty map on the stack, exchanged with this one and then destroyed.
    put(rt, frame.at(0x10u), frame.at(4u));
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), frame.at(4u));
    give(ctx, frame.at(4u));
    call(rt, ctx, 0x08C1CE44u, {map, frame.at(0u)});
    call(rt, ctx, 0x08C1CC2Cu, {frame.at(0u), word(rt, frame.at(8u))});
}

// (self): builds a record on the stack, runs the self's method at vtable+0x108 on it, releases the text record it holds,
// installs a new object at self+0x38 and registers two callbacks on self.
void func_08A55774(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = frame.at(4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {record, 0x08CAF654u, frame.at(1u)});
    call_pointer(rt, ctx, method, {self, record});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 fresh = call(rt, ctx, 0x08A5261Cu);
    if (fresh != 0u) call(rt, ctx, guest::object_retain_weak, {fresh});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, fresh);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A555F0u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A55398u});
}

} // namespace st_08A4E084
} // namespace gt::game

GT_DECOMP(0x08A4E084u, gt::game::st_08A4E084::func_08A4E084, gt::ReturnKind::Word);
GT_DECOMP(0x08A50250u, gt::game::st_08A4E084::func_08A50250, gt::ReturnKind::Word);
GT_DECOMP(0x08A50288u, gt::game::st_08A4E084::func_08A50288, gt::ReturnKind::Word);
GT_DECOMP(0x08A50328u, gt::game::st_08A4E084::func_08A50328, gt::ReturnKind::Word);
GT_DECOMP(0x08A508E0u, gt::game::st_08A4E084::func_08A508E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A55774u, gt::game::st_08A4E084::func_08A55774, gt::ReturnKind::Word);
