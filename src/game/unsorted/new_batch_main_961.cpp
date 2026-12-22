// New batch 961 (draft): functions a previous draft got wrong or skipped, rewritten by hand from `tools.disasm` as
// structured C (named locals, `G[n]` only at the call boundary). Delay slots are read as "before the branch / call";
// `v0` ends as the asm leaves it on every exit path, the callee-saved registers carry what the original keeps in them,
// the frame is the prologue's `addiu sp, sp, -N`, and a call passes exactly the argument registers the original has
// live at that `jal` / `jalr` (the rest stay as the previous callee left them).
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_961 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose registers afterwards are the callee's: v0 / v1 / f0, and a1 as a guest callee leaves it (a
// caller's next call can read the leftover).
struct CallResult {
    u32 v0;
    u32 v1;
    float f0;
};
CallResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return {result.v0, result.v1, result.f0};
}
CallResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                            std::initializer_list<float> floats) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return {result.v0, result.v1, result.f0};
}
// A `lw v0, slot(vtable); jalr v0` call: v0 enters as the target (a callee that never writes v0 returns it).
u32 member_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments).v0;
}

u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 signed_byte_at(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 sign_extend_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }

// s0-s7, fp and f20-f22 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_gpr_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
        saved_ra_ = ctx.gpr[31];
        for (unsigned i = 0u; i < 3u; ++i) saved_fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_gpr_[i];
        ctx_.gpr[30] = saved_fp_;
        ctx_.gpr[31] = saved_ra_;
        for (unsigned i = 0u; i < 3u; ++i) ctx_.fpr[20u + i] = saved_fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_gpr_[8];
    u32 saved_fp_;
    u32 saved_ra_;
    float saved_fpr_[3];
};

// --- 0x088539E8, 0x08853AEC, 0x08853BF0, 0x08853CF4, 0x08853DF8, 0x08853EFC ---
// (a0 = the text, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object) The write path builds
// a handle at frame + 8 (0x088547C4, the string 0x08C9D3BC reports a missing one), takes the object 0x088A6608 hands
// out, and stores the virtual +0x3C answer of the holder's object in the field (0x08C9D394 reports a missing object).
// The read path does the same through 0x088A65E8 and appends the field to the text with 0x08A85B1C, then assigns the
// text over a0 (0x08A5BAD8) and releases the two handles.
void attribute_accessor(Runtime &rt, AllegrexContext &ctx, u32 field, bool half) {
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = holder;
    ctx.gpr[17] = text;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        ctx.gpr[17] = handle;
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 first = word(rt, handle);
        ctx.gpr[16] = first;
        if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        ctx.gpr[16] = call(rt, ctx, 0x08854678u, {first}).v0;
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {ctx.gpr[16]}).v0;
        ctx.gpr[17] = object;
        const u32 subject = word(rt, holder);
        ctx.gpr[16] = subject;
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 target = word(rt, word(rt, subject) + 0x3Cu);
        const u32 value = member_call(rt, ctx, target, {subject});
        if (half) {
            put_half(rt, object + field, value);
        } else {
            put_byte(rt, object + field, value);
        }
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = frame.at(4u);
    ctx.gpr[18] = handle;
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 first = word(rt, handle);
    ctx.gpr[16] = first;
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    ctx.gpr[16] = call(rt, ctx, 0x08854678u, {first}).v0;
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {ctx.gpr[16]}).v0;
    const u32 value = half ? half_u(rt, object + field) : rt.memory().load8(object + field);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    const u32 appended = word(rt, frame.at(0u));
    if (text != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {text, appended});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x0886BFC0 (a0 = this): the member at +4 plus 0x88 goes to 0x0887D4E4, two named pieces are looked up with
