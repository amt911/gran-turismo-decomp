// Functions that share the helpers of this file.
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys the elements of the array at `array` (begin, end, capacity end) with `destroy_range`, then frees its storage.
void release_array_350(Game &game, u32 array, void (*destroy_range)(Game &, u32, u32)) {
    destroy_range(game, word(game, array), word(game, array + 4u));
    const u32 begin = word(game, array);
    if (begin != 0u) free_memory(game, begin);
}

// Destroys an object with four arrays: sets its two tables, releases the arrays from the last to the first, then its base.
u32 destroy_four_arrays_350(Game &game, u32 object) {
    GT_FRAME(0x30u);
    put(game, object, methods_08CC9FD8);
    put(game, object + 0x38u, methods_08CCA230);
    release_array_350(game, object + 0x150u, walk_empty_loop);
    release_array_350(game, object + 0x144u, walk_empty_loop);
    release_array_350(game, object + 0x138u, func_08BEEA84);
    release_array_350(game, object + 0x12Cu, func_08BEEA84);
    return mBox_destroy_2(game, object);
}

} // namespace

// Destructor of `object`: releases its four arrays and its base.
GT_FUNCTION(0x089CB2B4u, mMBox_destroy, Word, (Game &game, Ptr<Object_08966DA4> object)) {
    return destroy_four_arrays_350(game, object);
}

// Destructor of `object`: releases its four arrays and its base.
GT_FUNCTION(0x089CB3F4u, destroy_four_arrays, Word, (Game &game, Ptr<Object_08966DA4> object)) {
    return destroy_four_arrays_350(game, object);
}

} // namespace gt::game
