// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string (`data` points at its characters, the header is 0xC bytes before them). The shared empty
// string is left alone, with its address as v0, which the destructor that may follow can hand back.
static void release_string_581(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// Common start of the destructors: sets the vtable, runs 0x08A23A2C and releases the helper at +0x18 (given the word at +0x14)
// through its first virtual function.
static void release_helper_581(Runtime &rt, AllegrexContext &ctx, u32 self) {
    put(rt, self, 0x08CD06F8u);
    give(ctx, 0x08CD06F8u);
    call(rt, ctx, 0x08A23A2Cu, {self});
    const u32 helper = word(rt, self + 0x18u);
    if (helper != 0u) {
        call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0x14u)});
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x14u, 0u);
    }
}

} // namespace

// Splits a buffer (buffer, length, out head, out head size, out tail, out tail size) into two new copies; the word at +0x20 of
// the buffer, when set, is the head's length. Returns 0 when 0x08AF6CE8 refuses, else 1.
void func_08A1EC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 length = argument(ctx, 1);
    const u32 head_out = argument(ctx, 2);
    const u32 head_size_out = argument(ctx, 3);
    const u32 tail_out = argument(ctx, 4);
    const u32 tail_size_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    put(rt, head_out, 0u);
    put(rt, head_size_out, 0u);
    put(rt, tail_out, 0u);
    put(rt, tail_size_out, 0u);
    if (call(rt, ctx, 0x08AF6CE8u, {buffer, length, head_out, head_size_out, tail_out, tail_size_out}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 split = word(rt, buffer + 0x20u);
    const u32 tail_size = split != 0u ? length - split : 0u;
    const u32 head_size = length - tail_size;
    put(rt, head_size_out, head_size);
    const u32 head = call(rt, ctx, 0x08B2B5E0u, {head_size});
    put(rt, head_out, head);
    call(rt, ctx, guest::memcpy, {head, buffer, word(rt, head_size_out)});
    if (tail_size != 0u) {
        put(rt, tail_out, call(rt, ctx, 0x08B59AC8u, {tail_size}));
        put(rt, tail_size_out, tail_size);
        call(rt, ctx, guest::memcpy, {word(rt, tail_out), buffer + head_size, tail_size});
    }
    give(ctx, 1u);
}

// (unused, count, object slot): when count is positive, the object's virtual +0x30 chooses which of 0x08A4CD0C (non-zero) and
// 0x08A4CD14 (zero) is tail called.
void func_08A1ED00(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    u32 next = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (signed_of(count) <= 0) return;
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
        next = call_virtual(rt, ctx, object, 0x30u, {object, count, slot}) != 0u ? 0x08A4CD0Cu : 0x08A4CD14u;
    }
    tail_call(ctx, next, {});
}

// Detaches the object (+0x14) and count (+0x18) of `self`; with a count, calls the object's virtual +0x34 (with 0.0f) and then
// tail calls its virtual +0x38, both with (object, count).
void func_08A20858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 object = 0u;
    u32 count = 0u;
    u32 next = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        count = word(rt, self + 0x18u);
        object = word(rt, self + 0x14u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x14u, 0u);
        if (count == 0u) return;
        call_virtual(rt, ctx, object, 0x34u, {object, count}, {0.0f});
        next = word(rt, word(rt, object) + 0x38u);
    }
    tail_call(ctx, next, {object, count});
}

// (self, which, flag byte, two floats): first ends what self holds at +0x18 (virtuals +0x34 / +0x38 of the object at +0x14), then
// starts anew through virtual +0x2C, keeps its handle at +0x18 and returns whether there is one.
void func_08A208CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    const u32 flags = argument(ctx, 2) & 0xFFu;
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = word(rt, self + 0x18u);
    const u32 player = word(rt, self + 0x14u);
    if (handle != 0u) {
        call_virtual(rt, ctx, player, 0x34u, {player, handle}, {0.0f});
        call_virtual(rt, ctx, player, 0x38u, {player, handle});
    } else if (player == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 started = call_virtual(rt, ctx, player, 0x2Cu, {player, which, flags, 0u},
                                     {first, second, float_at(rt, self + 0x1Cu)});
    put(rt, self + 0x18u, started);
    give(ctx, started != 0u ? 1u : 0u);
}