// 0x0886B9A4 (0x08C9F6C0 / 0x08C9F6BC with the tag 0x08C9F6B4) and released through 0x0886E088 / 0x0886EBD0,
// 0x0886BF44 gets six more names, and the state word 0x158 at the member at +4 is set to 5, asking 0x0886BC14 for
// that member when it is still zero. v0 = 5.
void func_0886BFC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = 0x08CA0000u;
    ctx.gpr[16] = self;
    call(rt, ctx, 0x0887D4E4u, {word(rt, self + 4u) + 0x88u});
    const u32 first = call(rt, ctx, 0x0886B9A4u, {self, 0x08C9F6C0u, 0x08C9F6B4u}).v0;
    if (first != 0u) call(rt, ctx, 0x0886E088u, {first});
    const u32 second = call(rt, ctx, 0x0886B9A4u, {self, 0x08C9F6BCu, 0x08C9F6B4u}).v0;
    if (second != 0u) call(rt, ctx, 0x0886EBD0u, {second});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6C4u});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6C8u});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6CCu});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6D0u});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6D4u});
    call(rt, ctx, 0x0886BF44u, {self, 0x08C9F6D8u});
    u32 member = word(rt, self + 4u);
    if (word(rt, member + 0x158u) == 0u) {
        call(rt, ctx, 0x0886BC14u, {self});
        member = word(rt, self + 4u);
    }
    put(rt, member + 0x158u, 5u);
    ctx.gpr[2] = 5u;
}

// 0x0888EA68 (a0 = this): when the byte at +0x1D4 is zero nothing happens (v0 = 0). Otherwise the four words at
// +0x1A0 (0x088A7548 then 0x08B64654, each cleared), then the 4 x 2 words from +0x1B0 (0x088978B4 then 0x08B64654,
// each cleared), then the block at +0x184 (0x08B61FC0, the pointer cleared) and the flag byte cleared.
void func_0888EA68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[21] = self;
    ctx.gpr[2] = rt.memory().load8(self + 0x1D4u);
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[19] = 4u;
    ctx.gpr[18] = 0u;
    u32 base = self;
    for (u32 i = 0u; i != 4u; ++i) {
        ctx.gpr[17] = base;
        const u32 held = word(rt, base + 0x1A0u);
        ctx.gpr[16] = held;
        if (held != 0u) {
            call(rt, ctx, 0x088A7548u, {held});
            call(rt, ctx, 0x08B64654u, {held});
            put(rt, base + 0x1A0u, 0u);
        }
        ++ctx.gpr[18];
        base += 4u;
    }
    ctx.gpr[22] = 2u;
    ctx.gpr[23] = 4u;
    ctx.gpr[19] = 0x1B0u;
    ctx.gpr[20] = 0u;
    for (u32 outer = 0u; outer != 4u; ++outer) {
        base = self + ctx.gpr[19];
        ctx.gpr[18] = 0u;
        for (u32 inner = 0u; inner != 2u; ++inner) {
            ctx.gpr[17] = base;
            const u32 held = word(rt, base);
            ctx.gpr[16] = held;
            if (held != 0u) {
                call(rt, ctx, 0x088978B4u, {held});
                call(rt, ctx, 0x08B64654u, {held});
                put(rt, base, 0u);
            }
            ++ctx.gpr[18];
            base += 4u;
        }
        ++ctx.gpr[20];
        ctx.gpr[19] += 8u;
    }
    const u32 block = word(rt, self + 0x184u);
    if (block == 0u) {
        put_byte(rt, self + 0x1D4u, 0u);
        return;
    }
    call(rt, ctx, 0x08B61FC0u, {block});
    put(rt, self + 0x184u, 0u);
    put_byte(rt, self + 0x1D4u, 0u);
}

