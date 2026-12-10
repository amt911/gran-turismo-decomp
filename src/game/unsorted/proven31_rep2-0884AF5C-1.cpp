// New batch main 964: two families of C++ pointer-to-member / property thunks, hand-written from tools.disasm.
// The 0x08C03..0x08C37 ones are one and the same 268-byte body (six instantiations): a call through a pointer to
// member (token at +0x18, base word through a1, adjustment at +0x14), a second one on its answer, then the temporary
// at sp+4 is released. The 0x0884.. ones are the 272-byte property get/set thunks: a temporary is built and converted,
// then either the member's virtual +0x3C answer goes to a `set` thunk together with the converted value, or the
// converted value is stringified into a0's string. The old drafts are the starting point (batch 17 / 18); what the
// asm fixes here: 0x08849F6C passes `answer != 0` (sltu) as the second argument, not the answer itself.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_964_p31 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose $a1 (and $v1) a later call reads: the original leaves $a1 as the callee left it.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// s0-s7 and fp are callee-saved: the body sets them where the original sets them and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// --- 0x08C038E4, 0x08C05EC0, 0x08C06220, 0x08C07C6C, 0x08C09090, 0x08C37434 (identical bodies) ----------------
// a0 = an object, a1 = a holder whose word 0 is the base, a2 = a value. The token at +0x18 picks the form of the first
// pointer-to-member call: odd -> `*(base + (token >> 1))` is a vtable-ish word, and the function is
// `*(word(that) + word(a0 + 0x14))`; even -> the function is `word(a0 + 0x14)` itself. The `this` is
// `base + (token >> 1)` either way. The answer is kept in s3 and the token at +0x28 repeats the game for the second
// call, whose function is `word(a0 + 0x24)` when even. A temporary is built at sp+4 from a2 with 0x08BE9070 and the
// second call gets (answer + (token >> 1), temporary). Then the temporary's shared block (data - 0xC) is released:
// the singleton 0x08D74FD0 comes back as v0, otherwise 0x08B60804(data - 4, -1) decides and, when that is not
// positive, 0x08B8542C(block, sp) frees it.
void member_call_then_release(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[20] = value;  // s4
    ctx.gpr[16] = self;   // s0
    const u32 token = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 adjustment = word(rt, self + 0x14u);
    const u32 shifted = static_cast<u32>(static_cast<s32>(token) >> 1);
    const u32 this_argument = base + shifted;
    const u32 target =
        (token & 1u) != 0u ? word(rt, word(rt, this_argument) + adjustment) : adjustment;
    // `jalr v0`: the callee starts with v0 = its own address, so call_indirect, not call.
    const u32 first = call_indirect(rt, ctx, target, {this_argument, base, adjustment, token});
    ctx.gpr[19] = first;  // s3
    const u32 next_token = word(rt, self + 0x28u);
    ctx.gpr[17] = next_token;  // s1
    const u32 next_shifted = static_cast<u32>(static_cast<s32>(next_token) >> 1);
    const u32 next_target = (next_token & 1u) != 0u
                                ? word(rt, word(rt, first + next_shifted) + word(rt, self + 0x24u))
                                : word(rt, self + 0x24u);
    ctx.gpr[18] = next_target;  // s2
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x08BE9070u, {temporary, value});
    call(rt, ctx, next_target, {first + next_shifted, temporary});
    const u32 data = word(rt, temporary);
    const u32 block = data - 0xCu;
    if (block == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;
    } else {
        const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) > 0) {
            ctx.gpr[2] = references;
        } else {
            ctx.gpr[2] = call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
        }
    }
}

