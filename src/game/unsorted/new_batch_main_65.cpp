// Main-session batch 65 (DRAFT, unverified): large functions written as structured C from tools.disasm. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_65 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 rotr(u32 value, unsigned amount) { return (value >> amount) | (value << (32u - amount)); }

// 0x08C49F74 (a0 = first, a1 = last, a2 = destination): copies each 0xF0-byte element of [first, last) to the destination, skipping a null
// destination slot, and steps both by 0xF0. v0 = the destination after the last element. (An element is one run of 0xF0 bytes: the asm
// copies it in pieces — words, unaligned words, halves — that cover 0x00-0xEF once.)

} // namespace
} // namespace new_batch_main_65
} // namespace gt::game

#define NEW65(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_65::name, gt::ReturnKind::kind)
