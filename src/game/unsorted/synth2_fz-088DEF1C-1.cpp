// New batch main-118 (main session draft, unverified): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools.disasm` as structured C; delay slots of every `jal`/`jalr` are read as "before the call".
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_118_s2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The reference-counted string release the original inlines: the rep sits 0xC before the data; unless it is the shared empty rep,
// drop one reference (0x08B60804(data - 4, -1)) and destroy the rep (`destroy`(rep, flag)) when the count is not positive.
void release_rep(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty_rep, u32 destroy, u32 flag) {
    const u32 rep = data - 0xCu;
    if (rep == empty_rep) return;
    call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) <= 0) call(rt, ctx, destroy, {rep, flag});
}

// 0x0880D278 (a0 = destination, a2 = count, a3 = pointer to the source object): with count > 0 builds a temporary at sp+0x10, asks the
// source's virtual +0xC for a string at sp+0x14, takes its last character (making the string unique first), and unless it is '/'
// appends/splits through 0x08B85EB8 / 0x08B89124 / 0x08B855E0; then hands sp+0x14 to 0x0880B774 and releases; v0 = the release of the
// result at sp+4 (built by 0x08A85B1C from the 0/1 flag) which is copied into a0.

// 0x08B3EE94 (a0 = table object, a1 = pointer to a halfword key): allocates a 12-byte node {key ptr, prev, next} from the allocator at
// +0x2C; the table keeps up to `count` (+0x24) slots: pointer at +4*i, key at +0x10+4*i, used flag byte at +0x20+i, live total at +0x28.
// A used slot with the same key and a pointer returns (v0 = its address); otherwise the first free flag is taken (-1 when none), the
// node stored there and linked to the nearest used slot below (next) and above (prev). v0 = 0 on the normal paths.

// 0x08A7951C (a0 = object, a1 = holder, a2 = mode, a3 = pointer to a source): mode 0 or an empty source sends the 0xCC virtual of the
// a1 holder with (a0, 0, 0); mode 1 builds an array of the source's +0x7C count in guest memory (allocated with 0x08A5BC20), fills it
// through the source's +0x84 virtual per index, sends the 0xCC virtual with (a0, count, array), then frees the array; other modes
// return 1.

// 0x0888D3D0 (a0 = object, a1 = a word passed on, a2 = array of halfword ids, a3 = count): for every id looks the entry up through
// 0x088DA788 (two floats at +0/+4) and, by the mode word of the 0x088DB5C4 record, probes 0x088FB0C8 / 0x088FB144 and dispatches the
// object's +0x70 (mode 1) / +0x6C (mode 2) virtual or 0x0888D088.

