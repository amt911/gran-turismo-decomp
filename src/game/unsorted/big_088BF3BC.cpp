// 0x088BF3BC (a0 = the axis object, a1 = key, a2 = the two output floats): one steering/force axis step.
// self+0x14 = the axis parameters (byte +9 = which terms are on: 1 slip term, 2 margin term, 4 wheel balance; floats +0x7C,
// +0x84 gains, +0x88 step), self+0x24 = the axis state (bytes +0x10 kind, +0x11, +0x12, +0x15, +0x96, floats +0x20 blend,
// +0x54 current, +0x58 / +0x5C margins), self+0x2C = the band (floats +0x20 low, +0x24 high), self+8 = the world
// (float +0x704, +0x4F4 step scale, +0x28 / +0x2C direction, 4 wheel records of 0x118 bytes from +0, flag byte +0x15D).
// It sums the terms into a target, clamps it to the band, moves the state's current value toward it by one step and adds
// current * the world's direction to the two floats at a2. Repaired from the 2026-12-16 draft: frame slots 0/4/8/0xC/0x10/0x14
// are the callees' outputs; no register spills (the guest frame is GuestFrame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088BF3BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAxisSample = 0x088BF1FCu;   // (self, kind, kind2, key, out *, f12 = 0): writes two floats at out
constexpr u32 kNormalize = 0x08B498ACu;    // (out0 *, out1 *, f12 = float): writes two floats
constexpr u32 kWorldKind = 0x088B1A0Cu;    // (self->vtable owner): returns a small kind (2 or 3 skips the wheel term)

} // namespace
} // namespace big_088BF3BC
} // namespace gt::game

