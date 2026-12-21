// Pilots of the synthetic gate's small features (spec 2026-12-21-synth-small-gate-features-design.md): functions the gate could
// not compare before. Structured C written from `tools.disasm`, every line checked against the asm.
//  - 0x08AD2204, 0x08C53ED0: the original hangs on some generated cases (a cyclic list, a node kind >= 4): the per-case timeout.
//  - 0x08C64D48: a frame whose size is known only at run time (GuestVarFrame: an alloca of the original, `subu $sp, $sp, $v0`).
// The B2 pilot 0x0883976C could not compare (see FINDINGS); its draft is not kept, unverified code stays out of src/.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace synth_small_features {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// A call that also answers v1 (a 64-bit result).
GuestResult call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the original keeps its state in and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    float saved_f20;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]), saved_f20(c.fpr[20]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
        ctx.fpr[20] = saved_f20;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;
};

// 0x08AD2204 (a0 = the owner): walks a list of 124-byte nodes that starts at owner + 0x2A4 (the head index is the signed
// halfword at +6, every node's next index the signed halfword at +0xE; a negative index ends the list). Per node: a counter
// byte at +0x5B (set to 1 first when the float at +0x4C is not 0.0) counts down and the walk goes on; at zero the node's
// link object at +0x1C gets bytes +0x1E, +0x1F cleared and 0x08C3DD14(list, node) answers the node to continue from (0 ends).
// v0 = the last index loaded (or the head index shifted by 7 for a negative head, the node base when the head node is 0,
// 0 when the helper answered 0).
void func_08AD2204(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const u32 list = ctx.gpr[4] + 0x2A4u;
    const s32 head = signed_half_at(rt, list + 6u);
    if (head < 0) {
        ctx.gpr[2] = static_cast<u32>(head) << 7;
        return;
    }
    const u32 head_base = list + static_cast<u32>(head) * 124u;
    ctx.gpr[2] = head_base;
    u32 node = head_base + 0xCu;
    if (node == 0u) return;
    ctx.fpr[20] = 0.0f;
    for (;;) {
        if (float_at(rt, node + 0x4Cu) != 0.0f) put_byte(rt, node + 0x5Bu, 1u);  // the original's c.eq.s: NaN counts as different
        const u32 count = byte_at(rt, node + 0x5Bu);
        u32 current = node;  // the node whose next index is read
        if (count != 0u) {
            put_byte(rt, node + 0x5Bu, count - 1u);
        } else {
            const u32 link = word(rt, node + 0x1Cu);
            if (link != 0u) {
                put_byte(rt, link + 0x1Eu, 0u);
                put_byte(rt, link + 0x1Fu, 0u);
            }
            current = call(rt, ctx, 0x08C3DD14u, {list, node});
            if (current == 0u) return;  // v0 = 0
        }
        const s32 next = signed_half_at(rt, current + 0xEu);
        ctx.gpr[2] = static_cast<u32>(next);
        if (next < 0) return;
        node = list + static_cast<u32>(next) * 124u + 0xCu;
        if (node == 0u) return;
    }
}

// 0x08C53ED0 (a0 = a tree node, a1 = a byte index): the signed byte at that index. A node whose +0x10 pointer is set answers
// the byte at pointer + index. Otherwise its kind byte at +0xC picks: 0 reads the byte at [+0x18] + index; 1 has two children
// ([+0x18] holds the first, whose length is its word +0 and [+0x1C] the second): the walk continues in the first child while
// the index is below that length, else in the second with the index reduced; 2 and 3 ask the object at +0x18 through its
// virtual slot 2 (+8) to write the byte into the frame; a kind of 4 or more loops in the original for ever.
// v0 = the signed byte.
void func_08C53ED0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 node = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    const u32 direct = word(rt, node + 0x10u);
    if (direct != 0u) {
        ctx.gpr[2] = static_cast<u32>(signed_byte_at(rt, direct + index));
        return;
    }
    for (;;) {
        const u32 kind = byte_at(rt, node + 0xCu);
        if (kind == 1u) {
            const u32 first = word(rt, node + 0x18u);
            const u32 length = word(rt, first);
            if (index < length) {
                node = first;
            } else {
                node = word(rt, node + 0x1Cu);
                index -= length;
            }
        } else if (kind == 0u) {
            ctx.gpr[2] = static_cast<u32>(signed_byte_at(rt, word(rt, node + 0x18u) + index));
            return;
        } else if (kind < 4u) {
            const u32 object = word(rt, node + 0x18u);
            call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object, index, 1u, frame.at(0u)});
            ctx.gpr[2] = static_cast<u32>(signed_byte_at(rt, frame.at(0u)));
            return;
        } else {  // kind >= 4: the original branches back to its own test with nothing changed and never leaves
            for (volatile u32 spin = 0u;; spin = spin + 1u) {}  // volatile: an empty loop without side effects may be dropped (forward progress)
        }
    }
}