// 0x088DEF1C (a0 = object): walks the object's slots (record stride 0x2F8 at the +0xC0 table, count from 0x088D9F80); per slot, when
// 0x088E88C4 accepts it, the state word +0x2C8 selects: 1 runs the start-up (virtuals at +0x5CC / +0x148 / +0x14C, 0x088E82AC,
// 0x088D9BBC), 3 the 0x088DEDE0 step and anything else 0x088DE3F0; a rejected slot with the object's wait flag handled through
// 0x088D9E58 / 0x08B344E0 / 0x088D9C24 / 0x08B3457C. Ends with a tail call of 0x088DD8E0(object); v0 = 0 there.
void func_088DEF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
    GuestFrame frame(ctx, 0x30u);
    u32 flag = 0u;  // s6
    if (call(rt, ctx, 0x088D4C9Cu, {object + 4u}) != 0u) flag = rt.memory().load8(object + 0x5BCu) == 0u ? 1u : 0u;
    s32 index = 0;
    u32 offset = 0u;
    for (;;) {
        const u32 slots = call(rt, ctx, 0x088D9F80u, {object});
        if (!(index < static_cast<s32>(slots))) break;
        ctx.gpr[2] = word(rt, object + 0xC0u);
        const u32 slot = ctx.gpr[2] + offset;
        const u32 a2 = word(rt, object + 0x90u);
        const u32 a3 = word(rt, object + 0x94u);
        ctx.gpr[6] = a2;
        ctx.gpr[7] = a3;
        const bool unused = word(rt, slot + 0x1Cu) < 1u;  // s2
        if (call(rt, ctx, 0x088E88C4u, {slot, ctx.gpr[5], a2, a3}) != 0u) {
            const u32 state = word(rt, slot + 0x2C8u);
            bool advance = true;  // the three branches that end in the common "clear the wait record" tail
            u32 step_result = 0u;
            if (state == 1u) {
                ctx.gpr[5] = 0u;
                if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) == 0u) {
                    ++index;
                    offset += 0x2F8u;
                    continue;
                }
                u32 target = word(rt, object + 0x5CCu);
                if (target != 0u) {
                    ctx.gpr[5] = static_cast<u32>(index);
                    call_indirect(rt, ctx, word(rt, word(rt, target) + 0x18u), {target, static_cast<u32>(index)});
                }
                if (call(rt, ctx, 0x088E85E8u, {slot}) != 0u) {
                    target = word(rt, object + 0x148u);
                    ctx.gpr[5] = static_cast<u32>(index);
                    call_indirect(rt, ctx, word(rt, word(rt, target) + 0x38u), {target, static_cast<u32>(index)});
                }
                target = word(rt, object + 0x148u);
                ctx.gpr[5] = static_cast<u32>(index);
                call_indirect(rt, ctx, word(rt, word(rt, target) + 0x28u), {target, static_cast<u32>(index)});
                target = word(rt, object + 0x14Cu);
                ctx.gpr[5] = static_cast<u32>(index);
                call_indirect(rt, ctx, word(rt, word(rt, target) + 0xCu), {target, static_cast<u32>(index)});
                call(rt, ctx, 0x088E82ACu, {slot});
                ctx.gpr[5] = 0u;
                call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
                ctx.gpr[2] = 0u;
            } else {
                ctx.gpr[5] = static_cast<u32>(index);
                if (state == 3u) {
                    step_result = call(rt, ctx, 0x088DEDE0u, {object, static_cast<u32>(index), unused ? 1u : 0u});
                } else {
                    step_result = call(rt, ctx, 0x088DE3F0u, {object, static_cast<u32>(index)});
                }
                if (step_result == 0u) advance = false;
            }
            if (advance) {
                put(rt, slot + 0x2D0u, 0u);
                put(rt, slot + 0x2D4u, 0u);
                rt.memory().store8(slot + 0x2B4u, 1u);
                ctx.gpr[2] = 0u;
            }
        } else if (flag != 0u) {
            if (call(rt, ctx, 0x088D9E58u, {object}) == 0u && word(rt, slot + 4u) != 3u) {
                call(rt, ctx, 0x08B344E0u, {object + 0xC8u});
                if (rt.memory().load8(slot + 0x2B4u) != 0u) {
                    put(rt, slot + 0x2C8u, 3u);
                    const GuestResult pair = call_keepf(rt, ctx, 0x088D9C24u, {object, ctx.gpr[5], word(rt, object + 0x90u), word(rt, object + 0x94u)}, {});
                    put(rt, slot + 0x2D0u, pair.v0);
                    put(rt, slot + 0x2D4u, pair.v1);
                    rt.memory().store8(slot + 0x2B4u, 0u);
                }
                call(rt, ctx, 0x08B3457Cu, {object + 0xC8u});
            }
        }
        ++index;
        offset += 0x2F8u;
    }
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[4] = object;
    tail_call(ctx, 0x088DD8E0u, {object});
}

// 0x088173AC (a0 = holder, a1 = record, a2 = a word kept at sp+0x10): clears bit 14 of the +0xE0 flags of the object at holder+4,
// sets state 7 on the object at holder+0 and sizes it (0x089DE054 / 0x089DE1BC with 4 * the halfword count at record+4); then for each
// index halfword at record+0x558 (last to first) places a pair of floats from the record (+0x2288/+0x228C of its 8-byte entry) through
// 0x08B4AD64, sets bit 14 when the entry's signed byte is 1, and when the index equals the kept word moves two floats through
// 0x0896A9C4, finishing every entry with 0x089DADCC / 0x089DAFA4 on the object.

