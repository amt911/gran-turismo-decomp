// Structured rewrites of functions from 08BEF114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08BEF114
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEF114;

// Copies the floats of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BEF114u, func_08BEF114, Void, (Game &game, u32 a0, u32 last, u32 destination)) {
    for (u32 source = a0; source != last; source += 4u) {
        if (destination != 0u) put_float(game, destination, float_at(game, source));
        destination += 4u;
    }
}

// Copies the floats of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BEF178u, func_08BEF178, Word, (Game &game, u32 a0, u32 last, u32 destination)) {
    for (u32 source = a0; source != last; source += 4u) {
        if (destination != 0u) put_float(game, destination, float_at(game, source));
        destination += 4u;
    }
    return destination;
}

// Destructor of an object: sets its table, runs 0x08BEEA84 on the vectors at +0xE4 and +0xCC and frees their storage,
// releases the string at +0x30, then runs the base destructors 0x0897D548 and 0x08B64654.
GT_FUNCTION(0x08BEF228u, func_08BEF228, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CCE158u);
    func_08BEEA84(game, word(game, object + 0xE4u), word(game, object + 0xE8u));
    free_storage_886(game.rt, game.ctx, object + 0xE4u);
    func_08BEEA84(game, word(game, object + 0xCCu), word(game, object + 0xD0u));
    free_storage_886(game.rt, game.ctx, object + 0xCCu);
    const u32 text = word(game, object + 0x30u);
    release_string_886(game.rt, game.ctx, text, frame.at(0u));
    func_0897D548(game, object);
    func_08B64654(game, object);
}

// Builds a local block with 0x0896418C, sets its +0x10 from the holder's +0x10 and hands it to 0x08A044D4 for the object.
// Returns the object.
GT_FUNCTION(0x08BEFE64u, func_08BEFE64, Void, (Game &game, u32 object, u32 holder)) {
    Frame frame(game, 0x30u);
    func_0896418C(game, frame.at(0u), holder);
    const u32 field_10 = word(game, holder + 0x10u);
    put(game, frame.at(0x10u), field_10);
    func_08A044D4(game, object, frame.at(0u));
}

// Frees a binary tree of 0x18-byte nodes (tree, node): recurses into the child at +0xC, drops the weak holder at +0x14 and
// the string at +0x10, frees the node and goes on with the child at +8.
GT_FUNCTION(0x08BF738Cu, func_08BF738C, Void, (Game &game, u32 tree, u32 node)) {
    Frame frame(game, 0x30u);
    while (node != 0u) {
        func_08BF738C(game, tree, word(game, node + 0xCu));
        const u32 holder = word(game, node + 0x14u);
        const u32 next = word(game, node + 8u);
        if (holder != 0u) gt_core_object_release_weak(game, holder);
        const u32 text = word(game, node + 0x10u);
        release_string_886(game.rt, game.ctx, text, frame.at(0u));
        func_08A5BC54(game, node);
        node = next;
    }
}

// Greatest common divisor of the two arguments (Euclid, signed remainder).
GT_FUNCTION(0x08BF8BD4u, func_08BF8BD4, Word, (Game &, s32 value, s32 divisor)) {
    while (divisor != 0) {
        const s32 rest = remainder(value, divisor);
        value = divisor;
        divisor = rest;
    }
    return static_cast<u32>(value);
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
GT_FUNCTION(0x08BF8D94u, func_08BF8D94, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    for (u32 index = 0u; index != count; ++index, destination += 4u) {
        if (destination != 0u) {
            const u32 value = word(game, source);
            put(game, destination, value);
        }
    }
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BF8DE8u, func_08BF8DE8, Void, (Game &game, u32 a0, u32 last, u32 destination)) {
    for (u32 source = a0; source != last; source += 4u) {
        if (destination != 0u) put(game, destination, word(game, source));
        destination += 4u;
    }
}

// Fills the words of [first, last) with the word at source.
GT_FUNCTION(0x08BF8E18u, func_08BF8E18, Void, (Game &game, u32 first, u32 last, u32 a2)) {
    const u32 value = word(game, a2);
    if (last == first) return;
    for (u32 slot = first; slot != last; slot += 4u) put(game, slot, value);
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BF8E3Cu, func_08BF8E3C, Void, (Game &game, u32 a0, u32 last, u32 destination)) {
    for (u32 source = a0; source != last; source += 4u) {
        if (destination != 0u) put(game, destination, word(game, source));
        destination += 4u;
    }
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
GT_FUNCTION(0x08BF9218u, func_08BF9218, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    for (u32 index = 0u; index != count; ++index, destination += 4u) {
        if (destination != 0u) {
            const u32 value = word(game, source);
            put(game, destination, value);
        }
    }
}

// Allocates room for up to `requested` 8-byte elements (capped at 0x0FFFFFFF), halving the count while the allocation
// fails. Returns the block and the count it holds, or 0 and 0.
GT_FUNCTION(0x08BF9270u, func_08BF9270, DoubleWord, (Game &game, s32 requested)) {
    Frame frame(game, 0x30u);
    s32 count = requested > 0x0FFFFFFF ? 0x0FFFFFFF : requested;
    while (count > 0) {
        const u32 block = func_08B644BC(game, static_cast<u32>(count) * 8u);
        if (block != 0u) {
            return pair(block, static_cast<u32>(count));
        }
        count /= 2;
    }
    return pair(0u, 0u);
}

} // namespace gt::game
