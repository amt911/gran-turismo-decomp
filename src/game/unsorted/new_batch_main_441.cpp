// Main-session batch 441: functions re-drafted from tools.disasm after an earlier draft mismatched the
// original in the gate (the mismatch the gate reported is named in each function's comment) or was
// skipped twice as too hard. Structured C: named typed locals, guest memory through the helpers, every
// argument register a callee reads is passed, every exit leaves v0 as the asm leaves it.
//
// Every call goes through call_set / call_keep (the callee's v0 / v1 / f0 stay in the registers, as after
// a `jal`), the callee-saved registers the original keeps live across its calls are mirrored in ctx
// (SavedRegs restores the entry values on the way out), and a `jal`'s delay slot is run before its call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_441 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline std::int32_t signed_of(u32 value) { return static_cast<std::int32_t>(value); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline std::int8_t byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's after the `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 holds the vtable and v0 the slot's address when the
// callee starts.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame
// and restores them before it returns or tail-calls.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// The reference-count step of a shared object: `ll/sc` on a word of guest memory (single-threaded here,
// the host never preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address
// and v0 = 1 (the successful `sc`); true when the old value was 1.
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The element index the iterator code computes: (node - word(word(self + 4))) >> 4 (arithmetic) times the
// inverse of 30 (0xEEEEEEEF), truncated to a signed halfword; -1 for a null node.
inline u32 node_index(Runtime &rt, u32 self, u32 node) {
    if (node == 0u) return 0xFFFFFFFFu;
    const u32 units = static_cast<u32>(signed_of(node - word(rt, word(rt, self + 4u))) >> 4);
    return sext16(units * 0xEEEEEEEFu);
}

// The guarded static D_08D750F8 (guard byte, func_08B6441C / func_08B64494) holds D_08D75100 (set to
// D_08CBCD90 on the first call); then `slot` = D_08D75100. s1 = the guard, s2 = the holder, v0 = the lui
// of the high half (0x08D70000) when the guard was set or func_08B6441C answered 0, the last call's
// otherwise.
inline void guarded_holder(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 guard = 0x08D750F8u, holder = 0x08D75100u;
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = static_cast<u32>(byte_at(rt, guard));
    ctx.gpr[17] = guard;
    bool acquired = false;
    if (ctx.gpr[2] == 0u) {
        const u32 answer = call_set(rt, ctx, 0x08B6441Cu, {guard});
        if (answer != 0u) acquired = true;
        else ctx.gpr[2] = 0x08D70000u;
    } else {
        ctx.gpr[2] = 0x08D70000u;
    }
    ctx.gpr[18] = holder;
    if (acquired) {
        ctx.gpr[2] = 0x08CBCD90u;
        put(rt, holder, 0x08CBCD90u);
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, slot, holder);
}

// ---------------------------------------------------------------------------------------------------------
// func_08B2E620 (a0 = a stack object the initializer at 0x08B7A13C fills, a1 = a thread record):
// func_08B7A13C(frame), func_08C7A8E0() (the module id, stored at frame + 0x37C), the frame pointer goes
// to the thread context at $k0 + 4, func_08B2E434(), FCSR = 0, then the callback at a1[1] runs with
// a1[2]; func_08B1B87C(), func_08B2E55C(), func_08C7AA50(a1[0], 1). With the byte at a1 + 0xC clear
// v0 = 0; otherwise func_08B2E1AC(a1, 1), func_08C7AA68(0) and v0 = -1.

