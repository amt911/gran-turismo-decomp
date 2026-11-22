// New batch, main session 547: functions whose old draft (commit 012e620) never got a useful gate run, rewritten by hand
// from `tools.disasm` as structured C (named locals, G[n] only at the call boundary). Delay slots run before the branch
// or call (a likely branch's slot only when taken), v0 is what the asm leaves on every exit path, and every argument
// register a callee reads is passed. No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_547 {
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
// A callee that leaves its answer in $f0 (and takes its arguments in $f12...): the next instruction reads f0, so the
// whole result is copied back, not just v0.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// A call through an Itanium-ABI pointer-to-member: the low bit of `member` set means the vtable entry at `adjust` of the
// object at `object + (member >> 1)`, clear means the function pointer in `adjust` itself.
u32 member_target(Runtime &rt, u32 object, u32 member, u32 adjust, u32 &this_pointer) {
    this_pointer = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    if ((member & 1u) != 0u) return word(rt, word(rt, this_pointer) + adjust);
    return adjust;
}

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i != 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i != 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// 0x08B5DF40 (a0 = this, a1 = a pointer): 0x08B5DE48(this, a1) runs, the word from 0x08C7A888 goes to the global
// 0x08D6E134, the global 0x08D6E120 is taken and replaced by a1's word (0x08B6085C), 0x08B5C4B0 builds a local that
// 0x08C73E84 compares with 0x08CB57CC (a difference releases through 0x08B79794(0)), the local's 12-byte header is
// released (0x08B60804 / 0x08C74884 unless it is the shared one) and 0x08C7A8A8 plus 0x08B5C14C close. v0 = this.

// 0x08BD32F8 (a0 = destination state, a1 = first halfword, a2 = end halfword, a3 = a five-word record): every halfword of
// a1..a2 is tested by 0x089063A8 against the record's third word and flags; when it matches, 0x08BD32A8 looks the code up,
// the float at record[3] + 0x30 + 48 * code + 4 is read (0x08906304) and 0x08AF2978 gets it with the record's first word
// and the lookup. The five words are then copied into the destination state. v0 = the destination.

