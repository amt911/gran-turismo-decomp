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

void func_08AE8FAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 owner = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    const u32 head = word(rt, owner + 0x1Cu);
    const u32 table = word(rt, owner + 0x10u) + 0x70u;
    const u32 mask_a = word(rt, owner + 0x98u);
    u32 node = static_cast<std::int32_t>(word(rt, head + 8u)) < 0 ? 0u : head;
    rt.memory().store32(frame.at(0x20u), word(rt, owner + 0x9Cu));
    if (node == 0u) return;
    const float time_unit = float_at(rt, kTimeScale);
    for (;;) {
        const u32 next_raw = word(rt, node + 4u);
        const u32 next = static_cast<std::int32_t>(word(rt, next_raw + 8u)) < 0 ? 0u : next_raw;
        const u32 record = node + 0x5Cu;
        const u32 flags = call_guest(rt, ctx, kNodeState, {node}, {}).v0;
        if ((flags & 0x11u) != 1u) {
            call_guest(rt, ctx, kNodeRelease, {node}, {});
        } else {
            rt.memory().store32(owner + 0xCu, word(rt, owner + 0xCu) | (flags & 0x160u));
            float time = scale;
            if ((half_at(rt, record + 2u) & 0x400u) != 0u) {
                const float steps = static_cast<float>(signed_half(rt, record + 0x14u));
                time = scale * (steps * time_unit);
            }
            const u32 extra = node + 0xA8u;
            call_guest(rt, ctx, kAdvance, {node + 0x14u}, {time});
            call_guest(rt, ctx, kAdvanceRecord, {record, extra}, {time});
            const std::int32_t slot = signed_byte(rt, node + 0xBu);
            const u32 bit = static_cast<u32>(slot) & 31u;
            const bool in_a = ((mask_a >> bit) & 1u) != 0u;
            bool build = true;
            if (half_at(rt, table) == 0u && half_at(rt, record) == 0u && !in_a &&
                ((word(rt, frame.at(0x20u)) >> bit) & 1u) == 0u) {
                build = call_guest(rt, ctx, kRecordBlank, {record}, {}).v0 != 0u;
            }
            if (build) {
                rt.memory().store32(frame.at(0u), 0u);
                call_guest(rt, ctx, kRecordInit, {frame.at(0u), table}, {});
                call_guest(rt, ctx, kRecordSet, {frame.at(0u), record}, {});
                call_guest(rt, ctx, kRecordMerge, {frame.at(0u), record, extra}, {});
                const u32 changed = half_at(rt, frame.at(0u));
                if ((changed & 0x10FCu) != 0u || in_a) call_guest(rt, ctx, kApplyA, {node, frame.at(0u)}, {});
                if ((changed & 0xB00u) != 0u || ((word(rt, frame.at(0x20u)) >> bit) & 1u) != 0u)
                    call_guest(rt, ctx, kApplyB, {node, frame.at(0u)}, {});
                rt.memory().store32(record, word(rt, record) & 0xFFFF0000u);  // sh zero, 0x5C(node)
            }
        }
        node = next;
        if (node == 0u) break;
    }
}

} // namespace
} // namespace big_08AE8FAC
} // namespace gt::game

GT_DECOMP(0x08AE8FACu, gt::game::big_08AE8FAC::func_08AE8FAC, gt::ReturnKind::Void);
