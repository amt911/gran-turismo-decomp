// Structured rewrites of functions from 08808F2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08808F2C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_501(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator_slot) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
    }
}

} // namespace

} // namespace st_08808F2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08808F2C;

// Fills the holder at `destination` from a four-entry descriptor array: looks up a node by the first object's name and the
// second entry, selects its child list by the third, collects the children (after an optional callback at t0) that the
// fourth entry's +0x9C method yields, attaches them to a holder (+0xA0, when the flag byte a3 is 0) and a sink (+0x88),
// and returns destination.
GT_FUNCTION(0x08808F2Cu, func_08808F2C, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08808F2C_2> array, u32 a3, u32 callback)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x90u);
    put(game, frame.at(0x50u), destination);
    put(game, frame.at(0x54u), flag);
    if (count < 4) {
        func_08A76AAC(game, destination, 0x08CF6ED8u);
        return;
    }
    const u32 first = array->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {frame.at(0x24u), first});
    func_08808690(game, frame.at(0x28u), frame.at(0x24u));
    const u32 text = word(game, frame.at(0x24u));
    if (text - 0xCu != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, text - 0xCu);
        }
    }
    func_08A76ABC(game, frame.at(0x2Cu), address_of(array->f4));
    const u32 owner = word(game, frame.at(0x28u));
    if (owner == 0u) gt_core_null_object_check(game);
    call_virtual(game, owner, 0x70u, {frame.at(0x20u), owner, frame.at(0x2Cu)});
    func_08A40CF8(game, frame.at(0x30u), frame.at(0x20u));
    gt_core_holder_destroy(game, frame.at(0x20u));
    if (word(game, frame.at(0x30u)) == 0u) {
        const u32 name_owner = word(game, frame.at(0x2Cu));
        if (name_owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, name_owner, 0xCu, {frame.at(0x48u), name_owner});
        func_08A76AAC(game, word(game, frame.at(0x50u)), 0x08CF6ED8u);
        release_string_501(game.rt, game.ctx, word(game, frame.at(0x48u)), frame.at(2u));
        gt_core_holder_destroy(game, frame.at(0x30u));
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        gt_core_holder_destroy(game, frame.at(0x28u));
        return;
    }
    func_08A41258(game, frame.at(0x34u), word(game, frame.at(0x30u)), 0u);
    func_08A76ABC(game, frame.at(0x38u), array + 8u);
    const u32 selector = word(game, frame.at(0x34u));
    if (selector == 0u) gt_core_null_object_check(game);
    call_virtual(game, selector, 0x70u, {frame.at(0x18u), selector, frame.at(0x38u)});
    func_08A40CF8(game, frame.at(0x1Cu), frame.at(0x18u));
    gt_core_holder_reset(game, frame.at(0x30u), word(game, frame.at(0x1Cu)));
    gt_core_holder_destroy(game, frame.at(0x1Cu));
    gt_core_holder_destroy(game, frame.at(0x18u));
    if (word(game, frame.at(0x30u)) == 0u) {
        const u32 name_owner = word(game, frame.at(0x38u));
        if (name_owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, name_owner, 0xCu, {frame.at(0x48u), name_owner});
        func_08A76AAC(game, word(game, frame.at(0x50u)), 0x08CF6ED8u);
        release_string_501(game.rt, game.ctx, word(game, frame.at(0x48u)), frame.at(1u));
        gt_core_holder_destroy(game, frame.at(0x38u));
        gt_core_holder_destroy(game, frame.at(0x34u));
        gt_core_holder_destroy(game, frame.at(0x30u));
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        gt_core_holder_destroy(game, frame.at(0x28u));
        return;
    }
    const u32 list_node = frame.at(0x3Cu);
    const u32 total = func_08A40BF8(game, word(game, frame.at(0x30u)));
    func_08A76ABC(game, list_node, array + 0xCu);
    func_08A813F4(game, frame.at(0x40u));
    func_08A98C1C(game, frame.at(0x44u), total);
    u32 attached = 0u;
    if (signed_of(total) > 0) {
        for (u32 index = 0u; index != total; ++index) {
            const Ptr<Object_08A40BF8> source = word(game, frame.at(0x30u));
            if (source == 0u) gt_core_null_object_check(game);
            func_08A41258(game, frame.at(0x14u), source, index);
            gt_core_holder_reset(game, frame.at(0x34u), word(game, frame.at(0x14u)));
            gt_core_holder_destroy(game, frame.at(0x14u));
            const Ptr<Object_08A418CC> entry = word(game, frame.at(0x34u));
            if (entry == 0u) gt_core_null_object_check(game);
            func_08A419E0(game, frame.at(0x48u), entry);
            const u32 child_source = word(game, frame.at(0x48u));
            if (child_source == 0u) gt_core_null_object_check(game);
            call_virtual(game, child_source, 0x9Cu, {frame.at(0x4Cu), child_source, list_node});
            u32 child = word(game, frame.at(0x4Cu));
            if (child != 0u) {
                if (callback != 0u) {
                    call_virtual(game, child, 0xCu, {frame.at(0xCu), child});
                    call_address(game, callback, {frame.at(0x10u), frame.at(0xCu)});
                    gt_core_holder_reset(game, frame.at(0x4Cu), word(game, frame.at(0x10u)));
                    gt_core_holder_destroy(game, frame.at(0x10u));
                    release_string_501(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(0u));
                    child = word(game, frame.at(0x4Cu));
                }
                if (child != 0u) {
                    if (word(game, frame.at(0x54u)) == 0u) {
                        const u32 holder = word(game, frame.at(0x40u));
                        if (holder == 0u) gt_core_null_object_check(game);
                        call_virtual(game, holder, 0xA0u, {holder, frame.at(0x4Cu), frame.at(0x48u)});
                    }
                    const u32 sink = word(game, frame.at(0x44u));
                    if (sink == 0u) gt_core_null_object_check(game);
                    call_virtual(game, sink, 0x88u, {sink, attached, frame.at(0x4Cu)});
                    ++attached;
                }
            }
            gt_core_holder_destroy(game, frame.at(0x4Cu));
            gt_core_holder_destroy(game, frame.at(0x48u));
        }
    }
    const Ptr<Object_08808F2C_sink> sink = word(game, frame.at(0x44u));
    if (sink == 0u) gt_core_null_object_check(game);
    func_08A76AA0(game, frame.at(4u));
    const Ptr<Object_08808F2C_vector> vector = address_of(sink->f14);
    const u32 begin = sink->f14.f0;
    const u32 size = static_cast<u32>(signed_of(vector->f4 - begin) >> 2);
    if (attached < size) {
        func_08B85798(game, pointer_cast<Object_089E8408_current>(vector), begin + attached * 4u, sink->f14.f4);
    } else {
        func_08B85F30(game, pointer_cast<Object_089E8408_current>(vector), sink->f14.f4, attached - size, frame.at(4u));
    }
    gt_core_holder_destroy(game, frame.at(4u));
    if (word(game, frame.at(0x54u)) != 0u) {
        func_08A76ABC(game, word(game, frame.at(0x50u)), frame.at(0x44u));
    } else {
        func_08808948(game, frame.at(8u), frame.at(0x40u), frame.at(0x44u));
        func_08A76ABC(game, word(game, frame.at(0x50u)), frame.at(8u));
        gt_core_holder_destroy(game, frame.at(8u));
    }
    gt_core_holder_destroy(game, frame.at(0x44u));
    gt_core_holder_destroy(game, frame.at(0x40u));
    gt_core_holder_destroy(game, list_node);
    gt_core_holder_destroy(game, frame.at(0x38u));
    gt_core_holder_destroy(game, frame.at(0x34u));
    gt_core_holder_destroy(game, frame.at(0x30u));
    gt_core_holder_destroy(game, frame.at(0x2Cu));
    gt_core_holder_destroy(game, frame.at(0x28u));
}

