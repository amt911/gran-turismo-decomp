// New batch main 113: functions the recompiler emitted for the main session's batch (none decompiled before), written as
// structured C from `tools.disasm`. Drafted by hand; each body follows its own asm, including the delay slots of `jal`
// (they run before the callee) and the register `v0` ends with. No names: none has evidence yet.
//
// Static audits: frame_audit 0 wrong, literal_check 0 missing, arg_reads 0. sp_loads lists four `lw $s0, 0x4($sp)` in
// func_088890AC — the pair a vtable call fills at sp + 4, which the body reads with `word(rt, frame.at(4u))` after the
// destroy call (the original's second load at 0x08889114), so it is modelled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_113_s3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal` (v1 and f0 too: a callee leaves them).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return ctx.gpr[2];
}

// The same, keeping every result register the callee leaves (v0, v1, f0, a1).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The same for a callee with float arguments in $f12-$f15.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The original's `ll`/`sc` decrement loop (a reference count): the answer is the old value. A case runs single-threaded,
// so the store always wins and the loop never retries.
u32 atomic_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// A word-by-word forward copy, as the original's 16-byte unrolled loops do (overlap behaves like `memmove` forward).
void copy_words(Runtime &rt, u32 destination, u32 source, u32 words) {
    for (u32 i = 0; i < words; ++i) put(rt, destination + 4u * i, word(rt, source + 4u * i));
}

// 0x08B51F7C(object = a0, text = a1, length = a1 + 2? no: a2 unused): the first call 0x08B35F60(text) answers the length of
// the rotation window; two scratch buffers of (length + 1) rounded up to 16 bytes go below the frame, each closed with a NUL.
// Then the loop asks 0x08B51F38(object) for the next candidate: a null answer ends it with v0 = 0. Otherwise the candidate's
// byte at +0xC picks whether its signed byte at +4 is the filler (0 when the flag is clear), the candidate's index is
// `attempt % length`, and the rotation (bytes offset+1 .. length-1, then bytes 0 .. offset) is built in the second buffer:
// 0x08B7C830(scratch, rotated + offset + 1, length - offset - 1), 0x08B7C830(scratch + length - offset - 1, rotated,
// offset + 1, with the filler byte stored at rotated + offset first) and 0x08B7C6BC(text, scratch, length) compares it with
// the text: equal answers 1, different retries. v0 = 0 when the candidates run out.

// 0x08AC972C(object = a0, destination = a1, size = a2, table = a3, index = t0): searches the entries of the array
// [word(table + 4) + 0x30, + 0x34) (each a pointer, null ones skipped) for the one whose 0x08ADC988(element at +0x10) range
// [running, running + count) holds `index`. Found: the element pointers are collected by 0x08ADC988(element, buffer) into a
// scratch buffer of count * 4 + 0x1E bytes rounded down to 16 below the frame, the `index - running`-th is copied to
// `destination` by 0x08B7C830(destination, element, size), the byte at destination + size - 1 is cleared and v0 = 1.
// Not found (or the array is empty): the byte at `destination` is cleared and v0 = 0.

// 0x08B34748(lock = a0, save_state = a1): one attempt at taking the recursive lock behind 0x08B34B2C. The thread is
// 0x08B2E6DC(lock) (asked once). Each attempt masks the interrupts (sceKernelCpuSuspendIntr, 0x08C7A888) and looks at the
// pending word lock[0x20]: empty means no wait (lock[0x18] = thread, lock[0x20] = 1, queued = 0); held by this thread means
// no wait either (lock[0x20] += 1); held by another thread queues a wait node on the frame {0, thread, -1, 0, -1}, linked
// through lock[4] or lock[0] as the tail, lock[4] = node, queued = 1. With `save_state` and no wait, a negative lock[0x24]
// takes the old count (lock[0x24] = old lock[0x20], lock[0x1C] = the saved state, initially -1). Then the interrupts are
// resumed (0x08C7A8A8(mask)) and, with no wait, the function answers the resume's result; with a wait it restores the saved
// state (0x08B2E0A4), sleeps (sceKernelSleepThread, 0x08C7AA98) and tries again.

