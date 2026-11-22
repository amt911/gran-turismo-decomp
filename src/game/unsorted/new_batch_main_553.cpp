// Main-session batch 553: functions whose drafts were never gate-verified (list/bitmap walks, string holders and
// pointer-to-member calls). Structured C from tools.disasm, one GuestFrame per original prologue; the s-registers are
// saved and restored wholesale (the ABI keeps all of them; the original only writes the ones it uses).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_553 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
float negative(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u); }

// $s0-$s7 as the original keeps them across the calls: set where it sets them, put back on every exit path.
struct Saved {
    AllegrexContext &ctx;
    u32 values[8];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8; ++i) values[i] = c.gpr[16 + i];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8; ++i) ctx.gpr[16 + i] = values[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;
};

// 0x089CDC0C (a0 = this, a1 = an object, a2 = a key): with a key, 0x089BB6C0(sp + 8, key) then 0x08969244(sp + 0xC,
// sp + 8) and the release of sp + 8; the object at sp + 0xC must be there (0x08A5BB7C(0x08CA6984) otherwise) and
// 0x0896A7B0 takes it with 1, 0x089CDA4C(this, object, sp + 0xC) and 0x089CD49C(sp + 4, this) run, the object at sp + 4
// is released with 0x0896A35C(sp + 4, 0, 0, this + 0x158, this + 0x15C) after its 0x08CA6984 check, and sp + 4 and
// sp + 0xC are released. Without a key 0x08969188(sp, 0x08CF6ED8), 0x089CDA4C(this, object, sp) and the release of sp run.
// v0 is the last 0x08A5B9EC answer.

// 0x08B3E908 (a0 = this): the 0x320 bytes at this are copied to this + 0x320, then the word(this + 0x644) - 1 entries
// after it are ordered: entry i's (low, high) pair is compared as sign-extended high then unsigned low against the
// entries after it, the best one moves to slot i and entry i takes its place. Answers this + 8 * (the last slot chosen),
// or word(this + 0x644) - 1 when that is <= 0.
void func_08B3E908(Runtime &rt, AllegrexContext &ctx) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    for (u32 offset = 0u; offset != 0x320u; offset += 4u)
        put(rt, self + 0x320u + offset, word(rt, self + offset));
    const u32 count = word(rt, self + 0x644u);
    const u32 limit = count - 1u;
    ctx.gpr[2] = limit;
    if (static_cast<s32>(limit) <= 0) return;
    u32 index = 0u;
    for (;;) {
        const u32 slot = self + 0x320u + index * 8u;
        const u32 low = word(rt, slot);
        const u32 high = word(rt, slot + 4u);
        const u32 following = index + 1u;
        u32 position = index;
        u32 best_low = low;
        u32 best_high = static_cast<u32>(static_cast<s32>(low) >> 31);
        if (following < count) {
            u32 scan = following;
            do {
                const u32 entry = self + 0x320u + scan * 8u;
                const u32 other_low = word(rt, entry);
                const u32 other_high = word(rt, entry + 4u);
                if (static_cast<s32>(best_high) < static_cast<s32>(other_high) ||
                    (best_high == other_high && best_low < other_low)) {
                    best_low = other_low;
                    best_high = static_cast<u32>(static_cast<s32>(other_low) >> 31);
                    position = scan;
                }
                ++scan;
            } while (scan != count);
        }
        const u32 target = self + position * 8u;
        put(rt, target + 0x320u, low);
        put(rt, target + 0x324u, high);
        put(rt, slot, best_low);
        put(rt, slot + 4u, best_high);
        ctx.gpr[2] = target;
        ++index;
        if (!(index < limit)) break;
    }
}

