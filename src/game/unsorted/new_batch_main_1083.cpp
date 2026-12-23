// Main-session batch 1083: the library's strtod (David Gay's algorithm, soft-float callees), 0x08B7CABC.
// Control flow follows the original's basic blocks (labels carry the block's address); named locals instead of registers.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1083 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

struct Dbl {
    u32 lo;
    u32 hi;
};

constexpr u32 kAdd = 0x08B71328u, kSub = 0x08B712B0u, kMul = 0x08B71394u, kDiv = 0x08B71720u;
constexpr u32 kItod = 0x08B71CE0u, kDtoi = 0x08B71DC8u;
constexpr u32 kCmpGt = 0x08B71C58u, kCmpEq = 0x08B71A08u, kCmpA = 0x08B71B30u, kCmpB = 0x08B71BD0u, kCmpC = 0x08B71A90u;
constexpr u32 kS2b = 0x08B81488u, kI2b = 0x08B815FCu, kMult = 0x08B81630u, kPow5 = 0x08B81874u, kLshift = 0x08B819B4u;
constexpr u32 kDiff = 0x08B81B70u, kCmp = 0x08B81B0Cu, kRatio = 0x08B820E0u, kBalloc = 0x08B82260u, kBfree = 0x08B82318u;
constexpr u32 kD2b = 0x08B81F40u, kUlp = 0x08B81D1Cu, kMemcpy = 0x08B79A88u;
constexpr u32 kTens = 0x08C97640u, kBigTens = 0x08C97618u, kTinyTens = 0x08C975F0u;
constexpr u32 kTwo32 = 0x08CB6950u, kOne = 0x08CB6960u, kHalf = 0x08CB6968u;

} // namespace
} // namespace new_batch_main_1083
} // namespace gt::game

#define NEWM1083(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1083::name, gt::ReturnKind::kind)
