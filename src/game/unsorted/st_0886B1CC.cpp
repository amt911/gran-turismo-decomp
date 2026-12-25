// Structured rewrites of functions from 0886B1CC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Destructor step of a node whose own vtable is `own_vtable`: destroys the next node (word +0x10, passing it the link word +0xC),
// clears both words, sets the base vtable and goes on to 0x08B64654.
static void destroy_node_309(Runtime &rt, AllegrexContext &ctx, u32 own_vtable) {
    const u32 node = argument(ctx, 0);
    const u32 link = node + 0xCu;
    const u32 base_vtable = 0x08CBF428u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, node, own_vtable);
        const u32 next = word(rt, link + 4u);
        if (next != 0u) {
            call_virtual(rt, ctx, next, 0u, {next, word(rt, link)});
            put(rt, link + 4u, 0u);
            put(rt, link, 0u);
        }
        put(rt, node, base_vtable);
    }
    give(ctx, base_vtable);
    tail_call(ctx, 0x08B64654u, {node});
}

} // namespace

// (object, -, source): when the source's tag is 0x45534947, reads three values out of it through streams and hands them to
// 0x0886B1AC(object, second, first, third). Returns 1 when the tag matched, else 0.
void func_0886B1CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08AC2690u, {source}) != 0x45534947u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_stream = frame.at(0x8u);
    call(rt, ctx, 0x08AC2730u, {second_stream, source, 0u, 0u});
    const u32 second = call(rt, ctx, 0x08AC28B8u, {second_stream});
    call(rt, ctx, 0x08AC26DCu, {second_stream});
    const u32 first_stream = frame.at(0x4u);
    call(rt, ctx, 0x08AC2730u, {first_stream, source, 1u});
    const u32 first = call(rt, ctx, 0x08AC2900u, {first_stream});
    call(rt, ctx, 0x08AC26DCu, {first_stream});
    const u32 third_stream = frame.at(0x0u);
    call(rt, ctx, 0x08AC2730u, {third_stream, source, 2u});
    const u32 third = call(rt, ctx, 0x08AC2900u, {third_stream});
    call(rt, ctx, 0x08AC26DCu, {third_stream});
    call(rt, ctx, 0x0886B1ACu, {object, second, first, third});
    give(ctx, 1u);
}

// Under the lock, advances the ring of four 12-byte queues at 0x08CE2E58 (index at +0x30): empties the next queue, calling
// slot 4 of each node's object, then stores the new index and unlocks.
void func_0886B600(Runtime &rt, AllegrexContext &ctx) {
    const u32 lock = 0x08CE2E30u;
    const u32 queues = 0x08CE2E58u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        const s32 next = signed_of(word(rt, queues + 0x30u) + 1u) % 4;
        const u32 queue = queues + static_cast<u32>(next) * 12u;
        for (u32 node = word(rt, queue + 4u); node != 0u; node = word(rt, queue + 4u)) {
            const u32 object = word(rt, node);
            call(rt, ctx, 0x08B1FC48u, {queue, node});
            if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
        }
        const s32 index = signed_of(word(rt, queues + 0x30u) + 1u) % 4;
        put(rt, queues + 0x30u, static_cast<u32>(index));
    }
    give(ctx, queues);
    tail_call(ctx, guest::heap_unlock, {lock});
}

// (object): for each of its items (count from 0x0886B2E0), takes part 5 of the item and calls 0x0886F89C(part, 0.0f); then goes
// on to 0x0886B1A0(object, count).
void func_0886BC7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    s32 count;
    {
        GuestFrame frame(ctx, 0x10u);
        count = signed_of(call(rt, ctx, 0x0886B2E0u, {object}));
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                const u32 item = call(rt, ctx, 0x0886BC5Cu, {object, static_cast<u32>(index)});
                if (item == 0u) continue;
                const u32 part = call(rt, ctx, 0x0886A9A0u, {item, 5u});
                if (part != 0u) call(rt, ctx, 0x0886F89Cu, {part}, {0.0f});
            }
        }
    }
    if (count > 0) {
        tail_call(ctx, 0x0886B1A0u, {object, static_cast<u32>(count)});
    } else {
        tail_call(ctx, 0x0886B1A0u, {object});
    }
}

