// Structured rewrites of functions from 08BEF114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_empty_string_sentinel) return;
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
GT_FUNCTION(0x08BEF114u, copy_float_range_2, Void, (Game &game, Ptr<float> value, u32 last, Ptr<float> destination)) {
    for (Ptr<float> source = value; source != last; ++source) {
        if (destination != 0u) *destination = *source;
        ++destination;
    }
}

// Copies the floats of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BEF178u, copy_float_range_for_push_back, Word, (Game &game, Ptr<float> value, u32 last, Ptr<Object_08BEF140> destination)) {
    for (Ptr<float> source = value; source != last; ++source) {
        if (destination != 0u) destination->f0 = *source;
        ++destination;
    }
    return destination;
}

// Destructor of an object: sets its table, runs 0x08BEEA84 on the vectors at +0xE4 and +0xCC and frees their storage,
// releases the string at +0x30, then runs the base destructors 0x0897D548 and 0x08B64654.
GT_FUNCTION(0x08BEF228u, Class_08CCE158_destroy_and_free, Void, (Game &game, Ptr<Object_0897D5D0> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCE158);
    func_08BEEA84(game, object->right_vector.begin, object->right_vector.end);
    free_storage_886(game.rt, game.ctx, object + 0xE4u);
    func_08BEEA84(game, object->left_vector.begin, object->left_vector.end);
    free_storage_886(game.rt, game.ctx, object + 0xCCu);
    const u32 text = object->style;
    release_string_886(game.rt, game.ctx, text, frame.at(0u));
    func_0897D548(game, pointer_cast<u32>(object));
    operator_delete(game, object);
}

// Builds a local block with 0x0896418C, sets its +0x10 from the holder's +0x10 and hands it to 0x08A044D4 for the object.
// Returns the object.
GT_FUNCTION(0x08BEFE64u, make_color_object, Void, (Game &game, u32 object, Ptr<Object_08BEFE64_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A03BB8_1, local_0, 0u);
    copy_vec4_over_default_2(game, address_of(local_0), holder);
    const u32 field_10 = holder->color;
    local_0.color = field_10;
    create_color_object(game, object, &local_0);
}

// Frees a binary tree of 0x18-byte nodes (tree, node): recurses into the child at +0xC, drops the weak holder at +0x14 and
// the string at +0x10, frees the node and goes on with the child at +8.
GT_FUNCTION(0x08BF738Cu, destroy_weak_ref_tree, Void, (Game &game, Ptr<Object_08BF738C> tree, Ptr<Object_08BF738C_1> node)) {
    GT_FRAME(0x30u);
    while (node != 0u) {
        destroy_weak_ref_tree(game, tree, node->child);
        const u32 holder = node->holder;
        const Ptr<Object_08BF738C_1> next = node->next;
        if (holder != 0u) gt_core_object_release_weak(game, holder);
        const u32 text = node->text;
        release_string_886(game.rt, game.ctx, text, frame.at(0u));
        free_memory(game, node);
        node = next;
    }
}

// Greatest common divisor of the two arguments (Euclid, signed remainder).
GT_FUNCTION(0x08BF8BD4u, compute_gcd, Word, (Game &, s32 value, s32 divisor)) {
    while (divisor != 0) {
        const s32 rest = remainder(value, divisor);
        value = divisor;
        divisor = rest;
    }
    return static_cast<u32>(value);
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
GT_FUNCTION(0x08BF8D94u, fill_n_words, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08BF8D94_2> source)) {
    for (u32 index = 0u; index != count; ++index, ++destination) {
        if (destination != 0u) {
            const u32 value = source->f0;
            *destination = value;
        }
    }
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BF8DE8u, copy_word_range_for_assignment, Void, (Game &game, Ptr<u32> value, u32 last, Ptr<u32> destination)) {
    for (Ptr<u32> source = value; source != last; ++source) {
        if (destination != 0u) *destination = *source;
        ++destination;
    }
}

// Fills the words of [first, last) with the word at source.
GT_FUNCTION(0x08BF8E18u, fill_word_range_2, Void, (Game &game, Ptr<u32> first, u32 last, Ptr<Object_08BF8E18_2> object)) {
    const u32 value = object->f0;
    if (last == first) return;
    for (Ptr<u32> slot = first; slot != last; ++slot) *slot = value;
}

// Copies the words of [first, last) to the range at destination (a null destination slot is skipped); returns its end.
GT_FUNCTION(0x08BF8E3Cu, copy_words_skipping_null_destination, Void, (Game &game, Ptr<u32> value, u32 last, Ptr<u32> destination)) {
    for (Ptr<u32> source = value; source != last; ++source) {
        if (destination != 0u) *destination = *source;
        ++destination;
    }
}

// Writes the word at source into count consecutive words from destination (a null slot is skipped).
GT_FUNCTION(0x08BF9218u, fill_n_words_2, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08BF9218_2> source)) {
    for (u32 index = 0u; index != count; ++index, ++destination) {
        if (destination != 0u) {
            const u32 value = source->f0;
            *destination = value;
        }
    }
}

// Allocates room for up to `requested` 8-byte elements (capped at 0x0FFFFFFF), halving the count while the allocation
// fails. Returns the block and the count it holds, or 0 and 0.
GT_FUNCTION(0x08BF9270u, allocate_temporary_buffer, DoubleWord, (Game &game, s32 requested)) {
    GT_FRAME(0x30u);
    s32 count = requested > 0x0FFFFFFF ? 0x0FFFFFFF : requested;
    while (count > 0) {
        const u32 block = allocate_with_new_handler(game, static_cast<u32>(count) * 8u);
        if (block != 0u) {
            return pair(block, static_cast<u32>(count));
        }
        count /= 2;
    }
    return pair(0u, 0u);
}

} // namespace gt::game
