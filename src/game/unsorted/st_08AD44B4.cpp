// Structured rewrites of functions from 08AD44B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD44B4 {

using namespace gt::game::structured;

namespace {

// Takes `node` out of the ring it is in (words +0 and +4 are its links) and leaves it linked to itself.
static void unlink_node_r25(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    put(rt, first + 4u, word(rt, node + 4u));
    const u32 second = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, second, first);
    put(rt, node, node);
}

// Links `node` into the ring of the sentinel `head`.
static void link_node_r25(Runtime &rt, u32 node, u32 head) {
    const u32 first = word(rt, head);
    put(rt, node + 4u, head);
    put(rt, first + 4u, node);
    const u32 second = word(rt, node + 4u);
    put(rt, node, first);
    put(rt, second, node);
}

} // namespace

// Refreshes the cached state of the object (a0) from the table record selected by the byte at +0x85 (object + 0x9C + 16 * byte);
// nothing is written when the cached floats at +0xDC / +0xE0 and the bytes at +0xE4 / +0xE5 already match it.
void func_08AD44B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = self + u8_at(rt, self + 0x85u) * 16u + 0x9Cu;
    const float wanted = static_cast<float>(s32_at(rt, record + 4u));
    const bool floats_match = float_at(rt, self + 0xDCu) == wanted && float_at(rt, self + 0xE0u) == float_at(rt, record + 0xCu);
    const u32 flag = u8_at(rt, self + 0x84u);
    if (floats_match && u8_at(rt, self + 0xE4u) == word(rt, record) && u8_at(rt, self + 0xE5u) == flag) {
        give(ctx, flag);
        return;
    }
    put_float(rt, self + 0xDCu, wanted);
    put_float(rt, self + 0xE0u, float_at(rt, record + 0xCu));
    const u32 state = word(rt, record);
    put(rt, self + 0x80u, 0x08AD479Cu);
    put8(rt, self + 0xE4u, state);
    put8(rt, self + 0xE5u, flag);
    give(ctx, 0x08AD479Cu);
}

// Appends the entry (first, second, third, fourth) to the ring of entry `index` in the table at 0x08D405D0; with the table
// off only 0x08AD98F0 runs, and a full ring reports through 0x08AD83B8 when the flag at 0x08CDFB3C is set.
void func_08AD9A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    constexpr u32 kTable = 0x08D405D0u;
    const u32 ring = word(rt, kTable + 0x18u) + index * 16u;
    const u32 enabled = word(rt, kTable + 0xCu);
    give(ctx, enabled);
    if (enabled == 0u) {
        call(rt, ctx, 0x08AD98F0u, {first, second, third, fourth});
        return;
    }
    if (!(s32_at(rt, ring + 4u) < s32_at(rt, kTable + 0x1Cu))) {
        give(ctx, 0x08CE0000u);
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9085Cu, 0x58Cu, 0x08C90A34u});
        return;
    }
    const u32 slot = word(rt, ring) + word(rt, ring + 8u) * 16u;
    put(rt, slot + 0xCu, fourth);
    put(rt, slot + 4u, second);
    put(rt, slot, first);
    put(rt, slot + 8u, third);
    call(rt, ctx, 0x08AEB808u, {first, second, third, fourth});
    const s32 next = signed_of(word(rt, ring + 8u) + 1u);
    const s32 limit = s32_at(rt, kTable + 0x1Cu);
    const u32 wrapped = static_cast<u32>(remainder(next, limit));
    const u32 used = word(rt, ring + 4u) + 1u;
    put(rt, ring + 4u, used);
    put(rt, ring + 8u, wrapped);
    give(ctx, used);
    call(rt, ctx, 0x08AEB82Cu, {wrapped});
}

