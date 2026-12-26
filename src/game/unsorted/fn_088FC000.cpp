// Functions from 088FC000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088FC080u, func_088FC080, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = call_pointer(game, word(game, word(game, self) + 0x34u), {self}).v0;
    u32 result = 0u;
    if (object != 0u && word(game, word(game, object + 4u) + 0x2Cu) == 0u)
        result = func_08906398(game, object + 0x34u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088FC0D4u, func_088FC0D4, Void, (Game &game, u32 self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 r;
    {
        Frame frame(game, 0x10u);
        r = call_pointer(game, word(game, word(game, self) + 0x34u), {self}).v0;
        if (r == 0u) return;
        answer = word(game, word(game, r + 0x4u) + 0x2Cu);
        if (answer != 0u) return;
        answer_2 = func_08906398(game, r + 0x34u);
    }
    if (answer_2 != 0u) func_08906498(game, r + 0x34u);
}

// func_088FC13C(this, x): as func_088FC0D4, ending in func_0890638C(r + 0x34, x).
GT_FUNCTION(0x088FC13Cu, func_088FC13C, Void, (Game &game, u32 self, float x)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 r;
    {
        Frame frame(game, 0x20u);
        r = call_pointer(game, word(game, word(game, self) + 0x34u), {self}).v0;
        if (r == 0u) return;
        answer = word(game, word(game, r + 0x4u) + 0x2Cu);
        if (answer != 0u) return;
        answer_2 = func_08906398(game, r + 0x34u);
    }
    if (answer_2 != 0u) func_0890638C(game, r + 0x34u, x);
}

// func_088FC1B4(this) -> record + 0x6C of the virtual +0x30's record when its owner's +0x2C is clear and
// func_08906398(record + 0x34) holds, else 0.
GT_FUNCTION(0x088FC1B4u, func_088FC1B4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 record = call_pointer(game, word(game, word(game, self) + 0x30u), {self}).v0;
    u32 result = 0u;
    if (record != 0u && word(game, word(game, record + 0x4u) + 0x2Cu) == 0u &&
        func_08906398(game, record + 0x34u) != 0u)
        result = record + 0x6Cu;
    return result;
}

// Copies a counted reference and adds one to its count.
GT_FUNCTION(0x088FC5FCu, func_088FC5FC, Word, (Game &game, u32 out, u32 source)) {
    put(game, out, word(game, source + 0x10u));
    const u32 control = word(game, source + 0x14u);
    put(game, out + 0x4u, control);
    if (control != 0u) put(game, control + 0x4u, word(game, control + 0x4u) + 1u);
    return out;
}

// Copies the counted reference at +0x2C and adds one to its count.
GT_FUNCTION(0x088FC6C4u, func_088FC6C4, Word, (Game &game, u32 out, u32 a1)) {
    const u32 source = word(game, a1 + 0x2Cu);
    put(game, out, word(game, source));
    const u32 control = word(game, source + 0x4u);
    put(game, out + 0x4u, control);
    if (control != 0u) put(game, control + 0x4u, word(game, control + 0x4u) + 1u);
    return out;
}

// Constructs the holder `self` (vtable 0x08CC4310) from source, other and flag: allocates its object,
// copies and retains the source's shared members, initializes subobjects, formats a name and registers it.
GT_FUNCTION(0x088FC794u, func_088FC794, Void, (Game &game, u32 self, u32 source, u32 other, u32 flag)) {
    Frame frame(game, 0x70u);
    const u32 masked_flag = flag & 0xFFu;
    put(game, self, 0x08CC4310u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x3Cu));
    (void)func_08B28D34(game, object);
    put(game, object + 0x2Cu, 0u);
    put8(game, object + 0x30u, 0u);
    put(game, object + 0x34u, 0u);
    put(game, object + 0x38u, 0u);
    put(game, self + 4u, object);
    put(game, self + 8u, word(game, source));
    const u32 first = word(game, source + 4u);
    put(game, self + 0xCu, first);
    if (first != 0u) count_up(game, first + 4u);
    put(game, self + 0x10u, word(game, source + 8u));
    const u32 second = word(game, source + 0xCu);
    put(game, self + 0x14u, second);
    if (second != 0u) count_up(game, second + 4u);
    const u32 member = self + 4u;
    put8(game, self + 0x30u, masked_flag);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    (void)func_08906A44(game, self + 0x34u, source, other, member);
    put(game, self + 0x3Cu, 0x08CC5470u);
    (void)func_08900A38(game, self + 0x6Cu);
    (void)func_08910FA0(game, self + 0x528u);
    const GuestResult pair = call_virtual(game, other, 0x38u, {other});
    put(game, self + 0x530u, pair.v0);
    put(game, self + 0x534u, pair.v1);
    put(game, self + 0x538u, 0u);
    put(game, self + 0x53Cu, 0u);
    const u32 list = self + 0x540u;
    put(game, list + 4u, list);
    put(game, self + 0x540u, list);
    (void)func_08BC9A34(game, frame.at(8u), self, word(game, self + 0x530u), word(game, self + 0x534u), member);
    (void)func_08BC7ED8(game, word(game, frame.at(8u)));
    release_block(game, word(game, frame.at(0xCu)));
    const u32 text = func_089312DC(game, word(game, self + 0x530u), word(game, self + 0x534u));
    (void)gt_libc_snprintf(game, frame.at(0x10u), 0x40u, 0x08CA0F4Cu, text);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    (void)func_08BC0808(game, self + 0x538u, source, frame.at(0x10u), member, 0x10u, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));
}

