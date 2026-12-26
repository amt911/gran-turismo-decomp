// 0x08C52070 (a0 = this list's sentinel node, a1 = the other list's sentinel): std::list copy assignment for a list of
// 0x1C-byte nodes {next +0, prev +4, flag byte +8, words +0xC / +0x10, a byte buffer pointer +0x14 and its length +0x18}.
// While both lists still have nodes each source value is copied over the matching destination one: the byte at +8, the
// words at +0xC / +0x10, and the buffer (the old one is released with 0x08B61FC0, 0x08B6461C allocates a new one when the
// length is positive and the bytes are copied; the copy is skipped when destination and source are the same node, as the
// original's `beq s1, s4`). When the source ends first the remaining destination nodes are erased one at a time with
// 0x08C5201C(this, node) (which answers the next node); when the destination ends first every remaining source value goes
// into a fresh 0x1C-byte node from 0x08B35DA0 that 0x08B5C078(node, this) links in at the end. v0 = this.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C52070 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Copies `length` bytes of the source node's buffer into the destination's freshly allocated one.
void copy_buffer(Runtime &rt, u32 buffer_slot, u32 length_slot, u32 source_buffer_slot) {
    for (s32 i = 0; i < static_cast<s32>(word(rt, length_slot)); ++i) {
        const u32 at = static_cast<u32>(i);
        put_byte(rt, word(rt, buffer_slot) + at, byte_at(rt, word(rt, source_buffer_slot) + at));
    }
}

} // namespace

} // namespace big_08C52070
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_08C52070::name, gt::ReturnKind::kind)
