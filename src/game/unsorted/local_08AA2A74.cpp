// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 checked_holder(Game &game, u32 holder, u32 message) {
    if (holder == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    return holder;
}

} // namespace

// func_08AA2A74 / func_08AA2AB8(this): the holder this[0] (checked), then its vtable method at offset 0x38 / 0x34 called with self = holder; v0 = its result.
GT_FUNCTION(0x08AA2A74u, func_08AA2A74, Word, (Game &game, Ptr<Object_08AA2A74> self)) {
    const Ptr<Object_08AA2A74_holder> holder = checked_holder(game, self->f0, text_08CB2B50);
    const u32 method = holder->method_table->f38;
    GT_FRAME(0x10u);
    return call_pointer(game, method, {holder}).v0;
}

GT_FUNCTION(0x08AA2AB8u, func_08AA2AB8, Word, (Game &game, Ptr<Object_08AA2AB8> self)) {
    const Ptr<Object_08AA2AB8_holder> holder = checked_holder(game, self->f0, text_08CB2B50);
    const u32 method = holder->method_table->f34;
    GT_FRAME(0x10u);
    return call_pointer(game, method, {holder}).v0;
}

// Class_08CD4168_has_nonzero_record_word(this) -> whether the record this[2] has a nonzero word at +0x50 (a null record calls gt_core_null_object_check first).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a zero word at +0x50 (v0 = 0), and a null record (the assert call, then the load goes on).
GT_FUNCTION(0x08C2822Cu, Class_08CD4168_has_nonzero_record_word, Word, (Game &game, Ptr<Object_08C2822C> self)) {
    const Ptr<Object_08C2822C_record> record = checked_holder(game, self->member, text_08CB14E0);
    return record->record_word != 0u ? 1u : 0u;
}

} // namespace gt::game