// 0x08ACB910(unused = a0, block = a1): clears the 0x44-byte block (0x08B36018), stores at +4 the value the global word
// 0x08D69524 selects from the table 0x08C906D8 (0 .. 12 -> 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11; 13 or more -> 0), then
// 0x08B2ED74(9, block + 8) opens the resource: a non-zero answer leaves v0 = 0 and changes nothing else. Otherwise
// block[0] = 0x44 (in the call's delay slot) and four 0x08B2E314(1, kind) handles are stored at +0xC (kind 1), +0x10
// (kind 3), +0x14 (kind 2) and +0x18 (kind 0), each in the next call's delay slot; +0x40, +0x20, +0x24, +0x28, +0x2C and
// +0x38 are cleared and v0 = 1.

// 0x088E9258(left = a0, kind = a1, right = a2): a comparison of two records selected by `kind` (6 or more answers 0).
// 0: v0 = (right's flag < left's flag), each flag being (record[0xC] != 0 && record[4] == 1 && 0x088E85E8(record) != 0).
// 1: v0 = word(right + 0x48) < word(left + 0x48). 2: v0 = float(right + 0x30) < float(left + 0x30). 3: v0 = unsigned
// word(left + 0xAC) < word(right + 0xAC). 4: v0 = unsigned 0x088D09CC(left + 0x30) < 0x088D09CC(right + 0x30).
// 5: with word(left + 0xC) and word(right + 0xC) both non-null, v0 = signed 0x088A595C(left[0xC] + 8) <
// 0x088A595C(right[0xC] + 8); either null answers 0.

// 0x08B3EE94(table = a0, key word = a1): inserts the 16-bit key at *a1 into the small open-addressing table the object
// holds: 0x08B2CB18(table[0xB], 0xC, 0x10) makes the node (unlinked when it answers 0). A slot i is used when its flag
// byte table[8 + i] is set and its key table[4 + i] equals the key; such a slot already holding a node answers its
// address. Otherwise the first free slot (flag byte clear, which is then set; -1 when all table[9] flags are set) takes the
// key and the node, table[0xA] counts up, and the node is linked to the nearest lower slot holding a node (node->next,
// other->previous = node, walking down from slot - 1) and to the nearest higher one among slots slot+1 .. 3
// (node->previous = other, other->next = node). v0 as the original leaves it: the found slot's address, the new slot's
// address, 0 after the search for a link, or the higher node that was linked.

