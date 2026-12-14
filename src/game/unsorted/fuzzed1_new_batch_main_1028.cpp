// New batch main-1028 (main session): functions no src/ file defines or registers, written by hand from
// `tools/disasm` as structured C. A draft batch, not verified by the differential gate yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1028_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its answer (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The compiler's virtual call: the callee is the word at `offset` of the table at *object; v0 = its answer.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments);
}
float f32(Runtime &rt, u32 address) { return float_at(rt, address); }
// The FPU's square root: a negative argument answers the PSP's default NaN (0x7FC00000), not the host's.
float psp_sqrt(float value) {
    return value < 0.0f ? std::bit_cast<float>(0x7FC00000u) : std::sqrt(value);
}
void set_f32(Runtime &rt, u32 address, float value) { put_float(rt, address, value); }

// The inlined intrusive-pointer release (ll/sc loops on the use count at +4 and the weak count at +8): the two virtual
// slots at +8 and +0xC run when a count reaches zero. v0 mirrors the asm: the `addiu v0, zero, 1` of the dec loops, then
// the dispose call's answer where it runs.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    const u32 uses = word(rt, block + 4u);
    put(rt, block + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    vcall(rt, ctx, block, 8u, {block});
    const u32 weaks = word(rt, block + 8u);
    put(rt, block + 8u, weaks - 1u);
    ctx.gpr[2] = 1u;
    if (weaks != 1u) return;
    vcall(rt, ctx, block, 0xCu, {block});
}

// The inlined intrusive-pointer assignment at `slot`: the new value's count rises, the old one's is dropped (and disposed
// at zero), then the slot takes the new value. A slot that already holds the value is left alone.
void assign_counted(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    const u32 previous = word(rt, slot);
    if (previous == value) return;
    if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
    ctx.gpr[2] = 1u;
    if (previous != 0u) release_counted(rt, ctx, previous);
    put(rt, slot, value);
}

// The inlined copy-on-write string release: the buffer's header sits 0xC bytes below its data pointer, the shared empty
// representation is never touched, else the count at data - 4 goes through 0x08B60804 and a non-positive answer frees the
// buffer (a1 is scratch space).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty, u32 free_function, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == empty) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, free_function, {header, scratch});
}

// ---- 0x088B0C18 ----
// (a0 = the state object): drives the object's list cursor. In state 0 or 0xDF it asks the list object at +0x38 (vtable +8
// / +0xC / +0x10 / +0x30) for the current entries, keeps the entry at +0x48 and the counted pointer at +0x50 / +0x54 and
// walks the entries until the string at +0x58 holds a name or the cursor ends; the state at +0x60 == 2 advances the cursor
// (+0x64). The handle built at sp+0x10 is released on the way out. v0 = 0xDF on the state that leaves early, else the last
// release's.

// ---- 0x08961928 ----
// The counted-pointer constructor the hot batches call (a0 = a four-word source, a1 / a2 / a3 / t1 stored into the new
// object, t0 = a holder whose word is the control block, t2 = a {control block, counted body} pair). A 0x6C-byte object is
// allocated (0x08B62344) and set up (0x08AC0640), the block and body from t2 are taken (their counts raised), the source's
// four words are copied (the counted ones at +4 / +0xC raised), 0x08B93CD8 builds the 0x50 field from a1, then the block's
// count is raised three times, a 0x14-byte holder {vtable 0x08CC6910, 1, 1, the object, the block} is allocated and the
// block's count raised once more; the temporary references are dropped in the asm's order. v0 is not a return value (Void).
constexpr u32 kControlCount = 0x2Cu;
constexpr u32 kControlFlag = 0x30u;
constexpr u32 kControlFirst = 0x34u;
constexpr u32 kControlSecond = 0x38u;

