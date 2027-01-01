// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Resets the string holder `destination` from `temporary` when they differ, then destroys `temporary`; returns that result.
u32 assign_and_destroy_797(Game &game, u32 destination, u32 temporary) {
    if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Fills the string holder `destination` from the object 0x08B099C8 finds for the one at 0x08CF6648, or with
// what 0x08A76AAC builds when there is none.
GT_FUNCTION(0x08A2F3FCu, MPDINetwork_getNP, Word, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 owner = func_08B099C8(game, g_pdi_network);
    if (owner != 0u) {
        func_08A31D60(game);
        get_network_platform_instance(game, &local_4);
        return assign_and_destroy_797(game, destination, address_of(local_4));
    }
    Holder_copy_2(game, address_of(local_0), &g_empty_holder);
    return assign_and_destroy_797(game, destination, address_of(local_0));
}

// Replaces the reference stored at `destination` with the one at `source_slot`: calls its virtual +0xC to take a new one,
// then releases the previous object through virtual +4.
GT_FUNCTION(0x08BC1170u, Class_08CC4EA8_assign_cloned_reference, Word, (Game &game, u32, Ptr<Object_08BC1170_1> destination, Ptr<Object_08BC1170_2> source_slot)) {
    GT_FRAME(0x10u);
    const u32 source = source_slot->source;
    u32 value = 0u;
    if (source != 0u) value = call_virtual(game, source, 0xCu, {source, 0u}).v0;
    const u32 previous = destination->f0;
    destination->f0 = value;
    if (previous == 0u) return 0u;
    frame.close();
    return call_slot(game, previous, 4u, {previous}).v0;
}

// Destroys a counted object (a0 = this): installs the vtable 0x08CC55E0, releases the shared pointer at +0x14,
// then calls 0x08BAEF88(this) and tail-calls 0x08B64654(this).
GT_FUNCTION(0x08BD67B8u, Class_08CC55E0_destroy_and_free, Void, (Game &game, Ptr<Object_08BD6718> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC55E0;
    release_block(game, self->block);
    func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
    frame.close();
    operator_delete(game, self);
}

} // namespace gt::game