// Constructor of `self`: base 0x08A76ACC, its vtable, 1.0f at +0x1C and nothing held at +0x14 / +0x18.
void func_08A2150C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put_float(rt, self + 0x1Cu, 1.0f);
    put(rt, self, 0x08CD0808u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    give(ctx, 0x08CD0808u);
}

// (out, source): 0x08A76AB4 prepares `out` with the class at 0x08CF6ED8, then 0x08A2176C fills it from `source`.
void func_08A21818(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A2176Cu, {out, source});
}

// Static initialiser (mode 1, priority 0xFFFF): builds the table at 0x08CF64A8 with 0x08A92114 and runs 0x08B2095C on two more.
void func_08A21EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode != 1u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08A92114u, {0x08CF64A8u, 0x08CAAA50u, 0x18u, 0x08A21E3Cu, 0x08A2310Cu, 0x08A21E60u});
        call(rt, ctx, 0x08B2095Cu, {0x08CF64CCu, 0x08C8E518u, 0xAu});
    }
    tail_call(ctx, 0x08B2095Cu, {0x08CF64C4u, 0x08C8E4D8u, 8u});
}

// (unused, key, count, objects): looks up a temporary for `key`; with 2 objects or more, passes 0x08AB87C0 the first one's float
// (virtual +0x54) and the second one's value (virtual +0x30) for the temporary's +0x14.
void func_08A22090(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A22050u, {holder, key, count, objects});
    const u32 temporary = word(rt, holder);
    if (temporary == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA84u});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (signed_of(count) < 2) {
        give(ctx, 1u);
        return;
    }
    const u32 first = word(rt, objects);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
    const float scale = call_full(rt, ctx, word(rt, word(rt, first) + 0x54u), {first}).f0;
    const u32 second = word(rt, objects + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
    const u32 value = call_virtual(rt, ctx, second, 0x30u, {second});
    call(rt, ctx, 0x08AB87C0u, {temporary + 0x14u, value}, {scale});
}

// Destructor of `self`: releases its helper, then tail calls the base destructor 0x08A780B0.
void func_08A23E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        release_helper_581(rt, ctx, self);
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Destructor of `self` (same code as 0x08A23E9C): releases its helper, then tail calls 0x08A780B0.
void func_08A23F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        release_helper_581(rt, ctx, self);
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Deleting destructor of `self`: releases its helper, runs 0x08A780B0 and frees the 0x1C bytes through 0x08A5BC54.
void func_08A23F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        release_helper_581(rt, ctx, self);
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

} // namespace st_08A1E4B4
} // namespace gt::game

GT_DECOMP(0x08A1EC18u, gt::game::st_08A1E4B4::func_08A1EC18, gt::ReturnKind::Word);
GT_DECOMP(0x08A1ED00u, gt::game::st_08A1E4B4::func_08A1ED00, gt::ReturnKind::Word);
GT_DECOMP(0x08A20858u, gt::game::st_08A1E4B4::func_08A20858, gt::ReturnKind::Word);
GT_DECOMP(0x08A208CCu, gt::game::st_08A1E4B4::func_08A208CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2150Cu, gt::game::st_08A1E4B4::func_08A2150C, gt::ReturnKind::Word);
GT_DECOMP(0x08A21818u, gt::game::st_08A1E4B4::func_08A21818, gt::ReturnKind::Void);
GT_DECOMP(0x08A21EE4u, gt::game::st_08A1E4B4::func_08A21EE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A22090u, gt::game::st_08A1E4B4::func_08A22090, gt::ReturnKind::Word);
GT_DECOMP(0x08A23E9Cu, gt::game::st_08A1E4B4::func_08A23E9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A23F00u, gt::game::st_08A1E4B4::func_08A23F00, gt::ReturnKind::Word);
GT_DECOMP(0x08A23F64u, gt::game::st_08A1E4B4::func_08A23F64, gt::ReturnKind::Word);
