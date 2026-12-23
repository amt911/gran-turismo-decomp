// Structured rewrites of functions from 089B34B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B34B0 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the shared string whose characters are at `text`; the last one frees its header (at text - 0xC).
// The empty string is static and left alone. `scratch` is the stack byte handed to the deallocator.
static void release_string_348(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Calls 0x08BFD1D0(node, flag byte) on every node of the list at object + 0xF4 (next link at node + 0x54).
void func_089B34B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    for (u32 node = word(rt, object + 0xF4u); node != 0u; node = word(rt, node + 0x54u)) {
        call(rt, ctx, 0x08BFD1D0u, {node, flag});
    }
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and four
// callbacks are registered on the object.
void func_089B3BB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA567Cu, frame.at(1u)});
    call(rt, ctx, method, {object, name});
    release_string_348(rt, ctx, word(rt, name), frame.at(0u));
    const u32 child = call(rt, ctx, 0x08A003B4u);
    if (child != 0u) call(rt, ctx, guest::object_retain_weak, {child});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, child);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089B4158u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA56B4u, 0x089B3DC0u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA56C0u, 0x089B3880u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA56D4u, 0x089B3CE4u});
}

// Constructor of the object: base constructor, the two vtables, an empty string at +0x118, the members at +0x11C and
// +0x120, then flag 8 of the word at +0x60.
void func_089B4098(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A02B98u, {object});
    put(rt, object, 0x08CBB320u);
    put(rt, object + 0x38u, 0x08CBB578u);
    put(rt, object + 0x118u, 0x08D74FD0u + 0xCu);
    give(ctx, 0x08CBB578u);
    call(rt, ctx, 0x08A03794u, {object + 0x11Cu, 0x08CF6ED8u});
    call(rt, ctx, 0x08B487ACu, {object + 0x120u});
    const u32 flags = word(rt, object + 0x60u) | 8u;
    put(rt, object + 0x60u, flags);
    give(ctx, flags);
}

// (owner, record): the record's virtual +8 reads through a four-word reader on the stack into a holder, which goes to the
// owner; the holder's object and a second one built by 0x089C9C34 are then set up, and both holders destroyed.
void func_089B439C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 second_holder = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 reader = frame.at(0xCu);
    call(rt, ctx, 0x08A0387Cu, {holder});
    put(rt, frame.at(0x10u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, reader, 0x08CCED90u);
    put(rt, frame.at(0x18u), holder);
    call_virtual(rt, ctx, record, 8u, {record, reader});
    const u32 text = word(rt, frame.at(0x10u));
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_348(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x089B396Cu, {owner, holder});
    call(rt, ctx, 0x08966040u, {owner, 2u});
    const u32 first = word(rt, holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5670u});
    const u32 vtable = word(rt, first);
    give(ctx, vtable);
    call(rt, ctx, word(rt, vtable + 0x12Cu), {first});
    call(rt, ctx, 0x089C9C34u, {second_holder});
    const u32 second = word(rt, second_holder);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA56DCu});
    call(rt, ctx, 0x089C8294u, {second, holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// (output string, object, container): joins the object's name plus a separator with the string at +0x130 of the
// container's entry into `output`, which is returned.
void func_089B4614(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 container = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 suffix = frame.at(4u);
    const u32 converted = frame.at(8u);
    const u32 prefix = frame.at(0xCu);
    const u32 name = call(rt, ctx, 0x08A7BDB0u, {object});
    call(rt, ctx, 0x08B85EB8u, {converted, name, frame.at(3u)});
    call(rt, ctx, 0x08B88F44u, {prefix, converted});
    call(rt, ctx, 0x08BEED1Cu, {prefix, 0x08CA573Cu, 2u});
    const u32 entry = call(rt, ctx, 0x089BD5D4u, {container});
    call(rt, ctx, 0x08B88F44u, {suffix, entry + 0x130u});
    call(rt, ctx, 0x08B89124u, {output, prefix, suffix});
    release_string_348(rt, ctx, word(rt, suffix), frame.at(2u));
    release_string_348(rt, ctx, word(rt, prefix), frame.at(1u));
    release_string_348(rt, ctx, word(rt, converted), frame.at(0u));
    give(ctx, output);
}

// (object, argument): when object + 0x124 is set, pairs the result of 0x089AAC8C(argument) with that of
// 0x089B5E10(object) through 0x089A301C. Returns the latter, or 0.
void func_089B601C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (word(rt, object + 0x124u) != 0u) {
        const u32 first = call(rt, ctx, 0x089AAC8Cu, {source});
        result = call(rt, ctx, 0x089B5E10u, {object});
        if (result != 0u) call(rt, ctx, 0x089A301Cu, {first, result});
    }
    give(ctx, result);
}

// Constructor of the object: base constructor, vtables, three empty members at +0x12C..+0x134, the state block at
// +0x138..+0x174, a 128 by 24 setup through 0x0896A9C4, then the flags at +0x110 and +0xE0.
void func_089B6698(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089A2528u, {object});
    put(rt, object, 0x08CCAC10u);
    put(rt, object + 0x38u, 0x08CCAE6Cu);
    const u32 state = object + 0x138u;
    put(rt, object + 0x120u, 0u);
    put(rt, object + 0x124u, 0u);
    put(rt, object + 0x128u, 0u);
    call(rt, ctx, 0x08A76AA0u, {object + 0x12Cu});
    call(rt, ctx, 0x08A76AA0u, {object + 0x130u});
    call(rt, ctx, 0x08A76AA0u, {object + 0x134u});
    put(rt, state + 8u, 1u);
    put8(rt, state + 0xCu, 1u);
    put(rt, state + 4u, 0u);
    put8(rt, state + 0xDu, 0u);
    put(rt, object + 0x138u, 0u);
    put(rt, object + 0x148u, 0u);
    put(rt, object + 0x150u, 0u);
    put(rt, object + 0x14Cu, 0u);
    put(rt, object + 0x168u, 0u);
    put8(rt, object + 0x15Au, 1u);
    put(rt, object + 0x154u, 0u);
    put8(rt, object + 0x158u, 0u);
    put8(rt, object + 0x159u, 0u);
    put(rt, object + 0x15Cu, 0u);
    put(rt, object + 0x160u, 0u);
    put(rt, object + 0x164u, 0u);
    put(rt, object + 0x170u, 0u);
    put(rt, object + 0x16Cu, 0u);
    put(rt, object + 0x174u, 0u);
    put_float(rt, frame.at(4u), 128.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, frame.at(4u), frame.at(0u)});
    const u32 style = word(rt, object + 0xE0u) | 0x20000u;
    const u32 flags = word(rt, object + 0x110u) & ~1u;
    put(rt, object + 0x110u, flags);
    put(rt, object + 0xE0u, style);
    put8(rt, state + 0xCu, 0u);
    give(ctx, flags);
}

