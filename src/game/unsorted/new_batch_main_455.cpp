// Main-session batch 455: functions earlier drafters skipped twice. Structured C written by hand from
// `tools.disasm`; draft only, not through the differential gate yet. No names: none has evidence.
//
// Not drafted here (seen, left alone): 0x08C67404, the vararg formatter — it alloca's (length * 2 + 0x20) bytes, keeps the
// output in `sp - written` and has seven exits whose register state I could not pin down from the listing alone.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_455 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// `lw v0, slot(vtable); jalr v0`: the virtual at `slot` of the object's vtable.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                 std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// 0x08C51058 (a0 = tree header, a1 = key): walks the tree comparing the key and answers the node the new entry
// hangs from — the header's own link (a0 + 4) or the last node the walk went left from. A node holds left at +8,
// right at +0xC, a mode byte at +0x10 and its key at +0x14 (data word) / +0x18 (size); the key argument holds its
// mode byte at +0, data at +4 and size at +8. The mode byte orders first (0 before 1), then the signed size, then
// the unsigned bytes of `size` — a key equal to a node still descends left. Leaf: no calls, no writes.

// The two same-shaped cases of 0x08882030: flag the owner and store both floats of `from` scaled by one degree in
// radians at +0x1018 / +0x1020, with a zero word between them.
void angle_pair(Runtime &rt, u32 owner, u32 base, u32 from) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);  // one degree in radians
    put(rt, owner + 0x16E0u, word(rt, owner + 0x16E0u) | 8u);
    put_float(rt, base + 0x1018u, psp_mul(float_at(rt, from + 0u), scale));
    put(rt, base + 0x101Cu, 0u);
    put_float(rt, base + 0x1020u, psp_mul(float_at(rt, from + 4u), scale));
}

// The halfword collector of 0x08882030: walks the 18 words from the frame's start (the 7 table words, then the saved
// registers and the caller's frame), and for each non-null, non-empty one asks the object's virtual `slot` for a
// halfword, storing it at `destination + 2` and advancing 2 bytes.
void collect_halfwords(Runtime &rt, AllegrexContext &ctx, u32 object, const GuestFrame &frame, u32 destination,
                       u32 slot) {
    u32 source = frame.at(0u);
    const u32 end = frame.at(0x48u);
    for (;;) {
        const u32 text = word(rt, source);
        if (text == 0u) break;
        if (rt.memory().load8(text) == 0u) break;
        const u32 value = call_virtual(rt, ctx, object, slot, {object, text});
        rt.memory().store16(destination + 2u, static_cast<std::uint16_t>(value));
        source += 4u;
        destination += 2u;
        if (source == end) break;
    }
}

// 0x08882030 (a0 owner, a1 other, a2 an argument): builds one record of eight halfwords per element of a table and
// applies a per-index action. a2 == 0 returns at once, leaving v0 as it came in; 0x0886F8D4 is a `return 0` stub, so
// the walk past it cannot run today, but the original code is kept whole. The 7 table words at 0x08C8994C go to the
// frame's outgoing-argument area (sp + 0), and the loop above walks 18 words from sp, so it also reads the saved
// registers at sp + 0x20..0x3C and the caller's own frame at sp + 0x40 — modelled here word for word.
void func_08882030(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 saved_registers[8] = {ctx.gpr[16], ctx.gpr[17], ctx.gpr[18], ctx.gpr[19],
                                    ctx.gpr[20], ctx.gpr[21], ctx.gpr[22], ctx.gpr[31]};
    for (u32 index = 0; index < 8u; ++index) put(rt, frame.at(0x20u + 4u * index), saved_registers[index]);
    if (argument == 0u) return;
    const u32 object = call(rt, ctx, 0x0886F8D4u, {argument});
    if (object == 0u) return;
    const u32 table = 0x08C8994Cu;
    for (u32 index = 0; index < 7u; ++index) put(rt, frame.at(4u * index), word(rt, table + 4u * index));
    // The calls below see the table words in a1..t2, as the original leaves them.
    ctx.gpr[5] = word(rt, table);
    ctx.gpr[6] = word(rt, table + 4u);
    ctx.gpr[7] = word(rt, table + 8u);
    ctx.gpr[8] = word(rt, table + 12u);
    ctx.gpr[9] = word(rt, table + 16u);
    ctx.gpr[10] = word(rt, table + 24u);
    const u32 first_index = call(rt, ctx, 0x0886F8DCu, {argument});
    const u32 first_slot = owner + first_index * 38u + 0x1710u + 0x0Cu;
    if (rt.memory().load8(first_slot) == 0u) {
        const u32 second_index = call(rt, ctx, 0x0886F8DCu, {argument});
        const u32 second_slot = owner + second_index * 38u + 0x1710u + 0x0Cu;
        if (rt.memory().load8(second_slot) == 0u) {
            rt.memory().store8(second_slot, 1u);  // taken
            if (static_cast<s32>(call_virtual(rt, ctx, object, 0x40u)) > 0) {
                collect_halfwords(rt, ctx, object, frame, second_slot, 0x54u);
            } else if (static_cast<s32>(call_virtual(rt, ctx, object, 0x44u)) > 0) {
                collect_halfwords(rt, ctx, object, frame, second_slot, 0x60u);
            }
        }
    }
    // One entry per table word: a negative first field skips it, and so does an index past the jump table's six.
    u32 base = owner;
    for (u32 index = 0u; index != 7u; ++index) {
        const s32 field = static_cast<std::int16_t>(rt.memory().load16(first_slot + 2u + 2u * index));
        if (field >= 0) {
            const u32 value_94 = call_virtual(rt, ctx, object, 0x94u);
            const u32 value_c4 = call_virtual(rt, ctx, object, 0xC4u, {object, 0u, static_cast<u32>(field)});
            if (index < 6u) {
                switch (index) {
                case 0: call(rt, ctx, 0x08B4E9D4u, {other, value_94}); break;
                case 1: put_float(rt, owner + 0x16E4u, float_at(rt, other + 0x30u)); break;
                case 2:
                    put_float(rt, owner + 0x16E4u, float_at(rt, value_c4 + 4u));
                    angle_pair(rt, owner, base, value_c4);
                    break;
                default:
                    angle_pair(rt, owner, base, value_c4);
                    break;
                }
            }
        }
        base += 0x24u;
    }
    ctx.gpr[2] = 7u;
}

