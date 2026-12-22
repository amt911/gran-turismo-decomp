// New batch main 978: functions drafted from tools.disasm, structured C, no names (none has evidence).
// Every body follows the asm: the delay slot runs before the jump/call, v0 ends as every exit path leaves it,
// every argument register the callee reads is passed, callee-saved registers go back as the asm restores them.
// 0x08C71A7C starts from the batch 23 draft (95814e4) and was re-read against the asm (same body, slot 0x20).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_978 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and fp are callee-saved: the body sets them like the original (a callee may read them) and the caller's
// values come back, as the original's epilogue restores them.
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
    std::uint32_t saved_[9]{};
};

// --- 0x08C71A7C: one entry of an object's update path (slot 0x20, two extra arguments) ---------------------------------
// 0x08C70314 fills a local guard at sp+0x10 (byte) and the guard object at sp+0x14. When the byte says the object is
// alive, `this + word(word(this) - 0xC)` is the derived object: its word +0x80 (null is 0x08B5A9FC), its word +0x78 is
// both copied to sp+8 as a count and tested (sltiu, empty when < 1) for the byte at sp+0xC, and its byte +0x75 gates a
// one-time 0x08C5477C(this + 0x20) call whose low byte lands at +0x74. Then its word +0x80's vtable slot 0x20 is called
// with (host, sp+8, derived, sign-extended byte +0x74, a2, a3); a non-zero low byte of its v1 sets bit 0 of the derived
// object's flags through 0x08C54CFC. The guard object's flags at +0xC are tested for 0x2000: with them set 0x08B62318
// decides whether to stop, and the guard's inner object at +0x78 (if any) is asked with its virtual +0x18 — -1 from it
// sets the flags again. v0 = this on every path that returns.

// --- 0x08C76B7C: drain a queue into a host object, 2-word status protocol -----------------------------------------------
// a0 = this. word(+0x10) < word(+0x14) (unsigned) asks the vtable slot 0x34 with a1 = -1 and remembers (s2) whether the
// answer was not -1; otherwise s2 = 1. A zero byte at +0x82 returns s2. The object at +0x90 (null -> 0x08B5A9FC) is
// asked with slot 0x18; a non-zero answer returns s2, s2 = 0 returns 0. Otherwise the loop calls the host's slot 0xC with
// (host, this+0x48, sp+4, sp+0x84, sp) and reads a status: 2 (or an incomplete 0x08B617A8 copy into this+0x24) clears s2
// and ends, 0 ends, 1 keeps going while the copy moved something and s2 is set, anything above 2 breaks out to the same
// tail. The tail with s2 set asks the vtable slot 0x34 again and returns 1 (answer != -1) or 0, else 0.
void func_08C76B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xC0u);
    u32 s2 = 1u;
    if (word(rt, self + 0x10u) < word(rt, self + 0x14u)) {
        s2 = 0u;
        if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0x34u), {self, 0xFFFFFFFFu}) != 0xFFFFFFFFu) s2 = 1u;
    }
    if (rt.memory().load8(self + 0x82u) == 0u) {
        ctx.gpr[2] = s2;
        return;
    }
    const u32 host = word(rt, self + 0x90u);
    if (host == 0u) {
        call(rt, ctx, 0x08B5A9FCu);
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, host) + 0x18u), {host}) != 0u) {
        ctx.gpr[2] = s2;
        return;
    }
    if (s2 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 destination = self + 0x48u;
    const u32 buffer = frame.at(4u);
    const u32 source = frame.at(0x84u);
    for (;;) {
        const u32 current = word(rt, self + 0x90u);
        const u32 status = call_indirect(rt, ctx, word(rt, word(rt, current) + 0xCu),
                                         {current, destination, buffer, source, frame.at(0u)});
        if (status > 2u) break;
        if (status == 2u) {
            s2 = 0u;
            break;
        }
        const s32 count = static_cast<s32>(word(rt, frame.at(0u)) - buffer);
        if (count > 0 && call(rt, ctx, 0x08B617A8u, {self + 0x24u, buffer, static_cast<u32>(count)}) !=
                             static_cast<u32>(count)) {
            s2 = 0u;
            break;
        }
        if (status != 1u) break;
        if (count <= 0) break;
        if (s2 == 0u) break;
    }
    if (s2 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0x34u), {self, 0xFFFFFFFFu}) != 0xFFFFFFFFu) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0u;
}

