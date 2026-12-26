// Structured rewrites of functions from 08B53898 on, in address order (each was a register-style body before; same address, same behaviour).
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

constexpr u32 kGraphicsState_r185 = 0x08D6CE00u;
constexpr u32 kDisplayList_r185 = 0x08D6CE00u + 0x5Cu;
constexpr u32 kVertexCursor_r185 = 0x08D6CE00u + 0x60u;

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
GT_FUNCTION(0x08B59118u, func_08B59118, Void, (Game &game, u32 object, u32 mask)) {
    const auto clz = [](u32 x) { return x == 0u ? 32u : static_cast<u32>(__builtin_clz(x)); };
    Frame frame(game, 0x10u);
    const u32 flags = word(game, object + 0x6Cu);
    u32 bits = flags & mask;
    if (bits == 0u) return;
    put(game, object + 0x6Cu, ~mask & flags);
    u32 entry = 0x08CE0E54u;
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
GT_FUNCTION(0x08B628BCu, func_08B628BC, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    const u32 handled = func_08B62884(game, self, first, second, third);
    if (handled == 0u) {
        const u32 object = word(game, self + 8u);
        const u32 answer = call_virtual(game, object, 0x18u, {object, first, second, third}).v0;
        return answer;
    } else {
        return 1u;
    }
}

// Compares the keys (a0[4], a3[4]): equal records t0, a2 and a category in t3; otherwise, when t0 == t2 and t1[4] ==
// a0[4], records a2 in t3[8]; else calls the virtual +0x1C of the object in a0[8]. Answers 0 or that call's result.
GT_FUNCTION(0x08B62934u, func_08B62934, Word,
            (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 record)) {
    Frame frame(game, 0x10u);
    if (word(game, self + 4u) == word(game, third + 4u)) {
        const u32 category = sixth == fourth + first ? 6u : 1u;
        put(game, record + 4u, second);
        put(game, record + 0u, fourth);
        if (signed_of(first) >= 0) {
            put(game, record + 0xCu, category);
        } else if (first == 0xFFFFFFFEu) {
            put(game, record + 0xCu, 1u);
        }
        return 0u;
    }
    if (fourth == sixth && word(game, fifth + 4u) == word(game, self + 4u)) {
        put(game, record + 8u, second);
        return 0u;
    }
    const u32 holder = word(game, self + 8u);
    return call_virtual(game, holder, 0x1Cu, {holder}).v0;
}

} // namespace gt::game

