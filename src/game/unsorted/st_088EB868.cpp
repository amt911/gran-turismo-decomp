// Structured rewrites of functions from 088EB868 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EB868 {

using namespace gt::game::structured;

namespace {

// Copies the 18 entries of 16 bytes at `source` to `destination`, four words at a time.
static void copy_entries_326(Runtime &rt, u32 source, u32 destination) {
    for (u32 offset = 0u; offset < 0x120u; offset += 0x10u) {
        const u32 first = word(rt, source + offset), second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u), fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

} // namespace

// Records whether the +0x538 helper reports `id`, optionally re-applies the stored settings through the helper, then
// passes word +0x38 of what virtual +0x50 finds for `id` (0 when nothing) to 0x08B09FA0. Arguments: object, id.
void func_088EB868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    u32 manager;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 helper = word(rt, self + 0x538u);
        const u32 current = call_virtual(rt, ctx, helper, 0x90u, {helper});
        const u32 matches = current == id ? 1u : 0u;
        const u32 target = word(rt, self + 0xACu);
        put8(rt, self + 0x522u, matches);
        give(ctx, matches);
        call(rt, ctx, 0x088EF438u, {target, 0x15u, 1u, 0u});
        helper = word(rt, self + 0x538u);
        if (call_virtual(rt, ctx, helper, 0xA0u, {helper}) != 0u) {
            helper = word(rt, self + 0x538u);
            call_virtual(rt, ctx, helper, 0x84u, {helper, static_cast<u32>(s16_at(rt, self + 0x558u))});
            helper = word(rt, self + 0x538u);
            call_virtual(rt, ctx, helper, 0x84u, {helper, static_cast<u32>(s16_at(rt, self + 0x55Cu))});
            helper = word(rt, self + 0x538u);
            call_virtual(rt, ctx, helper, 0x58u, {helper, word(rt, self + 0xA8u)});
        }
        const u32 found = call_virtual(rt, ctx, self, 0x50u, {self, id});
        if (found != 0u) value = word(rt, found + 0x38u);
        manager = call(rt, ctx, 0x08B0979Cu);
    }
    tail_call(ctx, 0x08B09FA0u, {manager, value});
}

// Stores `value` (a1) at +0x558 of the object (a2), then hands it and what its helper's virtual +0x74 returns to
// 0x088ED6F4.
void func_088EBCBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    const u32 self = argument(ctx, 2);
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 helper = word(rt, self + 0x538u);
        put(rt, self + 0x558u, value);
        result = call_virtual(rt, ctx, helper, 0x74u, {helper});
    }
    tail_call(ctx, 0x088ED6F4u, {self, result});
}

// Stores `value` (a1) at +0x55C of the object (a2), and at +0x11C what its helper's virtual +0x74 returns.
void func_088EBCFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    const u32 self = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, self + 0x538u);
    put(rt, self + 0x55Cu, value);
    put(rt, self + 0x11Cu, call_virtual(rt, ctx, helper, 0x74u, {helper}));
}

// Advances the counter at +0x560 of the object (a0). Returns 3 when the helper's virtual +0xA4 handles it (counter
// restarts), 2 while the counter is within 60 * n, else 0 (calling 0x08B0A998 once past the limit unless virtual +0xB4).
void func_088EBFDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 manager = call(rt, ctx, 0x08B0979Cu, {self});
    const u32 count = call(rt, ctx, 0x08B099A4u, {manager, 0u});
    const u32 limit = count * 60u;
    u32 helper = word(rt, self + 0x538u);
    u32 elapsed = 0u;
    u32 result = 3u;
    if (call_virtual(rt, ctx, helper, 0xA4u, {helper, count * 64u}) != 0u) {
        put(rt, self + 0x560u, 0u);
    } else {
        helper = word(rt, self + 0x538u);
        const u32 ready = call_virtual(rt, ctx, helper, 0xB4u, {helper});
        elapsed = word(rt, self + 0x560u);
        result = 0u;
        if (ready == 0u) {
            if (limit < elapsed) {
                give(ctx, 1u);
                call(rt, ctx, 0x08B0A998u, {0x1Du});
                elapsed = word(rt, self + 0x560u);
            } else {
                result = 2u;
            }
        }
    }
    put(rt, self + 0x560u, elapsed + 1u);
    give(ctx, result);
}

// Address of the current 32-byte element (index at +0x53C, base at +0x544), or 0 when the index equals the end at +0x540.
void func_088ECA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = word(rt, self + 0x53Cu);
    const u32 end = word(rt, self + 0x540u);
    u32 element = 0u;
    if (index != end) element = word(rt, self + 0x544u) + index * 32u;
    give(ctx, element);
}

