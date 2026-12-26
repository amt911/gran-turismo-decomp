// Structured rewrites of functions from 089B34B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_089B34B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B34B0;

// Calls 0x08BFD1D0(node, flag byte) on every node of the list at object + 0xF4 (next link at node + 0x54).
GT_FUNCTION(0x089B34B0u, func_089B34B0, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flag = a1 & 0xFFu;
    for (u32 node = word(game, object + 0xF4u); node != 0u; node = word(game, node + 0x54u)) {
        func_08BFD1D0(game, node, flag);
    }
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and four
// callbacks are registered on the object.
GT_FUNCTION(0x089B3BB0u, func_089B3BB0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, name, 0x08CA567Cu, frame.at(1u));
    call_address(game, method, {object, name});
    release_string_348(game.rt, game.ctx, word(game, name), frame.at(0u));
    const u32 child = func_08A003B4(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, child);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089B4158u);
    func_08B87108(game, object, 0x08CA56B4u, 0x089B3DC0u);
    func_08B87108(game, object, 0x08CA56C0u, 0x089B3880u);
    return func_08B87108(game, object, 0x08CA56D4u, 0x089B3CE4u);
}

// Constructor of the object: base constructor, the two vtables, an empty string at +0x118, the members at +0x11C and
// +0x120, then flag 8 of the word at +0x60.
GT_FUNCTION(0x089B4098u, func_089B4098, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08A02B98(game, object);
    put(game, object, 0x08CBB320u);
    put(game, object + 0x38u, 0x08CBB578u);
    put(game, object + 0x118u, 0x08D74FD0u + 0xCu);
    func_08A03794(game, object + 0x11Cu, 0x08CF6ED8u);
    func_08B487AC(game, object + 0x120u);
    const u32 flags = word(game, object + 0x60u) | 8u;
    put(game, object + 0x60u, flags);
}

// (owner, record): the record's virtual +8 reads through a four-word reader on the stack into a holder, which goes to the
// owner; the holder's object and a second one built by 0x089C9C34 are then set up, and both holders destroyed.
GT_FUNCTION(0x089B439Cu, func_089B439C, Word, (Game &game, u32 owner, u32 record)) {
    Frame frame(game, 0x40u);
    const u32 second_holder = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 reader = frame.at(0xCu);
    func_08A0387C(game, holder);
    put(game, frame.at(0x10u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, reader, 0x08CCED90u);
    put(game, frame.at(0x18u), holder);
    call_virtual(game, record, 8u, {record, reader});
    const u32 text = word(game, frame.at(0x10u));
    put(game, reader, 0x08CCD990u);
    release_string_348(game.rt, game.ctx, text, frame.at(0u));
    func_089B396C(game, owner, holder);
    func_08966040(game, owner, 2u);
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, first);
    low_word_before(game, vtable);
    call_address(game, word(game, vtable + 0x12Cu), {first});
    func_089C9C34(game, second_holder);
    const u32 second = word(game, second_holder);
    if (second == 0u) gt_core_null_object_check(game);
    func_089C8294(game, second, holder);
    gt_core_holder_destroy(game, second_holder);
    return gt_core_holder_destroy(game, holder);
}

// (output string, object, container): joins the object's name plus a separator with the string at +0x130 of the
// container's entry into `output`, which is returned.
GT_FUNCTION(0x089B4614u, func_089B4614, Void, (Game &game, u32 output, u32 object, u32 container)) {
    Frame frame(game, 0x30u);
    const u32 suffix = frame.at(4u);
    const u32 converted = frame.at(8u);
    const u32 prefix = frame.at(0xCu);
    const u32 name = func_08A7BDB0(game, object);
    func_08B85EB8(game, converted, name, frame.at(3u));
    func_08B88F44(game, prefix, converted);
    func_08BEED1C(game, prefix, 0x08CA573Cu, 2u);
    const u32 entry = func_089BD5D4(game, container);
    func_08B88F44(game, suffix, entry + 0x130u);
    func_08B89124(game, output, prefix, suffix);
    release_string_348(game.rt, game.ctx, word(game, suffix), frame.at(2u));
    release_string_348(game.rt, game.ctx, word(game, prefix), frame.at(1u));
    release_string_348(game.rt, game.ctx, word(game, converted), frame.at(0u));
}

// (object, argument): when object + 0x124 is set, pairs the result of 0x089AAC8C(argument) with that of
// 0x089B5E10(object) through 0x089A301C. Returns the latter, or 0.
GT_FUNCTION(0x089B601Cu, func_089B601C, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (word(game, object + 0x124u) != 0u) {
        const u32 first = func_089AAC8C(game, source);
        result = func_089B5E10(game, object);
        if (result != 0u) func_089A301C(game, first, result);
    }
}