// 0x08B30660 (a0 object, a1 implicit, a2..t2 arguments, t3 a lock flag, and two stack words at the caller's sp: a
// byte flag and a pointer): writes one record through the object's handle at +0xC — header, length, data — and, on
// success, keeps the record's two words in the first free slot of the 16-entry table at +0x95B8. Returns 1 when
// written, 0 otherwise. `a1` reaches the two helpers as the original leaves it (0, or -1 when a2's low bit is set).

// One comparison of 0x08C28AC0, inlined twice in the original: two refcounted temporaries (the value's first word
// and the node's key at `node_key`), the tree's comparator answer from its virtual +0xCC with the temporaries as
// arguments, then the answer object's own virtual +0x30, which gives the byte the walk branches on. Every temporary
// is destroyed afterwards: +0x10, +0xC, then the one the comparator filled at +0.
// (The original reloads that output with `lw $s0, 0($sp)`, which tools.sp_loads lists as a callee-saved reload from an
// offset it was never saved to: it is the temporary's word, read back here with `word(rt, temp_0)`.)
u32 compare_step(Runtime &rt, AllegrexContext &ctx, u32 tree, u32 value, u32 node_key, const GuestFrame &frame) {
    const u32 temp_0 = frame.at(0u);
    const u32 temp_c = frame.at(0xCu);
    const u32 temp_10 = frame.at(0x10u);
    const u32 header = word(rt, tree);
    call(rt, ctx, 0x08A76AA0u, {temp_0});
    call(rt, ctx, 0x08A76AA0u, {temp_c});
    call(rt, ctx, 0x08A76AA0u, {temp_10});
    if (temp_c != value) call(rt, ctx, 0x08A5BAD8u, {temp_c, word(rt, value)});
    if (temp_10 != node_key) call(rt, ctx, 0x08A5BAD8u, {temp_10, word(rt, node_key)});
    const u32 comparator = word(rt, header + 0x2Cu);
    if (comparator == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});  // the original's "throw": a no-op stub
    call_indirect(rt, ctx, word(rt, word(rt, comparator) + 0xCCu), {comparator, temp_0, 2u, temp_c});
    const u32 answer = word(rt, temp_0);
    if (answer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    const u32 flag = call_indirect(rt, ctx, word(rt, word(rt, answer) + 0x30u), {answer}) & 0xFFu;
    call(rt, ctx, 0x08A5B9ECu, {temp_10});
    call(rt, ctx, 0x08A5B9ECu, {temp_c});
    call(rt, ctx, 0x08A5B9ECu, {temp_0});
    return flag;
}

// 0x08C28AC0 (a0 = tree, a1 = the key/value pointer): inserts `value` into the tree the header at a0 describes.
// The walk compares at each node (see compare_step) and goes right (+0xC) on a zero answer, left (+8) otherwise;
// when the child is missing the node is resolved again (0x08B5F174) and inserted through 0x08C28918, unless the
// header's own end link (a0 + 0xC) matches, in which case that is the parent. Returns {node, inserted} in v0/v1;
// v1 is the word at sp + 8, whose upper three bytes are what the frame held there.

} // namespace
} // namespace new_batch_main_455
} // namespace gt::game

#define NEW455(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_455::name, gt::ReturnKind::kind)
NEW455(0x08882030u, func_08882030, Word);
