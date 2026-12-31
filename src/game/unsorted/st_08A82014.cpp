// Structured rewrites of functions from 08A82014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08A823E4 with the pointer stored at 0x08CFF4AC; leaves 0x08D00000 in v0 as the asm does.
GT_FUNCTION(0x08A82588u, hMap_fill_class, Word, (Game &game)) {
    return hMap_register_members(game, g_map_class_handle);
}

// Tail-calls 0x08A82DEC with (1, 0xFFFF).
GT_FUNCTION(0x08A82E3Cu, hLong_enlist_at_start, Word, (Game &game)) {
    return hLong_enlist_class(game, 1u, 0xFFFFu);
}

// Adds the virtual slot 0x40 of the object in `holder` (+0, checked) to the 64-bit field at self+0x18, builds a value object
// from the sum through 0x08A83160 and assigns it to `target` (a1) with holder_reset, then destroys the temporary.
GT_FUNCTION(0x08A833DCu, add_long, Word, (Game &game, Ptr<Object_08A833DC> self, u32 target, u32, Ptr<Object_08A833DC_3> holder)) {
    const u32 object = holder->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 added_low = both.v0;
    const u32 added_high = both.v1;
    const u32 sum_low = low + added_low;
    const u32 sum_high = high + added_high + (sum_low < low ? 1u : 0u);
    new_long_holder_from_words(game, &local_0, 0u, sum_low, sum_high);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Tail-calls 0x08A841F4 with the pointer stored at 0x08CFF4C8; leaves 0x08D00000 in v0 as the asm does.
GT_FUNCTION(0x08A84394u, hLong_fill_class, Word, (Game &game)) {
    return hLong_register_members(game, g_long_class_handle);
}

// Formats the 64-bit value at source+0x18 through a string stream on the stack, assigns the text to `result` (a0), releases
// the stream buffer and returns `result`.
GT_FUNCTION(0x08A843A0u, hLong_to_string, Word, (Game &game, Ptr<hLong> result, Ptr<Object_08A843A0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    append_long(game, address_of(stream), 0u, source->low_word, source->high_word);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    return result;
}

// Tail-calls 0x08A84510 with (1, 0xFFFF).
GT_FUNCTION(0x08A84560u, hLocalVariable_enlist_at_start, Word, (Game &game)) {
    return hLocalVariable_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A84B28 with the pointer stored at 0x08CFF4E4; leaves 0x08D00000 in v0 as the asm does.
GT_FUNCTION(0x08A84C80u, hLocalVariable_fill_class, Word, (Game &game)) {
    return hLocalVariable_register_members(game, g_local_variable_class_handle);
}

// Tail-calls 0x08A84D94 with (1, 0xFFFF).
GT_FUNCTION(0x08A84DE4u, hIterator_enlist_at_start, Word, (Game &game)) {
    return hIterator_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A84DF0 with the pointer stored at 0x08CFF500; leaves 0x08D00000 in v0 as the asm does.
GT_FUNCTION(0x08A84ED4u, hIterator_fill_class, Word, (Game &game)) {
    return hIterator_register_members(game, g_iterator_class_handle);
}

} // namespace gt::game
