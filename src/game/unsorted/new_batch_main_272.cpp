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

// 0x088CC114 (self, position): 34 steps of a three-vec3 ring buffer (36 entries of 0x24 bytes at self+0x640, its head
// word(self+0xB50) advancing by the step) turned into four 16-byte records each ({colour, x, y, z} at the buffer that
// 0x08B550E0(0x880) hands out), the colour from 0x088CB53C and the geometry from 0x088CC058. v0 = 0 when the flag byte
// self+0x28 is clear, -1 when the s32 self+0x2C is negative or self+0x30 is -1, else the last draw call's v0.
void func_088CC114(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x210u);
    const u32 self = ctx.gpr[4];
    // 0x08AF26F0(a1) answers the start point; its three floats go into the first vec4 (w = 1).
    const u32 place = call_result(rt, ctx, 0x08AF26F0u, {ctx.gpr[5]}).v0;
    put_float(rt, frame.at(0x40u), float_at(rt, place));
    put_float(rt, frame.at(0x44u), float_at(rt, place + 4u));
    put_float(rt, frame.at(0x48u), float_at(rt, place + 8u));
    put_float(rt, frame.at(0x4Cu), 1.0f);
    if (rt.memory().load8(self + 0x28u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (static_cast<s32>(word(rt, self + 0x2Cu)) < 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (word(rt, self + 0x30u) == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    // The graphics library's state, as the original sets it up.
    call_result(rt, ctx, 0x08AFBEF4u, {ctx.gpr[5]});
    call(rt, ctx, 0x08B5711Cu, {0x481u});
    call(rt, ctx, 0x08B54FB8u, {0x64u});
    call(rt, ctx, 0x08B54FB8u, {0x78u});
    call(rt, ctx, 0x08B54FB8u, {0x6Cu});
    call(rt, ctx, 0x08B58874u, {0x70u});
    call(rt, ctx, 0x08B587A8u, {5u});
    call(rt, ctx, 0x08B58A74u, {0u});
    call(rt, ctx, 0x08B58AD0u, {1u, 1u, 1u, 1u});
    call(rt, ctx, 0x08B54FB8u, {0x6Du});
    call(rt, ctx, 0x08B58874u, {0x8002u});
    call(rt, ctx, 0x08B58874u, {0x6Fu});
    call_result(rt, ctx, 0x08B5877Cu, {6u}, {0.0f});
    call(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, 0x303u});
    call_result(rt, ctx, 0x08B57104u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
    const u32 head = self + 0xB50u;
    call_result(rt, ctx, 0x08B570FCu, {}, {0.0f, 0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08B54FB8u, {2u});
    const u32 buffer = call(rt, ctx, 0x08B550E0u, {0x880u});
    call(rt, ctx, 0x08B56A00u, {0u});
    const float colour_end = std::bit_cast<float>(0x3E000000u);   // 0.125, f24
    const float colour_mid = std::bit_cast<float>(0x3EBC0000u);   // 0.3671875, f25
    const float colour_high = std::bit_cast<float>(0x3F7F0000u);  // 0.99609375, f26
    const auto copy_vec3 = [&](u32 destination, u32 source) {
        put(rt, destination, word(rt, source));
        put(rt, destination + 4u, word(rt, source + 4u));
        put(rt, destination + 8u, word(rt, source + 8u));
    };
    // The stroke: each step lerps the two entries' colours by their high floats and appends four records.
    u32 written = 0u;  // s6
    for (u32 step = 0u; step < 0x22u; ++step) {
        const u32 base = word(rt, head) + step;
        const u32 index = static_cast<s32>(base) < 0x24 ? base : base - 0x24u;
        const u32 after = index + 1u;
        const u32 next = static_cast<s32>(after) < 0x24 ? after : after - 0x24u;
        const u32 current = self + 0x640u + index * 36u;
        const u32 following = self + 0x640u + next * 36u;
        copy_vec3(frame.at(0x148u), current);
        copy_vec3(frame.at(0x148u) + 0xCu, current + 0xCu);
        const float current_mid = float_at(rt, current + 0x1Cu);  // f21
        put_float(rt, frame.at(0x160u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0x164u), current_mid);
        put_float(rt, frame.at(0x168u), float_at(rt, current + 0x20u));
        copy_vec3(frame.at(0x124u), following);
        copy_vec3(frame.at(0x124u) + 0xCu, following + 0xCu);
        const float following_mid = float_at(rt, following + 0x1Cu);  // f22
        put_float(rt, frame.at(0x13Cu), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0x140u), following_mid);
        put_float(rt, frame.at(0x144u), float_at(rt, following + 0x20u));
        copy_vec3(frame.at(0x100u), current);
        copy_vec3(frame.at(0x100u) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0x118u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0x11Cu), current_mid);
        put_float(rt, frame.at(0x120u), float_at(rt, current + 0x20u));
        const float current_high = float_at(rt, current + 0x20u);  // f20
        // The first colour: (0.125, 0.3671875, 0.99609375) scaled by the entry's high float, added to (1, 0, 0) scaled
        // by one minus its middle float.
        put_float(rt, frame.at(0x30u), 1.0f);
        put_float(rt, frame.at(0x34u), 0.0f);
        put_float(rt, frame.at(0x38u), 0.0f);
        put_float(rt, frame.at(0x3Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {1.0f - current_mid});
        put_float(rt, frame.at(0x20u), colour_end);
        put_float(rt, frame.at(0x24u), colour_mid);
        put_float(rt, frame.at(0x28u), colour_high);
        put_float(rt, frame.at(0x2Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {current_mid});
        for (u32 part = 0u; part < 4u; ++part) {
            put(rt, frame.at(0x50u) + part * 4u, word(rt, frame.at(0x30u) + part * 4u));
        }
        call(rt, ctx, 0x08B4A890u, {frame.at(0x50u), frame.at(0x50u), frame.at(0x20u)});
        // The second colour, from the following entry.
        put_float(rt, frame.at(0x10u), 1.0f);
        put_float(rt, frame.at(0x14u), 0.0f);
        put_float(rt, frame.at(0x18u), 0.0f);
        put_float(rt, frame.at(0x1Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {1.0f - following_mid});
        put_float(rt, frame.at(0x00u), colour_end);
        put_float(rt, frame.at(0x04u), colour_mid);
        put_float(rt, frame.at(0x08u), colour_high);
        put_float(rt, frame.at(0x0Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {following_mid});
        for (u32 part = 0u; part < 4u; ++part) {
            put(rt, frame.at(0x60u) + part * 4u, word(rt, frame.at(0x10u) + part * 4u));
        }
        call(rt, ctx, 0x08B4A890u, {frame.at(0x60u), frame.at(0x60u), frame.at(0x00u)});
        // Both colours, with the alpha words the second call reads set first (0x6C before the first call, 0x5C in its
        // delay slot).
        put_float(rt, frame.at(0x6Cu), current_high);
        put_float(rt, frame.at(0x5Cu), current_high);
        const u32 first_colour = call(rt, ctx, 0x088CB53Cu, {frame.at(0x50u)});  // s7
        const u32 second_colour = call(rt, ctx, 0x088CB53Cu, {frame.at(0x60u)});  // s5
        // Three spare cycles before the four picks (the original's own wait loop).
        for (u32 wait = 0u; wait < 3u; ++wait) {
        }
        // The four picks: the current entry's two vec3s and the following entry's two, each widened to a vec4.
        copy_vec3(frame.at(0xDCu), current);
        copy_vec3(frame.at(0xDCu) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0xF4u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0xF8u), current_mid);
        put_float(rt, frame.at(0xFCu), current_high);
        call(rt, ctx, 0x088CB910u, {self, frame.at(0xDCu), frame.at(0x16Cu)});
        copy_vec3(frame.at(0xB8u), current);
        copy_vec3(frame.at(0xB8u) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0xD0u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0xD4u), current_mid);
        put_float(rt, frame.at(0xD8u), current_high);
        call(rt, ctx, 0x088CB910u, {self, frame.at(0xC4u), frame.at(0x17Cu)});
        copy_vec3(frame.at(0x94u), following);
        copy_vec3(frame.at(0x94u) + 0xCu, following + 0xCu);
        put_float(rt, frame.at(0xACu), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0xB0u), following_mid);
        put_float(rt, frame.at(0xB4u), float_at(rt, following + 0x20u));
        call(rt, ctx, 0x088CB910u, {self, frame.at(0x94u), frame.at(0x18Cu)});
        copy_vec3(frame.at(0x70u), following);
        copy_vec3(frame.at(0x70u) + 0xCu, following + 0xCu);
        put_float(rt, frame.at(0x88u), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0x8Cu), following_mid);
        put_float(rt, frame.at(0x90u), float_at(rt, following + 0x20u));
        call(rt, ctx, 0x088CB910u, {self, frame.at(0x7Cu), frame.at(0x19Cu)});
        // 0x088CC058 extends each pick along the stroke and 0x08B5A7F0 normalises it; the first two records take the
        // current colour, the last two the following one.
        u32 quad = frame.at(0x16Cu);
        for (u32 part = 0u; part < 4u; ++part, quad += 0x10u) {
            call(rt, ctx, 0x088CC058u, {self, frame.at(0x40u), quad});
            call(rt, ctx, 0x08B5A7F0u, {quad, quad});
            const u32 record = buffer + written * 16u;
            put(rt, record, part < 2u ? first_colour : second_colour);
            put_float(rt, record + 4u, float_at(rt, quad));
            put_float(rt, record + 8u, float_at(rt, quad + 4u));
            put_float(rt, record + 0xCu, float_at(rt, quad + 8u));
            ++written;
        }
    }
    // The draw of the collected records, then the state back.
    call(rt, ctx, 0x08B569A0u, {});
    call(rt, ctx, 0x08B56510u, {});
    call(rt, ctx, 0x08B555F8u, {buffer});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call(rt, ctx, 0x08B55588u, {4u, written});
    call(rt, ctx, 0x08B56940u, {});
    call(rt, ctx, 0x08B54FB8u, {0x8002u});
    call(rt, ctx, 0x08B58A74u, {1u});
    ctx.gpr[2] = call(rt, ctx, 0x08B58874u, {0x6Du});
}

} // namespace
} // namespace new_batch_main_272
} // namespace gt::game

#define MAIN272(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_272::name, gt::ReturnKind::kind)
MAIN272(0x088CC114u, func_088CC114, Word);