// 0x08C64D48 (a0 = the owner, a1 / a2 = pointers to two word pairs, a3 = a flag byte, t0 = the context object, t1 = a
// scratch pointer the helper fills, t2 = the destination the copy goes to): runs the helper 0x08C637BC (flag set) or
// 0x08C61C54 (flag clear) on the pairs, keeping its two-word answer in the frame, then reads the length stored before the
// answer's text (word at [frame+4] - 0xC) and copies that many bytes through a block it allocates on the stack
// (`alloca`: (length + 0x1E) rounded down to 16, kept in s7 as the block): through the virtual slot 0x1C of the context's
// object (0x08B64C80 answers it) in mode 2 and 3.., straight 0x08B79A88 in mode 1, and for mode 0 after the object filled
// the 256-byte identity table in the frame and compared it (0x08B36170) with the object's own. 0x08C74DD8 then copies
// the block to t2. The text header is released (0x08B60804 / 0x08C74884) unless it is the shared empty one (0x08D77498).
// v0:v1 = the helper's answer, read back from the frame.
void func_08C64D48(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyText = 0x08D77498u;
    GuestVarFrame frame(ctx, 0x190u);
    SavedRegs saved(ctx);
    ctx.gpr[30] = frame.base();  // the original keeps fp = sp after its fixed frame
    const u32 self = ctx.gpr[4];
    const u32 pair_a = ctx.gpr[5];
    const u32 pair_b = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    const u32 owner = ctx.gpr[8];
    const u32 scratch = ctx.gpr[9];
    const u32 a_high = word(rt, pair_a + 4u);
    const u32 a_low = word(rt, pair_a);
    const u32 b_low = word(rt, pair_b);
    const u32 b_high = word(rt, pair_b + 4u);
    put(rt, frame.at(0x144u), ctx.gpr[10]);
    put(rt, frame.at(0x1Cu), a_high);
    put(rt, frame.at(0x18u), a_low);
    put(rt, frame.at(0x14u), b_high);
    put(rt, frame.at(0x10u), b_low);
    const u32 object = call(rt, ctx, 0x08B64C80u, {owner + 0x6Cu});  // s3
    put(rt, frame.at(4u), kEmptyText + 0xCu);
    const GuestResult answer = call_pair(rt, ctx, flag != 0u ? 0x08C637BCu : 0x08C61C54u,
                                         {self, frame.at(0x18u), frame.at(0x10u), owner, scratch, frame.at(4u)});
    u32 text = word(rt, frame.at(4u));  // s2: the helper may have replaced it
    put(rt, frame.at(0x20u), answer.v0);
    put(rt, frame.at(0x24u), answer.v1);
    put(rt, frame.at(0x130u), answer.v0);
    put(rt, frame.at(0x134u), answer.v1);
    const u32 length = word(rt, text - 0xCu);  // s1
    u32 low_word = word(rt, frame.at(0x20u));
    if (length != 0u) {
        const s32 mode = signed_byte_at(rt, object + 0x1Cu);
        const u32 block = frame.alloca_bytes(length, 0x1Eu, 4u);  // s7 = sp
        put(rt, frame.at(0x140u), text + length);
        if (mode == 1) {
            call(rt, ctx, 0x08B79A88u, {block, text, word(rt, frame.at(0x140u)) - text});
        } else {
            bool second = false;
            if (mode == 0) {
                for (u32 i = 0u; i < 0x100u; ++i) put_byte(rt, frame.at(0x28u) + i, i);  // the identity table
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0x28u), frame.at(0x128u), object + 0x1Du});
                put_byte(rt, object + 0x1Cu, 1u);
                second = call(rt, ctx, 0x08B36170u, {frame.at(0x28u), object + 0x1Du, 0x100u}) != 0u;
            }
            if (second) put_byte(rt, object + 0x1Cu, 2u);
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, text, word(rt, frame.at(0x140u)), block});
        }
        call(rt, ctx, 0x08C74DD8u, {word(rt, frame.at(0x144u)), block, length});
        text = word(rt, frame.at(4u));
        low_word = word(rt, frame.at(0x20u));
    }
    const u32 high_word = word(rt, frame.at(0x24u));
    const u32 header = text - 0xCu;  // s0
    put(rt, frame.at(8u), low_word);
    put(rt, frame.at(0xCu), high_word);
    if (kEmptyText != header) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08C74884u, {header, frame.base()});
    }
    ctx.gpr[2] = word(rt, frame.at(8u));
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

} // namespace
} // namespace synth_small_features
} // namespace gt::game

GT_DECOMP(0x08AD2204u, gt::game::synth_small_features::func_08AD2204, gt::ReturnKind::Word);
GT_DECOMP(0x08C53ED0u, gt::game::synth_small_features::func_08C53ED0, gt::ReturnKind::Word);
GT_DECOMP(0x08C64D48u, gt::game::synth_small_features::func_08C64D48, gt::ReturnKind::DoubleWord);
