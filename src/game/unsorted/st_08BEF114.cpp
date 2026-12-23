// Structured rewrites of functions from 08BEF114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEF114 {

using namespace gt::game::structured;

namespace {

// Drops one reference on a shared string (its count sits 4 bytes before the text); the 0xC-byte header goes back when no
// reference is left. The shared empty string at 0x08D74FD0 is not counted.
static void release_string_886(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    const s32 remaining = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Frees the storage of a vector of words (begin at +0, end of capacity at +8), if it has any.
static void free_storage_886(Runtime &rt, AllegrexContext &ctx, u32 vector) {
    const u32 begin = word(rt, vector);
    const u32 capacity = word(rt, vector + 8u);
    const u32 bytes = static_cast<u32>(signed_of(capacity - begin) >> 2) * 4u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}

} // namespace

// Copies the floats of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
void func_08BEF114(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 4u) {
        if (destination != 0u) put_float(rt, destination, float_at(rt, source));
        destination += 4u;
    }
    give(ctx, destination);
}

// Copies the floats of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
void func_08BEF178(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 4u) {
        if (destination != 0u) put_float(rt, destination, float_at(rt, source));
        destination += 4u;
    }
    give(ctx, destination);
}

// Destructor of an object: sets its table, runs 0x08BEEA84 on the vectors at +0xE4 and +0xCC and frees their storage,
// releases the string at +0x30, then runs the base destructors 0x0897D548 and 0x08B64654.
void func_08BEF228(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CCE158u);
    give(ctx, 0x08CCE158u);
    call(rt, ctx, 0x08BEEA84u, {word(rt, object + 0xE4u), word(rt, object + 0xE8u), frame.at(2u)});
    free_storage_886(rt, ctx, object + 0xE4u);
    call(rt, ctx, 0x08BEEA84u, {word(rt, object + 0xCCu), word(rt, object + 0xD0u), frame.at(1u)});
    free_storage_886(rt, ctx, object + 0xCCu);
    const u32 text = word(rt, object + 0x30u);
    give(ctx, 0x08D74FD0u);
    release_string_886(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x0897D548u, {object});
    call(rt, ctx, 0x08B64654u, {object});
}

// Builds a local block with 0x0896418C, sets its +0x10 from the holder's +0x10 and hands it to 0x08A044D4 for the object.
// Returns the object.
void func_08BEFE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0896418Cu, {frame.at(0u)});
    const u32 field_10 = word(rt, holder + 0x10u);
    put(rt, frame.at(0x10u), field_10);
    give(ctx, field_10);
    call(rt, ctx, 0x08A044D4u, {object, frame.at(0u)});
    give(ctx, object);
}

// Frees a binary tree of 0x18-byte nodes (tree, node): recurses into the child at +0xC, drops the weak holder at +0x14 and
// the string at +0x10, frees the node and goes on with the child at +8.
void func_08BF738C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    while (node != 0u) {
        call(rt, ctx, 0x08BF738Cu, {tree, word(rt, node + 0xCu)});
        const u32 holder = word(rt, node + 0x14u);
        const u32 next = word(rt, node + 8u);
        give(ctx, holder);
        if (holder != 0u) call(rt, ctx, guest::object_release_weak, {holder});
        const u32 text = word(rt, node + 0x10u);
        give(ctx, text);
        release_string_886(rt, ctx, text, frame.at(0u));
        call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        node = next;
    }
}

// Greatest common divisor of the two arguments (Euclid, signed remainder).
void func_08BF8BD4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    s32 value = signed_of(argument(ctx, 0));
    s32 divisor = signed_of(argument(ctx, 1));
    while (divisor != 0) {
        const s32 rest = remainder(value, divisor);
        value = divisor;
        divisor = rest;
    }
    give(ctx, static_cast<u32>(value));
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
void func_08BF8D94(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    for (u32 index = 0u; index != count; ++index, destination += 4u) {
        if (destination != 0u) {
            const u32 value = word(rt, source);
            put(rt, destination, value);
            give(ctx, value);
        }
    }
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
void func_08BF8DE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 4u) {
        if (destination != 0u) put(rt, destination, word(rt, source));
        destination += 4u;
    }
    give(ctx, destination);
}

// Fills the words of [first, last) with the word at source.
void func_08BF8E18(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    if (last == first) return;
    for (u32 slot = first; slot != last; slot += 4u) put(rt, slot, value);
    give(ctx, last);
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
void func_08BF8E3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != last; source += 4u) {
        if (destination != 0u) put(rt, destination, word(rt, source));
        destination += 4u;
    }
    give(ctx, destination);
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
void func_08BF9218(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    for (u32 index = 0u; index != count; ++index, destination += 4u) {
        if (destination != 0u) {
            const u32 value = word(rt, source);
            put(rt, destination, value);
            give(ctx, value);
        }
    }
}

// Allocates room for up to `requested` 8-byte elements (capped at 0x0FFFFFFF), halving the count while the allocation
// fails. Returns the block and the count it holds, or 0 and 0.
void func_08BF9270(Runtime &rt, AllegrexContext &ctx) {
    const s32 requested = signed_of(argument(ctx, 0));
    GuestFrame frame(ctx, 0x30u);
    s32 count = requested > 0x0FFFFFFF ? 0x0FFFFFFF : requested;
    while (count > 0) {
        const u32 block = call(rt, ctx, 0x08B644BCu, {static_cast<u32>(count) * 8u, 0x08C95EF4u});
        if (block != 0u) {
            give_pair(ctx, block, static_cast<u32>(count));
            return;
        }
        count /= 2;
    }
    give_pair(ctx, 0u, 0u);
}

} // namespace st_08BEF114
} // namespace gt::game

GT_DECOMP(0x08BEF114u, gt::game::st_08BEF114::func_08BEF114, gt::ReturnKind::Word);
GT_DECOMP(0x08BEF178u, gt::game::st_08BEF114::func_08BEF178, gt::ReturnKind::Word);
GT_DECOMP(0x08BEF228u, gt::game::st_08BEF114::func_08BEF228, gt::ReturnKind::Word);
GT_DECOMP(0x08BEFE64u, gt::game::st_08BEF114::func_08BEFE64, gt::ReturnKind::Word);
GT_DECOMP(0x08BF738Cu, gt::game::st_08BEF114::func_08BF738C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8BD4u, gt::game::st_08BEF114::func_08BF8BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8D94u, gt::game::st_08BEF114::func_08BF8D94, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8DE8u, gt::game::st_08BEF114::func_08BF8DE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8E18u, gt::game::st_08BEF114::func_08BF8E18, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8E3Cu, gt::game::st_08BEF114::func_08BF8E3C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9218u, gt::game::st_08BEF114::func_08BF9218, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9270u, gt::game::st_08BEF114::func_08BF9270, gt::ReturnKind::DoubleWord);
