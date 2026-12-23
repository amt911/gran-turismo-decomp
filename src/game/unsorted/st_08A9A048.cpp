// Structured rewrites of functions from 08A9A048 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9A048 {

using namespace gt::game::structured;

// Appends the entry for range (the range's count is (end - first) / 4) to the object keyed by *range, then creates an integer
// object (0x08A85B1C) for the owner; answers the owner.
void func_08A9A048(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 range = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, range + 0x14u);
    const u32 last = word(rt, range + 0x18u);
    call(rt, ctx, 0x08A98CDCu, {range, word(rt, range), 0u, static_cast<u32>(signed_of(last - first) >> 2)});
    call(rt, ctx, 0x08A85B1Cu, {owner, given(ctx)});
    give(ctx, owner);
}

// Prepares the object at source + 0x14 (0x08C2F2E4) and stores argument in self through 0x08A76ABC; answers self.
void func_08A9A948(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 argument_value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C2F2E4u, {source + 0x14u, word(rt, source + 0x14u)});
    call(rt, ctx, 0x08A76ABCu, {self, argument_value});
    give(ctx, self);
}

// When selector (a2) is 1, builds a handle (0x08A98674) and wraps it through 0x08A9A948 into the output; replaces *self with the
// output when it differs and releases both temporaries. Answers 1.
void func_08A9A994(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = argument(ctx, 0);
    const u32 handle_slot = frame.at(4u);
    const u32 out_slot = frame.at(0u);
    const u32 extra = argument(ctx, 3);
    give(ctx, 1u);
    if (argument(ctx, 2) == 1u) {
        call(rt, ctx, 0x08A98674u, {handle_slot});
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB23CCu});
        call(rt, ctx, 0x08A9A948u, {out_slot, handle, extra});
        if (self != out_slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, out_slot)});
        call(rt, ctx, 0x08A5B9ECu, {out_slot});
        call(rt, ctx, 0x08A5B9ECu, {handle_slot});
    }
}

// When selector (a2) is 1, builds a handle (0x08A98674) and appends value to the container at owner + 0x14 (0x08B8A03C when
// full, otherwise a slot at the end), then releases the handle. Answers 1.
void func_08A9AA30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    const u32 value = argument(ctx, 3);
    if (argument(ctx, 2) == 1u) {
        call(rt, ctx, 0x08A98674u, {frame.at(0u)});
        const u32 owner = word(rt, frame.at(0u));
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB23CCu});
        const u32 begin = owner + 0x14u;
        const u32 current = word(rt, begin + 4u);
        const u32 end = word(rt, begin + 8u);
        if (current == end) {
            call(rt, ctx, 0x08B8A03Cu, {begin, current, value});
        } else {
            u32 slot = current;
            if (current != 0u) {
                call(rt, ctx, 0x08A76ABCu, {current, value});
                slot = word(rt, begin + 4u);
            }
            put(rt, begin + 4u, slot + 4u);
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}

// Under the lock at self + 0x4C, calls 0x08A7CBA8 on the object at self + 0x38 with two values and unlocks; answers the unlock.
void func_08A9BED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 0x4Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 object = word(rt, self + 0x38u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call(rt, ctx, 0x08A7CBA8u, {object, first, second});
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Locks the ring at self + 0x4C, builds a temporary from value (0x08A6D2D4) and appends it to the list at self + 0x74 (+0x14),
// releases the temporary and unlocks; answers the unlock.
void func_08A9C650(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 ring = self + 0x4Cu;
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x08B344E0u, {ring});
    const u32 list = word(rt, self + 0x74u);
    const u32 node = list + 0x14u;
    if (list == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB25E0u});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(0u), value});
    const u32 end = word(rt, node + 4u);
    const u32 capacity = word(rt, node + 8u);
    if (end == capacity) {
        call(rt, ctx, 0x08B8A03Cu, {node, end, frame.at(0u)});
    } else {
        u32 next = end;
        if (end != 0u) {
            call(rt, ctx, 0x08A76ABCu, {end, frame.at(0u)});
            next = word(rt, node + 4u);
        }
        put(rt, node + 4u, next + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08B3457Cu, {ring});
}

// Under the lock at self + 0x4C, looks up key in the map at self + 0xC (0x08C2FA50) and answers the word at +0x14 of the entry
// (0 when it is the sentinel at self + 0x10), then unlocks.
void func_08A9C70C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 member = self + 0x4Cu;
    call(rt, ctx, 0x08B344E0u, {member});
    const u32 found = call(rt, ctx, 0x08C2FA50u, {self + 0xCu, key});
    u32 answer = 0u;
    if (self + 0x10u != found) answer = word(rt, found + 0x14u);
    call(rt, ctx, 0x08B3457Cu, {member});
    give(ctx, answer);
}

