// Structured rewrites of functions from 08AC1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC1EAC {

using namespace gt::game::structured;

// Constructs the object a0 over the data block a1: vtable, member at +4, and a pointer into the block when its header is
// "FSEV" with version 0xFFFE; otherwise the block pointers are cleared.
void func_08AC1EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD6530u);
    call(rt, ctx, 0x08AC263Cu, {object + 4u, data});
    put16(rt, object + 0x3Cu, 0u);
    const u32 flags = word(rt, object + 0x3Cu);
    put(rt, object + 0x30u, data);
    put(rt, object + 0x3Cu, with_bit_field(flags, 0u, 16, 1));
    put(rt, object + 0x38u, 0u);
    put(rt, object + 0x40u, 0u);
    constexpr u32 magic = 0x45565346u;
    if (word(rt, data) != magic) {
        put(rt, object + 0x34u, 0u);
        put(rt, object + 0x30u, 0u);
        give(ctx, magic);
    } else if (u16_at(rt, data + 8u) != 0xFFFEu) {
        put(rt, object + 0x34u, 0u);
        put(rt, object + 0x30u, 0u);
        give(ctx, 0xFFFEu);
    } else {
        const u32 entries = data + word(rt, data + 0xCu);
        put(rt, object + 0x34u, entries);
        give(ctx, entries);
    }
}

// Calls the virtual function at slot 0xC of the object a0 with what 0x08AC26BC returns for its field +0x14.
void func_08AC2460(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 method = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, object);
        const u32 field_14 = word(rt, object + 0x14u);
        method = word(rt, table + 0xCu);
        value = call(rt, ctx, 0x08AC26BCu, {field_14});
    }
    tail_call(ctx, method, {object, value});
}

// Looks the key a2 up in the variable-stride table of a1 (entry: key byte at +0, stride byte at +2) and hands the entry
// found, or 0, to 0x08AC26D4 on the object a0. Returns a0.
void func_08AC2730(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 header = word(rt, table);
    const s32 count = signed_of(call(rt, ctx, 0x08AC26C8u, {table}));
    u32 found = 0u;
    u32 entry = header + 8u;
    for (s32 index = 0; index < count; ++index) {
        if (u8_at(rt, entry) == key) {
            found = entry;
            break;
        }
        entry += u8_at(rt, entry + 2u);
    }
    call(rt, ctx, 0x08AC26D4u, {self, found});
    give(ctx, self);
}

// Copies to a2 the name of entry a1 (taken modulo the entry count) of the object a0, when the entry has flag 0x2000 and
// the name is shorter than a3. Returns 1 when it was copied, else 0.
void func_08AC39B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 index = signed_of(argument(ctx, 1));
    const u32 out = argument(ctx, 2);
    const s32 limit = signed_of(argument(ctx, 3));
    const u32 mutex = self + 0x18Cu;
    GuestFrame frame(ctx, 0x180u);
    put8(rt, out, 0u);
    const s32 count = signed_of(call(rt, ctx, 0x08AC38ACu, {self, static_cast<u32>(index), out, static_cast<u32>(limit)}));
    if (count < 0) {
        give(ctx, 0u);
        return;
    }
    if (count > 0) index = remainder(index, count);
    call(rt, ctx, guest::heap_lock, {mutex});
    put(rt, frame.at(0x158u), 0u);
    bool copied = false;
    if (call(rt, ctx, 0x08AC35F0u, {self, frame.at(0u), static_cast<u32>(index)}) != 0u &&
        (word(rt, frame.at(0u)) & 0x2000u) != 0u) {
        const u32 name = frame.at(0x58u);
        if (signed_of(call(rt, ctx, guest::strlen, {name})) < limit) {
            call(rt, ctx, 0x08B7BB6Cu, {out, name});
            copied = true;
        }
    }
    call(rt, ctx, guest::heap_unlock, {mutex});
    give(ctx, copied ? 1u : 0u);
}

