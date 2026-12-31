// Structured rewrites of functions from 0886B1CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886B1CC {

using namespace gt::game::structured;

namespace {

// Reads the four children of `node` through the 4-byte streams at `first_stream` and below: child 0 is returned, children 1-3 are
// floats stored into the three words at `values`.
static u32 read_children_309(Runtime &rt, AllegrexContext &ctx, u32 node, u32 first_stream, u32 values) {
    call(rt, ctx, 0x08AC2730u, {first_stream, node, 0u});
    const u32 selector = call(rt, ctx, 0x08AC28B8u, {first_stream});
    call(rt, ctx, 0x08AC26DCu, {first_stream});
    for (u32 index = 1u; index < 4u; ++index) {
        const u32 stream = first_stream - index * 4u;
        call(rt, ctx, 0x08AC2730u, {stream, node, index});
        put_float(rt, values + (index - 1u) * 4u, call_float(rt, ctx, 0x08AC28E8u, {stream}));
        call(rt, ctx, 0x08AC26DCu, {stream});
    }
    return selector;
}

} // namespace

} // namespace st_0886B1CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886B1CC;

// Destructor step of a node whose own vtable is `own_vtable`: destroys the next node (word +0x10, passing it the link word +0xC),
// clears both words, sets the base vtable and goes on to 0x08B64654.
static void destroy_node_309(Game &game, u32 node, u32 own_vtable) {
    const u32 link = node + 0xCu;
    const u32 base_vtable = methods_08CBF428;
    {
        GT_FRAME(0x10u);
        put(game, node, own_vtable);
        const u32 next = word(game, link + 4u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, link)});
            put(game, link + 4u, 0u);
            put(game, link, 0u);
        }
        put(game, node, base_vtable);
    }
    operator_delete(game, node);
}

// (object, -, source): when the source's tag is 0x45534947, reads three values out of it through streams and hands them to
// 0x0886B1AC(object, second, first, third). Returns 1 when the tag matched, else 0.
GT_FUNCTION(0x0886B1CCu, handle_tagged_message, Word, (Game &game, Ptr<Object_0886AF24> object, u32, u32 source)) {
    GT_FRAME(0x30u);
    if (func_08AC2690(game, source) != 0x45534947u) {
        return 0u;
    }
    GT_LOCAL(Object_08AC28B8, second_stream, 8u);
    lookup_variable_stride_entry(game, address_of(second_stream), source, 0u);
    const u32 second = func_08AC28B8(game, &second_stream);
    func_08AC26DC(game);
    GT_LOCAL(Object_08AC2900, first_stream, 4u);
    lookup_variable_stride_entry(game, address_of(first_stream), source, 1u);
    const u32 first = func_08AC2900(game, &first_stream);
    func_08AC26DC(game);
    GT_LOCAL(Object_08AC2900, third_stream, 0u);
    lookup_variable_stride_entry(game, address_of(third_stream), source, 2u);
    const u32 third = func_08AC2900(game, &third_stream);
    func_08AC26DC(game);
    invoke_callback_with_bound_argument(game, object, second, first, third);
    return 1u;
}

