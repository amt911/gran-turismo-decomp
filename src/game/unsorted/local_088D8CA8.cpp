// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 atomic_add(Game &game, u32 address, s32 delta) {
    const u32 old = word(game, address);
    put(game, address, old + static_cast<u32>(delta));
    return old;
}

} // namespace

// 0x088D8CA8 (a0 = the destination record, a1 = the source record): the record's four refcounted members. The plain
// words at +0x678 / +0x680 / +0x688 / +0x690 come from the source's +0 / +8 / +0x10 / +0x18, and the pointers at
// +0x67C / +0x684 / +0x68C / +0x694 from the source's +4 / +0xC / +0x14 / +0x1C through the counted assignment (the
// source's count raised first, the old pointer's dropped, its destructor slots 0x8 / 0xC run when its two counts
// reach zero). Then the two members at +0x698 / +0x69C... are 0x08B90024's business: the function ends with a tail
// jump to it with destination + 0x698 and source + 0x20.
GT_FUNCTION(0x088D8CA8u, copy_shared_members, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D8CA8_1> source)) {
    GT_FRAME(0x20u);
    const auto assign_ref = [&](Ptr<Object_088D8CA8_target_assign_ref> target, u32 value) {
        if (target->f0 == value) return;
        if (value != 0u) atomic_add(game, value + 4u, 1);
        const u32 previous = target->f0;
        if (previous != 0u && atomic_add(game, previous + 4u, -1) == 1u) {
            call_virtual(game, previous, 0x08u, {previous});
            if (atomic_add(game, previous + 8u, -1) == 1u) call_virtual(game, previous, 0x0Cu, {previous});
        }
        target->f0 = value;
    };
    for (unsigned index = 0u; index < 4u; ++index) {
        put(game, self + 0x678u + index * 8u, word(game, source + index * 8u));
        assign_ref(self + 0x67Cu + index * 8u, word(game, source + 4u + index * 8u));
    }
    frame.close();
    assign_shared_entry_vector(game, self + 0x698u, address_of(source->entry_vector));
}

} // namespace gt::game