// Under the lock of the object a1, writes to the non-null outputs: a2 the inverted byte +0x25B4, a3 the integer +0x25E4
// scaled to float, t0 zero. A null object goes to 0x08AB9ED0 with the same arguments.
void func_08AC4794(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 out_flag = argument(ctx, 2);
    const u32 out_time = argument(ctx, 3);
    const u32 out_word = argument(ctx, 4);
    const u32 mutex = object + 8u;
    if (object == 0u) {
        { GuestFrame frame(ctx, 0x20u); }
        tail_call(ctx, 0x08AB9ED0u, {argument(ctx, 0), object, out_flag, out_time, out_word});
        return;
    }
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {mutex});
        if (out_flag != 0u) {
            const u32 flag = u8_at(rt, object + 0x25B4u) ^ 1u;
            put8(rt, out_flag, flag);
            give(ctx, flag);
        }
        if (out_time != 0u) {
            const float ticks = static_cast<float>(s32_at(rt, object + 0x25E4u));
            put_float(rt, out_time, ticks * float_of(0x37BE37C6u));
        }
        if (out_word != 0u) put(rt, out_word, 0u);
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Under the lock of the object a0, sets the rate +0x25AC of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x25A0 is not positive or the byte +0x25B1 is set.
void func_08AC4ED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float duration = float_argument(ctx, 0);
    const u32 mutex = object + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {mutex});
        bool clear = float_at(rt, object + 0x25A0u) <= 0.0f;
        if (!clear) {
            const u32 stopping = u8_at(rt, object + 0x25B1u);
            give(ctx, stopping);
            if (stopping != 0u) {
                clear = true;
            } else {
                put_float(rt, object + 0x25A8u, 0.0f);
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                put_float(rt, object + 0x25ACu, rate);
            }
        }
        if (clear) {
            put8(rt, object + 0x25B1u, 0u);
            put(rt, object + 0x25A0u, 0u);
            put8(rt, object + 0x25B2u, 0u);
            put(rt, object + 0x25A8u, 0u);
            put(rt, object + 0x25ACu, 0u);
        }
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Takes an object from the pool at 0x08CFFCF4 and sets it up with owner a0, name a1, flag byte a2, time f12 and the value
// f13. Returns the object, or 0 when there is no name or no object.
void func_08AC683C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float duration = float_argument(ctx, 0);
    const float value = float_argument(ctx, 1);
    constexpr u32 mutex = 0x08CFFCCCu;
    constexpr u32 pool = 0x08CFFCF4u;
    GuestFrame frame(ctx, 0x30u);
    if (name == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 object = 0u;
    call(rt, ctx, guest::heap_lock, {mutex});
    const u32 available = word(rt, pool + 0x18u);
    give(ctx, available);
    if (available != 0u) {
        object = call(rt, ctx, 0x08B2B7D8u, {pool, 0u});
        if (object != 0u) call(rt, ctx, 0x08AC6658u, {object});
    }
    call(rt, ctx, guest::heap_unlock, {mutex});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x5Cu, name, 0x3FFu});
    call(rt, ctx, 0x08AC4E60u, {object}, {duration});
    put_float(rt, object + 0x2598u, value);
    put8(rt, object + 0x25B0u, flag);
    call(rt, ctx, 0x08AC67B0u, {object});
    give(ctx, object);
}

// Under the lock of the object a0, reads three words for its handle +0x2C into the outputs a1, a2 and a3. Returns 1 on
// success; on failure sets the byte +0x28 and returns 0.
void func_08AC7384(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out_first = argument(ctx, 1);
    const u32 out_second = argument(ctx, 2);
    const u32 out_third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {object});
    const s32 status = signed_of(call(rt, ctx, 0x08C7AB30u,
                                      {word(rt, object + 0x2Cu), frame.at(0u), frame.at(4u), frame.at(8u)}));
    u32 success = 0u;
    if (status >= 0) {
        const u32 second = word(rt, frame.at(4u));
        const u32 third = word(rt, frame.at(8u));
        const u32 first = word(rt, frame.at(0u));
        success = 1u;
        put(rt, out_first, first);
        put(rt, out_second, second);
        put(rt, out_third, third);
    } else {
        put8(rt, object + 0x28u, 1u);
    }
    call(rt, ctx, guest::heap_unlock, {object});
    give(ctx, success);
}