// ---------------------------------------------------------------------------------------------------------
// func_08BE834C (a0 = destination array, a1 = count, a2 = source array): copies `count` records of 0x40
// bytes - the two words at +4/+8, the five float words at +0xC..+0x1C, the vtable 0x08CCFC90 at +0, and
// the two 0x10-byte members at +0x20 and +0x30. A zero count does nothing (the earlier draft's do-while
// ran once and walked the destination off RAM). v0 is the last 0x089FA280 result (untouched when the
// count is zero or the destination is 0).
void func_08BE834C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    ctx.gpr[17] = source;
    ctx.gpr[19] = count;
    ctx.gpr[20] = 0x08CCFC90u;
    if (count == 0u) return;
    u32 destination = ctx.gpr[4];
    u32 index = 0u;
    do {
        ctx.gpr[16] = destination;
        ctx.gpr[18] = index;
        ++index;
        ctx.gpr[4] = destination + 0x20u;
        ctx.gpr[5] = source + 0x20u;
        if (destination != 0u) {
            put(rt, destination + 4u, word(rt, source + 4u));
            put(rt, destination + 8u, word(rt, source + 8u));
            for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
            put(rt, destination, 0x08CCFC90u);
            call_set(rt, ctx, 0x089FA280u, {destination + 0x20u, source + 0x20u});
            ctx.gpr[16] = destination;
            call_set(rt, ctx, 0x089FA280u, {destination + 0x30u, source + 0x30u});
        }
        destination += 0x40u;
    } while (index != count);
}

// ---------------------------------------------------------------------------------------------------------
// func_08BF6664 (a0 = self, a1 = holder, a2 = argument): two tagged member-function pointers. The tag at
// self + 0x18 picks its object (`word(holder) + (tag >> 1)`, bit 0 = the object form) and the slot at
// self + 0x14 the function; the result plus the tag at self + 0x28 (slot at self + 0x24) gives the tail
// target, and func_08B8C590(argument) its a1. (The earlier draft used a `tagged_int` template of another
// shape.)

// ---------------------------------------------------------------------------------------------------------
// func_0882D4BC (a0 = record, a1 = a first key, a2 = a second key, a3 = a third):
// func_08B85EB8(&temporary, a2, &byte), func_0899C764(&value, a0, a1, &temporary, a3),
// func_089A9324(a0, &value), then the string releases. The release takes the reference count at
// data - 4 (0x08B60804) and frees the body at data - 0xC (0x08B8542C) - the earlier draft passed the body
// to 0x08B60804, which answered 8 where the original answers 0. When the body is the shared empty one
// (0x08D74FD0) v0 keeps that address.
void func_0882D4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const u32 temporary = frame.at(4u);
    const u32 value = frame.at(8u);
    ctx.gpr[20] = record;
    ctx.gpr[17] = first;
    ctx.gpr[19] = third;
    ctx.gpr[18] = temporary;
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08B85EB8u, {temporary, second, frame.at(1u)});
    call_set(rt, ctx, 0x0899C764u, {value, record, first, temporary, third});
    call_set(rt, ctx, 0x089A9324u, {record, value});
    call_set(rt, ctx, 0x08A5B9ECu, {value});
    const u32 data = word(rt, temporary);
    const u32 body = data - 0xCu;
    ctx.gpr[16] = body;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D74FD0u) {
        const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (signed_of(references) <= 0) call_set(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
}

// ---------------------------------------------------------------------------------------------------------
// func_08877354 (a0 = a factory): func_08AB85F0(&temporary), func_08AB856C(&temporary),
// func_08B77BF4(key) whose v0/v1 pair goes to func_08B71EC8 as a float; when the word at temporary + 8 is
// positive, func_088757B0(factory, 0x08CA0074) and its +0xC member through func_08AF4458 with the float
// (f12); then the string release of the temporary. When the body is the shared empty one (0x08D75298) v0
// keeps that address - the earlier draft left 0 there.
void func_08877354(Runtime &rt, AllegrexContext &ctx) {
    const u32 factory = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    const u32 temporary = frame.at(4u);
    ctx.gpr[17] = factory;
    ctx.gpr[16] = temporary;
    call_set(rt, ctx, 0x08AB85F0u, {temporary});
    call_set(rt, ctx, 0x08AB856Cu, {temporary});
    const GuestResult pair = call_keep(rt, ctx, 0x08B77BF4u, {ctx.gpr[2]});
    const GuestResult measured = call_keep(rt, ctx, 0x08B71EC8u, {pair.v0, pair.v1});
    const float value = measured.f0;
    ctx.gpr[4] = factory;
    ctx.gpr[5] = 0x08CA0074u;
    if (signed_of(word(rt, temporary + 8u)) > 0) {
        const u32 found = call_set(rt, ctx, 0x088757B0u, {factory, 0x08CA0074u});
        if (found != 0u) {
            ctx.fpr[12] = value;
            call_keep(rt, ctx, 0x08AF4458u, {found + 0xCu});
        }
    }
    const u32 data = word(rt, temporary);
    const u32 body = data - 0xCu;
    ctx.gpr[16] = body;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D75298u) {
        const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (signed_of(references) <= 0) call_set(rt, ctx, 0x08B93554u, {body, frame.at(0u)});
    }
}