// --- 0x0893B824: step a weighted target (a0 object, a1 mode, a2 extra, f12 weight) --------------------------------------
// word(a0+8) is the record: byte +3 (sign-extended) must be 4 for either helper (0x089596B0 when a1 == 0, 0x0895936C when
// a1 < 2), both with word(a0) and the record's byte +0. The weight is divided by the float at word(a0+0xC)+0x68 (mode 0),
// multiplied by 100 (mode 1) or kept (other), truncated with trunc.w.s, and only for mode 0 a value >= 4 stores 0xD in the
// byte at +0x74E. The byte at +0x74A below 0xD calls 0x0893B6EC(a0, a1, a2) with f12 = the weight; the returned v0 becomes
// this function's v0. Then weight * 0x38D1B717 in [0.2, +inf) is clamped to 1 and stored as the float at +0x744 with 0x18
// at +0x74A, unless a previous nonzero +0x74A holds a float already above it.

// --- 0x08B14A18: read a run of blocks through a stream (a0 stream, a1 owner, a2 param block) ---------------------------
// word(a1+0x10) is the block list, word(a2) an output pointer and word(a2+4) the wanted byte count (capped by the list's
// word +0xC). 0x08B14724 (clamped to 0, 0x08B129F4 when it differs from the list's count). Then the child scan over the
// 16-bit indices word(list+4) >> 16 .. (count-1 + word(list+4)) >> 16 calls 0x08B12D50 until one answers 0 (0x08B1297C
// then the read) or the range ends, which falls into the read 0x08B33E50(list data, output, count); a short read goes to
// 0x08B1297C and a full one re-checks 0x08B14724 against the list count. A negative result maps to -1 through
// 0x08B1830C with its error code stored at a1+4; zero returns 0; otherwise 0x08B13DC8 fills the list, 0x08C7AAF8 consumes
// the output and the list's cursor/current move by the amount, which is also v0.

// --- 0x08B7721C: find or take a node for a key in a keyed table (a0 key, a1 output block) -------------------------------
// 0x08C7A888(key, output) locks and its answer is kept at 0x08D72CEC; 0x08C7A8A8 unlocks with it. The tree at
// 0x08D72CF4 is walked while the key is below a node's word +0 and 0x08B76AC0(node, key) answers the node's entry. A
// missing entry pops 0x08D72CF8 and re-asks, linking the popped node into the tree (its +0x14 holds the subtree whose keys
// are not below it) before it retries or finishes. The output block gets word(node+4), word(node+8) and, through
// 0x08B75DA0, word(node+0x10) bits 3..10 and the entry at +8. v0 = the entry, 0 when nothing was found.
void func_08B7721C(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    SavedRegisters saved(ctx);
    const u32 lock = call(rt, ctx, 0x08C7A888u, {key, output});
    put(rt, 0x08D72CECu, lock);
    u32 node = word(rt, 0x08D72CF4u);
    u32 entry = 0u;
    if (node != 0u) {
        while (key < word(rt, node)) {
            node = word(rt, node + 0x14u);
            if (node == 0u) break;
        }
        if (node != 0u) entry = call(rt, ctx, 0x08B76AC0u, {node, key});
    }
    while (entry == 0u) {
        const u32 candidate = word(rt, 0x08D72CF8u);
        if (candidate == 0u) break;
        const u32 next = word(rt, candidate + 0x14u);
        entry = call(rt, ctx, 0x08B76AC0u, {candidate, key});
        put(rt, 0x08D72CF8u, next);
        node = candidate;
        const u32 node_key = word(rt, candidate);
        u32 root = word(rt, 0x08D72CF4u);
        u32 link = 0x08D72CF4u;
        if (root == 0u) {
            put(rt, candidate + 0x14u, 0u);
        } else if (word(rt, root) < node_key) {
            put(rt, candidate + 0x14u, root);
            link = 0x08D72CF4u;
        } else {
            link = root + 0x14u;
            for (;;) {
                const u32 child = word(rt, root + 0x14u);
                if (child == 0u) {
                    put(rt, candidate + 0x14u, 0u);
                    break;
                }
                if (word(rt, child) < node_key) {
                    put(rt, candidate + 0x14u, child);
                    break;
                }
                root = child;
                link = child + 0x14u;
            }
        }
        put(rt, link, candidate);
        if (entry != 0u) break;
    }
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D72CECu)});
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, output, word(rt, node + 4u));
    put(rt, output + 4u, word(rt, node + 8u));
    const u32 flags = word(rt, node + 0x10u);
    u32 index = (flags >> 3) & 0xFFu;
    if ((flags & 4u) != 0u) {
        index = call(rt, ctx, 0x08B75F68u, {(entry + 4u) - word(rt, entry + 4u)}) & 0xFFu;
    }
    const u32 value = call(rt, ctx, 0x08B75EDCu, {index, node});
    call(rt, ctx, 0x08B75DA0u, {index, value, entry + 8u, output + 8u});
    ctx.gpr[2] = entry;
}

