// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08809FDC and 0x0880BD5C (a0 = this): two vtable words are stored (at +0 and +0x38), the helper at `offset` is
// released through the first virtual of its vtable with the word at `offset` as its argument, both words are cleared and
// `tail` finishes with this as its only argument.
u32 release_held_then_base(Game &game, u32 self, u32 first_vtable, u32 offset, u32 second_vtable, u32 tail) {
    {
        GT_FRAME(0x10u);
        put(game, self, first_vtable);
        put(game, self + 0x38u, second_vtable);
        const u32 held = word(game, self + offset + 4u);
        if (held != 0u) {
            const u32 entry = word(game, word(game, held));
            call_pointer(game, entry, {held, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
    }
    return call_address(game, tail, {self}).v0;
}

enum class Report { Word, Float };

// object_holder = a holder whose first word is the object (reported through 0x08A5BB7C(message) when null); slot `slot` of the
// object's vtable answers, the answer is built into a stack temporary by 0x08A85B1C (word, object_holder) or 0x08A87EEC (float,
// $f12) and handed to `out` by `finish`, then the temporary is released; the asm leaves v0 = out.
void report_holder(Game &game, u32 out, u32 object_holder, u32 slot, Report reported, u32 message, u32 finish) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = word(game, object_holder);
    if (holder == 0u) gt_core_null_object_check(game);
    const GuestResult answer = call_virtual(game, holder, slot, {holder});
    if (reported == Report::Float) {
        adhoc_new_float_object(game, address_of(local_0), answer.f0);
    } else {
        adhoc_new_integer_object(game, address_of(local_0), answer.v0);
    }
    call_address(game, finish, {out, address_of(local_0)});
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0880BD5Cu, mSceneFace_destroy_2, Word, (Game &game, Ptr<mSceneFace> self)) {
    return release_held_then_base(game, self, methods_of_mSceneFace, 0xE8u, methods_08CBA380, 0x0896BC0Cu);
}

// 0x08AA22BC (a0 = out, holder = a holder): slot 0x54 of the holder's object answers a float, reported through
// 0x08A87EEC and handed to out by 0x08A76ABC; v0 = out.
GT_FUNCTION(0x08AA22BCu, assign_float_from_holder, Void, (Game &game, u32 out, u32 holder)) {
    report_holder(game, out, holder, 0x54u, Report::Float, text_08CB2B50, 0x08A76ABCu);
}

// 0x08AA2494 (a0 = out, holder = a holder): slot 0x3C answers a word, reported through 0x08A85B1C and handed to out by
// 0x08A76ABC; v0 = out.
GT_FUNCTION(0x08AA2494u, assign_integer_from_holder, Void, (Game &game, u32 out, Ptr<Object_08A85890_1> holder)) {
    report_holder(game, out, holder, 0x3Cu, Report::Word, text_08CB2B50, 0x08A76ABCu);
}

} // namespace gt::game