// Builds the holder object at `self` from the shared source `source`, the object `other` and a byte `flag`.
GT_FUNCTION(0x088FCA30u, func_088FCA30, Void, (Game &game, u32 self, u32 source, u32 other, u32 flag)) {
    Frame frame(game, 0x70u);
    put(game, self, 0x08CC4310u);
    const u64 allocated = func_08B62344(game, 0x3Cu);
    const u32 object = static_cast<u32>(allocated);
    (void)func_08B28D34(game, object);
    put(game, object + 0x2Cu, 0u);
    put8(game, object + 0x30u, 0u);
    put(game, object + 0x34u, 0u);
    put(game, object + 0x38u, 0u);
    put(game, self + 4u, object);
    put(game, self + 8u, word(game, source));
    const u32 first = word(game, source + 4u);
    put(game, self + 0xCu, first);
    if (first != 0u) count_up(game, first + 4u);
    put(game, self + 0x10u, word(game, source + 8u));
    const u32 second = word(game, source + 0xCu);
    put(game, self + 0x14u, second);
    if (second != 0u) count_up(game, second + 4u);
    const u32 member = self + 4u;
    put8(game, self + 0x30u, flag);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    func_08906A44(game, self + 0x34u, source, other, member);
    put(game, self + 0x3Cu, 0x08CC5470u);
    func_08900A38(game, self + 0x6Cu);
    func_08910FA0(game, self + 0x528u);
    const GuestResult pair = call_virtual(game, other, 0x38u, {other});
    put(game, self + 0x530u, pair.v0);
    put(game, self + 0x534u, pair.v1);
    put(game, self + 0x538u, 0u);
    put(game, self + 0x53Cu, 0u);
    const u32 list = self + 0x540u;
    put(game, list + 4u, list);
    put(game, self + 0x540u, list);
    func_08BC9A34(game, frame.at(8u), self, word(game, self + 0x530u), word(game, self + 0x534u), member);
    func_08BC7ED8(game, word(game, frame.at(8u)));
    release_block(game, word(game, frame.at(0xCu)));
    const u32 text = func_089312DC(game, word(game, self + 0x530u), word(game, self + 0x534u));
    gt_libc_snprintf(game, frame.at(0x10u), 0x40u, 0x08CA0F4Cu, text);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08BC0808(game, self + 0x538u, source, frame.at(0x10u), member, 0x10u, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));
}

