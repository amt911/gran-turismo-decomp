// New batch main-963: functions that a previous draft got wrong in the gate (or that were skipped as too hard), rewritten
// from `tools.disasm` with the delay slots, the argument registers and the v0 of every exit path as the original has them.
//
// No name here is evidence-backed, so all keep func_XXXXXXXX. The bodies are hand-written: the five 0x08C38B2C-family
// builders share one helper (they differ only in the vtable word), as do 0x088285AC / 0x088286B8 (one helper, two target
// tables) and 0x08BEB8D8 / 0x08BF6CB4 / 0x08BFC2B4 (byte-identical apart from the call targets).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_963 {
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
// A call that also takes float arguments in f12-f15, keeping v0 / v1 / f0 as the callee left them.
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0-s7 as the original saves and restores them: the harness compares every callee-saved register at exit.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
u32 bswap32(u32 value) { return __builtin_bswap32(value); }

// 0x08C38B2C / 0x08C39000 / 0x08C39670 / 0x08C3AC60 / 0x08C3B134 (a0 = this, a1 = a name, a2 and a3 = two 8-byte records):
// 0x08A69B3C fills the local at sp+8, a 0x24-byte block comes from 0x08A5BC20 and is constructed by 0x08A80214 with that
// local; its vtable goes to +0, a2's first word to +0x14 and its second to +0x18, a3's first to +0x1C and its second to
// +0x20, and 0x08A69D68(local, a2's first word) runs. The block is then held by the smart pointer at sp+4 (0x08A5D414),
// handed to 0x08A7C5C8(this, that pointer), and the pointer is released. v0 = the release's.
void build_record_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 from = ctx.gpr[6];
    const u32 to = ctx.gpr[7];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 local = frame.at(8u);
    const u32 pointer = frame.at(4u);
    ctx.gpr[4] = local;
    const u32 from0 = word(rt, from);
    const u32 from1 = word(rt, from + 4u);
    const u32 to0 = word(rt, to);
    const u32 to1 = word(rt, to + 4u);
    call(rt, ctx, 0x08A69B3Cu, {local, ctx.gpr[5]});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {block, local});
    put(rt, block, vtable);
    put(rt, block + 0x18u, from1);
    put(rt, block + 0x14u, from0);
    put(rt, block + 0x20u, to1);
    put(rt, block + 0x1Cu, to0);
    call(rt, ctx, 0x08A69D68u, {local, from0});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5D414u, {pointer, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, pointer});
    call(rt, ctx, 0x08A5B9ECu, {pointer});
}

void func_08C39670(Runtime &rt, AllegrexContext &ctx) { build_record_object(rt, ctx, 0x08CD5848u); }
void func_08C3AC60(Runtime &rt, AllegrexContext &ctx) { build_record_object(rt, ctx, 0x08CD5D58u); }

// 0x08C794CC (a0 = this, a1 = a four-word record, a2 = a value, a3 = flags): the record's second word's vtable adjust
// (+0xC back) indexes into this and receives the record's third word, the first word's adjust indexes into this and
// receives the record's fourth; this and its +4 are set, 0x08C771D4(this + 8, record) runs, and 0x08C54A7C moves the
// adjusted part in. 0x08C7835C(this + 8, a2, a3 | 8) then either clears the flags (0x08C54CFC(adjusted, 0)) or sets bit 2
// of the adjusted object's +0x14 (0x08C54CFC(adjusted, that | 4)). v0 = the last call's.

// 0x0881E9C4 (a0 = this, a1, a2, a3 = two out words): a local at sp+8 is built by 0x0881BD98 and 0x0881B068 and released;
// 0x0881BF5C fills sp+0x10, sp+0x14 and sp+0xC. When both out words are -1, the local at sp+4 goes to 0x08A97A6C with 0
// and is released; otherwise 0x0881AD9C(this, a2, sp+0x10, sp+0x14, sp+0xC) answers a value that 0x08A85B1C puts in the
// local at sp, which is released. v0 = the last call's.

// --- 0x088285AC and 0x088286B8 ---
// (a0 = this, a2 = a selector, a3 = an argument) With a zero selector a local at sp+0xC is built by 0x088248E4, its
// member +0x14 goes through `empty_first`, the answer into a local at sp+8 through `empty_second`, and both locals are
// released. Otherwise a local at sp+4 is built, its member +0x14 kept, `builder(sp, a3)` builds a local at sp, its handle
// goes through `maker` and the member with that answer to `last`; the local is released.
struct member_pair {
    u32 empty_first;
    u32 empty_second;
    u32 builder;
    u32 null_name;
    u32 maker;
    u32 last;
};