// Under the lock of the object a0, calls 0x08C7AB40 on its handle +0x2C with a1 and a2. Returns 0 on success (byte +0x29
// gets the flag), 1 for two specific error codes (*a2 cleared), 2 for any other error (byte +0x28 set).
void func_08AC7548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {object, buffer});
    const u32 handle = word(rt, object + 0x2Cu);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 status = call(rt, ctx, 0x08C7AB40u, {handle, buffer, destination, frame.at(0u), frame.at(4u)});
    u32 answer = 0u;
    if (signed_of(status) >= 0) {
        put8(rt, object + 0x29u, word(rt, frame.at(0u)) != 0u ? 1u : 0u);
    } else if (status + 0x7F9CFFDDu < 2u) {
        put(rt, destination, 0u);
        answer = 1u;
    } else {
        put8(rt, object + 0x28u, 1u);
        answer = 2u;
    }
    call(rt, ctx, guest::heap_unlock, {object});
    give(ctx, answer);
}

// Under the lock of the object a0, stores the byte a1 at +0x565 when the float +0x560 is zero.
void func_08AC766C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 mutex = object + 8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {mutex, argument(ctx, 1)});
        if (float_at(rt, object + 0x560u) == 0.0f) put8(rt, object + 0x565u, flag);
    }
    tail_call(ctx, 0x08B34B24u, {mutex});
}

// Under the lock of the object a0, sets the rate +0x560 of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x558 is not positive or the byte +0x565 is set.
void func_08AC76E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float duration = float_argument(ctx, 0);
    const u32 mutex = object + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {mutex});
        bool clear = float_at(rt, object + 0x558u) <= 0.0f;
        if (!clear) {
            const u32 stopping = u8_at(rt, object + 0x565u);
            give(ctx, stopping);
            if (stopping != 0u) {
                clear = true;
            } else {
                put_float(rt, object + 0x55Cu, 0.0f);
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                put_float(rt, object + 0x560u, rate);
            }
        }
        if (clear) {
            put(rt, object + 0x558u, 0u);
            put(rt, object + 0x55Cu, 0u);
            put(rt, object + 0x560u, 0u);
            call(rt, ctx, 0x08AC766Cu, {object, 0u});
        }
    }
    tail_call(ctx, 0x08B34B24u, {mutex});
}

// Under the lock of the object a0, advances the position +0x5A8 by a1; on reaching the end +0x5B4 it counts a loop at
// +0x5B8 and takes off the end plus the word +0x5B0.
void func_08AC793C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    const u32 mutex = object + 8u;
    u32 position = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {mutex, amount});
        const u32 current = word(rt, object + 0x5A8u);
        const u32 end = word(rt, object + 0x5B4u);
        position = current + amount;
        if (signed_of(position) < signed_of(end)) {
            give(ctx, 1u);
        } else {
            const u32 loops = word(rt, object + 0x5B8u) + 1u;
            const u32 length = end + word(rt, object + 0x5B0u);
            position -= length;
            put(rt, object + 0x5B8u, loops);
            give(ctx, length);
        }
        put(rt, object + 0x5A8u, position);
    }
    tail_call(ctx, 0x08B34B24u, {mutex, position});
}

} // namespace st_08AC1EAC
} // namespace gt::game

GT_DECOMP(0x08AC1EACu, gt::game::st_08AC1EAC::func_08AC1EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2460u, gt::game::st_08AC1EAC::func_08AC2460, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2730u, gt::game::st_08AC1EAC::func_08AC2730, gt::ReturnKind::Word);
GT_DECOMP(0x08AC39B0u, gt::game::st_08AC1EAC::func_08AC39B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4794u, gt::game::st_08AC1EAC::func_08AC4794, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4ED4u, gt::game::st_08AC1EAC::func_08AC4ED4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC683Cu, gt::game::st_08AC1EAC::func_08AC683C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7384u, gt::game::st_08AC1EAC::func_08AC7384, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7548u, gt::game::st_08AC1EAC::func_08AC7548, gt::ReturnKind::Word);
GT_DECOMP(0x08AC766Cu, gt::game::st_08AC1EAC::func_08AC766C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC76E8u, gt::game::st_08AC1EAC::func_08AC76E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC793Cu, gt::game::st_08AC1EAC::func_08AC793C, gt::ReturnKind::Word);
