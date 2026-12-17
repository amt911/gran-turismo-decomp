// New batch main 177: 27 functions the extra seeds made emittable, hand-written as structured C from `tools.disasm`
// (named locals; `G[n]` only at the call boundary, every callee scratch register set where the asm sets it and `v0`
// left as the asm leaves it on every path). Every function here was drafted once and never compared, so the batch
// also writes the input shapes the synthetic generator needs (one line per address that dereferences an argument
// register or a global; see /tmp/claude-1000/shapes_main177.txt):
//  - the object reporters 08AA22BC / 08AA2494 and the five 08AA35xx / 08AA37D4 / 08AA3Cxx: a holder's object answers
//    through vtable slot 0x54 (0x3C for 08AA2494), the answer is transformed by 0x08B66524 and friends (float) or
//    reported as a word, built into a stack temporary and handed to the caller's holder;
//  - the boxed-value reporters 0896DCD4 / 089740A4 / 089C3A14 / 089FDC8C / 089FFCDC: a constructor fills a stack
//    temporary, one build call reports a word / float field of the object it leaves there, then 0x08A5BAD8 /
//    0x08A5B9EC finish;
//  - the rest are single-purpose leaves: start-up sequences, table lookups and teardown chains.
// No names: none of these has evidence. Skipped (as in the earlier drafts): 0x08B7B34C and 0x08B17104 (a longjmp and
// its constructor: they reload s0-s7 / sp / fp / ra out of a saved block) and 0x08B54104 (a VFPU ray computation).
// Audits: `tools.sp_loads` lists the six `lw s0, 0x0/0x4($sp)` of the reporters — they are not saves being reloaded,
// they read the object a constructor just left on the stack, modelled by `word(rt, object_slot)`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_177 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee are what the next instruction sees (the harness compares v0 only for a "Word" function, but
// a callee reads the registers a caller leaves, so the local state has to match too).
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// `jalr` through a register that is not v0: the callee starts with whatever v0 the caller already holds.
inline u32 call_through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments);
}
// `lw v0, slot(vtable); jalr v0` on an object: v1 = the table, v0 = the slot (the callee starts with v0 = its own
// address, which a virtual that never writes v0 returns).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                                std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments, {});
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- the object reporters ---

enum class Report { Word, Float };

// a1 = a holder whose first word is the object (reported through 0x08A5BB7C(message) when null); slot `slot` of the
// object's vtable answers, the answer is built into a stack temporary by 0x08A85B1C (word, a1) or 0x08A87EEC (float,
// $f12) and handed to `out` by `finish`, then the temporary is released; the asm leaves v0 = out.
void report_holder(Runtime &rt, AllegrexContext &ctx, u32 slot, Report reported, u32 message, u32 finish) {
    const u32 out = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = out;
    const u32 holder = word(rt, ctx.gpr[5]);
    ctx.gpr[16] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult answer = call_virtual(rt, ctx, holder, slot, {holder});
    if (reported == Report::Float) {
        call_setf(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {answer.f0});
    } else {
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), answer.v0});
    }
    call_set(rt, ctx, finish, {out, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = out;
}

// a2 = a holder whose first word is the object (reported through 0x08A5BB7C(0x08CB2BB8) when null); vtable slot 0x54
// answers a float, the `transform` function (0x08B66524 and friends) takes it in $f12 and answers in $f0, that answer
// is reported by 0x08A87EEC into a stack temporary, copied to `out` when out is not the temporary itself and the
// temporary is released; v0 is the last call's answer, as in the asm.
void report_transformed_float(Runtime &rt, AllegrexContext &ctx, u32 transform) {
    const u32 out = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = out;
    const u32 holder = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2BB8u});
    const GuestResult answer = call_virtual(rt, ctx, holder, 0x54u, {holder});
    ctx.fpr[12] = answer.f0;  // the transform call's delay slot
    const GuestResult transformed = call_setf(rt, ctx, transform, {}, {answer.f0});
    call_setf(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {transformed.f0});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- the boxed-value reporters ---