// 0x088173AC(renderer = a0, data = a1, mode = a2): rebuilds a batch of sprites. renderer[1] is the display list whose
// flag word gets bit 14 cleared; the device renderer[0] starts at 7 (device[0x3A] = 7) and gets two 0x089DE054 /
// 0x089DE1BC calls with a1 = count * 4, the count being the signed half data[4]. Then, back to front (the half array at
// data + 0x558 + 2 * (count - 1) walks down), each entry `e` = signed half at the cursor, a byte `kind` = data[e] and two
// floats at data + 8 * e + 0x2288 / + 0x228C: f20 is 16.0 when kind == 1 else 0.0, 0x08B4AD64(sp + 4, 0x08CE2A04, sp + 4,
// kind, 0) is asked, and when e is the `mode` argument the display-list flag word's bit 14 becomes (kind == 1),
// 0x0896A9C4(renderer[1], sp, 0, 0, 0) is called with sp[0] = sp[1] - 20.0 and then 0x0896A9C4(renderer[1], 0, sp, 0, 0)
// with sp[0] = sp[2] - 20.0. Every entry ends with 0x089DADCC(device, index * 4) and 0x089DAFA4(device, index * 4), the
// first with f12 = sp[1] - 8.0, f13 = sp[2] - 8.0, f14 = f15 = f20, the second with (0, 0, 1, 1). v0: the last call's
// answer, or (count - 1) * 2 when there is nothing to draw.
void func_088173AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 data = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    const u32 handle = word(rt, self + 4u);
    const s32 count = signed_half(rt, data + 4u);
    const u32 bytes = static_cast<u32>(count) << 2;
    put(rt, handle + 0xE0u, word(rt, handle + 0xE0u) & ~(1u << 14));
    const u32 device = word(rt, self);
    put(rt, device + 0xE8u, 7u);
    put(rt, frame.at(0x10u), mode);
    (void)call(rt, ctx, 0x089DE054u, {device, bytes});
    (void)call(rt, ctx, 0x089DE1BCu, {device, bytes});
    if (count - 1 < 0) {
        ctx.gpr[2] = static_cast<u32>(count - 1) << 1;
        return;
    }
    u32 cursor = data + 0x558u + 2u * static_cast<u32>(count - 1);
    for (u32 i = 0; i != static_cast<u32>(count); ++i) {
        const s32 entry = signed_half(rt, cursor);
        const u32 index = i << 2;
        cursor -= 2u;
        const s32 kind = signed_byte(rt, data + static_cast<u32>(entry));
        const u32 base = data + (static_cast<u32>(entry) << 3);
        float marker = kind == 1 ? 16.0f : 0.0f;
        ctx.fpr[0] = float_at(rt, base + 0x228Cu);
        const float first = float_at(rt, base + 0x2288u);
        put_float(rt, frame.at(8u), ctx.fpr[0]);
        put_float(rt, frame.at(4u), first);
        (void)call_full(rt, ctx, 0x08B4AD64u, {frame.at(4u), 0x08CE2A04u, frame.at(4u), static_cast<u32>(kind), base});
        u32 third = 0u;  // $a2 as the asm leaves it for the two calls below: 0, or sp after the second 0x0896A9C4 call
        if (entry == static_cast<s32>(word(rt, frame.at(0x10u)))) {
            marker = 0.0f;
            third = frame.at(0u);
            const u32 flag_owner = word(rt, self + 4u);  // `lw v1, 0(fp)` again
            const u32 flags = word(rt, flag_owner + 0xE0u);
            const u32 bit = kind == 1 ? 1u : 0u;
            put(rt, flag_owner + 0xE0u, (flags & ~(1u << 14)) | (bit << 14));
            ctx.fpr[0] = float_at(rt, frame.at(4u)) - 20.0f;
            put_float(rt, frame.at(0u), ctx.fpr[0]);
            (void)call_full(rt, ctx, 0x0896A9C4u, {word(rt, self + 4u), frame.at(0u), 0u, 0u, 0u});
            ctx.fpr[0] = float_at(rt, frame.at(8u)) - 20.0f;
            put_float(rt, frame.at(0u), ctx.fpr[0]);
            (void)call_full(rt, ctx, 0x0896A9C4u, {word(rt, self + 4u), 0u, frame.at(0u), 0u, 0u});
        }
        const float x = float_at(rt, frame.at(4u)) - 8.0f;
        const float y = float_at(rt, frame.at(8u)) - 8.0f;
        (void)call_float(rt, ctx, 0x089DADCCu, {device, index, third, 0u, 0u}, {x, y, marker, marker});
        (void)call_float(rt, ctx, 0x089DAFA4u, {device, index, third, 0u, 0u}, {0.0f, 0.0f, 1.0f, 1.0f});
    }
}

// One pass of 0x08885F78 over a collection: the item count comes from the object's vtable slot 0x48 when self[0x48] is
// set, else from the half at self[0x40] + 0x10 (0 with no self[0x40]). Every item takes its index from vtable slot 0x4C
// when self[0x48] is set (else the counter itself), `word(self[0x40])[0x30] + index * 0x30` names it, and a non-null item
// whose half at +0x2E has bit 2 clear reports itself through 0x08BA6BA4(&self, &counter) and 0x08AF1DC8(first, answer,
// third). Answers the v0 the original leaves: the count's source, or the counter's last value.
u32 collection_pass(Runtime &rt, AllegrexContext &ctx, u32 self, u32 first, u32 third, u32 item_slot, u32 counter_slot) {
    const u32 object = word(rt, self + 0x48u);
    u32 count;
    if (object != 0u) {
        ctx.gpr[2] = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x48u), {object, 0u});
        count = ctx.gpr[2];
    } else {
        ctx.gpr[2] = word(rt, self + 0x40u);
        count = ctx.gpr[2] == 0u ? 0u : rt.memory().load16(ctx.gpr[2] + 0x10u);
    }
    if (static_cast<s32>(count) <= 0) return ctx.gpr[2];
    put(rt, counter_slot, 0u);
    u32 counter = 0;
    for (;;) {
        u32 index = counter;
        if (word(rt, self + 0x48u) != 0u) {
            index = call_indirect(rt, ctx, word(rt, word(rt, word(rt, self + 0x48u)) + 0x4Cu),
                                  {word(rt, self + 0x48u), index});
        }
        const u32 entry = word(rt, word(rt, self + 0x40u) + 0x30u) + index * 0x30u;
        if (entry != 0u && (rt.memory().load16(entry + 0x2Eu) & 4u) == 0u) {
            put(rt, item_slot, self);
            const u32 answer = call(rt, ctx, 0x08BA6BA4u, {item_slot, counter_slot});
            (void)call(rt, ctx, 0x08AF1DC8u, {first, answer, third});
        }
        counter = word(rt, counter_slot);
        const u32 next = counter + 1u;
        put(rt, counter_slot, next);
        if (static_cast<s32>(next) >= static_cast<s32>(count)) return counter;
        counter = next;
    }
}