// --- 0x08991140 / 0x089912E8: identical destructor bodies of one class -------------------------------------------------
// Stores two vtables (0x08CCC840 at +0, 0x08CCCA9C at +0x38) and a third at +0x130 (0x08CCE158); 0x08A399C0 builds a
// temporary at sp+4 from 0x08CF6ED8 whose first word 0x08A5BAD8 copies into this+0x12C, then 0x08A5B9EC destroys it.
// The 128 pointers from this+0x228 to this+0x428 are released one by one: a pointer that is not the global sentinel
// 0x08D74FD0 at (pointer-0xC) asks 0x08B60804(pointer-4, -1) and 0x08B8542C(control, sp+3) when the count reads <= 0.
// Then the two containers at +0x214 and +0x1FC are disposed with 0x08BEEA84 and 0x08A5BC54, the single holder at +0x160
// is released the same way, 0x0897D548(this+0x130) and 0x08A5B9EC(this+0x12C) run, and v0 is 0x08995714's answer.
void destroy_object_08C_11(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 array_end = self + 0x12Cu;
    const u32 temporary = frame.at(4u);
    put(rt, self, 0x08CCC840u);
    put(rt, self + 0x38u, 0x08CCCA9Cu);
    call(rt, ctx, 0x08A399C0u, {temporary, 0x08CF6ED8u});
    if (array_end != temporary) call(rt, ctx, 0x08A5BAD8u, {array_end, word(rt, temporary)});
    const u32 pointers = self + 0x228u;
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 last = self + 0x428u;
    if (pointers != 0u && pointers != last) {
        u32 cursor = last;
        for (;;) {
            const u32 pointer = word(rt, cursor - 4u);
            const u32 control = pointer - 0xCu;
            if (0x08D74FD0u != control) {
                if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) <= 0) {
                    call(rt, ctx, 0x08B8542Cu, {control, frame.at(3u)});
                }
            }
            const u32 next = cursor - 4u;
            if (pointers == next) break;
            cursor = next;
        }
    }
    put(rt, self + 0x130u, 0x08CCE158u);
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x214u), word(rt, self + 0x218u), frame.at(2u)});
    const u32 block = word(rt, self + 0x214u);
    if (block != 0u) {
        const u32 span = static_cast<u32>(static_cast<s32>(word(rt, self + 0x21Cu) - block) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {block, span, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1FCu), word(rt, self + 0x200u), frame.at(1u)});
    const u32 block2 = word(rt, self + 0x1FCu);
    if (block2 != 0u) {
        const u32 span = static_cast<u32>(static_cast<s32>(word(rt, self + 0x204u) - block2) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {block2, span, 4u});
    }
    const u32 holder = word(rt, self + 0x160u);
    const u32 holder_control = holder - 0xCu;
    if (0x08D74FD0u != holder_control) {
        if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {holder_control, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x0897D548u, {self + 0x130u});
    call(rt, ctx, 0x08A5B9ECu, {array_end});
    ctx.gpr[2] = call(rt, ctx, 0x08995714u, {self});
}

