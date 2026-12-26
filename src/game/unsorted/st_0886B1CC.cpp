// Structured rewrites of functions from 0886B1CC on, in address order (each was a register-style body before; same address, same behaviour).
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

// (result, output, text, count): builds a string in `result` from `text`: an empty one from 0x08C8913C, "/x" from "x", "name:..."
// from the whole text; otherwise from what 0x0886B31C answers for the character that stopped the scan. Returns `result`.
void func_0886C798(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (text == 0u) {
        call(rt, ctx, 0x08B93CD8u, {result, 0x08C8913Cu, frame.at(0x4u)});
        give(ctx, result);
        return;
    }
    s32 character = s8_at(rt, text);
    if (character == '/') {
        call(rt, ctx, 0x08B93CD8u, {result, text + 1u, frame.at(0x3u)});
        give(ctx, result);
        return;
    }
    if (character != 0) {
        u32 cursor = text;
        count = 0u;
        for (;;) {
            const u32 code = static_cast<u32>(character);
            const bool alphanumeric = code - 'a' < 26u || code - 'A' < 26u || code - '0' < 10u;
            ++count;
            if (!alphanumeric) break;
            ++cursor;
            character = s8_at(rt, cursor);  // read even when the eight characters are used up
            if (signed_of(count) >= 8 || character == 0) break;
            if (character == ':') {
                call(rt, ctx, 0x08B93CD8u, {result, text, frame.at(0x2u), count});
                give(ctx, result);
                return;
            }
        }
    }
    const u32 value = call(rt, ctx, 0x0886B31Cu, {output, output, static_cast<u32>(character), count});
    const u32 buffer = frame.at(0x8u);
    call(rt, ctx, 0x08B93CD8u, {buffer, text, frame.at(0x1u)});
    call(rt, ctx, 0x08B95484u, {result, value, buffer});
    const u32 characters = word(rt, buffer);
    const u32 header = characters - 0xCu;
    if (header != 0x08D75298u) {
        const s32 status = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (status <= 0) call(rt, ctx, 0x08B93554u, {header, frame.at(0x0u)});
    }
    give(ctx, result);
}

} // namespace st_0886B1CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886B1CC;

// Destructor step of a node whose own vtable is `own_vtable`: destroys the next node (word +0x10, passing it the link word +0xC),
// clears both words, sets the base vtable and goes on to 0x08B64654.
static void destroy_node_309(Game &game, u32 node, u32 own_vtable) {
    const u32 link = node + 0xCu;
    const u32 base_vtable = 0x08CBF428u;
    {
        Frame frame(game, 0x10u);
        put(game, node, own_vtable);
        const u32 next = word(game, link + 4u);
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, word(game, link)});
            put(game, link + 4u, 0u);
            put(game, link, 0u);
        }
        put(game, node, base_vtable);
    }
    func_08B64654(game, node);
}

// (object, -, source): when the source's tag is 0x45534947, reads three values out of it through streams and hands them to
// 0x0886B1AC(object, second, first, third). Returns 1 when the tag matched, else 0.
GT_FUNCTION(0x0886B1CCu, func_0886B1CC, Word, (Game &game, u32 object, u32, u32 source)) {
    Frame frame(game, 0x30u);
    if (func_08AC2690(game, source) != 0x45534947u) {
        return 0u;
    }
    const u32 second_stream = frame.at(0x8u);
    func_08AC2730(game, second_stream, source, 0u);
    const u32 second = func_08AC28B8(game, second_stream);
    func_08AC26DC(game);
    const u32 first_stream = frame.at(0x4u);
    func_08AC2730(game, first_stream, source, 1u);
    const u32 first = func_08AC2900(game, first_stream);
    func_08AC26DC(game);
    const u32 third_stream = frame.at(0x0u);
    func_08AC2730(game, third_stream, source, 2u);
    const u32 third = func_08AC2900(game, third_stream);
    func_08AC26DC(game);
    func_0886B1AC(game, object, second, first, third);
    return 1u;
}