// Under the lock, advances the ring of four 12-byte queues at 0x08CE2E58 (index at +0x30): empties the next queue, calling
// slot 4 of each node's object, then stores the new index and unlocks.
GT_FUNCTION(0x0886B600u, flush_next_deferred_queue, Void, (Game &game)) {
    const u32 lock = &g_deferred_release_mutex;
    const Ptr<Object_0886B600_queues> queues = pointer_cast<Object_0886B600_queues>(&g_deferred_release_queues);
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        const s32 next = signed_of(queues->queue_index + 1u) % 4;
        const Ptr<Object_0886B600_queue> queue = address_of(queues->queues[next]);
        for (Ptr<Object_0886B600_node> node = queue->head; node != 0u; node = queue->head) {
            const u32 object = node->f0;
            remove_node(game, pointer_cast<Object_08B1FC48>(queue), pointer_cast<Object_08B1FC48_1>(node));
            if (object != 0u) call_virtual(game, object, 4u, {object});
        }
        const s32 index = signed_of(queues->queue_index + 1u) % 4;
        queues->queue_index = static_cast<u32>(index);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// (object): for each of its items (count from 0x0886B2E0), takes part 5 of the item and calls 0x0886F89C(part, 0.0f); then goes
// on to 0x0886B1A0(object, count).
GT_FUNCTION(0x0886BC7Cu, func_0886BC7C, Word, (Game &game, Ptr<Object_0886B1A0> object)) {
    s32 count;
    {
        GT_FRAME(0x10u);
        count = signed_of(func_0886B2E0(game, pointer_cast<Object_0886B2E0>(object)));
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                const u32 item = get_node_value_at_index_2(game, pointer_cast<Object_0886BC5C>(object), static_cast<u32>(index));
                if (item == 0u) continue;
                const u32 part = get_child(game, item, 5u);
                if (part != 0u) func_0886F89C(game);
            }
        }
    }
    if (count > 0) {
        return func_0886B1A0(game, object);
    } else {
        return func_0886B1A0(game, object);
    }
}

