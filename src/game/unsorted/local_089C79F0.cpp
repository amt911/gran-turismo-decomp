// Functions that share the helpers of this file.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 pointer, u32 second) {
    const u32 control = pointer - 0xCu;
    if (control == &g_empty_string_sentinel) return;
    const u32 code = exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(code) > 0) return;
    String_free_block(game, control);
}

} // namespace

GT_FUNCTION(0x089C79F0u, register_tree_by_path, Void, (Game &game, Ptr<mManager> self, u32 flags, Ptr<Object_08808D54> tree, Ptr<u32> argument_value)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, key, 0xCu);
    const Ptr<u8> first_item = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(tree));
    String_copy(game, pointer_cast<Object_08B88F44>(&key), argument_value);
    const u32 answer = gt_libc_strlen(game, first_item);
    String_append_text(game, pointer_cast<Object_08BEED1C>(&key), first_item, answer);
    if (find_manager_record_by_key(game, self, address_of(key)) == 0u) {
        const u32 holder = frame.at(0x10u);
        func_089BAC14(game, holder);
        local_4 = tree;
        func_089BAC3C(game, &local_8, address_of(local_4));
        gt_core_holder_reset(game, holder, local_8);
        gt_core_holder_destroy(game, &local_8);
        const Ptr<Object_089C79F0_object> object = word(game, holder);
        if (object != 0u) {
            object->flags &= ~0x10u;
            if ((flags & 0x24u) == 4u) {
                GT_LOCAL(u32, local, 0x30u);
                local_2C = flags;
                const Ptr<Object_0896BF44> member = self->map.string_tree.entry.key;
                func_089BAC2C(game, address_of(local), holder);
                String_copy(game, frame.at(0x40u), &key);
                put(game, frame.at(0x44u), local_2C);
                func_089BAC2C(game, frame.at(0x48u), address_of(local));
                const u64 written = insert_string_key(game, member, frame.at(0x40u));
                put(game, frame.at(0x54u), static_cast<u32>(written >> 32));
                put(game, frame.at(0x1Cu), static_cast<u32>(written));
                put8(game, frame.at(0x20u), u8_at(game, frame.at(0x54u)));
                put(game, frame.at(0x50u), static_cast<u32>(written));
                gt_core_holder_destroy(game, frame.at(0x48u));
                release_string(game, word(game, frame.at(0x40u)), frame.at(2u));
                gt_core_holder_destroy(game, &local);
            } else {
                GT_LOCAL(u32, local, 0x28u);
                put(game, frame.at(0x24u), flags);
                const Ptr<Object_0896BF44> member = address_of(self->map);
                func_089BAC2C(game, address_of(local), holder);
                String_copy(game, frame.at(0x34u), &key);
                put(game, frame.at(0x38u), word(game, frame.at(0x24u)));
                func_089BAC2C(game, frame.at(0x3Cu), address_of(local));
                const u64 written = insert_string_key(game, member, frame.at(0x34u));
                put(game, frame.at(0x54u), static_cast<u32>(written >> 32));
                put(game, frame.at(0x14u), static_cast<u32>(written));
                put8(game, frame.at(0x18u), u8_at(game, frame.at(0x54u)));
                put(game, frame.at(0x50u), static_cast<u32>(written));
                gt_core_holder_destroy(game, frame.at(0x3Cu));
                release_string(game, word(game, frame.at(0x34u)), frame.at(1u));
                gt_core_holder_destroy(game, &local);
            }
        }
        gt_core_holder_destroy(game, holder);
    }
    String_append_text(game, pointer_cast<Object_08BEED1C>(&key), text_08CA65F0, 2u);
    Ptr<Object_089B8804> node = tree->tree_root;
    while (node != 0u) {
        Ptr<Object_08808D54> child = node->head;
        while (child != 0u) {
            register_tree_by_path(game, self, flags | 8u, child, &key);
            child = child->next_sibling;
        }
        node = node->next_node;
    }
    release_string(game, key, frame.at(0u));
}

} // namespace gt::game
