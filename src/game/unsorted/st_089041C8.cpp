// Structured rewrites of functions from 089041C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089041C8 {

using namespace gt::game::structured;

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, 0x08B35254u, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) call(rt, ctx, 0x08B35254u, {first_buffer});
    if (word(rt, record) != 0u) {
        u32 index = 0u;
        do {
            const u32 list = word(rt, record + 4u);
            const u32 value = word(rt, list + index * 4u);
            call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + index * 28u, value});
            ++index;
        } while (index < word(rt, record));
    }
    give(ctx, 0u);
}

} // namespace st_089041C8
} // namespace gt::game

GT_DECOMP(0x0892A454u, gt::game::st_089041C8::func_0892A454, gt::ReturnKind::Word);
