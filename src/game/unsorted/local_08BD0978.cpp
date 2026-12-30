// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Looks in the owner's circular list for a node whose string equals the key. If there is one and its flag at +0x14 is set, appends a
// new item (with the given vtable) to the node's sublist; if the flag is clear, calls the described member function at once instead.
// `list_holder` points to the owner; `description` is a member function pointer (function or slot, then adjustment) applied to `object`.
void insert_into_sorted_list(Game &game, u32 vtable, u32 list_holder, u32 key_source, u32 description, u32 object) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), word(game, description));
    const u32 first_owner = word(game, list_holder);
    const u32 adjustment = word(game, description + 4u);
    if (first_owner == 0u) return;
    RecursiveLock_acquire(game, first_owner + 0x6Cu);
    const u32 owner = word(game, list_holder);
    const u32 sentinel = owner + 0x98u;
    u32 node = word(game, sentinel);
    u32 current = sentinel;
    if (node != sentinel) {
        const u32 key_text = word(game, key_source);
        while (true) {
            current = node;
            const u32 text = word(game, node + 8u);
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(0u), length);
            const u32 wanted = word(game, key_text - 0xCu);
            put(game, frame.at(4u), wanted);
            const u32 shorter = word(game, wanted < length ? frame.at(4u) : frame.at(0u));
            const u32 difference = gt_libc_memcmp(game, word(game, node + 8u), key_text, shorter);
            if (difference == 0u && length == wanted) break;
            node = word(game, current);
            current = node;
            if (node == sentinel) break;
        }
    }
    if (current != sentinel) {
        if (u8_at(game, current + 0x14u) != 0u) {
            const u32 item = static_cast<u32>(operator_new(game, 0x14u));
            put(game, item, vtable);
            const u32 list = current + 0x18u;
            put(game, item + 8u, object);
            put(game, item + 0x10u, adjustment);
            const u32 function = word(game, frame.at(0x10u));
            put(game, item + 4u, 0u);
            put(game, item + 0xCu, function);
            const u32 last = word(game, list + 4u);
            put(game, list + 4u, item);
            if (last != 0u) {
                put(game, last + 4u, item);
            } else {
                put(game, list, item);
            }
            put(game, item + 4u, 0u);
            put(game, list + 8u, word(game, list + 8u) + 1u);
        } else {
            const u32 target_object = object + static_cast<u32>(signed_of(adjustment) >> 1);
            u32 target;
            if ((adjustment & 1u) != 0u) {
                const u32 table = word(game, target_object);
                target = word(game, table + word(game, frame.at(0x10u)));
            } else {
                target = word(game, frame.at(0x10u));
            }
            call_pointer(game, target, {target_object});
        }
    }
    release_held_lock(game, list_holder);
}

} // namespace

// Adds a listener (vtable 0x08CC53F8) for the key, or calls it at once; see insert_into_sorted_list.
GT_FUNCTION(0x08BD0978u, add_listener_or_call, Void, (Game &game, Ptr<Object_08BBCFA0> list_holder, u32 key_source, u32 description, Ptr<Object_08AC032C> object)) {
    insert_into_sorted_list(game, methods_08CC53F8, list_holder, key_source, description, object);
}

// Adds a listener (vtable 0x08CC68C0) for the key, or calls it at once; see insert_into_sorted_list.
GT_FUNCTION(0x08BE191Cu, add_listener_or_call_2, Void, (Game &game, Ptr<Object_08BBCFA0> list_holder, u32 key_source, u32 description, Ptr<Object_08AC032C> object)) {
    insert_into_sorted_list(game, methods_08CC68C0, list_holder, key_source, description, object);
}

} // namespace gt::game