// --- 0x08B22894: advance a block list by copying 248-byte records (a0 = this) -------------------------------------------
// word(+0x64) null returns 0; the lock at +4 is taken with 0x08B344E0 and given back by the tail call 0x08B3457C. The
// iteration count is word(+0x4C); each pass over the node at +0x64 (its +0x18 differs from +0xC -> 0x08B24A60(node, 1))
// computes an address as word(node+0x10) + word(node+4) * word(node+0x14) and a source as word(+0x50) + word(+0x48) *
// word(+0x54) (both 32-bit signed madd) and copies 0xF8 bytes from the source to the address, then 0x08B21C74(address),
// 0x08B24A60(this+0x40, 1) and 0x08B24A8C(node, 1). The last address is stored at +0x60 and the previous one (or, with a
// single pass, word(node+0xC) >= 2 ? 0x08B24AB8(node, count-1) : the address) at +0x5C.
void func_08B22894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    const u32 lock = self + 4u;
    const u32 info = self + 0x40u;
    u32 stored = 0u;
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        if (word(rt, self + 0x64u) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        call(rt, ctx, 0x08B344E0u, {lock});
        const u32 iterations = word(rt, info + 0xCu);
        u32 node = word(rt, self + 0x64u);
        u32 previous = 0u;
        u32 counter = 0u;
        while (counter != iterations) {
            if (word(rt, node + 0x18u) == word(rt, node + 0xCu)) call(rt, ctx, 0x08B24A60u, {node, 1u});
            const u32 destination = word(rt, node + 0x10u) +
                static_cast<u32>(static_cast<s32>(word(rt, node + 4u)) * static_cast<s32>(word(rt, node + 0x14u)));
            const u32 source = word(rt, info + 0x10u) +
                static_cast<u32>(static_cast<s32>(word(rt, info + 8u)) * static_cast<s32>(word(rt, info + 0x14u)));
            for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
                put(rt, destination + offset, word(rt, source + offset));
                put(rt, destination + offset + 4u, word(rt, source + offset + 4u));
                put(rt, destination + offset + 8u, word(rt, source + offset + 8u));
                put(rt, destination + offset + 0xCu, word(rt, source + offset + 0xCu));
            }
            put(rt, destination + 0xF0u + 4u, word(rt, source + 0xF0u + 4u));
            put(rt, destination + 0xF0u, word(rt, source + 0xF0u));
            call(rt, ctx, 0x08B21C74u, {destination});
            call(rt, ctx, 0x08B24A60u, {info, 1u});
            call(rt, ctx, 0x08B24A8Cu, {node, 1u});
            ++counter;
            last = destination;
            if (iterations == counter) {
                stored = previous;
                break;
            }
            previous = destination;
        }
        if (previous == 0u && iterations == counter) {
            const u32 remaining = word(rt, node + 0xCu);
            stored = remaining < 2u ? last : call(rt, ctx, 0x08B24AB8u, {node, remaining - 1u});
        }
        put(rt, self + 0x60u, last);
        put(rt, self + 0x5Cu, stored);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// --- 0x08A1CECC: start a job on an object (a0 this, a1 value, a2 params, a3 extra, t0 out, t1 flag) --------------------
// 0x08A1CDBC(this+8, a1, a2, a3) first; the params' words +0, +4, +8 go to 0x08B7C830 at this+0x44 (13), this+0x54 (20)
// and this+0x6C (13) with a1 at this+0x38 and a3 at this+0x68, the params' +0xC/+0x10 at this+0x7C/+0x80, a 16-byte
// constant from 0x08C8E450 at this+0x5E4 and a zero at this+0x5F4. 0x08ACB5B4(this, this+8) then 0x08ACB1BC(this) spun
// to zero. A non-zero 0x08A1CB1C(this) stores 0 in *t0 and returns it. Otherwise *t0 = this+0x84 and 0 is returned, or
// for a set flag byte: *t0 = this+0x84 and 0 when it is 0x7530 or when this+0x3C & 3 == 1, else *t0 = 0 and 0xE.

// --- 0x08C3E380: sift a hole down a min-heap of 8-byte (key, value) entries, then 0x08C3E2A0 back up -------------------
// a0 = base, a1 = hole index, a2 = size. Children 2i+1/2i+2 are compared by their +4 word (signed, std::greater) with the
// +0 words as an unsigned tie-break; the winner moves into the hole while 2*(chosen)+2 < size. When the loop stopped with
// size == 2*chosen+2 the last entry (index size-1) also moves up. Then 0x08C3E2A0(base, chosen, a1) runs as a tail call.
void func_08C3E380(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 hole = ctx.gpr[5];
    const u32 size = ctx.gpr[6];
    u32 previous = hole;
    u32 chosen = hole;
    u32 first_child = 2u * hole + 2u;
    while (static_cast<s32>(first_child) < static_cast<s32>(size)) {
        const u32 second_child = base + 8u * first_child;
        const u32 second_value = word(rt, second_child + 4u);
        const u32 first_value = word(rt, second_child - 4u);
        u32 selected;
        if (static_cast<s32>(first_value) < static_cast<s32>(second_value)) {
            chosen = first_child - 1u;
            selected = base + 8u * chosen;
        } else if (second_value != first_value) {
            chosen = first_child;
            selected = second_child;
        } else if (word(rt, second_child - 8u) < word(rt, second_child)) {
            chosen = first_child - 1u;
            selected = base + 8u * chosen;
        } else {
            chosen = first_child;
            selected = second_child;
        }
        const u32 key = word(rt, selected);
        const u32 value = word(rt, selected + 4u);
        const u32 destination = base + 8u * previous;
        put(rt, destination, key);
        previous = chosen;
        first_child = 2u * chosen + 2u;
        put(rt, destination + 4u, value);
    }
    if (size == first_child) {
        const u32 key = word(rt, base + 8u * size - 8u);
        const u32 value = word(rt, base + 8u * size - 4u);
        const u32 destination = base + 8u * previous;
        put(rt, destination, key);
        chosen = size - 1u;
        put(rt, destination + 4u, value);
    }
    tail_call(ctx, 0x08C3E2A0u, {base, chosen, hole});
}

