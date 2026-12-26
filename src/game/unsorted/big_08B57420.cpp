// Big function 0x08B57420 (a0 = a mode, a1 = the command selector, a2 = a pointer to four floats): appends the
// display-list words one selector writes.
//
// With a0 == 2 or a1 >= 12 nothing is written. Otherwise the jump table at 0x08C956C8 picks the commands appended at the
// graphics library's list pointer (0x08D6CE5C; the pointer moves on by the words written). 0x08B57E68 loads the four
// floats into the VFPU and returns a packed 32-bit value `packed` (its low 24 bits and its top byte):
//   a1 = 3 : 0x54 | low24                      a1 = 0 : 0x55 | low24                       a1 = 4 : 0x57 | low24
//   a1 = 1 : 0x56 | low24, 0x58 | top byte      a1 = 2 : 0x55 | low24, 0x56 | low24, 0x58 | top byte
//   a1 = 11: 0x5B | (the raw word at a2 >> 8) (no VFPU call)       a1 = 5..10: nothing.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B57420 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kJumpTable = 0x08C956C8u;
constexpr u32 kListPointer = 0x08D6CE5Cu;
constexpr u32 kPackFloats = 0x08B57E68u;  // (float *): the four floats into the VFPU, a packed value in v0

// A guest `jal` with a0 set: v0 afterwards is the callee's.
u32 pack_floats(Runtime &rt, AllegrexContext &ctx, u32 floats) {
    ctx.gpr[4] = floats;
    const GuestResult result = call_guest(rt, ctx, kPackFloats, {floats}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// Appends the words; v0 afterwards is the new list pointer, as the original leaves it.
void append(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> words) {
    u32 list = word(rt, kListPointer);
    for (const u32 value : words) {
        put(rt, list, value);
        list += 4u;
    }
    put(rt, kListPointer, list);
    ctx.gpr[2] = list;
}

constexpr u32 with_low24(u32 command, u32 value) { return (command & 0xFF000000u) | (value & 0x00FFFFFFu); }

} // namespace

} // namespace big_08B57420
} // namespace gt::game