// The two copies of 0x08885F78's body (the object's +0x48 child absent / present): the first part announces the object (the temporary at
// `announce_slot` holds it) to the list when `announce` is set; the second walks the child's (or the +0x40 table's) entry count and, for
// every mapped entry whose halfword flags at +0x2E have bit 2 clear, announces it with the running index kept at sp+0x10.
void announce_entries(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 object, u32 list, u32 announce, u32 notify,
                      u32 announce_slot, u32 entry_slot) {
    if (announce != 0u) {
        put(rt, announce_slot, object);
        const u32 handle = call(rt, ctx, 0x08BA6614u, {announce_slot});
        call(rt, ctx, 0x08AF1DC8u, {list, handle, announce});
    }
    if (notify == 0u) return;
    s32 total;
    const u32 child = word(rt, object + 0x48u);
    if (child != 0u) {
        total = static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, child) + 0x48u), {child}));
    } else {
        ctx.gpr[2] = word(rt, object + 0x40u);
        total = ctx.gpr[2] != 0u ? static_cast<s32>(rt.memory().load16(ctx.gpr[2] + 0x10u)) : 0;
    }
    put(rt, frame.at(0x10u), 0u);
    if (total <= 0) return;
    u32 index = 0u;
    do {
        const u32 mapper = word(rt, object + 0x48u);
        ctx.gpr[5] = index;
        if (mapper != 0u) index = call_indirect(rt, ctx, word(rt, word(rt, mapper) + 0x4Cu), {mapper, index});
        const u32 table = word(rt, word(rt, object + 0x40u) + 0x30u);
        const u32 entry = table + index * 48u;
        if (entry != 0u && (rt.memory().load16(entry + 0x2Eu) & 4u) == 0u) {
            put(rt, entry_slot, object);
            const u32 handle = call(rt, ctx, 0x08BA6BA4u, {entry_slot, frame.at(0x10u)});
            call(rt, ctx, 0x08AF1DC8u, {list, handle, notify});
        }
        ctx.gpr[2] = word(rt, frame.at(0x10u));
        index = ctx.gpr[2] + 1u;
        put(rt, frame.at(0x10u), index);
    } while (static_cast<s32>(index) < total);
}

// 0x08885F78 (a0 = object, a1 = list, a2 = announce flag, a3 = notify flag): a null list returns untouched (v0 as called); else one of
// the two identical bodies runs, picked by whether the object's +0x48 word is zero.

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// 0x0888D5E4 (a0 = object, a1 = a word passed on, a2 = array of halfword ids, a3 = count): for every id whose 0x0889414C record has
// mode 1 (the tint float of the 0x088DA788 entry is kept), reads two limits through 0x088D6218(a1, 0/1), asks the 0x088DCD28 object
// for its sample count (+0x8C) and checks every sample (+0xA0) through 0x088D2C8C against the limits; when all are inside, or the count
// is not positive, the object's +0x24 vector gives a length scaled by 50 / 0.2777778 that is added to the entry's +0x74 and
// passed on through 0x0888C228 / 0x0888D088.

// 0x0888E81C (a0 = object, a1 / a2 = two ids): needs bit 0x10 or 0x08 in the 0x0889417C record's flags (else v0 = 0); each non-negative
// id whose 0x088DA788 entry has the three bytes +0x25/+0x26/+0x27 clear, with the +0x618 byte set and flag 0x08 on, and (for ids past
// the first, entry of the other id) a vector distance (+0x1BC) above 30/216 whose two lengths do not satisfy a <= b, is collected as a
// halfword; with at least one collected the object's +0x70 virtual gets (object, object+4+4, ids, count, 0, 0); else v0 = 2.

// 0x0887EEF0 (a0 = object, a1 = a word, a2 = a record): finds the target (0x0886A9A0(object, 5)), offers the record to the two sub-objects at
// +0x74 (+0x28 through 0x08870A38, +0x3C through 0x08884788; a nonzero answer is the result), then dispatches on the record's four-character
// tag (0x08AC2690): ANIM, COSA, CRST, CWHL, INTM; an unknown tag returns the last tag constant compared against.

} // namespace
} // namespace new_batch_main_118_s2
} // namespace gt::game

#define NEW118(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_118_s2::name, gt::ReturnKind::kind)
NEW118(0x088DEF1Cu, func_088DEF1C, Word);
