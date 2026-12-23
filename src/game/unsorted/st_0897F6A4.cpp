// Structured rewrites of functions from 0897F6A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897F6A4 {

using namespace gt::game::structured;

// a0 = object, a1 = holder: under the heap lock, appends a node holding a copy of the string in the holder to the list at
// object + 0x1E4, compares it with the list head's entry (0x08B36170), releases the temporary and unlocks; a non-zero
// comparison calls 0x0897E2E0(object).
void func_0897F6A4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF4100u;
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = self + 0x1E4u;

    call(rt, ctx, guest::heap_lock, {kLock});
    const u32 first = word(rt, list);
    if (first != list) {
        give(ctx, list);
        call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), first + 8u});
    } else {
        put(rt, frame.at(0xCu), kEmptyRep + 0xCu);
    }

    // Release the string at `slot` (its node is the pointer - 0xC); a positive count answer keeps it.
    auto release = [&](u32 slot, u32 allocator) {
        const u32 data = word(rt, frame.at(slot));
        const u32 rep = data - 0xCu;
        if (rep == kEmptyRep) return;
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {rep, allocator});
    };
    // Append a node holding a copy of the string at `slot` to the list.
    auto append = [&](u32 slot) {
        const u32 position = word(rt, list);
        const u32 node = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
        if (node + 8u != 0u) call(rt, ctx, 0x08B88F44u, {node + 8u, frame.at(slot)});
        call(rt, ctx, 0x08B5C078u, {node, position});
    };
    const u32 text = word(rt, holder);
    if (word(rt, text - 0xCu) == 0u) {
        put(rt, frame.at(8u), kEmptyRep + 0xCu);
        give(ctx, kEmptyRep + 0xCu);
        append(8u);
        release(8u, frame.at(2u));
    } else {
        give(ctx, kEmptyRep + 0xCu);
        call(rt, ctx, 0x08B85EB8u, {frame.at(4u), text, frame.at(3u)});
        append(4u);
        release(4u, frame.at(1u));
    }

    const u32 head = word(rt, list);
    const u32 other = word(rt, frame.at(0xCu));
    const u32 entry = word(rt, head + 8u);
    const u32 other_rep = other - 0xCu;
    const u32 length = word(rt, entry - 0xCu);
    const u32 other_length = word(rt, other - 0xCu);
    put(rt, frame.at(0x10u), length);
    put(rt, frame.at(0x14u), other_length);
    const u32 shorter = other_length < length ? frame.at(0x14u) : frame.at(0x10u);
    u32 result = length - other_length;
    const u32 order = call(rt, ctx, guest::memcmp, {entry, other, word(rt, shorter)});
    if (order != 0u) result = order;
    if (other_rep != kEmptyRep) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {other - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {other_rep, frame.at(0u)});
    }
    call(rt, ctx, guest::heap_unlock, {kLock});
    if (result != 0u) call(rt, ctx, 0x0897E2E0u, {self});
}

// When mode (a2) is 1: if the object referenced by a3 is an instance of the class from 0x089B92A4, its list of children
// is sorted into two containers of a new object; that object (or a default one) is then given to 0x089C7F40.
void func_089C80DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 target_holder = frame.at(4u);
    const u32 result_holder = frame.at(8u);
    call(rt, ctx, 0x089C5850u, {target_holder});
    call(rt, ctx, 0x08A02AB8u, {result_holder});
    const u32 source = word(rt, value_ref);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    const u32 wanted_class = call(rt, ctx, 0x089B92A4u);
    if (call(rt, ctx, guest::isInstanceOf, {source, wanted_class}) != 0u) {
        const u32 tree_holder = frame.at(0xCu);
        call(rt, ctx, 0x089B9660u, {tree_holder, value_ref});
        const u32 tree = word(rt, tree_holder);
        if (tree == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6608u});
        u32 next = 0u;
        for (u32 node = word(rt, tree + 0x70u); node != 0u; node = next) {
            next = word(rt, node + 0x54u);
            const u32 first_kind = call_virtual(rt, ctx, node, 0x178u, {node});
            const u32 second_kind = call_virtual(rt, ctx, node, 0x16Cu, {node});
            if (first_kind != 0u) {
                const u32 result = word(rt, result_holder);
                if (result == 0u) call(rt, ctx, guest::null_object_check, {0x08CA65FCu});
                call(rt, ctx, 0x089B8F30u, {result + 0x84u, first_kind});
            } else if (second_kind != 0u) {
                const u32 result = word(rt, result_holder);
                if (result == 0u) call(rt, ctx, guest::null_object_check, {0x08CA65FCu});
                call(rt, ctx, 0x089B8F30u, {result + 0xE8u, second_kind});
            }
        }
        call(rt, ctx, guest::holder_destroy, {tree_holder});
    } else {
        const u32 default_holder = frame.at(0u);
        call(rt, ctx, 0x08A01338u, {default_holder, value_ref});
        call(rt, ctx, guest::holder_reset, {result_holder, word(rt, default_holder)});
        call(rt, ctx, guest::holder_destroy, {default_holder});
    }
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
    call(rt, ctx, 0x089C7F40u, {target, result_holder});
    call(rt, ctx, guest::holder_destroy, {result_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Reads a float from the stream a1 (tag 0x08CCD9F0) and stores it at self+0x138 and +0x13C.
void func_089D4968(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0xCu), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD9F0u);
    const u32 reader = word(rt, word(rt, source) + 8u);
    call_pointer(rt, ctx, reader, {source, frame.at(8u)});
    const u32 cell = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    const u32 text = cell - 0xCu;
    give(ctx, 0x08CCD990u);
    if (text != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text, frame.at(0u)});
        }
    }
    const float value = float_at(rt, frame.at(4u));
    put_float(rt, self + 0x138u, value);
    put_float(rt, self + 0x13Cu, value);
    give_float(ctx, value);
}