// Under the lock at +0x1C8: when the flag byte `index` at +0x210 is set, runs virtual +0x74 (object, index) and clears
// it. Arguments: object, index.
void func_088ECF3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 lock = self + 0x1C8u;
    const u32 flag = self + index + 0x210u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (u8_at(rt, flag) != 0u) {
            call_virtual(rt, ctx, self, 0x74u, {self, index});
            put8(rt, flag, 0u);
        } else {
            give(ctx, 0u);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Services slot `index` (0x90 bytes each from +0x218) of the object if its id matches +0x51C: a slot marked at +0x88 goes
// to virtual +0x78; one marked at +0x89 is given to the callback at +0x1F8 under the lock at +0x1C8 and unmarked.
void func_088ECFB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = self + argument(ctx, 1) * 0x90u + 0x218u;
    const u32 lock = self + 0x1C8u;
    u32 method = 0u;
    bool dispatch = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 current = word(rt, self + 0x51Cu);
        const u32 id = word(rt, slot + 0x84u);
        if (current != id) {
            give(ctx, id);
            return;
        }
        if (s8_at(rt, slot + 0x88u) != 0) {
            const u32 table = word(rt, self);
            give(ctx, table);
            method = word(rt, table + 0x78u);
            dispatch = true;
        } else {
            call(rt, ctx, guest::heap_lock, {lock, slot});
            const s32 pending = s8_at(rt, slot + 0x89u);
            give(ctx, static_cast<u32>(pending));
            if (pending != 0) {
                const u32 callback = word(rt, self + 0x1F8u);
                give(ctx, callback);
                if (callback != 0u) call_pointer(rt, ctx, callback, {slot, word(rt, self + 0x1FCu)});
                put8(rt, slot + 0x89u, 0u);
            }
        }
    }
    if (dispatch) {
        tail_call(ctx, method, {self, slot});
    } else {
        tail_call(ctx, guest::heap_unlock, {lock});
    }
}

// Packs (a2, a3, a1 halfword, t0 byte, t1 byte) into a 12-byte record on the stack and sends its address with size 0x10
// to virtual +0xF4 of the +0x538 helper of the object (a0).
void func_088ED088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), argument(ctx, 2));
    put(rt, frame.at(4u), argument(ctx, 3));
    put16(rt, frame.at(8u), argument(ctx, 1));
    put8(rt, frame.at(0xAu), argument(ctx, 4));
    put8(rt, frame.at(0xBu), argument(ctx, 5));
    const u32 helper = word(rt, self + 0x538u);
    call_virtual(rt, ctx, helper, 0xF4u, {helper, 0u, 0xFFFFFFFFu, 5u, frame.at(0u), 0x10u});
}

// Destructor of the object (a0): sets its vtable, releases the objects and sub-objects it holds, then frees it with
// 0x08B64654.
void func_088ED2AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        u32 object = word(rt, self + 0x120u);
        put(rt, self, 0x08CC3970u);
        give(ctx, 0x08CC3970u);
        if (object != 0u) call(rt, ctx, 0x08B61FC0u, {object});
        object = word(rt, self + 0x544u);
        if (object != 0u) call(rt, ctx, 0x08B61FC0u, {object});
        object = word(rt, self + 0x118u);
        if (object != 0u) {
            call(rt, ctx, 0x088EF034u, {object});
            call(rt, ctx, 0x08B64654u, {object});
        }
        object = word(rt, self + 0x114u);
        if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
        object = word(rt, self + 0xACu);
        if (object != 0u) {
            call(rt, ctx, 0x088EF428u, {object});
            call(rt, ctx, 0x08B64654u, {object});
        }
        call(rt, ctx, 0x08B28DC4u, {self + 0x1C8u});
        call(rt, ctx, 0x08B28DC4u, {self + 0xECu});
        call(rt, ctx, 0x08B28DC4u, {self + 0xC4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Under the lock at +8 of the object (a0), runs 0x088EED18 on each of the four 0x90-byte elements of the array at +4.
void func_088EEEB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        for (u32 offset = 0u; offset != 0x240u; offset += 0x90u) {
            call(rt, ctx, 0x088EED18u, {word(rt, self + 4u) + offset});
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Under the lock at +4 of the object (a0), syncs 18 16-byte entries with the table at +0x38: when the flag at +0x280 is
// set the entries at +0x160 are written to the table (flag cleared), else the table is read into +0x40.
void func_088EF344(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 4u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 table = word(rt, self + 0x38u);
        if (table != 0u) {
            if (u8_at(rt, self + 0x280u) != 0u) {
                copy_entries_326(rt, self + 0x160u, table);
                put8(rt, self + 0x280u, 0u);
            } else {
                copy_entries_326(rt, table, self + 0x40u);
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Runs 0x088EF828 on the object (a0), then clears its byte at +0x92.
void func_088EF448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088EF828u, {self});
    put8(rt, self + 0x92u, 0u);
}

} // namespace st_088EB868
} // namespace gt::game

GT_DECOMP(0x088EB868u, gt::game::st_088EB868::func_088EB868, gt::ReturnKind::Word);
GT_DECOMP(0x088EBCBCu, gt::game::st_088EB868::func_088EBCBC, gt::ReturnKind::Word);
GT_DECOMP(0x088EBCFCu, gt::game::st_088EB868::func_088EBCFC, gt::ReturnKind::Word);
GT_DECOMP(0x088EBFDCu, gt::game::st_088EB868::func_088EBFDC, gt::ReturnKind::Word);
GT_DECOMP(0x088ECA80u, gt::game::st_088EB868::func_088ECA80, gt::ReturnKind::Word);
GT_DECOMP(0x088ECF3Cu, gt::game::st_088EB868::func_088ECF3C, gt::ReturnKind::Word);
GT_DECOMP(0x088ECFB0u, gt::game::st_088EB868::func_088ECFB0, gt::ReturnKind::Word);
GT_DECOMP(0x088ED088u, gt::game::st_088EB868::func_088ED088, gt::ReturnKind::Word);
GT_DECOMP(0x088ED2ACu, gt::game::st_088EB868::func_088ED2AC, gt::ReturnKind::Word);
GT_DECOMP(0x088EEEB8u, gt::game::st_088EB868::func_088EEEB8, gt::ReturnKind::Word);
GT_DECOMP(0x088EF344u, gt::game::st_088EB868::func_088EF344, gt::ReturnKind::Word);
GT_DECOMP(0x088EF448u, gt::game::st_088EB868::func_088EF448, gt::ReturnKind::Word);