// (list owner, name): walks the list at owner[1][1] (node: object, -, next) and removes with 0x0886AB7C every object, or, when a
// name is given, only those whose name (virtual +0xC) 0x08B7B8C4 reports equal (answer 0). Returns 0.
void func_0886BF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, word(rt, owner + 4u) + 4u);
    while (node != 0u) {
        const u32 object = word(rt, node);
        const u32 next = word(rt, node + 8u);
        bool remove = true;
        if (name != 0u) {
            const u32 own_name = call_virtual(rt, ctx, object, 0xCu, {object});
            remove = call(rt, ctx, 0x08B7B8C4u, {own_name, name}) == 0u;
        }
        if (remove) call(rt, ctx, 0x0886AB7Cu, {object});
        node = next;
    }
    give(ctx, 0u);
}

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

// (object, a1, node): unless 0x0886B1CC handles the node, applies it by tag: 'LITD' / 'LITS' / 'LITV' / 'LITA' read a selector and
// three floats and pass them on for the data after 0x0886AFA8's answer; 'ANIM' runs on the object's part 5.
void func_0886E0E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (call(rt, ctx, 0x0886B1CCu, {word(rt, object + 0x1Cu), context, node}) != 0u) return;
    const u32 target = call(rt, ctx, 0x0886AFA8u, {word(rt, object + 0x1Cu)}) + 4u;
    put(rt, frame.at(0x4Cu), 0u);
    const u32 tag = call(rt, ctx, 0x08AC2690u, {node});
    const u32 values = frame.at(0x40u);
    if (tag == 0x4C495444u) {  // LITD
        if (read_children_309(rt, ctx, node, frame.at(0x1Cu), values) == 0u) call(rt, ctx, 0x0887CAA0u, {target, values});
    } else if (tag > 0x4C495444u) {
        if (tag == 0x4C495453u) {  // LITS
            if (read_children_309(rt, ctx, node, frame.at(0x2Cu), values) == 0u) call(rt, ctx, 0x0887CAC8u, {target, values});
        } else if (tag == 0x4C495456u) {  // LITV
            if (read_children_309(rt, ctx, node, frame.at(0x3Cu), values) == 0u) {
                call(rt, ctx, 0x0887CA78u, {target, values});
            } else {
                call(rt, ctx, 0x0887C930u, {target, values});
            }
        } else {
            give(ctx, 0x4C495456u);
        }
    } else if (tag == 0x414E494Du) {  // ANIM
        const u32 part = call(rt, ctx, 0x0886A9A0u, {object, 5u});
        if (part == 0u) return;
        const u32 settings = frame.at(0x50u);
        const u32 flags = with_bit_field(word(rt, settings), 2u, 5u, 3u);
        put(rt, settings, flags);
        give(ctx, flags);
        call(rt, ctx, 0x0886F854u, {settings, context, node});
        call(rt, ctx, 0x0886F894u, {part, settings});
    } else if (tag == 0x4C495441u) {  // LITA
        if (read_children_309(rt, ctx, node, frame.at(0x0Cu), values) == 0u) call(rt, ctx, 0x0887C90Cu, {target, values});
    } else {
        give(ctx, 0x4C495441u);
    }
}

