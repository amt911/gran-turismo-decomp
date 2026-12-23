// Big function 0x0897C134 (a0 = self, a1 = row, a2 = column, a3 = an effect source): creates the mesh and render objects of one
// tile of a grid effect, once per tile.
//   * Early out: when both flag bytes self+0x203 and +0x202 are set and the column is 1, v0 = 0 and nothing else runs.
//   * Otherwise the two floats of the effect (0x089AA95C, from effect+0xE4 / +0xE8, under the lock 0x08CF4A2C) go to sp+0x18 / +0x1C
//     and 0x089AAC8C answers the effect's state (the last element of the vector at effect+0x24..+0x28 whose flag word +0x138 has bit
//     0x100; 0 when there is none, and then v0 = 0).
//   * The mesh width is 8 when the state's flag word has bit 0x20, else 4. 0x08977904 answers the first mesh index (negative: none),
//     0x089773A8 the second (the signed byte at self + 2 * row + column + 0x154).
//   * First index negative: when the tile byte self + 2 * row + column + 0x14A is set, or the second index is negative, v0 = 0. Else a
//     0x3C-byte object (vtable 0x08CC9888, built by 0x089D6378 with the table word 0x08CDE768[8 * column + second]) is appended through
//     0x089D5E8C / 0x0897783C, its holder released with 0x08A5B9EC, the first index stored with 0x089773BC, and v0 = 1.
//   * First index non-negative: when the second is non-negative and differs, the same 0x3C-byte object is built for the second index
//     (without the store) and the tile byte is set to 1 (v0 would be 1). Then, when the tile byte is non-zero, a 0x40-byte object
//     (vtable 0x08CC9758, +0x3C = byte >= 2, table word [8 * column + first]) is appended and the first index stored; v0 = 1. With the
//     byte zero the function ends with v0 = 1 when the 0x3C object was built, else 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0897C134 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kTable = 0x08CDE768u;
constexpr u32 kMeshVtable = 0x08CC9888u;
constexpr u32 kRenderVtable = 0x08CC9758u;

// The call with a0.. set the way the original sets them before the jal; the callee's v0 / v1 / f0 stay in the caller's registers.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Allocates an effect object of `size` bytes and runs its constructor 0x089D6378 on it (a1 = the effect source, a2 = the state,
// a3 = the table word, t0 = row | 0x210, t1 = 0, f12 / f13 = the effect's two floats). The allocation is the object.
u32 build_object(Runtime &rt, AllegrexContext &ctx, u32 size, u32 table_index, u32 effect, u32 state, u32 row, float f12, float f13) {
    const u32 table_word = word(rt, kTable + table_index * 4u);
    const u32 object = call_keep(rt, ctx, 0x08A5BC20u, {size, 4u});
    call_keep(rt, ctx, 0x089D6378u, {object, effect, state, table_word, row | 0x210u, 0u}, {f12, f13});
    return object;
}

// Puts `object` in the frame slot, appends it to the holder (0x089D5E8C), tells the grid (0x0897783C) and releases the holder.
void append_object(Runtime &rt, AllegrexContext &ctx, u32 self, u32 object, u32 holder, u32 slot) {
    put(rt, slot, object);
    call_keep(rt, ctx, 0x089D5E8Cu, {holder, slot});
    call_keep(rt, ctx, 0x0897783Cu, {self, holder});
    call_keep(rt, ctx, 0x08A5B9ECu, {holder});
}

} // namespace
} // namespace big_0897C134
} // namespace gt::game