// ---------------------------------------------------------------------------------------------------------
// func_08A58394 (a0 = self, a1 = an owner): func_08A76ACC(self), vtable 0x08CB7730 at self,
// func_08A52A98(self + 0x14, owner), the owner's object (word at owner) through its slot 0x120 - with the
// old use count func_08A52A98 leaves in a1, which the original passes on -, func_08A5BC20(0x18, 4),
// func_08A56018(block, 0, answer, 0, 0) stored at self + 0x18 through func_08A5BAB8, and self + 0x1C = 0.

// ---------------------------------------------------------------------------------------------------------
// func_08BF9F3C (a0/a1 = first sorted range's [start,end), a2/a3 = second's, t0 = destination): the merge
// of two arrays of 8-byte records (record[0] -> the object whose key at +0x134 is compared signed,
// record[1] the tie breaker). The original's entry sits on the loop test at 0x08BF9F3C and jumps back
// into the shared loop head at 0x08BF9ED4; when one range runs out the rest of the other is copied.
// v0 = the destination after the last copied record.

// ---------------------------------------------------------------------------------------------------------
// func_08B1F2B8 (a0 = self): walks a list of string segments: each entry is looked up
// (0x08B1F67C(self + 0x10, &index)), its length taken (0x08B1F4DC) and a comparison run (0x08B1F4F4,
// 0x08B1F5DC); on a match the last entry advances (0x08B1F1C4(self, current) - its a1 is the entry, not
// the leftover register: the earlier draft corrupted the object with a wrong a1) until the entry is the
// one at self + 0x20. v0 = the matching entry, or 0.

// ---------------------------------------------------------------------------------------------------------
// func_08B34B2C (a0 = self): snapshots the state words +0x18..+0x24 into the frame, resets them (+0x20 = 1,
// +0x1C/+0x24 = -1, +0xC = the frame), runs 0x08B349C4/0x08B34748 between 0x08C7A888 (CpuSuspendIntr) and
// 0x08C7A8A8 (CpuResumeIntr, with the state the suspend left in a0) and restores the snapshot. v0 is the
// last call's (the earlier draft answered the local flag instead of 0x0B).

// ---------------------------------------------------------------------------------------------------------
// func_0887C6AC (a0 = a holder, a1 = a value): vtable 0x08CBFE88 at the holder, func_08B62344(0x368)
// (the object; its word 0 = a1), 0x18 12-byte slots from +4 zeroed through func_08AC26A4(slot + 8, 0), 0x30
// more from +0x124, two halfwords at +0x364/+0x366 cleared, holder + 4 = the object, then the guarded
// static 0x08D753F8 (0x08D75400 set to 0x08CBFED8 on the first call) goes to holder + 8. v0 is the lui
// 0x08D70000 when the guard was already set or func_08B6441C answered 0 (the earlier draft answered the
// unrelocated 0x000A0000), the last call's otherwise.
void func_0887C6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[19] = self + 4u;
    ctx.gpr[16] = value;
    put(rt, self, 0x08CBFE88u);
    const u32 object = call_set(rt, ctx, 0x08B62344u, {0x368u});
    put(rt, object, value);
    ctx.gpr[18] = object;
    u32 cursor = object + 4u;
    ctx.gpr[16] = cursor;
    for (u32 index = 0x18u; index != 0u; --index) {
        call_set(rt, ctx, 0x08AC26A4u, {cursor + 8u, 0u});
        cursor += 0xCu;
        ctx.gpr[16] = cursor;
        ctx.gpr[17] = index - 1u;
    }
    cursor = object + 0x124u;
    ctx.gpr[16] = cursor;
    for (u32 index = 0x30u; index != 0u; --index) {
        call_set(rt, ctx, 0x08AC26A4u, {cursor + 8u, 0u});
        cursor += 0xCu;
        ctx.gpr[16] = cursor;
        ctx.gpr[17] = index - 1u;
    }
    rt.memory().store16(object + 0x364u, 0u);
    rt.memory().store16(object + 0x366u, 0u);
    put(rt, self + 4u, object);
    // The guarded static: the guard byte at 0x08D753F8, func_08B6441C / func_08B64494, holder 0x08D75400.
    const u32 guard = 0x08D753F8u;
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[16] = guard;
    ctx.gpr[2] = signed_of(byte_u(rt, guard));
    bool acquired = false;
    if (ctx.gpr[2] == 0u) {
        const u32 answer = call_set(rt, ctx, 0x08B6441Cu, {guard});
        if (answer != 0u) acquired = true;
        else ctx.gpr[2] = 0x08D70000u;
    } else {
        ctx.gpr[2] = 0x08D70000u;
    }
    ctx.gpr[17] = 0x08D75400u;
    if (acquired) {
        ctx.gpr[2] = 0x08CBFED8u;
        put(rt, 0x08D75400u, 0x08CBFED8u);
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, self + 8u, 0x08D75400u);
}