// --- 0x088B2E68: constructor of a fixed-capacity pool (a0 this, a1 capacity, a2 owner) ---------------------------------
// Two vtables at +0/+4, zero at +8; the block at +0x2DC holds the capacity at +4 and a 4 + capacity*0x400 byte array of
// 0x400-byte items built with 0x088B4DB4 at +0; +0x2E4 holds a capacity-word array (0x08B6461C), +0x2F0 a
// ((capacity+31)>>5)-word bit array. The words at +0x2F8..+0x330 are then set (flags 1, 0x10000, 0x1330E, the mode byte 2
// at +0x329, the owner at +0x324), 0x088B3FC4(this+0x310, capacity) runs, 0x08BB0C58(this+0x2CC, +0x2DC, sp+4) and
// 0x08BB0C78(+0x2E4, +0x2E4 + capacity*4, sp) register the ranges, +0x2EC mirrors +0x2E4 and 0x08B36018 clears the bit
// array (v0 is its answer).
void func_088B2E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 capacity = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = self + 0x2DCu;
    put(rt, self, 0x08CC30A0u);
    put(rt, self + 4u, 0x08CC30B8u);
    put(rt, self + 8u, 0u);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    if (capacity != 0u) {
        put(rt, block + 4u, capacity);
        const u32 storage = call(rt, ctx, 0x08B6461Cu, {(capacity << 10) + 4u});
        put(rt, storage, capacity);
        const u32 items = storage + 4u;
        u32 item = items;
        for (u32 built = 0u; built != capacity; ++built) {
            call(rt, ctx, 0x088B4DB4u, {item});
            item += 0x400u;
        }
        put(rt, block, items);
    }
    const u32 words_base = self + 0x2E4u;
    put(rt, words_base, 0u);
    put(rt, words_base + 4u, 0u);
    if (capacity != 0u) {
        put(rt, words_base + 4u, capacity);
        put(rt, words_base, call(rt, ctx, 0x08B6461Cu, {capacity << 2}));
    }
    const u32 bits_base = self + 0x2F0u;
    put(rt, bits_base, 0u);
    put(rt, bits_base + 4u, 0u);
    if (capacity != 0u) {
        put(rt, bits_base + 4u, capacity);
        put(rt, bits_base, call(rt, ctx, 0x08B6461Cu, {((capacity + 0x1Fu) >> 5) << 2}));
    }
    put(rt, self + 0x2FCu, 1u);
    put(rt, self + 0x304u, 0x10000u);
    put(rt, self + 0x30Cu, 0u);
    put(rt, self + 0x300u, 0u);
    put(rt, self + 0x308u, 0x1330Eu);
    put(rt, self + 0x2F8u, 0u);
    call(rt, ctx, 0x088B3FC4u, {self + 0x310u, capacity});
    rt.memory().store8(self + 0x329u, 2u);
    put(rt, self + 0x324u, owner);
    rt.memory().store8(self + 0x328u, 0u);
    put(rt, self + 0x32Cu, 0u);
    put(rt, self + 0x330u, 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08BB0C58u, {self + 0x2CCu, block, frame.at(4u)});
    put(rt, frame.at(0u), 0u);
    const u32 count = word(rt, words_base + 4u);
    const u32 words = word(rt, words_base);
    call(rt, ctx, 0x08BB0C78u, {words, words + (count << 2), frame.at(0u)});
    put(rt, self + 0x2ECu, word(rt, words_base));
    const u32 result = call(rt, ctx, 0x08B36018u,
                            {word(rt, bits_base), 0u, ((word(rt, bits_base + 4u) + 0x1Fu) >> 5) << 2});
    rt.memory().store8(self + 0x32Au, 0u);
    ctx.gpr[2] = result;
}

