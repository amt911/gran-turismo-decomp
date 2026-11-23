// New batch, main session 701: functions no file had decompiled (or whose earlier draft never compared), written by
// hand as structured C from `tools.disasm`. Draft only: the differential gate is run by the verifier, not here.
//
// Conventions: every call sets only the argument registers the original sets before the `jal` (the other ones keep
// the caller's value, or the previous callee's for the `a1` two of these pass on); a `jal` / `jalr` delay slot runs
// BEFORE the call; a plain branch's delay slot runs on both paths, a `*l` form's only when taken; `v0` (and `v1` /
// `f0` where a caller reads them) is left as the original leaves it on every exit path. The dead stack is not
// reproduced; the frames a callee reads or writes are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_701 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, keeping the whole result: v1 (the high word of a 64-bit answer, or an output half) and a1 (what the
// callee left there, which a later call in these functions reads again).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the address the caller loaded (the callee's own entry, which
// a callee that never writes v0 returns), and afterwards v0 / v1 / f0 are the callee's, as after the `jalr`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;  // what the `lw v0, slot(vtable)` left there: the callee's own entry
    return call_full(rt, ctx, target, arguments).v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// The `ll` / `addiu` / `sc` loop these destructors inline: the word at `address` drops by one, and the answer is the
// old value (the loop is retried until the store goes through).
u32 decrement_refcount(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// --- 0x08BAFF8C, 0x08B98B8C, 0x08BA6C60, 0x08BA6E6C ---
// The shared destructor shape (a0 = object): `first_vtable` goes to *object (before that, with `release`, the
// handler at +8 is released through it), 0x08CC2F78 replaces it, and the four reference-counted members at +0x28,
// +0x20, +0x14, +0x0C are released in that order. A member's count at +4 drops; when that was the last one its
// vtable +8 runs, then its count at +8 drops and at zero the vtable +0xC runs. With `member_tail` the fourth
// member's +0xC call is the function's tail call instead (the frame is popped first, v0 = the member's vtable);
// without it the four are plain calls and the function ends with a tail call to `final_tail` (0x08B64654) with the
// object. v0 = 1 when a count was not the last one, 0x08CC2F78 when nothing was released, otherwise the last
// call's result. 0x08BAFF8C has neither handler nor final tail; 0x08B98B8C releases its handler with a1 untouched,
// 0x08BA6C60 / 0x08BA6E6C with a1 = 0.
void destroy_object(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 release, bool zero_release_argument,
                    bool member_tail, u32 final_tail) {
    const u32 self = ctx.gpr[4];
    const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
    u32 v0 = 0x08CC2F78u;
    u32 tail_target = 0u;
    u32 tail_v0 = 0u;
    u32 tail_argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        const u32 handler = release != 0u ? word(rt, self + 0x8u) : 0u;
        put(rt, self, first_vtable);
        if (handler != 0u) {
            if (zero_release_argument) call(rt, ctx, release, {handler, 0u});
            else call(rt, ctx, release, {handler});
        }
        u32 member = word(rt, self + 0x28u);
        if (release != 0u) put(rt, self, 0x08CC2F78u);
        for (unsigned i = 0; i < 4u; ++i) {
            if (member != 0u) {
                if (decrement_refcount(rt, member + 4u) != 1u) {
                    v0 = 1u;
                } else {
                    v0 = call_virtual(rt, ctx, word(rt, word(rt, member) + 8u), {member});
                    if (decrement_refcount(rt, member + 8u) != 1u) {
                        v0 = 1u;
                    } else {
                        const u32 table = word(rt, member);
                        const u32 target = word(rt, table + 0xCu);
                        if (member_tail && i == 3u) {
                            tail_target = target;
                            tail_v0 = table;
                            tail_argument = member;
                        } else {
                            v0 = call_virtual(rt, ctx, target, {member});
                        }
                    }
                }
            }
            if (i + 1u < 4u) member = word(rt, self + offsets[i + 1u]);
        }
    }
    if (tail_target != 0u) {
        ctx.gpr[2] = tail_v0;
        tail_call(ctx, tail_target, {tail_argument});
        return;
    }
    ctx.gpr[2] = v0;
    if (final_tail != 0u) tail_call(ctx, final_tail, {self});
}
void func_08BAFF8C(Runtime &rt, AllegrexContext &ctx) {
    destroy_object(rt, ctx, 0x08CC2F78u, 0u, false, true, 0u);
}
void func_08B98B8C(Runtime &rt, AllegrexContext &ctx) {
    destroy_object(rt, ctx, 0x08CBFBC8u, 0x08AF75A0u, false, true, 0u);
}
void func_08BA6C60(Runtime &rt, AllegrexContext &ctx) {
    destroy_object(rt, ctx, 0x08CC1768u, 0x08AF8AB0u, true, true, 0u);
}
void func_08BA6E6C(Runtime &rt, AllegrexContext &ctx) {
    destroy_object(rt, ctx, 0x08CC1768u, 0x08AF8AB0u, true, false, 0x08B64654u);
}

