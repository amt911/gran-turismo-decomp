// Main-session batch 962: functions whose earlier drafts mismatched the original or were skipped.
// Structured C from tools.disasm; delay slots read as "before the branch / call", v0 / v1 / f0 left as the asm
// leaves them on every exit path, and every argument register the asm sets is set.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_962 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 are the callee's and $a1 is
// what the callee left there (a caller's next call can read it).
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the target (the callee's own address).
GuestResult indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
void put_half(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}

// A call through an Itanium-ABI pointer-to-member function: the low bit of `member` set means a virtual entry at
// `adjust` of the vtable of `object + (member >> 1)`, clear means the function pointer in `adjust` itself.
u32 member_target(Runtime &rt, u32 object, u32 member, u32 adjust, u32 &this_pointer) {
    this_pointer = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    if ((member & 1u) != 0u) return word(rt, word(rt, this_pointer) + adjust);
    return adjust;
}

// s0-s7 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// 0x088341EC (a0, a1 (unused), a2 = a count, a3 = a pointer to a member): 0x088297A8 fills the local at sp+4,
// 0x088294D0 answers an object from it and the local is released. A count of zero or less sends the object through
// 0x0885EEEC and the pair (sp, that answer) into 0x08A85B1C; otherwise the member's virtual +0x3C picks between
// 0x0885EF18 and 0x0885EF0C. v0 = the last call's answer on both paths.

// 0x0883B950 (a0 = a pointer to a member): the member word must be nonnull (0x08C9BD48 reports it). 0x08A6BF34's
// answer goes to 0x08A76F20 with that word; when it finds something the member's virtual +0xC fills the local at
// sp+4 and 0x08931014 takes it, its header (+0xC back) released through 0x08B60804 / 0x08B8542C unless it is the
// shared one; otherwise the word's virtual +0x50 answers v0/v1 directly.
void func_0883B950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = word(rt, self);
    ctx.gpr[16] = self;
    if (ctx.gpr[17] == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    const u32 tag = call(rt, ctx, 0x08A6BF34u, {self}).v0;
    const u32 found = call(rt, ctx, 0x08A76F20u, {ctx.gpr[17], tag}).v0;
    const u32 member = word(rt, self);
    ctx.gpr[16] = member;
    if (found == 0u) {
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
        indirect(rt, ctx, word(rt, word(rt, member) + 0x50u), {member});
        return;
    }
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    const u32 vtable = word(rt, member);
    indirect(rt, ctx, word(rt, vtable + 0xCu), {frame.at(4u), member});
    const u32 out = word(rt, frame.at(4u));
    const GuestResult answer = call(rt, ctx, 0x08931014u, {out});
    ctx.gpr[16] = answer.v0;
    ctx.gpr[17] = answer.v1;
    const u32 header = out - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {out - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = ctx.gpr[16];
    ctx.gpr[3] = ctx.gpr[17];
}

// 0x08845BA8 (a0, a1 (unused), a2 = a selector, a3 = a pointer to a member): a zero selector builds a local at
// sp+8 through 0x088458D0 / 0x08845798, releases it, takes 0x088940E4's word into 0x08A85B1C with the local at sp+4
// and releases that; otherwise the local at sp is built and released and the member's virtual +0x3C answer goes to
// 0x088940F4 with the object. v0 = the last call's answer.

// 0x0884FE7C (a0 = a tag): a local is built by 0x088547C4, turned into an object by 0x08854678 and released; the
// object 0x088A5D0C answers is copied (0x38 bytes, eight words at a time) into a new block from 0x08B2B5E0, which is
// registered in the global list 0x08CE2D08 with 0x08A52AB8(block, -1, 0x0884F734, 0) after the local at sp is
// released. v0 = the count at 0x08CE2CEC plus one, stored back.

// 0x0885046C (a0 = a tag): the same local pair and 0x088A5D0C lookup; when the object's byte at +0x300 is zero
// nothing else happens and v0 = 0. Otherwise a 0x18-byte block from 0x08B2B5E0 gets the six words from +0x300 and is
// registered in the global list 0x08CE2CF0 with 0x08A52AB8; v0 = the count at 0x08CE2CEC plus one, stored back.

// 0x089D04F4 (a0 = this): vtable words 0x08CC9D60 (at +0) and 0x08CC9FB8 (at +0x38) are stored; the members at
// +0x188, +0x184, +0x180, +0x17C and +0x154 are released; the two 12-byte records at +0x16C and +0x160 go through
// 0x08C02614 and their allocation (0x08A5BC54, byte count from words +8 and +0); the word +0x150's header is
// released (0x08B60804 / 0x08B8542C) and 0x08995714(this) finishes. v0 = its answer.
void func_089D04F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = self;
    ctx.gpr[18] = self + 0x160u;
    put(rt, self, 0x08CC9D60u);
    ctx.gpr[2] = 0x08CC9D60u;
    put(rt, self + 0x38u, 0x08CC9FB8u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x188u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x184u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x180u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x17Cu});
    if (self + 0x160u != 0u && self + 0x160u != self + 0x178u) {
        for (u32 record = self + 0x178u - 0xCu;; record -= 0xCu) {
            call(rt, ctx, 0x08C02614u, {word(rt, record), word(rt, record + 4u), frame.at(1u)});
            const u32 begin = word(rt, record);
            const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, record + 8u) - begin) >> 2) << 2;
            if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
            if (record == self + 0x160u) break;
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x154u});
    const u32 header = word(rt, self + 0x150u);
    const u32 object = header - 0xCu;
    if (object != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {object, frame.at(0u)});
    }
    call(rt, ctx, 0x08995714u, {self});
}

