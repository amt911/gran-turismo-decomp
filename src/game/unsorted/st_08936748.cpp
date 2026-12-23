// Structured rewrites of functions from 08936748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08936748 {

using namespace gt::game::structured;

// owner (a0), entry arguments a1/a2/a3 and an out slot (t0): builds a record from the owner's +0x2D0 sub-object, feeds it
// to a decoder, and on success hands the decoded value to the caller's out slot; returns that value (0 otherwise).
void func_08936748(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 entry_a1 = argument(ctx, 1);
    const u32 entry_a2 = argument(ctx, 2);
    const u32 entry_a3 = argument(ctx, 3);
    const u32 out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 sub = owner + 0x2D0u;
    const u32 first = call(rt, ctx, 0x0893656Cu, {owner});
    const u32 second = call(rt, ctx, 0x08936578u, {owner, entry_a1, entry_a2, entry_a3});
    u32 result = 0u;
    if (first == 0x23u) {
        const u32 handle = call(rt, ctx, 0x08939920u, {sub, second});
        if (handle != 0xFFFFFFFFu) {
            const u32 buffer = frame.at(0x108u);
            const u32 iterator = frame.at(0x8u);
            const u32 entry = call(rt, ctx, 0x08938EF0u, {sub, handle});
            call(rt, ctx, 0x08B0CC04u, {buffer});
            call(rt, ctx, 0x08B7BB6Cu, {iterator, owner + 0xCu});
            call(rt, ctx, 0x08B7B9ACu, {iterator, 0x08CA21B8u});
            const u32 status = call(rt, ctx, 0x08B0C99Cu, {buffer, iterator, 0u, 0u});
            if (static_cast<s32>(status) >= 0) {
                call(rt, ctx, 0x08B0C5C0u, {buffer, 0u, word(rt, entry + 4u), 0u});
                const u32 value = call(rt, ctx, 0x08937AF4u, {word(rt, entry + 8u)});
                result = value;
                put(rt, frame.at(4u), word(rt, entry + 8u));
                put(rt, frame.at(0u), value);
                call(rt, ctx, 0x08B0C650u, {buffer, frame.at(0u)});
                call(rt, ctx, 0x08B0C778u, {buffer});
                put(rt, out, word(rt, entry + 8u));
            }
            call(rt, ctx, 0x08B0C808u, {buffer});
        }
    }
    give(ctx, result);
}

// Sets the vtable 0x08CC67C8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
void func_08937BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 4u);
        put(rt, self, 0x08CC67C8u);
        if (member != 0u) call(rt, ctx, 0x08938E48u, {member});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Sets the vtable 0x08CC67D8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
void func_08937E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 4u);
        put(rt, self, 0x08CC67D8u);
        if (member != 0u) call(rt, ctx, 0x08938E48u, {member});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Sets the vtable 0x08CC67E8 at self, initialises the member at self+0x28, clears the fields at +4 and +0xC..+0x24 and
// sets +8 to -1; returns -1.
void func_08938554(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CC67E8u);
    call(rt, ctx, 0x08939FA4u, {self + 0x28u});
    give(ctx, 0xFFFFFFFFu);
    put(rt, self + 8u, 0xFFFFFFFFu);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
}

// Sets the vtable 0x08CC67E8 at self, destroys the object at self+4 when present, then tail-calls 0x0893A068(self+0x28).
void func_089385F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 4u);
        put(rt, self, 0x08CC67E8u);
        if (member != 0u) call(rt, ctx, 0x08938E48u, {member});
    }
    tail_call(ctx, 0x0893A068u, {self + 0x28u});
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
void func_08938E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67F8u);
        call(rt, ctx, 0x08939FA4u, {self + 0xA0u});
        put(rt, self + 4u, 0u);
        put(rt, self + 0x1Cu, 0u);
        put8(rt, self + 0x20u, 0u);
    }
    tail_call(ctx, 0x08938E50u, {self});
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
void func_08938EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67F8u);
        call(rt, ctx, 0x08939FA4u, {self + 0xA0u});
        put(rt, self + 4u, 0u);
        put(rt, self + 0x1Cu, 0u);
        put8(rt, self + 0x20u, 0u);
    }
    tail_call(ctx, 0x08938E50u, {self});
}

