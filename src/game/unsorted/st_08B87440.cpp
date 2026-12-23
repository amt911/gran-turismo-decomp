// Structured rewrites of functions from 08B87440 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B87440 {

using namespace gt::game::structured;

namespace {

// Copies the halfwords of [first, last) to destination (nothing is stored while it is null); returns the end of the copy.
static u32 copy_halfwords_873(Runtime &rt, u32 first, u32 last, u32 destination) {
    for (u32 source = first; source != last; source += 2u) {
        if (destination != 0u) put16(rt, destination, u16_at(rt, source));
        destination += 2u;
    }
    return destination;
}

} // namespace

// Destructor: sets its own table, destroys the holder at +0x38, then sets the base table and tail-calls 0x08A7D4E4 on the object (a0).
void func_08B87440(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CB8400u);
        give(ctx, 0x08CB8400u);
        call(rt, ctx, guest::holder_destroy, {object + 0x38u});
        put(rt, object, 0x08CB7440u);
        give(ctx, 0x08CB7440u);
    }
    tail_call(ctx, 0x08A7D4E4u, {object});
}

// Assigns source (a1) to the member at +0x100 of the object (a0): 0x089641C4, then the word at +0x10. Self-assignment is skipped.
void func_08B886C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x100u;
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (source != member) {
        call(rt, ctx, 0x089641C4u, {member, source});
        put(rt, member + 0x10u, word(rt, source + 0x10u));
    }
}

// Destroys and frees the object in a1, if there is one: 0x0880BEF8, then 0x08B64654.
void func_08B88F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0880BEF8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Destructor of the object in a1: the holder at +0x2D8, the vectors of 32-byte (+0x23C) and 16-byte (+0x230) elements, then the object.
void func_08B896E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (object == 0u) return;
    call(rt, ctx, guest::holder_destroy, {object + 0x2D8u});

    const u32 wide_vector = object + 0x23Cu;
    call(rt, ctx, 0x08B891ACu, {word(rt, wide_vector), word(rt, wide_vector + 4u), frame.at(1u)});
    const u32 wide = word(rt, wide_vector);
    const u32 wide_bytes = (word(rt, wide_vector + 8u) - wide) & ~31u;
    give(ctx, wide);
    if (wide != 0u) call(rt, ctx, 0x08A5BC54u, {wide, wide_bytes, 4u});

    const u32 narrow_vector = object + 0x230u;
    call(rt, ctx, 0x08B891BCu, {word(rt, narrow_vector), word(rt, narrow_vector + 4u), frame.at(0u)});
    const u32 narrow = word(rt, narrow_vector);
    const u32 narrow_bytes = (word(rt, narrow_vector + 8u) - narrow) & ~15u;
    give(ctx, narrow);
    if (narrow != 0u) call(rt, ctx, 0x08A5BC54u, {narrow, narrow_bytes, 4u});

    call(rt, ctx, 0x08B64654u, {object});
}

// Ring of 100 (a0, a1 = step): advances the position at +8 (wrapping once) and takes the step from the total at +0xC. Returns the new position.
void func_08B89DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    u32 position = word(rt, ring + 8u) + step;
    const u32 total = word(rt, ring + 0xCu) - step;
    if (position >= 100u) position -= 100u;
    put(rt, ring + 8u, position);
    put(rt, ring + 0xCu, total);
    give(ctx, position);
}

// Ring of 100 (a0, a1 = step): advances the position at +4 (wrapping once) and adds the step to the total at +0xC. Returns the new position.
void func_08B89DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    u32 position = word(rt, ring + 4u) + step;
    const u32 total = word(rt, ring + 0xCu) + step;
    if (position >= 100u) position -= 100u;
    put(rt, ring + 4u, position);
    put(rt, ring + 0xCu, total);
    give(ctx, position);
}