// --- 0x08C35D44 ---
// a0 = position, a1 = limit, a2 = pivot element of a quicksort over 0x0C-byte elements: walks `position` forward
// while its key (the word at +0x14 of the node the word at +4 points to) is below the pivot's, then walks `limit`
// backward while the pivot's key is below, and swaps the two elements through the temporary based at sp+4
// (0x08AAE214 copies the pointer field in, 0x08A5BAD8 assigns it, 0x08A5B9EC destroys the temporary) until the
// positions cross; 0x08B35FD8(nothing, node) < 0 decides the ties in both directions. Every node pointer is
// asserted non-null (0x08A5BB7C, message 0x08CB39CC). v0 = the position where they crossed.
void func_08C35D44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    u32 forward = ctx.gpr[4];
    u32 backward = ctx.gpr[5];
    const u32 pivot = ctx.gpr[6];
    const u32 temp = frame.at(0x04u);
    const auto assert_node = [&]() { call(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu}); };
    const auto key = [&](u32 node) { return static_cast<s32>(word(rt, node + 0x14u)); };
    for (;;) {
        // Forward: while this element's key is below the pivot node's.
        for (;;) {
            const u32 node = word(rt, forward + 4u);
            u32 other = word(rt, pivot + 4u);
            if (node == 0u) {
                assert_node();
                other = word(rt, pivot + 4u);
            }
            const s32 node_key = key(node);  // the `bnez $s0` delay slot: before the null check's assert
            if (other == 0u) assert_node();
            if (node_key < key(other)) {
                forward += 0xCu;
                continue;
            }
            break;
        }
        // One more look: the pivot's key below this element's sends it straight to the backward walk, otherwise
        // 0x08B35FD8 decides whether it moves on.
        u32 node = word(rt, forward + 4u);
        u32 other = word(rt, pivot + 4u);
        if (node == 0u) {
            assert_node();
            other = word(rt, pivot + 4u);
        }
        const s32 node_key = key(node);
        if (other == 0u) assert_node();
        if (!(key(other) < node_key)) {
            if (static_cast<s32>(call(rt, ctx, 0x08B35FD8u, {word(rt, forward), word(rt, pivot)})) < 0) {
                forward += 0xCu;
                continue;
            }
        }
        // Backward: while the pivot node's key is below this element's; then one look with 0x08B35FD8 deciding
        // whether to step back again.
        for (;;) {
            u32 previous = word(rt, pivot + 4u);
            if (previous == 0u) {
                assert_node();
                previous = word(rt, pivot + 4u);
            }
            backward -= 0xCu;
            u32 entry = word(rt, backward + 4u);
            if (entry == 0u) assert_node();
            const s32 pivot_key = key(previous);
            if (pivot_key < key(entry)) continue;
            previous = word(rt, pivot + 4u);
            if (previous == 0u) {
                assert_node();
                previous = word(rt, pivot + 4u);
            }
            entry = word(rt, backward + 4u);
            if (entry == 0u) assert_node();
            const s32 again = key(previous);
            if (key(entry) < again) break;
            if (static_cast<s32>(call(rt, ctx, 0x08B35FD8u, {word(rt, pivot), word(rt, backward)})) >= 0) break;
        }
        if (!(forward < backward)) {
            ctx.gpr[2] = forward;
            return;
        }
        // Swap the two 0x0C-byte elements through sp+0 (the word), sp+4 (the pointer field) and sp+8 (the byte).
        put(rt, frame.at(0x00u), word(rt, forward));
        call(rt, ctx, 0x08AAE214u, {temp, forward + 4u});
        put8(rt, frame.at(0x08u), rt.memory().load8(forward + 8u));
        put(rt, forward, word(rt, backward));
        if (forward + 4u != backward + 4u) call(rt, ctx, 0x08A5BAD8u, {forward + 4u, word(rt, backward + 4u)});
        put8(rt, forward + 8u, rt.memory().load8(backward + 8u));
        put(rt, backward, word(rt, frame.at(0x00u)));
        if (backward + 4u != temp) call(rt, ctx, 0x08A5BAD8u, {backward + 4u, word(rt, frame.at(0x04u))});
        put8(rt, backward + 8u, rt.memory().load8(frame.at(0x08u)));
        call(rt, ctx, 0x08A5B9ECu, {temp});
        forward += 0xCu;
    }
}