// (owner, flag, object): after 0x0886A8B8, unless the flag is set, drops the child at owner[0x70][0x78] and, given an object, puts
// the one its virtual +0x18 makes there and binds it to the owner.
void func_0886E9FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    u32 bound;
    u32 vtable;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0886A8B8u, {owner, flag, object});
        if (flag != 0u) return;
        const u32 old_child = word(rt, word(rt, owner + 0x70u) + 0x78u);
        give(ctx, old_child);
        if (old_child != 0u) {
            call_virtual(rt, ctx, old_child, 0x2Cu, {old_child});
            const u32 holder = word(rt, owner + 0x70u);
            put(rt, holder + 0x78u, 0u);
            give(ctx, holder);
        }
        if (object == 0u) return;
        const u32 slot_holder = word(rt, owner + 0x70u);
        const u32 created = call_virtual(rt, ctx, object, 0x18u, {object});
        put(rt, slot_holder + 0x78u, created);
        const u32 holder = word(rt, owner + 0x70u);
        const u32 child = word(rt, holder + 0x78u);
        if (child == 0u) {
            give(ctx, holder);
            return;
        }
        const u32 attach = word(rt, word(rt, child) + 8u);
        const u32 argument_12 = call(rt, ctx, 0x0887BD94u, {0x12u});
        call_pointer(rt, ctx, attach, {child, argument_12});
        const u32 attached = word(rt, word(rt, owner + 0x70u) + 0x78u);
        call_virtual(rt, ctx, attached, 0x14u, {attached, owner});
        const u32 current_holder = word(rt, owner + 0x70u);
        const u32 named = word(rt, current_holder + 0x78u);
        call_virtual(rt, ctx, named, 0x18u, {named, 0x08B95638u, current_holder});
        bound = word(rt, word(rt, owner + 0x70u) + 0x78u);
        vtable = word(rt, bound);
    }
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x28u), {bound});
}

// (node): destructor step of the node class with vtable 0x08CBF8E0.
void func_0886F9B4(Runtime &rt, AllegrexContext &ctx) {
    destroy_node_309(rt, ctx, 0x08CBF8E0u);
}

// (node): destructor step of the node class with vtable 0x08CBF840.
void func_0886FB60(Runtime &rt, AllegrexContext &ctx) {
    destroy_node_309(rt, ctx, 0x08CBF840u);
}

// (node): destructor step of the node class with vtable 0x08CBF868.
void func_0886FD0C(Runtime &rt, AllegrexContext &ctx) {
    destroy_node_309(rt, ctx, 0x08CBF868u);
}

// (node): destructor step of the node class with vtable 0x08CBF890.
void func_0886FEB8(Runtime &rt, AllegrexContext &ctx) {
    destroy_node_309(rt, ctx, 0x08CBF890u);
}

// (node): destructor step of the node class with vtable 0x08CBF8B8.
void func_08870064(Runtime &rt, AllegrexContext &ctx) {
    destroy_node_309(rt, ctx, 0x08CBF8B8u);
}

} // namespace st_0886B1CC
} // namespace gt::game

GT_DECOMP(0x0886B1CCu, gt::game::st_0886B1CC::func_0886B1CC, gt::ReturnKind::Word);
GT_DECOMP(0x0886B600u, gt::game::st_0886B1CC::func_0886B600, gt::ReturnKind::Word);
GT_DECOMP(0x0886BC7Cu, gt::game::st_0886B1CC::func_0886BC7C, gt::ReturnKind::Word);
GT_DECOMP(0x0886BF44u, gt::game::st_0886B1CC::func_0886BF44, gt::ReturnKind::Word);
GT_DECOMP(0x0886C798u, gt::game::st_0886B1CC::func_0886C798, gt::ReturnKind::Word);
GT_DECOMP(0x0886E0E0u, gt::game::st_0886B1CC::func_0886E0E0, gt::ReturnKind::Word);
GT_DECOMP(0x0886E9FCu, gt::game::st_0886B1CC::func_0886E9FC, gt::ReturnKind::Word);
GT_DECOMP(0x0886F9B4u, gt::game::st_0886B1CC::func_0886F9B4, gt::ReturnKind::Word);
GT_DECOMP(0x0886FB60u, gt::game::st_0886B1CC::func_0886FB60, gt::ReturnKind::Word);
GT_DECOMP(0x0886FD0Cu, gt::game::st_0886B1CC::func_0886FD0C, gt::ReturnKind::Word);
GT_DECOMP(0x0886FEB8u, gt::game::st_0886B1CC::func_0886FEB8, gt::ReturnKind::Word);
GT_DECOMP(0x08870064u, gt::game::st_0886B1CC::func_08870064, gt::ReturnKind::Word);