// --- 0x0896E8F0 and 0x089ADF70 ---
// (a0 = the text) A local pair at frame + 8 is filled by `prepare`, 0x08A5BB7C reports a null one (`name`),
// `lookup` fills two floats from it, 0x08A98C1C waits for two entries, and two scaled values (0x08A87EEC) are
// released in turn before the pair's parts.
void wait_pair_value(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 name, u32 lookup, bool release_first) {
    const u32 text = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[20] = frame.at(8u);
    ctx.gpr[19] = text;
    ctx.gpr[18] = frame.at(0x14u);
    ctx.gpr[17] = frame.at(4u);
    call(rt, ctx, prepare, {frame.at(8u), ctx.gpr[5]});
    const u32 object = word(rt, frame.at(8u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {name});
    call(rt, ctx, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    if (release_first) call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0x14u), 2u});
    for (unsigned i = 0u; i != 2u; ++i) {
        const u32 slot = (i == 0u) ? frame.at(4u) : frame.at(0u);
        const u32 holder = word(rt, frame.at(0x14u));
        const float scale = float_at(rt, (i == 0u) ? frame.at(0xCu) : frame.at(0x10u));
        ctx.gpr[16] = word(rt, holder + 0x14u) + ((i == 0u) ? 0u : 4u);
        call_with_floats(rt, ctx, 0x08A87EECu, {slot}, {scale});
        if (ctx.gpr[16] != slot) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[16], word(rt, slot)});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
    if (ctx.gpr[19] != ctx.gpr[18]) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[19], word(rt, frame.at(0x14u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}


// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (the word +0x94 cleared first), the virtual
// +0x1C8 answers a count and the index at +0xA4 is walked from zero: for each step the virtual +0x1D4 answers an
// object whose three floats at +0xC..+0x14 are summed onto the float at +0x98 (also kept at +0x94), and the walk
// stops when the float at +0x90 is below the sum. v0 = that object on the early stop, 0 when the count ran out, and
// the index - 1 (stored back at +0xA4) when the index reached the count.

// --- 0x089F8D94 and 0x089F8E98 ---
// (a0 = this with the table pointer at +0xA8 and its end at +0xAC, a1 = index, a2 = value) A table of 64-byte
// records; the record's callback at `field` gets the value (`callback`). A record in `pred_state` also hands the
// value to its predecessor if the predecessor is in `cont_state`; the record and the next one must be the other way
// round (record in `cont_state`, next in `pred_state`) for the next callback to be this function's tail.
// v0 = the record's address when its state is not `cont_state`, 1 when the next record's state is not `pred_state`,
// 0 when the index reached the count, else the tail call's answer.
void record_walk(Runtime &rt, AllegrexContext &ctx, u32 callback, u32 field, u32 pred_state, u32 cont_state,
                 bool exit_with_next_state) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    u32 tail_record = 0u;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[16] = self;
        ctx.gpr[20] = self + 0xA8u;
        ctx.gpr[19] = value;
        ctx.gpr[18] = index << 6;
        ctx.gpr[17] = index;
        call(rt, ctx, callback, {word(rt, self + 0xA8u) + (index << 6) + field, value, ctx.gpr[6]});
        const u32 table = word(rt, self + 0xA8u);
        ctx.gpr[16] = table;
        if (word(rt, table + (index << 6) + 8u) == pred_state) {
            const s32 previous = static_cast<s32>(index) - 1;
            if (previous >= 0) {
                const u32 before = table + (static_cast<u32>(previous) << 6);
                if (word(rt, before + 8u) == cont_state) call(rt, ctx, callback, {before + field, value});
            }
        }
        const u32 base = word(rt, self + 0xA8u);
        ctx.gpr[16] = base;
        ctx.gpr[2] = base + (index << 6);
        if (word(rt, ctx.gpr[2] + 8u) != cont_state) return;
        const u32 count = static_cast<u32>(static_cast<s32>(word(rt, ctx.gpr[20] + 4u) - base) >> 6);
        const u32 next = index + 1u;
        if (!(static_cast<s32>(next) < static_cast<s32>(count))) {
            ctx.gpr[2] = 0u;
            return;
        }
        tail_record = base + (next << 6);
        const u32 next_state = word(rt, tail_record + 8u);
        ctx.gpr[2] = exit_with_next_state ? next_state : 1u;
        if (next_state != pred_state) return;
    }
    tail_call(ctx, callback, {tail_record + field, value});
}


