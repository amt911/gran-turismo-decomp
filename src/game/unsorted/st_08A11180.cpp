// Structured rewrites of functions from 08A11180 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A11180 {

using namespace gt::game::structured;

namespace {

// Copies the word pair at `source` (a table that starts at 0x08C8E180) to its mirror slot in the frame; returns the pair.
static std::pair<u32, u32> copy_pair_084(Runtime &rt, const GuestFrame &frame, u32 source) {
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 4u);
    const u32 slot = frame.at(source - 0x08C8E178u);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    return {low, high};
}

// Registers a binding that takes two stack copies of consecutive table pairs (`source` and the one below it).
static void bind_two_pairs_084(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 function, u32 object, u32 name,
                               u32 source) {
    const u32 first_high = copy_pair_084(rt, frame, source).second;
    const u32 second_high = copy_pair_084(rt, frame, source - 8u).second;
    call(rt, ctx, function,
         {object, name, frame.at(source - 0x08C8E178u), frame.at(source - 0x08C8E180u), first_high, second_high});
}

} // namespace

} // namespace st_08A11180
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A11180;

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, swaps the weak handle at +0x38 and
// registers the object's named members and handlers.
GT_FUNCTION(0x08A11180u, func_08A11180, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, name_slot, 0x08CA97A4u, frame.at(1u));
    call_pointer(game, method, {object, name_slot});

    const u32 text = word(game, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, rep);
    }

    const Ptr<Object_08808D54> handle = func_089BA3DC(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    static constexpr u32 value_names[] = {0x08CA97C4u, 0x08CA95FCu, 0x08CA960Cu, 0x08CA97D0u, 0x08CA97D8u,
                                          0x08CA9614u, 0x08CA961Cu, 0x08CA97E0u, 0x08CA97E8u, 0x08CA97F4u};
    u32 source = 0x08C8E260u;
    for (const u32 name : value_names) {
        const auto [low, high] = copy_pair_084(game, frame, source);
        func_08C150A4(game, object, name, frame.at(source - 0x08C8E178u));
        source -= 8u;
    }

    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, 0x08CA96BCu, 0x08C8E210u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, 0x08CA96D4u, 0x08C8E200u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14F40u, object, 0x08CA96E4u, 0x08C8E1F0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14F40u, object, 0x08CA96FCu, 0x08C8E1E0u);
    func_08B8D51C(game, object, 0x08CA97FCu, 0x08A10358u, 0u);
    func_08B8D51C(game, object, 0x08CA9808u, 0x08A103E0u, 0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, 0x08CA9814u, 0x08C8E1D0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, 0x08CA9824u, 0x08C8E1C0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, 0x08CA9834u, 0x08C8E1B0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, 0x08CA9844u, 0x08C8E1A0u);
    func_08B878E8(game, object, 0x08CA9604u, 0x08A10468u, 0x08A10468u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, 0x08CA9854u, 0x08C8E190u);
    const auto [low, high] = copy_pair_084(game, frame, 0x08C8E180u);
    return func_08C15C70(game, object, 0x08CA985Cu, 0u, frame.at(8u));
}