void member_pair_value(Runtime &rt, AllegrexContext &ctx, const member_pair &targets) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[7];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    if (ctx.gpr[6] == 0u) {
        const u32 local = frame.at(0xCu);
        call(rt, ctx, 0x088248E4u, {local, ctx.gpr[5]});
        const u32 handle = word(rt, local);
        if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 member = word(rt, handle + 0x14u);
        call(rt, ctx, 0x08A5B9ECu, {local});
        const u32 value = call(rt, ctx, targets.empty_first, {member});
        const u32 slot = frame.at(8u);
        call(rt, ctx, targets.empty_second, {slot, value});
        if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
        call(rt, ctx, 0x08A5B9ECu, {slot});
        return;
    }
    const u32 local = frame.at(4u);
    call(rt, ctx, 0x088248E4u, {local, ctx.gpr[5]});
    const u32 handle = word(rt, local);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 member = word(rt, handle + 0x14u);
    call(rt, ctx, 0x08A5B9ECu, {local});
    const u32 slot = frame.at(0u);
    call(rt, ctx, targets.builder, {slot, argument});
    const u32 built = word(rt, slot);
    if (built == 0u) call(rt, ctx, 0x08A5BB7Cu, {targets.null_name});
    const u32 made = call(rt, ctx, targets.maker, {built});
    call(rt, ctx, targets.last, {member, made});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}


// 0x08850264 (a0 = a tag, a1 = an argument): a local at sp+4 is built by 0x088547C4 and read by 0x08854678, whose object
// goes through 0x088A5D0C; a 0x38-byte block from 0x08B2B5E0 gets its 0x38 bytes from +0x258 (0x30 in a word loop, then
// two words). 0x08A52AB8(sp, *(0x08CE2CF8), block, -1, 0x0884F734, 0) registers it, the smart pointer is released and the
// counter at 0x08CE2CEC is incremented: v0 = the new count.

// --- 0x088566E8 and 0x088569CC ---
// (a0 = this, a1 = an argument) A local pair (0x088547C4 / 0x08854678, released) goes through `lookup`, which fills the
// floats at sp+0xC and sp+0x10; 0x08A98C1C waits for two entries at sp+0x14, the first value is scaled by 0x08A87EEC into
// a local at sp+4 and the second quantity goes through 0x08A85B1C into a local at sp. Each local is released against the
// member +0x14 (and +0x18) of the waited entry, and the entry itself last. v0 = the last release's.
void scaled_pair_value(Runtime &rt, AllegrexContext &ctx, u32 lookup) {
    const u32 self = ctx.gpr[4];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 local = frame.at(8u);
    const u32 waited = frame.at(0x14u);
    const u32 scaled = frame.at(4u);
    ctx.gpr[4] = local;
    call(rt, ctx, 0x088547C4u, {local, ctx.gpr[5]});
    u32 handle = word(rt, local);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    handle = call(rt, ctx, 0x08854678u, {handle});
    call(rt, ctx, lookup, {handle, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08A5B9ECu, {local});
    call(rt, ctx, 0x08A98C1Cu, {waited, 2u});
    const float first = float_at(rt, frame.at(0xCu));
    const u32 held = word(rt, word(rt, waited) + 0x14u);
    call_with_floats(rt, ctx, 0x08A87EECu, {scaled}, {first});
    if (held != scaled) call(rt, ctx, 0x08A5BAD8u, {held, word(rt, scaled)});
    call(rt, ctx, 0x08A5B9ECu, {scaled});
    const u32 other = word(rt, word(rt, waited) + 0x14u) + 4u;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), word(rt, frame.at(0x10u))});
    if (other != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {other, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    if (self != waited) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, waited)});
    call(rt, ctx, 0x08A5B9ECu, {waited});
}


// 0x08861B20 (a0 = a holder, a1, a2, a3, t0): the holder's object gets 0x08894098(+0x3F88, a2), 0x08893C40(+0x3F90,
// a3), 0x088618E8(object, 0x088D6310(a1)) and 0x088DFB68(object[0x5AC], a1, t0, 0, 1), which answers a state word. A
// nonzero state sets the byte +0x5A9, the holder at +0x30 of object[0x5B8], the four callbacks +0x2C / +0x24 / +0x20 /
// +0x28 of it and then calls 0x0885E7DC(holder, object, that block). v0 = the state word.