// --- 0x08C70A50 ---
// a0 = object, a1 = argument: builds the temporary at sp+0x20 (0x08C70314) and, through the virtual slot 3 (slot 4
// when the mask word at +0xC gives 0x40 or 8) of the holder at +0x80 of the sub-object at a0 + *(*(a0) - 0xC), asks
// the holder to accept the temporary at sp+8 (sp+0x18 for slot 4), the sub-object, its signed byte at +0x74 and the
// argument; when the answer's second half is non-zero, bit 0 of the sub-object's +0x14 goes up through 0x08C54CFC.
// The +0x75 flag of the sub-object selects 0x08C5477C (0x20) as the selector source first. Then, when the +0x2000
// bit of the temporary's head (at temporary + *(*(temporary) - 0xC)) is set and 0x08B62318 answers non-zero, the
// temporary's +0x78 object is asked through virtual slot 6 and a -1 answer sets bit 0 too. v0 = a0, except when the
// holder is null: that path ends in 0x08B5A9FC (noreturn) and v0 is its result.
void func_08C70A50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    call(rt, ctx, 0x08C70314u, {frame.at(0x20u), self});
    u32 v1 = word(rt, frame.at(0x24u));
    if (rt.memory().load8(frame.at(0x20u)) != 0u) {
        u32 object = self + word(rt, word(rt, self) - 0xCu);
        if (rt.memory().load8(object + 0x75u) == 0u) {
            put8(rt, object + 0x74u, call(rt, ctx, 0x08C5477Cu, {object, 0x20u}));
            put8(rt, object + 0x75u, 1u);
            object = self + word(rt, word(rt, self) - 0xCu);
        }
        const u32 selector = static_cast<u32>(signed_byte(rt, object + 0x74u));
        const u32 flags = word(rt, object + 0xCu) & 0x4Au;
        const u32 holder = word(rt, object + 0x80u);
        if (holder == 0u) {
            ctx.gpr[2] = call(rt, ctx, 0x08B5A9FCu);
            return;
        }
        const u32 table = word(rt, holder);
        u32 answer;
        if (flags == 0x40u || flags == 0x08u) {
            put8(rt, frame.at(0x1Cu), word(rt, object + 0x78u) < 1u ? 1u : 0u);
            put(rt, frame.at(0x18u), word(rt, object + 0x78u));
            answer = call_virtual(rt, ctx, word(rt, table + 0x10u),
                                  {holder, frame.at(0x18u), object, selector, argument});
        } else {
            put8(rt, frame.at(0x0Cu), word(rt, object + 0x78u) < 1u ? 1u : 0u);
            put(rt, frame.at(0x08u), word(rt, object + 0x78u));
            answer = call_virtual(rt, ctx, word(rt, table + 0x0Cu),
                                  {holder, frame.at(0x08u), object, selector, argument});
        }
        (void)answer;
        put(rt, frame.at(0x34u), ctx.gpr[3]);  // `sw v1` then `lbu v1` of the same slot
        const u32 flag = rt.memory().load8(frame.at(0x34u));
        if (flag != 0u) {
            const u32 sub = self + word(rt, word(rt, self) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {sub, word(rt, sub + 0x14u) | 1u});
        }
        v1 = word(rt, frame.at(0x24u));
    }
    const u32 head = word(rt, word(rt, v1) - 0xCu) + v1;
    if ((word(rt, head + 0xCu) & 0x2000u) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    if (call(rt, ctx, 0x08B62318u) != 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 base = word(rt, frame.at(0x24u));
    const u32 slot = word(rt, base + word(rt, word(rt, base) - 0xCu) + 0x78u);
    if (slot != 0u) {
        const u32 table = word(rt, slot);
        if (call_virtual(rt, ctx, word(rt, table + 0x18u), {slot}) == 0xFFFFFFFFu) {
            const u32 again = word(rt, frame.at(0x24u));
            const u32 sub = again + word(rt, word(rt, again) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {sub, word(rt, sub + 0x14u) | 1u});
        }
    }
    ctx.gpr[2] = self;
}

// --- 0x0886D3AC ---
// a0 = a table owner, a1 = key, a2 = value: looks the key up in the ordered map body at *(a0) + 0x1C4 (0x08B93AB0
// with the key's address in the frame at sp+0x120) and, when the answer sits before the key or is the end marker
// (*(a0) + 0x1C8), builds a node through 0x08B9432C / 0x08B94ED0 with the key at sp+0x10, releases the two
// temporaries whose heads are not the sentinel 0x08D75298 (0x08B60804 > 0 keeps them, else 0x08B93554) and stores
// the built node's +0x14 through 0x08B945C4(a2's value from 0x08B35F60). A non-zero key ends there; key 0 formats
// through 0x08930170 / 0x08930EBC and reports through 0x0886C44C. v0 = the last call's result.
void func_0886D3AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x150u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    put(rt, frame.at(0x120u), key);
    const u32 container = word(rt, self + 0x4u);
    const u32 body = container + 0x1C4u;
    const u32 found = call(rt, ctx, 0x08B93AB0u, {body, frame.at(0x120u)});
    u32 element = found;
    constexpr u32 kEmptyIterator = 0x08D75298u;  // the map's empty-node sentinel, built as lui/addiu
    if (container + 0x1C8u == found || static_cast<s32>(key) < static_cast<s32>(word(rt, found + 0x10u))) {
        put(rt, frame.at(0x04u), kEmptyIterator + 0xCu);  // the sentinel node advanced to its data
        put(rt, frame.at(0x10u), key);
        call(rt, ctx, 0x08B9432Cu, {frame.at(0x14u), frame.at(0x04u)});
        element = call(rt, ctx, 0x08B94ED0u, {body, found, frame.at(0x10u)});
        const u32 head = word(rt, frame.at(0x14u));
        if (head - 0xCu != kEmptyIterator &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {head - 0xCu, frame.at(0x01u)});
        }
        const u32 next_head = word(rt, frame.at(0x04u));
        if (next_head - 0xCu != kEmptyIterator &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {next_head - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {next_head - 0xCu, frame.at(0x00u)});
        }
    }
    const u32 built = call(rt, ctx, 0x08B35F60u, {value});
    call(rt, ctx, 0x08B945C4u, {element + 0x14u, value, built});
    if (key != 0u) return;
    const GuestResult first = call_full(rt, ctx, 0x08930170u, {value});
    const GuestResult written = call_full(rt, ctx, 0x08930EBCu,
                                          {first.v0, first.v1, frame.at(0x08u), frame.at(0x0Cu)});
    // 0x0892C8B8 / 0x0892C880 get only a0 from here: a1 is whatever 0x08930EBC left in it.
    if (static_cast<s32>(word(rt, frame.at(0x0Cu))) >= 0) {
        call(rt, ctx, 0x0892C8B8u, {word(rt, frame.at(0x0Cu)), written.a1});
        call(rt, ctx, 0x0886C44Cu, {self, 0x08C9F764u, ctx.gpr[2]});
    } else if (static_cast<s32>(word(rt, frame.at(0x08u))) >= 0) {
        call(rt, ctx, 0x0892C880u, {word(rt, frame.at(0x08u)), written.a1});
        call(rt, ctx, 0x0886C44Cu, {self, 0x08C9F764u, ctx.gpr[2]});
    } else {
        call(rt, ctx, 0x0886C44Cu, {self, 0x08C9F764u, 0x08C8913Cu});
    }
    call(rt, ctx, 0x089311ECu, {first.v0, first.v1, frame.at(0x18u), 0x100u});
    call(rt, ctx, 0x0886C44Cu, {self, 0x08C9F774u, frame.at(0x18u)});
}

