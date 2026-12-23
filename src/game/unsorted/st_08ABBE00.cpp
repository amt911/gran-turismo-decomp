// Structured rewrites of functions from 08ABBE00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABBE00 {

using namespace gt::game::structured;

// Calls the virtual method at +0x3C of the object held by `holder` (a0) with (object, holder, x) where x is a1;
// returns 0 when `holder` is null or holds a null object.
void func_08ABBE00(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    if (holder == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, word(rt, word(rt, object) + 0x3Cu), {object, holder, x});
}

// Walks the list headed at 0x08D7718C (next at +0, object at +4); for each object calls its virtual slot 0x24 with
// (object, self = a0, key = a1 & 0xFF) and returns the first nonzero result, or 0 when none is.
void func_08ABC318(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7718Cu);
    while (node != 0u) {
        const u32 object = word(rt, node + 4u);
        const u32 result = call_virtual(rt, ctx, object, 0x24u, {object, self, key});
        if (result != 0u) {
            give(ctx, result);
            return;
        }
        node = word(rt, node);
    }
    give(ctx, 0u);
}

// Runs the deferred work of the list at self (a0) + 0x20: clears a 0x24-byte scratch matrix, sets up a scratch object
// at sp+8 (0x08C3C4E0), then while the list has a pending entry copies it through the lock into the matrix, drops it
// from the list and processes the scratch object; then drains the deferred callbacks stored at sp+0 and returns
// 0x08C3C518(scratch).
void func_08ABD44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 matrix = frame.at(0x24u);
    for (u32 i = 0u; i < 0x24u; i += 4u) put(rt, matrix + i, 0u);
    const u32 scratch = frame.at(8u);
    call(rt, ctx, 0x08C3C4E0u, {scratch, matrix, 4u});
    const u32 list = self + 0x20u;
    if (word(rt, list + 0xCu) != 0u) {
        const u32 lock = self + 0x3Cu;
        do {
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            call(rt, ctx, 0x08B344E0u, {lock});
            const u32 first = word(rt, list + 0x10u);
            const u32 left = word(rt, list + 8u);
            const u32 right = word(rt, list + 0x14u);
            call(rt, ctx, 0x08B79A88u, {frame.at(0u), left * right + first, right});
            call(rt, ctx, 0x08B24A60u, {list, 1u});
            call(rt, ctx, 0x08B3457Cu, {lock});
            const u32 low = word(rt, frame.at(0x18u));
            const u32 high = word(rt, frame.at(0x1Cu));
            const u32 value = word(rt, frame.at(0xCu));
            call(rt, ctx, 0x08B79A88u, {value * high + low, frame.at(0u), high});
            call(rt, ctx, 0x08B24A8Cu, {scratch, 1u});
        } while (word(rt, list + 0xCu) != 0u);
    }
    while (word(rt, frame.at(0x14u)) != 0u) {
        const u32 low = word(rt, frame.at(0x18u));
        const u32 high = word(rt, frame.at(0x1Cu));
        const u32 value = word(rt, frame.at(0x10u));
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        call(rt, ctx, 0x08B79A88u, {value * high + low, frame.at(0u), high});
        call(rt, ctx, 0x08B24A60u, {scratch, 1u});
        const u32 callback = word(rt, frame.at(0u));
        if (callback == 0u) break;
        call_pointer(rt, ctx, callback, {word(rt, frame.at(4u))});
    }
    call(rt, ctx, 0x08C3C518u, {scratch});
}