// 0x08873260 (a0 = this, a1 = a flag byte, a2 = a name): bit 3 of the command block's +0x100 word comes from the flag's
// low bit and the four words at +0x120 are cleared. An empty name goes through the local at sp+4 (0x08B958A8 into
// block+0x10C, released by 0x08B60804 / 0x08B93554); a name goes through 0x08B35F60 and 0x08B945C4(block+0x10C, name,
// index). With the flag set, 0x08AF43D0(this + 0xC, block + 0x120) finishes. v0 = the last call's (nothing is set when
// neither branch calls).
void func_08873260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 name = ctx.gpr[6];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_block = word(rt, self + 0x5Cu);
    put(rt, first_block + 0x100u, (word(rt, first_block + 0x100u) & ~8u) | ((flag & 1u) << 3u));
    const u32 command = word(rt, self + 0x5Cu) + 0x120u;
    put(rt, command, 0u);
    put(rt, command + 0xCu, 0u);
    put(rt, command + 4u, 0u);
    put(rt, command + 8u, 0u);
    if (name == 0u || signed_byte_at(rt, name) == 0) {
        const u32 local = frame.at(4u);
        put(rt, local, 0x08D75298u + 0xCu);
        call(rt, ctx, 0x08B958A8u, {local, word(rt, self + 0x5Cu) + 0x10Cu});
        const u32 value = word(rt, local);
        const u32 inner = value - 0xCu;
        if (inner != 0x08D75298u) {
            const u32 released = call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B93554u, {inner, frame.at(0u)});
        }
    } else {
        const u32 index = call(rt, ctx, 0x08B35F60u, {name});
        call(rt, ctx, 0x08B945C4u, {word(rt, self + 0x5Cu) + 0x10Cu, name, index});
    }
    if (flag != 0u) call(rt, ctx, 0x08AF43D0u, {self + 0xCu, word(rt, self + 0x5Cu) + 0x120u});
}

// 0x0887A600 (a0 = this, a1 = an argument): the local at sp+8 is built by 0x08AB85F0; 0x08AB856C answers two name
// pointers, the second (unless empty) going to 0x088756F0(this, 0x08CA0088, it). A null answer leaves 0x08D75298 in v0;
// otherwise 0x0886C798(sp+4, word(this), the second pointer) produces a value that 0x0887EE68 stores, and the value's
// header and the local's are released (0x08B60804 / 0x08B93554).

// 0x08890D80 (a0 = this, a1 = a word, a2, a3, t0 = a byte): the byte and the byte-reversed word go into the structure
// 0x0888F548 answers (+0x64, +0xE0), 0x08B2DEE4's v1 / v0 byte-reversed at +0x18 / +0x1C, 0x08890068 runs and
// 0x0889095C(this, 0) answers a record whose +0xC points at the destination: its +0x7C word, its 16 words from +0x80, and
// that word byte-reversed at +0x78 / +0x88 with 0xFFFF at +0x70 of the structure.

// 0x0897AEE4 (a0 = this, a1, a2 = a count, a3 = a member pointer): with a count above zero, the member's virtual +0xC
// fills a local at sp+0x10, 0x089C9C34 builds a local at sp+8 and 0x089C4C20 looks the count word up in it; a found entry
// goes to 0x08A44D9C(sp+4, entry, the count word, 1) into a local that is released. The sp+0x10 header is released last
// (0x08B60804 / 0x08B8542C). A non-positive count returns with v0 untouched.
void func_0897AEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 member_pointer = ctx.gpr[7];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    put(rt, frame.at(0xCu), 0u);
    const u32 member = word(rt, member_pointer);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    call_indirect(rt, ctx, word(rt, word(rt, member) + 0xCu), {frame.at(0x10u), member});
    const u32 local = frame.at(8u);
    call(rt, ctx, 0x089C9C34u, {local});
    const u32 handle = word(rt, local);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3268u});
    const u32 found = call(rt, ctx, 0x089C4C20u, {handle, word(rt, frame.at(0x10u)), frame.at(0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {local});
    if (found != 0u) {
        const u32 slot = frame.at(4u);
        call(rt, ctx, 0x08A44D9Cu, {slot, found, word(rt, frame.at(0xCu)), 1u});
        if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
    const u32 holder = word(rt, frame.at(0x10u));
    const u32 inner = holder - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {inner, frame.at(0u)});
    }
}