// ---------------------------------------------------------------------------------------------------------
// func_08875138 (a0 = a holder): with the block word(a0) set, the shared pointers of the 5-slot array at
// block + 0x830 (8 bytes each, object at +4) are released from the last down (0x088B- style use count at
// +4, weak count at +8 and slots 8 / 0xC), then func_0887BEB0(block + 0x814), func_08AD0574(block + 0x3E0),
// func_08AD0700(block + 0x10) and a tail jump to func_08B64654(block). v0 = block + 0x830 on the null path
// (the `beqz` delay computes it; the earlier draft returned the entry v0).
void func_08875138(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = block + 0x830u;
    if (block == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = block;
    const u32 first = block + 0x830u;
    ctx.gpr[19] = first;
    u32 slot = block + 0x858u;
    ctx.gpr[17] = slot;
    while (slot != first) {
        slot -= 8u;
        ctx.gpr[17] = slot;
        const u32 object = word(rt, slot + 4u);
        ctx.gpr[16] = object;
        if (object != 0u) {
            if (count_down(rt, ctx, object + 4u)) {
                call_virtual_at(rt, ctx, object, 8u, {object});
                if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
            }
        }
    }
    call_set(rt, ctx, 0x0887BEB0u, {block + 0x814u});
    call_set(rt, ctx, 0x08AD0574u, {block + 0x3E0u});
    call_set(rt, ctx, 0x08AD0700u, {block + 0x10u});
    tail_call(ctx, 0x08B64654u, {block});
}

// ---------------------------------------------------------------------------------------------------------
// func_08C48EC4 (a0 = self, a1 = a source iterator, a2 = a target iterator): the 16 bytes of the source are
// copied into the frame. Without a node in target (+0xC), func_08C48CDC(self, &copy, target).
// Otherwise, unless target + 8 is the source's node: func_08C46DAC(self + 0xC, index of the source's node,
// self) when self + 0xC is set, then a tail jump to func_08C46DAC(target + 0xC, index of self + 8,
// self, self). The index computation leaves v0 = 0xEEEEEEEF (the multiplier), which the tail call carries
// when the callee never writes v0 - the earlier draft's v0 was the first call's answer.
void func_08C48EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 target = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    ctx.gpr[17] = target;
    const u32 copy = frame.at(0u);
    const u32 last = word(rt, source + 0xCu);
    const u32 node = word(rt, source + 8u);
    put(rt, copy, word(rt, source));
    put(rt, copy + 4u, word(rt, source + 4u));
    put(rt, copy + 0xCu, last);
    put(rt, copy + 8u, node);
    if (word(rt, target + 0xCu) == 0u) {
        call_set(rt, ctx, 0x08C48CDCu, {self, copy, target});
        return;
    }
    ctx.gpr[2] = word(rt, target + 8u);
    if (ctx.gpr[2] == node) return;
    u32 target_last = word(rt, target + 0xCu);
    const u32 own = word(rt, self + 0xCu);
    if (own != 0u) {
        const u32 index = node_index(rt, self, node);
        if (node != 0u) ctx.gpr[2] = 0xEEEEEEEFu;
        // func_08C46DAC also spills a3 (= the source's last word) and t0-t3 (= the source's node, the
        // target's last word and the entry t2/t3); 08C46DA4 reads only a0/a1, but the original passes them.
        call_set(rt, ctx, 0x08C46DACu, {own, index, self, last, node, target_last, ctx.gpr[10], ctx.gpr[11]});
        target_last = word(rt, target + 0xCu);
    }
    const u32 next = word(rt, self + 8u);
    const u32 index = node_index(rt, self, next);
    if (next != 0u) ctx.gpr[2] = 0xEEEEEEEFu;
    tail_call(ctx, 0x08C46DACu, {target_last, index, self, self, node, target_last, ctx.gpr[10], ctx.gpr[11]});
}