// Event handler: when a2 is 2, builds three holders from a3, stores the first field into the target's +0x1C and swaps
// the target's weak handle at +0x20.
GT_FUNCTION(0x08A11A98u, func_08A11A98, Word, (Game &game, u32, u32 a1, u32 kind, Ptr<Object_08A11A98_3> source)) {
    Frame frame(game, 0x30u);
    if (kind != 2u) {
        return 2u;
    }
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    const u32 handle_holder = frame.at(8u);
    func_08A11A58(game, target_holder, a1);
    func_089AB370(game, value_holder, pointer_cast<Object_089AB2C4_1>(source));
    func_08969244(game, handle_holder, address_of(source->f4));

    u32 target = word(game, target_holder);
    u32 value = word(game, value_holder);
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = word(game, value_holder);
    }
    Ptr<Object_08A11A98_target>(target)->f1C = value;

    target = word(game, target_holder);
    u32 handle = word(game, handle_holder);
    if (target == 0u) {
        gt_core_null_object_check(game);
        handle = word(game, handle_holder);
    }
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = Ptr<Object_08A11A98_target_v2>(target)->f20;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    Ptr<Object_08A11A98_target_v2>(target)->f20 = handle;
    gt_core_holder_destroy(game, handle_holder);
    gt_core_holder_destroy(game, value_holder);
    return gt_core_holder_destroy(game, target_holder);
}

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, replaces the weak handle at +0x38 and
// installs two (name, getter, setter) bindings.
GT_FUNCTION(0x08A123E8u, func_08A123E8, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    const u32 name_slot = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, name_slot, 0x08CA9930u, frame.at(1u));
    call_pointer(game, method, {object, name_slot});

    const u32 text = word(game, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, rep);
    }

    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B878E8(game, object, 0x08CA997Cu, 0x08A122E0u, 0x08A12218u);
    return func_08B878E8(game, object, 0x08CA9988u, 0x08A12364u, 0x08A12190u);
}

// Loads something for `this` (a0) from the request in a1: builds or looks up a buffer and hands it to virtual +0x1C.
// Returns 1 when accepted (or when the work is only started), 0 otherwise.
GT_FUNCTION(0x08A12658u, func_08A12658, Word, (Game &game, Ptr<Object_08A1256C> self, Ptr<Object_08808608> request)) {
    Frame frame(game, 0xA0u);
    const u32 owned_flag = frame.at(0u);
    const u32 size_slot = frame.at(4u);
    u32 buffer;
    if (self->f10 != 0u) {
        if (self->f11 == 0u) {
            func_08A17710(game, request, self);
            func_08A17818(game);
            return 1u;
        }
        const u32 built = frame.at(0x50u);
        const u32 record = frame.at(8u);
        func_08B10204(game, built, request->f0[0u], 1u);
        for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, record + offset, word(game, built + offset));
        if (word(game, record) != 0u) {
            return 0u;
        }
        buffer = word(game, record + 0x20u);
        put(game, size_slot, word(game, record + 0x10u));
        put8(game, owned_flag, 1u);
    } else {
        const Ptr<Object_0880BEB0_1> archive = self->fC;
        if (archive == 0u) {
            return 0u;
        }
        buffer = func_089A3348(game, archive, request, owned_flag, size_slot);
        if (buffer == 0u) {
            return 0u;
        }
    }
    if (call_virtual(game, self, 0x1Cu, {self, buffer, word(game, size_slot), u8_at(game, owned_flag)}).v0 != 0u) {
        return 1u;
    }
    if (u8_at(game, owned_flag) != 0u) gt_libc_free(game, buffer);
    return 0u;
}

// Orders two records (a0, a1): by the word at +4, then by the ratios (+8 * +0xC) / +0x10, cross-multiplied. Returns 0
// when a0 comes first, 1 otherwise. 0x08A128FC first works on a stack copy of a1.
GT_FUNCTION(0x08A129ECu, func_08A129EC, Word, (Game &game, Ptr<Object_08A128E0> record, Ptr<Object_08A128E0> other)) {
    Frame frame(game, 0x30u);
    const u32 copy = frame.at(0u);
    const u32 field_0 = other->f0;
    const u32 field_4 = other->f4;
    const u32 field_C = other->fC;
    const u32 field_10 = other->f10;
    const u32 field_8 = other->f8;
    put(game, copy, field_0);
    put(game, copy + 4u, field_4);
    put(game, copy + 0xCu, field_C);
    put(game, copy + 8u, field_8);
    put(game, copy + 0x10u, field_10);
    func_08A128FC(game, copy);

    const u32 key = record->f4;
    const u32 other_key = word(game, copy + 4u);
    if (key < other_key) {
        return 0u;
    }
    if (other_key < key) {
        return 1u;
    }
    const u64 product = static_cast<u64>(record->f8) * record->fC;
    const u64 other_product = static_cast<u64>(word(game, copy + 8u)) * word(game, copy + 0xCu);
    const u64 left = product * word(game, copy + 0x10u);
    const u64 right = other_product * record->f10;
    return left < right ? 0u : 1u;
}

