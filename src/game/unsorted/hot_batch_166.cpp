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
// Tail calls that store first.
void func_089D9B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x90u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x089D9A84u;
}
// func_089D9B88 with other constants:
void func_08A2394C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x80u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A2396C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x88u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
// func_089D9B88 with other constants:
void func_08A07614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x13Cu, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A075E4u;
}
void func_08A23944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x74u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x78u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A2395C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x84u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x7Cu, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x70u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08AC22EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 8u, ctx.gpr[5]);
    ctx.pc = 0x08AC223Cu;
}
// func_08AC22EC with other constants:
void func_089097E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 12u, ctx.gpr[5]);
    ctx.pc = 0x08909628u;
}
void func_089097E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 16u, ctx.gpr[5]);
    ctx.pc = 0x08909628u;
}
// func_08AC22EC with other constants:
void func_089C48AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 388u, ctx.gpr[5]);
    ctx.pc = 0x089C4810u;
}

} // namespace hot_batch_166
} // namespace gt::game

#define HOT166(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_166::name, gt::ReturnKind::kind)
// HOT166(0x08A8DB8Cu, func_08A8DB8C, Word);  // no comparable synthetic case yet
// HOT166(0x08C723C0u, func_08C723C0, Word);  // no comparable synthetic case yet
HOT166(0x089D9B88u, func_089D9B88, Word);
HOT166(0x08A2394Cu, func_08A2394C, Word);
HOT166(0x08A2396Cu, func_08A2396C, Word);
HOT166(0x08A07614u, func_08A07614, Word);
HOT166(0x08A23944u, func_08A23944, Word);
HOT166(0x08A23954u, func_08A23954, Word);
HOT166(0x08A2395Cu, func_08A2395C, Word);
HOT166(0x08A23964u, func_08A23964, Word);
HOT166(0x08A23974u, func_08A23974, Word);
HOT166(0x08AC22ECu, func_08AC22EC, Word);
HOT166(0x089097E0u, func_089097E0, Word);
HOT166(0x089097E8u, func_089097E8, Word);
HOT166(0x089C48ACu, func_089C48AC, Word);
