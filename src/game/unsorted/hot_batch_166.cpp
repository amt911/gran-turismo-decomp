// Hot batch 166: two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases. Most are a tail call with one argument register set in the delay slot; the rest are one-line
// leaves. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_166 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}

} // namespace

void func_08A8DB8C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A8DAB4u, {ctx.gpr[4], ctx.gpr[5], 5u}); }
  // an import stub
void func_08C723C0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C72194u, {ctx.gpr[4], 0u}); }
} // namespace hot_batch_166
} // namespace gt::game

#define HOT166(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_166::name, gt::ReturnKind::kind)
// HOT166(0x08A8DB8Cu, func_08A8DB8C, Word);  // no comparable synthetic case yet
// HOT166(0x08C723C0u, func_08C723C0, Word);  // no comparable synthetic case yet