// --- 0x08A6DA50 and 0x08A6DD60 ---
// (a0 = this, a1 = pair, a3 = a pointer to a member) The member is asked for two pointers through its virtual +0xC;
// the 12-byte headers below them are compared with 0x08B36170 (whose answer, when nonzero, is the difference); the
// pair gets a flag from the sign of the difference (0x08A97A6C), is released, and the second header is released
// through 0x08B60804 / 0x08B8542C unless it is the shared one (0x08D74FD0). v0 = 0x08D74FD0 or the last call's.
void compare_members(Runtime &rt, AllegrexContext &ctx, bool below_one) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = pair;
    ctx.gpr[18] = frame.at(8u);
    ctx.gpr[17] = self;
    const u32 member = word(rt, ctx.gpr[7]);
    ctx.gpr[16] = member;
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    member_call(rt, ctx, word(rt, word(rt, member) + 0xCu), {frame.at(4u), member, ctx.gpr[6], ctx.gpr[7]});
    const u32 left = word(rt, frame.at(4u));
    const u32 own = word(rt, self + 0x14u);
    const u32 lhead = word(rt, own - 0xCu);
    ctx.gpr[16] = lhead;
    const u32 right = word(rt, left);
    const u32 rhead = word(rt, right - 0xCu);
    ctx.gpr[17] = rhead;
    const u32 selected = (rhead < lhead) ? frame.at(0xCu) : frame.at(0x10u);
    put(rt, frame.at(0xCu), lhead);
    put(rt, frame.at(0x10u), rhead);
    u32 difference = lhead - rhead;
    const u32 answer = call(rt, ctx, 0x08B36170u, {own, left, word(rt, selected), selected}).v0;
    if (answer != 0u) difference = answer;
    const u32 flag = below_one ? ((static_cast<s32>(difference) < 1) ? 1u : 0u)
                               : ((static_cast<s32>(difference) > 0) ? 1u : 0u);
    ctx.gpr[18] = frame.at(8u);
    call(rt, ctx, 0x08A97A6Cu, {frame.at(8u), flag});
    if (ctx.gpr[19] != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[19], word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 header = word(rt, frame.at(4u));
    ctx.gpr[16] = header - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (header - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {header - 0xCu, frame.at(0u)});
    }
}


// 0x08AC800C (a0 = this, a1 = name, a2 = a flag byte, f12/f13/f14 = three floats): when a1 is null, v0 = 0.
// Otherwise 0x08B344E0 / 0x08B3457C guard the region, a shared object comes from 0x08B2B7D8 (0x08AC71B4 readies it),
// a 0x34-byte object comes from 0x08B7C830's owner and is initialized with the name and the three floats (0x08B7C830,
// 0x08AC75F8, 0x08AC69F4 with the third float at +0x550 and the flag byte at +0x564), 0x08AC7F94 readies it and
// v0 = the object.
void func_08AC800C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const float f12 = ctx.fpr[12];
    const float f13 = ctx.fpr[13];
    const float f14 = ctx.fpr[14];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = 0x08D00000u;
    ctx.gpr[20] = flag;
    ctx.gpr[18] = self;
    ctx.gpr[17] = name;
    ctx.fpr[22] = f13;
    ctx.fpr[21] = f14;
    ctx.fpr[20] = f12;
    if (name == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[16] = 0u;
    call(rt, ctx, 0x08B344E0u, {0x08CFFD30u});
    u32 object = 0u;
    if (word(rt, 0x08CFFD58u + 0x18u) != 0u) {
        object = call(rt, ctx, 0x08B2B7D8u, {0x08CFFD58u, 0u}).v0;
        if (object != 0u) call(rt, ctx, 0x08AC71B4u, {object, 0u});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CFFD30u});
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, object, self);
    call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x3FFu});
    call_with_floats(rt, ctx, 0x08AC75F8u, {object}, {ctx.fpr[20]});
    put_float(rt, object + 0x550u, ctx.fpr[22]);
    put_byte(rt, object + 0x564u, flag);
    call_with_floats(rt, ctx, 0x08AC69F4u, {object}, {ctx.fpr[21]});
    call(rt, ctx, 0x08AC7F94u, {object});
    ctx.gpr[2] = object;
}

