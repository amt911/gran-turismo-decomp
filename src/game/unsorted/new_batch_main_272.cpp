// New batch main 272: three large functions no gate verified before, written as structured C from `tools.disasm`.
//  0x088C0738 — the start-light / countdown state machine of a driving task.
//  0x088CC114 — a trail/ribbon builder: 34 steps of a 36-entry ring buffer of three vec3s, each step turned into four
//               coloured 16-byte records through 0x088CC058.
//  0x0890171C — the segment-vs-triangle test of a collision cell (the 20-byte-record sibling of 0x08903B30).
// No names: none of them has evidence. Before registering: the four audits (frame_audit, literal_check, sp_loads,
// arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_272 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 / t0-t3 written from the list, as the original sets them before its `jal`; every register the
// callee leaves is copied back, so a caller that reads f0 or v1 sees the callee's answer.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_result(rt, ctx, target, arguments).v0;
}

// 0x088C0738 (self, target): the start light of a driving task. state = word(self+0x24) holds the countdown bytes
// (+0x6D the phase, +0x6E the seconds, +0x6F a tick), word(self+8) is the car (its byte +3 selects the mode, four
// wheels' byte at +0x15D + 0x118*i count as raised), self+0x2C is the parameters and self+0x1C the input object whose
// virtual at +0x24 builds the light. `target` points at {x, y} with the "passed" word at +0x18 that gets 1 when the car
// crosses it. The light (-1 none, 1, 2, 6, 8, 9) and a flag go as (handler, flag, self) to 0x088BF978; v0 = -1 when the
// state machine ends without a light.

// 0x0890171C (mesh, out, from, to, cell) -> 1 when the segment from->to crosses a triangle of the collision cell
// word(mesh+0x90) + cell*12 ({count, then a word list at +4}), else 0. Triangles: word(mesh+0x88), 20-byte {vertex
// indices +0/+4/+8, attribute bytes +0xC/+0xD, colors +0xE/+0xF}; vertices: word(mesh+0x80), 16-byte {x, y, z, ...}.
// Same algorithm as 0x08903B30 (hot_batch_122): a triangle counts when the three triple products of the segment with
// its edges seen from `from` are all <= 0 and the plane fraction lies in [0, 1]; the nearest one wins. The record gets
// the point (kept in the triangle's bounding box), the attributes (+0xC & 0x1F, +0xD), the vertices' bytes +0xE (/255)
// and +0xF & 0x7F (/127) interpolated by the three products and clamped to [0, 1], the unit normal +0x1C, the plane
// offset +0x28, the fraction +0x2C, the triangle +0x30 and the cell +0x34.

} // namespace
} // namespace new_batch_main_272
} // namespace gt::game

#define MAIN272(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_272::name, gt::ReturnKind::kind)