// --- 0x08978950: re-pack a bit set, then hand a vector to a new object (a0 = this) --------------------------------------
// The set is data at +0x74, its first bit at +0x78, its end at +0x7C, and the used bits of the last word at +0x80 (the
// distance to +0x74's word +0x10 << 3 decides). Below 0x20 bits a four-word block is allocated with 0x08A5BC20(4, 4) and
// the bits from +0x78 up to +0x80 + (end - data)*8 are copied one by one into it; the old block goes through 0x08A5BC54
// and the four fields are replaced. Then the vtable slot 0x110 answers, its answer is kept at +0x180 and given to
// 0x08A5BA28, 0x089A94B8(answer, {0, 0, float 0x08CDE760, float 0x08CDE764}) runs, the object's slot 0x18C answers
// (v0) and the byte at +0x1B4 is cleared.

// --- 0x08ABEAEC: take a free object of a growing slot pool (a0 this) ---------------------------------------------------
// The 16 slots of 16 bytes at this+0x1C (index 0..15) are scanned for one whose word +4 is below its word +0; none leaves
// the answer 0. The first found builds, once (its +0xC word), word(+0)*0x20 bytes of items (0x08AD408C each) at +8 and a
// word(+0)-word pointer array at +0xC pointing at them. word(+4) is the next seat of that array: the object there is
// returned (and the seat is advanced), and with the seat pointer non-null it is initialized by 0x08AD401C(object, this,
// slot & 0xFF). The lock at +0x11C (0x08B344E0/0x08B3457C) brackets it all.
void func_08ABEAEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = self + 0x11Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 slot_base = self + 0x1Cu;
    u32 slot = 0u;
    u32 index = 0u;
    u32 taken = 0u;
    u32 seat_count = 0u;
    bool found = false;
    for (;;) {
        slot = slot_base + (index << 4);
        seat_count = word(rt, slot + 4u);
        const u32 capacity = word(rt, slot);
        const u32 marker = (index + 1u) & 0xFFu;
        if (seat_count < capacity) {
            found = true;
        } else {
            ++index;
            if (marker != 0x10u) continue;
            index = 0x10u;
        }
        break;
    }
    const u32 slot_index = index;
    if (found) {
        if (word(rt, slot + 0xCu) == 0u) {
            const u32 capacity = word(rt, slot);
            const u32 storage = call(rt, ctx, 0x08B6461Cu, {(capacity << 5) + 4u});
            put(rt, storage, capacity);
            const u32 items = storage + 4u;
            u32 item = items;
            for (u32 built = 0u; built != capacity; ++built) {
                call(rt, ctx, 0x08AD408Cu, {item});
                item += 0x20u;
            }
            const u32 capacity_again = word(rt, slot);
            put(rt, slot + 8u, items);
            const u32 array = call(rt, ctx, 0x08B6461Cu, {capacity_again << 2});
            put(rt, slot + 0xCu, array);
            put(rt, slot + 4u, 0u);
            if (array != 0u) {
                const u32 buffer = word(rt, slot + 8u);
                if (buffer != 0u) {
                    const u32 count = word(rt, slot);
                    for (u32 at = 0u; at != count; ++at) put(rt, array + at * 4u, buffer + at * 0x20u);
                }
            }
        }
        taken = word(rt, word(rt, slot + 0xCu) + (seat_count << 2));
        put(rt, slot + 4u, seat_count + 1u);
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    if (taken != 0u) call(rt, ctx, 0x08AD401Cu, {taken, self, slot_index & 0xFFu});
    ctx.gpr[2] = taken;
}

} // namespace
} // namespace new_batch_main_978
} // namespace gt::game

#define NEWM978(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_978::name, gt::ReturnKind::kind)
NEWM978(0x08C76B7Cu, func_08C76B7C, Word);
NEWM978(0x08B7721Cu, func_08B7721C, Word);
NEWM978(0x08B22894u, func_08B22894, Word);
NEWM978(0x08C3E380u, func_08C3E380, Word);
NEWM978(0x088B2E68u, func_088B2E68, Word);
NEWM978(0x08ABEAECu, func_08ABEAEC, Word);