// 0x08AF8AB0 (a0 = this): 0x08AF7FEC decides (a zero answer returns 0). The members at +0x48 and +0x4C are released
// (0x08AF75A0 / 0x08AFCA04), the records at +0x38 (0x30 bytes each, the count from the halfword +0x14) go through
// 0x08AF8A50 and the table at +0xA8 (0x20 bytes each) through 0x08B537BC; the halfword +0xE loses its top bit.
// v0 = the masked halfword.
void func_08AF8AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    if (call(rt, ctx, 0x08AF7FECu, {self}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = word(rt, self + 0x48u);
    if (first != 0u) call(rt, ctx, 0x08AF75A0u, {first});
    const u32 second = word(rt, self + 0x4Cu);
    if (second != 0u) call(rt, ctx, 0x08AFCA04u, {second});
    const u32 records = word(rt, self + 0x38u);
    if (records != 0u && static_cast<s32>(half_u(rt, self + 0x14u)) > 0) {
        u32 counter = 0u;
        u32 offset = 0u;
        for (;;) {
            call(rt, ctx, 0x08AF8A50u, {word(rt, self + 0x38u) + offset});
            const u32 length = half_u(rt, self + 0x14u);
            ++counter;
            offset += 0x30u;
            if (static_cast<s32>(counter) < static_cast<s32>(length)) continue;
            break;
        }
    }
    const u32 table = word(rt, self + 0xA8u);
    if (table != 0u && static_cast<s32>(half_u(rt, self + 0x14u)) > 0) {
        u32 index = 0u;
        for (;;) {
            call(rt, ctx, 0x08B537BCu, {word(rt, self + 0xA8u) + (index << 5)});
            const u32 length = half_u(rt, self + 0x14u);
            ++index;
            if (static_cast<s32>(index) < static_cast<s32>(length)) continue;
            break;
        }
    }
    const u32 value = half_u(rt, self + 0xEu) & 0x7FFFu;
    put_half(rt, self + 0xEu, value);
    ctx.gpr[2] = value;
}

// --- 0x08BF7448 and 0x08C016FC ---
// (a0 = this, a1 = a flag, a2 = an end pointer, a3 = a pointer to a member) When the flag is clear and the end is not
// `this + 4`, the 12-byte headers of the member and of the word at `end + 0x10` are compared with 0x08B36170 (the
// smaller header word is the length argument). A 0x18-byte block comes from 0x08A5BC20, is initialized from the member
// (0x08B88F44 and `second_target`) and handed to 0x08B5F2B8 with the flag, the end and `this + 4`; +0x14 counts up.
// v0 = the block.
void insert_pair(Runtime &rt, AllegrexContext &ctx, u32 second_target) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[21] = ctx.gpr[6];
    ctx.gpr[20] = self + 4u;
    ctx.gpr[19] = ctx.gpr[7];
    ctx.gpr[18] = self;
    ctx.gpr[22] = 0u;
    if (ctx.gpr[5] == 0u && ctx.gpr[6] != self + 4u) {
        const u32 left = word(rt, ctx.gpr[7]);
        const u32 right = word(rt, ctx.gpr[6] + 0x10u);
        const u32 lhead = word(rt, left - 0xCu);
        ctx.gpr[16] = lhead;
        put(rt, frame.at(0u), lhead);
        const u32 rhead = word(rt, right - 0xCu);
        ctx.gpr[17] = rhead;
        put(rt, frame.at(4u), rhead);
        const u32 selected = (rhead < lhead) ? frame.at(4u) : frame.at(0u);  // the shorter length
        u32 difference = lhead - rhead;
        const u32 answer = call(rt, ctx, 0x08B36170u, {left, right, word(rt, selected), ctx.gpr[7]}).v0;
        if (answer != 0u) difference = answer;
        if (static_cast<s32>(difference) < 0) ctx.gpr[22] = 1u;
    } else {
        ctx.gpr[22] = 1u;
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
    ctx.gpr[16] = block;
    const u32 inner = block + 0x10u;
    if (inner != 0u) {
        call(rt, ctx, 0x08B88F44u, {inner, ctx.gpr[19]});
        call(rt, ctx, second_target, {block + 0x14u, ctx.gpr[19] + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], block, ctx.gpr[21], ctx.gpr[20]});
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = block;
}

void func_08BF7448(Runtime &rt, AllegrexContext &ctx) { insert_pair(rt, ctx, 0x089FE2F0u); }
void func_08C016FC(Runtime &rt, AllegrexContext &ctx) { insert_pair(rt, ctx, 0x089F09ECu); }

// 0x08C5477C (a0 = this, a1 = a byte): the object at +0x7C holds a 256-byte table at +0x1D built once (the flag at
// +0x1C: 0 empty, 1 built, 2 mismatch). An empty table is built through the virtual +0x1C, compared with
// 0x08B36170, and the virtual +0x18 is called with the byte; a built one reads the table entry. v0 = the
// sign-extended answer, or what 0x08B5A9FC leaves when there is no object.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = sign_extend_byte(ctx.gpr[5]);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    ctx.gpr[18] = argument;
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, argument});
        return;
    }
    if (static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0x1Cu))) != 0) {
        ctx.gpr[2] = signed_byte_at(rt, object + 0x1Du + (argument & 0xFFu));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put_byte(rt, frame.at(0u) + i, i);
    const u32 vtable = word(rt, object);
    member_call(rt, ctx, word(rt, vtable + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), object + 0x1Du});
    put_byte(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, 0x08B36170u, {frame.at(0u), object + 0x1Du, 0x100u}).v0;
    if (mismatch != 0u) {
        put_byte(rt, object + 0x1Cu, 2u);
        const u32 current = word(rt, object);
        member_call(rt, ctx, word(rt, current + 0x18u), {object, argument});
    } else {
        const u32 current = word(rt, object);
        member_call(rt, ctx, word(rt, current + 0x18u), {object, argument});
    }
    ctx.gpr[2] = sign_extend_byte(ctx.gpr[2]);
}

