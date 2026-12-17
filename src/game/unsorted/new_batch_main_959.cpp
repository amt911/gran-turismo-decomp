// New batch main 959 (functions the main session retried): structured C from tools.disasm, written by hand, not yet
// gate-verified. Recurrent shapes here: the "string/value container" getters (a0 = output, a2 = selector, a3 = source
// object; a2 > 0 stores into the object, otherwise the container is filled from a default and copied into a0) and the
// MSVC member-pointer dispatchers (word(self+0x14..+0x20) pair an odd flag with a relative offset).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_959 {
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

// A `jalr` whose target lives in a register other than v0 (`jalr $v1`, `jalr $a3`): the callee starts with the v0 the
// caller had, and one that never writes v0 answers it — the reason 0x08C48EC4 must answer 0xEEEEEEEF on its multiply
// path. `target_register` is 3 for $v1, 7 for $a3, 2 for $v0.
u32 call_through(Runtime &rt, AllegrexContext &ctx, unsigned target_register, u32 target,
                 std::initializer_list<u32> arguments) {
    ctx.gpr[target_register] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// 0x08BFAD84 (a0 = object, a1 = a word): builds two temporaries on the frame, attaches a1 to the first, then asks the
// object at +0x1C (vtable slot 0xCC) to consume both temporaries and the second one (slot 0x30) for the result.

// 0x08C26B8C and 0x08C3A0A8 (a0 = self, t0..a3 = the first call's arguments, a1 = a container, a2 = a source word):
// two member pointers of self (the odd flag says the word at the member table is one more indirection) applied to the
// object the first call hands back; the value feeds 0x08BF7C60 / 0x08C2DC0C, and the temporaries are destroyed.
void member_ptr_apply(Runtime &rt, AllegrexContext &ctx, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 with = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2920u, {ctx.gpr[8], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    const u32 object = word(rt, with);
    const u32 first_slot = word(rt, self + 0x18u);
    const u32 first_table = word(rt, self + 0x14u);
    const u32 first_at = object + static_cast<u32>(static_cast<s32>(first_slot) >> 1);
    const u32 first =
        (first_slot & 1u) != 0u ? word(rt, word(rt, first_at) + first_table) : first_table;
    // `jalr a3`: the target rides in a3 (which the callee then sees) and v0 keeps the first call's result.
    const u32 value = call_through(rt, ctx, 7u, first, {first_at, first_slot, first_table});
    const u32 second_slot = word(rt, self + 0x20u);
    const u32 second_table = word(rt, self + 0x1Cu);
    const u32 second_at = value + static_cast<u32>(static_cast<s32>(second_slot) >> 1);
    const u32 second =
        (second_slot & 1u) != 0u ? word(rt, word(rt, second_at) + second_table) : second_table;
    call_through(rt, ctx, 2u, second, {frame.at(0), second_at, converted});
    call(rt, ctx, finish, {frame.at(4), frame.at(0)});
    if (out != frame.at(4)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08842604, 0x08842704 and 0x08842804 (a0 = output, a2 = selector, a3 = source object): an index out of the source
// object (when a2 > 0) clamps at zero (signed max) and picks an entry of the table the first call returns; the entry's
// word / signed halfword at `offset` becomes the container's value.
void indexed_entry_value(Runtime &rt, AllegrexContext &ctx, u32 shift, u32 offset, bool signed_half_entry) {
    const u32 out = ctx.gpr[4];
    const s32 selector = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4);
    call(rt, ctx, 0x088418B4u, {first});
    const u32 inner = word(rt, first);
    if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 object = call(rt, ctx, 0x0884177Cu, {inner});
    call(rt, ctx, 0x08A5B9ECu, {first});
    const u32 table = call(rt, ctx, 0x0888EB9Cu, {object});
    u32 index = call(rt, ctx, 0x0888EB74u, {object});
    if (selector > 0) {
        const u32 holder = word(rt, source);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
        index = call_indirect(rt, ctx, word(rt, word(rt, holder) + 0x3Cu), {holder});
    }
    const u32 at = table + (static_cast<u32>(static_cast<s32>(index) > 0 ? static_cast<s32>(index) : 0) << shift);
    // The original loads lw for the word forms; the 0x70 form loads lhu and then `sra 16`, so it sign-extends the half.
    const u32 raw = signed_half_entry ? rt.memory().load16(at + offset) : word(rt, at + offset);
    const u32 value =
        signed_half_entry ? static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(raw))) : raw;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0), value});
    if (out != frame.at(0)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08856EF8, 0x08856FF8, 0x088570F8 and 0x088572F8 (a0 = output, a2 = selector, a3 = source object): a2 == 0 takes
// the value `zero_path` gives for the converted default object, otherwise the source object's virtual word at +0x3C is
// handed to `other_path` together with it.
void selector_variant_value(Runtime &rt, AllegrexContext &ctx, u32 zero_path, u32 other_path) {
    const u32 out = ctx.gpr[4];
    const u32 selector = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (selector == 0u) {
        const u32 temp = frame.at(4);
        call(rt, ctx, 0x088547C4u, {temp});
        const u32 inner = word(rt, temp);
        if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
        const u32 object = call(rt, ctx, 0x08854678u, {inner});
        const u32 value = call(rt, ctx, zero_path, {object});
        const u32 target = frame.at(8);
        call(rt, ctx, 0x08A85B1Cu, {target, value});
        if (out != target) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, target)});
        call(rt, ctx, 0x08A5B9ECu, {target});
        call(rt, ctx, 0x08A5B9ECu, {temp});
        return;
    }
    const u32 temp = frame.at(0);
    call(rt, ctx, 0x088547C4u, {temp});
    const u32 inner = word(rt, temp);
    if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 object = call(rt, ctx, 0x08854678u, {inner});
    const u32 holder = word(rt, source);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, holder) + 0x3Cu), {holder});
    call(rt, ctx, other_path, {object, value});
    call(rt, ctx, 0x08A5B9ECu, {temp});
}