// 0x08BC97C8, 0x08BD2378 and 0x08BD5108 (a0 = this, the vtable word differs): this's word + 0x10 is released with
// 0x08B34888; while its word + 0x2C is zero, 0x08B34B24 runs, the object at word(holder + 0x38) is released through its
// first virtual with word(holder + 0x34) and both words cleared, then 0x08B28BE0 and 0x08B64654; otherwise the count at
// +0x2C drops, and at zero the pair at +0x34/+0x38 moves out (the second released through its virtual +8 with the first,
// the first through its virtual +0) and 0x08B34C1C runs when the byte at +0x30 is set. The vtable 0x08CBF488 finishes and
// is v0.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 holder = word(rt, self + 0x10u);
    ctx.gpr[16] = holder;
    put(rt, self, vtable);
    call(rt, ctx, 0x08B34888u, {holder});
    if (word(rt, holder + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {holder});
        ctx.gpr[18] = holder + 0x34u;
        const u32 held = word(rt, holder + 0x38u);
        if (held != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, held)), {held, word(rt, holder + 0x34u)});
            put(rt, holder + 0x38u, 0u);
            put(rt, holder + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {holder});
        call(rt, ctx, 0x08B64654u, {holder});
    } else {
        u32 first = 0u;
        u32 second = 0u;
        put(rt, holder + 0x2Cu, word(rt, holder + 0x2Cu) - 1u);
        if (word(rt, holder + 0x2Cu) == 0u) {
            const u32 held = word(rt, holder + 0x34u);
            if (held != 0u) {
                second = word(rt, holder + 0x38u);
                first = held;
                put(rt, holder + 0x34u, 0u);
                put(rt, holder + 0x38u, 0u);
            }
            if (rt.memory().load8(holder + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {holder});
        }
        call(rt, ctx, 0x08B34B24u, {holder});
        if (first != 0u) call_indirect(rt, ctx, word(rt, word(rt, first) + 8u), {first});
        if (second != 0u) call_indirect(rt, ctx, word(rt, word(rt, second)), {second, first});
    }
    put(rt, self, 0x08CBF488u);
    ctx.gpr[2] = 0x08CBF488u;
}
void func_08BD5108(Runtime &rt, AllegrexContext &ctx) { release_holder(rt, ctx, 0x08CC5570u); }

// 0x0889DEE4 (a0 = this, a1 and a2 = 3-float vectors): the virtual +0x14(this, sp + 0x24) and +0x10(this, sp) run,
// the triple at sp + 0x24 is negated, 0x08B4AA68(a1, a1, sp) and 0x08B4BAA8(sp + 0x24, a1) run, the virtual +0x2C(this,
// sp + 0xC, sp + 0x18) gives two triples, and the 3 components of a1 must satisfy sp + 0xC[i] - a2[i] <= a1[i] <=
// a2[i] + sp + 0x18[i]. Answers 0 as soon as one fails, else 1.

// 0x08A3676C (a0 = a cursor object, a1 = a name, a2 = a count, a3 = a pointer): 0x08A354EC(sp + 0xC, a1). With a positive
// count the pointer's virtual +0xC(sp + 0x10, pointer) runs, 0x08A354EC(sp + 8, name), 0x08A35160(word(sp + 8),
// word(sp + 0x10)), the release of sp + 8 and the release of word(sp + 0x10) unless it is 0x08D74FD0 (0x08B60804 + maybe
// 0x08B8542C). With a count of zero 0x08A354EC(sp + 4, name), 0x08A35160(word(sp + 4), 0x08CAD024) and the release of
// sp + 4. The cursor object is released with 0x08A5B9EC either way.

// 0x08A8A034 (a0 = a cursor object, a1 = a name, a2 = a selector, a3 = a pointer): the string marker 0x08D74FDC goes to
// sp + 8. With selector 1 the pointer's virtual +0xC(sp + 4, pointer) runs, 0x08B855E0(sp + 8, sp + 4), the release of
// word(sp + 4) unless it is 0x08D74FD0 (0x08B60804 + maybe 0x08B8542C(sp + 1)), then 0x08A89AA0(sp + 0xC, name)
// (0x08CB1B60 when it is missing), 0x08A89F54(word(sp + 0xC), sp + 8), and the release of sp + 0xC and of word(sp + 8)
// (0x08B60804 + maybe 0x08B8542C). The cursor is not released here.

