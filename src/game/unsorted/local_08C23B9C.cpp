// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Number of 0xC-byte records between two pointers (exact division by 0xC, as the compiler open-coded it).
u32 record_count(u32 begin, u32 end) {
    return static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0xAAAAAAABu;
}
// Resets the holder at +8 of each record of `list` from the array of words at `destination`; the list is read again after each reset.
void assign_records(Game &game, u32 list, u32 begin, u32 end, u32 destination) {
    u32 offset = 0u;
    for (u32 index = 0u; index < record_count(begin, end); ++index) {
        const u32 field = begin + offset + 8u;
        offset += 0xCu;
        if (field != destination) {
            gt_core_holder_reset(game, field, word(game, destination));
            end = word(game, list + 4u);
            begin = word(game, list);
        }
        destination += 4u;
    }
}

} // namespace

// Builds a new 0x34-byte node from the object's member at +8, copies the two record lists of it (at +0x24 and +0x18) into the
// target's arrays, and registers a derived 0x1C-byte holder with the target.
GT_FUNCTION(0x08C23B9Cu, Class_08CD2EF8_make_method_object, Word, (Game &game, Ptr<Object_08A61EDC> self, Ptr<Object_08A61584> target)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08A61584_1, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<Object_08A5D7F0_1> owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<hCode> node = allocate_memory(game, 0x34u, 4u);
    hCode_construct(game, node, owner);
    local_C = node;
    func_08A90470(game, &local_1C, address_of(local_C));
    u32 holder = local_1C;
    if (holder == 0u) gt_core_null_object_check(game);
    u32 list = holder + 0x24u;
    Ptr<u32> destination = func_08A6159C(game, target, record_count(Ptr<Object_08C23B9C_holder>(holder)->f24.f0, Ptr<Object_08C23B9C_list>(list)->f4));
    assign_records(game, list, Ptr<Object_08C23B9C_holder>(holder)->f24.f0, Ptr<Object_08C23B9C_list>(list)->f4, destination);
    holder = local_1C;
    if (holder == 0u) gt_core_null_object_check(game);
    list = holder + 0x18u;
    destination = func_08A6159C(game, target, record_count(Ptr<Object_08C23B9C_holder_v2>(holder)->f18.f0, Ptr<Object_08C23B9C_list_v2>(list)->f4));
    assign_records(game, list, Ptr<Object_08C23B9C_holder_v2>(holder)->f18.f0, Ptr<Object_08C23B9C_list_v2>(list)->f4, destination);
    const u32 total = func_08A61624(game, target);
    holder = local_1C;
    if (holder == 0u) gt_core_null_object_check(game);
    set_weak_smart_pointer(game, holder, total);
    Symbol_copy(game, &local_14, table_method_object_symbol);
    Holder_make_empty(game, address_of(local_10));
    Symbol_copy(game, &local_0, &local_14);
    build_symbol_value_pair(game, &local_4, address_of(local_0), address_of(local_1C));
    const Ptr<hMethodObject> object = allocate_memory(game, 0x1Cu, 4u);
    hMethodObject_construct(game, object, &local_10, address_of(local_4));
    local_8 = object;
    Holder_copy(game, &local_18.holder, address_of(local_8));
    gt_core_holder_destroy(game, &local_4);
    Symbol_release(game, &local_0);
    func_08A61584(game, target, &local_18);
    gt_core_holder_destroy(game, &local_18.holder);
    gt_core_holder_destroy(game, &local_10);
    Symbol_release(game, &local_14);
    return gt_core_holder_destroy(game, &local_1C);
}

} // namespace gt::game