// 0x08BDD558 (a0 = this): the vtable word 0x08CC5FC0 is stored, the objects at +0x2BC, +0x290 and +0x264 are released
// through their vtable's first entry, and so are the three at +0x238, +0x20C and +0x1E0 (each range guarded by its own
// null and end check); the vtable word 0x08CC6130 is stored at ten offsets, 0x08925F98(this) runs and 0x08B64654(this) is
// the tail.
void func_08BDD558(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x20u);
        const u32 first_range = self + 0x264u;
        ctx.gpr[20] = first_range;
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CC5FC0u;
        put(rt, self, 0x08CC5FC0u);
        if (first_range != 0u) {
            const u32 range_end = self + 0x2E8u;
            ctx.gpr[17] = range_end;
            if (first_range != range_end) {
                u32 object = self + 0x2BCu;
                for (unsigned i = 0u; i != 3u; ++i) {
                    call_indirect(rt, ctx, word(rt, word(rt, object)), {object});
                    object -= 0x2Cu;
                }
            }
        }
        const u32 second_range = self + 0x1E0u;
        if (second_range != 0u && second_range != first_range) {
            u32 object = self + 0x238u;
            for (unsigned i = 0u; i != 3u; ++i) {
                call_indirect(rt, ctx, word(rt, word(rt, object)), {object});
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

// 0x08BE5CB8 (a0 = this, a1 = destination records, a2 = source records): (a0[1] - a2) / 0x40 records of 0x40 bytes are
// copied field by field, the two 0x10-byte blocks at +0x20 / +0x30 through 0x089FB570; 0x08BE5988 then walks the records
// from the end of the copy to a0[1], the source array's pointer is shifted back by (a2 - a1) & ~0x3F and v0 = a1.

// 0x08C10A58 (a0 = this, a1 = a tag, a2 = a pointer to the object holder, t0 = an argument): 0x08AA2A30(t0) answers a
// value; two pointer-to-member calls run on the holder's object (the members at this + 0x18 / + 0x14 and this + 0x20 /
// + 0x1C), the second with the first answer in a1; the second answer's word +0x10 goes into a 0x20-byte local that
// 0x0896418C fills and 0x08BEFE64 turns into a value, and the two locals are released. v0 = the last release's result.

// 0x08C268C0 (a0 = this, a1 = a tag, a2 = pointer to the object holder, t0 = argument): 0x08A76ABC fills a local from the
// tag and t0; two pointer-to-member calls run, the second taking the local as a0 and the first answer's adjustment as its
// this pointer; 0x08BF7C60 then fills a second local from the first, and the three locals are released. v0 = the last
// release's result.
void func_08C268C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = frame.at(8u);
    ctx.gpr[19] = tag;
    ctx.gpr[17] = self;
    ctx.gpr[16] = ctx.gpr[6];
    call(rt, ctx, 0x08A76ABCu, {frame.at(8u), ctx.gpr[8]});
    const u32 object = word(rt, ctx.gpr[16]);
    const u32 member0 = word(rt, self + 0x18u);
    const u32 adjust0 = word(rt, self + 0x14u);
    u32 this_pointer = 0u;
    const u32 target0 = member_target(rt, object, member0, adjust0, this_pointer);
    call_indirect(rt, ctx, target0, {this_pointer, member0, adjust0, target0});
    const u32 result0 = ctx.gpr[2];
    const u32 member1 = word(rt, self + 0x20u);
    const u32 adjust1 = word(rt, self + 0x1Cu);
    const u32 target1 = member_target(rt, result0, member1, adjust1, this_pointer);
    call_indirect(rt, ctx, target1, {frame.at(0u), this_pointer, frame.at(8u)});
    const u32 local = frame.at(4u);
    ctx.gpr[16] = local;
    call(rt, ctx, 0x08BF7C60u, {local, frame.at(0u)});
    if (tag != local) call(rt, ctx, 0x08A5BAD8u, {tag, word(rt, local)});
    call(rt, ctx, 0x08A5B9ECu, {local});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}

// 0x08C794CC (a0 = this, a1 = a four-word record, a2 = a value, a3 = flags): the record's words are copied into this at
// the ABI adjustment of its second word (record[2]) and of its first word (record[3]), the word at +4 is cleared,
// 0x08C771D4 readies this + 8 with the record, 0x08C54A7C moves it in and 0x08C7835C inserts this + 8 with a2 | 8; the
// insert's answer selects 0x08C54CFC with 0 or this + adjust's word +0x14 | 4. v0 = the last call's result.

// 0x0881E9C4 (a0, a1 = a name, a2 = a selector, a3 = an argument): a local at sp+8 is built by 0x0881BD98, its object by
// 0x0881B068, and released; 0x0881BF5C fills two out words at sp+0x10 / sp+0xC. Unless both are -1, 0x0881AD9C's answer
// goes through 0x08A85B1C with the local at sp and is released; with both -1 the local at sp+4 goes to 0x08A97A6C with 0
// and is released. v0 = the last call's result.

// --- 0x088285AC and 0x088286B8 ---
// (a0 = this, a1 = unused here, a2 = a selector, a3 = an argument) With a2 clear a local at sp+0xC is built by
// 0x088248E4 and its object at +0x14 goes through `empty_first`, the answer into a local at sp+8 through
// `empty_second`, and that local is released. Otherwise a local at sp+4 is built by 0x088248E4, its object's word +0x14 is
// taken, `builder(sp, a3)` fills a local at sp, `object_maker` turns it into a value and `final_target(object, value)` gets
// it; the local at sp is released. v0 = the last release's result on the first path, final_target's on the other.
struct member_pair {
    u32 empty_first;
    u32 empty_second;
    u32 builder;
    u32 name;
    u32 object_maker;
    u32 final_target;
};

void member_pair_value(Runtime &rt, AllegrexContext &ctx, const member_pair &targets) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = self;
    ctx.gpr[17] = ctx.gpr[7];
    if (ctx.gpr[6] == 0u) {
        const u32 local_slot = frame.at(0xCu);
        ctx.gpr[17] = local_slot;
        call(rt, ctx, 0x088248E4u, {local_slot});
        const u32 local = word(rt, local_slot);
        ctx.gpr[16] = local;
        if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 field = word(rt, local + 0x14u);
        ctx.gpr[16] = field;
        call(rt, ctx, 0x08A5B9ECu, {local_slot});
        const u32 value = call(rt, ctx, targets.empty_first, {field});
        const u32 pair_slot = frame.at(8u);
        ctx.gpr[17] = pair_slot;
        call(rt, ctx, targets.empty_second, {pair_slot, value});
        if (self != pair_slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, pair_slot)});
        call(rt, ctx, 0x08A5B9ECu, {pair_slot});
        return;
    }
    const u32 local_slot = frame.at(4u);
    ctx.gpr[18] = local_slot;
    call(rt, ctx, 0x088248E4u, {local_slot});
    const u32 local = word(rt, local_slot);
    ctx.gpr[16] = local;
    if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 object = word(rt, local + 0x14u);
    ctx.gpr[18] = object;
    call(rt, ctx, 0x08A5B9ECu, {local_slot});
    call(rt, ctx, targets.builder, {frame.at(0u), ctx.gpr[17]});
    const u32 second = word(rt, frame.at(0u));
    ctx.gpr[16] = second;
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {targets.name});
    const u32 made = call(rt, ctx, targets.object_maker, {second});
    call(rt, ctx, targets.final_target, {ctx.gpr[18], made});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- the paired-object builders ---
