// Structured rewrites of functions from 08BA51C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA51C0 {

using namespace gt::game::structured;

namespace {

// Assigns the (value, shared block) pair at `source` to the one at `destination`; v0 keeps the value unless a count changes it.
static void assign_pair_140(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    const u32 value = word(rt, source);
    give(ctx, value);
    const u32 current = word(rt, destination + 4u);
    put(rt, destination, value);
    const u32 block = word(rt, source + 4u);
    if (block != current) {
        retain_block(rt, ctx, block);
        release_block(rt, ctx, word(rt, destination + 4u));
        put(rt, destination + 4u, block);
    }
}

// Assigns the pair at a2 to every pair in [a0, a1).
static void fill_pairs_140(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 slot = first; slot != last; slot += 8u) {
        assign_pair_140(rt, ctx, slot, source);
    }
}

// Copy-constructs the pairs of [a0, a1) at a2 (a null cursor skips the record) and returns the cursor past the last one.
static void copy_construct_pairs_140(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != end; source += 8u, destination += 8u) {
        if (destination == 0u) continue;
        put(rt, destination, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, destination + 4u, block);
        retain_block(rt, ctx, block);
    }
    give(ctx, destination);
}

} // namespace

// Takes [a1, a2) out of the buffer object a0 (end pointer at +4): moves the tail down over it, hands the leftover tail to
// 0x08B9A584 and drops the end pointer by the range size rounded down to words. Returns a1.
void func_08BA51C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 removed = (end - begin) & ~3u;
    const u32 tail_size = word(rt, buffer + 4u) - end;
    call(rt, ctx, guest::memmove, {begin, end, tail_size});
    call(rt, ctx, 0x08B9A584u, {tail_size + begin, word(rt, buffer + 4u), frame.at(0u)});
    put(rt, buffer + 4u, word(rt, buffer + 4u) - removed);
    give(ctx, begin);
}

// a0 = object, a1 = out (three floats). Builds a position (x, y, z, 1) from the member at +8 (through 0x088854DC) or from the
// block of the member at +0x10, runs 0x08B4A774 on it and copies x, y, z to a1.
void func_08BA61DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 one = bits_of(1.0f);
    const u32 object = word(rt, self + 8u);
    const s32 count = s16_at(rt, object + 0x7Au);
    if (count > 0) {
        put(rt, frame.at(0xCu), one);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        give(ctx, static_cast<u32>(count));
        call(rt, ctx, 0x088854DCu, {object, frame.at(0u), 0u});
        call(rt, ctx, 0x08B4A774u, {frame.at(0u), word(rt, self + 8u), frame.at(0u)});
    } else {
        const u32 source = word(rt, self + 0x10u);
        const u32 transform = word(rt, self + 0xCu);
        const u32 block = word(rt, source + 0x30u);
        const u32 z = word(rt, block + 0xCu);
        const u32 x = word(rt, block + 4u);
        const u32 y = word(rt, block + 8u);
        put(rt, frame.at(8u), z);
        put(rt, frame.at(0u), x);
        put(rt, frame.at(4u), y);
        put(rt, frame.at(0xCu), one);
        give(ctx, block);
        call(rt, ctx, 0x08B4A774u, {frame.at(0u), transform, frame.at(0u), source});
    }
    const u32 y = word(rt, frame.at(4u));
    const u32 z = word(rt, frame.at(8u));
    const u32 x = word(rt, frame.at(0u));
    put(rt, out + 4u, y);
    put(rt, out, x);
    put(rt, out + 8u, z);
}

