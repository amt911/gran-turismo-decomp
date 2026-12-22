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

void func_08B57420(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const u32 mode = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    const u32 floats = ctx.gpr[6];
    if (mode == 2u) {
        ctx.gpr[2] = 2u;
        return;
    }
    if (selector >= 12u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = kJumpTable + selector * 4u;
    switch (selector) {
    case 0u: {
        const u32 packed = pack_floats(rt, ctx, floats);
        append(rt, ctx, {with_low24(0x55000000u, packed)});
        return;
    }
    case 1u: {
        const u32 packed = pack_floats(rt, ctx, floats);
        append(rt, ctx, {with_low24(0x56000000u, packed), 0x58000000u | (packed >> 24)});
        return;
    }
    case 2u: {
        const u32 packed = pack_floats(rt, ctx, floats);
        append(rt, ctx, {with_low24(0x55000000u, packed), with_low24(0x56000000u, packed), 0x58000000u | (packed >> 24)});
        return;
    }
    case 3u: {
        const u32 packed = pack_floats(rt, ctx, floats);
        append(rt, ctx, {with_low24(0x54000000u, packed)});
        return;
    }
    case 4u: {
        const u32 packed = pack_floats(rt, ctx, floats);
        append(rt, ctx, {with_low24(0x57000000u, packed)});
        return;
    }
    case 11u: {
        const u32 raw = word(rt, floats);
        const u32 command = with_low24(0x5B000000u, raw >> 8);
        u32 list = word(rt, kListPointer);
        put(rt, list, command);
        put(rt, kListPointer, list + 4u);
        ctx.gpr[2] = command;
        return;
    }
    default:
        return;
    }
}

} // namespace big_08B57420
} // namespace gt::game

GT_DECOMP(0x08B57420u, gt::game::big_08B57420::func_08B57420, gt::ReturnKind::Word);