// 0x08885F78(self = a0, listener = a1, first_value = a2, report = a3): with a listener, reports `self` to it through
// 0x08BA6614(&self) and 0x08AF1DC8(listener, answer, first_value) — through the stack slot at 0xC, or at +4 when
// self[0x48] is set — and with `report` set runs the collection pass (see collection_pass) over the same slots (items at
// +8 / +0). A null listener answers 0.

// 0x08882B20(out = a0, source = a1, text = a2): names one entry of source[0xC]'s descriptor list by `text` and builds
// its handle. A null text, a null source[0xC] or a descriptor 0x0889DD64(source[0xC][0x4C]) with no entries answer 0 in
// both words of `out`. Otherwise the entry list source[0xC] + 0x9C (count at +0x98) is searched with 0x08B35FD8(entry[1],
// text); a match takes entry[0xC ...) as 0xC-byte points, the matrix 0x08B4B114(source[0xC] + 0x130, sp + 0x10,
// source[0xC][0x140], [0x144], [0x148]), a 0x60-byte object (vtable 0x08CC1488, 0x08B4E734(object + 0x10, sp + 0x10))
// whose vector of points gets count * 3 elements (0x08BA51C0 to grow in place, 0x08BA5470 to reallocate), each point
// copied in, and a 0x10-byte counter (vtable 0x08CC14A8, three 1s) around it at out[1]. answers `out`.

// 0x088F9658(self = a0, source = a1, request = a2): the lazy flag at self[8] + 0x14 is filled by the object at
// self[8] + 0x10 through its vtable slot 8 (answer & 0xFF) when it is clear; then request's vtable slot 0x28 answers the
// number of items (0 ends it). With source[0x10] non-null, 0x08B1BEEC(self[8] + 0x40, source[0x10]) runs and the two
// element vectors at self[8] + 0x10 + index * 0xC + 0xC (the added count) are resized through request's slot 8: the
// smaller need grows in place (0x08BBA6AC), the larger reallocates (0x08BBB178, sp + 0x10). Then for every item request's
// slot 0xC(item, i, sp) fills sp: unless it answers non-zero or i has reached the first vector's own count, the item at
// word(first vector) + i * 0x20 is copied (8 words) to the second vector's item; otherwise 0x088FFFF8 fills it. The
// cleanup 0x08B1C324(self[8] + 0x40, the first count) ends it, and its answer is v0.

// 0x088A7CE8(self = a0, first = a1, second = a2, third = a3, f12, f13, f14): when self[0x104]'s vector is not empty (its
// word +4 differs from +8) or the object at self[0x104][0] limits f12 (its float at +0xC below f12), rebuilds a transform:
// 0x08BAE264(first + 0x50, second), 0x08BAE250(first + 0x38, sp + 0x20), 0x08BAE2B0(sp + 0x54, its pair's two words),
// 0x08BAE2FC(sp + 0x30, sp + 0x28, sp + 0x54), the view 0x08BAC230(first) — the pair whose first word is `first` — whose
// first three floats negated and fourth kept go to sp + 0x60, then 0x08BAE278(sp + 0x60, second), 0x08BAC284(sp + 0x3C,
// that pair), 0x08BAE278(sp + 0x60, third), 0x08BAC284(sp + 0x48, that pair), 0x08BAE278(sp + 0x60, sp + 0x30),
// 0x08BAE28C(sp + 8), 0x08BAC284(sp + 0x54, the pair's two words), 0x08BAE364(sp + 0x30, sp + 0x54),
// 0x08BAE294(sp + 0x70, sp + 0x3C), 0x08BAE294(sp + 0x80, sp + 0x30), 0x08BAE294(sp + 0x90, sp + 0x48) and finally
// 0x0896108C(self + 0x104, sp + 0x70) with f12/f13/f14 at sp + 0x7C/0x8C/0x9C; its answer is v0. The early exit answers
// self[0x104][0].

