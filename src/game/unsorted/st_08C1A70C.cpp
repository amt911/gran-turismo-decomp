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

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C1A5EC) from the word at a0+0xC and the float at
// a0+0x18; returns the new object.
void func_08C1A760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0xCu);
    const float value = float_at(rt, self + 0x18u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08C1A5ECu, {object, owner}, {value});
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
    const u32 method = word(rt, word(rt, object) + 0xC4u);
    tail_call(ctx, method, {object, argument});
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

// Reserves room for a1 words in the vector a0 {begin, end, capacity end}: more than 0x3FFFFFFF elements reports through
// 0x08B5ADDC(0x08CB02C0); when the capacity is smaller it allocates a new block (0x08A5BC20), moves the elements
// (0x08B856F4), destroys the old range (0x08B856B0), frees the old block (0x08A5BC54) and stores the new pointers.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, vector + 8u) - begin) >> 2);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count << 2;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words << 2, 4u});
    const u32 new_end = fresh + (size_words << 2);
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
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

// Calls two members of the class of a0 through computed-offset descriptors: the offset at a0+0x18 (low bit = virtual
// slot at a0+0x14) selects the first member on *a2, the offset at a0+0x20 (slot at a0+0x1C) selects the second on the
// first result with frame temporaries; moves the temporary at frame+4 into the holder a1 when different, then destroys
// both temporaries (0x08A5B9EC).
void func_08C29CA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), destination = argument(ctx, 1), holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 function = (adjust & 1u) != 0u ? word(rt, word(rt, target) + pointer) : pointer;
    const u32 result = call(rt, ctx, function, {target, adjust, pointer, function});
    const u32 adjust2 = word(rt, self + 0x20u);
    const u32 target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = word(rt, self + 0x1Cu);
    const u32 function2 = (adjust2 & 1u) != 0u ? word(rt, word(rt, target2) + pointer2) : pointer2;
    call(rt, ctx, function2, {frame.at(0u), target2});
    call(rt, ctx, 0x08BF7C60u, {frame.at(0x4u), frame.at(0u)});
    if (destination != frame.at(0x4u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace st_08C1A70C
} // namespace gt::game

GT_DECOMP(0x08C1A70Cu, gt::game::st_08C1A70C::func_08C1A70C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A760u, gt::game::st_08C1A70C::func_08C1A760, gt::ReturnKind::Word);
GT_DECOMP(0x08C1B60Cu, gt::game::st_08C1A70C::func_08C1B60C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1F5E8u, gt::game::st_08C1A70C::func_08C1F5E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C20060u, gt::game::st_08C1A70C::func_08C20060, gt::ReturnKind::Word);
GT_DECOMP(0x08C2016Cu, gt::game::st_08C1A70C::func_08C2016C, gt::ReturnKind::Word);
GT_DECOMP(0x08C201ACu, gt::game::st_08C1A70C::func_08C201AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08C1A70C::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24790u, gt::game::st_08C1A70C::func_08C24790, gt::ReturnKind::Word);
GT_DECOMP(0x08C2626Cu, gt::game::st_08C1A70C::func_08C2626C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2815Cu, gt::game::st_08C1A70C::func_08C2815C, gt::ReturnKind::Word);
GT_DECOMP(0x08C29CA4u, gt::game::st_08C1A70C::func_08C29CA4, gt::ReturnKind::Word);