// ---------------------------------------------------------------------------------------------------------
// func_0897FB14 (a0 = a receiver): func_0896BF44(a0), then for every item of the list func_08BEEA3C(0)
// returns (item = word(item + 0xC)): func_08B85EB8(&name, word(item), &end), func_08B88F44(&value, &name),
// func_08BE9D90(receiver, &value) and the release of both temporaries (0x08B60804(data - 4, -1), then
// 0x08B8542C(body, sp + 1) for the value and 0x08B8542C(body, sp) for the name). v0 is the last call's.

// ---------------------------------------------------------------------------------------------------------
// func_0880D478 (a0 = this, a1 = an argument): func_0896B0E4(this, a1); source = func_089BD4DC(this),
// block = func_08B62344(0x210), func_0880BF70(block, source). With block different from the word at 0xE8:
// the object at 0xEC, when set, has its vtable slot 0 called with (object) and both words are cleared; the
// word at 0xE8 = block; the guarded static 0x08D750F8 (0x08D75100 set to 0x08CBCD90 on the first call) and
// the word at 0xEC = 0x08D75100; the tail call is func_0880B5E8(the word at 0xE8, a1). (Same body as the
// fixed draft of hot_batch_87: the allocation must not be captured in the delay slot of the next call.)
void func_0880D478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegs saved(ctx);
        ctx.gpr[18] = self;
        ctx.gpr[19] = argument;
        call_set(rt, ctx, 0x0896B0E4u, {self, argument});
        ctx.gpr[4] = self;
        const u32 source = call_set(rt, ctx, 0x089BD4DCu, {self});
        ctx.gpr[4] = 0x210u;
        ctx.gpr[16] = source;
        const u32 block = call_set(rt, ctx, 0x08B62344u, {0x210u});
        ctx.gpr[4] = block;
        ctx.gpr[5] = source;
        ctx.gpr[17] = block;
        call_set(rt, ctx, 0x0880BF70u, {block, source});
        const u32 current = word(rt, self + 0xE8u);
        ctx.gpr[5] = current;
        ctx.gpr[16] = self + 0xE8u;
        if (block != current) {
            const u32 object = word(rt, self + 0xECu);
            ctx.gpr[4] = object;
            if (object == 0u) {
                put(rt, self + 0xE8u, block);
            } else {
                const u32 table = word(rt, object);
                const u32 function = word(rt, table);
                ctx.gpr[3] = table;
                ctx.gpr[2] = function;
                (void)call_keep(rt, ctx, function, {object});
                put(rt, self + 0xECu, 0u);
                put(rt, self + 0xE8u, 0u);
                put(rt, self + 0xE8u, block);
            }
            guarded_holder(rt, ctx, self + 0xECu);
        }
        ctx.gpr[4] = word(rt, self + 0xE8u);
        ctx.gpr[5] = argument;
    }
    tail_call(ctx, 0x0880B5E8u, {word(rt, self + 0xE8u), argument});
}

} // namespace
} // namespace new_batch_main_441
} // namespace gt::game

#define MAIN441(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_441::name, gt::ReturnKind::kind)
MAIN441(0x0882D4BCu, func_0882D4BC, Word);
MAIN441(0x08877354u, func_08877354, Word);
MAIN441(0x0880D478u, func_0880D478, Word);
MAIN441(0x0887C6ACu, func_0887C6AC, Word);
MAIN441(0x08875138u, func_08875138, Word);
MAIN441(0x08BE834Cu, func_08BE834C, Word);
MAIN441(0x08C48EC4u, func_08C48EC4, Word);
