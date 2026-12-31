// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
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

struct ChildWalk {
    u32 container_null;  // reported when this->+0x14 (the node the walk belongs to) is null
    u32 child_null;      // reported when a walked node's +0x14 attribute is null
    u32 output_null;     // reported when the lookup func_08A7C0E0 answers no object
    u32 wrapper_null;    // reported when the wrapper build_named_value_wrapper answers no object
    u32 separator;       // the separator build_qualified_path joins the path with
    // The frame slots the original keeps its temporaries in (the two functions allocate the same 0x90 frame but do not
    // assign the slots alike), so each twin keeps its own layout.
    u32 path1;      // the walked node's path (released at the very end)
    u32 held;       // func_08A7C0E0's output object
    u32 path2;      // the child's path
    u32 output;     // resolve_symbol_path's output object
    u32 cursor;     // the converted child path func_08A5D444 / func_08A9032C take
    u32 alternate;  // build_named_value_wrapper's wrapper output
    u32 key;        // the word handed to func_08A7C0E0
};

void release_string(Game &game, u32 slot, u32 scratch) {
    const u32 pointer = word(game, slot);
    const u32 block = pointer - 0xCu;
    if (block == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

void walk_children(Game &game, u32 self, u32 visitor, const Frame &frame, const ChildWalk &k) {
    u32 node = word(game, self + 0x14u);
    if (node == 0u) (void)gt_core_null_object_check(game);
    // The walked node's own path, handed to the visitor's "begin" call; the converted temporary is destroyed at once.
    build_qualified_path(game, frame.at(k.path1), node, 0u, k.separator);
    func_08A76724(game, frame.at(0x34u), frame.at(k.path1));
    func_08A8DB8C(game, visitor, frame.at(0x34u));
    destroy_symbol_vector(game, frame.at(0x34u));
    // The child list: a sentinel node in the frame (word 0 = next, +4 = previous, +8 / +0xC = the sentinel itself for the
    // iterator's end), filled by insert_entries_under_lock through the handle at frame +0x40.
    node = word(game, self + 0x14u);
    const u32 sentinel = frame.at(0x44u);
    put(game, frame.at(0x54u), 0u);
    put(game, sentinel, 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x4Cu), sentinel);
    put(game, frame.at(0x50u), sentinel);
    if (node == 0u) (void)gt_core_null_object_check(game);
    insert_entries_under_lock(game, node, frame.at(0x40u));
    u32 current = word(game, frame.at(0x4Cu));
    while (current != sentinel) {
        const u32 attribute = word(game, current + 0x14u);
        if (attribute == 0u) (void)gt_core_null_object_check(game);
        // The node's owner: the object at attribute + 0x10, real only when its own +4 word is set.
        const u32 holder = word(game, attribute + 0x10u);
        if (holder != 0u && word(game, holder + 4u) != 0u) {
            if (holder == word(game, self + 0x14u)) {
                // One of the walked node's own: handed straight to the visitor's slot 0x28 (a0 = the child).
                call_virtual(game, attribute, 0x28u, {attribute, visitor});
            } else {
                put(game, frame.at(k.key), holder);
                func_08A7C0E0(game, frame.at(k.held), frame.at(k.key));
                const u32 output = word(game, frame.at(k.held));
                if (output == 0u) (void)gt_core_null_object_check(game);
                // The lookup's object gets its own path, then resolve_symbol_path applies the visitor to it.
                build_qualified_path(game, frame.at(k.path2), output, 0u, k.separator);
                func_08A76724(game, frame.at(0x28u), frame.at(k.path2));
                resolve_symbol_path(game, frame.at(k.output), visitor, frame.at(0x28u));
                destroy_symbol_vector(game, frame.at(0x28u));
                if (word(game, frame.at(k.output)) == 0u) {
                    // The direct application answered nothing: wrap the object (func_08A7BCC0 + build_named_value_wrapper) and call
                    // its slot 0x28, then destroy the wrapper.
                    const u32 again = word(game, frame.at(k.held));
                    if (again == 0u) (void)gt_core_null_object_check(game);
                    const u32 converted = func_08A7BCC0(game, again);
                    build_named_value_wrapper(game, frame.at(k.alternate), converted, frame.at(k.held));
                    const u32 wrapped = word(game, frame.at(k.alternate));
                    if (wrapped == 0u) (void)gt_core_null_object_check(game);
                    call_virtual(game, wrapped, 0x28u, {wrapped, visitor});
                    gt_core_holder_destroy(game, frame.at(k.alternate));
                }
                // The child's path goes through func_08A76724, then func_08A5D444 + func_08A9032C; the temporaries and
                // the string are released.
                func_08A76724(game, frame.at(k.cursor), frame.at(k.path2));
                const u32 child = word(game, current + 0x14u);
                if (child == 0u) (void)gt_core_null_object_check(game);
                const u32 converted_child = func_08A5D444(game, child);
                func_08A9032C(game, visitor, frame.at(k.cursor), converted_child, current + 0x10u);
                destroy_symbol_vector(game, frame.at(k.cursor));
                gt_core_holder_destroy(game, frame.at(k.output));
                release_string(game, frame.at(k.path2), frame.at(1u));
                gt_core_holder_destroy(game, frame.at(k.held));
            }
        }
        current = tree_increment(game, current);
    }
    func_08A8C1C4(game, visitor);
    erase_subtree(game, frame.at(0x40u), word(game, frame.at(0x48u)));
    release_string(game, frame.at(k.path1), frame.at(0u));
}

} // namespace

// 0x08A192D4 — the walk of the children of self->+0x14 for the visitor visitor.
// 0x08A7B8C8 — the same body with its own constants (and its own frame slots).
GT_FUNCTION(0x08A7B8C8u, Class_08CD40C8_visit_children, Void, (Game &game, Ptr<Object_08A7B42C> self, Ptr<Object_08A192D4_1> visitor)) {
    Frame frame(game, 0x90u);
    walk_children(game, self, visitor, frame, {text_08CB12B8, text_08CB1304, text_08CB12B8, text_08CB130C, text_08CB1300, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x18u, 4u});
}

} // namespace gt::game