// 0x08B136A8 (a0 = a 0x40-byte output record, a1 = a name, a2 and a3 kept in the record): a 0x10-byte request at sp + 0x58
// (buffer sp + 0x64, size 0x80, count 0) goes through 0x08B1262C and 0x08B23A70(0x08CB4BD4) and 0x08C7A848(sp) reads it;
// a negative answer answers 0. Otherwise the record is cleared (0x08B36018) and filled from sp + 8, +0x10, +0x14, +0x18,
// +0x1C, +0x24 = sp + 0xC and +0x30..+0x3C, then a2 and a3. A 60-byte hash loop over the table 0x08CD7EC8
// (word(table + 4 * (byte ^ (hash >> 24))), hash = that ^ (hash << 8)) ends with the byte-swapped hash at the record's
// +0x3C. Answers 1, or 0 when the read failed.

// 0x08BA7990 (a0 = this): the vtable 0x08CC1918 is stored, the three 0xC-byte records below this + 0x4C are walked from
// the end with 0x08BA76B8(record, record + 4, &flag) and each held object released with 0x08B35254; then the vtable
// 0x08CC18E0, the counts at element + 4 and element + 8 of word(this + 0x1C) (each virtual +8 / +0xC run when one drops
// to zero), 0x08B8E5D8(word + 8, word + 0xC, sp), 0x08B35254(word(this + 8)), the vtable 0x08CBF518 and 0x08B64654(this).

// 0x08BC207C (a0 = this): the word at +0xC is the holder. When it has word +0x110, 0x08905A94(holder, 0) runs; then
// 0x08BC0750(word + 0x118, word + 0x11C, sp) and the release of word + 0x118; the counts at word + 0x114's +4 and +8 drop
// (the virtuals +8 and +0xC run at zero). Then word(a0 + 0x10) is the record: +0x6C is locked with 0x08B34888,
// 0x08B2CE7C(record + 8, holder), 0x08B2D1A8(record + 8), and when its answer differs from word(record + 0x68)
// 0x08B34CA0(record + 0x6C); 0x08B34B24(record + 0x6C) and 0x08BBEA18(record + 0x98, record) finish.

// 0x08978D3C (a0 = the object holding the bitmap, a1 = a key): a circular list at sp is filled by 0x08BEDF34(this + 0x18,
// key, sp) under the lock at this + 0x20; for each node, while the bit range [(word +0x74, bit +0x78),
// (word +0x7C, bit +0x80)) is not empty, the bit before its end is tested and, when set, the node's object at +8
// (0x08A5BB7C(0x08CA2F7C) when 0) gets its virtual +0x108. 0x08BEDD64(sp) frees the list. The word of that bit is the
// one the original computes: (end_bit + 30) >> 5 for a positive end_bit (its signed-division shortcut for end_bit - 1),
// and (end_bit - 1) >> 5 with one word less when end_bit is 0.

// 0x08C2E3D8 (a0 = a member-pointer holder, a1 = an output string, a2 = an argument block, a3 and t0 = more): the
// pointer-to-member at holder + 0x18 is resolved (a virtual when bit 0 is set, else a plain offset into word(a2)) and
// called with 0x08AA27A4(sp + 0xC, t0) as its argument; the one at holder + 0x20 is resolved the same way and called with
// the answer. Then 0x08C2DC0C(sp + 8, sp + 4) converts, the output string is replaced (0x08A5BAD8), sp + 8 and sp + 4 are
// released and the string at sp + 0xC is released (0x08B60804 + maybe 0x08B8542C).

// 0x08836FD4 (a0 = an output string, a1 = a name, a2 = a count, a3 = a pointer, t0 = a second output): with a positive
// count the pointer's virtual +0xC(sp + 0xC, pointer) runs (0x08C9B798 when it is missing), 0x08B20A54(0x08CE2BCC,
// word(sp + 0xC), -1) writes to t0 and word(sp + 0xC) is released (the 0x08D74FD0 marker skipped, 0x08B60804, maybe
// 0x08B8542C(sp + 1)). Without a count 0x08B20968(0x08CE2BCC, word(t0)), 0x08B85EB8(sp + 4, answer, sp + 2) and
// 0x08A6D2D4(sp + 8, sp + 4) produce the string at sp + 8, which replaces a0 (0x08A5BAD8), and sp + 8 and word(sp + 4) are
// released.

