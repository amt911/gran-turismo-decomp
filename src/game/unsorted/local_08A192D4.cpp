// Functions that share the helpers of this file.
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 owner_of(Runtime &rt, u32 member) {
    const u32 owner = word(rt, member + 0x10u);
    if (owner == 0u) return 0u;
    return word(rt, owner + 4u) != 0u ? owner : 0u;
}

u32 member_of(Game &game, u32 node) {
    const u32 member = word(game, node + 0x14u);
    if (member == 0u) gt_core_null_object_check(game);
    return member;
}

void release_string(Game &game, u32 data, u32 scratch) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    const u32 rep = data - 0xCu;
      // the compare's address is the result when nothing is dropped
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

GT_FUNCTION(0x08A192D4u, Class_08CD0618_collect_class_member_entries, Void, (Game &game, Ptr<Object_08A18E28> self, Ptr<Object_08A192D4_1> out)) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    GT_FRAME(0x90u);
    GT_LOCAL(u32, name, 0xCu);
    GT_LOCAL(Object_089E8408_current, name_vector, 0x34u);
    Ptr<Object_08808D54> klass = self->core_holder;
    if (klass == 0u) gt_core_null_object_check(game);
    build_qualified_path(game, &name, klass, 0u, text_08CA9CCC);
    func_08A76724(game, &name_vector, address_of(name));
    func_08A8DB8C(game, out, address_of(name_vector));
    destroy_symbol_vector(game, &name_vector.f0[0]);

    const u32 tree = frame.at(0x40u);
    const u32 header = frame.at(0x44u);
    klass = self->core_holder;
    put(game, frame.at(0x54u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x4Cu), header);
    put(game, frame.at(0x50u), header);
    if (klass == 0u) gt_core_null_object_check(game);
    insert_entries_under_lock(game, klass, tree);

    GT_LOCAL(u32, owner_ref, 0x10u);
    GT_LOCAL(u32, owner_slot, 8u);
    GT_LOCAL(u32, text, 0x14u);
    GT_LOCAL(u32, found, 0x18u);
    GT_LOCAL(u32, wrapper, 4u);
    GT_LOCAL(Object_089E8408_current, entry_name, 0x1Cu);
    GT_LOCAL(Object_089E8408_current, lookup_name, 0x28u);
    Ptr<Object_08A192D4_node> node = word(game, frame.at(0x4Cu));
    while (node != header) {
        Ptr<Object_08A192D4_member> member = member_of(game, node);
        const u32 first_owner = owner_of(game, member);
        const Ptr<Object_08808D54> own_class = self->core_holder;
        member = node->member;
        if (first_owner == own_class) {
            member = member_of(game, node);
            const Ptr<Object_08A192D4_table> table = member->table;
            const u32 method = table->f28;
            call_pointer(game, method, {member, out});
        } else {
            if (member == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A192D4_owner_pointer> owner_pointer = member->owner_pointer;
            if (owner_pointer != 0u && owner_pointer->f4 != 0u) {
                member = member_of(game, node);
                owner_slot = owner_of(game, member);
                func_08A7C0E0(game, &owner_ref, address_of(owner_slot));
                const Ptr<Object_08808D54> owner = owner_ref;
                if (owner == 0u) gt_core_null_object_check(game);
                build_qualified_path(game, &text, owner, 0u, text_08CA9CCC);
                func_08A76724(game, &lookup_name, address_of(text));
                resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&found), out, pointer_cast<Object_08A8CE2C_2>(&lookup_name));
                destroy_symbol_vector(game, &lookup_name.f0[0]);
                if (found == 0u) {
                    const Ptr<Object_08808D54> registered = owner_ref;
                    if (registered == 0u) gt_core_null_object_check(game);
                    const u32 owner_name = func_08A7BCC0(game, registered);
                    build_named_value_wrapper(game, address_of(wrapper), owner_name, address_of(owner_ref));
                    const Ptr<Object_08A192D4_object> object = wrapper;
                    if (object == 0u) gt_core_null_object_check(game);
                    const Ptr<Object_08A192D4_table_v2> table = object->table;
                    const u32 method = table->f28;
                    call_pointer(game, method, {object, out});
                    gt_core_holder_destroy(game, &wrapper);
                }
                func_08A76724(game, &entry_name, address_of(text));
                member = member_of(game, node);
                const u32 member_name = func_08A5D444(game, member);
                func_08A9032C(game, out, address_of(entry_name), member_name, node + 0x10u);
                destroy_symbol_vector(game, &entry_name.f0[0]);
                gt_core_holder_destroy(game, &found);
                const u32 data = text;
                const u32 rep = data - 0xCu;
                if (rep != kEmptyRep &&
                    static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                    String_free_block(game, rep);
                gt_core_holder_destroy(game, &owner_ref);
            }
        }
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }
    func_08A8C1C4(game, out);
    erase_subtree(game, tree, word(game, frame.at(0x48u)));
    release_string(game, name, frame.at(0u));
}

} // namespace gt::game