// 0x08B37E30(table = a0, key = a1): finds or adds the key {word(key), signed word(key + 4)} among the 16-byte records
// of the vector at table + 0x14. A record whose length table[i][4] equals the key's and whose bytes are equal is the
// answer (its index; a zero length matches immediately). Otherwise the flag bit at index table[0xC] of the bitmap
// word(key)[table[0xC] / 8] becomes the new record's byte +8 (bit = (bitmap byte >> (index % 8)) & 1), the key is copied
// into a fresh 0x08B6461C(length) block, and the record [data, length, flag, 0, 0] is either written into the record at
// table[0x18] (finish) or appended with 0x08C5086C(table + 0x14, finish, sp); the temporary is freed with 0x08B61FC0 and
// v0 = the number of records after the add, minus one.

// 0x088C64AC(start = a0, end = a1, position = a2, scale = a3, t = f12): interpolates between two nodes at t. A node
// with a clear first byte interpolates x/y linearly: position = start + t * (end - start) and, with `scale`, the answer of
// 0x08B4A430(-(end.x - start.x), end.y - start.y). Otherwise the start node's yaw at +0x24 turns into sin/cos through
// 0x08B498AC(sp, sp + 4), the start's radius at +0x18 scales them, two 0x08B4A430 calls give the angles from the start
// and the end node's position, the angle difference times t is added (a 2π wrap when it would cross), and position =
// the offset rotated by that angle through 0x08B498AC(sp + 8, sp + 0xC) — scale = |radius| (or the constant) — with
// scale = yaw + t * start[+0x2C] / radius when the radius is not zero. Both paths store position[2] (and, with a
// position, the z at +8 interpolated through the start's +0xC) at the end.

// 0x088DC32C(self = a0, flag = a1 byte, force = a2 byte): a null flag or a null self[0x640] answers 1. Otherwise, while
// 0x088E4AA8(self[0x640]) is 0: with 0x088E4A20(self[0x640]) 0 the object at self[0x148] answers through its vtable slot
// 0x70 and 0x088E49D0(self[0x640], answer) takes it, self[0x5BC] is cleared and the answer is 0; otherwise 0x08B1A844()
// non-zero answers 0 and 0x08B2E2B8(0x3E8) waits. Once the first loop is done, 0x088D9C70(self)'s pair goes to self[0x130]
// + 0x48 / + 0x4C. With `force` clear it waits until the byte self[0x130][0] is 0xFF (0x088E4A20 / 0x08B1A844 /
// 0x08B2E2B8 in the same order). Then 0x088D5E80(self + 4)'s pair goes to 0x088E6A9C(self[0x640], -, pair) and self[0x5B5]
// becomes 1, v0 = 1.

// 0x088934C4(self = a0): under the lock at self + 4 (0x08B344EC) swaps the index bytes self[0] and self[2] (each read as a
// signed byte when used below), then for each of the signed byte self[3] planes (1000 bytes apart) copies the 0x14C-byte
// row at self + 0x38 + plane * 1000 + (old self[2]) * 0x14C onto the one at (old self[0]) * 0x14C, and finally copies the
// 0x26D0-byte block at self + 0xFD8 + (old self[2]) * 0x26D0 onto the one at (old self[0]) * 0x26D0. Ends with a tail call
// of 0x08B34584(self + 4).

// 0x08AF1C40(self = a0, object = a1, mask = a2): inserts `object` into every one of the self[0x298] buckets (0x14 bytes
// each at self + 0x10, a mask word at +0x10) whose mask holds a bit of `mask`; a null mask or no buckets does nothing.
// The bucket list at self + 0xC is a chain of 0x88-byte blocks (a slot array at +8, a next block at +0x84, a back link at
// +0x80, the object at +4): an empty chain allocates one (0x08B35DA0(0x88), self + 4 and + 8 point at it), a chain whose
// last block is full (self + 0x10 == block + 0x80) gets a fresh block chained at block[0x84] and made the last one, the
// last block's object word takes `object`, the slot cursor at self + 0x10 advances by 8 (rolling over to the next block,
// or to the first slot of self + 0xC + 0x78 when the slots run out), self + 0x14 counts up, and the bucket's own list at
// bucket[8] + 4 takes the new entry (whose +0 is cleared) with its count at bucket[8] + 8.

// 0x08817C2C(self = a0, source = a1): refreshes the record block: 0x08817988(self, source) and 0x08817960(self) first,
// self[0] takes the source's first word, then for `i` in 0 .. 99 (the source's count word at +4 decides whether a record is
// copied — the cursor still advances) the 0x94-byte record at source + 8 + i * 0x94 goes through the stack (sp + 4) into
// the table at self + 4 + 0x10 + (table[1]) * 0x94, and 0x08B89DD4(self + 4, 1) runs. v0 = the cursor after the 100th
// record, source + 8 + 100 * 0x94.