// Advances the position self+0xA0 toward the wanted position (a1): getter 0x089A8DFC or float(self+0x90) + 0x089A8E8C when byte
// self+0x8D is clear; returns 1 when the position was clamped to float(self+0x9C), else 0, and stores it through 0x089D9B88.
void func_089D9B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    float wanted;
    if (u8_at(rt, self + 0x8Du) != 0u) {
        wanted = call_float(rt, ctx, 0x089A8DFCu, {arg});
    } else {
        const float base = float_at(rt, self + 0x90u);
        wanted = base + call_float(rt, ctx, 0x089A8E8Cu, {arg});
    }
    const float current = call_float(rt, ctx, 0x089D8410u, {self});
    const float limit = float_at(rt, self + 0x9Cu);
    u32 clamped = 0u;
    if (!(limit - current < wanted)) {
        // nothing to move
    } else {
        const float minimum = call_float(rt, ctx, 0x089D83F4u, {self});
        const s32 steps = s32_at(rt, self + 0x80u);
        const float span = wanted - minimum;
        const float room = limit - (current + minimum);
        if (steps <= 0) {
            wanted = minimum;
            if (0.0f < room) wanted = minimum + call_float(rt, ctx, 0x08B6728Cu, {}, {span, room});
        } else {
            u32 step;
            if (u8_at(rt, self + 0x8Du) == 0u) {
                step = word(rt, self + 0xA0u) + 1u;
                put(rt, self + 0xA0u, step);
            } else if (0.0f < room) {
                step = static_cast<u32>(gt::trunc_word(span / room));
                put(rt, self + 0xA0u, step);
            } else {
                step = static_cast<u32>(steps);
                put(rt, self + 0xA0u, step);
            }
            if (static_cast<s32>(step) < steps) {
                if (0.0f < room) {
                    const float extra = call_float(rt, ctx, 0x08B6728Cu, {}, {span, room});
                    wanted = extra + call_float(rt, ctx, 0x089D83F4u, {self});
                } else {
                    wanted = call_float(rt, ctx, 0x089D83F4u, {self});
                }
            } else {
                put(rt, self + 0xA0u, static_cast<u32>(steps));
                if (limit < wanted) {
                    wanted = limit;
                    clamped = 1u;
                }
            }
        }
    }
    call(rt, ctx, 0x089D9B88u, {self}, {wanted});
    give(ctx, clamped);
}

} // namespace st_0897F6A4
} // namespace gt::game

GT_DECOMP(0x0897F6A4u, gt::game::st_0897F6A4::func_0897F6A4, gt::ReturnKind::Word);
GT_DECOMP(0x089C80DCu, gt::game::st_0897F6A4::func_089C80DC, gt::ReturnKind::Word);
GT_DECOMP(0x089D4968u, gt::game::st_0897F6A4::func_089D4968, gt::ReturnKind::Word);
GT_DECOMP(0x089D9B90u, gt::game::st_0897F6A4::func_089D9B90, gt::ReturnKind::Word);