// (list owner, name): walks the list at owner[1][1] (node: object, -, next) and removes with 0x0886AB7C every object, or, when a
// name is given, only those whose name (virtual +0xC) 0x08B7B8C4 reports equal (answer 0). Returns 0.
GT_FUNCTION(0x0886BF44u, remove_objects_by_name, Void, (Game &game, Ptr<Object_0886AF24> owner, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    Ptr<Object_0886BF44_next> node = pointer_cast<Object_0886BF44_next>(owner->inner->next);
    while (node != 0u) {
        const Ptr<Object_0886AB7C> object = node->f0;
        const Ptr<Object_0886BF44_next> next = node->next;
        bool remove = true;
        if (name != 0u) {
            const Ptr<u8> own_name = call_virtual(game, object, 0xCu, {object}).v0;
            remove = static_cast<u32>(libc_strcasecmp(game, own_name, name)) == 0u;
        }
        if (remove) shut_down_2(game, object);
        node = next;
    }
}

// (object, a1, node): unless 0x0886B1CC handles the node, applies it by tag: 'LITD' / 'LITS' / 'LITV' / 'LITA' read a selector and
// three floats and pass them on for the data after 0x0886AFA8's answer; 'ANIM' runs on the object's part 5.
GT_FUNCTION(0x0886E0E0u, Class_08CBF770_apply_tagged_chunk, Void, (Game &game, Ptr<Object_0886DE00> object, u32 context, u32 node)) {
    GT_FRAME(0xB0u);
    if (handle_tagged_message(game, object->handler, context, node) != 0u) return;
    const u32 target = func_0886AFA8(game, pointer_cast<Object_0886AFA8>(object->handler)) + 4u;
    put(game, frame.at(0x4Cu), 0u);
    const u32 tag = func_08AC2690(game, node);
    const u32 values = frame.at(0x40u);
    if (tag == 0x4C495444u) {  // LITD
        if (read_children_309(game.rt, game.ctx, node, frame.at(0x1Cu), values) == 0u) set_second_four_floats(game, target, values);
    } else if (tag > 0x4C495444u) {
        if (tag == 0x4C495453u) {  // LITS
            if (read_children_309(game.rt, game.ctx, node, frame.at(0x2Cu), values) == 0u) set_third_four_words(game, target, values);
        } else if (tag == 0x4C495456u) {  // LITV
            if (read_children_309(game.rt, game.ctx, node, frame.at(0x3Cu), values) == 0u) {
                copy_three_words_to_member(game, target, values);
            } else {
                func_0887C930(game);
            }
        }
    } else if (tag == 0x414E494Du) {  // ANIM
        const u32 part = get_child(game, pointer_cast<Object_0886A9A0>(object), 5u);
        if (part == 0u) return;
        GT_LOCAL(u32, settings, 0x50u);
        const u32 flags = with_bit_field(settings, 2u, 5u, 3u);
        settings = flags;
        func_0886F854(game);
        func_0886F894(game);
    } else if (tag == 0x4C495441u) {  // LITA
        if (read_children_309(game.rt, game.ctx, node, frame.at(0x0Cu), values) == 0u) func_0887C90C(game);
    }
}

// (owner, flag, object): after 0x0886A8B8, unless the flag is set, drops the child at owner[0x70][0x78] and, given an object, puts
// the one its virtual +0x18 makes there and binds it to the owner.
GT_FUNCTION(0x0886E9FCu, Class_08CBF7D8_set_value_and_replace_child, Word, (Game &game, Ptr<Object_0886E980> owner, u32 flag, u32 object)) {
    u32 bound;
    u32 vtable;
    {
        GT_FRAME(0x10u);
        Ptr<Object_08872150> result = set_value_and_notify_children(game, pointer_cast<Object_0886A8B8>(owner), flag, object);
        if (flag != 0u) return result;
        const Ptr<Object_08872150> old_child = owner->child->f78;
        result = old_child;
        if (old_child != 0u) {
            call_virtual(game, old_child, 0x2Cu, {old_child});
            const Ptr<Object_08872150> holder = owner->child;
            holder->f78 = 0u;
            result = holder;
        }
        if (object == 0u) return result;
        const Ptr<Object_08872150> slot_holder = owner->child;
        const Ptr<Object_08872150> created = call_virtual(game, object, 0x18u, {object}).v0;
        slot_holder->f78 = created;
        const Ptr<Object_08872150> holder = owner->child;
        const Ptr<Object_08872150> child = holder->f78;
        if (child == 0u) {
            return holder;
        }
        const u32 attach = word(game, bits(child->position.x) + 8u);
        const u32 argument_12 = get_offset_table_value(game, 0x12u);
        call_pointer(game, attach, {child, argument_12});
        const Ptr<Object_08872150> attached = owner->child->f78;
        call_virtual(game, attached, 0x14u, {attached, owner});
        const Ptr<Object_08872150> current_holder = owner->child;
        const Ptr<Object_08872150> named = current_holder->f78;
        call_virtual(game, named, 0x18u, {named, 0x08B95638u, current_holder});
        bound = owner->child->f78;
        vtable = bits(Ptr<Object_08872150>(bound)->position.x);
    }
    low_word_before(game, vtable);
    return call_address(game, Ptr<Object_0886E9FC_vtable>(vtable)->f28, {bound}).v0;
}

// (node): destructor step of the node class with vtable 0x08CBF8E0.
GT_FUNCTION(0x0886F9B4u, Class_08CBF8E0_destroy_and_free, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, methods_08CBF8E0);
}

// (node): destructor step of the node class with vtable 0x08CBF840.
GT_FUNCTION(0x0886FB60u, Class_08CBF840_destroy_and_free, Void, (Game &game, Ptr<Object_0886F824> node)) {
    destroy_node_309(game, node, methods_08CBF840);
}

// (node): destructor step of the node class with vtable 0x08CBF868.
GT_FUNCTION(0x0886FD0Cu, Class_08CBF868_destroy_and_free, Void, (Game &game, Ptr<Object_0886F85C> node)) {
    destroy_node_309(game, node, methods_08CBF868);
}

// (node): destructor step of the node class with vtable 0x08CBF890.
GT_FUNCTION(0x0886FEB8u, Class_08CBF890_destroy_and_free, Void, (Game &game, Ptr<Object_0886FDB0> node)) {
    destroy_node_309(game, node, methods_08CBF890);
}

// (node): destructor step of the node class with vtable 0x08CBF8B8.
GT_FUNCTION(0x08870064u, Class_08CBF8B8_destroy_and_free, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, methods_08CBF8B8);
}

} // namespace gt::game

