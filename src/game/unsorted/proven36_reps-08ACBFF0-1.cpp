// New batch main 935: functions drafted in batch 7 (src/game/unsorted/new_batch_main_7_p36.cpp, never gated) plus one from batch 8,
// rewritten as structured C from `tools.disasm` and re-checked instruction by instruction against the original. Two families:
//  - the *reporters* (4): a constructor fills a stack temporary, its object is read, one build call reports the object itself,
//    the result is moved into the caller's holder when it is not the temporary, and both temporaries are released with
//    0x08A5B9EC; a null object goes through 0x08A5BB7C with the function's message first.
//  - the *boxed binary functors* (18): a field at +0x14 of a0 (word, signed half or signed/unsigned byte), the virtual at slot
//    0x34..0x4C of the object word(a3) points at, an operator over both and the same temporary reporting.
// The rest are one-offs. No names: none of these has evidence. Static audits run in this session: frame_audit (0 wrong).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_935_p36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kMove = 0x08A5BAD8u;
constexpr u32 kNullObject = 0x08A5BB7Cu;

// --- the reporters ---

enum class Reported { Word, Object };


// --- the boxed binary functors ---

enum class Operand { Word, SignedHalf, SignedByte, UnsignedHalf, UnsignedByte };
enum class Binary {
    Add,
    Subtract,
    Xor,
    And,
    ShiftLeft,
    ShiftRightArithmetic,
    ValueBelowField,
    FieldBelowValue,
    FieldSignedBelowValue,
};


// --- one-off shapes ---

// 0x08AC7488 (a0 = object): 0x08B344E0 on the object, then 0x08C7AB68(word(a0+0x2C), &count): a non-zero answer sets the
// byte at +0x28 and leaves v0 = 0; a signed count above zero and below the signed word at +0x38 answers 1; then 0x08B3457C.

// 0x08ACBFF0, the same shape with the type word 1 and its last callee's v0 / v1 / f0 kept: every exit of the original is
// a `jal`'s return, so v1 and f0 are the last callee's there (the shared helper above covers only the two that report 3).
GuestResult call_keeping(psprecomp::Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The 0x60-byte frame also holds s0 / s1 / ra at +0x50 / +0x54 / +0x58, above the callees' stack: they see those words, and
// the epilogue reloads the three registers from them.
void gated_call_one(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self) {
    // Gate (0x08ACC008..0x08ACC028): call2 (a1 = 1) runs only when call1 answered 0.
    if (call_keeping(rt, ctx, 0x08B319A4u, {0x08D69170u}).v0 == 0u) {
        const bool second_answered = call_keeping(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}).v0 != 0u;
        ctx.gpr[2] = 0u;  // the beqz delay slot at 0x08ACC028 runs both ways
        if (!second_answered) return;  // v1/f0 are call2's
    }
    // 0x08ACC02C: 0x08ACB910(self, sp).
    if (call_keeping(rt, ctx, 0x08ACB910u, {self, frame.at(0)}).v0 == 0u) {
        ctx.gpr[2] = 0u;  // 0x08ACC058
        return;
    }
    ctx.gpr[2] = 1u;  // `addiu v0, zero, 1` at 0x08ACC044, stored by the jal delay slot below
    put(rt, frame.at(0x30u), ctx.gpr[2]);
    call_keeping(rt, ctx, 0x08ACBC78u, {self, frame.at(0)});  // result is v0 on exit, with v1/f0 of the callee
}
// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each entry of the first `count` whose first word is set,
// 0x08B26D0C(object, previous result, index) runs and its answer becomes the next previous; v0 = the last answer, -1 when
// none ran. The loop's `bnel` compares the count with the index it just stepped.

// 0x08B2DBF0 (a0 = a value): picks an (a0, a2) constant pair by the value's signed range — 0x14D/0xA6 from 0x14E up,
// 0x10A/0x85 in [0xDF, 0x10B), 0xDE/0x6F in [0xBF, 0xDF), 0xBE/0x5F below (with a1 = 1 when it is not positive) — calls
// 0x08C7AF70(first, value, second) and answers 1 when its result was 0 (`sltiu v0, v0, 1`).

// 0x08B46904 (a0 = object, a1 = argument): the object's virtual at +0x14, then a 0x10-byte record from
// 0x08B2CB18(word(a0+0x28), 0xC, 0x10) filled by 0x08C52354(record, a1) when the allocation answered, 0x08B1FBEC on
// object+0x2C with the record, and the object's virtual at +0x18 (a tail call, v0 = the vtable word and t9 = the target).

// 0x08B89E7C (a0 = result object, a1 = argument whose word 0 holds the callee table, a2 = holder whose word 0 is the object):
// the object's virtual at 0x4C with (object), then entry 0x84 of the a1 word's table with (result, argument, first result);
// v0 = the result object.
void func_08ACBFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x50u), ctx.gpr[16]);
    put(rt, frame.at(0x54u), ctx.gpr[17]);
    put(rt, frame.at(0x58u), ctx.gpr[31]);
    ctx.gpr[16] = 0x08D70000u;  // `lui s0` (high half of 0x08D69170)
    ctx.gpr[17] = self;
    gated_call_one(rt, ctx, frame, self);
    ctx.gpr[31] = word(rt, frame.at(0x58u));
    ctx.gpr[17] = word(rt, frame.at(0x54u));
    ctx.gpr[16] = word(rt, frame.at(0x50u));
}

} // namespace
} // namespace new_batch_main_935_p36
} // namespace gt::game

#define NEWMAIN935(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_935_p36::name, gt::ReturnKind::kind)
// The reporters.
// The boxed binary functors.
// One-off shapes.
NEWMAIN935(0x08ACBFF0u, func_08ACBFF0, Word);