// --- 0x0896F3B4 ---
// a0 = object, a1 / a2 = two values: when bit 2 of the object's +0x60 flag word is clear v0 = 0. Otherwise it builds
// the query at sp+0x14 (0x08A76AA0), initialises sp+0x10 from 0x08CA2B10 (0x08A69B3C), runs 0x08A7BFD0(self,
// sp+0x14, sp+0x10), destroys sp+0x10 (0x08A69D68 / 0x08A5B9EC), and when the query object at sp+0x14 is non-null
// builds sp+0x18 and the two elements at sp+0x1C / sp+0x20, copies a1 and a2 into temporaries (0x08A76AAC, the
// pointer assigned through 0x08A5BAD8 unless the target already holds it, the temporary destroyed by 0x08A5B9EC),
// and asks the query object's virtual slot 0xCC with (sp+0x18, 2, sp+0x1C). The word at sp+0x18, when non-null, is
// asked through its virtual slot 0x3C and that answer is v0; the builds are destroyed in reverse order. v0 = 0 on
// every other path.
void func_0896F3B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 first_value = ctx.gpr[5];
    const u32 second_value = ctx.gpr[6];
    if ((word(rt, self + 0x60u) & 4u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0x14u)});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0x10u), 0x08CA2B10u});
    call(rt, ctx, 0x08A7BFD0u, {self, frame.at(0x14u), frame.at(0x10u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0x10u)});
    if (word(rt, frame.at(0x14u)) == 0u) {
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0x18u)});
    for (u32 at = frame.at(0x1Cu); at != frame.at(0x24u); at += 4u) call(rt, ctx, 0x08A76AA0u, {at});
    put(rt, frame.at(0x08u), first_value);
    call(rt, ctx, 0x08A76AACu, {frame.at(0x0Cu), frame.at(0x08u)});
    if (frame.at(0x1Cu) != frame.at(0x0Cu)) {
        call(rt, ctx, 0x08A5BAD8u, {frame.at(0x1Cu), word(rt, frame.at(0x0Cu))});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0Cu)});
    put(rt, frame.at(0x00u), second_value);
    call(rt, ctx, 0x08A76AACu, {frame.at(0x04u), frame.at(0x00u)});
    if (frame.at(0x20u) != frame.at(0x04u)) {
        call(rt, ctx, 0x08A5BAD8u, {frame.at(0x20u), word(rt, frame.at(0x04u))});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x04u)});
    const u32 holder = word(rt, frame.at(0x14u));
    u32 table = word(rt, holder);  // the `bnel` delay slot: before the null check's assert
    if (holder == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u});
        table = word(rt, holder);
    }
    u32 result = 0u;
    call_virtual(rt, ctx, word(rt, table + 0xCCu), {holder, frame.at(0x18u), 2u, frame.at(0x1Cu)});
    const u32 inner = word(rt, frame.at(0x18u));
    if (inner != 0u) {
        result = call_virtual(rt, ctx, word(rt, word(rt, inner) + 0x3Cu), {inner});
    }
    for (u32 at = frame.at(0x20u);; at -= 4u) {
        call(rt, ctx, 0x08A5B9ECu, {at});
        if (at == frame.at(0x1Cu)) break;
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    ctx.gpr[2] = result;
}