// Creates a task object, swaps it into the owner's shared pointer and runs (or queues) the owner's callback.
GT_FUNCTION(0x088FCCCCu, func_088FCCCC, Void, (Game &game, u32 owner, u32 parameter, u32 option)) {
    Frame frame(game, 0x50u);
    const u32 holder = word(game, owner + 0x28u);
    const u32 task = static_cast<u32>(func_08B62344(game, 0x548u));
    func_088FCA30(game, task, parameter, option, 1u);
    put(game, task, 0x08CC4300u);
    put(game, frame.at(0u), task);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control, 0x08CC4370u);
    put(game, control + 4u, 1u);
    put(game, control + 0xCu, task);
    put(game, control + 8u, 1u);
    put(game, frame.at(4u), control);
    func_08B8E380(game, frame.at(4u), task, task, 1u);

    const u32 previous_object = word(game, holder);
    const u32 new_object = word(game, frame.at(0u));
    put(game, frame.at(0u), previous_object);
    put(game, holder, new_object);
    const u32 new_control = word(game, frame.at(4u));
    put(game, frame.at(4u), word(game, holder + 4u));
    put(game, holder + 4u, new_control);

    // The original's ll/sc loops: atomic add, returning the old value.
    const auto add = [&game](u32 address, s32 delta) {
        const u32 old = word(game, address);
        put(game, address, old + static_cast<u32>(delta));
        return old;
    };
    const auto release = [&](u32 block) {
        if (add(block + 4u, -1) == 1u) {
            call_pointer(game, word(game, word(game, block) + 8u), {block});
            if (add(block + 8u, -1) == 1u) call_pointer(game, word(game, word(game, block) + 0xCu), {block});
        }
    };

    const u32 previous_control = word(game, frame.at(4u));
    if (previous_control != 0u) release(previous_control);

    const u32 current = word(game, word(game, owner + 0x28u));
    const u32 constant_second = word(game, 0x08C8A4DCu);
    const u32 constant_first = word(game, 0x08C8A4D8u);
    put(game, frame.at(0xCu), constant_second);
    const u32 slot = current + 4u;
    put(game, frame.at(8u), constant_first);
    const u64 both = func_08BBC08C(game, frame.at(8u));
    put(game, frame.at(0x10u), static_cast<u32>(both));
    put(game, frame.at(0x14u), static_cast<u32>(both >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(both));
    put(game, frame.at(0x24u), static_cast<u32>(both >> 32));

    const u32 pair_value = word(game, owner + 0x28u);
    const u32 shared_control = word(game, pair_value + 4u);
    const u32 shared_object = word(game, pair_value);
    if (shared_control != 0u) add(shared_control + 4u, 1);
    const u32 queue = word(game, slot);
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 function = word(game, frame.at(0x10u));
    if (shared_control != 0u) add(shared_control + 4u, 1);
    func_08B34888(game, queue);

    if (word(game, queue + 0x2Cu) == 0u) {
        const u32 self = shared_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) == 0u ? function : word(game, word(game, self) + function);
        call_pointer(game, target, {self});
    } else {
        const u32 callback_slot = queue + 0x34u;
        if (shared_control != 0u) add(shared_control + 4u, 1);
        const u32 callback = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, callback, 0x08CC4388u);
        put(game, callback + 4u, shared_object);
        put(game, callback + 8u, shared_control);
        if (shared_control != 0u) add(shared_control + 4u, 1);
        put(game, callback + 0x10u, adjustment);
        put(game, callback + 0xCu, function);
        const u32 stored = word(game, callback_slot);
        if (stored != callback) {
            const u32 deleter = word(game, callback_slot + 4u);
            if (deleter == 0u) {
                put(game, callback_slot, callback);
            } else {
                call_pointer(game, word(game, word(game, deleter)), {deleter, stored});
                put(game, callback_slot + 4u, 0u);
                put(game, callback_slot, 0u);
                put(game, callback_slot, callback);
            }
            if (s8_at(game, 0x08D761B0u) == 0 &&
                static_cast<u32>(func_08B6441C(game, 0x08D761B0u)) != 0u) {
                put(game, 0x08D76448u, 0x08CC43A0u);
                func_08B64494(game, 0x08D761B0u);
            }
            put(game, callback_slot + 4u, 0x08D76448u);
        }
        if (shared_control != 0u) release(shared_control);
    }

    func_08B34B24(game, queue);
    if (shared_control != 0u) {
        release(shared_control);
        release(shared_control);
    }
}

