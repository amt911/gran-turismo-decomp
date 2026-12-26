// Functions from 08A90000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Forwards with a zero second argument and the others shifted up.
GT_FUNCTION(0x08A90344u, func_08A90344, Void, (Game &game, u32 a0, u32 a1, u32 third, u32 a3)) {
    func_08A90034(game, a0, 0u, a1, third, a3);
}

GT_FUNCTION(0x08A9035Cu, func_08A9035C, Word, (Game &game)) {
    return word(game, 0x08CFF600u);
}

GT_FUNCTION(0x08A90368u, func_08A90368, Word, (Game &game)) {
    return func_08A9035C(game);
}

GT_FUNCTION(0x08A90370u, func_08A90370, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF600u, answer);
    return result;
}

GT_FUNCTION(0x08A90394u, func_08A90394, Word, (Game &game)) {
    put(game, 0x08CFF600u, 0u);
    return ((0x08CFF600u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A903A0u, func_08A903A0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF5ECu, 0x08CB1DD4u, 0x34u, 0x08A90370u, 0x08A907C0u, 0x08A90394u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A903FCu, func_08A903FC, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A90368(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A90468u, func_08A90468, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A90470u, func_08A90470, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A90478u, func_08A90478, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A90480u, func_08A90480, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

// 0x08A90488 (172 B): the release_chain shape written out. The asm leaves a1 = v (the word at sp) for the last call on
// both paths (the delay slot of `beqz v0`), so that call passes v explicitly; the branch to 0x08A5BAD8 keeps a1 = v too.
GT_FUNCTION(0x08A90488u, func_08A90488, Word, (Game &game, u32 self, u32 slot)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 s0 = word(game, slot);
    if (s0 == 0u) {
        gt_core_holder_reset(game, self, 0u);
        return 1u;
    }
    const u32 a = func_08A90368(game);
    const u32 b = gt_game_isInstanceOf(game, s0, a);
    if (b != 0u) {
        gt_core_holder_reset(game, self, word(game, slot));
        return 1u;
    }
    func_08A76AA0(game, sp);
    u32 s3 = 0u;
    const u32 v = word(game, sp);
    if (v != 0u) {
        gt_core_holder_reset(game, self, v);
        s3 = 1u;
    }
    gt_core_holder_destroy(game, sp);
    return s3;
}

GT_FUNCTION(0x08A90534u, func_08A90534, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A90488(game, self, argument_value);
}

GT_FUNCTION(0x08A90574u, func_08A90574, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08A90488(game, self, argument_value);
}

// func_08A90950(this): deleting destructor — vtable 0x08CB6C98, func_08A90888, the value +0x30, the vectors
// +0x24 and +0x18 (func_08C2AE8C, storage freed), the reference +0x14, base func_08A780B0, 52 bytes freed.
GT_FUNCTION(0x08A90950u, func_08A90950, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CB6C98u);
    Frame frame(game, 0x20u);
    (void)func_08A90888(game, self);
    (void)gt_core_holder_destroy(game, self + 48u);
    for (const auto [vector, scratch] : {std::pair{36u, 1u}, std::pair{24u, 0u}}) {
        (void)func_08C2AE8C(game, word(game, self + vector), word(game, self + vector + 4u), frame.at(scratch));
        if (const u32 data = word(game, self + vector); data != 0u)
            (void)func_08A5BC54(game, data);
    }
    if (const u32 reference = word(game, self + 20u); reference != 0u) (void)gt_core_object_release_weak(game, reference);
    (void)func_08A780B0(game, self);
    func_08A5BC54(game, self);
}

// 0x220 (0x08A90B18, a0 = object): stores the vtable 0x08CB6C98 at +0, runs 0x08A90888, destroys the member at +0x30
// and releases the two vectors at +0x24 and +0x18 (0x08C2AE8C / 0x08A5BC54), then the member at +0x14 when it is not
// null (0x08A5B930) and goes on in 0x08A780B0(object). v0 = its answer.
GT_FUNCTION(0x08A90B18u, func_08A90B18, Word, (Game &game, u32 self)) {
    // a1..a3 come in from the caller and the asm passes them on untouched wherever it does not write them.
    Frame frame(game, 0x20u);
    put(game, self, 0x08CB6C98u);
    func_08A90888(game, self);
    gt_core_holder_destroy(game, self + 0x30u);
    // Vector at +0x24 (scratch sp+1). The asm sets a1 = (end - begin) >> 2 << 2 and a2 = 4 whether or not the
    // release runs (the sll sits in the delay slot of the beqz), so both are read after the prepare call.
    const u32 first = self + 0x24u;
    func_08C2AE8C(game, word(game, first), word(game, first + 4u), frame.at(1u));
    const u32 first_begin = word(game, first);
    if (first_begin != 0u) func_08A5BC54(game, first_begin);
    // Vector at +0x18 (scratch sp+0), the same way.
    const u32 second = self + 0x18u;
    func_08C2AE8C(game, word(game, second), word(game, second + 4u), frame.at(0u));
    const u32 second_begin = word(game, second);
    if (second_begin != 0u) func_08A5BC54(game, second_begin);
    // After that the asm's a1 is second_count and a2 is 4 on both paths; a3 is still inherited.
    const u32 member = word(game, self + 0x14u);
    if (member != 0u) gt_core_object_release_weak(game, member);
    return func_08A780B0(game, self);
}

// func_08A90BF4(this, x): the smart pointer at +0x14 = x (func_08A5BA08 retains, func_08A5B930 releases).
GT_FUNCTION(0x08A90BF4u, func_08A90BF4, Void, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        if (x != 0u) (void)gt_core_object_retain_weak(game, x);
        answer = word(game, self + 0x14u);
        if (answer != 0u) (void)gt_core_object_release_weak(game, answer);
    }
    put(game, self + 0x14u, x);
}

// 0x08A90C48 (self = a0, source = a1): 0x08A782D8(self, source) then vtable 0x08CB6C98 at self+0 and +0x14 = 0. The two
// arrays source+0x18 {begin, end} and source+0x24 {begin, end} are copied into self+0x18 / self+0x24 as
// {buffer, used, buffer + bytes} with bytes = (end - begin) & ~3: 0x08A5BC20(bytes, 4) allocates and 0x08C2AED8(begin,
// end, buffer, &flag) decompresses (the flag words are the two bytes of the frame). source+0x30 is copied to self+0x30
// by 0x08AB5004.
GT_FUNCTION(0x08A90C48u, func_08A90C48, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    func_08A782D8(game, self, source);
    put(game, self, 0x08CB6C98u);
    put(game, self + 0x14u, 0u);
    const u32 first_begin = word(game, source + 0x18u), first_end = word(game, source + 0x1Cu);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    const u32 first_bytes = (first_end - first_begin) & ~3u;
    const u32 first_buffer = func_08A5BC20(game, first_bytes, 4u);
    put(game, self + 0x18u, first_buffer);
    put(game, self + 0x1Cu, first_buffer);
    put(game, self + 0x20u, first_buffer + first_bytes);
    const u32 first_used = func_08C2AED8(game, first_begin, first_end, first_buffer);
    put(game, self + 0x1Cu, first_used);
    const u32 second_begin = word(game, source + 0x24u), second_end = word(game, source + 0x28u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    const u32 second_bytes = (second_end - second_begin) & ~3u;
    const u32 second_buffer = func_08A5BC20(game, second_bytes, 4u);
    put(game, self + 0x24u, second_buffer);
    put(game, self + 0x28u, second_buffer);
    put(game, self + 0x2Cu, second_buffer + second_bytes);
    const u32 second_used = func_08C2AED8(game, second_begin, second_end, second_buffer);
    put(game, self + 0x28u, second_used);
    return func_08AB5004(game, self + 0x30u, source + 0x30u);
}

// func_08A90D6C(this, const source *s): copy constructor — base func_08A782D8, vtable 0x08CB6C98, the word
// vectors +0x18 and +0x24 copied, then +0x30 (func_08AB5004).
GT_FUNCTION(0x08A90D6Cu, func_08A90D6C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    (void)func_08A782D8(game, self, source);
    put(game, self, 0x08CB6C98u);
    put(game, self + 20u, 0u);
    {
        u32 scratch = frame.at(1u);
        const u32 to = self + 24u, from = source + 24u;
        const u32 bytes = (word(game, from + 4u) - word(game, from)) & ~3u;
        put(game, to + 4u, 0u);
        put(game, to, 0u);
        put(game, to + 8u, 0u);
        const u32 storage = func_08A5BC20(game, bytes, 4u);
        put(game, to, storage);
        put(game, to + 4u, storage);
        put(game, to + 8u, storage + bytes);
        put(game, to + 4u, func_08C2AED8(game, word(game, from), word(game, from + 4u), storage));
    }
    {
        u32 scratch = frame.at(0u);
        const u32 to = self + 36u, from = source + 36u;
        const u32 bytes = (word(game, from + 4u) - word(game, from)) & ~3u;
        put(game, to + 4u, 0u);
        put(game, to, 0u);
        put(game, to + 8u, 0u);
        const u32 storage = func_08A5BC20(game, bytes, 4u);
        put(game, to, storage);
        put(game, to + 4u, storage);
        put(game, to + 8u, storage + bytes);
        put(game, to + 4u, func_08C2AED8(game, word(game, from), word(game, from + 4u), storage));
    }
    func_08AB5004(game, self + 48u, source + 48u);
}

GT_FUNCTION(0x08A90E90u, func_08A90E90, Word, (Game &game, u32 self, u32 src)) {
    Frame frame(game, 0x10u);
    if (self != src) {
        func_08A781D4(game, self, src);
        if (self + 0x18u != src + 0x18u) {
            func_08C2B54C(game, self + 0x18u, src + 0x18u);
        }
        if (self + 0x24u != src + 0x24u) {
            func_08C2B54C(game, self + 0x24u, src + 0x24u);
        }
        if (self + 0x30u != src + 0x30u) {
            gt_core_holder_reset(game, self + 0x30u, word(game, src + 0x30u));
        }
        const u32 cur = word(game, self + 0x14u);
        if (cur != 0u) {
            gt_core_object_release_weak(game, cur);
        }
        put(game, self + 0x14u, 0u);
    }
    return self;
}

// func_08A90F2C(this = a0, value = a1): 0x08A76ACC, vtable 0x08CB6C98, +0x14/+0x18 and +0x24 (their words +0x1C/+0x20
// and +0x28/+0x2C) cleared; 0x08A5BC20(0x3C, 4) and 0x08AB50FC(value) build a value object, 0x08A5BAB8(+0x30, sp)
// assigns it to the member at +0x30 (reported through 0x08A5BB7C(0x08CB1E08) when null), whose +0x34 becomes value.
// v0 is the assignment's answer (the report's when the member was null).
GT_FUNCTION(0x08A90F2Cu, func_08A90F2C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x30u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB6C98u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    const u32 object = func_08A5BC20(game, 0x3Cu, 4u);
    func_08AB50FC(game, object);
    put(game, frame.at(0u), object);
    gt_core_holder_copy_2(game, self + 0x30u, frame.at(0u));
    const u32 member = word(game, self + 0x30u);
    if (member == 0u) (void)gt_core_null_object_check(game);
    put(game, member + 0x34u, value);
}

// func_08A90FE4(this, x): constructor — base func_08A76ACC, vtable 0x08CB6C98, two empty vectors (+0x18,
// +0x24), +0x14 cleared, +0x30 = a new 60-byte func_08AB50FC object whose +0x34 = x.
GT_FUNCTION(0x08A90FE4u, func_08A90FE4, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x30u);
    (void)func_08A76ACC(game, self);
    put(game, self, 0x08CB6C98u);
    for (const u32 at : {20u, 32u, 28u, 44u, 40u, 24u, 36u}) put(game, self + at, 0u);
    const u32 object = func_08A5BC20(game, 60u, 4u);
    (void)func_08AB50FC(game, object);
    put(game, frame.at(0u), object);
    (void)gt_core_holder_copy_2(game, self + 0x30u, frame.at(0u));
    const u32 held = word(game, self + 0x30u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    put(game, held + 0x34u, x);
}

GT_FUNCTION(0x08A91934u, func_08A91934, Word, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x10u);
    func_08A5D4A0(game, self, x);
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    return func_08A7BE18(game, object, x);
}

GT_FUNCTION(0x08A91984u, func_08A91984, Void, (Game &game, u32 self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08A5D6D0(game, self);
    (void)func_08A924F0(game, frame.at(0u), kLookupTable);
    if (self + 0x14u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A919D4u, func_08A919D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A919DCu, func_08A919DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A919E4u, func_08A919E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A919ECu, func_08A919EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A919F4u, func_08A919F4, Void, (Game &game, u32 self, u32 a1, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A5D5A0(game, self, a1);
            put(game, self, 0x08CD43D8u);
        }
    }
    func_08A92500(game, self + 0x14u, argument_value);
}

// func_08A91A38(holder *out, a, b): out wraps (func_08A5D40C) a new 24-byte func_08A919F4(a, b).
GT_FUNCTION(0x08A91A38u, func_08A91A38, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A919F4(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A5D40C(game, self, frame.at(0u));
}

// Copies self's name into `out`, collects a list for self's class (+0x14) and walks it: members owned by that class are
// applied to `out` (virtual +0x28); others with a live owner are looked up by name, applied if missing, and registered.
GT_FUNCTION(0x08A91AECu, func_08A91AEC, Void, (Game &game, u32 self, u32 out)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x80u);
    const Saved callers(game, frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u},
                                      {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {31u, 0x74u}});
    visible.set(7u, self);
    visible.set(4u, out);
    const u32 header = frame.at(0x34u);
    const u32 tree = frame.at(0x30u);
    const u32 owner_ref = frame.at(8u);
    const u32 owner_slot = frame.at(4u);
    const u32 text = frame.at(0xCu);
    const u32 found = frame.at(0x10u);
    const u32 wrapper = frame.at(0x14u);
    const u32 entry_name = frame.at(0x18u);
    const u32 lookup_name = frame.at(0x24u);

    const u32 name = func_08A5D444(game, self);
    func_08A8DB4C(game, out, name);
    const u32 klass = word(game, self + 0x14u);
    put(game, frame.at(0x44u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), header);
    put(game, frame.at(0x40u), header);
    visible.set(0u, klass);
    if (klass == 0u) gt_core_null_object_check(game);
    func_08A7D1F8(game, klass, tree);

    u32 node = word(game, frame.at(0x3Cu));
    for (;;) {
        visible.set(1u, node);
        if (node == header) break;
        u32 member = word(game, node + 0x14u);
        visible.set(0u, member);
        if (member == 0u) gt_core_null_object_check(game);
        const u32 owner_pointer = word(game, member + 0x10u);
        u32 owner_class = 0u;
        if (owner_pointer != 0u && word(game, owner_pointer + 4u) != 0u) owner_class = owner_pointer;
        const u32 own_class = word(game, self + 0x14u);
        member = word(game, node + 0x14u);
        if (owner_class == own_class) {
            if (member == 0u) gt_core_null_object_check(game);
            call_virtual(game, member, 0x28u, {member, out});
        } else {
            if (member == 0u) gt_core_null_object_check(game);
            const u32 owner = word(game, member + 0x10u);
            if (owner != 0u && word(game, owner + 4u) != 0u) {
                const u32 current = word(game, node + 0x14u);
                if (current == 0u) gt_core_null_object_check(game);
                const u32 owner_now = word(game, current + 0x10u);
                u32 owner_value = 0u;
                if (owner_now != 0u && word(game, owner_now + 4u) != 0u) owner_value = owner_now;
                put(game, owner_slot, owner_value);
                func_08A7C0E0(game, owner_ref, owner_slot);
                const u32 resolved = word(game, owner_ref);
                if (resolved == 0u) gt_core_null_object_check(game);
                func_08A7F8E8(game, text, resolved, 0u, 0x08CB1EE0u);
                func_08A76724(game, lookup_name, text);
                func_08A8CE2C(game, found, out, lookup_name);
                func_08A75A88(game, lookup_name);
                if (word(game, found) == 0u) {
                    const u32 registered = word(game, owner_ref);
                    if (registered == 0u) gt_core_null_object_check(game);
                    const u32 owner_name = func_08A7BCC0(game, registered);
                    func_08A7B544(game, wrapper, owner_name, owner_ref);
                    const u32 object = word(game, wrapper);
                    if (object == 0u) gt_core_null_object_check(game);
                    call_virtual(game, object, 0x28u, {object, out});
                    gt_core_holder_destroy(game, wrapper);
                }
                func_08A76724(game, entry_name, text);
                const u32 member_now = word(game, node + 0x14u);
                if (member_now == 0u) gt_core_null_object_check(game);
                const u32 member_name = func_08A5D444(game, member_now);
                func_08A9032C(game, out, entry_name, member_name, node + 0x10u);
                func_08A75A88(game, entry_name);
                gt_core_holder_destroy(game, found);
                const u32 data = word(game, text);
                const u32 rep = data - 0xCu;
                if (rep != 0x08D74FD0u && signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
                    func_08B8542C(game, rep);
                }
                gt_core_holder_destroy(game, owner_ref);
            }
        }
        node = func_08B5F100(game, node);
    }

    func_08A8C1BC(game, out);
    func_08C00860(game, tree, word(game, frame.at(0x38u)));
}

// func_08A7B604 with other constants:
GT_FUNCTION(0x08A91E1Cu, func_08A91E1C, Word, (Game &game, u32 a0, u32, u32 a2)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0 + 0x14u;
        u32 slot = frame.at(0x0u);
        u32 key = a2;
        func_08A92548(game, slot, key);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A91E60 (a0 = self, a1, a2): allocate 0x18, constructor 0x08A919F4, consumer 0x08A5D40C.
GT_FUNCTION(0x08A91E60u, func_08A91E60, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A919F4(game, block, a1, a2);
    put(game, sp, block);
    return func_08A5D40C(game, self, sp);
}

GT_FUNCTION(0x08A91ED0u, func_08A91ED0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD43D8u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A5D638(game, self + 0x0u);
}

GT_FUNCTION(0x08A91F08u, func_08A91F08, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD43D8u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A5D638(game, self);
}

GT_FUNCTION(0x08A91F40u, func_08A91F40, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD43D8u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x14u);
        func_08A5D638(game, self);
    }
    if (true) func_08A5BC54(game, self);
    else func_08A5BB84(game, self);
}

GT_FUNCTION(0x08A920E0u, func_08A920E0, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0x10u, word(game, 0x08CFF610u));
        put(game, 0x08CFF610u, node);
    }
    return word(game, 0x08CFF610u);
}