// --- 0x08849408, 0x08849628, 0x08849738, 0x08849A7C, 0x08849E5C, 0x08849F6C --------------------------------
// a0 = the output, a2 = a count, a3 = a pointer to the member object. A temporary is built at sp+8 (count > 0) or sp+4,
// converted by 0x08846E50 and released. For count > 0 the member's virtual at +0x3C answers and `first` gets
// (converted, answer [, answer != 0]); otherwise the converted value goes through `second` and its text is assigned
// into a0's string at 0x08A85B1C, then the stack string is released. v0 = the last call's answer.
void convert_member_value(Runtime &rt, AllegrexContext &ctx, u32 first_target, u32 second_target, bool pass_flag) {
    const u32 output = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 member_holder = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = member_holder;  // s2
    ctx.gpr[17] = output;         // s1
    if (count > 0) {
        const u32 slot = frame.at(8u);  // s3
        ctx.gpr[19] = slot;
        call_keep(rt, ctx, 0x08847008u, {slot, ctx.gpr[5]});
        const u32 local = word(rt, slot);  // s0
        ctx.gpr[16] = local;
        if (local == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call_keep(rt, ctx, 0x08846E50u, {local});
        ctx.gpr[17] = converted;  // s1 = v0 (the dtor call's delay slot)
        call_keep(rt, ctx, 0x08A5B9ECu, {slot});
        const u32 member = word(rt, ctx.gpr[18]);
        ctx.gpr[16] = member;
        if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member, ctx.gpr[5]});
        const u32 argument = pass_flag ? (answer != 0u ? 1u : 0u) : answer;
        call_keep(rt, ctx, first_target, {converted, argument, member});
        return;
    }
    const u32 slot = frame.at(4u);  // s2
    ctx.gpr[18] = slot;
    call_keep(rt, ctx, 0x08847008u, {slot, ctx.gpr[5]});
    const u32 local = word(rt, slot);
    ctx.gpr[16] = local;
    if (local == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call_keep(rt, ctx, 0x08846E50u, {local});
    ctx.gpr[16] = converted;  // s0 = v0
    call_keep(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 text = call_keep(rt, ctx, second_target, {converted});
    call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (ctx.gpr[17] != frame.at(0u)) call_keep(rt, ctx, 0x08A5BAD8u, {ctx.gpr[17], word(rt, frame.at(0u))});
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- 0x0884A07C .. 0x0884AC2C ------------------------------------------------------------------------------------
// a0 = the output, a2 > 0 selects "set": the converted value is handed to `set` together with the member virtual +0x3C
// answer (its truth when the thunk takes a flag); a2 <= 0 selects "get": the converted value is turned into a string at
// sp+0, a0's string is assigned from it and the temporary released. Both paths fall through the epilogue with the last
// call's v0.
void convert_and_assign(Runtime &rt, AllegrexContext &ctx, u32 set_target, u32 get_target, bool pass_flag) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 other = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = output;  // s1
    ctx.gpr[18] = other;   // s2
    if (mode > 0) {
        const u32 temporary = frame.at(8u);  // s3
        ctx.gpr[19] = temporary;
        call_keep(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
        const u32 object = word(rt, temporary);  // s0
        ctx.gpr[16] = object;
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call_keep(rt, ctx, 0x08846E50u, {object});
        ctx.gpr[17] = converted;  // s1 = v0
        call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
        const u32 target = word(rt, ctx.gpr[18]);
        ctx.gpr[16] = target;
        if (target == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 result = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target, ctx.gpr[5]});
        const u32 answer = pass_flag ? (result != 0u ? 1u : 0u) : result;
        call_keep(rt, ctx, set_target, {converted, answer});
    } else {
        const u32 temporary = frame.at(4u);  // s2
        ctx.gpr[18] = temporary;
        call_keep(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
        const u32 object = word(rt, temporary);  // s0
        ctx.gpr[16] = object;
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call_keep(rt, ctx, 0x08846E50u, {object});
        ctx.gpr[16] = converted;  // s0 = v0
        call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
        const u32 text = call_keep(rt, ctx, get_target, {converted});
        call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
        if (output != frame.at(0u)) call_keep(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}

// --- 0x0884AD3C, 0x0884AE4C, 0x0884AF5C (slot 0, 1, 2) --------------------------------------------------------
// A temporary at sp+4 is built, converted and split by 0x088D5D54 into the three halfwords at sp+8, sp+0xA and
// sp+0xC. For a2 > 0 the member's virtual at +0x3C answers, the answer replaces the halfword at `slot` and all three
// halves go to 0x088D5AC8 with the converted value; for a2 <= 0 the halfword at `slot` becomes a string, a0's string is
// assigned from it and the temporary released.
void set_three_halves(Runtime &rt, AllegrexContext &ctx, unsigned slot) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 other = ctx.gpr[7];
    u32 halves[3]{};
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(4u);  // s3
    ctx.gpr[19] = temporary;
    ctx.gpr[20] = other;                  // s4
    ctx.gpr[21] = output;                 // s5
    ctx.gpr[18] = static_cast<u32>(mode);  // s2
    call_keep(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);  // s0
    ctx.gpr[16] = object;
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call_keep(rt, ctx, 0x08846E50u, {object});
    ctx.gpr[17] = converted;  // s1
    call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 first = frame.at(8u);
    call_keep(rt, ctx, 0x088D5D54u, {converted, first, frame.at(0x0Au), frame.at(0x0Cu)});
    halves[0] = half_at(rt, first);
    halves[1] = half_at(rt, frame.at(0x0Au));
    halves[2] = half_at(rt, frame.at(0x0Cu));
    if (mode > 0) {
        const u32 target = word(rt, other);
        ctx.gpr[16] = target;
        if (target == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target}) & 0xFFFFu;
        put16(rt, first + slot * 2u, answer);  // the store sits in the call's delay slot
        halves[slot] = answer;
        call_keep(rt, ctx, 0x088D5AC8u, {converted, halves[0], halves[1], halves[2]});
    } else {
        call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), halves[slot]});
        if (output != frame.at(0u)) call_keep(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x0884AF5C is set_three_halves with slot 2, written out, because two details of its asm are not the helper's:
// the `jalr` runs with whatever $a1 the previous callee (0x088D5D54) left — the asm never writes $a1 before it, so
// call_keep carries it — and the two halfwords the final `set` call takes are read after that `jalr`
// (0x0884B004/B008), i.e. in the memory the call left behind. The `sh v0, 0xC($sp)` of the `jalr`'s answer sits in
// the delay slot of that `set` call. The prologue and epilogue keep $s0-$s5 and $ra only ($s6, $s7 and $fp it never
// writes); the saves are locals here instead of a loop over $s0-$s7, since a loop only gives the formal proof
// (tools/equiv) something to unwind.
void func_0884AF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 other = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const u32 saved_s4 = ctx.gpr[20];
    const u32 saved_s5 = ctx.gpr[21];
    const u32 temporary = frame.at(4u);  // s3
    ctx.gpr[19] = temporary;
    ctx.gpr[20] = other;                   // s4
    ctx.gpr[21] = output;                  // s5
    ctx.gpr[18] = static_cast<u32>(mode);  // s2
    call_keep(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);  // s0
    ctx.gpr[16] = object;
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call_keep(rt, ctx, 0x08846E50u, {object});
    ctx.gpr[17] = converted;  // s1
    call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 first = frame.at(8u);
    call_keep(rt, ctx, 0x088D5D54u, {converted, first, frame.at(0x0Au), frame.at(0x0Cu)});
    if (mode > 0) {
        const u32 target = word(rt, other);
        ctx.gpr[16] = target;
        if (target == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 answer =
            call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target, ctx.gpr[5]}) & 0xFFFFu;
        const u32 first_half = half_at(rt, first);             // lhu $a1, 0x8($sp), after the `jalr`
        const u32 second_half = half_at(rt, frame.at(0x0Au));  // lhu $a2, 0xA($sp)
        put16(rt, frame.at(0x0Cu), answer);                    // the `sh` sits in the next `jal`'s delay slot
        call_keep(rt, ctx, 0x088D5AC8u, {converted, first_half, second_half, answer});
    } else {
        call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), half_at(rt, frame.at(0x0Cu))});
        if (output != frame.at(0u)) call_keep(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[21] = saved_s5;
    ctx.gpr[20] = saved_s4;
    ctx.gpr[19] = saved_s3;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[16] = saved_s0;
}

} // namespace
} // namespace new_batch_main_964_p31
} // namespace gt::game

#define NEW964(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_964_p31::name, gt::ReturnKind::kind)
NEW964(0x0884AF5Cu, func_0884AF5C, Word);