// Sets the vtable 0x08CC67F8 at self, calls 0x08938F18(self), 0x08938F50(self) and 0x0893A068(self+0xA0), then
// tail-calls 0x08B64654(self).
void func_08938F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67F8u);
        call(rt, ctx, 0x08938F18u, {self});
        call(rt, ctx, 0x08938F50u, {self});
        call(rt, ctx, 0x0893A068u, {self + 0xA0u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// reader (a0), packed (a1), destination (a2): the top two bits of *packed choose the path. Kind 1 tail-calls
// memcpy(destination, packed+1, count); kinds 0 and 2 first fetch a length with 0x089396D8(reader, byte & 0x3F); kind 2
// then unpacks count bits, copying the set ones from after the bit array; returns 0 (or 1 when count <= 0 and count&7),
// 2 for any other kind.
void func_089396F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    const u32 packed = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    u32 tail_source = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = word(rt, word(rt, reader + 4u) + 0x18u);
        const u32 header = u8_at(rt, packed);
        const u32 kind = header >> 6;
        const u32 masked = header & 0x3Fu;
        if (kind == 1u) {
            tail_source = packed + 1u;
        } else if (kind == 0u) {
            tail_source = call(rt, ctx, 0x089396D8u, {reader, masked});
        } else if (kind == 2u) {
            const u32 length = call(rt, ctx, 0x089396D8u, {reader, masked});
            call(rt, ctx, guest::memcpy, {destination, length, count});
            const s32 total = signed_of(count);
            if (total > 0) {
                u32 source = packed + 1u + (total >> 3) + ((total & 7) != 0 ? 1u : 0u);
                for (s32 i = 0; i != total; ++i) {
                    const u32 bit = (u8_at(rt, packed + 1u + (i >> 3)) >> (i & 7)) & 1u;
                    if (bit != 0u) {
                        put8(rt, destination + static_cast<u32>(i), u8_at(rt, source));
                        source += 1u;
                    }
                }
            }
            give(ctx, total <= 0 ? static_cast<u32>(total & 7) : 0u);
            return;
        } else {
            give(ctx, 2u);
            return;
        }
    }
    tail_call(ctx, 0x08B79A88u, {destination, tail_source, word(rt, word(rt, reader + 4u) + 0x18u)});
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the second word of entry index in the
// table at self+8; otherwise returns the word at +4 of the entry 0x08938EF0(self, index) gives.
void func_08939898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 info = word(rt, self + 4u);
    const u32 kind = word(rt, info + 8u);
    if (kind != 1u) {
        const u32 entry = call(rt, ctx, 0x08938EF0u, {self, index, info});
        give(ctx, word(rt, entry + 4u));
    } else {
        give(ctx, word(rt, word(rt, self + 8u) + index * 8u + 4u));
    }
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the first word of entry index in the
// table at self+8; otherwise returns the word at +0 of the entry 0x08938EF0(self, index) gives.
void func_089398DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 info = word(rt, self + 4u);
    const u32 kind = word(rt, info + 8u);
    if (kind != 1u) {
        const u32 entry = call(rt, ctx, 0x08938EF0u, {self, index, info});
        give(ctx, word(rt, entry));
    } else {
        give(ctx, word(rt, word(rt, self + 8u) + index * 8u));
    }
}

// owner (a0), level (a1), scale (a2), x (a3), y (t0): stores 1.0 into *scale and the owner's +0x748/+0x749 bytes into *x/*y
// when present, scales the +0x740 float by the table 0x08CF2990's +0x78 (resetting it in state 2), writes the level
// 0/1/2 into *level, and returns the scaled float in f0.
void func_0893AE60(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, argument(ctx, 0) + 8u);
    const u32 level = argument(ctx, 1);
    const u32 scale = argument(ctx, 2);
    const u32 x = argument(ctx, 3);
    const u32 y = argument(ctx, 4);
    if (scale != 0u) put_float(rt, scale, 1.0f);
    if (x != 0u) put(rt, x, static_cast<u32>(s8_at(rt, owner + 0x748u)));
    if (y != 0u) put(rt, y, static_cast<u32>(s8_at(rt, owner + 0x749u)));
    constexpr u32 kTable = 0x08CF2990u;
    const float value = psp_mul(float_at(rt, owner + 0x740u), float_at(rt, kTable + 0x78u));
    if (s8_at(rt, owner + 0x748u) == 2) put(rt, owner + 0x740u, 0u);
    if (level != 0u) {
        u32 result = 0u;
        if (float_at(rt, kTable + 0x80u) < value) result = 2u;
        else if (float_at(rt, kTable + 0x7Cu) < value) result = 1u;
        put(rt, level, result);
        give(ctx, result);
    }
    give_float(ctx, value);
}

} // namespace st_08936748
} // namespace gt::game

GT_DECOMP(0x08936748u, gt::game::st_08936748::func_08936748, gt::ReturnKind::Word);
GT_DECOMP(0x08937BB8u, gt::game::st_08936748::func_08937BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08937E78u, gt::game::st_08936748::func_08937E78, gt::ReturnKind::Word);
GT_DECOMP(0x08938554u, gt::game::st_08936748::func_08938554, gt::ReturnKind::Word);
GT_DECOMP(0x089385F4u, gt::game::st_08936748::func_089385F4, gt::ReturnKind::Word);
GT_DECOMP(0x08938E68u, gt::game::st_08936748::func_08938E68, gt::ReturnKind::Word);
GT_DECOMP(0x08938EACu, gt::game::st_08936748::func_08938EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08938F88u, gt::game::st_08936748::func_08938F88, gt::ReturnKind::Word);
GT_DECOMP(0x089396F8u, gt::game::st_08936748::func_089396F8, gt::ReturnKind::Word);
GT_DECOMP(0x08939898u, gt::game::st_08936748::func_08939898, gt::ReturnKind::Word);
GT_DECOMP(0x089398DCu, gt::game::st_08936748::func_089398DC, gt::ReturnKind::Word);
GT_DECOMP(0x0893AE60u, gt::game::st_08936748::func_0893AE60, gt::ReturnKind::Float);