// Allocates and clears the work memory of the object in a0, sized by the rate at +0x1B8, splits it into three areas and
// initialises the queues and the device that use them.
GT_FUNCTION(0x08A12E88u, func_08A12E88, Void, (Game &game, Ptr<Object_08A12AE0> object)) {
    u32 ring_area;
    {
        Frame frame(game, 0x20u);
        const u32 rate = word(game, object + 0x1B8u);
        put(game, object + 0x54u, 0x110u);
        const u32 first_size = (rate * 20u + 0x3Fu) & ~0x3Fu;
        const u32 second_size = rate * 0x88000u;
        const u32 total = first_size + second_size + 0x00100400u;
        object->f10.f2C.f8.f4 = 0x1E0u;
        put(game, object + 0x50u, 0x200u);
        put(game, object + 0x4Cu, 0x110u);
        put(game, object + 0x1BCu, 0x00088000u);
        const Ptr<Object_08ACCF00> allocated = func_08B2B4D8(game, 0x40u, total);
        object->f10.f2C.f8.f0 = allocated;
        gt_libc_memset(game, pointer_cast<u8>(allocated), 0u, total);

        const Ptr<Object_08ACCF00> block = object->f10.f2C.f8.f0;
        const u32 count = word(game, object + 0x1B8u);
        const Ptr<u8> second_area = block + first_size;
        ring_area = second_area + second_size;
        func_08B24D20(game, object + 0x5Cu, block, 0x14u, count);
        put(game, object + 0x58u, second_area);
        func_08B24D20(game, object + 0xA0u, ring_area, 0x2008u, 0x80u);
        func_08ACCF00(game, block, word(game, object + 0x1B8u), word(game, object + 0x58u), word(game, object + 0x1BCu));
    }
    func_08ACCF90(game, ring_area, 0x80u, 0u, 0x2000u);
}

// Sets the flag byte (a1) at +0x1F4 of the object in a0, clearing +0x1F5 with it, between 0x08B34888 and 0x08B34B24 on
// its member at +0x10.
GT_FUNCTION(0x08A13604u, func_08A13604, Void, (Game &game, Ptr<Object_08A13604> self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    const Ptr<Object_08ACD404_1> guard = address_of(self->f10);
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, guard);
        self->f1F4 = flag;
        if (flag == 0u) self->f1F5 = 0u;
    }
    func_08B34B24(game, guard);
}

// Returns the byte at +0x1F7 of the object in a0, read between 0x08B34888 and 0x08B34B24 on its member at +0x10.
GT_FUNCTION(0x08A13A30u, func_08A13A30, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> guard = address_of(self->f10);
    Frame frame(game, 0x10u);
    func_08B34888(game, guard);
    const u32 value = u8_at(game, self + 0x1F7u);
    func_08B34B24(game, guard);
    return value;
}

// Passes the amount in f12 to 0x08ACD174 for the member at +0x240 when the byte at +0x1F6 is set, between 0x08B34888
// and 0x08B34B24 on the member at +0x10.
GT_FUNCTION(0x08A13A7Cu, func_08A13A7C, Word, (Game &game, Ptr<Object_08A12AE0> self, float amount)) {
    const Ptr<Object_08ACD404_1> guard = address_of(self->f10);
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, guard);
        const u32 enabled = u8_at(game, self + 0x1F6u);
        if (enabled != 0u) func_08ACD174(game, address_of(self->f240), amount);
    }
    return static_cast<u32>(func_08B34B24(game, guard));
}

} // namespace gt::game