enum class Reported { Word, Float };

// A constructor (`constructor`) fills a stack temporary; the object it leaves there (`object_below`: at sp, its value
// at sp+4; otherwise at sp+4, its value at sp) is reported through 0x08A85B1C (word) or 0x08A87EEC (float, the field at
// `offset`); a null object goes through 0x08A5BB7C(error_text). The value is moved into the caller's holder unless
// the holder is the temporary itself (0x08A5BAD8) and both temporaries are released (0x08A5B9EC), the value first.
void report_value(Runtime &rt, AllegrexContext &ctx, u32 constructor, u32 error_text, Reported reported, u32 offset,
                  bool object_below) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call_set(rt, ctx, constructor, {object_slot});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {error_text});
    if (reported == Reported::Word) {
        call_set(rt, ctx, 0x08A85B1Cu, {value_slot, word(rt, object + offset)});
    } else {
        call_setf(rt, ctx, 0x08A87EECu, {value_slot}, {float_at(rt, object + offset)});
    }
    if (holder != value_slot) call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value_slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {value_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {object_slot});
}

// 0x08AA22BC (a0 = out, a1 = a holder): slot 0x54 of the holder's object answers a float, reported through
// 0x08A87EEC and handed to out by 0x08A76ABC; v0 = out.

// 0x08AA2494 (a0 = out, a1 = a holder): slot 0x3C answers a word, reported through 0x08A85B1C and handed to out by
// 0x08A76ABC; v0 = out.

// 0x08B2DEE4: 0x08C7B008(sp) and 0x08C7B010(sp+0x10, sp+8) gate the body — a nonzero answer either time returns -1 in
// v0 and v1; 0x08C7B000(sp, sp+8) runs in between and 0x08B2DE94(sp+0x10) finishes, its 64-bit answer returned.

// 0x08B62498 (a0 = a block + 0x50, a1 / a2 = two words): fills the exception record at a0 - 0x50 (vtable 0x08B62450 at
// +0x38, the two words, the globals 0x08CE0E08 / 0x08CE0E54 and the constants 0x432B2B00 / 0x474E5543 at +0x30), then
// calls 0x08B758A4(record + 0x30, a1, a2, record), 0x08B62198(record + 0x30) and 0x08B6459C(). The last one does not
// return: the original has no epilogue.

// 0x0885E940 (a0 = this): ten steps on the object's word + 0x5AC, each `setter` taking the previous `getter`'s answer
// in a0, then 0x08866FA8(*(this)) finishes: 0x088D6E9C(*(this)[0x5AC]), 0x088CBFD4, 0x088CBE6C(v0), 0x088CA548,
// 0x088C9780(v0), 0x08916474, 0x08916194(v0), 0x088C7F64, 0x088C78B4(v0), 0x08B1C47C. The calls whose a0 the asm does
// not set pass the previous answer, the closest model of a scratch register the harness does not replay.
void func_0885E940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    u32 last = word(rt, word(rt, self) + 0x5ACu);
    call_set(rt, ctx, 0x088D6E9Cu, {last});
    last = call_set(rt, ctx, 0x088CBFD4u, {last});
    call_set(rt, ctx, 0x088CBE6Cu, {last});
    last = call_set(rt, ctx, 0x088CA548u, {last});
    call_set(rt, ctx, 0x088C9780u, {last});
    last = call_set(rt, ctx, 0x08916474u, {last});
    call_set(rt, ctx, 0x08916194u, {last});
    last = call_set(rt, ctx, 0x088C7F64u, {last});
    call_set(rt, ctx, 0x088C78B4u, {last});
    call_set(rt, ctx, 0x08B1C47Cu, {last});
    tail_call(ctx, 0x08866FA8u, {word(rt, self)});
}