// func_08A9212C() -> the value func_08A9C0A8(&t, a local func_08A9DD14 built, 1) produces.
GT_FUNCTION(0x08A9212Cu, func_08A9212C, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    (void)func_08A9DD14(game, frame.at(0u));
    const u32 source = word(game, frame.at(0u));
    if (source == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A9C0A8(game, frame.at(4u), source, 1u);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    const u32 result = word(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return result;
}

GT_FUNCTION(0x08A9219Cu, func_08A9219C, Word, (Game &game)) {
    return word(game, 0x08CFF628u);
}

GT_FUNCTION(0x08A921A8u, func_08A921A8, Word, (Game &game)) {
    return func_08A9219C(game);
}

GT_FUNCTION(0x08A921B0u, func_08A921B0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF628u, answer);
    return result;
}

GT_FUNCTION(0x08A921D4u, func_08A921D4, Word, (Game &game)) {
    put(game, 0x08CFF628u, 0u);
    return ((0x08CFF628u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A921E0u, func_08A921E0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF614u, 0x08CB1F48u, 0xA4u, 0x08A921B0u, 0x08A92F54u, 0x08A921D4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A9223Cu, func_08A9223C, Void, (Game &game, u32 self, u32 message, u32 value)) {
    // Replaces the reference in the slot of the message's kind (below 0x1A), then chains to the base handler.
    {
        Frame frame(game, 0x20u);
        const s32 kind = static_cast<s32>(word(game, word(game, message) + 8u));
        if (kind < 0x1A) {
            const u32 slot = (static_cast<u32>(kind) << 2) + self + 0x3Cu;
            u32 kept = 0u;
            const u32 reference = word(game, value);
            if (reference != 0u) {
                kept = reference;
                gt_core_object_retain_weak(game, reference);
            }
            const u32 old = word(game, slot);
            if (old != 0u) gt_core_object_release_weak(game, old);
            put(game, slot, kept);
        }
    }
    func_08A7E7E8(game, self, message, value);
}

GT_FUNCTION(0x08A922DCu, func_08A922DC, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A921A8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A92348u, func_08A92348, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08A921A8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, made);
}

// func_08A923F4(holder *out, node) -> out: for the first node from node (then its +0x38 chain, while those
// are live) without a value (+0xC), the value found under 0x08CF6F14 (func_08A7BFD0) is built into out
// (virtual +0xCC) and remembers node (+0xC); out stays empty otherwise.
GT_FUNCTION(0x08A923F4u, func_08A923F4, Void, (Game &game, u32 out, u32 start)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, out);
    if (start == 0u) return;
    u32 node = start;
    while (word(game, node + 12u) != 0u) {
        node = word(game, node + 56u);
        if (node == 0u || word(game, node + 4u) == 0u) return;
    }
    (void)func_08A76AA0(game, frame.at(0u));
    (void)func_08A7BFD0(game, node, frame.at(0u), 0x08CF6F14u);
    if (const u32 found = word(game, frame.at(0u)); found != 0u) {
        (void)call_slot(game, found, 0xCCu, {found, out, 0u, 0u});
        const u32 value = word(game, out);
        if (value == 0u) (void)gt_core_null_object_check(game);
        put(game, value + 12u, start);
    }
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A924E8u, func_08A924E8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0D8(game, a0, a1);
}

GT_FUNCTION(0x08A924F0u, func_08A924F0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A7C0D8(game, a0, a1);
}

GT_FUNCTION(0x08A924F8u, func_08A924F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x08A92500u, func_08A92500, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x08A92508u, func_08A92508, Void, (Game &game, u32 out, u32 source)) {
    func_08A7C0D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A92348(game, out, source);
}

GT_FUNCTION(0x08A92548u, func_08A92548, Void, (Game &game, u32 out, u32 source)) {
    func_08A7C0D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A92348(game, out, source);
}

// func_08A92734(holder *out): out = func_08A9C0A8(registry, 0) for the registry func_08A9DD14 gives.
GT_FUNCTION(0x08A92734u, func_08A92734, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    (void)func_08A9DD14(game, frame.at(0u));
    const u32 registry = word(game, frame.at(0u));
    if (registry == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A9C0A8(game, frame.at(4u), registry, 0u);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A927B8u, func_08A927B8, Word, (Game &game, u32 target, u32 a1, u32, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    func_08A92548(game, first, a1);
    func_08A92548(game, second, other);
    const u32 differ = word(game, first) ^ word(game, second);
    const u32 answer = false ? (differ != 0u ? 1u : 0u) : (differ < 1u ? 1u : 0u);
    adhoc_new_integer_object(game, frame.at(0u), answer);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

GT_FUNCTION(0x08A92850u, func_08A92850, Word, (Game &game, u32 target, u32 a1, u32, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    func_08A92548(game, first, a1);
    func_08A92548(game, second, other);
    const u32 differ = word(game, first) ^ word(game, second);
    const u32 answer = true ? (differ != 0u ? 1u : 0u) : (differ < 1u ? 1u : 0u);
    adhoc_new_integer_object(game, frame.at(0u), answer);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// func_08A928E8(holder *out, a, b, c): out = func_08A923F4 of the object func_08A92548 gives; then, when the
// result's lookup (func_08A774B0 with 0x08CF6F24) finds a value, its virtual +0xCC(local, b, c).
GT_FUNCTION(0x08A928E8u, func_08A928E8, Void, (Game &game, u32 out, u32 a1, u32 b, u32 c)) {
    Frame frame(game, 0x30u);
    (void)func_08A92548(game, frame.at(4u), a1);
    const u32 made = word(game, frame.at(4u));
    if (made == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A923F4(game, frame.at(0u), made);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    (void)func_08A76AA0(game, frame.at(8u));
    const u32 held = word(game, out);
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A774B0(game, held, frame.at(8u), 0x08CF6F24u);
    if (word(game, frame.at(8u)) != 0u) {
        (void)func_08A76AA0(game, frame.at(12u));
        const u32 found = word(game, frame.at(8u));
        if (found == 0u) (void)gt_core_null_object_check(game);
        (void)call_slot(game, found, 204u, {found, frame.at(12u), b, c});
        (void)gt_core_holder_destroy(game, frame.at(12u));
    }
    (void)gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// func_08A92A18(this): after func_08A7D398, the 26 references at +0x3C and the one at +0x38 released and
// cleared.
GT_FUNCTION(0x08A92A18u, func_08A92A18, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    (void)func_08A7D398(game, self);
    for (u32 i = 0; i < 26u; ++i) {
        const u32 slot = self + 60u + 4u * i;
        if (const u32 object = word(game, slot); object != 0u) (void)gt_core_object_release_weak(game, object);
        put(game, slot, 0u);
    }
    if (const u32 object = word(game, self + 56u); object != 0u) (void)gt_core_object_release_weak(game, object);
    put(game, self + 56u, 0u);
}

// Looks a type up by name and attaches a counter-sized array to the matching object.
GT_FUNCTION(0x08A92F60u, func_08A92F60, Word, (Game &game, u32, u32 a1, u32 a2, u32 args)) {
    const s32 count = s32(a2);
    Frame frame(game, 0x30u);
    func_08A92548(game, frame.at(0xCu), a1);
    const u32 target = word(game, frame.at(0xCu));
    if (count > 0) {
        if (target == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, target);
        const u32 object = word(game, args);
        const u32 method = word(game, table + 0x108u);
        if (object == 0u) gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(8u), object});
        call_pointer(game, method, {target, frame.at(8u)});
        const u32 data = word(game, frame.at(8u));
        if (data - 0xCu != 0x08D74FD0u) {
            if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, data - 0xCu);
        }
        u32 child = 0u;
        if (count >= 2) {
            func_08A92548(game, frame.at(4u), args + 4u);
            const u32 found = word(game, frame.at(4u));
            if (found == 0u) gt_core_null_object_check(game);
            gt_core_holder_destroy(game, frame.at(4u));
            child = found;
        } else {
            child = func_08A76A94(game);
        }
        const u32 owner = word(game, frame.at(0xCu));
        if (owner == 0u) gt_core_null_object_check(game);
        if (child != 0u) gt_core_object_retain_weak(game, child);
        const u32 previous = word(game, owner + 0x38u);
        if (previous != 0u) gt_core_object_release_weak(game, previous);
        put(game, owner + 0x38u, child);
    }
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

GT_FUNCTION(0x08A93444u, func_08A93444, Word, (Game &game, u32 self)) {
    return func_08A72758(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08A9344Cu, func_08A9344C, Word, (Game &game, u32 self, u32 a1)) {
    return func_08A72768(game, word(game, self + 0x00000008u), a1);
}

GT_FUNCTION(0x08A93454u, func_08A93454, Word, (Game &game, u32 self)) {
    return func_08A72790(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08A9345Cu, func_08A9345C, Word, (Game &game, u32 self, u32 a1)) {
    return func_08A72780(game, word(game, self + 0x00000008u), a1);
}

GT_FUNCTION(0x08A93464u, func_08A93464, Word, (Game &game, u32 self)) {
    return func_08A727B0(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08A9346Cu, func_08A9346C, Word, (Game &game, u32 self, u32 a1)) {
    return func_08A72798(game, word(game, self + 0x00000008u), a1);
}

// Asserts the owner's record exists, then forwards its +0xC field.
GT_FUNCTION(0x08A93474u, func_08A93474, Word, (Game &game, u32 self)) {
    u32 target = 0u;
    u32 argument_value = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 record = word(game, word(game, self + 4u) + 0x30u);
        target = word(game, self + 8u);
        if (record == 0u) gt_core_null_object_check(game);
        argument_value = word(game, record + 0xCu);
    }
    return func_08A72768(game, target, argument_value);
}

// 0x08A93578 (a0 = self, a1 = source): when the source's member at +0x14 has an entry, builds the entry's value through
// func_08A7BDB0 / func_08B35F60 into self; the final call is func_08B8A4C0 on (self, 0x08CB2080, 9) when the self's slot is empty.
GT_FUNCTION(0x08A93578u, func_08A93578, Word, (Game &game, u32 self, u32 src)) {
    Frame frame(game, 0x10u);
    const u32 s0 = word(game, word(game, src + 4u) + 0x30u);
    if (s0 == 0u) (void)gt_core_null_object_check(game);
    func_08B88F44(game, self, s0 + 0x2Cu);
    if (word(game, word(game, self) - 0xCu) == 0u) {
        const u32 p = word(game, src + 4u);
        const u32 node = word(game, p + 0x14u);
        if (node != 0u && word(game, node + 4u) != 0u) {
            const u32 s0n = func_08A7BDB0(game, node);
            const u32 v2 = gt_libc_strlen(game, s0n);
            func_08B8A4C0(game, self, s0n, v2);
        }
    }
    if (word(game, word(game, self) - 0xCu) == 0u) {
        func_08B8A4C0(game, self, 0x08CB2080u, 9u);
    }
    return self;
}

GT_FUNCTION(0x08A93654u, func_08A93654, Word, (Game &game)) {
    return word(game, 0x08CFF648u);
}

// Function-local statics (func_08A9212C() stored in the word): func_08A93660 (0x08CFF648), func_08A88C10 (0x08CFF574),
// func_08A76B50 (0x08CFF40C), func_08A6ACB4 (0x08CFF33C), func_08A60BBC (0x08CFF1D4), func_08A443EC (0x08CF68B0),
// func_08A3E9B0 (0x08CF6840), func_08A3CB44 (0x08CF67BC), func_08A375FC (0x08CF672C), func_08A34094 (0x08CF66D8),
// func_08A330A8 (0x08CF66BC), func_08A2A11C (0x08CF6580), func_08A1B2E8 (0x08CF6428), func_08A141B8 (0x08CF6230),
// func_08A11718 (0x08CF61EC).
GT_FUNCTION(0x08A93660u, func_08A93660, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF648u, answer);
    return result;
}

GT_FUNCTION(0x08A93684u, func_08A93684, Word, (Game &game)) {
    put(game, 0x08CFF648u, 0u);
    return ((0x08CFF648u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A93690u, func_08A93690, Word, (Game &game)) {
    return func_08A93654(game);
}

GT_FUNCTION(0x08A93698u, func_08A93698, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 36u, value);
}

GT_FUNCTION(0x08A936A0u, func_08A936A0, Word, (Game &game, u32 self)) {
    return word(game, self + 36u);
}

GT_FUNCTION(0x08A936A8u, func_08A936A8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF634u, 0x08CB2094u, 0x28u, 0x08A93660u, 0x08A94448u, 0x08A93684u);
    }
    return 0xFFFFu;
}

// func_08A93704(this): a local holder made by func_08A76AA0 assigned to this + 0x1C and released; another made by func_08A94CE8
// assigned to this + 0x20 and released; +0x24 = 0.
GT_FUNCTION(0x08A93704u, func_08A93704, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    (void)func_08A76AA0(game, frame.at(4u));
    {
        u32 self_given = self + 28u;
        u32 source = frame.at(4u);
        if (self_given != source) (void)gt_core_holder_reset(game, self_given, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)func_08A94CE8(game, frame.at(0u));
    {
        u32 self_given = self + 32u;
        u32 source = frame.at(0u);
        if (self_given != source) (void)gt_core_holder_reset(game, self_given, word(game, source));
        (void)(result = gt_core_holder_destroy(game, source));
    }
    put(game, self + 36u, 0u);
    return result;
}

GT_FUNCTION(0x08A9378Cu, func_08A9378C, Word, (Game &game, u32 a0)) {
    return func_08A93704(game, a0);
}

GT_FUNCTION(0x08A93794u, func_08A93794, Word, (Game &game, u32 a0, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    const u32 object = word(game, a0 + 0x20u);
    if (object == 0u) {
        Frame frame(game, 0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, word(game, object)); answer = word(game, object);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0xE0u), {object, a, b, c}).v0;
}

// func_08A6AF88 with other constants:
GT_FUNCTION(0x08A93804u, func_08A93804, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        func_08B85EB8(game, self, 0x08C8F77Cu, slot);
        return self;
    }
}

// func_08A93838(this, first, n) -> n: n items appended from first on — set in place (the target's virtual
// +0xE0) while the cursor +0x24 is under its size (virtual +0xD8), else added (func_08A94A28); the target
// is +0x20.
GT_FUNCTION(0x08A93838u, func_08A93838, Word, (Game &game, u32 self, u32 item, u32 n)) {
    if (n == 0u) return n;
    Frame frame(game, 0x20u);
    u32 cursor = word(game, self + 36u);
    for (u32 done = 0u; done != n; ++done, ++item) {
        u32 target = word(game, self + 32u);
        if (target == 0u) (void)gt_core_null_object_check(game);
        const u32 size = call_pointer(game, word(game, word(game, target) + 216u), {target}).v0;
        target = word(game, self + 32u);
        if (target == 0u) (void)gt_core_null_object_check(game);
        if (cursor < size) (void)call_slot(game, target, 224u, {target, word(game, self + 36u), item, 1u});
        else (void)func_08A94A28(game, target, item, 1u);
        cursor = word(game, self + 36u) + 1u;
        put(game, self + 36u, cursor);
    }
    return n;
}

// Forwards a1 to the virtual at +0xDC of the object at +0x1C.
GT_FUNCTION(0x08A939F4u, func_08A939F4, Word, (Game &game, u32 self, u32 argument_value)) {
    u32 object = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        object = word(game, self + 0x1Cu);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        target = word(game, table + 0xDCu);
        low_word_before(game, target);
    }
    return call_pointer(game, target, {object, argument_value}).v0;
}

// Reads up to `count` bytes from the stream object at +0x1C into a buffer; returns how many.
GT_FUNCTION(0x08A93A48u, func_08A93A48, Word, (Game &game, u32 self, u32 buffer, u32 count)) {
    Frame frame(game, 0x30u);
    const u32 holder = self + 0x1Cu;
    u32 stream = word(game, self + 0x1Cu);
    u32 position = word(game, self + 0x24u);
    if (stream == 0u) gt_core_null_object_check(game);
    u32 size = call_pointer(game, word(game, word(game, stream) + 0xD8u), {stream}).v0;
    if (position >= size) {
        put(game, self + 0x14u, 1u);
        return 0u;
    }
    u32 done = 0u;
    if (count != 0u) {
        do {
            stream = word(game, holder);
            position = word(game, self + 0x24u);
            if (stream == 0u) gt_core_null_object_check(game);
            size = call_pointer(game, word(game, word(game, stream) + 0xD8u), {stream}).v0;
            if (position >= size) break;
            stream = word(game, holder);
            if (stream == 0u) gt_core_null_object_check(game);
            const u32 vtable = word(game, stream);
            const u32 at = word(game, self + 0x24u);
            const u32 method = word(game, vtable + 0xDCu);
            put(game, self + 0x24u, at + 1u);
            const u32 byte = call_pointer(game, method, {stream, at, vtable}).v0;
            const u8 value = u8_at(game, byte);
            const u32 out = buffer + done;
            ++done;
            put8(game, out, value);
        } while (count != done);
    }
    return done;
}

GT_FUNCTION(0x08A93C28u, func_08A93C28, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E10(game, a0, a1);
}

GT_FUNCTION(0x08A93C30u, func_08A93C30, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E10(game, a0, a1);
}

GT_FUNCTION(0x08A93C38u, func_08A93C38, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E20(game, a0, a1);
}

GT_FUNCTION(0x08A93C40u, func_08A93C40, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A71E20(game, a0, a1);
}

GT_FUNCTION(0x08A93C48u, func_08A93C48, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A93B7C(game, out, source);
}

GT_FUNCTION(0x08A93C88u, func_08A93C88, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A93B7C(game, out, source);
}

// Constructor: base func_08A719F0(self, a1), vtable 0x08CD3B28, a string at +0x1C (func_08A76AA0), func_08A94CE8 at
// +0x20, the word +0x24 cleared, then a tail jump to func_08A93CC8(self, a1).
GT_FUNCTION(0x08A93D24u, func_08A93D24, Void, (Game &game, u32 self, u32 argument)) {
    const Frame original_frame(game, 0x10u);
    func_08A719F0(game, self);
    put(game, self, 0x08CD3B28u);
    func_08A76AA0(game, self + 0x1Cu);
    func_08A94CE8(game, self + 0x20u);
    put(game, self + 0x24u, 0u);
    func_08A93CC8(game, self, argument);
}

// 0x08A93D7C (a0 = object, a1 = member source): 0x08A719F0, vtable at +0, 0x08A76AA0(+0x1C), 0x08A94CE8(+0x20),
// +0x24 = 0, then the tail call 0x08A93CC8(this, a1).
GT_FUNCTION(0x08A93D7Cu, func_08A93D7C, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A719F0(game, self);
        put(game, self, 0x08CD3B28u);
        func_08A76AA0(game, self + 0x1Cu);
        func_08A94CE8(game, self + 0x20u);
        put(game, self + 0x24u, 0u);
    }
    return func_08A93CC8(game, self, other);
}

// func_08A93DD4(this): the virtual +0x11C(this), a holder made by func_08A951B8(&local, 0) assigned to this + 0x20, then to this +
// 0x1C from this + 0x20; the local released; +0x18 = 2, +0x14 = 0. Returns 1.
GT_FUNCTION(0x08A93DD4u, func_08A93DD4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    call_pointer(game, word(game, word(game, self) + 284u), {self});
    (void)func_08A951B8(game, frame.at(0u), 0u);
    if (self + 32u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 32u, word(game, frame.at(0u)));
    if (self + 28u != self + 32u) (void)gt_core_holder_reset(game, self + 28u, word(game, self + 32u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    put(game, self + 24u, 2u);
    put(game, self + 20u, 0u);
    return 1u;
}

} // namespace gt::game
