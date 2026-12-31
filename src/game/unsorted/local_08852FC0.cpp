// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, field - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

} // namespace

// With a positive `count`, stores what the method at +0x3C of the object in `holder` returns as the halfword at +0x10A
// of the selected block; otherwise makes `text` an integer object of that halfword. `source` locates the block.
GT_FUNCTION(0x08852FC0u, mCarParameter_Gear1st, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08852FC0_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_08852FC0_block> block = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->gear_1st;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        block->gear_1st = value;
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const u32 value = Ptr<Object_08852FC0_given_v2>(get_selected_parameter_block(game, container))->f10A;
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (text != address_of(temporary)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Destructor: stores the vtable at +0 of `self`, releases the strings at +0x14, +0x10, +0xC and destroys the base.
GT_FUNCTION(0x089CC59Cu, destroy_three_strings, Word, (Game &game, Ptr<Object_089CBF70> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08989264_table>(methods_08CCF240);
    release_string(game, self->text);
    release_string(game, self->f10);
    release_string(game, self->string);
    return func_08A5BB5C(game, pointer_cast<u32>(self));
}

// Calls the member function pointer at `member` on the object mEngineSound_holder_from answers from `source` (it fills a
// string) and assigns the string to `destination`.
GT_FUNCTION(0x08C19A58u, assign_member_string_result, Word, (Game &game, u32 destination, u32 source, u32, u32, Ptr<Object_08C19A58_4> member)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, built, 8u);
    GT_LOCAL(u32, copy, 0xCu);

    const u32 adjust = member->adjust;
    const u32 function = member->function;
    mEngineSound_holder_from(game, &holder, source);
    const u32 base = holder;
    const Ptr<Object_08C19A58_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    high_word_before(game, base);
    u32 target = function;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08C19A58_entry> entry = object->f0 + function;
        low_word_before(game, entry);
        target = entry->target;
    }
    call_address(game, target, {address_of(built), object});
    StringObject_make(game, &copy, &built);
    if (destination != address_of(copy)) gt_core_holder_reset(game, destination, copy);
    gt_core_holder_destroy(game, &copy);
    release_string(game, built);
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