// 0x08AC2BD8: the three registered static teardown slots (0x08CFFCA8, 0x08CFFCA4, 0x08CFFCA0). The first one's
// function pointer (with its word +4 in a0) runs; when the second is set 0x08AC2BAC(second) finishes (a tail call);
// otherwise the third object's vtable slot 0x58 finishes (with the object in a0).

// 0x08B75204 (a0 = table, a1 = state): 0x08B7450C(table) runs first; the index at state + 0x9BC, while it is below
// 0x133 and the byte table 0x08D72BB4 selects kind 4, picks an entry of the table (a0 + index * 4) whose low bit is
// cleared and stored both in it and at table + 0x4D0; every other index goes on in 0x08B77B04, which does not return.

// 0x08805C70: the start-up sequence 0x08B2DBF0(0x14D), FPU control 31 cleared, then 0x08AD0974, 0x08AD0900,
// 0x08B33218, 0x08AD08A4, 0x08AD0820, 0x08B2DD2C, 0x08B33688, 0x08B34060, 0x08AD083C, 0x08B0EBF0 and 0x08AB9B04;
// 0x08B1F178 finishes (a tail call). The calls after the first do not set a0, so they keep the value 0x14D the caller
// put there.
void func_08805C70(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B2DBF0u, {0x14Du});
    ctx.fcr31 = 0u;  // ctc1 $v1, $31 with $v1 = 0
    call_set(rt, ctx, 0x08AD0974u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08AD0900u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08B33218u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08AD08A4u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08AD0820u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08B2DD2Cu, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08B33688u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08B34060u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08AD083Cu, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08B0EBF0u, {ctx.gpr[4]});
    call_set(rt, ctx, 0x08AB9B04u, {ctx.gpr[4]});
    tail_call(ctx, 0x08B1F178u, {ctx.gpr[4]});
}

// 0x08AA3568 (a0 = out, a2 = a holder): slot 0x54 of the holder's object answers a float, 0x08B66524 transforms it
// ($f12), 0x08A87EEC reports the answer into a stack temporary, 0x08A5BAD8 copies it to out (unless out is the
// temporary) and 0x08A5B9EC releases it; v0 is the last call's answer.

// 0x08AA3758: the same as 0x08AA3568 with 0x08B66D54 in place of 0x08B66524.

// 0x08AA37D4: the same as 0x08AA3568 with 0x08B65F0C in place of 0x08B66524.

// 0x08AA3CD8: the same as 0x08AA3568 with 0x08B6759C in place of 0x08B66524.

// 0x08AA3E4C: the same as 0x08AA3568 with 0x08B664A0 in place of 0x08B66524.

// 0x08B33218: 0x08C7ABE8(1) and 0x08C7ABF8(0) run, then the one-time block at 0x08D691D8: when its word +8 is zero,
// the record {0x08B33534, &block} is built at sp, its byte +0xC is cleared, 0x08B2E314(3, 0), 0x08B2E134(answer) and
// 0x08B1BA54(&block, answer) run (the answer is kept at +8) and 0x08B2E214(answer) finishes.

// 0x08B5D6B0 (a0 = out, a1 = state, a2 = a value): the index 0x08B5C2B0(value) must stay below the count at state + 8
// minus one and select a nonzero entry of the table at *(state + 4); 0x08B5D3DC(out, value, entry) finishes (a tail
// call). Every invalid index goes on in 0x08B5AFDC(0x08CB57AC), which does not return.

// 0x08864A74 (a0 = object): a teardown — 0x088D9B1C on the word at +0x5AC of the object's first word with a1 = 1,
// then four calls on the object, then 0x0885F428 on it (a tail call).

// 0x0889D6B8 (a0 = object, a1 = argument): calls every (function, argument) pair of the 8-byte entries of the array at
// +0x28 of the object a0 points at — the count at +0x30 is re-read after each call and the array base too — then
// 0x08B3457C on it (a tail call).

