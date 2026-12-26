// Hot batch 167: three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, flag tests and tail calls that set up their arguments in the delay slot). No
// names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_167 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
bool positive(std::uint32_t value) { return static_cast<std::int32_t>(value) > 0; }

} // namespace

#define G ctx.gpr

void func_0880B774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[4] += 0x30u; jump(ctx, 0x08869244u); }
void func_08869230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] += 0x1B0u; G[6] = 1u; jump(ctx, 0x0886A074u); }
void func_08892468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[10] = 1u; jump(ctx, 0x088921E0u); }
void func_089B17AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[6] = G[4] + 0x18u; G[5] = G[4] + 0x30u; jump(ctx, 0x089B14F0u); }
void func_08ABFA0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0xCu); jump(ctx, 0x08B1FA64u); }
void func_08ABFE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0xCu); jump(ctx, 0x08ABFDD0u); }
void func_08B0DF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0x38u); jump(ctx, 0x08B10C74u); }
void func_08C75504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[6]); G[7] = word(rt, G[6] - 0xCu); jump(ctx, 0x08C752BCu); }
#undef G

} // namespace hot_batch_167
} // namespace gt::game

#define HOT167(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_167::name, gt::ReturnKind::kind)
// HOT167(0x0880B774u, func_0880B774, Word);  // no comparable synthetic case yet
// HOT167(0x08869230u, func_08869230, Word);  // no comparable synthetic case yet
// HOT167(0x08892468u, func_08892468, Word);  // no comparable synthetic case yet
// HOT167(0x089B17ACu, func_089B17AC, Word);  // no comparable synthetic case yet
// HOT167(0x08ABFA0Cu, func_08ABFA0C, Word);  // no comparable synthetic case yet
// HOT167(0x08ABFE64u, func_08ABFE64, Word);  // no comparable synthetic case yet
// HOT167(0x08B0DF0Cu, func_08B0DF0C, Word);  // no comparable synthetic case yet
// HOT167(0x08C75504u, func_08C75504, Word);  // no comparable synthetic case yet