void control_lock(Runtime &rt, AllegrexContext &ctx, u32 block) { call(rt, ctx, 0x08B34888u, {block}); }
void control_unlock(Runtime &rt, AllegrexContext &ctx, u32 block) { call(rt, ctx, 0x08B34B24u, {block}); }
void control_ref_up(Runtime &rt, AllegrexContext &ctx, u32 block) {
    control_lock(rt, ctx, block);
    put(rt, block + kControlCount, word(rt, block + kControlCount) + 1u);
    control_unlock(rt, ctx, block);
}
// A counted body's two counters: the strong count at +4 (at zero the virtual slot 8 runs) and the weak count at +8 (at zero
// slot 0xC) — the same shape as release_counted but with `bne` exits, which touch nothing else.
void release_body(Runtime &rt, AllegrexContext &ctx, u32 body) {
    if (body == 0u) return;
    const u32 strong = word(rt, body + 4u);
    put(rt, body + 4u, strong - 1u);
    if (strong != 1u) return;
    vcall(rt, ctx, body, 8u, {body});
    const u32 weak = word(rt, body + 8u);
    put(rt, body + 8u, weak - 1u);
    if (weak != 1u) return;
    vcall(rt, ctx, body, 0xCu, {body});
}
// The control block's teardown once its count is zero: the lock is dropped, the pair at +0x34 / +0x38 is taken (virtual
// slot 0 on the +0x38 object with a1 = the +0x34 one), then the block is destroyed (0x08B28BE0) and freed (0x08B64654).
void destroy_control(Runtime &rt, AllegrexContext &ctx, u32 block) {
    control_unlock(rt, ctx, block);
    const u32 first = word(rt, block + kControlFirst);
    const u32 second = word(rt, block + kControlSecond);
    if (second != 0u) {
        vcall(rt, ctx, second, 0u, {second, first});
        put(rt, block + kControlSecond, 0u);
        put(rt, block + kControlFirst, 0u);
    }
    call(rt, ctx, 0x08B28BE0u, {block});
    call(rt, ctx, 0x08B64654u, {block});
}
// Decrement the count under the lock; at zero take the pair and the flag's handler, unlock, then release the pair's two
// objects through their virtual slots (8 on the first, 0 on the second with a1 = the first).
void release_under_lock(Runtime &rt, AllegrexContext &ctx, u32 block) {
    u32 first = 0u, second = 0u;
    put(rt, block + kControlCount, word(rt, block + kControlCount) - 1u);
    if (word(rt, block + kControlCount) == 0u) {
        const u32 pair = word(rt, block + kControlFirst);
        if (pair != 0u) {
            second = word(rt, block + kControlSecond);
            first = pair;
            put(rt, block + kControlFirst, 0u);
            put(rt, block + kControlSecond, 0u);
        }
        if (rt.memory().load8(block + kControlFlag) != 0u) call(rt, ctx, 0x08B34C1Cu, {block});
    }
    control_unlock(rt, ctx, block);
    if (first != 0u) vcall(rt, ctx, first, 8u, {first});
    if (second != 0u) vcall(rt, ctx, second, 0u, {second, first});
}
// The asm's "lock, test the count, decrement and release or destroy" block.
void release_or_destroy(Runtime &rt, AllegrexContext &ctx, u32 block) {
    control_lock(rt, ctx, block);
    if (word(rt, block + kControlCount) != 0u) release_under_lock(rt, ctx, block);
    else destroy_control(rt, ctx, block);
}

