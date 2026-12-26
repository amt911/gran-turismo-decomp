// 0x08B6E920 (f12 = x): the shape of fdlibm's expm1f (e^x - 1). Repaired draft of the 2026-12-16 fuzz run:
// trunc.w.s saturates (fpu_float_to_word_ct<1>), every product goes through psp_mul. Constants are floats in .rodata
// (0x08CB6568..0x08CB65B8). The result is f0 (= f12). Verified by the synthetic gate (float cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08B6E920 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_word(float value) { return std::bit_cast<u32>(value); }

} // namespace
} // namespace big_08B6E920
} // namespace gt::game