// Under the lock, advances the ring of four 12-byte queues at 0x08CE2E58 (index at +0x30): empties the next queue, calling
// slot 4 of each node's object, then stores the new index and unlocks.
GT_FUNCTION(0x0886B600u, func_0886B600, Void, (Game &game)) {
    const u32 lock = 0x08CE2E30u;
    const u32 queues = 0x08CE2E58u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        const s32 next = signed_of(word(game, queues + 0x30u) + 1u) % 4;
        const u32 queue = queues + static_cast<u32>(next) * 12u;
        for (u32 node = word(game, queue + 4u); node != 0u; node = word(game, queue + 4u)) {
            const u32 object = word(game, node);
            func_08B1FC48(game, queue, node);
            if (object != 0u) call_virtual(game, object, 4u, {object});
        }
        const s32 index = signed_of(word(game, queues + 0x30u) + 1u) % 4;
        put(game, queues + 0x30u, static_cast<u32>(index));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// (object): for each of its items (count from 0x0886B2E0), takes part 5 of the item and calls 0x0886F89C(part, 0.0f); then goes
// on to 0x0886B1A0(object, count).
GT_FUNCTION(0x0886BC7Cu, func_0886BC7C, Word, (Game &game, u32 object)) {
    s32 count;
    {
        Frame frame(game, 0x10u);
        count = signed_of(func_0886B2E0(game, object));
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                const u32 item = func_0886BC5C(game, object, static_cast<u32>(index));
                if (item == 0u) continue;
                const u32 part = func_0886A9A0(game, item, 5u);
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
GT_FUNCTION(0x0886BF44u, func_0886BF44, Void, (Game &game, u32 owner, u32 name)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, word(game, owner + 4u) + 4u);
    while (node != 0u) {
        const u32 object = word(game, node);
        const u32 next = word(game, node + 8u);
        bool remove = true;
        if (name != 0u) {
            const u32 own_name = call_virtual(game, object, 0xCu, {object}).v0;
            remove = static_cast<u32>(func_08B7B8C4(game, own_name, name)) == 0u;
        }
        if (remove) func_0886AB7C(game, object);
        node = next;
    }
}

// (object, a1, node): unless 0x0886B1CC handles the node, applies it by tag: 'LITD' / 'LITS' / 'LITV' / 'LITA' read a selector and
// three floats and pass them on for the data after 0x0886AFA8's answer; 'ANIM' runs on the object's part 5.
GT_FUNCTION(0x0886E0E0u, func_0886E0E0, Void, (Game &game, u32 object, u32 context, u32 node)) {
    Frame frame(game, 0xB0u);
    if (func_0886B1CC(game, word(game, object + 0x1Cu), context, node) != 0u) return;
    const u32 target = func_0886AFA8(game, word(game, object + 0x1Cu)) + 4u;
    put(game, frame.at(0x4Cu), 0u);
    const u32 tag = func_08AC2690(game, node);
    const u32 values = frame.at(0x40u);
    if (tag == 0x4C495444u) {  // LITD
        if (read_children_309(game.rt, game.ctx, node, frame.at(0x1Cu), values) == 0u) func_0887CAA0(game, target, values);
    } else if (tag > 0x4C495444u) {
        if (tag == 0x4C495453u) {  // LITS
            if (read_children_309(game.rt, game.ctx, node, frame.at(0x2Cu), values) == 0u) func_0887CAC8(game, target, values);
        } else if (tag == 0x4C495456u) {  // LITV
            if (read_children_309(game.rt, game.ctx, node, frame.at(0x3Cu), values) == 0u) {
                func_0887CA78(game, target, values);
            } else {
                func_0887C930(game);
            }
        }
    } else if (tag == 0x414E494Du) {  // ANIM
        const u32 part = func_0886A9A0(game, object, 5u);
        if (part == 0u) return;
        const u32 settings = frame.at(0x50u);
        const u32 flags = with_bit_field(word(game, settings), 2u, 5u, 3u);
        put(game, settings, flags);
        func_0886F854(game);
        func_0886F894(game);
    } else if (tag == 0x4C495441u) {  // LITA
        if (read_children_309(game.rt, game.ctx, node, frame.at(0x0Cu), values) == 0u) func_0887C90C(game);
    }
}

// (owner, flag, object): after 0x0886A8B8, unless the flag is set, drops the child at owner[0x70][0x78] and, given an object, puts
// the one its virtual +0x18 makes there and binds it to the owner.
GT_FUNCTION(0x0886E9FCu, func_0886E9FC, Word, (Game &game, u32 owner, u32 flag, u32 object)) {
    u32 result = 0u;
    u32 bound;
    u32 vtable;
    {
        Frame frame(game, 0x10u);
        result = func_0886A8B8(game, owner, flag, object);
        if (flag != 0u) return result;
        const u32 old_child = word(game, word(game, owner + 0x70u) + 0x78u);
        result = old_child;
        if (old_child != 0u) {
            call_virtual(game, old_child, 0x2Cu, {old_child});
            const u32 holder = word(game, owner + 0x70u);
            put(game, holder + 0x78u, 0u);
            result = holder;
        }
        if (object == 0u) return result;
        const u32 slot_holder = word(game, owner + 0x70u);
        const u32 created = call_virtual(game, object, 0x18u, {object}).v0;
        put(game, slot_holder + 0x78u, created);
        const u32 holder = word(game, owner + 0x70u);
        const u32 child = word(game, holder + 0x78u);
        if (child == 0u) {
            return holder;
        }
        const u32 attach = word(game, word(game, child) + 8u);
        const u32 argument_12 = func_0887BD94(game, 0x12u);
        call_pointer(game, attach, {child, argument_12});
        const u32 attached = word(game, word(game, owner + 0x70u) + 0x78u);
        call_virtual(game, attached, 0x14u, {attached, owner});
        const u32 current_holder = word(game, owner + 0x70u);
        const u32 named = word(game, current_holder + 0x78u);
        call_virtual(game, named, 0x18u, {named, 0x08B95638u, current_holder});
        bound = word(game, word(game, owner + 0x70u) + 0x78u);
        vtable = word(game, bound);
    }
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x28u), {bound}).v0;
}

// (node): destructor step of the node class with vtable 0x08CBF8E0.
GT_FUNCTION(0x0886F9B4u, func_0886F9B4, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, 0x08CBF8E0u);
}

// (node): destructor step of the node class with vtable 0x08CBF840.
GT_FUNCTION(0x0886FB60u, func_0886FB60, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, 0x08CBF840u);
}

// (node): destructor step of the node class with vtable 0x08CBF868.
GT_FUNCTION(0x0886FD0Cu, func_0886FD0C, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, 0x08CBF868u);
}

// (node): destructor step of the node class with vtable 0x08CBF890.
GT_FUNCTION(0x0886FEB8u, func_0886FEB8, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, 0x08CBF890u);
}

// (node): destructor step of the node class with vtable 0x08CBF8B8.
GT_FUNCTION(0x08870064u, func_08870064, Void, (Game &game, u32 node)) {
    destroy_node_309(game, node, 0x08CBF8B8u);
}

} // namespace gt::game

GT_DECOMP(0x0886C798u, gt::game::st_0886B1CC::func_0886C798, gt::ReturnKind::Word);
