// Structured rewrites of functions from 08B53898 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B53898 {

using namespace gt::game::structured;

namespace {

namespace v = gt::vfpu;

constexpr u32 kGraphicsState_r185 = &g_08D6CE00;
constexpr u32 kDisplayList_r185 = &g_08D6CE5C;
constexpr u32 kVertexCursor_r185 = data_08D6CE60;

enum Vector_r185 : u32 {
    C000 = 0x00u, C010 = 0x01u, C020 = 0x02u, C030 = 0x03u, C100 = 0x04u,
    C400 = 0x10u, C410 = 0x11u, C420 = 0x12u, C430 = 0x13u
};
constexpr u32 lane_r185(u32 column, u32 index) { return column + index * 0x20u; }

// Sets the four lanes of a vector from float bits.
void set_vector_r185(AllegrexContext &ctx, u32 vector, const u32 (&bits)[4]) {
    for (u32 i = 0u; i < 4u; ++i) v::move_to(ctx, bits[i], lane_r185(vector, i));
}

} // namespace

} // namespace st_08B53898
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B53898;

// object (a0), mask (a1): clears the mask's bits in word(object + 0x6C); for each bit that was set, from the highest down,
// calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with (object, handler). Returns the leading-zero
// count of the last bits (32 after the last bit); nothing to clear leaves v0 untouched.
GT_FUNCTION(0x08B59118u, func_08B59118, Void, (Game &game, Ptr<Object_08B552EC> object, u32 mask)) {
    const auto clz = [](u32 x) { return x == 0u ? 32u : static_cast<u32>(__builtin_clz(x)); };
    GT_FRAME(0x10u);
    const u32 flags = object->f6C;
    u32 bits = flags & mask;
    if (bits == 0u) return;
    object->f6C = ~mask & flags;
    u32 entry = methods_08CE0E54;
    u32 shift = clz(bits);
    do {
        entry -= shift * 4u + 4u;  // one entry back per bit, the clear ones above included
        const u32 handler = word(game, entry);
        bits = (bits << shift) << 1;
        call_address(game, handler, {object, handler});
        shift = clz(bits);
    } while (bits != 0u);
}

// Calls 0x08B62884(self, first, second, third); when it answers zero the object at *(self + 8) runs its slot 0x18 with
// the same arguments. Returns 1 or that slot's answer (both in v0 and v1).
GT_FUNCTION(0x08B628BCu, func_08B628BC, Word, (Game &game, Ptr<Object_08B626D0> self, u32 first, u32 second, Ptr<Object_08B62884_3> third)) {
    GT_FRAME(0x20u);
    const u32 handled = func_08B62884(game, pointer_cast<Object_08B6259C>(self), first, second, third);
    if (handled == 0u) {
        const Ptr<Object_08B62804_inner> object = self->f8;
        const u32 answer = call_virtual(game, object, 0x18u, {object, first, second, third}).v0;
        return answer;
    } else {
        return 1u;
    }
}

// Compares the keys (a0[4], a3[4]): equal records t0, a2 and a category in t3; otherwise, when t0 == t2 and t1[4] ==
// a0[4], records a2 in t3[8]; else calls the virtual +0x1C of the object in a0[8]. Answers 0 or that call's result.
GT_FUNCTION(0x08B62934u, func_08B62934, Word,
            (Game &game, Ptr<Object_08B626D0> self, u32 first, u32 second, Ptr<Object_08B62934_3> third, u32 fourth, Ptr<Object_08B62934_5> fifth, u32 sixth, Ptr<Object_08B62934_7> record)) {
    GT_FRAME(0x10u);
    if (self->f4 == third->f4) {
        const u32 category = sixth == fourth + first ? 6u : 1u;
        record->f4 = second;
        record->f0 = fourth;
        if (signed_of(first) >= 0) {
            record->fC = category;
        } else if (first == 0xFFFFFFFEu) {
            record->fC = 1u;
        }
        return 0u;
    }
    if (fourth == sixth && fifth->f4 == self->f4) {
        record->f8 = second;
        return 0u;
    }
    const Ptr<Object_08B62804_inner> holder = self->f8;
    return call_virtual(game, holder, 0x1Cu, {holder}).v0;
}

} // namespace gt::game

