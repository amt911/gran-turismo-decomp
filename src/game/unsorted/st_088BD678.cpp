// Structured rewrites of functions from 088BD678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float-returning leaf: when 088BBC40(x) holds it tail-calls 088BD574(x), otherwise returns 0.0.
GT_FUNCTION(0x088BD678u, Class_08CC3288_get_braking_distance_if_held, Float, (Game &game, Ptr<u32>, Ptr<Object_088BBC40> x)) {
    GT_FRAME(0x10u);
    const u32 held = query_object_with_entry_byte(game, x);
    frame.close();
    return held != 0u ? get_braking_distance(game, x) : 0.0f;
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Tail-calls 088C35F0(1, 0xFFFF).
GT_FUNCTION(0x088C36D8u, func_088C36D8, Word, (Game &game)) {
    return init_global_statics(game, 1u, 0xFFFFu);
}

// Tail-calls 088C4910(1, 0xFFFF).
GT_FUNCTION(0x088C49E4u, func_088C49E4, Word, (Game &game)) {
    return run_guarded_static_init(game, 1u, 0xFFFFu);
}

// Tail-calls 088C4BA4(self, 50) when the byte at +3 of the object at self->+8 is 2 and the byte at +0x96 of self->+0x18
// is set, else 088C4BA4(self, 0).
GT_FUNCTION(0x088C4D28u, pass_fifty_or_zero, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const s32 kind = self->f4.scale_object->category;
    u32 amount = 0u;
    if (kind == 2) {
        if (self->point->table_index != 0u) amount = 50u;
    }
    func_088C4BA4(game, self, amount);
}

// Returns the word at the object stored at *(self+0x10)+4*index, i.e. *(*(self+0x10)+4*index).
GT_FUNCTION(0x088C547Cu, func_088C547C, Word, (Game &game, Ptr<Object_088C541C> self, u32 index)) {
    const Ptr<Object_088C547C_entry> entry = self->array[index];
    return entry->f0;
}

// Returns the word at *(self+0x10)+4*index plus 0x40.
GT_FUNCTION(0x088C5494u, func_088C5494, Word, (Game &game, Ptr<Object_088C541C> self, u32 index)) {
    return self->array[index] + 0x40u;
}

// Calls 088C541C(self, 4); returns 0 when it returns null, else the word it points to minus 6 when that word is 7 or more.
GT_FUNCTION(0x088C55C4u, get_extra_row_count, Word, (Game &game, Ptr<Object_088C541C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088C55C4_result_v2> result = get_array_element(game, self, 4u);
    if (result == 0u) {
        return 0u;
    }
    const u32 value = result->f0;
    if (static_cast<s32>(value) < 7) {
        return 0u;
    }
    return value - 6u;
}

// Tail-calls 088C7C40(0, 0xFFFF).
GT_FUNCTION(0x088C7D38u, func_088C7D38, Word, (Game &game)) {
    return init_or_destroy_static_table(game, 0u, 0xFFFFu);
}

// Tail-calls 088C7C40(1, 0xFFFF).
GT_FUNCTION(0x088C7D44u, func_088C7D44, Word, (Game &game)) {
    return init_or_destroy_static_table(game, 1u, 0xFFFFu);
}

// Tail-calls 088C97DC(0, 0xFFFF).
GT_FUNCTION(0x088C98D8u, func_088C98D8, Word, (Game &game)) {
    return init_or_destroy_global_mutex(game, 0u, 0xFFFFu);
}

} // namespace gt::game
