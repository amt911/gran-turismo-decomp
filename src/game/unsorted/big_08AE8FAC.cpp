// Big function 0x08AE8FAC (a0 = the owner, f12 = a time scale): walks the owner's list of nodes (head at +0x1C, linked at +4, the
// walk stops at a node whose +8 is negative) and settles each node whose state word (0x08AE8EAC) is exactly "bit 0 set, bit 4 clear".
//   * such a node adds its flags (& 0x160) to the owner's word +0xC and scales the time by the node's short +0x14 and the global
//     float 0x08CB614C when its short at +0x5C+2 has bit 0x400; 0x08AE86F8 / 0x08AE87F8 advance the node with the scaled time;
//   * the node's change record is built on the frame (0x08AD8E24, 0x08AD8E84, 0x08AE8874) when the owner's table short (+0x10 -> +0x70)
//     or the node's own +0x5C short is non-zero, or the node's slot (byte +0xB) is set in the owner's +0x98 / +0x9C masks, or the
//     node's record is not blank (0x08AE87C4); it is applied (0x08AE8A1C when it has bits 0x10FC or the slot is in the +0x98 mask,
//     0x08AE8D50 when it has bits 0xB00 or the slot is in the +0x9C mask) and the node's +0x5C short is cleared;
//   * any other node goes to 0x08AE740C.
// No result (the caller ignores v0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08AE8FAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNodeState = 0x08AE8EACu;   // (node): the node's state flags
constexpr u32 kNodeRelease = 0x08AE740Cu; // (node)
constexpr u32 kAdvance = 0x08AE86F8u;     // (node + 0x14), f12 = time
constexpr u32 kAdvanceRecord = 0x08AE87F8u; // (node + 0x5C, node + 0xA8), f12 = time
constexpr u32 kRecordBlank = 0x08AE87C4u; // (node + 0x5C)
constexpr u32 kRecordInit = 0x08AD8E24u;  // (frame, owner table)
constexpr u32 kRecordSet = 0x08AD8E84u;   // (frame, node + 0x5C)
constexpr u32 kRecordMerge = 0x08AE8874u; // (frame, node + 0x5C, node + 0xA8)
constexpr u32 kApplyA = 0x08AE8A1Cu;      // (node, frame)
constexpr u32 kApplyB = 0x08AE8D50u;      // (node, frame)
constexpr u32 kTimeScale = 0x08CB614Cu;   // a float

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
u32 half_at(Runtime &rt, u32 address) { return word(rt, address) & 0xFFFFu; }
std::int32_t signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(half_at(rt, address)); }
std::int32_t signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(word(rt, address) & 0xFFu); }

} // namespace
} // namespace big_08AE8FAC
} // namespace gt::game