// Returns the object cached at 0x08CFFADC, creating it with 0x08B1D7F0(0x08CB43D0, 0x08CB43E4) on first use; when the
// object is null or 0x08B35FD8(object, 0x08CB43E8) is 0 answers 0, else tail-calls 0x08B77BFC(object, 0x08CB43E8).
void func_08ABD79C(Runtime &rt, AllegrexContext &ctx) {
    bool ready = false;
    u32 cached = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 object = word(rt, 0x08CFFADCu);
        if (object == 0u) {
            object = call(rt, ctx, 0x08B1D7F0u, {0x08CB43D0u, 0x08CB43E4u});
            put(rt, 0x08CFFADCu, object);
            cached = object;
            if (object == 0u) {
                give(ctx, 0u);
                return;
            }
        }
        if (call(rt, ctx, 0x08B35FD8u, {object, 0x08CB43E8u}) == 0u) {
            give(ctx, 0u);
            return;
        }
        cached = object;
        ready = true;
    }
    if (ready) tail_call(ctx, 0x08B77BFCu, {cached, 0x08CB43E8u});
}

// Forwards self (a0) and a1 to the virtual slot 0x10 of *self, with a2 pointing at the six words a2..t3 (also passed as
// the first stack argument at sp+0).
void func_08ABDEEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 args = frame.at(0x28u);
    put(rt, args, argument(ctx, 2));
    put(rt, args + 4u, argument(ctx, 3));
    put(rt, args + 8u, argument(ctx, 4));
    put(rt, args + 0xCu, argument(ctx, 5));
    put(rt, args + 0x10u, argument(ctx, 6));
    put(rt, args + 0x14u, argument(ctx, 7));
    put(rt, frame.at(0u), args);
    call_virtual(rt, ctx, self, 0x10u, {self, second, args});
}

// Formats the 64-bit seconds (a0:a1) into buffer (a2) of size (a3) bytes: zero copies the text at 0x08C906BC
// (0x08B7C830); else the date/time from 0x08B1B740 (date: year low half, month/day high bytes; time: hour/minute low
// bytes) goes to 0x08B3767C with format 0x08CB468C (year, month, day, hour, minute) or, when 0x08B49688(word at
// 0x08D69524) is nonzero, 0x08CB46A8 (day, month, year, hour, minute).
void func_08ABE778(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if ((low | high) == 0u) {
        tail_call(ctx, 0x08B7C830u, {buffer, 0x08C906BCu});
        return;
    }
    call(rt, ctx, 0x08B1B740u, {low, high});
    const u32 date = given(ctx);
    const u32 time = given_high(ctx);
    const u32 year = static_cast<u32>(static_cast<s32>(static_cast<s16>(date & 0xFFFFu)));
    const u32 month = (date >> 16u) & 0xFFu;
    const u32 day = date >> 24u;
    const u32 hour = time & 0xFFu;
    const u32 minute = (time >> 8u) & 0xFFu;
    put(rt, frame.at(0u), date);
    put(rt, frame.at(4u), time);
    put(rt, frame.at(0x10u), date);
    put(rt, frame.at(0x14u), time);
    if (call(rt, ctx, 0x08B49688u, {word(rt, 0x08D69524u)}) != 0u)
        tail_call(ctx, 0x08B3767Cu, {buffer, size, 0x08CB46A8u, day, month, year, hour, minute});
    else
        tail_call(ctx, 0x08B3767Cu, {buffer, size, 0x08CB468Cu, year, month, day, hour, minute});
}

// Tree lookup in the list at self (a0) + 0x144 for key (a1): node = 0x08ABF868(list, key); no node ends in
// 0x08ABF770(list, node, key); key's halfword at +6 below node's +6 ends in 0x08ABF7D4(list, key); else the chain is
// walked with 0x08ABF6F0(list, node) until the next node is null or has its +6 above key's +6, ending in 0x08ABF770.
void func_08ABEA40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 list = self + 0x144u;
    bool insert_after = false;
    u32 node = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        node = call(rt, ctx, 0x08ABF868u, {list, key});
        if (node != 0u) {
            if (u16_at(rt, key + 6u) < u16_at(rt, node + 6u)) {
                tail_call(ctx, 0x08ABF7D4u, {list, key});
                return;
            }
            for (;;) {
                const u32 next = call(rt, ctx, 0x08ABF6F0u, {list, node});
                if (next == 0u) break;
                if (u16_at(rt, key + 6u) < u16_at(rt, next + 6u)) break;
                node = next;
            }
        }
        insert_after = true;
    }
    if (insert_after) tail_call(ctx, 0x08ABF770u, {list, node, key});
}