// 0x08851968 family (a0 = output, a2 = selector, a3 = source object): a2 > 0 stores the object's virtual word at +0x3C
// into the container the `object` call answers, at `offset`; otherwise the container built by `getter` is read there and
// handed to 0x08A85B1C. `wide` is the halfword form (sh / lhu), else the byte form (sb / lbu).
void container_field(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 object_at, u32 offset, bool wide) {
    const u32 out = ctx.gpr[4];
    const s32 selector = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (selector > 0) {
        const u32 temp = frame.at(8);
        call(rt, ctx, 0x088547C4u, {temp});
        const u32 inner = word(rt, temp);
        if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 object = call(rt, ctx, 0x08854678u, {inner});
        call(rt, ctx, 0x08A5B9ECu, {temp});
        const u32 holder = call(rt, ctx, object_at, {object});
        const u32 target = word(rt, source);
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target});
        if (wide) rt.memory().store16(holder + offset, static_cast<std::uint16_t>(value));
        else rt.memory().store8(holder + offset, static_cast<std::uint8_t>(value));
        return;
    }
    const u32 temp = frame.at(4);
    call(rt, ctx, 0x088547C4u, {temp});
    const u32 inner = word(rt, temp);
    if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 object = call(rt, ctx, 0x08854678u, {inner});
    call(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 holder = call(rt, ctx, getter, {object});
    const u32 value = wide ? rt.memory().load16(holder + offset) : rt.memory().load8(holder + offset);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0), value});
    if (out != frame.at(0)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x0881F0D8 (a0 = output, a2 = selector, a3 = source object): a2 > 0 stores the source object's 64-bit virtual result
// (slot 0x50, v0:v1) at +0x18 / +0x1C of the container; otherwise 0x08A5DEE8 builds the container from the two words.

// 0x0885D110 (a0 = the outer object): walks the record array at word(word(a0)) in 0x188-byte steps, skipping records
// whose byte +0x16 is zero or whose link at +0x1C is -1; the live ones are handed to 0x0885EC80 and each of their two
// entries to 0x0885ED58. The count at word(word(a0)+4) is re-read every iteration.

// 0x08BCFEF8 (a0 = object, a1 = a word): takes a reference on the block at +0x2C, stores a1 at +0x18, clears the byte
// at +0xE and the word at +0x1C, runs the virtual word the member pointer at +0x28/+0x34 picks (slot word(+0x30)
// indexes the table), then drops the reference and destroys the block when it was the last one. The ll/sc pairs are
// plain read-modify-writes here (the harness is single-threaded).

// The index 0x08C48EC4 derives from a member: ((value - word(word(self+4))) >> 4) * 0xEEEEEEEF, low half, sign-extended
// (the original's `mult` / `mflo` / `seh`).
u32 entry_index(Runtime &rt, u32 self, u32 value) {
    const u32 base = word(rt, word(rt, self + 4u));
    const s32 difference = static_cast<s32>(value - base) >> 4;
    const u32 product = static_cast<u32>(difference) * 0xEEEEEEEFu;
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(product)));
}