// Looks up a method for key (a1) in the map at self (a0) through 0x08A9C70C and calls it with context (a2) when present;
// answers 1 if it was called, 0 otherwise.
void func_08A9C778(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 method = call(rt, ctx, 0x08A9C70Cu, {self, key});
    u32 called = 0u;
    if (method != 0u) {
        call_pointer(rt, ctx, method, {context});
        called = 1u;
    }
    give(ctx, called);
}

// Copies the current singleton (0x08A9DCB0(0)) into self (0x08A5BAB8), then answers the singleton when its byte +0x7C is
// nonzero, otherwise answers 0x08A9C340(singleton).
void func_08A9DD70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x08A9DCB0u, {0u});
    put(rt, frame.at(0u), first);
    call(rt, ctx, 0x08A5BAB8u, {self, frame.at(0u)});
    const u32 probe = call(rt, ctx, 0x08A9DCB0u, {0u});
    if (u8_at(rt, probe + 0x7Cu) != 0u) {
        give(ctx, probe);
        return;
    }
    const u32 made = call(rt, ctx, 0x08A9DCB0u, {0u});
    call(rt, ctx, 0x08A9C340u, {made});
    give(ctx, probe);  // a callee returning its v0 untouched gets the probe the asm left there
}

// Destructor of the object at self: stores the vtable 0x08CD48C0, notifies 0x08A9DCB0(1), releases +0x78, +0x74, +0x4C, the
// two allocator blocks at +0x48 and +0x44 (unless the empty sentinel 0x08D74FD0; 0x08B8542C gets sp+1 / sp), the handles at
// +0x40, +0x3C, +0x38, +0x34, then +0x2C, +0x24, the pair at +0xC (with +0x14) and finally 0x08A5BB5C(self).
void func_08A9DEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD48C0u);
    give(ctx, 0x08CD48C0u);
    call(rt, ctx, 0x08A9DCB0u, {1u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x78u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x74u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    const u32 first = word(rt, self + 0x48u);
    if (first - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
    }
    const u32 second = word(rt, self + 0x44u);
    if (second - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x40u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x3Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x34u});
    call(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    call(rt, ctx, 0x08C301B0u, {self + 0xCu, word(rt, self + 0x14u)});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

// Same destructor as 0x08A9DEE4 (same code), answering the result of 0x08A5BB5C(self).
void func_08A9DFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD48C0u);
    give(ctx, 0x08CD48C0u);
    call(rt, ctx, 0x08A9DCB0u, {1u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x78u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x74u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    const u32 first = word(rt, self + 0x48u);
    if (first - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
    }
    const u32 second = word(rt, self + 0x44u);
    if (second - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x40u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x3Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x34u});
    call(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    call(rt, ctx, 0x08C301B0u, {self + 0xCu, word(rt, self + 0x14u)});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

// Calls 0x08BEED1C on the object at self + 0x20 and answers a2 (the third argument).
void func_08A9E32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 result = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08BEED1Cu, {word(rt, self + 0x20u)});
    give(ctx, result);
}

} // namespace st_08A9A048
} // namespace gt::game

GT_DECOMP(0x08A9A048u, gt::game::st_08A9A048::func_08A9A048, gt::ReturnKind::Word);
GT_DECOMP(0x08A9A948u, gt::game::st_08A9A048::func_08A9A948, gt::ReturnKind::Word);
GT_DECOMP(0x08A9A994u, gt::game::st_08A9A048::func_08A9A994, gt::ReturnKind::Word);
GT_DECOMP(0x08A9AA30u, gt::game::st_08A9A048::func_08A9AA30, gt::ReturnKind::Word);
GT_DECOMP(0x08A9BED4u, gt::game::st_08A9A048::func_08A9BED4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9C650u, gt::game::st_08A9A048::func_08A9C650, gt::ReturnKind::Word);
GT_DECOMP(0x08A9C70Cu, gt::game::st_08A9A048::func_08A9C70C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9C778u, gt::game::st_08A9A048::func_08A9C778, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DD70u, gt::game::st_08A9A048::func_08A9DD70, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DEE4u, gt::game::st_08A9A048::func_08A9DEE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DFECu, gt::game::st_08A9A048::func_08A9DFEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E32Cu, gt::game::st_08A9A048::func_08A9E32C, gt::ReturnKind::Word);
