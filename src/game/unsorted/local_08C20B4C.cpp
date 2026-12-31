// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/08C2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Finds the node for the key self[0x14] of the header at self + 8 in owner[0x3C], building it when the node holds nothing yet.
// `slots` is where this instance keeps its holders in the frame. Returns the node the caller hands on.
u32 find_or_build_node(Game &game, Frame &frame, u32 self, u32 owner, u32 slots) {
    const u32 header = self + 8u;
    const u32 count = static_cast<u32>(signed_of(word(game, header + 4u) - word(game, self + 8u)) >> 2);
    const u32 key = word(game, self + 0x14u);
    if (count < 2u) {
        const u32 node = func_08A72768(game, word(game, owner + 0x3Cu), key);
        const u32 object = word(game, node);
        if (object != 0u && call_virtual(game, object, 0xF8u, {object}).v0 != 0u) return node;
        const u32 registry = word(game, owner + 0x3Cu);  // read before the next call
        copy_symbol_at_index(game, frame.at(0x20u), header, 0u);
        Holder_make_empty(game, frame.at(0x1Cu));
        Holder_make_empty(game, frame.at(0x18u));
        func_08A84910(game, frame.at(0x24u), frame.at(0x20u), frame.at(0x1Cu), frame.at(0x18u));
        const u32 built = set_frame_item(game, registry, key, frame.at(0x24u));
        gt_core_holder_destroy(game, frame.at(0x24u));
        gt_core_holder_destroy(game, frame.at(0x18u));
        gt_core_holder_destroy(game, frame.at(0x1Cu));
        Symbol_release(game, frame.at(0x20u));
        return built;
    }
    const u32 node = func_08A72780(game, word(game, owner + 0x3Cu), key);
    const u32 held = word(game, node);
    if (held != 0u && call_virtual(game, held, 0xF8u, {held}).v0 != 0u) return node;
    const u32 result = frame.at(slots);
    const u32 source = frame.at(slots + 4u);
    const u32 cursor = frame.at(slots + 8u);
    const u32 next = frame.at(slots + 0xCu);
    const u32 name = frame.at(slots + 0x10u);
    func_08A5D438(game, result);
    const u32 entry = word(game, word(game, owner + 0x34u) + 0x30u);
    u32 registry = word(game, owner + 0x3Cu);
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 found = func_08A72768(game, registry, word(game, entry + 0xCu));
    Holder_copy_3(game, source, found);
    if (word(game, source) != 0u) {
        func_08A5D438(game, cursor);
        const u32 builder = word(game, source);
        if (builder == 0u) gt_core_null_object_check(game);
        const u32 first_method = word(game, word(game, builder) + 0x18u);
        copy_symbol_at_index(game, frame.at(0x14u), header, 0u);
        call_pointer(game, first_method, {builder, cursor, frame.at(0x14u)});
        Symbol_release(game, frame.at(0x14u));
        const u32 first = word(game, cursor);
        if (first != 0u && call_virtual(game, first, 0x18u, {first}).v0 != 0u) {
            put(game, frame.at(0x40u), get_item_count_minus_one(game, header));
            Holder_copy(game, next, &g_empty_holder);
            Holder_make_empty(game, name);
            u32 current = word(game, cursor);
            if (s32_at(game, frame.at(0x40u)) >= 2) {  // read back: the calls above may have written it
                u32 index = 1u;
                for (;;) {
                    if (current == 0u) gt_core_null_object_check(game);
                    const u32 step_method = word(game, word(game, current) + 0x1Cu);
                    Holder_make_empty(game, frame.at(0x10u));
                    call_pointer(game, step_method, {current, name, frame.at(0x10u)});
                    gt_core_holder_destroy(game, frame.at(0x10u));
                    hModule_take_if_class(game, next, name);
                    const u32 child = word(game, next);
                    if (child == 0u) gt_core_null_object_check(game);
                    const u32 child_method = word(game, word(game, child) + 0x10Cu);
                    copy_symbol_at_index(game, frame.at(0xCu), header, index);
                    call_pointer(game, child_method, {child, cursor, frame.at(0xCu)});
                    Symbol_release(game, frame.at(0xCu));
                    current = word(game, cursor);
                    ++index;
                    if (current == 0u || word(game, frame.at(0x40u)) == index) break;
                }
            }
            gt_core_holder_reset(game, result, current);
            gt_core_holder_destroy(game, name);
            gt_core_holder_destroy(game, next);
        }
        gt_core_holder_destroy(game, cursor);
    }
    if (word(game, result) == 0u) {
        const u32 head = func_08A61624(game, owner);
        evaluate_path_in_scope_chain(game, frame.at(8u), head, result, header);
        gt_core_holder_destroy(game, frame.at(8u));
    }
    registry = word(game, owner + 0x3Cu);
    copy_last_symbol(game, frame.at(0u), header);
    create_module_variable(game, frame.at(4u), frame.at(0u), source, result);
    const u32 last = set_item_2(game, registry, key, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
    Symbol_release(game, frame.at(0u));
    gt_core_holder_destroy(game, source);
    gt_core_holder_destroy(game, result);
    return last;
}

} // namespace

// Finds or builds the node for the key of `self`, calls its virtual slot 0xC0 with a temporary and registers the temporary with `owner`.
GT_FUNCTION(0x08C20B4Cu, Class_08CD2E80_push_node_value, Word, (Game &game, Ptr<Object_08A67074> self, Ptr<Object_08A61584> owner)) {
    Frame frame(game, 0x80u);
    const Ptr<Object_08C20B4C_node> node = find_or_build_node(game, frame, self, owner, 0x2Cu);
    const u32 temporary = frame.at(0x28u);
    Holder_make_empty(game, temporary);
    const u32 object = node->f0;
    if (object != 0u) call_virtual(game, object, 0xC0u, {object, temporary});
    func_08A61584(game, owner, temporary);
    return gt_core_holder_destroy(game, temporary);
}

// Finds or builds the node for the key of `self` and registers it with `owner`.
GT_FUNCTION(0x08C23E60u, Class_08CD2E30_push_found_node, Word, (Game &game, Ptr<Object_08A66D6C> self, Ptr<Object_08A61584> owner)) {
    Frame frame(game, 0x80u);
    const u32 node = find_or_build_node(game, frame, self, owner, 0x28u);
    return func_08A61584(game, owner, node);
}

} // namespace gt::game