// Installs a new member into self when the source passes the check and other accepts it, then returns whether it succeeded.
// Arguments are self (object to update), source and other (objects checked and paired).
GT_FUNCTION(0x088FD508u, func_088FD508, Word, (Game &game, u32 self, u32 source, u32 other)) {
    Frame frame(game, 0x50u);

    if (func_089624FC(game, source) == 0u || other == 0u) return 0u;
    const GuestResult accepted = call_virtual(game, other, 0x38u, {other});
    if (accepted.v0 == 0xFFFFFFFFu && accepted.v1 == 0xFFFFFFFFu) return 0u;

    const u32 object = static_cast<u32>(func_08B62344(game, 0x548u));
    func_088FCA30(game, object, source, other, 0u);
    put(game, object, 0x08CC51A8u);
    put(game, frame.at(0u), object);

    const u32 made = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, made + 4u, 1u);
    put(game, made, 0x08CC51B8u);
    put(game, made + 8u, 1u);
    put(game, made + 0xCu, object);
    put(game, frame.at(4u), made);
    func_08B8E380(game, frame.at(4u), object, object, 1u);

    const u32 previous = word(game, self + 0x14u);
    const u32 installed_object = word(game, frame.at(0u));
    const u32 installed_holder = word(game, frame.at(4u));
    put(game, frame.at(0u), word(game, self + 0x10u));
    put(game, self + 0x14u, installed_holder);
    put(game, self + 0x10u, installed_object);
    put(game, frame.at(4u), previous);
    release_block(game, previous);

    const u32 current_object = previous == 0u ? installed_object : word(game, self + 0x10u);
    const u32 owner_address = current_object + 4u;
    const u32 pair_second = word(game, 0x08C8A4E8u + 4u);
    const u32 pair_first = word(game, 0x08C8A4E8u);
    put(game, frame.at(0xCu), pair_second);
    put(game, frame.at(8u), pair_first);
    const u64 member = func_08BBC08C(game, frame.at(8u));
    const u32 keep = word(game, self + 0x14u);
    put(game, frame.at(0x10u), static_cast<u32>(member));
    put(game, frame.at(0x14u), static_cast<u32>(member >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(member));
    put(game, frame.at(0x24u), static_cast<u32>(member >> 32));
    const u32 target_object = word(game, self + 0x10u);
    retain_block(game, keep);
    const u32 owner = word(game, owner_address);
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 member_function = word(game, frame.at(0x10u));
    retain_block(game, keep);
    func_08B34888(game, owner);

    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 argument = target_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) != 0u ? word(game, word(game, argument) + member_function) : member_function;
        call_pointer(game, target, {argument});
    } else {
        const u32 slot = owner + 0x34u;
        retain_block(game, keep);
        const u32 node = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, node, 0x08CC51D0u);
        put(game, node + 4u, target_object);
        put(game, node + 8u, keep);
        retain_block(game, keep);
        put(game, node + 0x10u, adjustment);
        put(game, node + 0xCu, member_function);
        if (word(game, slot) != node) {
            const u32 old_node = word(game, slot + 4u);
            if (old_node == 0u) {
                put(game, slot, node);
            } else {
                call_pointer(game, word(game, word(game, old_node)), {old_node});
                put(game, slot + 4u, 0u);
                put(game, slot, 0u);
                put(game, slot, node);
            }
            if (static_cast<s32>(s8_at(game, 0x08D761B8u)) == 0 &&
                static_cast<u32>(func_08B6441C(game, 0x08D761B8u)) != 0u) {
                put(game, 0x08D76498u, 0x08CC51E8u);
                func_08B64494(game, 0x08D761B8u);
            }
            put(game, slot + 4u, 0x08D76498u);
        }
        release_block(game, keep);
    }

    func_08B34B24(game, owner);
    release_block(game, keep);
    release_block(game, keep);
    return 1u;
}

GT_FUNCTION(0x088FD968u, func_088FD968, Word, (Game &game)) {
    return word(game, 0x08CE9EF8u);
}

// func_088FD974(v): the global 0x08CE9EF8 = v.
GT_FUNCTION(0x088FD974u, func_088FD974, Void, (Game &game, u32 a0)) {
    put(game, 0x08CE9EF8u, a0);
}