void func_08961928(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 source = ctx.gpr[4];   // s0
    const u32 argument = ctx.gpr[5]; // s4
    const u32 second = ctx.gpr[6];   // s6
    const u32 third = ctx.gpr[7];    // s7
    const u32 holder = ctx.gpr[8];   // fp
    const u32 fourth = ctx.gpr[9];   // s5
    const u32 pair = ctx.gpr[10];    // t2
    const u32 body = word(rt, pair + 4u); // s3
    const u32 block = word(rt, pair);     // s1
    if (body != 0u) put(rt, body + 4u, word(rt, body + 4u) + 1u);

    const u32 self = call(rt, ctx, 0x08B62344u, {0x6Cu}); // s2
    call(rt, ctx, 0x08AC0640u, {self});

    put(rt, self + 0x30u, 0x08BE27C4u);
    put(rt, self, 0x08CC68D0u);
    put(rt, self + 0x38u, block);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x3Cu, body);
    if (body != 0u) put(rt, body + 4u, word(rt, body + 4u) + 1u);

    // The four source words; the two counted pointers have their counts raised.
    const u32 destination = self + 0x40u;
    put(rt, destination, word(rt, source));
    const u32 second_source = word(rt, source + 4u);
    put(rt, destination + 4u, second_source);
    if (second_source != 0u) put(rt, second_source + 4u, word(rt, second_source + 4u) + 1u);
    put(rt, destination + 8u, word(rt, source + 8u));
    const u32 fourth_source = word(rt, source + 0x0Cu);
    put(rt, destination + 0x0Cu, fourth_source);
    if (fourth_source != 0u) put(rt, fourth_source + 4u, word(rt, fourth_source + 4u) + 1u);

    call(rt, ctx, 0x08B93CD8u, {self + 0x50u, argument, frame.at(0u)});
    put(rt, self + 0x54u, second);
    put(rt, self + 0x58u, third);
    put(rt, self + 0x5Cu, fourth);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);

    // The holder's block: three references, then the 0x14-byte counted holder around the new object and a fourth.
    const u32 control = word(rt, holder);
    control_ref_up(rt, ctx, control);
    put(rt, frame.at(4u), self);
    control_ref_up(rt, ctx, control);
    control_ref_up(rt, ctx, control);
    const u32 wrapper = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, wrapper + 4u, 1u);
    put(rt, wrapper + 8u, 1u);
    put(rt, wrapper, 0x08CC6910u);
    put(rt, wrapper + 0x0Cu, self);
    put(rt, wrapper + 0x10u, control);
    control_ref_up(rt, ctx, control);
    put(rt, frame.at(8u), wrapper);

    release_or_destroy(rt, ctx, control);
    if (word(rt, frame.at(8u)) == 0u) vcall(rt, ctx, self, 4u, {self});
    release_or_destroy(rt, ctx, control);
    call(rt, ctx, 0x08BE0828u, {frame.at(8u), self + 0x20u, self});
    call(rt, ctx, 0x08BE27C4u, {word(rt, frame.at(4u))});
    release_counted(rt, ctx, word(rt, frame.at(8u)));
    release_or_destroy(rt, ctx, control);
    release_body(rt, ctx, body);
}

// ---- 0x08A9D2D8 ----
// (a0 = object, a1 = the name string object, a2 = a pointer to another string object): splits the name along its last '/'
// (0x08BFD224) and '.', keeps the directory in the frame string at +0x34 and the extension in +0x3C, and resolves the name
// through 08A9C7B8 / 08A5BAD8 into the object at frame +0x40; when that has entries, 08A9C1C0 consumes them. v0 = 1 when the
// name was already accepted (0x08A9C778) or the entry list was consumed, else 0. Every string temporary is released where
// the asm releases it (empty representation 0x08D74FD0, free through 08B8542C).

// A guest call with float arguments and a float answer; v0 / v1 / f0 end as the callee left them.
float float_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// ---- 0x08AF3870 ----
// (a0 = output object, a1 = the node/camera object, a2 = a vertex count, a3 = the vertex array, t0 = a transform matrix):
// fits the counted vertices into four passes. Each pass builds a view matrix (0x08B509EC) from the floating box the previous
// pass shrank, projects every vertex through it (0x08B4ACE0) keeping the two extreme (x/-z, y/-z) vertices, turns those
// extrema into two projection scales (0x08AF3270) and shrinks the box toward the centre at +0x58. The camera's own two
// vtable calls fill the matrices at 0xB0 / 0xF0; the final pass writes the view at +0x60 and copies the matrix at 0xF0 into
// +0x20. v0 is not a return value (Void).

} // namespace
} // namespace new_batch_main_1028_f1
} // namespace gt::game

#define NEW1028(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1028_f1::name, gt::ReturnKind::kind)

NEW1028(0x08961928u, func_08961928, Void);