// 0x088BCC9C(self = a0): one step of a level meter. object = self[9]; f1 = float(0x088DA1C8(self[3], self[4]) + 1). With
// -object[2] below 0x259 the level is recomputed: object[0x28] = -(f1 * 0.002) + 0.625 + (float(object[9][0x58E] -
// object[1][0x2A6]) / float(object[1][0x23C])) * 2.0, clamped to [0, 1]. Otherwise the flag object[0x3B] picks a
// hysteresis threshold on object[9][0x58E]: clear and below 3/4 of object[1][0x2A6] sets it, set and not below 15/16
// clears it; setting adds (f1 * -0.2 + 5) * object[8][0x4F4] to object[0x28] (clamped to 1), clearing subtracts
// (f1 * -0.4 + 10) * object[8][0x4F4] (clamped to 0). v0 is the `lhu` the path ends with.

// 0x088890AC(self = a0): for every one of the 0x088884D4(self) records (none for a non-positive answer) two passes over
// self's vtable slots 0x28 and 0x30: slot(sp, self, index) fills the pair at sp, the object at sp[0] is destroyed through
// its vtable slot 0x30 when not null, and the pair at sp[1] is released — the count at +4 decremented (ll/sc, the old
// value in hand) and, when it was 1, the object destroyed through its slot 8 followed by the same on +8 (slot 0xC). v0 is
// the last call's answer.

// 0x088763E8(self = a0): clears self's first word and the five 8-byte pairs at self + 4 (to +0x2C), then five times: a
// 0x38-byte object (vtable 0x08CBFCF8, cleared words, two 0x08D752A4 words at +0xC / +0x10, zeros from +0x14, bit 16 of
// the word at +0x24 cleared, 0x08D752A4 at +0x30) and a 0x10-byte counter (vtable 0x08CBFD78, three 1s and the object at
// +0xC) are paired by 0x08B8E380(sp + 4, object, object) and installed at self + 4 + 8 * i through sp, and the pair that
// was there (self + 4) is released: its count +4 decremented, its object's slot 8 run when it was the last one and +8 the
// same (slot 0xC). v0 = 5, the loop's limit.

// 0x0887EEF0(self = a0, first = a1, command = a2): the command dispatcher. 0x0886A9A0(self, 5) first, then
// 0x08870A38(self[0x74] + 0x28, first, command) and 0x08884788(self[0x74] + 0x3C, first, command): a non-zero answer ends
// it. The four-character code 0x08AC2690(command) picks: "ANIM" sets bits 5..7 of sp + 0x1C and reports 0x0886F854(sp +
// 0x1C, first, command) through 0x0886F894(scope, sp + 0x1C); "INTM" parses sp + 0x14 and calls 0x08881D28(self[0x74],
// 0x08AC2894(result)); "CRST" the same with 0x08881D04(self[0x74], f12 = 0x08AC28E8(result)); "CASA" with
// 0x08881A5C(self[0x74], f12); "CWHL" builds sp + 0xC and sp + 8 with 0x08AC2730 / 0x08AC2A8C / 0x08AC2910 and, when
// sp + 0x18 is set, calls 0x08881D84(self[0x74], that word, the byte at sp). Every parse starts with
// 0x08AC2730(buffer, command, 0) and ends with 0x08AC26DC(buffer).

// 0x08C50F00(header = a0, query = a1): the lower-bound walk of a red-black tree whose root is header[2] and whose nodes
// are {left at +8, right at +0xC, short-string byte at +0x10, key at +0x14: data, length}. The answer (v0) is `header + 4`
// for an empty tree, else the last node whose way went left. A node's key is compared with query + 4 (data at +0, length at
// +4, its own first byte at query + 0): a node byte that marks a short string and a query byte that does not (or the other
// way round) decides without reading, a shorter node key goes right and a longer one left, then the first bytes and, when
// they are equal, the rest (index 1 on) are compared: a smaller node byte goes right, anything else left. Every path left
// keeps the node as the answer first.

} // namespace
} // namespace new_batch_main_113_s3
} // namespace gt::game

#define NEW113(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_113_s3::name, gt::ReturnKind::kind)
NEW113(0x088173ACu, func_088173AC, Word);