// (object, request, key): adds the value 0x089B5BD8 finds for `key`, unless negative, to the member at +0x138. With a
// request, runs 0x089B7A08 and then 0x089B6E88 on it.
void func_089B7C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 value = call(rt, ctx, 0x089B5BD8u, {object, key});
        if (signed_of(value) >= 0) call(rt, ctx, 0x08B207A4u, {object + 0x138u, value});
        if (request == 0u) return;
        call(rt, ctx, 0x089B7A08u, {object, request});
    }
    tail_call(ctx, 0x089B6E88u, {object, request});
}

// (phase, priority): at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4, both on the object at
// 0x08CF4C2C. Anything else does nothing.
void func_089B88A4(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if ((phase != 0u && phase != 1u) || priority != 0xFFFFu) return;
    tail_call(ctx, phase == 1u ? 0x08B28DCCu : 0x08B28DC4u, {0x08CF4C2Cu});
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and five
// callbacks are registered on the object.
void func_089B99E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA5B6Cu, frame.at(1u)});
    call(rt, ctx, method, {object, name});
    release_string_348(rt, ctx, word(rt, name), frame.at(0u));
    const u32 child = call(rt, ctx, 0x089BA3DCu);
    if (child != 0u) call(rt, ctx, guest::object_retain_weak, {child});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, child);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089B98C8u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA5B78u, 0x089B9794u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA5B80u, 0x089B9700u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA5B88u, 0x089B9794u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA5B94u, 0x089B9700u, 0u});
}

// Applies 0x089BA708 to a pair of nodes and recurses over their children in step: the child lists start at +0x44 (next at
// +0x18), each with a head node at +0xC (next at +0x54).
void func_089BA9E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089BA708u, {node, other});
    u32 list = word(rt, node + 0x44u);
    u32 other_list = word(rt, other + 0x44u);
    while (list != 0u) {
        u32 child = word(rt, list + 0xCu);
        u32 other_child = word(rt, other_list + 0xCu);
        while (child != 0u) {
            call(rt, ctx, 0x089BA9E4u, {child, other_child});
            child = word(rt, child + 0x54u);
            other_child = word(rt, other_child + 0x54u);
        }
        list = word(rt, list + 0x18u);
        other_list = word(rt, other_list + 0x18u);
    }
}

// (value, slot, extra): when *slot holds an object, wraps `value` in a holder with 0x08A76AAC and passes it with `extra`
// to the object's virtual +0x20.
void func_089BAB88(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, slot) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0u), value);
    call(rt, ctx, 0x08A76AACu, {holder, frame.at(0u)});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CA0u});
    call_virtual(rt, ctx, object, 0x20u, {object, holder, extra});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_089B34B0
} // namespace gt::game

GT_DECOMP(0x089B34B0u, gt::game::st_089B34B0::func_089B34B0, gt::ReturnKind::Word);
GT_DECOMP(0x089B3BB0u, gt::game::st_089B34B0::func_089B3BB0, gt::ReturnKind::Word);
GT_DECOMP(0x089B4098u, gt::game::st_089B34B0::func_089B4098, gt::ReturnKind::Word);
GT_DECOMP(0x089B439Cu, gt::game::st_089B34B0::func_089B439C, gt::ReturnKind::Word);
GT_DECOMP(0x089B4614u, gt::game::st_089B34B0::func_089B4614, gt::ReturnKind::Word);
GT_DECOMP(0x089B601Cu, gt::game::st_089B34B0::func_089B601C, gt::ReturnKind::Word);
GT_DECOMP(0x089B6698u, gt::game::st_089B34B0::func_089B6698, gt::ReturnKind::Word);
GT_DECOMP(0x089B7C80u, gt::game::st_089B34B0::func_089B7C80, gt::ReturnKind::Word);
GT_DECOMP(0x089B88A4u, gt::game::st_089B34B0::func_089B88A4, gt::ReturnKind::Word);
GT_DECOMP(0x089B99E4u, gt::game::st_089B34B0::func_089B99E4, gt::ReturnKind::Word);
GT_DECOMP(0x089BA9E4u, gt::game::st_089B34B0::func_089BA9E4, gt::ReturnKind::Word);
GT_DECOMP(0x089BAB88u, gt::game::st_089B34B0::func_089BAB88, gt::ReturnKind::Word);