// (a0 = this, a1 = a tag, a2 = two words, a3 or t0 = two more words) 0x08A69B3C builds a local from the tag, a 0x24-byte
// object comes from 0x08A5BC20 and its constructor (0x08A98220 / 0x08A80214) gets the local, the vtable word is stored,
// the four words go to +0x14..+0x20, 0x08A69D68 destroys the local, 0x08A5D414 wraps the object in a local,
// 0x08A7C5C8(this, that) runs and the local is released. v0 = the release's result. The original also compares a2's
// first word with the shared 0x08B867AC and zero, but every path ends with the same two stores.
void make_paired_object(Runtime &rt, AllegrexContext &ctx, bool pair_in_t0, u32 constructor, u32 vtable) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[16] = frame.at(8u);
    ctx.gpr[23] = self;
    ctx.gpr[20] = frame.at(4u);
    const u32 pair = pair_in_t0 ? ctx.gpr[8] : ctx.gpr[7];
    const u32 first = word(rt, ctx.gpr[6]);
    const u32 second = word(rt, ctx.gpr[6] + 4u);
    const u32 third = word(rt, pair);
    const u32 fourth = word(rt, pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    ctx.gpr[17] = object;
    call(rt, ctx, constructor, {object, frame.at(8u)});
    put(rt, object, vtable);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x1Cu, third);
    put(rt, object + 0x20u, fourth);
    call(rt, ctx, 0x08A69D68u, {frame.at(8u)});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

void func_08C0C0E4(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, true, 0x08A98220u, 0x08CCFC48u);
}
void func_08C27344(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, false, 0x08A80214u, 0x08CD3F18u);
}
void func_08C27B50(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, false, 0x08A80214u, 0x08CD3DB0u);
}
void func_08C39670(Runtime &rt, AllegrexContext &ctx) {
    make_paired_object(rt, ctx, false, 0x08A80214u, 0x08CD5848u);
}

} // namespace
} // namespace new_batch_main_547
} // namespace gt::game

#define NEW547(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_547::name, gt::ReturnKind::kind)
NEW547(0x08BDD558u, func_08BDD558, Word);
NEW547(0x08C0C0E4u, func_08C0C0E4, Word);
NEW547(0x08C268C0u, func_08C268C0, Word);
NEW547(0x08C27344u, func_08C27344, Word);
NEW547(0x08C27B50u, func_08C27B50, Word);
NEW547(0x08C39670u, func_08C39670, Word);