// A byte of the block, less 0x80, when its magic matches.
GT_FUNCTION(0x088FD980u, func_088FD980, Word, (Game &game, u32 block)) {
    const u32 magic = __builtin_bswap32(word(game, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = u8_at(game, block + 0x28u) - 0x80u;
    return result;
}

// func_088FD9D0() -> the byte at +0x10 of what func_088FD9AC() returns.
GT_FUNCTION(0x088FD9D0u, func_088FD9D0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_088FD9AC(game, a0);
    return u8_at(game, object + 0x10u);
}

// 0x088FD9F0 (a0 = a header {count, base}, a1 = an addend): the base word at +4 is a big-endian offset, its own value plus the
// addend, and then for every index below a big-endian count the big-endian word of the table at base + index * 4 is increased by
// the addend (the engine's out-of-order record array; entries that are zero stay zero).
GT_FUNCTION(0x088FD9F0u, func_088FD9F0, Void, (Game &game, u32 self, u32 addend)) {
    put(game, self + 4u, __builtin_bswap32((__builtin_bswap32(word(game, self + 4u)) + addend)));
    u32 count_word = word(game, self);
    for (u32 index = 0u; __builtin_bswap32(count_word) > index; ++index) {
        const u32 at = index * 4u + __builtin_bswap32(word(game, self + 4u));
        const u32 entry = __builtin_bswap32(word(game, at));
        if (entry == 0u) continue;
        put(game, at, __builtin_bswap32((addend + entry)));
        count_word = word(game, self);
    }
      // the loop test's `sltu` result on the way out
}

// func_088FDA60() -> the byte-reversed word func_088FD9AC() points at.
GT_FUNCTION(0x088FDA60u, func_088FDA60, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_088FD9AC(game, a0);
    return __builtin_bswap32(word(game, object));
}

// A byte-swapped word of the block when its magic matches.
GT_FUNCTION(0x088FDB00u, func_088FDB00, Word, (Game &game, u32 block)) {
    const u32 magic = __builtin_bswap32(word(game, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(word(game, block + 0x18u));
    return result;
}

// func_088FDB00 with other constants:
GT_FUNCTION(0x088FDB2Cu, func_088FDB2C, Word, (Game &game, u32 block)) {
    const u32 magic = __builtin_bswap32(word(game, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(word(game, block + 0x20u));
    return result;
}

// Reads one value of a big-endian "Gcif" table; 0 when the magic is wrong.
GT_FUNCTION(0x088FDB58u, func_088FDB58, Float, (Game &game, u32 self, u32 a1)) {
    const u32 magic = __builtin_bswap32(word(game, self));
    const u32 offset = a1 << 2;
    if (magic != 0x47636966u) return 0.0f;
    const u32 entry = __builtin_bswap32(word(game, self + 0x24u)) + offset;
    const u32 where = __builtin_bswap32(word(game, entry));
    const u32 bits = __builtin_bswap32(word(game, where));
    return std::bit_cast<float>(bits);
}

// func_088FDCF4(a0, a1) -> func_088FDB9C(a0, a1) - func_088FDC78(a0, a1) (floats; f20 holds the first across the call).
GT_FUNCTION(0x088FDCF4u, func_088FDCF4, Float, (Game &game, u32 first, u32 second)) {
    float kept_f20 = 0.0f;
    Frame frame(game, 0x20u);
    const float answer = func_088FDB9C(game, first, second);
    kept_f20 = answer;
    const float answer_2 = func_088FDC78(game, first, second);
    return kept_f20 - answer_2;
}

// 0x088FDD40 (a0 = object): v0 = 0x088FD9AC(a0); f0 = the byte-swapped word at +0xC of v0 (v1 holds it too).
GT_FUNCTION(0x088FDD40u, func_088FDD40, Float, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 result = func_088FD9AC(game, a0);
    kept_v1 = __builtin_bswap32(word(game, result + 0xCu));
    return std::bit_cast<float>(kept_v1);
}

// func_088FDB58 with other constants:
GT_FUNCTION(0x088FDD90u, func_088FDD90, Float, (Game &game, u32 self, u32 a1)) {
    const u32 magic = __builtin_bswap32(word(game, self));
    const u32 offset = a1 << 2;
    if (magic != 0x47636966u) return 0.0f;
    const u32 entry = __builtin_bswap32(word(game, self + 0x1Cu)) + offset;
    const u32 where = __builtin_bswap32(word(game, entry));
    const u32 bits = __builtin_bswap32(word(game, where));
    return std::bit_cast<float>(bits);
}

GT_FUNCTION(0x088FDF80u, func_088FDF80, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

// func_088FDF8C(this): +0x4 = +0x0 = 0.
GT_FUNCTION(0x088FDF8Cu, func_088FDF8C, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0, 0u);
}

GT_FUNCTION(0x088FDFD0u, func_088FDFD0, Void, (Game &game, u32 a0)) {
    func_088FDF98(game, a0);
}

GT_FUNCTION(0x088FDFD8u, func_088FDFD8, Void, (Game &game, u32 a0)) {
    func_088FDF98(game, a0);
}

// 0x088FDFE0: a0 is a node of a circular list whose word at +0 is the link. Nothing happens when a0 is 0 or linked to itself
// (v0 = the link then). Otherwise delta = a0 - link, the words at +4..+0x14 each get delta added, and the link becomes a0.
// v0 and v1 end as the new +0x14 and +4 words.
GT_FUNCTION(0x088FDFE0u, func_088FDFE0, Void, (Game &game, u32 node)) {
    if (node == 0u) return;
    const u32 link = word(game, node);
    if (link == node) return;
    const u32 delta = node - link;
    const u32 forward = word(game, node + 4u);
    const u32 a1_value = word(game, node + 0xCu);
    const u32 a0_value = word(game, node + 8u);
    const u32 a2_value = word(game, node + 0x10u);
    const u32 v0_value = word(game, node + 0x14u);
    put(game, node, node);
    put(game, node + 0x14u, delta + v0_value);
    put(game, node + 4u, delta + forward);
    put(game, node + 8u, delta + a0_value);
    put(game, node + 0xCu, delta + a1_value);
    put(game, node + 0x10u, delta + a2_value);
}

// Calls 0x088FDF98 with (this, value); stores value at *this in its delay slot; then if value != 0, tail call 0x088FDFE0 with value,
// else return the callee's v0.
GT_FUNCTION(0x088FE03Cu, func_088FE03C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    func_088FDF98(game, self);
    put(game, self, value);
    if (value != 0u) { frame.close(); func_088FDFE0(game, value); }
}

GT_FUNCTION(0x088FE2A4u, func_088FE2A4, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x8u);
}

// func_088FE2AC(this) -> the byte +0xA.
GT_FUNCTION(0x088FE2ACu, func_088FE2AC, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 10u);
}

// func_088FE2B4(this): byte +0xC = func_088FE2A4(this), byte +0x8 = 0.
GT_FUNCTION(0x088FE2B4u, func_088FE2B4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 value = func_088FE2A4(game, self);
    put8(game, self + 12u, value);
    put8(game, self + 8u, 0u);
}

// func_08835150 with other constants:
GT_FUNCTION(0x088FE2E0u, func_088FE2E0, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x9u) ^ 0x1u;
}

GT_FUNCTION(0x088FE2ECu, func_088FE2EC, Void, (Game &game, u32 self)) {
    put8(game, self + 9u, 0u);
}

GT_FUNCTION(0x088FE2F4u, func_088FE2F4, Void, (Game &)) {
}

// func_088FE2FC(this) -> the word +0x34 of the object +0x0.
GT_FUNCTION(0x088FE2FCu, func_088FE2FC, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return word(game, kept_v1 + 52u);
}

// 0x088FE308 (a0 = an object): 0x08B344E0(object + 0x10), byte +0xB = 0, 0x0896275C(object->+0x10), 0x08B36018 of
// object->+0x44 with (0, 0x20), then a tail call 0x08B3457C(object + 0x10).
GT_FUNCTION(0x088FE308u, func_088FE308, Void, (Game &game, u32 self)) {
    const u32 area = self + 0x10u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, area);
        put8(game, self + 0xBu, 0u);
        func_0896275C(game, word(game, self) + 0x10u);
        gt_libc_memset(game, word(game, self) + 0x44u, 0u, 0x20u);
    }
    gt_libc_page_heap_heap_unlock(game, area);
}

GT_FUNCTION(0x088FE364u, func_088FE364, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(16);
}

GT_FUNCTION(0x088FE370u, func_088FE370, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 48u, value);
    return word(game, self);
}

