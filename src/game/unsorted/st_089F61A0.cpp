// Structured rewrites of functions from 089F61A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F61A0 {

using namespace gt::game::structured;

// Constructor of the object in a0: the base constructor 0x08A0FDD8, the two vtables, 1.0 at +0x80, 2.0 at +0x88 and the
// other fields from +0x78 to +0x99 cleared.
void func_089F61A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0FDD8u, {object});
    put(rt, object, 0x08CC7E40u);
    put(rt, object + 0x38u, 0x08CC800Cu);
    put_float(rt, object + 0x80u, 1.0f);
    put_float(rt, object + 0x88u, 2.0f);
    put(rt, object + 0x9Cu, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put(rt, object + 0x90u, 0u);
    put(rt, object + 0x94u, 0u);
    put8(rt, object + 0x98u, 0u);
    put8(rt, object + 0x99u, 0u);
    give(ctx, 0x08CC7E40u);
}

// Sets up the vector in a0 with a 0x20-byte block: 0x08BE6028 fills one element from four 1.0 floats and the word -1.
// Then the end is one element past the start and +0xC is -1. Returns the new end.
void func_089FA008(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    const u32 block = call(rt, ctx, guest::memalign, {0x10u, 0x20u});
    put(rt, object, block);
    put(rt, object + 4u, block);
    put(rt, object + 8u, block + 0x20u);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x10u), 1.0f);
    put_float(rt, frame.at(0x1Cu), 1.0f);
    put_float(rt, frame.at(0x18u), 1.0f);
    put_float(rt, frame.at(0x14u), 1.0f);
    call(rt, ctx, 0x08BE6028u, {block, 1u, frame.at(0x10u), frame.at(0u)});
    const u32 begin = word(rt, object);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    const u32 end = begin + 0x20u;
    put(rt, object + 4u, end);
    give(ctx, end);
}

// Builds something from a1 with 0x089FAEC0 and hands it to 0x089F9ED4 together with the object in a0. Returns the object.
void func_089FAF9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 built = call(rt, ctx, 0x089FAEC0u, {source, source});
    call(rt, ctx, 0x089F9ED4u, {object, built});
    give(ctx, object);
}

// Resizes the vector of 0x20-byte elements in a0 to a1 elements (the default element is four 1.0 floats and -1). When it
// had one element, the new ones are copies of it. Returns 1 if a1 >= 2 and nothing was copied, else 0.
void func_089FB168(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    put_float(rt, frame.at(0u), 1.0f);
    const s32 size = signed_of(end - begin) >> 5;
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0xCu), 1.0f);
    put_float(rt, frame.at(8u), 1.0f);
    put_float(rt, frame.at(4u), 1.0f);
    if (count < static_cast<u32>(size)) {
        call(rt, ctx, 0x08C0DBBCu, {vector, begin + count * 0x20u, end, begin});
    } else {
        call(rt, ctx, 0x08C0E3B8u, {vector, end, count - static_cast<u32>(size), frame.at(0u)});
    }
    const bool two_or_more = signed_of(count) >= 2;
    if (size != 1 || !two_or_more) {
        give(ctx, two_or_more ? 1u : 0u);
        return;
    }
    for (s32 index = 1; index < signed_of(count); ++index) {
        const u32 first = word(rt, vector);
        const u32 element = first + static_cast<u32>(index) * 0x20u;
        if (element != first) {
            call(rt, ctx, 0x089641C4u, {element, first});
            put(rt, element + 0x10u, word(rt, first + 0x10u));
        }
    }
    give(ctx, 0u);
}

// Constructor of the object in a0: the base 0x08A5B828, the flag byte at +0x11 set, its vtable, the word a1 at +0xC and
// the byte at +0x10 cleared.
void func_089FE344(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A5B828u, {object, value});
    put8(rt, object + 0x11u, 1u);
    put(rt, object, 0x08CCFD98u);
    put(rt, object + 0xCu, value);
    put8(rt, object + 0x10u, 0u);
    give(ctx, 0x08CCFD98u);
}

// Constructor of the object in a0 with argument a1: the base 0x08A0D658, the two vtables, then 0x08A17B10 on the member
// at +0x120.
void func_089FE4A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A0D658u, {object, value});
        put(rt, object, 0x08CC84E0u);
        put(rt, object + 0x38u, 0x08CC8738u);
        give(ctx, 0x08CC8738u);
    }
    tail_call(ctx, 0x08A17B10u, {object + 0x120u, value});
}