// Takes a block descriptor for `size` bytes (for `handle` >= 0 carved from that handle, else with `spare` as the buffer or 0 to
// allocate one; `tag` goes to +0x44), links it into the ring at 0x08D40600 and answers its id at +8, or -1 on failure.
void func_08ADA094(Runtime &rt, AllegrexContext &ctx) {
    const s32 handle = signed_of(argument(ctx, 0));
    u32 spare = argument(ctx, 1);
    const s32 size = signed_of(argument(ctx, 2));
    const u32 tag = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = static_cast<u32>(handle);
    const u32 bytes = static_cast<u32>(size);
    u32 filled = 0u;
    bool taken = false;
    u32 found = 0u;

    const auto unwind = [&]() {
        if (taken && handle >= 0) call(rt, ctx, 0x08ADA528u, {owner});
        if (filled != 0u) call(rt, ctx, 0x08AD85C8u, {filled});
        if (found != 0u) {
            call(rt, ctx, 0x08AEB808u);
            unlink_node_r25(rt, found);
            link_node_r25(rt, found, 0x08D40610u);
            call(rt, ctx, 0x08AEB82Cu);
        }
        give(ctx, 0xFFFFFFFFu);
    };

    if (handle >= 0 && signed_of(call(rt, ctx, 0x08ADA718u, {owner})) < size) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90B68u, 0xB0u, 0x08C90C18u});
        unwind();
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 candidate = word(rt, 0x08D40614u);
    if (s32_at(rt, candidate + 8u) >= 0) found = candidate;
    if (found != 0u) unlink_node_r25(rt, found);
    call(rt, ctx, 0x08AEB82Cu);
    if (found == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90B68u, 0xC2u, 0x08C90BFCu, spare, bytes});
        unwind();
        return;
    }
    if (handle >= 0) {
        if (call(rt, ctx, 0x08ADA4D8u, {owner}) == 0u) {
            unwind();
            return;
        }
        const s32 state = signed_of(call(rt, ctx, 0x08ADAB0Cu, {owner}));
        taken = true;
        if (state > 0) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90B68u, 0xD7u, 0x08C90BA0u});
            unwind();
            return;
        }
        if (signed_of(call(rt, ctx, 0x08ADA718u, {owner})) < size) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90B68u, 0xDFu, 0x08C90BC0u, bytes});
            unwind();
            return;
        }
        const u32 source = call(rt, ctx, 0x08AD9E74u, {owner, 0u});
        const u32 available = word(rt, source + 0x20u);
        const u32 length = word(rt, source + 0x2Cu);
        const u32 base = word(rt, source + 0x28u);
        const u32 hook = word(rt, source + 0x30u);
        const u32 remaining = length - bytes;
        put(rt, source + 0x20u, available - bytes);
        spare = base + remaining;
        put(rt, source + 0x2Cu, remaining);
        if (hook != 0u || word(rt, source + 0x34u) != 0u)
            call(rt, ctx, 0x08ADA644u, {owner, word(rt, found + 0x30u), word(rt, found + 0x34u)});
    } else if (spare == 0u) {
        filled = call(rt, ctx, 0x08AD84B4u, {bytes, 0u});
        spare = filled;
        if (filled == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90B68u, 0xF9u, 0x08C90BE0u, bytes});
            unwind();
            return;
        }
    }
    put16(rt, found + 0x10u, 1u);
    put16(rt, found + 0x12u, owner);
    put(rt, found + 0x18u, filled);
    put(rt, found + 0x28u, spare);
    put(rt, found + 0x2Cu, bytes);
    put(rt, found + 0x44u, tag);
    put(rt, found + 0x54u, 0xFFFFFFFFu);
    put(rt, found + 0x0Cu, 1u);
    put8(rt, found + 0x14u, 0u);
    put8(rt, found + 0x15u, 0u);
    put8(rt, found + 0x16u, 0u);
    put8(rt, found + 0x17u, 0u);
    put(rt, found + 0x1Cu, spare);
    put(rt, found + 0x20u, bytes);
    put(rt, found + 0x24u, bytes);
    put(rt, found + 0x30u, 0u);
    put(rt, found + 0x34u, 0u);
    put(rt, found + 0x38u, 0u);
    put(rt, found + 0x3Cu, 0u);
    put(rt, found + 0x40u, 0u);
    put(rt, found + 0x48u, 0u);
    put(rt, found + 0x4Cu, 0u);
    put(rt, found + 0x50u, 0xFFFFFFFFu);
    call(rt, ctx, 0x08AEB808u);
    unlink_node_r25(rt, found);
    link_node_r25(rt, found, 0x08D40600u);
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, word(rt, found + 8u));
}

// When the global object 0x08D40930 is live, 0x08AD85C8 is called on its fields +0x24 and +0x3C and the 0x48 bytes of the
// object are cleared with guest::memset.
void func_08AE2EB4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = 0x08D40930u;
    give(ctx, 0x08D40000u);
    if (word(rt, object) != 0u) {
        call(rt, ctx, 0x08AD85C8u, {word(rt, object + 0x24u)});
        call(rt, ctx, 0x08AD85C8u, {word(rt, object + 0x3Cu)});
        call(rt, ctx, guest::memset, {object, 0u, 0x48u});
    }
}

// Builds a 3-word block {kind, a1, 0} (kind 9 when a2 is zero, else 6): a nonzero a3 sends it to 0x08AE4568(object, block, a1),
// otherwise to 0x08AE85E8(signed half at object+0x1A, block, a1).
void func_08AE4634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 kind = argument(ctx, 2) == 0u ? 9u : 6u;
    const u32 direct = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 block = frame.at(0u);
    put(rt, block, kind);
    put(rt, block + 4u, value);
    put(rt, block + 8u, 0u);
    give(ctx, 9u);
    if (direct != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, block, value, direct});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), block, value, direct});
    }
}

} // namespace st_08AD44B4
} // namespace gt::game

GT_DECOMP(0x08AD44B4u, gt::game::st_08AD44B4::func_08AD44B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9A04u, gt::game::st_08AD44B4::func_08AD9A04, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA094u, gt::game::st_08AD44B4::func_08ADA094, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2EB4u, gt::game::st_08AD44B4::func_08AE2EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4634u, gt::game::st_08AD44B4::func_08AE4634, gt::ReturnKind::Word);