GT_FUNCTION(0x088FE37Cu, func_088FE37C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 48u);
}

GT_FUNCTION(0x088FE388u, func_088FE388, Word, (Game &game, u32 self)) {
    return func_088FAED4(game, word(game, self));
}

GT_FUNCTION(0x088FE390u, func_088FE390, Word, (Game &game, u32 self)) {
    return func_088FAF74(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x088FE398u, func_088FE398, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 60u);
}

GT_FUNCTION(0x088FE3A4u, func_088FE3A4, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, word(game, a0) + 32u);
    const u32 inner = owner == 0u ? 0u : word(game, owner + 72u);
    return word(game, inner + 104u);
}

// func_088FE3C0(this, i, float pos[3], float rot[3]) -> whether i is a valid point of the path (+0x0,
// count func_088FAED4): its position (func_088FAF3C) and heading + pi (func_088FAEFC) as a rotation.
GT_FUNCTION(0x088FE3C0u, func_088FE3C0, Word, (Game &game, u32 self, u32 a1, u32 pos, u32 rot)) {
    const auto i = static_cast<s32>(a1);
    Frame frame(game, 0x20u);
    const auto count = static_cast<s32>(func_088FAED4(game, word(game, self)));
    if (i < 0 || !(i < count)) return 0u;
    const u32 point = func_088FAF3C(game, word(game, self), a1);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, pos + k, word(game, point + k));
    put(game, rot, 0u);
    const float heading = func_088FAEFC(game, word(game, self), a1);
    put(game, rot + 8u, 0u);
    put_float(game, rot + 4u, heading + std::bit_cast<float>(0x40490FDBu));
    return 1u;
}