// Constructor of the object in a0: the base 0x08A0FDD8, the two vtables, the member at +0x78 built with its owner, 1 at
// +0x94 and the byte at +0x98 cleared. Returns 1.
void func_089FF1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0FDD8u, {object});
    put(rt, object, 0x08CC73A8u);
    put(rt, object + 0x38u, 0x08CC7588u);
    call(rt, ctx, 0x089B883Cu, {object + 0x78u, object});
    put(rt, object + 0x94u, 1u);
    put8(rt, object + 0x98u, 0u);
    give(ctx, 1u);
}

// Walks up to a1 entries of the owner in a0: 0x08A00B0C gives the first, 0x08968A98 each next one. Returns the entry
// reached, null if the list ended.
void func_08A00BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 entry = call(rt, ctx, 0x08A00B0Cu, {owner, limit});
    if (entry == 0u || limit == 0u) return;
    u32 walked = 0u;
    do {
        entry = call(rt, ctx, 0x08968A98u, {entry});
        ++walked;
    } while (entry != 0u && walked != limit);
}

// Measures (0x0896A35C) every node of the list at +0xF4 of a0 that lacks flag 0x1000, and raises the floats at a1 and a2
// to the two measures. Returns the number of nodes measured.
void func_08A01014(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 largest_first = argument(ctx, 1);
    const u32 largest_second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 count = 0u;
    u32 node = word(rt, object + 0xF4u);
    while (node != 0u) {
        if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
            ++count;
            call(rt, ctx, 0x0896A35Cu, {node, 0u, 0u, frame.at(0u), frame.at(4u)});
            float first = float_at(rt, largest_first);
            const float measured_first = float_at(rt, frame.at(0u));
            const float measured_second = float_at(rt, frame.at(4u));
            if (first < measured_first) first = measured_first;
            put_float(rt, largest_first, first);
            float second = float_at(rt, largest_second);
            if (second < measured_second) second = measured_second;
            put_float(rt, largest_second, second);
        }
        node = call(rt, ctx, 0x08968A38u, {node});
    }
    give(ctx, count);
}

// Wraps float number a2 of the array at a1 + 0x20 in a temporary float object, passes it to 0x08A76ABC on a0 and
// destroys it. Returns a0.
void func_08A03ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {holder}, {float_at(rt, table + index * 4u + 0x20u)});
    call(rt, ctx, 0x08A76ABCu, {object, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, object);
}

// Constructor of the object in a0: the base 0x08A76ACC, its vtable, four floats of 1.0 from +0x20 and -1 at +0x30.
void func_08A03D58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CBBE10u);
    put_float(rt, object + 0x2Cu, 1.0f);
    put_float(rt, object + 0x28u, 1.0f);
    put_float(rt, object + 0x24u, 1.0f);
    put_float(rt, object + 0x20u, 1.0f);
    put(rt, object + 0x30u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_089F61A0
} // namespace gt::game

GT_DECOMP(0x089F61A0u, gt::game::st_089F61A0::func_089F61A0, gt::ReturnKind::Word);
GT_DECOMP(0x089FA008u, gt::game::st_089F61A0::func_089FA008, gt::ReturnKind::Word);
GT_DECOMP(0x089FAF9Cu, gt::game::st_089F61A0::func_089FAF9C, gt::ReturnKind::Word);
GT_DECOMP(0x089FB168u, gt::game::st_089F61A0::func_089FB168, gt::ReturnKind::Word);
GT_DECOMP(0x089FE344u, gt::game::st_089F61A0::func_089FE344, gt::ReturnKind::Word);
GT_DECOMP(0x089FE4A8u, gt::game::st_089F61A0::func_089FE4A8, gt::ReturnKind::Word);
GT_DECOMP(0x089FF1C0u, gt::game::st_089F61A0::func_089FF1C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A00BF4u, gt::game::st_089F61A0::func_08A00BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A01014u, gt::game::st_089F61A0::func_08A01014, gt::ReturnKind::Word);
GT_DECOMP(0x08A03ABCu, gt::game::st_089F61A0::func_08A03ABC, gt::ReturnKind::Word);
GT_DECOMP(0x08A03D58u, gt::game::st_089F61A0::func_08A03D58, gt::ReturnKind::Word);