// Constructor of the object: base constructor, vtables, three empty members at +0x12C..+0x134, the state block at
// +0x138..+0x174, a 128 by 24 setup through 0x0896A9C4, then the flags at +0x110 and +0xE0.
GT_FUNCTION(0x089B6698u, func_089B6698, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_089A2528(game, object);
    put(game, object, 0x08CCAC10u);
    put(game, object + 0x38u, 0x08CCAE6Cu);
    const u32 state = object + 0x138u;
    put(game, object + 0x120u, 0u);
    put(game, object + 0x124u, 0u);
    put(game, object + 0x128u, 0u);
    func_08A76AA0(game, object + 0x12Cu);
    func_08A76AA0(game, object + 0x130u);
    func_08A76AA0(game, object + 0x134u);
    put(game, state + 8u, 1u);
    put8(game, state + 0xCu, 1u);
    put(game, state + 4u, 0u);
    put8(game, state + 0xDu, 0u);
    put(game, object + 0x138u, 0u);
    put(game, object + 0x148u, 0u);
    put(game, object + 0x150u, 0u);
    put(game, object + 0x14Cu, 0u);
    put(game, object + 0x168u, 0u);
    put8(game, object + 0x15Au, 1u);
    put(game, object + 0x154u, 0u);
    put8(game, object + 0x158u, 0u);
    put8(game, object + 0x159u, 0u);
    put(game, object + 0x15Cu, 0u);
    put(game, object + 0x160u, 0u);
    put(game, object + 0x164u, 0u);
    put(game, object + 0x170u, 0u);
    put(game, object + 0x16Cu, 0u);
    put(game, object + 0x174u, 0u);
    put_float(game, frame.at(4u), 128.0f);
    put_float(game, frame.at(0u), 24.0f);
    func_0896A9C4(game, object, 0u, 0u, frame.at(4u), frame.at(0u));
    const u32 style = word(game, object + 0xE0u) | 0x20000u;
    const u32 flags = word(game, object + 0x110u) & ~1u;
    put(game, object + 0x110u, flags);
    put(game, object + 0xE0u, style);
    put8(game, state + 0xCu, 0u);
}

// (object, request, key): adds the value 0x089B5BD8 finds for `key`, unless negative, to the member at +0x138. With a
// request, runs 0x089B7A08 and then 0x089B6E88 on it.
GT_FUNCTION(0x089B7C80u, func_089B7C80, Void, (Game &game, u32 object, u32 request, u32 key)) {
    {
        Frame frame(game, 0x10u);
        const u32 value = func_089B5BD8(game, object, key);
        if (signed_of(value) >= 0) func_08B207A4(game, object + 0x138u, value);
        if (request == 0u) return;
        func_089B7A08(game, object, request);
    }
    func_089B6E88(game, object, request);
}

// (phase, priority): at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4, both on the object at
// 0x08CF4C2C. Anything else does nothing.
GT_FUNCTION(0x089B88A4u, func_089B88A4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if ((phase != 0u && phase != 1u) || priority != 0xFFFFu) return 0xFFFFu;
    return call_address(game, phase == 1u ? 0x08B28DCCu : 0x08B28DC4u, {0x08CF4C2Cu}).v0;
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and five
// callbacks are registered on the object.
GT_FUNCTION(0x089B99E4u, func_089B99E4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 name = frame.at(4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, name, 0x08CA5B6Cu, frame.at(1u));
    call_address(game, method, {object, name});
    release_string_348(game.rt, game.ctx, word(game, name), frame.at(0u));
    const u32 child = func_089BA3DC(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, child);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089B98C8u);
    func_08B8D51C(game, object, 0x08CA5B78u, 0x089B9794u, 0u);
    func_08B8D51C(game, object, 0x08CA5B80u, 0x089B9700u, 0u);
    func_08B8D51C(game, object, 0x08CA5B88u, 0x089B9794u, 0u);
    return func_08B8D51C(game, object, 0x08CA5B94u, 0x089B9700u, 0u);
}

// Applies 0x089BA708 to a pair of nodes and recurses over their children in step: the child lists start at +0x44 (next at
// +0x18), each with a head node at +0xC (next at +0x54).
GT_FUNCTION(0x089BA9E4u, func_089BA9E4, Void, (Game &game, u32 node, u32 other)) {
    Frame frame(game, 0x20u);
    func_089BA708(game, node, other);
    u32 list = word(game, node + 0x44u);
    u32 other_list = word(game, other + 0x44u);
    while (list != 0u) {
        u32 child = word(game, list + 0xCu);
        u32 other_child = word(game, other_list + 0xCu);
        while (child != 0u) {
            func_089BA9E4(game, child, other_child);
            child = word(game, child + 0x54u);
            other_child = word(game, other_child + 0x54u);
        }
        list = word(game, list + 0x18u);
        other_list = word(game, other_list + 0x18u);
    }
}

// (value, slot, extra): when *slot holds an object, wraps `value` in a holder with 0x08A76AAC and passes it with `extra`
// to the object's virtual +0x20.
GT_FUNCTION(0x089BAB88u, func_089BAB88, Word, (Game &game, u32 value, u32 slot, u32 extra)) {
    Frame frame(game, 0x20u);
    if (word(game, slot) == 0u) {
        return 0u;
    }
    const u32 holder = frame.at(4u);
    put(game, frame.at(0u), value);
    func_08A76AAC(game, holder, frame.at(0u));
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x20u, {object, holder, extra});
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