// --- 0x08C4E244 ---
// a0 = a typed value (type tag at +0, data pointer at +4), a1 = where the value goes: the tag is compared against
// the twelve registered type descriptors (each query answers its own id) and the first match stores the pointed-to
// value converted to that type (a float as `trunc.w.s` of it, a 64-bit pair through 0x08B71DC8, signed byte, byte,
// signed half, half, then words, a byte and a signed byte). v0 = 1 when something was stored, 0 when no type
// matched. The tag is read before each query, in the `jal` delay slot.
void func_08C4E244(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    u32 tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            const u32 converted = ctx.fpu_float_to_word(float_at(rt, data), 1u);
            put_float(rt, out, static_cast<float>(static_cast<s32>(converted)));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, call(rt, ctx, 0x08B71DC8u, {word(rt, data), word(rt, data + 4u)}));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC473Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, static_cast<u32>(signed_byte(rt, data)));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC48B4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, rt.memory().load8(data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC45C4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, static_cast<u32>(signed_half(rt, data)));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC444Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, unsigned_half(rt, data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC42D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, word(rt, data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, word(rt, data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC415Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, word(rt, data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, word(rt, data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, rt.memory().load8(data));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, out, static_cast<u32>(signed_byte(rt, data)));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    ctx.gpr[2] = 0u;
}

// --- 0x08C4D2E4 ---
// a0 = a typed value (type tag at +0, data pointer at +4), a1 = the value byte: the setter sibling of 0x08C4E244.
// The tag selects which descriptor's store runs: a float made from the byte, a 64-bit value through 0x08B71CE0
// (0x08B71328 with a3 = 0x40700000 when the byte is negative), a byte, a byte, a halfword, a halfword, a word, a
// word, a word pair, a word pair, a byte, a byte. v0 = 1 when something was stored, 0 when no type matched.
void func_08C4D2E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    const u32 signed_value = static_cast<u32>(static_cast<std::int8_t>(value));
    u32 tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put_float(rt, data, static_cast<float>(value));
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            call_full(rt, ctx, 0x08B71CE0u, {signed_value});
            u32 low = ctx.gpr[2];
            u32 high = ctx.gpr[3];
            if (static_cast<s32>(signed_value) < 0) {
                call_full(rt, ctx, 0x08B71328u, {low, high, 0u, 0x40700000u});
                low = ctx.gpr[2];
                high = ctx.gpr[3];
            }
            put(rt, data, low);
            put(rt, data + 4u, high);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC473Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC48B4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC45C4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put16(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC444Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put16(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC42D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC415Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            put(rt, data + 4u, 0u);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            put(rt, data + 4u, 0u);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            ctx.gpr[2] = 1u;
            return;
        }
    }
    ctx.gpr[2] = 0u;
}

// --- 0x08A0F5D4 ---
// a0 = a mode, a1 = a selector: mode 1 with selector 0xFFFF runs the init batch (0x08A92114 with six arguments,
// 0x08B28DCC, 0x08B2095C, 0x0897D534, then six 64-bit constants copied to the frame and formatted by 0x08C14850);
// mode 0 with selector 0xFFFF ends in a tail call of 0x08B28DC4 with the state 0x08CF61B0; every other combination
// returns 0xFFFF (the init batch returns the last 0x08C14850's result).
void func_08A0F5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        call(rt, ctx, 0x08A92114u,
             {0x08CF612Cu, 0x08CA96B4u, 0x78u, 0x08A0F050u, 0x08A11700u, 0x08A0F074u});
        call(rt, ctx, 0x08B28DCCu, {0x08CF61B0u});
        call(rt, ctx, 0x08B2095Cu, {0x08CF61A8u, 0x08C8E004u, 0x10u});
        call(rt, ctx, 0x0897D534u, {0x08CF611Cu, 0x08CA96B4u, 0x08A101D8u, 0x08A10194u});
        static constexpr u32 kValues[] = {0x08C8E138u, 0x08C8E130u, 0x08C8E128u,
                                          0x08C8E120u, 0x08C8E118u, 0x08C8E110u};
        static constexpr u32 kDestinations[] = {0x08CF6198u, 0x08CF6188u, 0x08CF6178u,
                                                0x08CF6168u, 0x08CF6158u, 0x08CF6148u};
        static constexpr u32 kFormats[] = {0x08CA96BCu, 0x08CA96CCu, 0x08CA96D4u,
                                           0x08CA9604u, 0x08CA96E4u, 0x08CA96FCu};
        static constexpr u32 kSlots[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u, 0x0u};
        for (unsigned i = 0; i < 6u; ++i) {
            put(rt, frame.at(kSlots[i]), word(rt, kValues[i]));
            put(rt, frame.at(kSlots[i]) + 4u, word(rt, kValues[i] + 4u));
            call(rt, ctx, 0x08C14850u,
                 {kDestinations[i], kFormats[i], frame.at(kSlots[i]), 0x08CF611Cu});
        }
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (mode == 0u && selector == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CF61B0u});
}

} // namespace
} // namespace new_batch_main_701
} // namespace gt::game

#define NEW701(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_701::name, gt::ReturnKind::kind)
NEW701(0x08BAFF8Cu, func_08BAFF8C, Word);
NEW701(0x08C35D44u, func_08C35D44, Word);
NEW701(0x08C70A50u, func_08C70A50, Word);
NEW701(0x0886D3ACu, func_0886D3AC, Word);
NEW701(0x0896F3B4u, func_0896F3B4, Word);
NEW701(0x08BA6E6Cu, func_08BA6E6C, Void);
NEW701(0x08C4E244u, func_08C4E244, Word);
NEW701(0x08C4D2E4u, func_08C4D2E4, Word);
NEW701(0x08B98B8Cu, func_08B98B8C, Void);
NEW701(0x08BA6C60u, func_08BA6C60, Void);
NEW701(0x08A0F5D4u, func_08A0F5D4, Word);
