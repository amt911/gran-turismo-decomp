// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 release, u32 free_storage, u32 empty, u32 data, u32 scratch) {
    const u32 count = data - 0xCu;
    if (count == empty) return;
    if (static_cast<s32>(call_address(game, release, {data - 4u, 0xFFFFFFFFu}).v0) <= 0)
        call_address(game, free_storage, {count, scratch});
}

} // namespace

// 0x212 (0x0883B600, a0, a1 = a count, object_holder = pointer to an object): with a positive count and an object, the object's
// virtual +0xC runs into a temporary at sp+4, which 0x08B855E0 turns into the value at sp+8; a head at 0x08D74FD0 means
// two shared temporaries need their reference counts dropped. v0 = the last call's.
GT_FUNCTION(0x0883B600u, MSpecDB_initialize, Void, (Game &game, u32, u32 count, Ptr<Object_0883B600_2> object_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = &g_empty_string_table;
    u32 argument_value = 0u;
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_0883B600_object> object = object_holder->f0;
        if (object != 0u) {
            call_pointer(game, object->method_table->fC, {address_of(local_4), object});
            String_assign(game, &local_8, &local_4);
            release_string(game, 0x08B60804u, 0x08B8542Cu, &g_empty_string_sentinel, local_4, frame.at(1u));
            argument_value = local_8;
        }
    }
    init_display_text_and_clear_registers(game, argument_value);
    release_string(game, 0x08B60804u, 0x08B8542Cu, &g_empty_string_sentinel, local_8, frame.at(0u));
}

} // namespace gt::game