// 0x08A6DB54 (a0 = this, a1 = a pair, a3 = pointer to a member): the member's virtual +0xC fills the local at
// sp+4; the two 12-byte headers below this[+0x14] and below that answer are compared by 0x08B36170 (a nonzero answer
// replaces their difference, the smaller header passed as the fourth argument), the complement's sign bit becomes
// 0x08A97A6C's flag, the pair is released and the answer's header released (0x08B60804 / 0x08B8542C).

// 0x08A9DEE4 (a0 = this): vtable word 0x08CD48C0 stored, 0x08A9DCB0(1), the members at +0x78, +0x74 and +0x4C,
// the two header pointers at +0x48 / +0x44 (0x08B60804, then 0x08B8542C when the count ran out), +0x2C
// (0x08C2F9F0), +0x24 (0x08C2F9A4) and +0xC with the word +0x14 (0x08C301B0) released, then 0x08A5BB5C(this).

// 0x08B33790 (a0 = a parameter or zero): a guarded wait loop over 0x08C7B108(1) / 0x08C7B128(2) / 0x08C7B140(1,
// 0x08CB54E0) / 0x08C7B128(0x20) / 0x08C7B100(sp, 8) / 0x08C7A848(a0, sp+8) / 0x08C7B120 / 0x08C7B128(4), with the
// flag at 0x08D69210 and the counter at 0x08D6920C. A counter that was not 1 answers the relocated `lui`'s own value
// (0x08D70000); a missing a0 when the event bit 0x10 is set answers 0x10; the end of the loop answers 0.
void func_08B33790(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x80u);
    const u32 counter = word(rt, 0x08D6920Cu) + 1u;
    put(rt, 0x08D6920Cu, counter);
    if (counter != 1u) {
        ctx.gpr[2] = lui_of(0x08D6920Cu);
        ctx.gpr[3] = counter;
        return;
    }
    for (;;) {
        if (call(rt, ctx, 0x08C7B108u, {1u}).v0 == 0u && call(rt, ctx, 0x08C7B128u, {2u}).v0 != 0u) continue;
        if (rt.memory().load8(0x08D69210u) == 0u) {
            if (call(rt, ctx, 0x08C7B140u, {1u, 0x08CB54E0u}).v0 != 0u) continue;
            rt.memory().store8(0x08D69210u, 1u);
        }
        if (call(rt, ctx, 0x08C7B128u, {0x20u}).v0 != 0u) continue;
        put(rt, frame.at(0u), 8u);
        if (call(rt, ctx, 0x08C7B100u, {frame.at(0u)}).v0 != 0u) continue;
        if ((word(rt, frame.at(4u)) & 0x10u) != 0u) {
            if (argument == 0u) {
                ctx.gpr[2] = 0x10u;
                return;
            }
            if (call(rt, ctx, 0x08C7A848u, {argument, frame.at(8u)}).v0 == 0u) {
                if (call(rt, ctx, 0x08C7B120u, {}).v0 != 0u) continue;
                ctx.gpr[2] = 0u;
                return;
            }
        }
        if (call(rt, ctx, 0x08C7B128u, {4u}).v0 != 0u) continue;
        ctx.gpr[2] = 0u;
        return;
    }
}