// 0x08C79B94 (a0 = this, a1 = a 4-word record, a2 = a value, a3 = flags): the record's four words are copied into
// this (its third word through the vtable-adjust at -0xC of its first), 0x08C771D4 readies this + 4, 0x08C54A7C
// moves the record into it and 0x08C7835C inserts this + 4 with a2 | 0x10. Whether the insert worked selects
// 0x08C54CFC with either 0 or the flags in this + 0x14 | 4. v0 = the last call's result.

// 0x08C0C414 (a0 = this, a1 = a tag, a2 = a pointer to an object holder, t0 = an argument): 0x08AA2A30(t0) answers a
// value; two pointer-to-member calls run on the holder's object (the members at this + 0x18 / + 0x14 and
// this + 0x20 / + 0x1C), the second one with the first answer as its second argument. The answer goes through
// 0x089FA280, then 0x08C0C384 assigns the text over a0, and 0x089F9B74 releases the local. v0 = its result.

// 0x0881F9E4 (a0, a1 = a tag, a2 = a count, a3 = a pointer to the members): with a count above zero the first
// member's virtual +0x30 answers a value; with a count of 2 or more the second member's virtual +0x30 answers another
// (0 otherwise); a local at the frame is built by 0x0881BD98 and 0x0881B068, released, and 0x0881F5CC gets the
// object with a0, the first value and the second. v0 = its result.

} // namespace
} // namespace new_batch_main_961
} // namespace gt::game

#define NEW961(address, name, kind) \
    GT_DECOMP(address, gt::game::new_batch_main_961::name, gt::ReturnKind::kind)
NEW961(0x0886BFC0u, func_0886BFC0, Word);
NEW961(0x0888EA68u, func_0888EA68, Word);
NEW961(0x08AC800Cu, func_08AC800C, Word);
NEW961(0x08AF8AB0u, func_08AF8AB0, Word);
NEW961(0x08BF7448u, func_08BF7448, Word);
NEW961(0x08C016FCu, func_08C016FC, Word);
NEW961(0x08C5477Cu, func_08C5477C, Word);