// 0x08C48EC4 (a0 = self, a1 = a 16-byte record, a2 = a member record): copies the record onto the frame; a null word at
// +0xC of the member record goes to 0x08C48CDC, an equal word at +8 returns as-is, and otherwise the member's words at
// +0xC and +8 are removed from the table at word(self+4) through 0x08C46DAC (the second one as a tail call).
void func_08C48EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 member = ctx.gpr[6];
    u32 slot = 0u;
    u32 index = 0xFFFFFFFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 zero = word(rt, record);
        const u32 one = word(rt, record + 4u);
        const u32 two = word(rt, record + 8u);
        const u32 three = word(rt, record + 0xCu);
        put(rt, frame.at(0), zero);
        put(rt, frame.at(4), one);
        put(rt, frame.at(0xCu), three);
        put(rt, frame.at(8), two);
        slot = word(rt, member + 0xCu);
        if (slot == 0u) {
            ctx.gpr[2] = call(rt, ctx, 0x08C48CDCu, {self, frame.at(0)});
            return;
        }
        const u32 first = word(rt, member + 8u);
        ctx.gpr[2] = first;  // 08C48F14: the asm leaves word(a2+8) in v0 (a callee that skips v0 answers it)
        if (first == two) {
            return;
        }
        const u32 member_slot = word(rt, self + 0xCu);
        u32 member_index = 0xFFFFFFFFu;
        if (member_slot != 0u) {
            if (two != 0u) {
                ctx.gpr[2] = 0xEEEEEEEFu;  // the multiply constant the asm leaves in v0
                member_index = entry_index(rt, self, two);
            }
            call(rt, ctx, 0x08C46DACu, {member_slot, member_index, self});
            slot = word(rt, member + 0xCu);
        }
        const u32 at = word(rt, self + 8u);
        if (at != 0u) {
            ctx.gpr[2] = 0xEEEEEEEFu;
            index = entry_index(rt, self, at);
        }
    }
    tail_call(ctx, 0x08C46DACu, {slot, index, self, self});
}

// --- 0x08C26B8C / 0x08C3A0A8 ---

// --- 0x08842604 / 0x08842704 / 0x08842804 ---

// --- 0x08856EF8 / 0x08856FF8 / 0x088570F8 / 0x088572F8 ---

// --- 0x08851968 .. 0x08852188 (halfword at +0x134 / +0x136, then bytes +0x13A .. +0x142) ---

} // namespace
} // namespace new_batch_main_959
} // namespace gt::game

#define NEW959(address, name) GT_DECOMP(address, gt::game::new_batch_main_959::name, gt::ReturnKind::Word)
NEW959(0x08C48EC4u, func_08C48EC4);