// 0x08B5DF40 (a0 = this, a1 = a pointer): 0x08B5DE48(this, a1); 0x08C7A888 answers a word kept at 0x08D6E134; the
// word at 0x08D6E120 is taken and replaced by a1's word (0x08B6085C); 0x08B5C4B0 builds the local at sp+4 that
// 0x08C73E84 compares with 0x08CB57CC (a difference runs 0x08B79794(0)); the local's 12-byte header is released
// (0x08B60804 / 0x08C74884), then 0x08C7A8A8 and 0x08B5C14C close. v0 = this.
void func_08B5DF40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;
    ctx.gpr[16] = pointer;
    call(rt, ctx, 0x08B5DE48u, {self, pointer});
    put(rt, 0x08D6E134u, call(rt, ctx, 0x08C7A888u, {}).v0);
    ctx.gpr[20] = word(rt, 0x08D6E120u);
    call(rt, ctx, 0x08B6085Cu, {word(rt, pointer), 1u});
    put(rt, 0x08D6E120u, word(rt, pointer));
    ctx.gpr[17] = frame.at(4u);
    call(rt, ctx, 0x08B5C4B0u, {frame.at(4u), pointer});
    if (call(rt, ctx, 0x08C73E84u, {frame.at(4u), 0x08CB57CCu}).v0 != 0u) call(rt, ctx, 0x08B79794u, {0u, word(rt, frame.at(4u))});
    const u32 object = word(rt, frame.at(4u));
    ctx.gpr[16] = object - 0xCu;
    if (object - 0xCu != 0x08D77498u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08C74884u, {object - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E134u)});
    call(rt, ctx, 0x08B5C14Cu, {self, ctx.gpr[20]});
    ctx.gpr[2] = self;
}

// 0x08BD32F8 (a0 = destination state, a1 = first halfword, a2 = end halfword, a3 = a 5-word record): for every
// halfword of a1..a2, 0x089063A8 tests it against the record's third and second words; on a match 0x08BD32A8 looks
// it up, the float at record[+0xC]'s +0x30 + 48 * code + 4 is read (0x08906304) and 0x08AF2978 gets it with the
// record's first word and the lookup. The five words are then copied into the destination. v0 = the destination,
// v1 = the record's first word.

// 0x08BDD558 (a0 = this): vtable word 0x08CC5FC0 stored; the three objects at +0x2BC, +0x290, +0x264 and the three
// at +0x238, +0x20C, +0x1E0 are released through their vtable's first entry; the vtable word 0x08CC6130 is stored at
// ten offsets, 0x08925F98(this) runs and 0x08B64654(this) is the tail.
void func_08BDD558(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[20] = self + 0x264u;
        ctx.gpr[16] = self;
        put(rt, self, 0x08CC5FC0u);
        ctx.gpr[2] = 0x08CC5FC0u;
        ctx.gpr[17] = self + 0x2E8u;
        if (self + 0x264u != 0u && self + 0x264u != self + 0x2E8u) {
            u32 object = self + 0x2BCu;
            for (unsigned index = 0u; index != 3u; ++index) {
                const u32 vtable = word(rt, object);
                ctx.gpr[2] = vtable;
                call(rt, ctx, word(rt, vtable), {object});
                object -= 0x2Cu;
            }
        }
        if (self + 0x1E0u != 0u && self + 0x1E0u != self + 0x264u) {
            u32 object = self + 0x238u;
            for (unsigned index = 0u; index != 3u; ++index) {
                const u32 vtable = word(rt, object);
                ctx.gpr[2] = vtable;
                call(rt, ctx, word(rt, vtable), {object});
                object -= 0x2Cu;
            }
        }
        const u32 vtable = 0x08CC6130u;
        put(rt, self + 0x10u, vtable);
        put(rt, self + 0x1A0u, vtable);
        put(rt, self + 0x174u, vtable);
        put(rt, self + 0x144u, vtable);
        put(rt, self + 0x118u, vtable);
        put(rt, self + 0xECu, vtable);
        put(rt, self + 0xC0u, vtable);
        put(rt, self + 0x94u, vtable);
        put(rt, self + 0x68u, vtable);
        put(rt, self + 0x3Cu, vtable);
        call(rt, ctx, 0x08925F98u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// 0x08BE5CB8 (a0 = state, a1 = destination records, a2 = source records): (a0[1] - a2) / 0x40 records are copied
// (word +4, +8, five floats +0xC..+0x1C, then the two 16-byte blocks at +0x20 / +0x30 through 0x089FB570);
// 0x08BE5988 then finishes with a0[1] and sp, a0[1] drops by (a2 - a1) & ~0x3F and v0 = the destination.

// The paired-object builder of 0x08C0C0E4 / 0x08C0C8F4 / 0x08C15B68 / 0x08C27344 / 0x08C27B50 / 0x08C2D27C /
// 0x08C2F6A4: 0x08A69B3C builds the local at sp+8 out of the tag, a 0x24-byte object comes from 0x08A5BC20 and its
// constructor gets the local, the vtable word is stored, the four words go to +0x14..+0x20, 0x08A69D68 destroys the
// local, 0x08A5D414 wraps the object in the local at sp+4, 0x08A7C5C8(this, it) runs and that local is released.
void make_paired_object(Runtime &rt, AllegrexContext &ctx, u32 source, u32 constructor, u32 vtable) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[16] = frame.at(8u);
    ctx.gpr[23] = self;
    ctx.gpr[20] = frame.at(4u);
    ctx.gpr[18] = word(rt, ctx.gpr[6]);
    ctx.gpr[19] = word(rt, ctx.gpr[6] + 4u);
    ctx.gpr[22] = word(rt, source);
    ctx.gpr[21] = word(rt, source + 4u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u}).v0;
    ctx.gpr[17] = object;
    call(rt, ctx, constructor, {object, frame.at(8u)});
    put(rt, object, vtable);
    put(rt, object + 0x14u, ctx.gpr[18]);
    put(rt, object + 0x18u, ctx.gpr[19]);
    put(rt, object + 0x1Cu, ctx.gpr[22]);
    put(rt, object + 0x20u, ctx.gpr[21]);
    call(rt, ctx, 0x08A69D68u, {frame.at(8u), ctx.gpr[18]});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08C0C0E4(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, ctx.gpr[8], 0x08A98220u, 0x08CCFC48u);
}
void func_08C27344(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, ctx.gpr[7], 0x08A80214u, 0x08CD3F18u);
}
void func_08C27B50(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, ctx.gpr[7], 0x08A80214u, 0x08CD3DB0u);
}