// 0x08B01F0C (a0-a3, t0-t3 and four more words on the caller's stack): a2 picks a selector (2 stays 2, anything else is
// xored with 1). With a3 < t3 the forward call 0x08B01D1C takes the arguments unchanged and the four stack words; else
// 0x08C46D64() answers a vector that 0x08BAE364 negates into a local at sp+0x14, and the call takes a2 = the selector,
// a3 = the old t3, t0 = the old t0, t3 = the old a3 and the stack words t0 / t1 / t2 / that local.

// 0x08BEB8D8 / 0x08BF6CB4 / 0x08BFC2B4 (a0 = this, a1 = a pointer to a member word, a2 = an argument): the word +0x18 is
// a member-function pointer (odd = looked up in the table the word at *(a1) starts, even = the word itself), dispatched
// with (that table entry, the member, +0x14, +0x18) and its answer holds the table for the second one at +0x28 (same
// encoding, base +0x24). The local at sp+4 built by 0x08BE9070(a2) then goes to the second pointer, and is released
// (0x08B60804 / 0x08B8542C). v0 = the last call's.
void dispatch_member_pair(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 key = word(rt, self + 0x18u);
    const u32 source = word(rt, ctx.gpr[5]);
    const u32 base = word(rt, self + 0x14u);
    const u32 index = static_cast<u32>(static_cast<s32>(key) >> 1);
    const u32 target = (key & 1u) == 0u ? base : word(rt, word(rt, source + index) + base);
    const u32 result = call_indirect(rt, ctx, target, {source + index, source, base, key});
    const u32 next_key = word(rt, self + 0x28u);
    const u32 next_base = word(rt, self + 0x24u);
    const u32 next_index = static_cast<u32>(static_cast<s32>(next_key) >> 1);
    const u32 next_target =
        (next_key & 1u) == 0u ? next_base : word(rt, word(rt, result + next_index) + next_base);
    const u32 local = frame.at(4u);
    call(rt, ctx, 0x08BE9070u, {local, argument});
    call_indirect(rt, ctx, next_target, {result + next_index, local});
    const u32 header = word(rt, frame.at(4u));
    const u32 inner = header - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {inner, frame.at(0u)});
    }
}


// 0x08C01094 (a0 = this, a1 = a flag, a2 = another container, a3 = a record): with no flag and a2 not this + 4, the two
// headers (record's first word, a2's +0x10) give their +0xC adjustments, the shorter one is compared with 0x08B36170 and
// the answer (when nonzero) is the score; a negative score selects 1. A 0x1C-byte block then gets 0x08B88F44(+0x10,
// record), the record's +4 word at +0x14 and 0x089BAC2C(+0x18, record + 8) before 0x08B5F2B8(selector, block, a2, this+4),
// and this's +0x14 counter is bumped. v0 = the block.
void func_08C01094(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const u32 record = ctx.gpr[7];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 self4 = self + 4u;
    u32 selector = 1u;
    if (flag == 0u && other != self4) {
        selector = 0u;
        const u32 left = word(rt, record);
        const u32 right = word(rt, other + 0x10u);
        const u32 left_adjust = word(rt, left - 0xCu);
        const u32 right_adjust = word(rt, right - 0xCu);
        put(rt, frame.at(0u), left_adjust);
        put(rt, frame.at(4u), right_adjust);
        const u32 shortest = right_adjust < left_adjust ? right_adjust : left_adjust;
        const u32 difference = left_adjust - right_adjust;
        const u32 answer = call(rt, ctx, 0x08B36170u, {left, right, shortest});
        const u32 score = answer != 0u ? answer : difference;
        if (static_cast<s32>(score) < 0) selector = 1u;
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    if (block + 0x10u != 0u) {
        call(rt, ctx, 0x08B88F44u, {block + 0x10u, record});
        put(rt, block + 0x14u, word(rt, record + 4u));
        call(rt, ctx, 0x089BAC2Cu, {block + 0x18u, record + 8u});
    }
    call(rt, ctx, 0x08B5F2B8u, {selector, block, other, self4});
    put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);
    ctx.gpr[2] = block;
}

} // namespace

#define NEW963(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_963::name, gt::ReturnKind::kind)
NEW963(0x08C39670u, func_08C39670, Word);
NEW963(0x08C3AC60u, func_08C3AC60, Word);
NEW963(0x08873260u, func_08873260, Word);
NEW963(0x0897AEE4u, func_0897AEE4, Word);
NEW963(0x08C01094u, func_08C01094, Word);

} // namespace new_batch_main_963
} // namespace gt::game
