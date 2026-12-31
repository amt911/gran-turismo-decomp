// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 object, u32 slot) {
    const u32 vtable = word(game, object);
    const u32 target = word(game, vtable + slot);
    return call_pointer(game, target, {object}).v0;
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (!own_count_down(game, object + 4u)) return;
    own_call_virtual(game, object, 8u);
    if (!own_count_down(game, object + 8u)) return;
    own_call_virtual(game, object, 0xCu);
}

} // namespace

// Class_08CC5488_destroy_and_free(self): a destructor. The vtable 0x08CC5488 goes in at +0, the member at +0x13C is released
// (reset_entries_if_held), +0x144 destroyed (release_resources_2), +0x140 released as a shared pointer; eight members (+0x110, +0xE4,
// +0xC8, +0x9C, +0x80, +0x64, +0x48, +0x1C) get the vtable 0x08CC1730 and func_08AF20E8; then the shared pointers at
// +0x18, +0x10 and +8 are released; the vtable 0x08CD7118 goes in and it tail-calls operator_delete(self).
GT_FUNCTION(0x08BD5600u, Class_08CC5488_destroy_and_free, Void, (Game &game, Ptr<Object_08BD2D60> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC5488;
        const Ptr<Object_0890153C> member = self->helper;
        if (member != 0u) reset_entries_if_held(game, member);
        release_resources_2(game, address_of(self->resources));
        Ptr<Object_08BD5600_shared> shared = self->shared_block;
        if (shared != 0u) release_shared(game, shared);
        static constexpr u32 kOffsets[8] = {0x110u, 0xE4u, 0xC8u, 0x9Cu, 0x80u, 0x64u, 0x48u, 0x1Cu};
        const u32 vtable = methods_08CC1730;
        for (const u32 offset : kOffsets) {
            put(game, self + offset, vtable);
            func_08AF20E8(game, self + offset);
        }
        shared = self->shared_c;
        if (shared != 0u) release_shared(game, shared);
        shared = self->shared_b;
        if (shared != 0u) release_shared(game, shared);
        shared = self->shared_a;
        if (shared != 0u) release_shared(game, shared);
        self->method_table = methods_08CD7118;
    }
    operator_delete(game, self);
}

} // namespace gt::game
