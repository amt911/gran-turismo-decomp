// Structured rewrites of functions from 089CE3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CE3CC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted string whose characters are at `text` (header 0xC before them), except the shared empty
// one; `marker` is the stack byte handed to the free routine.
static void release_string_072(Runtime &rt, AllegrexContext &ctx, u32 text, u32 marker) {
    constexpr u32 empty_block = 0x08D74FD0u;
    const u32 block = text - 0xCu;
    give(ctx, empty_block);
    if (block == empty_block) return;
    const u32 remaining = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    if (signed_of(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {block, marker});
}

} // namespace

// Under the lock, if 089CE170 accepts the current index (+0x198), hands the cell of every other index in [+0x1B0, +0x1B4]
// to 08A01B7C (a0 = object, a1 = the target passed on), and the current one's last.
void func_089CE3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    constexpr u32 lock = 0x08CF5134u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A01C30u);
        if (call(rt, ctx, 0x08968C38u, {object}) == 0u) return;
        call(rt, ctx, guest::heap_lock, {lock});
        s32 current = s32_at(rt, object + 0x198u);
        if (signed_of(call(rt, ctx, 0x089CE170u, {object, static_cast<u32>(current)})) >= 0) {
            s32 low = s32_at(rt, object + 0x1B0u);
            s32 high = s32_at(rt, object + 0x1B4u);
            if (high >= low) {
                s32 index = low;
                do {
                    if (index != current) {
                        give(ctx, 0u);
                        const u32 cell = call(rt, ctx, 0x089CE23Cu, {object, static_cast<u32>(index)});
                        if (cell != 0u) call(rt, ctx, 0x08A01B7Cu, {object, target, cell});
                        current = s32_at(rt, object + 0x198u);
                        high = s32_at(rt, object + 0x1B4u);
                    }
                    index = signed_of(static_cast<u32>(index) + 1u);
                } while (high >= index);
                low = s32_at(rt, object + 0x1B0u);
            }
            if (current < low || high < current) {
                give(ctx, 1u);
            } else {
                give(ctx, 0u);
                const u32 cell = call(rt, ctx, 0x089CE23Cu, {object, static_cast<u32>(current)});
                if (cell != 0u) call(rt, ctx, 0x08A01B7Cu, {object, target, cell});
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Changes the object's current index (+0x198) to a1, clamped to the count of 089CE0F8 unless flag 4 of +0x14C is set, and
// marks +0x1C0. 089CE694 is run for the old and the new index when 089CE03C accepts it and +0x1A0 is negative.
void func_089CE820(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 requested = argument(ctx, 1);
    u32 flags = 0u;
    u32 index = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 previous = word(rt, object + 0x198u);
        if (call(rt, ctx, 0x089CE03Cu, {object, previous}) != 0u) {
            const u32 pending = word(rt, object + 0x1A0u);
            give(ctx, pending);
            if (signed_of(pending) < 0) call(rt, ctx, 0x089CE694u, {object, previous, 0u});
        }
        flags = word(rt, object + 0x14Cu);
        put(rt, object + 0x198u, requested);
        if ((flags & 4u) == 0u) {
            give(ctx, 0u);
            const u32 count = call(rt, ctx, 0x089CE0F8u, {object});
            if (signed_of(requested) < 0) {
                if (signed_of(count) > 0) put(rt, object + 0x198u, 0u);
            } else if (signed_of(requested) >= signed_of(count)) {
                put(rt, object + 0x198u, count - 1u);
            }
        }
        index = word(rt, object + 0x198u);
        put(rt, object + 0x1C0u, 1u);
        give(ctx, 1u);
        if (call(rt, ctx, 0x089CE03Cu, {object, index}) == 0u) return;
        const u32 pending = word(rt, object + 0x1A0u);
        give(ctx, pending);
        if (signed_of(pending) >= 0) return;
    }
    tail_call(ctx, 0x089CE694u, {object, index, flags & 1u});
}

// Fills the holder a0 (returned) with the text held for the pair (a1, a2); if it stays empty and the flag a3 is set, builds
// the text from a1 and passes it to 089CF330.
void func_089CF584(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 3);
    constexpr u32 lock = 0x08CF5134u;
    GuestFrame frame(ctx, 0x30u);
    const u32 made = call(rt, ctx, 0x089CE09Cu, {first, second});
    call(rt, ctx, 0x08969188u, {object, 0x08CF6ED8u});
    if (made != 0u) {
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 entry = call(rt, ctx, 0x089CE1F4u, {first, second});
        give(ctx, entry + 0xCu);
        if (object != entry + 0xCu) call(rt, ctx, guest::holder_reset, {object, word(rt, entry + 0xCu)});
        call(rt, ctx, guest::heap_unlock, {lock});
        if (flag != 0u && word(rt, object) == 0u) {
            const u32 source = frame.at(0x0u);
            give(ctx, object);
            call(rt, ctx, 0x089CD49Cu, {source, first});
            const u32 node = word(rt, source);
            const u32 name = frame.at(0x4u);
            if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
            call(rt, ctx, 0x08A77444u, {name, node});
            const u32 built = frame.at(0x8u);
            call(rt, ctx, 0x08969244u, {built, name});
            if (object != built) call(rt, ctx, guest::holder_reset, {object, word(rt, built)});
            call(rt, ctx, guest::holder_destroy, {built});
            call(rt, ctx, guest::holder_destroy, {name});
            call(rt, ctx, guest::holder_destroy, {source});
            call(rt, ctx, 0x089CF330u, {first, second, flag, object});
        }
    }
    give(ctx, object);
}