// Builds into `self` (a holder) the selection of a child list through the 0x08808640 callback and flag 1; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
GT_FUNCTION(0x088094DCu, adhoc_init_0049D4_loadCarArray, Word, (Game &game, u32 self, u32 a1, Ptr<Object_08808F2C_2> a2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08808F2C(game, local, a1, a2, 1u, 0x08808640u);
    if (self != local) gt_core_holder_reset(game, self, word(game, local));
    return gt_core_holder_destroy(game, local);
}

// Builds into `self` (a holder) the selection of a child list through the 0x088085B8 callback and flag 0; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
GT_FUNCTION(0x08809528u, adhoc_init_0049D4_loadCourseMap, Word, (Game &game, u32 self, u32 a1, Ptr<Object_08808F2C_2> a2)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08808F2C(game, local, a1, a2, 0u, 0x088085B8u);
    if (self != local) gt_core_holder_reset(game, self, word(game, local));
    return gt_core_holder_destroy(game, local);
}

// Allocates a 0xF0-byte block (4-aligned) on `self`, runs 0x0880A574 on it and hands it in a local holder to
// 0x08969190(self, &holder); returns that call's result.
GT_FUNCTION(0x0880A7C4u, func_0880A7C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0880A538> block = func_08A5BC20(game, 0xF0u, 4u);
    func_0880A574(game, block);
    put(game, frame.at(0u), block);
    return func_08969190(game, self, frame.at(0u));
}

// Resets `out` with the empty string and tail-calls 0x0880AC18(out, source).
GT_FUNCTION(0x0880AD24u, func_0880AD24, Void, (Game &game, u32 out, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08969190(game, out, 0x08CF6ED8u);
    }
    func_0880AC18(game, out, source);
}

// Destroys the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words and tail-calls 0x0896BC0C(self).
GT_FUNCTION(0x0880AEC4u, func_0880AEC4, Word, (Game &game, Ptr<Object_0880AE58> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBA3A0u;
        self->f38 = 0x08CBA5D8u;
        const Ptr<u32> helper = self->fE8.f4;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->fE8.f0});
            self->fE8.f4 = 0u;
            self->fE8.f0 = 0u;
        }
    }
    return func_0896BC0C(game, pointer_cast<Object_0896BABC>(self));
}

