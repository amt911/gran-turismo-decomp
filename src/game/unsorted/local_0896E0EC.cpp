// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

using ReadVector_t4065 = void (*)(Game &game, u32 out, u32 object);
using WriteVector_t4065 = void (*)(Game &game, u32 object, u32 values);

// Common body of a script property of four floats. Mode 0 puts the object's floats into `out` as a new array of Float objects,
// mode 1 sets them from the array at `source`; returns what the last release answers.
u32 vector_property_t4065(Game &game, u32 out, u32 receiver, u32 mode, u32 source, ReadVector_t4065 read, WriteVector_t4065 write) {
    GT_FRAME(0x50u);
    const Saved saved(game, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters visible(game);
    GT_LOCAL(u32, object_ref, 0x10u);
    GT_LOCAL(u32, array_ref, 0x14u);
    const u32 values = frame.at(0x18u);
    visible.set(0u, mode);
    visible.set(1u, source);
    visible.set(2u, out);
    visible.set(3u, address_of(object_ref));
    mWidget_holder_from(game, address_of(object_ref), receiver);
    if (mode == 0u) {
        const u32 object = object_ref;
        visible.set(0u, object);
        if (object == 0u) gt_core_null_object_check(game);
        visible.set(4u, address_of(array_ref));
        read(game, values, object);
        ArrayObject_make(game, &array_ref, 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = array_ref;
            const float value = float_at(game, values + i * 4u);
            const u32 slot = word(game, array + 0x14u) + i * 4u;
            const u32 boxed = frame.at(0xCu - i * 4u);
            // The first element keeps its box in s0 and its slot in s1; the later ones the other way round, and the last leaves s1.
            if (i == 0u) {
                visible.set(0u, boxed);
                visible.set(1u, slot);
            } else {
                visible.set(0u, slot);
                if (i < 3u) visible.set(1u, boxed);
            }
            adhoc_new_float_object(game, boxed, value);
            if (slot != boxed) gt_core_holder_reset(game, slot, word(game, boxed));
            gt_core_holder_destroy(game, boxed);
        }
        if (out != address_of(array_ref)) gt_core_holder_reset(game, out, array_ref);
        gt_core_holder_destroy(game, &array_ref);
    } else if (mode == 1u) {
        visible.set(4u, address_of(array_ref));
        hArray_holder_from(game, &array_ref, source);
        put(game, values, 0u);
        put(game, values + 4u, 0u);
        put(game, values + 8u, 0u);
        put(game, values + 0x0Cu, 0u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = array_ref;
            const u32 element = word(game, word(game, array + 0x14u) + i * 4u);
            visible.set(0u, element);
            if (element == 0u) gt_core_null_object_check(game);
            const u32 to_float = word(game, word(game, element) + 0x54u);
            put_float(game, values + i * 4u, call_pointer(game, to_float, {element}).f0);
        }
        const u32 object = object_ref;
        visible.set(0u, object);
        if (object == 0u) gt_core_null_object_check(game);
        write(game, object, values);
        gt_core_holder_destroy(game, &array_ref);
    } else {
        visible.set(4u, address_of(array_ref));
        low_word_before(game, 1u);
    }
    return gt_core_holder_destroy(game, &object_ref);
}

} // namespace

// Script property of four floats: a0 is the result holder, a1 the receiver, a2 the argument count (0 get, 1 set), a3 the arguments.
GT_FUNCTION(0x0896E0ECu, mWidget_navigate_source, Word, (Game &game, u32 out, u32 receiver, u32 argc, u32 argv)) {
    return vector_property_t4065(game, out, receiver, argc, argv, with_words<get_size_by_first_factors>, with_words<set_first_relative_pairs>);
}

// Script property of four floats: a0 is the result holder, a1 the receiver, a2 the mode (0 get, 1 set), a3 the source array.
GT_FUNCTION(0x0896E380u, mWidget_navigate_target, Word, (Game &game, u32 out, u32 receiver, u32 mode, u32 source)) {
    return vector_property_t4065(game, out, receiver, mode, source, with_words<get_size_by_second_factors>, with_words<set_second_relative_pairs>);
}

} // namespace gt::game
