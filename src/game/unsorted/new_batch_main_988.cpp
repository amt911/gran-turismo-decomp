// New batch main 988: functions the gate reported mismatched (or that two drafts skipped), hand-written from
// tools.disasm. Structured C only; every call boundary passes the registers the callee reads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_988 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call whose float result f0 the caller needs: the answer's v0 / v1 / f0 land in the context, as after a `jal`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The Allegrex `div` quotient, divide-by-zero and INT_MIN / -1 answers included (as the recompiled original).
u32 divide(s32 dividend, s32 divisor) {
    if (divisor == 0) return dividend >= 0 ? 0xFFFFFFFFu : 1u;
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return 0x80000000u;
    return static_cast<u32>(dividend / divisor);
}

// The 0x30-byte record copies these functions are built around: four words read, then the same four stored.
void copy_record(Runtime &rt, u32 source, u32 destination) {
    for (u32 offset = 0; offset != 0x30u; offset += 0x10u) {
        const u32 w0 = word(rt, source + offset);
        const u32 w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u);
        const u32 w3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
    }
}

// 0x0887EEF0 (a0 = object, a1 = key, a2 = text): the key goes to the two handlers behind the object's +0x74 first;
// when neither takes it, the four-character tag of the text picks the parse and store helper. v0 is the last call's
// answer, or the tag the chain compared last when nothing handled it.
void func_0887EEF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    const u32 parsed = call(rt, ctx, 0x0886A9A0u, {self, 5u});
    if (call(rt, ctx, 0x08870A38u, {word(rt, self + 0x74u) + 0x28u, key, text}) != 0u) return;
    if (call(rt, ctx, 0x08884788u, {word(rt, self + 0x74u) + 0x3Cu, key, text}) != 0u) return;
    const u32 tag = call(rt, ctx, 0x08AC2690u, {text});
    if (tag == 0x43525354u) { // "CRST"
        const u32 temporary = frame.at(0x10);
        call(rt, ctx, 0x08AC2730u, {temporary, text, 0u});
        const float value = call_result(rt, ctx, 0x08AC28E8u, {temporary}).f0;
        call(rt, ctx, 0x08AC26DCu, {temporary});
        call_result(rt, ctx, 0x08881D04u, {word(rt, self + 0x74u)}, {value});
        return;
    }
    if (tag > 0x43525354u) {
        if (tag == 0x4357484Cu) { // "CWHL"
            const u32 temporary = frame.at(0xCu);
            call(rt, ctx, 0x08AC2730u, {temporary, text, 0u});
            call(rt, ctx, 0x08AC2A8Cu, {temporary, frame.at(0x18), 0u});
            const u32 second = frame.at(8);
            call(rt, ctx, 0x08AC26DCu, {temporary});
            call(rt, ctx, 0x08AC2730u, {second, text, 1u});
            call(rt, ctx, 0x08AC2910u, {second, frame.at(0), 0u});
            call(rt, ctx, 0x08AC26DCu, {second});
            const u32 list = word(rt, frame.at(0x18));
            if (list == 0u) return;
            const u32 flag = rt.memory().load8(frame.at(0));
            call(rt, ctx, 0x08881D84u, {word(rt, self + 0x74u), list, flag});
            return;
        }
        if (tag == 0x494E544Du) { // "INMT"
            const u32 temporary = frame.at(0x14);
            call(rt, ctx, 0x08AC2730u, {temporary, text, 0u});
            const u32 value = call(rt, ctx, 0x08AC2894u, {temporary});
            call(rt, ctx, 0x08AC26DCu, {temporary});
            call(rt, ctx, 0x08881D28u, {word(rt, self + 0x74u), value});
            return;
        }
        ctx.gpr[2] = 0x494E544Du;
        return;
    }
    if (tag == 0x414E494Du) { // "ANIM"
        const u32 temporary = frame.at(0x1Cu);
        if (parsed == 0u) {
            ctx.gpr[2] = word(rt, temporary);
            return;
        }
        const u32 flags = word(rt, temporary);
        put(rt, temporary, (flags & ~0xE0u) | 0x20u);
        ctx.gpr[2] = (flags & ~0xE0u) | 0x20u;  // the callees write no v0 on this path
        call(rt, ctx, 0x0886F854u, {temporary, key, text});
        call(rt, ctx, 0x0886F894u, {parsed, temporary});
        return;
    }
    if (tag != 0x434F5341u) { // not "COSA"
        ctx.gpr[2] = 0x434F5341u;
        return;
    }
    const u32 temporary = frame.at(4);
    call(rt, ctx, 0x08AC2730u, {temporary, text, 0u});
    const float value = call_result(rt, ctx, 0x08AC28E8u, {temporary}).f0;
    call(rt, ctx, 0x08AC26DCu, {temporary});
    call_result(rt, ctx, 0x08881A5Cu, {word(rt, self + 0x74u)}, {value});
}

// 0x0884B224 (a0 = output string container; a1-a3 are the first call's leftovers): builds six strings from the
// facility reachable through the temporary at +0x18 and assigns them into the container handed at a0 (by way of a
// temporary array at +0x1C). v0 is the last destructor call's answer.

// 0x08936A00 (a0 = object, a1 = name): the index of the first of the nine names at 0x08CDDE0C for which 0x08B35FD8
// answers 0 (0 when none) is stored at +8; when it changed, every live slot reports its state through the string
// builder on the stack, indexed through the byte string at 0x08CDDEF0. v0 is the last report's answer, or +8.

// 0x0896108C (a0 = pointer vector: +0 data, +4 capacity, +8/+0xC count; a1 = element record): inserts the record in
// order of the float key at +0xC of each record it points to. v0 is the new count; the no-room paths answer the
// last pointer the shift moved (0 when the shift was skipped).

// 0x08A01C8C (a0 = field, a1 = byte flag, a2 = spacing count, f12/f13 = steps): lays the field's linked list at
// +0xF4 out on a grid, pulling each node's rectangle through 0x0896A35C and placing it with 0x0896A9C4. v0 is the
// last walk answer (0 when the list ran out, else the first 0x0896A9C4 answer).

} // namespace
} // namespace new_batch_main_988
} // namespace gt::game

#define NEW988(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_988::name, gt::ReturnKind::kind)
NEW988(0x0887EEF0u, func_0887EEF0, Word);