// Entry lookup: count = 0x088FAF74(word(a0)). For index a1 with 0 <= index < count, 0x088FAF9C(word(a0), index) gives the
// entry; its three words are copied to a2, a3 gets 0 at +0 and +8 and (fourth float of the entry + pi) at +4.
// Returns 1; otherwise nothing is written and 0 is returned.
GT_FUNCTION(0x088FE470u, func_088FE470, Word, (Game &game, u32 list, s32 index, u32 out, u32 pad)) {
    float kept_f0 = 0.0f;
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(func_088FAF74(game, word(game, list)));
    if (index >= 0 && index < count) {
        const u32 entry = func_088FAF9C(game, word(game, list), static_cast<u32>(index));
        put(game, out, word(game, entry));
        put(game, out + 4u, word(game, entry + 4u));
        put(game, out + 8u, word(game, entry + 8u));
        put(game, pad, 0u);
        const float pi = std::bit_cast<float>(0x40490FDBu);
        const float fourth = float_at(game, entry + 0xCu);
        put(game, pad + 8u, 0u);
        kept_f0 = fourth + pi;
        put_float(game, pad + 4u, kept_f0);
        return 1u;
    } else {
        return 0u;
    }
}

// func_088FE518(holder) -> the object it points to when that object's word at +0x20 is set, else 0.
GT_FUNCTION(0x088FE518u, func_088FE518, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    return word(game, object + 0x20u) != 0u ? object : 0u;
}

// func_088FE528(self, index): when self->+0->+0x28 (a table, count byte-swapped at +0x18) has index < count:
// r = func_08BCF6F4(func_089076F0(table, index), func_08907694(table, 1)) is stored at +0x64 of self->+0->+0x20->+0x48.
GT_FUNCTION(0x088FE528u, func_088FE528, Void, (Game &game, u32 self, u32 index)) {
    const u32 base = word(game, self);
    const u32 table = word(game, base + 0x28u);
    if (table == 0u || !(signed_of(index) < signed_of(__builtin_bswap32(word(game, table + 0x18u))))) return;
    Frame frame(game, 0x10u);
    const u32 owner = word(game, base + 0x20u);
    const u32 target = owner != 0u ? word(game, owner + 0x48u) : 0u;
    const u32 first = func_089076F0(game, table, index);
    const u32 second = func_08907694(game, word(game, word(game, self) + 0x28u), 1u);
    put(game, target + 0x64u, func_08BCF6F4(game, first, second));
}

// func_088FE620(self) -> 0 when self->+0->+0x20 is 0; -1 when its +0x48->+0x18 (a list) is 0; 0 when func_08AF9500(list)
// is 0; otherwise the position of that element: (element - list->+0x30) / 16 divided exactly by 3 (the multiply by the
// inverse 0xAAAAAAAB keeps the low word), halved toward zero.
GT_FUNCTION(0x088FE620u, func_088FE620, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, word(game, a0) + 0x20u);
    if (owner == 0u) {
        return 0u;
    }
    const u32 list = word(game, word(game, owner + 0x48u) + 0x18u);
    if (list == 0u) {
        return 0xFFFFFFFFu;
    }
    Frame frame(game, 0x10u);
    const u32 element = func_08AF9500(game, list, a1);
    if (element == 0u) {
        return 0u;
    }
    const u32 units = static_cast<u32>(signed_of(element - word(game, list + 0x30u)) >> 4);
    const u32 thirds = units * 0xAAAAAAABu;
    return static_cast<u32>(signed_of(thirds + (thirds >> 31)) >> 1);
}

// func_088FE6A0 / func_088FE3A4(this) -> the word +0x64 / +0x68 of the object +0x48 of the object +0x20 of the object
// +0x0 (reading from address 0x64 / 0x68 without one).
GT_FUNCTION(0x088FE6A0u, func_088FE6A0, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, word(game, a0) + 32u);
    const u32 inner = owner == 0u ? 0u : word(game, owner + 72u);
    return word(game, inner + 100u);
}

// Takes the lock at self + 0x10, clears the flag bytes (+9, +8, +0xC), then empties the five (word, shared block) pairs
// of the record at word(self), releasing each non-null block and re-reading the record after each release; then unlocks.
GT_FUNCTION(0x088FE6BCu, func_088FE6BC, Void, (Game &game, u32 self)) {
    const u32 lock = self + 0x10u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    put8(game, self + 9u, 0u);
    put8(game, self + 8u, 0u);
    put8(game, self + 0xCu, 0u);
    const u32 pairs[4][2] = {{0x28u, 0x2Cu}, {0x20u, 0x24u}, {8u, 0xCu}, {0x34u, 0x38u}};
    for (const auto &entry : pairs) {
        const u32 record = word(game, self);
        if (word(game, record + entry[0]) == 0u) continue;
        const u32 block = word(game, record + entry[1]);
        put(game, record + entry[0], 0u);
        put(game, record + entry[1], 0u);
        if (block != 0u) release_block(game, block);
    }
    const u32 record = word(game, self);
    const u32 last = word(game, record + 0x40u);
    put(game, record + 0x3Cu, 0u);
    put(game, record + 0x40u, 0u);
    if (last != 0u) release_block(game, last);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0x088FEA18: resets the record at a0+0x10 and a0+0xB, then, when the object at a0+4 is set, calls its vtable slot 0 and clears the pair.
GT_FUNCTION(0x088FEA18u, func_088FEA18, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self + 0x10u);
    put8(game, self + 0xBu, static_cast<u8>(0));
    func_088FE6BC(game, self);
    func_088FE308(game, self);
    gt_libc_page_heap_heap_unlock(game, self + 0x10u);
    result = func_08B28DC4(game, self + 0x10u);
    const u32 obj = word(game, self + 4u);
    if (obj != 0u) {
        const u32 vtable = word(game, obj);
        const u32 fn = word(game, vtable);
        result = call_pointer(game, fn, {obj, word(game, self)}).v0;
        put(game, self, 0u);
        put(game, self + 4u, 0u);
    }
    return result;
}