// Frees the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words, calls 0x0896BC0C(self) and tail-calls
// 0x08A5BC54(self, 0xF0, 4).
GT_FUNCTION(0x0880AF30u, func_0880AF30, Void, (Game &game, Ptr<Object_0880AE58> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBA3A0u;
        self->f38 = 0x08CBA5D8u;
        const Ptr<u32> helper = self->fE8.f4;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->fE8.f0});
            self->fE8.f4 = 0u;
            self->fE8.f0 = 0u;
        }
        func_0896BC0C(game, pointer_cast<Object_0896BABC>(self));
    }
    func_08A5BC54(game, self);
}

// Registers the service setup for mode a0: 1 runs 0x08B88BA0 then tail-calls 0x08A92114 with six arguments, 0 tail-calls
// 0x08B88C48, and when a1 is not 0xFFFF (or a0 is neither 0 nor 1) returns 0xFFFF or 1.
GT_FUNCTION(0x0880B678u, func_0880B678, Word, (Game &game, u32 mode, u32 flag)) {
    u32 tail = 0u;
    {
        Frame frame(game, 0x10u);
        if (mode == 1u) {
            if (flag != 0xFFFFu) return 0xFFFFu;
            func_08B88BA0(game, 0x08CE2998u, 0x08C98420u, 0u);
            tail = 0x08A92114u;
        } else if (mode == 0u) {
            if (flag != 0xFFFFu) return 0xFFFFu;
            tail = 0x08B88C48u;
        } else {
            return 1u;
        }
    }
    if (tail == 0x08A92114u) return call_address(game, tail, {0x08CE2980u, 0x08C98430u, 0xF0u, 0x0880B648u, 0x0880C578u, 0x0880B66Cu}).v0;
    else return call_address(game, tail, {0x08CE2998u, 0xFFFFu}).v0;
}

} // namespace gt::game