// a0 = object, a1 = argument for 0x08884B1C. When the member at +8 answers 0x08884D6C, rebuilds the members and registers
// them again (unless 0x08B543B4 refuses the entries at +8's +0x9C), then ends in 0x08B56940.
void func_08BA6544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        if (call(rt, ctx, 0x08884D6Cu, {word(rt, self + 8u), word(rt, self + 0x1Cu)}) == 0u) return;
        call(rt, ctx, 0x08B569A0u);
        call(rt, ctx, 0x08B566BCu, {word(rt, self + 8u)});
        const u32 table = word(rt, self + 8u);
        const s32 count = s16_at(rt, table + 0x9Au);
        const u32 entries = table + 0x9Cu;
        give(ctx, static_cast<u32>(count));
        bool accepted = true;
        if (count > 0) accepted = call(rt, ctx, 0x08B543B4u, {static_cast<u32>(count), entries}) != 0u;
        if (accepted) {
            const u32 created = count > 0 ? call(rt, ctx, 0x08884B1Cu, {extra}) : call(rt, ctx, 0x08884B1Cu, {extra, entries});
            put(rt, self + 0x18u, created);
            const u32 reference = word(rt, self + 0x1Cu);
            call(rt, ctx, 0x08884BD8u, {word(rt, self + 0xCu), reference});
            call(rt, ctx, 0x08AFA170u,
                 {word(rt, self + 0x10u), reference, word(rt, self + 0x14u), word(rt, self + 0x18u)});
        }
    }
    tail_call(ctx, 0x08B56940u, {});
}

// Fills the (value, shared block) pairs in [a0, a1) with the pair at a2, keeping the reference counts.
void func_08BA7770(Runtime &rt, AllegrexContext &ctx) {
    fill_pairs_140(rt, ctx);
}

// Fills the (value, shared block) pairs in [a0, a1) with the pair at a2, keeping the reference counts.
void func_08BA7880(Runtime &rt, AllegrexContext &ctx) {
    fill_pairs_140(rt, ctx);
}

// Erases [a1, a2) from the pair vector a0 (end pointer at +4): assigns the following pairs down, destroys the leftover ones
// with 0x08BA7C74 and moves the end back. Returns a1.
void func_08BA7D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    u32 destination = position;
    const s32 count = signed_of(word(rt, vector + 4u) - from) >> 3;
    u32 source = from;
    for (s32 index = 0; index < count; ++index) {
        assign_pair_140(rt, ctx, destination, source);
        source += 8u;
        destination += 8u;
    }
    call(rt, ctx, 0x08BA7C74u, {destination, word(rt, vector + 4u), frame.at(0u)});
    const u32 removed = (from - position) & ~7u;
    put(rt, vector + 4u, word(rt, vector + 4u) - removed);
    give(ctx, position);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA7F84(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA8074(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA9158(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA91A8(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA9248(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

// Copy-constructs the shared pairs of [a0, a1) at a2; returns the end of the copy.
void func_08BA92E8(Runtime &rt, AllegrexContext &ctx) {
    copy_construct_pairs_140(rt, ctx);
}

} // namespace st_08BA51C0
} // namespace gt::game

GT_DECOMP(0x08BA51C0u, gt::game::st_08BA51C0::func_08BA51C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BA61DCu, gt::game::st_08BA51C0::func_08BA61DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BA6544u, gt::game::st_08BA51C0::func_08BA6544, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7770u, gt::game::st_08BA51C0::func_08BA7770, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7880u, gt::game::st_08BA51C0::func_08BA7880, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7D2Cu, gt::game::st_08BA51C0::func_08BA7D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7F84u, gt::game::st_08BA51C0::func_08BA7F84, gt::ReturnKind::Word);
GT_DECOMP(0x08BA8074u, gt::game::st_08BA51C0::func_08BA8074, gt::ReturnKind::Word);
GT_DECOMP(0x08BA9158u, gt::game::st_08BA51C0::func_08BA9158, gt::ReturnKind::Word);
GT_DECOMP(0x08BA91A8u, gt::game::st_08BA51C0::func_08BA91A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA9248u, gt::game::st_08BA51C0::func_08BA9248, gt::ReturnKind::Word);
GT_DECOMP(0x08BA92E8u, gt::game::st_08BA51C0::func_08BA92E8, gt::ReturnKind::Word);