// 0x088EC42C (a0 = this): a 0x40-byte block at sp + 0x28 is cleared and this's virtual +0x18(this, 0) answers a pair kept
// at sp + 0x48 / +0x4C with the byte at sp + 0x32 set to 0xFF. 0x08B0979C(), 0x08B09974(answer) ->
// 0x08B7C830(sp + 0x33, text, 0x11), 0x08B09F98(sp), 0x08B09528(text, sp) and 0x08B09530(sp) prepare the scene, then the
// virtual +0x68 of word(this + 0x538) runs with (that object, the halfword at this + 0x584, 0x08CA0AC0, 0, sp + 0x28, 0).
// Its answer is s3, the virtual +0x90 answers the index, and the virtual +0x70(s3) the value stored at this + 0x5A8 +
// index * 4 and s3 at + 0x598 + index * 4 under the lock at this + 0xEC. 0x08B09290(sp) releases the block.

// 0x089B4614 (a0 = an output string, a1 = an object, a2 = a container): 0x08A7BDB0(object) answers a name that
// 0x08B85EB8(sp + 8, name, sp + 3) converts and 0x08B88F44(sp + 0xC, sp + 8) copies; 0x08BEED1C(sp + 0xC, 0x08CA573C, 2)
// appends the separator. 0x089BD5D4(container) + 0x130 is copied to sp + 4 and 0x08B89124(a0, sp + 0xC, sp + 4) joins
// them. sp + 4, sp + 0xC and sp + 8 are released (0x08B60804 + maybe 0x08B8542C per block). Answers a0.

// 0x08A44E1C, 0x08A44F5C and 0x08A95378 (a0 = a record, a1 = an output string, a2 unused, a3 = a pointer slot; the
// message and the flag differ): the virtual +0xD8(record, a1) of the record and of word(a3)
// (0x08CADDF4/0x08CB211C when that is 0) must agree, else 0x08A97A6C(sp, mismatch_value) replaces the output. Then the
// virtual +0xDC(record, 0), the same of word(a3) and the virtual +0xD8(record, 0) go through 0x08B36170, whose answer is
// 1 or 0 by the flag (sltiu or sltu of the answer) into 0x08A97A6C(sp + 4, ...), which replaces the output again.
void compare_records(Runtime &rt, AllegrexContext &ctx, u32 message, bool flag_when_not_less, u32 mismatch_value) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 pointer_slot = ctx.gpr[7];
    ctx.gpr[20] = output;
    ctx.gpr[19] = pointer_slot;
    ctx.gpr[18] = record;
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, record) + 0xD8u), {record, output});
    ctx.gpr[17] = first;
    const u32 pointer = word(rt, pointer_slot);
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, pointer) + 0xD8u), {pointer, output});
    if (first != second) {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), mismatch_value});
        if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        return;
    }
    const u32 left = call_indirect(rt, ctx, word(rt, word(rt, record) + 0xDCu), {record, 0u});
    ctx.gpr[21] = left;
    const u32 pointer2 = word(rt, pointer_slot);
    if (pointer2 == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 right = call_indirect(rt, ctx, word(rt, word(rt, pointer2) + 0xDCu), {pointer2, 0u});
    const u32 compared = call(rt, ctx, 0x08B36170u,
                              {left, right, call_indirect(rt, ctx, word(rt, word(rt, record) + 0xD8u), {record, 0u})});
    if (flag_when_not_less) {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), compared != 0u ? 1u : 0u});
    } else {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), compared < 1u ? 1u : 0u});
    }
    if (output != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

} // namespace
} // namespace new_batch_main_553
} // namespace gt::game

#define NEW553(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_553::name, gt::ReturnKind::kind)
NEW553(0x08B3E908, func_08B3E908, Word);
NEW553(0x08BD5108, func_08BD5108, Word);
