// Structured rewrites of functions from 08C1A70C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1A70C {

using namespace gt::game::structured;

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C19CEC) from the word at a0+0xC and the byte at
// a0+0x18; returns the new object.
void func_08C1A70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08C19CECu, {object, owner, u8_at(rt, self + 0x18u)});
    give(ctx, object);
}

// Writes into the 0x100-byte ring buffer of the record (a0, buffer at +0x10, write offset at +4, fill count at +0xC) at
// most a2 bytes from a1, limited by the free space and wrapping at 0x100; returns the number of bytes written.
void func_08C1B60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    u32 source = argument(ctx, 1);
    const u32 requested = argument(ctx, 2);
    const u32 space = 0x100u - word(rt, record + 0xCu);
    const u32 limit = requested < space ? requested : space;
    if (limit != 0u) {
        const u32 offset = word(rt, record + 4u);
        u32 remaining = limit + offset;
        u32 write = record + 0x10u + offset;
        if (remaining >= 0x100u) {
            const u32 to_end = 0x100u - offset;
            for (u32 i = 0u; i != to_end; ++i) {
                put8(rt, write, u8_at(rt, source));
                source += 1u;
                write += 1u;
            }
            remaining -= 0x100u;
            write = record + 0x10u;
            if (remaining != 0u) {
                for (u32 i = 0u; i != remaining; ++i) {
                    put8(rt, write, u8_at(rt, source));
                    source += 1u;
                    write += 1u;
                }
            }
        } else {
            for (u32 i = 0u; i != limit; ++i) {
                put8(rt, write, u8_at(rt, source));
                source += 1u;
                write += 1u;
            }
        }
        put(rt, record + 4u, remaining);
        put(rt, record + 0xCu, word(rt, record + 0xCu) + limit);
    }
    give(ctx, limit);
}

// Tail-calls the virtual method at vtable offset 0xC of the object at *a0.
void func_08C1F5E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCu);
    tail_call(ctx, method, {object});
}

// Looks up the object for a1 (0x08A6158C) and its argument (0x08A61594); if the object is null it reports it through
// 0x08A5BB7C(0x08CB0284); tail-calls the object's virtual method at vtable offset 0xC4 with the argument.
void func_08C20060(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    u32 object, argument;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 holder = call(rt, ctx, 0x08A6158Cu, {key});
        argument = call(rt, ctx, 0x08A61594u, {key});
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    }
    const u32 vtable = word(rt, object);
    give(ctx, vtable);  // the original jumps with the vtable still in v0: a method that returns nothing leaves it there
    tail_call(ctx, word(rt, vtable + 0xC4u), {object, argument});
}

// Looks up the holder for a1 (0x08A61594); if the object at *holder is not null, tail-calls its virtual method at vtable
// offset 0xC0 with (object, holder); otherwise returns the holder in v0.
void func_08C2016C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    u32 holder;
    {
        GuestFrame frame(ctx, 0x10u);
        holder = call(rt, ctx, 0x08A61594u, {value});
    }
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give(ctx, holder);
        return;
    }
    const u32 method = word(rt, word(rt, object) + 0xC0u);
    tail_call(ctx, method, {object, holder});
}

// With value = a1: calls 0x08A6158C twice (the first answer is kept); the object at the second answer's word 0 is
// reported when null (0x08A5BB7C), runs its virtual method at offset 0xC4 with the first answer, then tail-calls
// 0x08A61584(value, first answer).
void func_08C201AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    u32 first, holder;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call(rt, ctx, 0x08A6158Cu, {value});
        holder = call(rt, ctx, 0x08A6158Cu, {value});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
        call_virtual(rt, ctx, object, 0xC4u, {object, first});
    }
    tail_call(ctx, 0x08A61584u, {value, first});
}

// Takes the object at *a1 (reported when null through 0x08A5BB7C(0x08CB06B8)), calls its virtual method at offset 0x48
// and stores the low half of the answer at a0+0x14; returns the answer.
void func_08C24790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    const u32 value = call_virtual(rt, ctx, object, 0x48u, {object});
    put16(rt, self + 0x14u, value);
}

// Builds a string local at the frame from t0 (0x08A76ABC), calls the member pointer at self+0x14 (offset at self+0x18,
// low bit = virtual) on the object *a2, then the member pointer at self+0x1C (offset at self+0x20) on the first result
// with the string, and destroys the string (0x08A5B9EC).
void func_08C2626C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object_holder = argument(ctx, 2);
    const u32 text = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), text});
    const u32 object = word(rt, object_holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(rt, word(rt, target) + pointer) : pointer;
    const u32 result = call(rt, ctx, function, {target, adjust, pointer, function});
    const u32 adjust2 = word(rt, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(rt, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(rt, word(rt, target2) + pointer2) : pointer2;
    call(rt, ctx, function2, {target2, frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Resets the object a0: sets its vtable to 0x08CD4108, resets the part at +0xC (0x08C00860), destroys the part at +8
// (0x08A5B9EC), sets the vtable to 0x08CD1F30 and tail-calls 0x08A5B9EC on the part at +4.
void func_08C2815C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD4108u);
        call(rt, ctx, 0x08C00860u, {self + 0xCu, word(rt, self + 0x14u)});
        call(rt, ctx, 0x08A5B9ECu, {self + 8u});
        put(rt, self, 0x08CD1F30u);
    }
    tail_call(ctx, 0x08A5B9ECu, {self + 4u});
}

} // namespace st_08C1A70C
} // namespace gt::game

GT_DECOMP(0x08C1A70Cu, gt::game::st_08C1A70C::func_08C1A70C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1B60Cu, gt::game::st_08C1A70C::func_08C1B60C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1F5E8u, gt::game::st_08C1A70C::func_08C1F5E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C20060u, gt::game::st_08C1A70C::func_08C20060, gt::ReturnKind::Word);
GT_DECOMP(0x08C2016Cu, gt::game::st_08C1A70C::func_08C2016C, gt::ReturnKind::Word);
GT_DECOMP(0x08C201ACu, gt::game::st_08C1A70C::func_08C201AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C24790u, gt::game::st_08C1A70C::func_08C24790, gt::ReturnKind::Word);
GT_DECOMP(0x08C2626Cu, gt::game::st_08C1A70C::func_08C2626C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2815Cu, gt::game::st_08C1A70C::func_08C2815C, gt::ReturnKind::Word);