// 0x08918068 (a0 = array of 4-byte entries, a1 = index): the entry at a0 + a1 * 4 + 8 is looked up twice through
// 0x089277BC (a1 = the entry's address the first time, 0 after). When the first lookup answers 0 and the object
// 0x08918040(array, 0) returns has a null word at +0x9C the answer is 1; otherwise the answer is 1 only when the second
// lookup answers 0 and 0x0891FF94(entry) answers non-zero.
void func_08918068(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = ctx.gpr[4];
    const u32 address = array + (ctx.gpr[5] << 2u);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = array;
    const u32 entry = word(rt, address + 8u);
    ctx.gpr[17] = entry;
    u32 result = 0u;
    if (call_set(rt, ctx, 0x089277BCu, {entry, address}) == 0u) {
        const u32 found = call_set(rt, ctx, 0x08918040u, {array, 0u});
        if (word(rt, found + 0x9Cu) == 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
    }
    if (call_set(rt, ctx, 0x089277BCu, {entry, 0u}) == 0u) {
        if (call_set(rt, ctx, 0x0891FF94u, {entry, 0u}) != 0u) result = 1u;
    }
    ctx.gpr[2] = result;
}

// 0x0896DCD4 (a0 = the caller's holder): 0x08969244 builds the object at sp + 4, its word at +0x8C is reported as a
// word, the value is moved to the holder unless it is the temporary, and both temporaries are released.

// 0x089740A4: the same shape as 0x0896DCD4 with 0x08973EF8, 0x08CA2BF0 and the word at +0x18.

// 0x08991E44 (a0 = object): releases the chain the object's word at +0x84 heads (each node through the virtual at
// +0x19C of its own vtable, the next one at its +0x54), then asks the object's virtual at +0x1A4 and stores the word at
// +0x10 of the object's +0x78 area when it answered non-zero, the word at (+0x78)+0xC otherwise, into +0x9C.

// 0x089B22A4 (a0 = object, a1 = value): 0x089AB800 on the object, then three calls on the pair (+0x30, +0x18) — the
// value goes into the second one as a3 with a2 = 0 — then 0x089AB8A8 on the object (a tail call).
void func_089B22A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 second_area = self + 0x18u;
    const u32 first_area = self + 0x30u;
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x089AB800u, {self});
    call_set(rt, ctx, 0x089B14F0u, {self, first_area, second_area});
    call_set(rt, ctx, 0x089B1874u, {self, first_area, 0u, value});
    call_set(rt, ctx, 0x089AFA10u, {self, first_area, second_area});
    tail_call(ctx, 0x089AB8A8u, {self});
}

// 0x089C3A14: the same shape as 0x0896DCD4 with 0x089C39D4, 0x08CA62A0 and the float at +0x28 (0x08A87EEC).

// 0x089C5680 (a0 = object, a1 = value): builds a value at sp (0x08A12E38), passes it to the virtual at +0x1C of the
// object it holds (with a1 = value), reports the pair through 0x089C160C(object, sp), releases sp; v0 = a0.

// 0x089FDC8C: the same shape as 0x0896DCD4 with 0x089FDB7C, 0x08CA8818 and the word at +0x14, but the object is
// built at sp and the value at sp + 4 (that temporary is the one released first).

// 0x089FFCDC: the same shape as 0x0896DCD4 with 0x089FF65C, 0x08CA8A30 and the word at +0x80.

// 0x08A1369C (a0 = object, a1 = state): locks the object's +0x10 area with 0x08B34888; the state is stored into +0xC —
// always, unless it is 2 and one of the bytes at +0x40 and +0x41 is set — and v0 = 1 only when it was stored; unlock
// with 0x08B34B24.
} // namespace
} // namespace new_batch_main_177
} // namespace gt::game

#define NEWMAIN177(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_177::name, gt::ReturnKind::kind)
NEWMAIN177(0x08805C70u, func_08805C70, Word);
NEWMAIN177(0x0885E940u, func_0885E940, Word);
NEWMAIN177(0x08918068u, func_08918068, Word);
NEWMAIN177(0x089B22A4u, func_089B22A4, Word);