// 0x08C10A58 (a0 = this, a1 = tag, a2 = pointer to the holder, t0 = argument): 0x08AA2A30(t0) answers a value; two
// Itanium pointer-to-member calls run on the holder's object (members at this + 0x18 / + 0x14 and this + 0x20 /
// + 0x1C, the second with the first answer as its first argument); 0x0896418C builds the local at sp+0x10 from the
// second answer, the word +0x10 of that answer goes to sp+0x20, 0x08BEFE64 builds the value from the local at sp and
// the local is released.

// 0x08C268C0 (a0 = this, a1 = a tag, a2 = pointer to the holder, t0 = argument): 0x08A76ABC builds the local at
// sp+8 from the argument; two pointer-to-member calls run (members at this + 0x18 / + 0x14 and + 0x20 / + 0x1C), the
// second writing into sp and taking sp+8 as its third argument; 0x08BF7C60 builds the value at sp+4 from sp and the
// three locals are released.
void func_08C268C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = frame.at(8u);
    ctx.gpr[19] = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = ctx.gpr[6];
    call(rt, ctx, 0x08A76ABCu, {frame.at(8u), ctx.gpr[8]});
    const u32 object = word(rt, ctx.gpr[16]);
    const u32 member0 = word(rt, self + 0x18u);
    const u32 adjust0 = word(rt, self + 0x14u);
    u32 this_pointer = 0u;
    const u32 target0 = member_target(rt, object, member0, adjust0, this_pointer);
    if ((member0 & 1u) != 0u) ctx.gpr[2] = word(rt, this_pointer) + adjust0;
    call(rt, ctx, target0, {this_pointer, member0, adjust0, target0});
    const u32 first = ctx.gpr[2];
    const u32 member1 = word(rt, self + 0x20u);
    const u32 adjust1 = word(rt, self + 0x1Cu);
    const u32 target1 = member_target(rt, first, member1, adjust1, this_pointer);
    indirect(rt, ctx, target1, {frame.at(0u), this_pointer, frame.at(8u)});
    ctx.gpr[16] = frame.at(4u);
    call(rt, ctx, 0x08BF7C60u, {frame.at(4u), frame.at(0u)});
    if (ctx.gpr[19] != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[19], word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}

} // namespace
} // namespace new_batch_main_962
} // namespace gt::game

#define NEW962(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_962::name, gt::ReturnKind::kind)
NEW962(0x0883B950u, func_0883B950, Word);
NEW962(0x089D04F4u, func_089D04F4, Word);
NEW962(0x08B33790u, func_08B33790, Word);
NEW962(0x08B5DF40u, func_08B5DF40, Word);
NEW962(0x08BDD558u, func_08BDD558, Word);
NEW962(0x08C0C0E4u, func_08C0C0E4, Word);
NEW962(0x08C268C0u, func_08C268C0, Word);
NEW962(0x08C27344u, func_08C27344, Word);
NEW962(0x08C27B50u, func_08C27B50, Word);
