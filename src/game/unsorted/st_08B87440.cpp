// Structured rewrites of functions from 08B87440 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B87440 {

using namespace gt::game::structured;

namespace {

// Copies the halfwords of [first, last) to destination (nothing is stored while it is null); returns the end of the copy.
static u32 copy_halfwords_873(Game &game, u32 first, u32 last, u32 destination) {
    for (u32 source = first; source != last; source += 2u) {
        if (destination != 0u) put16(game, destination, u16_at(game, source));
        destination += 2u;
    }
    return destination;
}

} // namespace

} // namespace st_08B87440
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B87440;

// Destructor: sets its own table, destroys the holder at +0x38, then sets the base table and tail-calls 0x08A7D4E4 on the object (a0).
GT_FUNCTION(0x08B87440u, stArray_destroy, Word, (Game &game, Ptr<stArray> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = pointer_cast<Object_08B86DFC_table>(methods_of_stArray);
        gt_core_holder_destroy(game, address_of(object->holder));
        object->method_table = pointer_cast<Object_08B86DFC_table>(methods_of_stType);
    }
    return hModule_destroy_2(game, pointer_cast<hModule>(object));
}

// Assigns source (a1) to the member at +0x100 of the object (object): 0x089641C4, then the word at +0x10. Self-assignment is skipped.
GT_FUNCTION(0x08B886C4u, mTextFace_assign_vector_and_word, Void, (Game &game, Ptr<Object_08969B48> object, Ptr<Object_08B886C4_1> source)) {
    const Ptr<Object_08B886C4_member> member = object + 0x100u;
    GT_FRAME(0x10u);
    if (source != member) {
        Vector4_assign(game, member, source);
        member->f10 = source->f10;
    }
}

// Destroys and frees the object in a1, if there is one: 0x0880BEF8, then 0x08B64654.
GT_FUNCTION(0x08B88F00u, Class_08CBCD90_destroy_and_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_0880BEF8> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_0880BEF8(game, object);
    }
    operator_delete(game, object);
}

// Destructor of the object in a1: the holder at +0x2D8, the vectors of 32-byte (+0x23C) and 16-byte (+0x230) elements, then the object.
GT_FUNCTION(0x08B896E4u, Class_08CBCFE8_destroy_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_08B896E4_1> object)) {
    GT_FRAME(0x20u);
    if (object == 0u) return;
    gt_core_holder_destroy(game, address_of(object->f2D8));

    const Ptr<Object_08B896E4_wide_vector> wide_vector = address_of(object->wide_vector);
    func_08B891AC(game, wide_vector->f0, wide_vector->f4);
    const u32 wide = wide_vector->f0;
    if (wide != 0u) free_memory(game, wide);

    const Ptr<Object_08B896E4_narrow_vector> narrow_vector = address_of(object->narrow_vector);
    func_08B891BC(game, narrow_vector->f0, narrow_vector->f4);
    const u32 narrow = narrow_vector->f0;
    if (narrow != 0u) free_memory(game, narrow);

    operator_delete(game, object);
}

// Ring of 100 (a0, a1 = step): advances the position at +8 (wrapping once) and takes the step from the total at +0xC. Returns the new position.
GT_FUNCTION(0x08B89DACu, consume_ring_entries, Void, (Game &game, Ptr<Object_08B89DAC> ring, u32 step)) {
    u32 position = ring->read_position + step;
    const u32 total = ring->entry_count - step;
    if (position >= 100u) position -= 100u;
    ring->read_position = position;
    ring->entry_count = total;
}

// Ring of 100 (a0, a1 = step): advances the position at +4 (wrapping once) and adds the step to the total at +0xC. Returns the new position.
GT_FUNCTION(0x08B89DD4u, add_ring_entries, Void, (Game &game, Ptr<Object_08B89DAC> ring, u32 step)) {
    u32 position = ring->write_position + step;
    const u32 total = ring->entry_count + step;
    if (position >= 100u) position -= 100u;
    ring->write_position = position;
    ring->entry_count = total;
}

// Calls the function pointer at +4 of a0 with a2 as its first argument.
GT_FUNCTION(0x08B8A624u, Class_08CBE7E0_call_with_value_first, Word, (Game &game, Ptr<Object_08B8A624> functor, u32 a1, u32 value)) {
    GT_FRAME(0x10u);
    return call_pointer(game, functor->function_pointer, {value, a1}).v0;
}

// Fills the halfwords of [first, last) (a0, a1) with the one at fill_source; returns last (v0 is left alone for an empty range).
GT_FUNCTION(0x08B8A6D8u, fill_halfword_range, Void, (Game &game, Ptr<u16> first, u32 last, Ptr<u16> fill_source)) {
    const u32 value = *fill_source;
    if (first == last) return;
    for (Ptr<u16> cursor = first; cursor != last; ++cursor) *cursor = value;
}

// Copies the halfwords of [first, last) to destination.
GT_FUNCTION(0x08B8A6FCu, copy_halfword_range, Void, (Game &game, u32 first, u32 last, u32 destination)) {
    (void)(copy_halfwords_873(game, first, last, destination));
}

// Copies the halfwords of [first, last) to destination; returns the end of the copy.
GT_FUNCTION(0x08B8A7F8u, copy_halfword_range_2, Word, (Game &game, u32 first, u32 last, u32 destination)) {
    return copy_halfwords_873(game, first, last, destination);
}

// Returns the 64-bit constant stored at 0x08C88094.
GT_FUNCTION(0x08B8C410u, get_constant_pair, DoubleWord, (Game &game)) {
    return pair(method_08C88094[0u], g_constant_pair_second);
}

} // namespace gt::game