// Calls the function pointer at +4 of a0 with a2 as its first argument.
void func_08B8A624(Runtime &rt, AllegrexContext &ctx) {
    const u32 functor = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_pointer(rt, ctx, word(rt, functor + 4u), {value});
}

// Fills the halfwords of [first, last) (a0, a1) with the one at a2; returns last (v0 is left alone for an empty range).
void func_08B8A6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 value = u16_at(rt, argument(ctx, 2));
    if (first == last) return;
    for (u32 cursor = first; cursor != last; cursor += 2u) put16(rt, cursor, value);
    give(ctx, last);
}

// Copies the halfwords of [a0, a1) to a2; returns the end of the copy.
void func_08B8A6FC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_halfwords_873(rt, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Copies the halfwords of [a0, a1) to a2; returns the end of the copy.
void func_08B8A7F8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_halfwords_873(rt, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Final insertion sort of the 24-byte elements {word, word, vector of halfwords} in [first, last): insertion sort of up to 16,
// then a linear insert of each later one through a copy on the stack.
void func_08B8B33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    if (signed_of(last - first) / 24 < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B8B0BCu, {first, last});
        return;
    }
    const u32 threshold = first + 0x180u;
    give(ctx, 0u);
    call(rt, ctx, 0x08B8B0BCu, {first, threshold});

    const u32 copy = frame.at(8u);
    const u32 vector = frame.at(0x10u);
    for (u32 element = threshold; element != last; element += 0x18u) {
        const u32 second_key = word(rt, element + 4u);
        const u32 first_key = word(rt, element);
        put(rt, copy + 4u, second_key);
        put(rt, copy, first_key);
        const u32 source_begin = word(rt, element + 8u);
        const u32 bytes = (word(rt, element + 0xCu) - source_begin) & ~1u;
        put(rt, vector, 0u);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = storage + bytes;
        put(rt, vector, storage);
        put(rt, vector + 4u, storage);
        const u32 begin_again = word(rt, element + 8u);
        const u32 end_again = word(rt, element + 0xCu);
        put(rt, vector + 8u, capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {begin_again, end_again, storage, frame.at(1u)});
        put(rt, vector + 4u, end);
        call(rt, ctx, 0x08B8AFE8u, {element, copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});

        const u32 copied = word(rt, vector);
        const u32 copied_bytes = (word(rt, vector + 8u) - copied) & ~1u;
        give(ctx, copied);
        if (copied != 0u) call(rt, ctx, 0x08A5BC54u, {copied, copied_bytes, 4u});
    }
}

// Returns the 64-bit constant stored at 0x08C88094.
void func_08B8C410(Runtime &rt, AllegrexContext &ctx) {
    give_pair(ctx, word(rt, 0x08C88094u), word(rt, 0x08C88098u));
}

} // namespace st_08B87440
} // namespace gt::game

GT_DECOMP(0x08B87440u, gt::game::st_08B87440::func_08B87440, gt::ReturnKind::Word);
GT_DECOMP(0x08B886C4u, gt::game::st_08B87440::func_08B886C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B88F00u, gt::game::st_08B87440::func_08B88F00, gt::ReturnKind::Word);
GT_DECOMP(0x08B896E4u, gt::game::st_08B87440::func_08B896E4, gt::ReturnKind::Void);
GT_DECOMP(0x08B89DACu, gt::game::st_08B87440::func_08B89DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B89DD4u, gt::game::st_08B87440::func_08B89DD4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A624u, gt::game::st_08B87440::func_08B8A624, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A6D8u, gt::game::st_08B87440::func_08B8A6D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A6FCu, gt::game::st_08B87440::func_08B8A6FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A7F8u, gt::game::st_08B87440::func_08B8A7F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8B33Cu, gt::game::st_08B87440::func_08B8B33C, gt::ReturnKind::Word);
GT_DECOMP(0x08B8C410u, gt::game::st_08B87440::func_08B8C410, gt::ReturnKind::DoubleWord);