// 0x088FEB9C(self, source): w = self[0]; w[0x10] = source[0]; when it differs from w[0x14], that member becomes
// source[4] through the counted assignment; w[0x18] = source[8]; when it differs from w[0x1C], that member becomes
// source[0xC] the same way; self[0xB] (byte) = 1, v0 = 1.
GT_FUNCTION(0x088FEB9Cu, func_088FEB9C, Void, (Game &game, u32 self, u32 source)) {
    const u32 w = word(game, self);
    const u32 members = w + 0x10u;
    const u32 old_first = word(game, members + 4u);
    put(game, members, word(game, source));
    const u32 first = word(game, source + 4u);
    if (first != old_first) {
                                u32 slot = members + 4u;
                                if (first != 0u) put(game, first + 4u, word(game, first + 4u) + 1u);
                                const u32 old = word(game, slot);
                                if (old != 0u) {
                                    const u32 strong = word(game, old + 4u);
                                    put(game, old + 4u, strong - 1u);
                                    if (strong == 1u) {
                                                          call_pointer(game, word(game, word(game, old) + 8u), {old, first});
                                                          const u32 weak = word(game, old + 8u);
                                                          put(game, old + 8u, weak - 1u);
                                                          if (weak == 1u) (void)call_pointer(game, word(game, word(game, old) + 0xCu), {old, first});
                                                      }
                                }
                                put(game, slot, first);
                            }
    const u32 old_second = word(game, members + 0xCu);
    put(game, members + 8u, word(game, source + 8u));
    const u32 second = word(game, source + 0xCu);
    if (second != old_second) {
                                  u32 slot = members + 0xCu;
                                  if (second != 0u) put(game, second + 4u, word(game, second + 4u) + 1u);
                                  const u32 old = word(game, slot);
                                  if (old != 0u) {
                                      const u32 strong = word(game, old + 4u);
                                      put(game, old + 4u, strong - 1u);
                                      if (strong == 1u) {
                                                            call_pointer(game, word(game, word(game, old) + 8u), {old, second});
                                                            const u32 weak = word(game, old + 8u);
                                                            put(game, old + 8u, weak - 1u);
                                                            if (weak == 1u) (void)call_pointer(game, word(game, word(game, old) + 0xCu), {old, second});
                                                        }
                                  }
                                  put(game, slot, second);
                              }
    put8(game, self + 0xBu, 1u);
}

// Assigns a counted pointer {pointer, control} from `source` to `dest`, releasing dest's old control block. A temporary reference
// to source's control is held meanwhile; its last release ends in a jump to slot 0xC. Returns what that leaves in v0.
GT_FUNCTION(0x088FEFC0u, func_088FEFC0, Word, (Game &game, u32 source, u32 dest)) {
    Frame frame(game, 0x10u);
    const u32 control = word(game, source + 4u);
    const u32 pointer = word(game, source);
    retain_block(game, control);
    const u32 old_control = word(game, dest + 4u);
    put(game, dest, pointer);
    u32 result = old_control;
    if (control != old_control) {
        retain_block(game, control);
        const u32 held = word(game, dest + 4u);
        if (held != 0u) {
            result = 1u;
            if (count_down(game, held + 4u)) {
                call_virtual(game, held, 8u, {held});
                if (count_down(game, held + 8u)) result = call_virtual(game, held, 0xCu, {held}).v0;
            }
        }
        put(game, dest + 4u, control);
    }
    if (control == 0u) return result;
    if (!count_down(game, control + 4u)) return 1u;
    call_virtual(game, control, 8u, {control});
    if (!count_down(game, control + 8u)) return 1u;
    const u32 table = word(game, control);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {control}).v0;
}

} // namespace gt::game
