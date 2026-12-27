// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of the string whose characters start at `field`; the shared empty string is left alone.
void release_string(Game &game, u32 field) {
    const u32 header = field - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, field - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

} // namespace

// With a positive `count`, stores what the method at +0x3C of the object in `holder` returns as the halfword at +0x10A
// of the selected block; otherwise makes `text` an integer object of that halfword. `source` locates the block.
GT_FUNCTION(0x08852FC0u, func_08852FC0, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08852FC0_3> holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(count) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, source);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08852FC0_block> block = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        block->f10A = value;
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, source);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 value = Ptr<Object_08852FC0_given_v2>(func_088A65E8(game, container))->f10A;
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, value);
    if (text != temporary) gt_core_holder_reset(game, text, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Destructor: stores the vtable at +0 of `self`, releases the strings at +0x14, +0x10, +0xC and destroys the base.
GT_FUNCTION(0x089CC59Cu, func_089CC59C, Word, (Game &game, Ptr<Object_089CBF70> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCF240u;
    release_string(game, self->fC.f8);
    release_string(game, self->fC.f0[1u]);
    release_string(game, self->fC.f0[0u]);
    return func_08A5BB5C(game, pointer_cast<u32>(self));
}

// Calls the member function pointer at `member` on the object func_08A23C8C answers from `source` (it fills a
// string) and assigns the string to `destination`.
GT_FUNCTION(0x08C19A58u, func_08C19A58, Word, (Game &game, u32 destination, u32 source, u32, u32, Ptr<Object_08C19A58_4> member)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    const u32 built = frame.at(8u);
    const u32 copy = frame.at(0x0Cu);

    const u32 adjust = member->f4;
    const u32 function = member->f0;
    func_08A23C8C(game, holder, source);
    const u32 base = word(game, holder);
    const Ptr<Object_08C19A58_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    high_word_before(game, base);
    u32 target = function;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08C19A58_entry> entry = object->f0 + function;
        low_word_before(game, entry);
        target = entry->f0;
    }
    call_address(game, target, {built, object});
    func_08A6D2D4(game, copy, built);
    if (destination != copy) gt_core_holder_reset(game, destination, word(game, copy));
    gt_core_holder_destroy(game, copy);
    release_string(game, word(game, built));
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