// Takes the object of the local holder 089CD62C fills. Kind (a2) 0: assigns a text made from it to the holder a0. Kind 1:
// the object behind *a3 writes a string (virtual +0xC) that 089CD344 stores in it. Other kinds do nothing.
void func_089D0BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 kind = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0x10u);
    call(rt, ctx, 0x089CD62Cu, {holder});
    give(ctx, 1u);
    if (kind == 0u) {
        const u32 object = word(rt, holder);
        const u32 string = frame.at(0x8u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        const u32 text = frame.at(0xCu);
        call(rt, ctx, 0x089CD884u, {string, object});
        call(rt, ctx, 0x08A6D2D4u, {text, string});
        if (out != text) call(rt, ctx, guest::holder_reset, {out, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
        release_string_072(rt, ctx, word(rt, string), frame.at(0x1u));
    } else if (kind == 1u) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        const u32 writer = word(rt, source);
        if (writer == 0u) call(rt, ctx, guest::null_object_check, {0x08CA697Cu});
        const u32 string = frame.at(0x4u);
        call_virtual(rt, ctx, writer, 0xCu, {string, writer});
        call(rt, ctx, 0x089CD344u, {object, string});
        release_string_072(rt, ctx, word(rt, string), frame.at(0x0u));
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Property accessor on the object 089CD62C supplies. Mode (a2) 0: reads it into the holder a0. Mode 1: stores the value
// built from a3. Other modes only answer 1.
void func_089D30D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0x4u);
    if (mode == 0u) {
        call(rt, ctx, 0x089CD62Cu, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        const u32 value = frame.at(0x0u);
        call(rt, ctx, 0x089CC934u, {value, object});
        if (out != value) call(rt, ctx, guest::holder_reset, {out, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089CD62Cu, {holder});
    const u32 value = frame.at(0x8u);
    call(rt, ctx, 0x08A76ABCu, {value, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
    call(rt, ctx, 0x089D30B8u, {object, value});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_089CE3CC
} // namespace gt::game

GT_DECOMP(0x089CE3CCu, gt::game::st_089CE3CC::func_089CE3CC, gt::ReturnKind::Word);
GT_DECOMP(0x089CE820u, gt::game::st_089CE3CC::func_089CE820, gt::ReturnKind::Word);
GT_DECOMP(0x089CF584u, gt::game::st_089CE3CC::func_089CF584, gt::ReturnKind::Word);
GT_DECOMP(0x089D0BE0u, gt::game::st_089CE3CC::func_089D0BE0, gt::ReturnKind::Word);
GT_DECOMP(0x089D30D4u, gt::game::st_089CE3CC::func_089D30D4, gt::ReturnKind::Word);