// Locks self+0xC (0x08B344E0), calls 0x08B1FBAC(self, arg); when nonzero also 0x08B1FA64(self, arg) and
// 0x08ABFDD0(self, arg); then unlocks self+0xC (0x08B3457C).
void func_08ABFE9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 lock = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {lock});
        if (call(rt, ctx, 0x08B1FBACu, {self, arg}) != 0u) {
            call(rt, ctx, 0x08B1FA64u, {self, arg});
            call(rt, ctx, 0x08ABFDD0u, {self, arg});
        }
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Allocates 0x138 bytes (0x08B62344), constructs an object in them (0x08B0E008; vtable 0x08CD64B8, sub-object at +0xF8
// built by 0x08B0CDC8 with vtable 0x08CD64E8), sets up with 0x08B0EA48(object, self = a0). On success stores vtable
// 0x08AC0248 at +0x30, flag 1 at +0x68, a1 at +0x130 and a2 at +0x134 and returns the object; else calls slot 4 of
// the object and returns 0.
void func_08AC0674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x138u});
    call(rt, ctx, 0x08B0E008u, {object});
    const u32 part = object + 0xF8u;
    put(rt, object, 0x08CD64B8u);
    call(rt, ctx, 0x08B0CDC8u, {part});
    put(rt, part + 0x18u, 0x08AC0290u);
    put(rt, part + 0x1Cu, 0u);
    put(rt, part, 0x08CD64E8u);
    put(rt, object + 0x130u, 0u);
    put(rt, object + 0x134u, 0u);
    if (call(rt, ctx, 0x08B0EA48u, {object, self}) != 0u) {
        put(rt, object + 0x30u, 0x08AC0248u);
        put8(rt, object + 0x68u, 1u);
        put(rt, object + 0x130u, first);
        put(rt, object + 0x134u, second);
        put(rt, object + 0x34u, 0u);
        give(ctx, object);
        return;
    }
    call_virtual(rt, ctx, object, 4u, {object});
    give(ctx, 0u);
}

// Forwards (a0, a1, a2) to 0x08AC2C8C with the global 0x08CFFB80 as its first argument.
void func_08AC0880(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    tail_call(ctx, 0x08AC2C8Cu, {0x08CFFB80u, first, second, third});
}

// Forwards (a0, a1, a2, a3, a4 & 0xFF) to 0x08AC0F08 with the global 0x08CFFB80 as its first argument.
void func_08AC0A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4) & 0xFFu;
    tail_call(ctx, 0x08AC0F08u, {0x08CFFB80u, first, second, third, fourth, fifth});
}

} // namespace st_08ABBE00
} // namespace gt::game

GT_DECOMP(0x08ABBE00u, gt::game::st_08ABBE00::func_08ABBE00, gt::ReturnKind::Word);
GT_DECOMP(0x08ABC318u, gt::game::st_08ABBE00::func_08ABC318, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD44Cu, gt::game::st_08ABBE00::func_08ABD44C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD79Cu, gt::game::st_08ABBE00::func_08ABD79C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABDEECu, gt::game::st_08ABBE00::func_08ABDEEC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE778u, gt::game::st_08ABBE00::func_08ABE778, gt::ReturnKind::Word);
GT_DECOMP(0x08ABEA40u, gt::game::st_08ABBE00::func_08ABEA40, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFE9Cu, gt::game::st_08ABBE00::func_08ABFE9C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0674u, gt::game::st_08ABBE00::func_08AC0674, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0880u, gt::game::st_08ABBE00::func_08AC0880, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0A14u, gt::game::st_08ABBE00::func_08AC0A14, gt::ReturnKind::Word);
