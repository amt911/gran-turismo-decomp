// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_counted(Game &game, u32 text, u32 slot) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
    if (count <= 0) String_free_block(game, header);
}

} // namespace

// 0x089CA288 (a0 = this, a1 = pointer to an object, a2, a3): makes a frame string from (a2, a3) (0x089C8818), a handle block from it
// (0x08A69654, 0x08A5BC20(0x38, 4), 0x08A7E914, 0x08A76AB4 into frame + 0x10, 0x08A69D68) and, between 0x089C843C(this) and 0x089C83A4(this), lets
// 0x089C9CE4(string, object) accept it: then both the object's and the member +0x3C's handles get 0x08A7CE50, the object's virtual slots 0x12C and
// 0x130 run and 0x08A7DE18(member, 0x08A7BCC0(handle)) ends. v0 = 1 when accepted, else 0.
GT_FUNCTION(0x089CA288u, load_object_from_path, Void, (Game &game, Ptr<Object_089C4FD4> self, Ptr<Object_089CA288_1> holder, u32 a2, Ptr<Object_089C8818_2> a3)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, text, 0xCu);
    GT_LOCAL(u32, handle_slot, 0x10u);
    build_full_path_with_suffix(game, address_of(text), a2, a3);
    set_interned_name(game, &local_4, address_of(text));
    const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &local_4.name);
    local_8 = block;
    Holder_copy(game, &handle_slot, address_of(local_8));
    Symbol_release(game, &local_4.name);
    push_tree_pair(game, self);
    if (load_object_from_file(game, &text, pointer_cast<Object_089C9CE4_1>(holder)) != 0u) {
        Ptr<Object_08808D54> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        define_holder_by_name(game, handle, pointer_cast<Object_08A7CE50_1>(holder));
        Ptr<Object_08808D54> member = self->f30.fC;
        if (member == 0u) gt_core_null_object_check(game);
        define_holder_by_name(game, member, pointer_cast<Object_08A7CE50_1>(&handle_slot));
        u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x12Cu, {object});
        object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x130u, {object});
        member = self->f30.fC;
        if (member == 0u) gt_core_null_object_check(game);
        handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        remove_registry_entry_by_key(game, member, func_08A7BCC0(game, handle));
    }
    pop_tree_pair(game, self);
    gt_core_holder_destroy(game, &handle_slot);
    release_counted(game, text, frame.at(0u));
}

} // namespace gt::game
