// ---- from main-session batch 459 (draft c3320e81ac2363cf2e13331802c7d9e710407e7f) ----
// Main-session batch 459: functions drafted before (and mismatched the gate) or skipped as too hard, all re-read from
// tools.disasm. Draft only: not through the differential gate.
//  - 0x08C78E68 takes the old draft of commit 0c7c062 (new_batch_main_26.cpp) as a starting point; the gate saw v0
//    differ (original 0, draft 1) and the asm writes v0 on every exit (-1 from the descriptor setup, the stream pointer
//    after the reset, the fill's new end-of-area), so every exit sets it here.
//  - 0x08C515B4, 0x08A8CE2C, 0x08B43B3C are new: the tree insert with its inlined key comparator, the visitor erase with
//    the delay slots that carry the previous call's result, and the per-slot dispatch with its 64-bit window test.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_459 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08C515B4 (a0 = the map, a1 = the key): the unique insert, the (node, inserted) pair in v0 / v1 like the original.
// The key object is a marker byte at +0, a signed length at +8 and the characters the word at +4 points to; the ordering
// is marker first, then the length, then the bytes (a marker-zero key sorts lowest). The tree object holds its header at
// +4 (the end node), the root at +8 (the header's parent) and begin() at +0xC; a node is colour +0, parent +4, left +8,
// right +0xC and its key at +0x10.
// The descended position y is the header itself when the tree is empty; when the last step went left the predecessor is
// taken first (0x08B5F174); the insert itself is 0x08C51360(x = 0, y, key).
// The bool of the pair is written as one byte to the frame and read back as the whole word (the original does `sb` then
// `lw`), so v1 carries what the rest of that word held.

// 0x08C78E68 (a0 = the stream buffer, a1 = the container the lookup index comes from): the buffer's underflow. The index
// from 0x08B5C2B0(0x08D721C8) picks an element out of a1's table twice: a failed first lookup leaves the element zero and
// skips the second, a failed second one reports through 0x08B5A9FC (which either returns and stores the element or resets
// the area). 0x08B61534(self + 0x24) then decides whether the buffer still runs; the element is grown through the object
// at +0x90 (its virtual +0x14) and, per the bytes at +0x81 / +0x82, either the read area is filled (the object's virtuals
// +0x18 / +0x1C) or reset, or an eight-word descriptor from self's virtual +0x10 decides between the element and zero.
// The element lands at +0x90. v0 is what the asm leaves on each exit: the last call's result, the stream pointer
// (0x08C78FE8) after the reset, the new end of the read area after the fill, -1 after the descriptor setup.
void func_08C78E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    u32 element = 0u;

    // 0x08C78FD8: no stream object is left — the area becomes the empty one the stream answers, or +0x90 is zeroed.
    const auto reset_area = [&] {
        if (call(rt, ctx, 0x08C76B7Cu, {self}) == 0u) {
            put(rt, self + 0x90u, 0u);
            return;
        }
        const u32 stream = word(rt, self + 0x78u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x0Cu, stream);
        put(rt, self + 0x04u, stream);
        put(rt, self + 0x08u, stream);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x90u, element);
        ctx.gpr[2] = stream;
    };
    // 0x08C79098: the object at +0x90 hands the bytes it holds to the area, what is left of the old area is compacted and
    // the read area is set up from the six words at +0x30..+0x44. v0 = the new end of the area (also what +0xA0 gets).
    const auto fill_area = [&] {
        const u32 object = word(rt, self + 0x90u);
        const u32 base = word(rt, self + 0x94u);
        const u32 count = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu),
                                        {object, self + 0x60u, base, word(rt, self + 0x9Cu),
                                         word(rt, self + 0x08u) - word(rt, self + 0x04u)});
        const u32 position = base + count;
        put(rt, self + 0x9Cu, position);
        u32 start = word(rt, self + 0xA0u) - position;
        if (start != 0u) {
            (void)call(rt, ctx, 0x08B79BACu, {word(rt, self + 0x94u), position, start});
        } else {
            start = 0u;
        }
        const u32 area = word(rt, self + 0x94u);
        const u32 stream = word(rt, self + 0x78u);
        const u32 w0 = word(rt, self + 0x30u);
        const u32 w1 = word(rt, self + 0x34u);
        const u32 w2 = word(rt, self + 0x38u);
        const u32 w3 = word(rt, self + 0x3Cu);
        const u32 w4 = word(rt, self + 0x40u);
        const u32 w5 = word(rt, self + 0x44u);
        put(rt, self + 0xA0u, area + start);
        put(rt, self + 0x0Cu, stream);
        put(rt, self + 0x60u, w0);
        put(rt, self + 0x64u, w1);
        put(rt, self + 0x68u, w2);
        put(rt, self + 0x6Cu, w3);
        put(rt, self + 0x70u, w4);
        put(rt, self + 0x74u, w5);
        put(rt, self + 0x9Cu, area);
        put(rt, self + 0x04u, stream);
        put(rt, self + 0x08u, stream);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x48u, w0);
        put(rt, self + 0x4Cu, w1);
        put(rt, self + 0x50u, w2);
        put(rt, self + 0x54u, w3);
        put(rt, self + 0x58u, w4);
        put(rt, self + 0x5Cu, w5);
        put(rt, self + 0x90u, element);
        ctx.gpr[2] = area + start;
    };
    // 0x08C79008: self's virtual +0x10 fills an eight-word descriptor at sp + 0x20 (t1 = word(self + 0x2C) too); the
    // descriptor is copied down to sp + 0 and the area keeps the element unless its first two words are the -1 pair.
    // v0 = -1 on every exit here.
    const auto setup_area = [&] {
        const u32 slot = word(rt, word(rt, self) + 0x10u);
        (void)call_indirect(rt, ctx, slot, {frame.at(0x20u), self, 0u, 0u, 1u, word(rt, self + 0x2Cu)});
        for (u32 index = 0; index < 8u; ++index) put(rt, frame.at(index * 4u), word(rt, frame.at(0x20u + index * 4u)));
        const u32 first = word(rt, frame.at(0x20u));
        const u32 second = word(rt, frame.at(0x24u));
        ctx.gpr[2] = 0xFFFFFFFFu;
        if (first != 0xFFFFFFFFu || second != first) {
            put(rt, self + 0x90u, element);
            return;
        }
        put(rt, self + 0x90u, 0u);
    };
    // 0x08C78FC8: the report throws; a zero answer stores the element, anything else resets the area.
    const auto late_throw = [&] {
        const u32 thrown = call(rt, ctx, 0x08B5A9FCu, {});
        if (thrown == 0u) {
            put(rt, self + 0x90u, element);
            return;
        }
        reset_area();
    };

    // 0x08C78E8C: the first lookup (0x08C78FC0: a missing index leaves the element zero). Its element only decides
    // whether the second lookup runs — the element used below is the second one (s3, still zero here).
    bool found = false;
    {
        const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721C8u});
        ctx.gpr[4] = index;
        const u32 table = word(rt, source);
        if (index < word(rt, table + 8u)) found = word(rt, word(rt, table + 4u) + index * 4u) != 0u;
    }
    if (found) {
        // 0x08C78EC8: the same lookup again; this one's element is the one used.
        const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721C8u});
        ctx.gpr[4] = index;
        const u32 table = word(rt, source);
        u32 again = 0u;
        if (index < word(rt, table + 8u)) again = word(rt, word(rt, table + 4u) + index * 4u);
        if (again == 0u) {
            late_throw();
            return;
        }
        element = again;
    }
    // 0x08C78EFC: does the buffer still run?
    if (call(rt, ctx, 0x08B61534u, {self + 0x24u}) == 0u) {
        put(rt, self + 0x90u, element);
        return;
    }
    const u32 flag81 = rt.memory().load8(self + 0x81u);
    if (flag81 == 0u && rt.memory().load8(self + 0x82u) == 0u) {
        // 0x08C78F54 with v0 = 0 then 0x08C78FD0: nothing left to stream, the element stays.
        ctx.gpr[2] = 0u;
        put(rt, self + 0x90u, element);
        return;
    }
    // 0x08C78F28: grow through the object at +0x90.
    const u32 object = word(rt, self + 0x90u);
    if (object == 0u) {
        ctx.gpr[4] = object;
        late_throw();
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}) == 0xFFFFFFFFu) {
        put(rt, self + 0x90u, 0u);
        return;
    }
    if (rt.memory().load8(self + 0x81u) == 0u) {
        // 0x08C78F54 with v0 = byte(self + 0x82) (which is non-zero here): the area resets.
        ctx.gpr[2] = rt.memory().load8(self + 0x82u);
        reset_area();
        return;
    }
    // 0x08C78F5C: the grown object answers its +0x18 virtual.
    const u32 stream_object = word(rt, self + 0x90u);
    if (stream_object == 0u) {
        ctx.gpr[4] = stream_object;
        late_throw();
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, stream_object) + 0x18u), {stream_object}) == 0u) {
        fill_area();
        return;
    }
    if (element == 0u) {
        put(rt, self + 0x90u, element);
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, element) + 0x18u), {element}) == 0u) {
        setup_area();
        return;
    }
    put(rt, self + 0x90u, element);
}

// 0x08A8CE2C (a0 = the result slot, a1 = the container, a2 = the key): the container's erase-if-found with a visitor.
// The result slot first takes a reference to the shared default (0x08CF6ED8); two lookups (0x08A759E0 building an
// iterator at sp + 0x14 / + 0x10) against the end marks 0x08CF6F04 / 0x08CF6F18 decide whether it becomes the
// container's +0x24 / +0x20 member instead. Otherwise the elements of the container's +0x20 bucket are walked
// (0x08AAE3A8), each element's +0x24 asked through 0x08C2B010 for the key and its answer compared with the element's
// +0x28: a hit takes the element's +0x14 into the result slot and erases that element while the key's own container
// still holds two entries or more. The tail then loops the container's count (0x08A759BC) from 1, asks the result
// slot's virtual +0x18 for a sub-iterator, and on the sub-iterator's own +0x28 hit resets the slot to the shared
// default and stops. v0 = the result slot on every exit.
// The results of 0x08C2B010 (not 0x08A69D68) are the ones compared: the `move` after 0x08C2B010 sits in the delay slot
// of the 0x08A69D68 call, so it runs before that call.
void func_08A8CE2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 container = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    constexpr u32 kDefault = 0x08CF6ED8u;
    constexpr u32 kEnd24 = 0x08CF6F04u;
    constexpr u32 kEnd20 = 0x08CF6F18u;
    constexpr u32 kMessage24 = 0x08CB1D54u;
    constexpr u32 kMessage20 = 0x08CB1D60u;

    (void)call(rt, ctx, 0x08A5BAB8u, {out, kDefault});
    bool direct = false;
    (void)call(rt, ctx, 0x08A759E0u, {frame.at(0x14u), key, 0u});
    const u32 first = word(rt, frame.at(0x14u));
    (void)call(rt, ctx, 0x08A69D68u, {frame.at(0x14u)});
    if (first == kEnd24) {
        if (out != container + 0x24u) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, container + 0x24u)});
        direct = true;
    } else {
        (void)call(rt, ctx, 0x08A759E0u, {frame.at(0x10u), key, 0u});
        const u32 second = word(rt, frame.at(0x10u));
        (void)call(rt, ctx, 0x08A69D68u, {frame.at(0x10u)});
        if (second == kEnd20) {
            if (out != container + 0x20u) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, container + 0x20u)});
            direct = true;
        }
    }
    if (!direct) {
        // 0x08A8CF0C: walk the +0x20 bucket, comparing each element's key answer with its own +0x28.
        (void)call(rt, ctx, 0x08AAE3A8u, {frame.at(0x18u), container + 0x20u});
        u32 node = word(rt, frame.at(0x18u));
        while (node != 0u) {
            (void)call(rt, ctx, 0x08A759E0u, {frame.at(0x0Cu), key, 0u});
            const u32 answer = call(rt, ctx, 0x08C2B010u, {node + 0x24u, frame.at(0x0Cu)});
            (void)call(rt, ctx, 0x08A69D68u, {frame.at(0x0Cu)});
            node = word(rt, frame.at(0x18u));
            if (node == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMessage24});
            if (answer != node + 0x28u) {
                if (out != answer + 0x14u) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, answer + 0x14u)});
                break;
            }
            // 0x08A8CF94: erase the bucket's first element, but only while the key's own container holds two or more.
            const u32 span = static_cast<u32>(static_cast<s32>(word(rt, key + 4u) - word(rt, key + 0u)) >> 2);
            if (span < 2u) break;
            const u32 current = word(rt, frame.at(0x18u));
            if (current == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMessage24});
            (void)call(rt, ctx, 0x08AAE358u, {frame.at(0x08u), current});
            (void)call(rt, ctx, 0x08A5BAD8u, {frame.at(0x18u), word(rt, frame.at(0x08u))});
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x08u)});
            node = word(rt, frame.at(0x18u));
        }
        (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    }
    // 0x08A8CFFC: for every entry past the first, ask the result slot's virtual +0x18 and test the sub-iterator.
    if (word(rt, out) != 0u) {
        for (u32 index = 1u; index < call(rt, ctx, 0x08A759BCu, {key}); ++index) {
            u32 object = word(rt, out);
            if (object == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMessage20});
            if (word(rt, object + 0x14u) == 8u) break;
            object = word(rt, out);
            if (object == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMessage20});
            (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {frame.at(0x18u), object});
            const u32 node = word(rt, frame.at(0x18u));
            if (node == 0u) {
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
                continue;
            }
            (void)call(rt, ctx, 0x08A759E0u, {frame.at(0x04u), key, index});
            const u32 answer = call(rt, ctx, 0x08C2B010u, {node + 0x24u, frame.at(0x04u)});
            (void)call(rt, ctx, 0x08A69D68u, {frame.at(0x04u)});
            const u32 holder = word(rt, frame.at(0x18u));
            if (holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMessage24});
            if (answer == holder + 0x28u) {
                (void)call(rt, ctx, 0x08A5BAB8u, {frame.at(0x00u), kDefault});
                if (out != frame.at(0x00u)) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x00u))});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x00u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
                ctx.gpr[2] = out;
                return;
            }
            if (out != answer + 0x14u) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, answer + 0x14u)});
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        }
    }
    ctx.gpr[2] = out;
}

// 0x08B43B3C (a0 = the message object, a2 / a3 = the 64-bit stamp): the per-slot dispatch of a message. self's own
// object at +0xB0 answers its virtual +0x3C, which gives the 32-bit pair the record carries. The slot is the first set
// byte among the count at +0x8D4 flags starting at +0x854, and the slot's list at +0x454 holds nodes (target at +0,
// next at +8). A node whose target answers 0x08B3E6E8 and holds a word at +0x10 passes the 64-bit window test against
// the stamp (|stamp - node[+0x20 / +0x24]| >= node[+0x10], in magnitude); it then has to answer self's virtual +0x90
// with its own half at +0x16. On a hit the stamp is latched at +0x20 / +0x24, 0x08B3E6BC / 0x08B3E65C run and a record
// is built and filled from the node (0x08B47AB8 / 0x08B47AD4 / 0x08B47B40, 0x08B79A88); with either byte +0x14 / +0x15
// set, 0x08B42A90 sends it (args a0 = self, a1 = 0x4E29, a2 = record, a3 = half(sp), t0 = 0, t1 = 1, t2 = 0, t3 = 0).
// Otherwise 0x08B3F3C8(self + 0x8DC) gives a list of sub-nodes and each of those whose half at +0 does not match self's
// virtual +0x90 and whose byte at +5 is set goes to 0x08B42618(self, node, sp, 1). The temporary at sp is destroyed
// through 0x08B47ACC.
// v0 is tracked as the last value the asm writes: the first virtual's result (no slots at all), the byte past the flag
// block (no flag set), the slot's list address (no node), then whatever the last call left.
void func_08B43B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 low = ctx.gpr[6];
    const u32 high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x560u);

    const u32 object = word(rt, self + 0xB0u);
    u32 v0 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    const u32 pair_low = v0;
    const u32 pair_high = ctx.gpr[3];
    const u32 lists = self + 0x454u;
    const u32 count = word(rt, lists + 0x480u);
    if (count != 0u) {
        const u32 flags = lists + 0x400u;
        u32 slot = 0u;
        bool found = rt.memory().load8(flags) != 0u;
        if (!found) {
            for (u32 index = 1u; index != count; ++index) {
                if (rt.memory().load8(flags + index) != 0u) {
                    slot = index;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            v0 = rt.memory().load8(flags + count);
        } else {
            v0 = lists + slot * 4u;
            u32 node = word(rt, v0);
            while (node != 0u) {
                const u32 entry = word(rt, node);
                if (entry != 0u) {
                    v0 = call(rt, ctx, 0x08B3E6E8u, {entry});
                    if (v0 != 0u) {
                        v0 = word(rt, entry + 0x10u);
                        if (v0 != 0u) {
                            // 0x08B43D78: the 64-bit magnitude of the difference against the node's window.
                            const u32 difference_low = low - word(rt, entry + 0x20u);
                            const u32 borrow = low < difference_low ? 1u : 0u;
                            const u32 difference_high = high - word(rt, entry + 0x24u) - borrow;
                            const u32 sign = static_cast<u32>(static_cast<s32>(difference_high) >> 31);
                            const u32 low_unsigned = difference_low ^ sign;
                            const u32 high_unsigned = difference_high ^ sign;
                            const u32 low_magnitude = low_unsigned - sign;
                            const u32 high_borrow = low_unsigned < low_magnitude ? 1u : 0u;
                            const u32 high_magnitude = (high_unsigned - sign) - high_borrow;
                            bool process = false;
                            v0 = static_cast<u32>(static_cast<s32>(high_magnitude) < 0);
                            if (v0 == 0u) {
                                if (high_magnitude != 0u) {
                                    process = true;
                                } else {
                                    v0 = low_magnitude < word(rt, entry + 0x10u) ? 1u : 0u;
                                    process = v0 == 0u;
                                }
                            }
                            if (process) {
                                // 0x08B43C10: the node's half against self's virtual +0x90.
                                const u32 tag = static_cast<u32>(static_cast<s16>(rt.memory().load16(entry + 0x16u)));
                                v0 = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x90u), {self});
                                if (tag == v0) {
                                    put(rt, entry + 0x20u, low);
                                    put(rt, entry + 0x24u, high);
                                    v0 = call(rt, ctx, 0x08B3E6BCu, {entry});
                                    if (v0 != 0u) {
                                        (void)call(rt, ctx, 0x08B3E65Cu, {entry});
                                        put(rt, entry + 0x18u, low);
                                        put(rt, entry + 0x1Cu, high);
                                        (void)call(rt, ctx, 0x08B47AB8u, {frame.at(0u)});
                                        put(rt, frame.at(0x14u), 0x4E29u);
                                        put(rt, frame.at(0x08u), pair_low);
                                        put(rt, frame.at(0x0Cu), pair_high);
                                        (void)call(rt, ctx, 0x08B47AD4u,
                                                   {frame.at(0u), word(rt, entry + 0x0Cu) + 0x18u});
                                        const u32 record = call(rt, ctx, 0x08B47B40u, {frame.at(0u), 0u});
                                        put(rt, record + 0x00u, 0u);
                                        put(rt, record + 0x08u, 0u);
                                        put(rt, record + 0x0Cu, 0u);
                                        put(rt, record + 0x10u, 0u);
                                        put(rt, record + 0x14u, 0u);
                                        put(rt, record + 0x04u, 0u);
                                        rt.memory().store8(record, 0u);
                                        rt.memory().store16(record + 0x08u, rt.memory().load16(entry));
                                        rt.memory().store16(record + 0x0Au, rt.memory().load16(entry + 0x16u));
                                        put(rt, record + 0x0Cu, word(rt, entry + 0x0Cu));
                                        put(rt, record + 0x14u, word(rt, entry + 0x1Cu));
                                        put(rt, record + 0x10u, word(rt, entry + 0x18u));
                                        v0 = call(rt, ctx, 0x08B79A88u,
                                                  {record + 0x18u, word(rt, entry + 0x58u), word(rt, entry + 0x0Cu)});
                                        if (rt.memory().load8(entry + 0x14u) != 0u ||
                                            rt.memory().load8(entry + 0x15u) != 0u) {
                                            v0 = call(rt, ctx, 0x08B42A90u,
                                                      {self, 0x4E29u, record, rt.memory().load16(frame.at(0u)), 0u, 1u,
                                                       0u, 0u});
                                        } else {
                                            // 0x08B43DD4: the sub-nodes of self + 0x8DC.
                                            v0 = call(rt, ctx, 0x08B3F3C8u, {self + 0x8DCu});
                                            u32 sub = v0;
                                            while (sub != 0u) {
                                                const u32 entry2 = word(rt, sub);
                                                const u32 tag2 = rt.memory().load16(entry2);
                                                v0 = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x90u), {self});
                                                if (tag2 != v0 && rt.memory().load8(entry2 + 0x05u) != 0u) {
                                                    v0 = call(rt, ctx, 0x08B42618u,
                                                              {self, entry2, frame.at(0u), 1u});
                                                }
                                                sub = word(rt, sub + 0x08u);
                                            }
                                        }
                                        // 0x08B43D5C: the temporary at sp goes.
                                        v0 = call(rt, ctx, 0x08B47ACCu, {frame.at(0u)});
                                    }
                                }
                            }
                        }
                    }
                }
                node = word(rt, node + 0x08u);
            }
        }
    }
    ctx.gpr[2] = v0;
}

} // namespace
} // namespace new_batch_main_459
} // namespace gt::game

#define NEW459(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_459::name, gt::ReturnKind::kind)
NEW459(0x08A8CE2Cu, func_08A8CE2C, Word);
NEW459(0x08B43B3Cu, func_08B43B3C, Word);
NEW459(0x08C78E68u, func_08C78E68, Word);

// ---- from main-session batch 461 (draft b638ef5f0e4f038cca1f9d440d5486c82e2d902e) ----
// New batch (main session 461): functions earlier drafts mismatched in the gate or left untouched, rewritten by hand from
// `tools.disasm`. DRAFT ONLY — nothing here has been through the differential gate yet.
//
//  0x089006DC  constructor: three vtable words, then one member constructor per sub-object, then a tail call. The earlier
//              draft (commit 4428e4c) omitted the func_08BA1BA8(object + 0x10) call, which is the one that sets the
//              function-local static behind 0x08D75498 / 0x08D75C68 — the gate's whole RAM difference.
//  0x08AFFECC  quaternion/matrix update of a node: reads bit 0 of the halfword +0xE2, builds a rotation from the
//              quaternion at +0xB0, multiplies it into the two quaternions the engine hands back, then picks the child
//              0x08B03124 returns with the smallest +4 and composes the result with +0x20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_461 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 (then t0-t3) set like the original's `jal`, and the float arguments in f12 upwards. The
// callee's v0, v1 and f0 are the caller's afterwards, as after the `jal` (the context holds them too).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, address, arguments).v0;
}

s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }
// `sllv` takes the shift amount modulo 32; the host shift must not be undefined behaviour for a table-driven amount.
u32 shift_mask(u32 bits) { return (1u << (bits & 31u)) - 1u; }

// 0x089006DC (a0 = the object): constructor. The three vtable words go to +0, +4 and +8, then the member constructors run
// one after another on `object + offset` (each field is defaulted right where the asm stores it — a store in a `jal`'s
// delay slot happens before that call), and the body ends in a tail call to 0x089000CC, whose result is v0.
//
// The call order and the argument of every call are the whole contract here: 0x08BA1BA8 — called with the object's +0x10
// (the callee ignores it) between 0x08BA1E24 and 0x08BA1704 — builds the function-local static guarded by 0x08D75498.
void func_089006DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float nine_tenths = std::bit_cast<float>(0x3F666666u);   // 0.9
    const float hundred = std::bit_cast<float>(0x42C80000u);       // 100.0
    const float thousand = std::bit_cast<float>(0x447A0000u);      // 1000.0
    const float two_hundred = std::bit_cast<float>(0x43480000u);   // 200.0
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);         // 0.1
    u32 result;
    {   // The frame goes away before the tail call, like the original's `addiu sp, sp, 0x50` in the `j`'s delay slot.
        GuestFrame frame(ctx, 0x50u);

        put(rt, object, 0x08CC5408u);
        put(rt, object + 4u, 0x08CC5438u);
        put(rt, object + 8u, 0x08CC5454u);

        (void)call(rt, ctx, 0x08BA0210u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA0140u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA1C34u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA2360u, {object + 0x10u});
        put_float(rt, object + 0x10u, one);
        (void)call(rt, ctx, 0x08BA22D4u, {object + 0x14u});
        put_float(rt, object + 0x14u, nine_tenths);
        (void)call(rt, ctx, 0x08BA21E4u, {object + 0x18u});
        put_float(rt, object + 0x18u, thousand);
        (void)call(rt, ctx, 0x08BA20F4u, {object + 0x1Cu});
        put_float(rt, object + 0x1Cu, one);
        (void)call(rt, ctx, 0x08BA2004u, {object + 0x20u});
        put(rt, object + 0x20u, 0u);
        (void)call(rt, ctx, 0x08BA1F14u, {object + 0x24u});
        put_float(rt, object + 0x24u, two_hundred);
        (void)call(rt, ctx, 0x08BA1E24u, {object + 0x28u});
        put(rt, object + 0x28u, 0u);
        (void)call(rt, ctx, 0x08BA1BA8u, {object + 0x10u});
        (void)call(rt, ctx, 0x08BA1704u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA1678u, {object + 0x3Cu});
        put_float(rt, object + 0x3Cu, hundred);
        (void)call(rt, ctx, 0x08BA1588u, {object + 0x40u});
        put_float(rt, object + 0x40u, thousand);
        (void)call(rt, ctx, 0x08BA1498u, {object + 0x44u});
        put(rt, object + 0x44u, 0u);
        (void)call(rt, ctx, 0x08BA1AB8u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA3718u, {object + 0x48u});
        (void)call(rt, ctx, 0x08B9FE44u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BA1964u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BC624Cu, {object + 0x3F8u});

        const u32 quaternion = object + 0x3F8u;
        put_float(rt, quaternion, one);
        put_float(rt, quaternion + 4u, one);
        put_float(rt, quaternion + 8u, one);
        put_float(rt, quaternion + 0xCu, half);
        (void)call(rt, ctx, 0x08BCC9C8u, {quaternion});

        (void)call(rt, ctx, 0x08BCBD68u, {object + 0x408u});
        (void)call(rt, ctx, 0x08BCBCDCu, {object + 0x40Cu});
        (void)call(rt, ctx, 0x08BCBBECu, {object + 0x410u});
        (void)call(rt, ctx, 0x08BCBAFCu, {object + 0x414u});
        (void)call(rt, ctx, 0x08BCBA0Cu, {object + 0x418u});
        (void)call(rt, ctx, 0x08BCB91Cu, {object + 0x41Cu});
        (void)call(rt, ctx, 0x08BCB82Cu, {object + 0x420u});
        (void)call(rt, ctx, 0x08BCB73Cu, {object + 0x424u});
        (void)call(rt, ctx, 0x08BCB64Cu, {object + 0x428u});
        (void)call(rt, ctx, 0x08BCB55Cu, {object + 0x42Cu});

        put_float(rt, object + 0x42Cu, tenth);
        put_float(rt, object + 0x414u, tenth);
        put_float(rt, object + 0x41Cu, tenth);
        put_float(rt, object + 0x424u, tenth);
        put_float(rt, object + 0x428u, half);
        put_float(rt, object + 0x408u, one);
        put_float(rt, object + 0x40Cu, half);
        put_float(rt, object + 0x410u, half);
        put_float(rt, object + 0x418u, half);
        put_float(rt, object + 0x420u, half);
        (void)call(rt, ctx, 0x08BCC93Cu, {object + 0x408u});

        (void)call(rt, ctx, 0x08BC5B70u, {object + 0x430u});
        (void)call(rt, ctx, 0x08BC5C54u, {object + 0x440u});
        const u32 vector = object + 0x430u;
        put(rt, vector, 0u);
        put_float(rt, vector + 0xCu, one);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        put_float(rt, object + 0x440u, one);
        (void)call(rt, ctx, 0x08BCC84Cu, {vector});

        (void)call(rt, ctx, 0x08BBA094u, {object + 0x444u});
        (void)call(rt, ctx, 0x08BCC75Cu, {object + 0x444u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x454u});
        (void)call(rt, ctx, 0x08BCC66Cu, {object + 0x454u});
        put(rt, frame.at(0u), object + 0x464u);
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x464u});
        (void)call(rt, ctx, 0x08BCC57Cu, {object + 0x464u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x474u});
        (void)call(rt, ctx, 0x08BCC48Cu, {object + 0x474u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x484u});
        (void)call(rt, ctx, 0x08BCC39Cu, {object + 0x484u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x494u});
        (void)call(rt, ctx, 0x08BCC2ACu, {object + 0x494u});
        (void)call(rt, ctx, 0x08BBA1DCu, {object + 0x4A4u});
        (void)call(rt, ctx, 0x08BCC1BCu, {object + 0x4A4u});

        (void)call(rt, ctx, 0x08BC52E0u, {object + 0x4A8u});
        put_float(rt, object + 0x4A8u, hundred);
        (void)call(rt, ctx, 0x08BC53B0u, {object + 0x4ACu});
        put_float(rt, object + 0x4ACu, thousand);
        (void)call(rt, ctx, 0x08BC5480u, {object + 0x4B0u});
        put(rt, object + 0x4B0u, 0u);
        (void)call(rt, ctx, 0x08BC5550u, {object + 0x4B4u});
        rt.memory().store8(object + 0x4B4u, 0u);
        result = call(rt, ctx, 0x08BCC0CCu, {object + 0x4A8u});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, 0x089000CCu, {object});
}

// 0x08AFFECC (a0 = the node): when bit 0 of the halfword at +0xE2 is clear, nothing happens and v0 is that zero bit.
// Otherwise:
//  - the quaternion at +0xB0 gives w = *(node + 0xB4). With w >= 1.0 the rotation vector is the identity (0, 0, 0, 1);
//    below 1.0 it is cos/sin of the half angle (sqrt of the (1±w)/2 halves) fed through 0x08BDCC84/0x08BDCC98/0x08BDCCA0:
//    the axis (0, 1, 0) rotated, passed through 0x08BAE2B0 (dest = frame + 0x74, source = *(*(*(result))) shuffled into
//    frame + 0x68, and *(*(result)) as the third argument), then 0x08BBBEF8 / 0x08BBBECC combine it with frame + 0x34 into
//    frame + 0x50; frame + 0x80 gets those three floats and the half-angle cosine at +0x8C.
//  - 0x08BAC248(frame + 0x80, node) hands back two quaternions; their Hamilton product (w last: +0xC) is stored at node
//    +0, +4, +8, +0xC. Each product component follows the asm's own mul/sub/add order — the sums are not reassociated.
//  - then every child of the object at *(node + 0xD8) (its halfword +0x7E of them, 0x200 apart from +0x80) goes through
//    0x08B03124, and the child with the smallest float at +4 is kept (v1 is the previous pick; the `bc1fl` keeps it when
//    the new +4 is not smaller).
//  - 0x08C45D7C(&pick) → 0x08BAE278(node, ·) → 0x08BAC284(frame + 0x44, ·) → 0x08BDCCB8(node + 0x20, frame + 0x44) →
//    0x08BAE2FC(frame + 0x68, ·, ·, ·, node + 0xB0 on the stack) → 0x08BBBEC4(frame + 0x68, frame + 0x74), and the
//    scalar ((dot + *(node + 0xBC)) / *(node + 0xB4)) is subtracted from +0x24 before 0x08AFFCF4(node), whose v0 is
//    returned.
void func_08AFFECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xD0u);
    const u32 flag = rt.memory().load16(self + 0xE2u) & 1u;
    if (flag == 0u) {
        ctx.gpr[2] = flag;
        return;
    }

    const u32 node = self + 0xB0u;
    const u32 s5 = frame.at(0x74u);
    const u32 s4 = frame.at(0x68u);
    const float one = 1.0f;
    const float half = 0.5f;
    float sin_half = 0.0f;
    float cos_half = float_at(rt, node + 4u);
    if (one <= cos_half) {
        put_float(rt, frame.at(0x8Cu), one);
        put(rt, frame.at(0x88u), 0u);
        put(rt, frame.at(0x84u), 0u);
        put(rt, frame.at(0x80u), 0u);
    } else {
        sin_half = psp_mul(one - cos_half, half);
        cos_half = psp_mul(cos_half + one, half);
        put_float(rt, frame.at(0x3Cu), one);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x40u), 0u);
        sin_half = std::sqrt(sin_half);
        cos_half = std::sqrt(cos_half);

        put(rt, frame.at(0x04u), node);
        const GuestResult axis = call_result(rt, ctx, 0x08BDCC84u, {frame.at(0x38u), frame.at(0x04u)});
        put(rt, frame.at(0x2Cu), axis.v1);
        put(rt, frame.at(0x94u), axis.v1);
        put(rt, frame.at(0x28u), axis.v0);
        put(rt, frame.at(0x90u), axis.v0);
        const GuestResult turned = call_result(rt, ctx, 0x08BDCC98u, {frame.at(0x28u)});
        put(rt, frame.at(0x08u), turned.v0);
        const GuestResult scaled = call_result(rt, ctx, 0x08BDCCA0u, {frame.at(0x08u)}, {sin_half});

        const u32 holder = word(rt, scaled.v0);
        const u32 vector = word(rt, holder + 4u);
        const u32 source = word(rt, vector);
        put(rt, frame.at(0x34u), scaled.v1);
        put_float(rt, frame.at(0x68u), float_at(rt, source));
        put_float(rt, frame.at(0x6Cu), float_at(rt, source + 4u));
        put_float(rt, frame.at(0x70u), float_at(rt, source + 8u));
        (void)call(rt, ctx, 0x08BAE2B0u, {s5, word(rt, holder), s4});
        (void)call(rt, ctx, 0x08BBBEF8u, {frame.at(0x5Cu), s5});
        (void)call(rt, ctx, 0x08BBBECCu, {frame.at(0x50u), frame.at(0x5Cu), frame.at(0x34u)});
        put_float(rt, frame.at(0x8Cu), cos_half);
        put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0x50u)));
        put_float(rt, frame.at(0x84u), float_at(rt, frame.at(0x54u)));
        put_float(rt, frame.at(0x88u), float_at(rt, frame.at(0x58u)));
    }

    const GuestResult combined = call_result(rt, ctx, 0x08BAC248u, {frame.at(0x80u), self});
    put(rt, frame.at(0x90u), combined.v0);
    put(rt, frame.at(0x94u), combined.v1);
    put(rt, frame.at(0x20u), combined.v0);
    put(rt, frame.at(0x24u), combined.v1);

    // The Hamilton product of the two quaternions the engine returned, one temporary per `mul.s` / `add.s` / `sub.s`
    // of the asm and in its order: qx = +0, qy = +4, qz = +8, qw = +0xC.
    const u32 first = combined.v0;
    const u32 second = combined.v1;
    const float ax = float_at(rt, first);
    const float ay = float_at(rt, first + 4u);
    const float az = float_at(rt, first + 8u);
    const float aw = float_at(rt, first + 0xCu);
    const float bx = float_at(rt, second);
    const float by = float_at(rt, second + 4u);
    const float bz = float_at(rt, second + 8u);
    const float bw = float_at(rt, second + 0xCu);

    float qw = psp_mul(aw, bw);        // f3
    float t15 = psp_mul(ax, bx);
    float t14 = psp_mul(az, by);
    float qy = psp_mul(az, bx);        // f1
    float t10 = psp_mul(ax, bz);
    float qz = psp_mul(ax, by);        // f0
    float t11 = psp_mul(ay, bx);
    float qx = psp_mul(ay, bz);        // f2
    qy = qy - t10;
    float t4 = psp_mul(ax, bw);
    t10 = psp_mul(ay, by);
    qx = qx - t14;
    const float t5 = psp_mul(ay, bw);
    qw = qw - t15;
    const float t6 = psp_mul(az, bw);
    qz = qz - t11;
    const float t8 = psp_mul(aw, bx);
    const float t9 = psp_mul(aw, by);
    qw = qw - t10;
    qx = qx + t4;
    qy = qy + t5;
    qz = qz + t6;
    const float t7 = psp_mul(az, bz);
    const float t13 = psp_mul(aw, bz);
    qx = qx + t8;
    qy = qy + t9;
    qw = qw - t7;
    qz = qz + t13;

    put_float(rt, self, qx);
    put_float(rt, self + 4u, qy);
    put_float(rt, self + 8u, qz);
    put_float(rt, self + 0xCu, qw);

    // The children: 0x08B03124 returns one per 0x200 stride from *(self + 0xD8) + 0x80; the smallest float at +4 wins
    // (a `bc1fl`, so the previous pick survives exactly when the new one's +4 is not smaller). The pick is kept in the
    // frame's +0xC word because 0x08C45D7C is handed its address.
    put(rt, frame.at(0x0Cu), 0u);
    u32 index = 0u;
    while (index < rt.memory().load16(word(rt, self + 0xD8u) + 0x7Eu)) {
        const u32 entry = call(rt, ctx, 0x08B03124u, {word(rt, self + 0xD8u) + 0x80u + 0x200u * index});
        const u32 previous = word(rt, frame.at(0x0Cu));
        if (previous == 0u || float_at(rt, entry + 4u) < float_at(rt, previous + 4u)) {
            put(rt, frame.at(0x0Cu), entry);
        }
        ++index;
    }

    const GuestResult ranked = call_result(rt, ctx, 0x08C45D7Cu, {frame.at(0x0Cu)});
    const GuestResult engine = call_result(rt, ctx, 0x08BAE278u, {self, ranked.v0});
    put(rt, frame.at(0x90u), engine.v0);
    put(rt, frame.at(0x94u), engine.v1);
    put(rt, frame.at(0x18u), engine.v0);
    put(rt, frame.at(0x1Cu), engine.v1);
    (void)call(rt, ctx, 0x08BAC284u, {frame.at(0x44u), engine.v0, engine.v1});
    const GuestResult placed = call_result(rt, ctx, 0x08BDCCB8u, {self + 0x20u, frame.at(0x44u)});
    put(rt, frame.at(0x90u), placed.v0);
    put(rt, frame.at(0x94u), placed.v1);
    put(rt, frame.at(0x10u), placed.v0);
    put(rt, frame.at(0x14u), placed.v1);
    put(rt, frame.at(0u), node);
    (void)call(rt, ctx, 0x08BAE2FCu, {s4, placed.v0, placed.v1});

    const u32 target = word(rt, frame.at(0u));
    put_float(rt, frame.at(0x78u), float_at(rt, target + 4u));
    put_float(rt, frame.at(0x7Cu), float_at(rt, target + 8u));
    put_float(rt, frame.at(0x74u), float_at(rt, target));
    const float dot = call_result(rt, ctx, 0x08BBBEC4u, {s4, s5}).f0;
    const float scale = dot + float_at(rt, node + 0xCu);
    const float amount = scale / float_at(rt, node + 4u);
    put_float(rt, self + 0x24u, float_at(rt, self + 0x24u) - amount);
    ctx.gpr[2] = call(rt, ctx, 0x08AFFCF4u, {self});
}

// 0x08B2811C (a0 = the compressor object, a1 = the input bytes, a2 = the bytes available): one LZ77 step. Returns the
// length of the symbol it emitted, or -1 when the output ring refused a push.
//
// The object: +0x10 is the byte ring (0x8000 long), +0x1C the current ring position, +0x14 the hash chain heads (an s16
// per input byte, the last ring position where that byte was written — which is why the first byte always matches),
// +0x18 the chain of the same heads (four bytes per node), +0x30 the search budget. A candidate at ring position `node`
// is compared with the input for at most (pos - node) + 1 bytes; when the whole candidate matches and the input repeats
// its own first byte, the comparison may run on across the repetition. The longest match wins, but only for lengths 3..:
// below 3 the function emits the first byte as a literal.
//
// The pushes go through 0x08B273A0(obj, value) (returns 0 when the ring is full), with 0x08B2740C/0x08B27428 counting
// the length/distance symbol (they read a1 as the symbol index) and 0x08B272D4(obj, byte) copying a matched byte.
void func_08B2811C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];       // s1
    const u32 input = ctx.gpr[5];      // s3, t7 = input + 1
    GuestFrame frame(ctx, 0x20u);

    const s32 limit_in = static_cast<s32>(ctx.gpr[6]);
    const u32 first = rt.memory().load8(input);   // s4

    // The tail both paths share: push the `count` input bytes that were matched and answer `count`.
    const auto copy_matched = [&](s32 count) -> s32 {
        u32 index = 0u;
        do {
            const u32 value = rt.memory().load8(input + index);
            index += 1u;
            (void)call(rt, ctx, 0x08B272D4u, {self, value});
        } while (count != static_cast<s32>(index));
        return count;
    };
    // L83D0: the first byte goes out as itself, one counter bump, then it is copied; v0 = 1.
    const auto emit_literal = [&]() -> s32 {
        if (call(rt, ctx, 0x08B273A0u, {self, first}) == 0u) return -1;
        (void)call(rt, ctx, 0x08B2740Cu, {self, first});
        return copy_matched(1);
    };

    if (limit_in < 3) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    const u32 chain_heads = word(rt, self + 0x14u);
    s32 node = static_cast<std::int16_t>(rt.memory().load16(chain_heads + 2u * first));   // t2
    if (node < 0) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    const u32 limit = static_cast<u32>(signed_min(limit_in, 0x102));
    const u32 ring = word(rt, self + 0x10u);   // t3
    const u32 pos = rt.memory().load16(self + 0x1Cu);   // s0
    u32 budget = word(rt, self + 0x30u);       // t5
    s32 best = 0;                              // s2
    u32 best_node = 0u;                        // s5 (the asm starts it at -1, only read once set)
    bool emit_token = false;

    for (;;) {
        // One candidate: compare from ring position `node` + 1 (the byte at `node` is the same first byte).
        u32 distance = pos - static_cast<u32>(node);
        if (static_cast<s32>(distance) < 0) distance += 0x8000u;
        const s32 length = signed_min(static_cast<s32>(distance + 1u), static_cast<s32>(limit));   // t1
        s32 remaining = length - 1;            // a3
        u32 index = (static_cast<u32>(node) + 1u) & 0x7FFFu;   // t0
        s32 matched;
        if (remaining == 0) {
            matched = length;
        } else if (rt.memory().load8(input + 1u) != rt.memory().load8(ring + index)) {
            matched = length - remaining;      // the first byte is the match
        } else {
            u32 walk = input + 1u;             // a0
            const u32 end = walk + static_cast<u32>(remaining);   // t4 = a3 + t7
            for (;;) {
                index = (index + 1u) & 0x7FFFu;
                walk += 1u;
                remaining -= 1;
                if (end == walk) { matched = length - remaining; break; }
                if (rt.memory().load8(ring + index) != rt.memory().load8(walk)) {
                    matched = length - remaining;
                    break;
                }
            }
        }
        if (remaining == 0) {
            // The whole candidate matched; the input may repeat its first byte and continue the run (L8438/L8208).
            const u32 rest = limit - static_cast<u32>(length);   // t4 = a2 - t1
            if (rest != 0u && rt.memory().load8(input + static_cast<u32>(length)) == first) {
                u32 scan = input + static_cast<u32>(length);   // a0
                u32 pattern = input;                          // a3 = s3
                u32 left = rest;                              // t1
                u32 count = 0u;                               // t3
                const u32 stop = rest - 1u;                   // t6
                for (;;) {
                    scan += 1u;
                    pattern += 1u;
                    left -= 1u;
                    if (stop == count) break;
                    if (rt.memory().load8(scan) != rt.memory().load8(pattern)) break;
                    count += 1u;
                }
                matched += static_cast<s32>(rest - left);
            }
        }

        budget -= static_cast<u32>(matched);
        if (matched > best) {
            best = matched;
            best_node = static_cast<u32>(node);
            if (matched >= 0x102) { emit_token = true; break; }
        }
        if (static_cast<s32>(budget) < 0) break;
        node = static_cast<std::int16_t>(rt.memory().load16(word(rt, self + 0x18u) + 4u * static_cast<u32>(node)));
        if (node < 0) break;
    }

    if (!emit_token && best < 3) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    // L8288: the length symbol 0x101 + table[length - 3], its extra bits, then the distance symbol from the binary search
    // over the 0x1E two-halfword ranges at 0x08C93900 and its extra bits; the matched bytes follow.
    const u32 length_class = rt.memory().load8(0x08C93800u + static_cast<u32>(best) - 3u);
    const u32 symbol = length_class + 0x101u;
    const u32 length_bits = rt.memory().load8(0x08C937C0u + length_class);
    if (call(rt, ctx, 0x08B273A0u, {self, symbol}) == 0u) {
        ctx.gpr[2] = static_cast<u32>(-1);
        return;
    }
    (void)call(rt, ctx, 0x08B2740Cu, {self, symbol});
    if (length_bits != 0u) {
        const u32 extra = shift_mask(length_bits) & (static_cast<u32>(best) - 3u);
        if (call(rt, ctx, 0x08B273A0u, {self, extra}) == 0u) {
            ctx.gpr[2] = static_cast<u32>(-1);
            return;
        }
    }

    const u32 distance = ((rt.memory().load16(self + 0x1Cu) - best_node) & 0x7FFFu) + 1u;
    s32 low = 0;
    s32 high = 0x1E;
    u32 distance_class = 0u;
    for (;;) {
        const s32 middle = static_cast<std::int8_t>((low + high) >> 1);
        if (distance < rt.memory().load16(0x08C93900u + 2u * static_cast<u32>(middle))) {
            high = middle;
            continue;
        }
        if (distance < rt.memory().load16(0x08C93900u + 2u * static_cast<u32>(middle) + 2u)) {
            distance_class = static_cast<u32>(middle) & 0xFFu;
            break;
        }
        low = middle + 1;
    }
    if (call(rt, ctx, 0x08B273A0u, {self, distance_class}) == 0u) {
        ctx.gpr[2] = static_cast<u32>(-1);
        return;
    }
    const u32 distance_bits = rt.memory().load8(0x08C937E0u + distance_class);
    (void)call(rt, ctx, 0x08B27428u, {self, distance_class});
    if (distance_bits != 0u) {
        const u32 extra = shift_mask(distance_bits) & (distance - 1u);
        if (call(rt, ctx, 0x08B273A0u, {self, extra}) == 0u) {
            ctx.gpr[2] = static_cast<u32>(-1);
            return;
        }
    }
    ctx.gpr[2] = static_cast<u32>(copy_matched(best));
}

} // namespace
} // namespace new_batch_main_461
} // namespace gt::game

#define NEW461(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_461::name, gt::ReturnKind::kind)
NEW461(0x089006DCu, func_089006DC, Word);
NEW461(0x08AFFECCu, func_08AFFECC, Word);
NEW461(0x08B2811Cu, func_08B2811C, Word);

// ---- from main-session batch 462 (draft cb25c14a166f0214f8545c0070cc28384c886b21) ----
// New batch (main session 462): functions an earlier draft got wrong in the gate (or that two drafters skipped), written as
// structured C from `tools.disasm` (no recompiler output was read). Each body keeps the original's order of calls and stores
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves it on
// every exit path, and reproduces the frame a callee reads or writes through (GuestFrame). No names: none of these has evidence.
//
// What the gate saw on the previous drafts of these addresses, and what it was:
// - 0x08900A38: the shared constructor body (byte for byte the words of 0x089006DC) skipped the call of 0x08BA1BA8, the
//   one-time static initializer of a global table: RAM at 0x08D75498 / 0x08D75AC0 / 0x08D75C68 stayed unwritten.
// - 0x088AA774: the render block's field base is the *record's* base s4 = object + 0xDC, not the memset's object + 0x5C, so
//   every write sat 0x80 bytes too high (the points at object + 0xDC were never written).
// - 0x08BE241C: the destructor ended with the shared-holder teardown only; the original also calls 0x08B64654(this) last and
//   returns that call's v0, not 0x08CC3000.
// - 0x08C677D4: not drafted (see the note at the end of this file).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_462 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before its `jal` (a0-a3, t0-t3 in order); v0 holds
// the result afterwards, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, address, arguments);
    return ctx.gpr[2];
}
// The same with single-precision operands in f12-f15; v0 / v1 / f0 afterwards are the callee's.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// The `ins` instruction: `size` bits of `value` replace the same bits of `destination` from `position` up.
inline u32 insert_bits(u32 destination, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (destination & ~mask) | ((value << position) & mask);
}

// ---- 0x08900A38 ----

// 0x08900A38 (a0 = the object; the instruction words are byte for byte those of 0x089006DC): constructor of a 0x4B8-byte
// object. Three vtable words go to +0, +4, +8, then the member constructors run one after another on this + offset (each field
// is defaulted before or after its own constructor exactly where the asm stores it), 0x08BA1BA8 runs the one-time init of the
// global table it owns, and the body ends in a tail call to 0x089000CC with a0 = the object and v0 = the last call's result.
void func_08900A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float thousand = std::bit_cast<float>(0x447A0000u);
    GuestFrame frame(ctx, 0x50u);

    put(rt, object, 0x08CC5408u);
    put(rt, object + 4u, 0x08CC5438u);
    put(rt, object + 8u, 0x08CC5454u);

    call_set(rt, ctx, 0x08BA0210u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA0140u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA1C34u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA2360u, {object + 0x10u});
    put_float(rt, object + 0x10u, one);
    call_set(rt, ctx, 0x08BA22D4u, {object + 0x14u});
    put_float(rt, object + 0x14u, std::bit_cast<float>(0x3F666666u));  // 0.9
    call_set(rt, ctx, 0x08BA21E4u, {object + 0x18u});
    put_float(rt, object + 0x18u, thousand);
    call_set(rt, ctx, 0x08BA20F4u, {object + 0x1Cu});
    put_float(rt, object + 0x1Cu, one);
    call_set(rt, ctx, 0x08BA2004u, {object + 0x20u});
    put(rt, object + 0x20u, 0u);
    call_set(rt, ctx, 0x08BA1F14u, {object + 0x24u});
    put_float(rt, object + 0x24u, std::bit_cast<float>(0x43480000u));  // 200.0
    call_set(rt, ctx, 0x08BA1E24u, {object + 0x28u});
    put(rt, object + 0x28u, 0u);
    call_set(rt, ctx, 0x08BA1BA8u, {object + 0x10u});
    call_set(rt, ctx, 0x08BA1704u, {object + 0x2Cu});
    call_set(rt, ctx, 0x08BA1678u, {object + 0x3Cu});
    put_float(rt, object + 0x3Cu, hundred);
    call_set(rt, ctx, 0x08BA1588u, {object + 0x40u});
    put_float(rt, object + 0x40u, thousand);
    call_set(rt, ctx, 0x08BA1498u, {object + 0x44u});
    put(rt, object + 0x44u, 0u);
    call_set(rt, ctx, 0x08BA1AB8u, {object + 0x2Cu});
    call_set(rt, ctx, 0x08BA3718u, {object + 0x48u});
    call_set(rt, ctx, 0x08B9FE44u, {object + 0x3E8u});
    call_set(rt, ctx, 0x08BA1964u, {object + 0x3E8u});
    call_set(rt, ctx, 0x08BC624Cu, {object + 0x3F8u});
    put_float(rt, object + 0x3F8u, one);
    put_float(rt, object + 0x3FCu, one);
    put_float(rt, object + 0x400u, one);
    put_float(rt, object + 0x404u, half);
    put(rt, frame.at(0u), object + 0x464u);
    call_set(rt, ctx, 0x08BCC9C8u, {object + 0x3F8u});
    call_set(rt, ctx, 0x08BCBD68u, {object + 0x408u});
    call_set(rt, ctx, 0x08BCBCDCu, {object + 0x40Cu});
    call_set(rt, ctx, 0x08BCBBECu, {object + 0x410u});
    call_set(rt, ctx, 0x08BCBAFCu, {object + 0x414u});
    call_set(rt, ctx, 0x08BCBA0Cu, {object + 0x418u});
    call_set(rt, ctx, 0x08BCB91Cu, {object + 0x41Cu});
    call_set(rt, ctx, 0x08BCB82Cu, {object + 0x420u});
    call_set(rt, ctx, 0x08BCB73Cu, {object + 0x424u});
    call_set(rt, ctx, 0x08BCB64Cu, {object + 0x428u});
    call_set(rt, ctx, 0x08BCB55Cu, {object + 0x42Cu});
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);  // 0.1
    put_float(rt, object + 0x42Cu, tenth);
    put_float(rt, object + 0x414u, tenth);
    put_float(rt, object + 0x41Cu, tenth);
    put_float(rt, object + 0x424u, tenth);
    put_float(rt, object + 0x428u, half);
    put_float(rt, object + 0x408u, one);
    put_float(rt, object + 0x40Cu, half);
    put_float(rt, object + 0x410u, half);
    put_float(rt, object + 0x418u, half);
    put_float(rt, object + 0x420u, half);
    call_set(rt, ctx, 0x08BCC93Cu, {object + 0x408u});
    call_set(rt, ctx, 0x08BC5B70u, {object + 0x430u});
    call_set(rt, ctx, 0x08BC5C54u, {object + 0x440u});
    put(rt, object + 0x430u, 0u);
    put_float(rt, object + 0x43Cu, one);
    put(rt, object + 0x434u, 0u);
    put(rt, object + 0x438u, 0u);
    put_float(rt, object + 0x440u, one);
    call_set(rt, ctx, 0x08BCC84Cu, {object + 0x430u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x444u});
    call_set(rt, ctx, 0x08BCC75Cu, {object + 0x444u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x454u});
    call_set(rt, ctx, 0x08BCC66Cu, {object + 0x454u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x464u});
    call_set(rt, ctx, 0x08BCC57Cu, {object + 0x464u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x474u});
    call_set(rt, ctx, 0x08BCC48Cu, {object + 0x474u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x484u});
    call_set(rt, ctx, 0x08BCC39Cu, {object + 0x484u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x494u});
    call_set(rt, ctx, 0x08BCC2ACu, {object + 0x494u});
    call_set(rt, ctx, 0x08BBA1DCu, {object + 0x4A4u});
    call_set(rt, ctx, 0x08BCC1BCu, {object + 0x4A4u});
    call_set(rt, ctx, 0x08BC52E0u, {object + 0x4A8u});
    put_float(rt, object + 0x4A8u, hundred);
    call_set(rt, ctx, 0x08BC53B0u, {object + 0x4ACu});
    put_float(rt, object + 0x4ACu, thousand);
    call_set(rt, ctx, 0x08BC5480u, {object + 0x4B0u});
    put(rt, object + 0x4B0u, 0u);
    call_set(rt, ctx, 0x08BC5550u, {object + 0x4B4u});
    put8(rt, object + 0x4B4u, 0u);
    call_set(rt, ctx, 0x08BCC0CCu, {object + 0x4A8u});
    tail_call(ctx, 0x089000CCu, {object});
}

// ---- 0x088AA774 ----

// 0x088AA774 (a0 = object, a1 = a position vector, f12-f15 = four scale values): rebuilds the object's render block from the
// data record at word[word[a0+0x4C]+0x14]. The memset covers object+0x5C .. +0x2DC (0x280 bytes), and everything written after
// it is relative to s4 = object + 0xDC: the (at most 127) 4-word points at +0xDC (source stride 0x18, w = 1), the bit field
// word at +0x2D8 (the record's three signed row counts at bits 0/4/8, 12 and 16, the pair count at 20 and 25), the second row
// group at +0x1BC (stride 0x10 from data+0x184, the fourth word plus 0x08BAE7C8's answer), the byte pairs at +0x29C, the two
// 4-float vectors at +0x27C / +0x28C (relative to the position, w = 1) for 0x08BAE824, and finally the object's own defaults
// (0x80..0x88 from the position, 0x8C/0xA0/0xB4/0xBC = 1/scale, 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC =
// 1). v0 = 1, or 0 when the object has no record.
void func_088AA774(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float scale_w = ctx.fpr[15];
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    const float scale_z = ctx.fpr[14];
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x10u), ctx.gpr[5]);
    const u32 record = word(rt, object + 0x4Cu);
    const u32 data = record != 0u ? word(rt, record + 0x14u) : 0u;
    if (data == 0u) {
        ctx.gpr[4] = 0u;
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B36018u, {object + 0x5Cu, 0u, 0x280u});

    const u32 base = object + 0xDCu;
    const u32 position = word(rt, frame.at(0x10u));
    const s32 point_count = signed_byte(rt, data);
    for (s32 i = 0; i < point_count; ++i) {
        const u32 source = data + 0x18u * static_cast<u32>(i);
        const u32 into = base + 0x10u * static_cast<u32>(i);
        put_float(rt, into, float_at(rt, source + 4u) - float_at(rt, position));
        put_float(rt, into + 4u, float_at(rt, source + 8u) - float_at(rt, position + 4u));
        put_float(rt, into + 0xCu, 1.0f);
        put_float(rt, into + 8u, float_at(rt, source + 0xCu) - float_at(rt, position + 8u));
    }

    u32 flags = word(rt, base + 0x1FCu);
    flags = insert_bits(flags, byte_u(rt, data), 0u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, byte_u(rt, data), 4u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, byte_u(rt, data), 8u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 row_count = signed_byte(rt, data + 1u);
    if (row_count > 0) {
        for (s32 i = 0; i < row_count; ++i) {
            const u32 source = data + 0x184u + 0x10u * static_cast<u32>(i);
            const u32 into = base + 0xE0u + 0x10u * static_cast<u32>(i);
            put_float(rt, into, float_at(rt, source));
            put_float(rt, into + 4u, float_at(rt, source + 4u));
            put_float(rt, into + 8u, float_at(rt, source + 8u));
            const float extra = float_at(rt, source + 0xCu);
            const GuestResult result = call_setf(rt, ctx, 0x08BAE7C8u, {into, frame.at(0x10u)}, {});
            put_float(rt, into + 0xCu, extra + result.f0);
        }
        // The rows the loop wrote may have covered the flag word, so the original reloads it before the inserts below.
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(row_count), 12u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(row_count), 16u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 pair_count = signed_byte(rt, data + 2u);
    if (pair_count > 0) {
        for (s32 i = 0; i < pair_count; ++i) {
            const u32 offset = 2u * static_cast<u32>(i);
            put8(rt, base + 0x1C0u + offset, byte_u(rt, data + 0x244u + offset));
            put8(rt, base + 0x1C1u + offset, byte_u(rt, data + 0x245u + offset));
        }
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(pair_count), 20u, 5u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(pair_count), 25u, 5u);
    put(rt, base + 0x1FCu, flags);

    put_float(rt, base + 0x1F8u, float_at(rt, data + 0x294u));
    put_float(rt, base + 0x1A0u, float_at(rt, data + 0x27Cu) - float_at(rt, position));
    put_float(rt, base + 0x1A4u, float_at(rt, data + 0x280u) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1ACu, 1.0f);
    put_float(rt, base + 0x1A8u, float_at(rt, data + 0x284u) - float_at(rt, position + 8u));
    put_float(rt, base + 0x1B0u, float_at(rt, data + 0x288u) - float_at(rt, position));
    put_float(rt, base + 0x1B4u, float_at(rt, data + 0x28Cu) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1BCu, 1.0f);
    put_float(rt, base + 0x1B8u, float_at(rt, data + 0x290u) - float_at(rt, position + 8u));
    call_set(rt, ctx, 0x08BAE824u, {object + 0x5Cu, base + 0x1A0u});
    call_set(rt, ctx, 0x08BAE824u, {object + 0x6Cu, base + 0x1B0u});
    put_float(rt, object + 0x7Cu, float_at(rt, base + 0x1F8u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), 0u);
    call_set(rt, ctx, 0x08BAE7A0u, {object + 0x80u, frame.at(8u), frame.at(4u), frame.at(0u)});

    put_float(rt, object + 0xC4u, 0.5f);
    put_float(rt, object + 0xC8u, 0.05f);
    put_float(rt, object + 0xC0u, 0.5f);
    rt.memory().store16(object + 0xDAu, 1u);
    put_float(rt, object + 0xB4u, 1.0f / scale_w);
    put_float(rt, object + 0xBCu, 1.0f / scale_x);
    put_float(rt, object + 0x8Cu, 1.0f / scale_y);
    put_float(rt, object + 0xA0u, 1.0f / scale_z);
    put_float(rt, object + 0x80u, float_at(rt, position));
    put_float(rt, object + 0x84u, float_at(rt, position + 4u));
    put8(rt, object + 0x2DCu, 1u);
    put_float(rt, object + 0x88u, float_at(rt, position + 8u));
    ctx.gpr[4] = 1u;
    ctx.gpr[2] = 1u;
}

// ---- 0x08BE241C ----

// The ll/sc decrement of a shared holder's use count: stores old - 1, leaves v1 = the address, a0 = the old value and v0 = 1
// (the successful sc), and answers whether the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// `lw v1, 0(holder); lw v0, offset(v1); jalr v0` with a0 = the holder; v0 / v1 / f0 afterwards are the callee's.
void call_vtable(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 table = word(rt, holder);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + offset), {holder});
}
// One member of a chain of shared holders: release the count at +4 and, when that was the last reference, run the object's
// vtable +8 virtual and then the second count at +8 and the +0xC virtual.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    if (holder == 0u) return;
    if (!count_down(rt, ctx, holder + 4u)) return;
    call_vtable(rt, ctx, holder, 8u);
    if (!count_down(rt, ctx, holder + 8u)) return;
    call_vtable(rt, ctx, holder, 0xCu);
}
// A string-ish block: its header sits 0xC bytes before the data (the shared empty header 0x08D75298 is never freed), and the
// reference count 4 bytes before the data decides whether 0x08B93554 frees it.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D75298u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B93554u, {header, scratch});
}

// 0x08BE241C (a0 = the object): destructor of a class holding a chain of shared holders: 0x84, 0x7C, 0x74, the string block at
// 0x50, 0x4C, 0x44, 0x3C and 0x2C are released, the vtable moves from 0x08CC6868 to 0x08CC6888 halfway and to 0x08CC3000 at the
// end, the last holder at 0x24 only releases its +8 count through the +0xC virtual, and the function then calls 0x08B64654(this)
// and returns that call's v0.
void func_08BE241C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC6868u);
    release_holder(rt, ctx, word(rt, self + 0x84u));
    release_holder(rt, ctx, word(rt, self + 0x7Cu));
    release_holder(rt, ctx, word(rt, self + 0x74u));
    release_string(rt, ctx, word(rt, self + 0x50u), frame.at(0u));
    release_holder(rt, ctx, word(rt, self + 0x4Cu));
    release_holder(rt, ctx, word(rt, self + 0x44u));
    release_holder(rt, ctx, word(rt, self + 0x3Cu));
    put(rt, self, 0x08CC6888u);
    release_holder(rt, ctx, word(rt, self + 0x2Cu));
    const u32 last = word(rt, self + 0x24u);
    if (last != 0u && count_down(rt, ctx, last + 8u)) call_vtable(rt, ctx, last, 0xCu);
    put(rt, self, 0x08CC3000u);
    call_set(rt, ctx, 0x08B64654u, {self});
}

// 0x08C677D4 is deliberately not drafted: it is a formatted-output core (a format-string scan that hands wide characters to
// 0x08C59E34, runs 0x08C5B850/0x08C5F858 on the raw bytes, calls a vtable +0x30 writer and sizes dynamic stack buffers with
// `subu $sp, $sp, $v0`), and its exit value is a word of the stack slot at fp+0x8 that only a byte of it was stored into. Two
// drafters skipped it; drafting it without a gate run would only add another mismatch.

} // namespace
} // namespace new_batch_main_462
} // namespace gt::game

#define NEW462(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_462::name, gt::ReturnKind::kind)
NEW462(0x08900A38u, func_08900A38, Word);
NEW462(0x088AA774u, func_088AA774, Word);
NEW462(0x08BE241Cu, func_08BE241C, Word);

// ---- from main-session batch 463 (draft 2361a6f668c904687f6143add2f0de1e2e6dddb8) ----
// New batch (main session 463): functions the recompiler emitted that had no decompiled body, hand-written as structured C
// from `tools.disasm` (no recompiler output was read). Every body keeps the original's order of calls and memory accesses
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves
// it on every exit path, and reproduces the frame a callee reads or writes through (GuestFrame).
//
// Two of these continue earlier drafts and carry the fix the differential gate asked for:
//   0x0895FA54 (draft 4428e4c, new_batch_main_27.cpp): the first table's byte is doubled (`sll v0, v0, 1` at 0x0895FAB4)
//     before the 1/3.6 factor. Without it every second word of the block came out half the original's (the gate's RAM
//     diff at object+0x12: original 0x42..2E.., decompiled 0x41..; a factor of two).
//   0x0888D9A8 (draft 6857839, new_batch_main_28.cpp): the last call is 0x088936DC, not 0x089936DC. The latter is not a
//     function entry, and the harness stopped there with "Unsupported Allegrex instruction ... invalid internal function
//     entry"; 0x088936DC is a two-instruction forwarder (`j 0x0889362C; lw a0, 0(a0)`).
// 0x08AFDCD8 had no body in the tree: the batch 90 draft (3cbd732) is the starting point, rewritten here to model every
// frame store the callees read through. Its gate run faulted at guest address 0x00000030, which is exactly the address of
// the `swc1 f0, 0x30(record)` store with a zero record: 0x08B01F0C answers 0 when it creates nothing, and the original
// (`beqz v0 -> 0x08AFE08C`) ends the walk there instead of touching the record.
// No names: none of these has evidence for one.
//
// Not drafted: 0x088F82D0 (238 instructions). It is a ~90-operation VFPU pass (lv.s, vsub.q, vdot.t, vexp2.t, vscl.q,
// vone.q, vdiv.s over columns C000-C030 / E000-E030, with mfc1/mtc1 round trips) whose declared row reads the VFPU
// register file through transposed (E) and scalar (S) operands; the gate compares the whole VFPU state and the ctrl words,
// so a hand draft of it is not something to hand in blind (both earlier drafters skipped it too). 0x0895FA54 covers the
// same curve-table family without VFPU.
//
// Audit notes (the tools flag these by address order, not by flow):
//   tools.sp_loads lists func_08AFDCD8's `lw s6, 0x168(sp)` (0x08AFDD1C): that is the third stack argument, modelled as
//   `mask = word(rt, entry + 8u)` (entry is sp before GuestFrame lowers it), not a reload of a callee-saved save.
//   tools.arg_reads lists 0x0888A878 (a2/a3 at 0x0888A880-0x0888A894): it only writes those registers with lwl/lwr
//   pairs, both halves written before the first read, so the incoming values never show. It also lists 0x088DA1C8 (a3 at
//   0x088DA20C), a loop counter that 0x088DA238 clears before the first read on every path that reaches the loop.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_463 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set like the original sets them before its `jal` (a0-a3, t0-t3 in order, so a
// callee that reads one of them sees this call's value and not a previous callee's leftover); v0 afterwards holds its result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same for a call whose v1 the caller reads (a 64-bit answer split over v0 / v1).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put_half(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---------------------------------------------------------------------------------------------------------------
// 0x0895FA54 (a0 = a parameter block, a1 = a selector): fills the block from the tables at 0x08CDE508 — the byte count at
// +0x23 selects rows of the speed tables at 0x08CDE52C / 0x08CDE534 (the first one doubled, `sll v0, v0, 1`, times
// 1/3.6; the second times 1/1000), then 0x08946734(object, rows, object+0xC, object+0x2C, 0, 0) normalises them. Two rows
// of the tables at 0x08CDE514 / +6 / +0xC give 0x50 / 0x58 / 0x60 (times 0.005), the bytes at +0x11 / +0x17 / +0x1D the
// same factor, and +0x4C / 0x134 / 0x138 / 0x13C / 0x140 / 0x144 scale factors from the bytes at +0x34 / +0x1E / +0x1F /
// +0x20 / +0x21 / +0x22. A 24-row pass over the byte tables at 0x08CDE540 / 0x08CDE558 fills 0x74, 0xD4, 0x148, 0x1A8,
// 0x208 (stride 4) and 0x268, 0x280 (stride 1); a selector of 3 maps row 5 of that pass to row 15 (row 2 of the table
// walk). v0 = the byte at +0xC8 of the pass's last row (23).

// ---------------------------------------------------------------------------------------------------------------
// 0x0888D9A8 (a0 = object, a1 = handed to 0x088D62FC, a2 = the request). One request entry of the object's table at +0x34
// (168 bytes each, entries at +0xD78; ids at +0x1018; 432-byte counters at +0x1560): the entry's state is copied to a
// stack block, patched from the request, run through the id lookups, and copied back. sp+0..sp+8 is the three-word
// argument block the update calls take; `fresh` is the request's byte at +5.
void update_entry(Runtime &rt, AllegrexContext &ctx, u32 self, u32 argument, u32 request, u32 stack) {
    const u32 buffer = stack + 0x10u;                                // s7
    const s32 index = signed_half(rt, request);                      // s2
    const u32 table = word(rt, self + 0x34u);                        // v1, re-read where the asm does
    const u32 offset = static_cast<u32>(index) * 168u;               // sll/subu chain at 0x0888DA00
    const u32 holder = word(rt, self + 4u);
    // 0x0888D9F4: the state comes out of the table entry into the stack block.
    call_set(rt, ctx, 0x0888A878u, {buffer, table + offset + 0xD78u});
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one, and the counter byte.
    const s32 byte4 = signed_byte(rt, request + 4u);
    const s32 byte5 = signed_byte(rt, request + 5u);
    const u32 half2 = half_at(rt, request + 2u);
    const u32 old_counter = byte_at(rt, buffer + 0x13u);
    const u32 fresh = byte5 != 0 ? 1u : 0u;  // s4: `sltu s4, zero, v0`
    u32 counter_byte = (static_cast<u32>(byte4) + 1u) & 0xFFu;
    if (fresh != 0u) counter_byte = 0u;  // movn
    put8(rt, buffer + 0x11u, 1u);
    const u32 count = old_counter + 1u;  // a0
    put8(rt, buffer + 0x13u, counter_byte);
    put_half(rt, buffer + 0x14u, half2);
    put8(rt, buffer + 0x12u, fresh);
    // 0x0888DA54: a new request carries its own 64-bit pair (sign-extended from its word at +8), an old one keeps the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = word(rt, request + 8u);
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = word(rt, buffer + 0x20u);
        pair_high = word(rt, buffer + 0x24u);
    }
    put(rt, buffer + 0x20u, pair_low);
    put(rt, buffer + 0x24u, pair_high);
    // 0x0888DA90: `count` words from the request's +0x10 and `count` halfwords from its +0x50 into the block.
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            put(rt, buffer + 0x28u + i * 4u, word(rt, request + 0x10u + i * 4u));
            put(rt, buffer + 0x68u + i * 4u,
                static_cast<u32>(signed_half(rt, request + 0x50u + i * 2u)));
        }
    }
    // 0x0888DAB4: the entry's id, then either the state it already had (a new request) or its stored one.
    const u32 moved = call_set(rt, ctx, 0x088DA788u, {holder, static_cast<u32>(index)});  // s3
    const u32 request_word = word(rt, request + 0x70u);
    if (fresh != 0u) {
        const u32 entry = table + offset + 0x1018u;
        // 0x0888DAE8: the stored pair decides whether the request replaces it (the byte at +0x1C35 flips the sense).
        if (byte_at(rt, entry + 0x11u) != 0u) {
            const u32 stored_low = word(rt, entry + 0x20u);
            const u32 stored_high = word(rt, entry + 0x24u);
            bool replace;
            if (stored_low == pair_low && stored_high == pair_high) {
                replace = false;  // the same pair: nothing to write back
            } else {
                bool flag;  // a1
                if (pair_high < stored_high) flag = true;
                else if (pair_high != stored_high) flag = false;
                else flag = pair_low < stored_low;
                replace = byte_at(rt, table + 0x1C35u) != (flag ? 1u : 0u);
            }
            if (replace) {
                call_set(rt, ctx, 0x0888A878u, {entry, buffer});
                call_set(rt, ctx, 0x0888AF70u, {table, buffer});
            }
        }
        // 0x0888DB48: the argument block, then the update of the moved entry (s3).
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)) + 1u);
        put(rt, moved + 0x38u, call_set(rt, ctx, 0x088D2774u, {word(rt, holder + 0x618u), stack, holder}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
        call_set(rt, ctx, 0x088D097Cu, {moved, word(rt, request + 8u)});
        put(rt, moved + 0x194u, request_word);
        put(rt, moved + 0x70u, request_word);
        // 0x0888DBB4: the counter by index, wrapped to a halfword; its remainder modulo 100 picks the slot at +0x1C.
        const u32 counter = table + static_cast<u32>(index) * 432u + 0x1560u;
        const u32 wrapped = static_cast<u32>(signed_half(rt, counter + 2u) + half_at(rt, request + 2u));
        put_half(rt, counter + 4u, wrapped);
        const s32 slot = static_cast<s32>(wrapped - 1u);
        put(rt, counter + 0x1Cu + static_cast<u32>(slot % 100) * 4u, pair_low);
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        put(rt, stack, static_cast<u32>(index));
        put(rt, stack + 4u, request_word);
        put(rt, stack + 8u, static_cast<u32>(signed_half(rt, request + 2u)));
        put(rt, moved + 0x38u,
            call_set(rt, ctx, 0x088D26B4u, {word(rt, holder + 0x618u), stack, static_cast<u32>(byte4)}));
        call_set(rt, ctx, 0x088D0934u, {moved, static_cast<u32>(byte4), request_word});
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last call.
    call_set(rt, ctx, 0x0888A878u, {table + offset + 0xD78u, buffer});
    call_set(rt, ctx, 0x0888AD94u, {table, static_cast<u32>(index), buffer});
    if (call_set(rt, ctx, 0x088D62FCu, {argument}) != 0u) return;
    if (call_set(rt, ctx, 0x088DA1C8u, {holder, static_cast<u32>(index)}) != 1u) return;
    const u32 first = call_full(rt, ctx, 0x0888CAFCu, {self, static_cast<u32>(index), fresh, 1u}).v0;
    const u32 second = ctx.gpr[3];  // v1 of that call, compared at 0x0888DD20
    put(rt, stack, first);
    put(rt, stack + 4u, second);
    put(rt, stack + 0xC0u, first);
    put(rt, stack + 0xC4u, second);
    u32 selected;
    if (fresh != 0u) {
        selected = word(rt, word(rt, holder + 0x618u) + 0x20Cu);
    } else {
        // 0x0888DCE8: (index * 12 - 0xC) picks the slot, and the load at +0xC of it is the entry at index * 12.
        const u32 slot_index = word(rt, moved + 0x2Cu);
        selected = word(rt, word(rt, holder + 0x618u) + slot_index * 12u);
    }
    if (call_set(rt, ctx, 0x08918438u, {word(rt, self + 8u), selected, 0u}) == 0u) return;
    if (second != 0u) return;
    call_set(rt, ctx, 0x0888B24Cu, {self, 0u, 0u, stack});
}

// 0x0888DD40: v0 = the request's byte at +5 (sign-extended); when it is set, 0x088936DC(self->+0x18) answers instead.
void finish_request(Runtime &rt, AllegrexContext &ctx, u32 self, u32 request) {
    const u32 flag = static_cast<u32>(signed_byte(rt, request + 5u));
    ctx.gpr[2] = flag;
    if (flag != 0u) ctx.gpr[2] = call_set(rt, ctx, 0x088936DCu, {word(rt, self + 0x18u)});
}

void func_0888D9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0x100u);
    const u32 table = word(rt, self + 0x34u);
    if (table != 0u && byte_at(rt, table + 0x1C34u) != 0u) update_entry(rt, ctx, self, argument, request, frame.at(0u));
    finish_request(rt, ctx, self, request);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08AFDCD8 (a0 = object, a1/a2/a3/t1/t3 = passed on, t0 = the vector table, t2 = the other object, stack +0 = the slot
// index of the other object, +4 = a word the record creator writes, +8 = a mask of vector indices to skip): walks the pairs
// of vector indices in the other object's slot (+0xD8 + index * 0x200 + 0x80, the 5-bit count at +0x1FC), and for each
// pair not masked out builds a segment from the two vectors, has 0x08B032A8 / 0x08B036F8 place it, clamps the parameter at
// frame +0x2C, and has 0x08B01F0C create the record (its 0 means the walk ends). v0 = the word at stack +4 on every path.
void func_08AFDCD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = ctx.gpr[29];
    const u32 object = ctx.gpr[4];
    const u32 arg_1 = ctx.gpr[5];
    const u32 arg_2 = ctx.gpr[6];
    const u32 arg_3 = ctx.gpr[7];
    const u32 table = ctx.gpr[8];
    const u32 arg_5 = ctx.gpr[9];
    const u32 other = ctx.gpr[10];
    const u32 arg_7 = ctx.gpr[11];
    GuestFrame frame(ctx, 0x160u);

    const u32 slot_index = word(rt, entry);
    const u32 mask = word(rt, entry + 8u);
    const u32 slot = word(rt, other + 0xD8u) + (slot_index << 9u) + 0x80u;
    u32 flags = word(rt, slot + 0x1FCu);
    put(rt, frame.at(0x110u), arg_3);
    const u32 object_slot = word(rt, object + 0xD8u) + (arg_3 << 9u) + 0x80u;
    put(rt, frame.at(0x108u), arg_1);
    put(rt, frame.at(0x104u), object_slot);
    put(rt, frame.at(0x10Cu), arg_2);
    put(rt, frame.at(0x114u), arg_5);
    put(rt, frame.at(0x118u), arg_7);
    const float half_scale = 0.5f;
    u32 pair_index = 0u;
    u32 entries = slot + 0x1C0u;
    const bool entered = ((flags >> 25u) & 31u) != 0u;
    if (entered) {
        while (pair_index < ((flags >> 25u) & 31u)) {
            const u32 first_index = byte_at(rt, entries);
            const u32 second_index = byte_at(rt, entries + 1u);
            const bool first_masked = (mask & (1u << (first_index & 31u))) != 0u;
            const bool second_masked = (mask & (1u << (second_index & 31u))) != 0u;
            if (!first_masked && !second_masked) {
                const u32 first_vector = table + (first_index << 4u);
                const u32 second_vector = table + (second_index << 4u);
                const GuestResult vectors = call_full(rt, ctx, 0x08C45F44u, {second_vector, first_vector});
                put(rt, frame.at(0x1Cu), frame.at(0x60u));
                put(rt, frame.at(0xF0u), vectors.v0);
                put(rt, frame.at(0xF4u), vectors.v1);
                put(rt, frame.at(0x60u), vectors.v0);
                put(rt, frame.at(0x64u), vectors.v1);
                call_set(rt, ctx, 0x08C46658u, {frame.at(0xD4u), vectors.v0, vectors.v1, frame.at(0x60u)});
                put(rt, frame.at(0x80u), word(rt, frame.at(0xD4u)));
                put(rt, frame.at(0x84u), word(rt, frame.at(0xD8u)));
                put(rt, frame.at(0x88u), word(rt, frame.at(0xDCu)));
                const u32 found = call_set(rt, ctx, 0x08B032A8u,
                                           {object_slot, first_vector, frame.at(0x80u), frame.at(0x20u), frame.at(0x24u)});
                if (found == 0u) {
                    flags = word(rt, slot + 0x1FCu);
                } else {
                    put(rt, frame.at(0x74u), word(rt, first_vector));
                    put(rt, frame.at(0x78u), word(rt, first_vector + 4u));
                    put(rt, frame.at(0x7Cu), word(rt, first_vector + 8u));
                    put(rt, frame.at(0x18u), first_vector);
                    const u32 hit = call_set(rt, ctx, 0x08B036F8u,
                                             {object_slot, arg_5, frame.at(0x74u), frame.at(0x80u), frame.at(0x28u),
                                              frame.at(0x8Cu), frame.at(0x2Cu)});
                    put(rt, frame.at(0x100u), hit);
                    if (static_cast<s32>(hit) < 0) {
                        flags = word(rt, slot + 0x1FCu);
                    } else {
                        // 0x08AFDE54: clamp the parameter at +0x2C into [+0x20, +0x24].
                        if (float_at(rt, frame.at(0x2Cu)) < float_at(rt, frame.at(0x20u))) {
                            put(rt, frame.at(0x2Cu), word(rt, frame.at(0x20u)));
                        }
                        if (float_at(rt, frame.at(0x24u)) < float_at(rt, frame.at(0x2Cu))) {
                            put(rt, frame.at(0x2Cu), word(rt, frame.at(0x24u)));
                        }
                        put(rt, frame.at(0x14u), first_vector);
                        const GuestResult point = call_full(rt, ctx, 0x08C45EA8u, {frame.at(0x80u)});
                        put(rt, frame.at(0x48u), point.v0);
                        put(rt, frame.at(0x4Cu), point.v1);
                        put(rt, frame.at(0xF0u), point.v0);
                        const GuestResult shifted = call_full(rt, ctx, 0x08C46048u, {frame.at(0x14u), frame.at(0x48u)});
                        put(rt, frame.at(0x50u), shifted.v0);
                        put(rt, frame.at(0x54u), shifted.v1);
                        put(rt, frame.at(0xF0u), shifted.v0);
                        const GuestResult node = call_full(rt, ctx, 0x08C45F30u, {object, frame.at(0x50u)});
                        put(rt, frame.at(0x58u), node.v0);
                        put(rt, frame.at(0xF0u), node.v0);
                        put(rt, frame.at(0xF4u), node.v1);
                        put(rt, frame.at(0x5Cu), node.v1);
                        // 0x08AFDEE8: the node's two pointers give a position (three floats) and an extent block.
                        const u32 chain = word(rt, node.v1);
                        const u32 position = word(rt, chain);
                        put(rt, frame.at(0xC8u), word(rt, position));
                        put(rt, frame.at(0xCCu), word(rt, position + 4u));
                        put(rt, frame.at(0xD0u), word(rt, position + 8u));
                        const u32 extent = word(rt, node.v1 + 4u);
                        call_set(rt, ctx, 0x08BBBECCu, {frame.at(0xD4u), word(rt, extent), extent + 4u});
                        call_set(rt, ctx, 0x08BAE2FCu, {frame.at(0xBCu), frame.at(0xC8u), frame.at(0xD4u)});
                        call_set(rt, ctx, 0x08BAC284u, {frame.at(0x98u), node.v0, frame.at(0xBCu)});
                        const GuestResult basis = call_full(rt, ctx, 0x08BDCCB8u, {frame.at(0x98u), object + 0x20u});
                        put(rt, frame.at(0x40u), basis.v0);
                        put(rt, frame.at(0x44u), basis.v1);
                        put(rt, frame.at(0xF0u), basis.v0);
                        put(rt, frame.at(0xF4u), basis.v1);
                        call_set(rt, ctx, 0x08BAE2FCu, {frame.at(0xA4u), basis.v0, basis.v1});
                        const GuestResult world = call_full(rt, ctx, 0x08BAE278u, {object, frame.at(0x8Cu)});
                        put(rt, frame.at(0x38u), world.v0);
                        put(rt, frame.at(0x3Cu), world.v1);
                        put(rt, frame.at(0xF0u), world.v0);
                        put(rt, frame.at(0xF4u), world.v1);
                        const GuestResult placed = call_full(rt, ctx, 0x08BAE28Cu, {frame.at(0x38u)});
                        put(rt, frame.at(0x10u), placed.v0);
                        put(rt, frame.at(0xF0u), placed.v0);
                        call_set(rt, ctx, 0x08BAC284u,
                                 {frame.at(0xD4u), word(rt, placed.v0), word(rt, placed.v0 + 4u)});
                        call_set(rt, ctx, 0x08BAE364u, {frame.at(0xB0u), frame.at(0xD4u)});
                        const GuestResult other_basis =
                            call_full(rt, ctx, 0x08BAC270u, {frame.at(0xA4u), other + 0x20u});
                        put(rt, frame.at(0x30u), other_basis.v0);
                        put(rt, frame.at(0x34u), other_basis.v1);
                        put(rt, frame.at(0xF0u), other_basis.v0);
                        put(rt, frame.at(0xF4u), other_basis.v1);
                        call_set(rt, ctx, 0x08BAC428u,
                                 {frame.at(0x68u), other_basis.v0, other_basis.v1});
                        // 0x08AFDFD4: the record creator; a1 points at the caller's second stack slot.
                        put(rt, frame.at(0u), slot_index);
                        put(rt, frame.at(4u), pair_index);
                        put(rt, frame.at(8u), frame.at(0x68u));
                        put(rt, frame.at(0xCu), frame.at(0xB0u));
                        const u32 record = call_set(rt, ctx, 0x08B01F0Cu,
                                                    {arg_1, entry + 4u, 2u, arg_2, arg_3, hit, frame.at(0x98u), arg_7});
                        if (record == 0u) break;
                        put(rt, record + 0x30u, word(rt, frame.at(0x28u)));
                        const u32 object_body = word(rt, object + 0xD8u);
                        const u32 other_body = word(rt, other + 0xD8u);
                        put_float(rt, record + 0x24u,
                                  psp_mul(float_at(rt, object_body + 0x68u) + float_at(rt, other_body + 0x68u),
                                          half_scale));
                        put_float(rt, record + 0x28u,
                                  psp_mul(float_at(rt, object_body + 0x64u) + float_at(rt, other_body + 0x64u),
                                          half_scale));
                        put_float(rt, record + 0x2Cu,
                                  psp_mul(float_at(rt, object_body + 0x6Cu), float_at(rt, other_body + 0x6Cu)));
                        flags = word(rt, slot + 0x1FCu);
                    }
                }
            }
            ++pair_index;
            entries += 2u;
        }
    }
    ctx.gpr[2] = word(rt, entry + 4u);
}

} // namespace
} // namespace new_batch_main_463
} // namespace gt::game

#define MAIN463(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_463::name, gt::ReturnKind::kind)
MAIN463(0x08AFDCD8u, func_08AFDCD8, Word);
MAIN463(0x0888D9A8u, func_0888D9A8, Word);

// ---- from main-session batch 464 (draft 7db1513b18fa9928bdd97cac72b0ecdde62d5242) ----
// New batch, main session 464: three large functions drafted from `tools.disasm` as structured C. Two are re-drafts of
// earlier, gate-mismatching drafts (0x089DA994, 0x0886ECD4); the third (0x08A4E198) was skipped twice as too hard and is
// written here for the first time. Hand-written: no recompiler output was copied. No names: none has evidence yet.
//
// The three fixes the earlier gate runs pointed at:
//   0x089DA994  the selector that is neither 0 nor 1 returns v0 = 0xFFFF (the `ori v0, zero, 0xFFFF` in the bnez's delay
//               slot at 0x089DAD3C), not the entry's 1; the eleven-word table at 0x08CDEAB8 reads 0x08C8CC28 downwards in
//               steps of 4 (the old draft had steps of 8), stored in steps of 8.
//   0x0886ECD4  the third command tag is 0x414E494D ("ANIM"), not "DCIM": its handler is the tail at 0x0886EE88, and the
//               fall-through exit leaves that same constant in v0.
//   0x08A4E198  new; the count is accumulated at the exact points the asm adds to s3 (the loop-top parse, a second parse
//               inside the '%'-command and the '[' handlers, and the +1/+2 offsets those handlers add).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_464 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping the callee's v1 too: 0x08A4E198 stores that word's low half into the pair it hands on, and the
// original's `sh v1` after the `jal` reads the callee's v1, never a value it loaded before the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with float arguments in $f12..; returns v0 and leaves v0/v1/f0 as the callee left them.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ------------------------------------------------------------------------------------------------------------------
// 0x089DA994 (selector = a0, id = a1): an engine table setup chosen by the two arguments.
//   selector 1, id 0xFFFF: constructs the two statics at 0x08CF5428 / 0x08CF5400, hands the 0x1C0-byte descriptor at
//   0x08CF531C to 0x08A92114, fills 0x08CDEAB8 from eleven words of 0x08C8CC00..0x08C8CC28, passes the 0x0B-entry table
//   to 0x08B2095C, registers a callback pair with 0x0897D534 and then twelve (name, value) pairs through 0x08C0645C;
//   v0 is the last registration's result.
//   selector 0, id 0xFFFF: destroys 0x08CF5400 and tail-calls the destructor of 0x08CF5428.
//   Anything else: v0 = 0xFFFF (selectors 0 and 1 with another id, and every other selector).
// The arguments are only compared, never dereferenced.
void func_089DA994(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    if (selector == 0u) {
        if (id != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        {
            GuestFrame frame(ctx, 0x70u);
            call_set(rt, ctx, 0x08B28DC4u, {0x08CF5400u});
        }
        tail_call(ctx, 0x08B28DC4u, {0x08CF5428u});  // the frame is popped in the jump's delay slot
        return;
    }
    if (selector != 1u) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    if (id != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0x70u);
    call_set(rt, ctx, 0x08B28DCCu, {0x08CF5428u});
    call_set(rt, ctx, 0x08B28DCCu, {0x08CF5400u});
    call_set(rt, ctx, 0x08A92114u,
         {0x08CF531Cu, 0x08CA7434u, 0x1C0u, 0x089DA8C4u, 0x089DBB5Cu, 0x089DA8E8u});
    for (u32 index = 0u; index != 0xBu; ++index)
        put(rt, 0x08CDEAB8u + 8u * index, word(rt, 0x08C8CC28u - 4u * index));
    call_set(rt, ctx, 0x08B2095Cu, {0x08CF53F8u, 0x08CDEAB8u, 0x0Bu});
    call_set(rt, ctx, 0x0897D534u, {0x08CF530Cu, 0x08CA7434u, 0x089DC0ECu, 0x089DB78Cu});
    // The twelve registrations in the order the asm makes them: name, text, the two stack words copied out of the
    // pair at `pair`, and the descriptor the pair is handed to.
    struct Registration {
        u32 name;
        u32 text;
        u32 pair;
    };
    static constexpr Registration kRegistrations[] = {
        {0x08CF53E8u, 0x08CA7440u, 0x08C8D364u}, {0x08CF53D8u, 0x08CA744Cu, 0x08C8D35Cu},
        {0x08CF53C8u, 0x08CA7454u, 0x08C8D354u}, {0x08CF53B8u, 0x08CA745Cu, 0x08C8D34Cu},
        {0x08CF53A8u, 0x08CA7468u, 0x08C8D344u}, {0x08CF5398u, 0x08CA7474u, 0x08C8D33Cu},
        {0x08CF5388u, 0x08CA7480u, 0x08C8D334u}, {0x08CF5378u, 0x08CA7490u, 0x08C8D32Cu},
        {0x08CF5368u, 0x08CA749Cu, 0x08C8D324u}, {0x08CF5358u, 0x08CA74A8u, 0x08C8D31Cu},
        {0x08CF5348u, 0x08CA74B4u, 0x08C8D314u}, {0x08CF5338u, 0x08CA74BCu, 0x08C8D30Cu},
    };
    u32 result = 0u;
    for (u32 index = 0u; index != 0xCu; ++index) {
        const Registration &registration = kRegistrations[index];
        const u32 slot = frame.at(0x58u - 8u * index);
        put(rt, slot, word(rt, registration.pair));
        put(rt, slot + 4u, word(rt, registration.pair + 4u));
        result = call_set(rt, ctx, 0x08C0645Cu, {registration.name, registration.text, slot, 0x08CF530Cu});
    }
    ctx.gpr[2] = result;
}

// ------------------------------------------------------------------------------------------------------------------
// 0x08A4E198 (self = a0, input = a1): a text-command walker. word(self + 0x20) is the parser state (0x08A4DF6C reads
// one token and stores the consumed length at its a1), byte(self + 0x24) a flag; word(state + 0x70) keeps the latest
// token. Each step parses the lookahead, accumulates the consumed lengths, and dispatches on the token just read: '%'
// (0x25) and '#' (0x23) begin a command whose lookahead (0x25, 0x42 'B', 0x43 'C', 0x5B '[') picks a handler, and the
// '[' handler looks at the input byte. A handler that answers non-zero stops the walk with -1; a parse returning 0 ends
// it with the accumulated count, v0.
void func_08A4E198(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    put(rt, frame.at(0x20u), ctx.gpr[5]);  // the input cursor lives at sp + 0x20
    u32 token = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(0u)});
    u32 total = word(rt, frame.at(0u));
    if (token == 0u) {
        put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
        ctx.gpr[2] = total;
        return;
    }
    // 0x08A4E4F4..0x08A4E540: the fall-through handler, reached both below 0x43 and above 0x5B. The pair carries
    // 0x08A4F5C0's v0 and the low half of its v1 (the `sh v1` after the `jal` reads the callee's v1).
    const auto fall_through = [&](u32 current) -> bool {
        const u32 state = word(rt, self + 0x20u);
        const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {current});
        put_half(rt, frame.at(0x34u), result.v1);
        put(rt, frame.at(0x08u), result.v0);
        put_half(rt, frame.at(0x0Cu), result.v1);
        put(rt, frame.at(0x30u), result.v0);
        return call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x08u), byte_at(rt, self + 0x24u)}) != 0u;
    };
    for (;;) {
        u32 next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
        u32 length = word(rt, frame.at(4u));
        put(rt, word(rt, self + 0x20u) + 0x70u, next);
        total += length;
        bool failed = false;
        if (token != 0x25u && token != 0x23u) {
            // 0x08A4E21C..0x08A4E270: an ordinary token; the pair carries 0x08A4F5C0's v0 and the low half of its v1.
            const u32 state = word(rt, self + 0x20u);
            const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {token});
            put_half(rt, frame.at(0x34u), result.v1);
            put(rt, frame.at(0x14u), result.v0);
            put_half(rt, frame.at(0x18u), result.v1);
            put(rt, frame.at(0x30u), result.v0);
            failed = call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x14u), byte_at(rt, self + 0x24u)}) != 0u;
        } else if (next == 0x42u) {
            // 0x08A4E308..0x08A4E37C ('B'): the pair comes from 0x08A4E01C's v0 and v1; a second parse.
            const GuestResult result = call_keep(rt, ctx, 0x08A4E01Cu, {self, frame.at(0x20u)});
            put_half(rt, frame.at(0x34u), result.v1);
            put(rt, frame.at(0x30u), result.v0);
            put(rt, frame.at(0x1Au), result.v0);
            put_half(rt, frame.at(0x1Eu), result.v1);
            next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
            length = word(rt, frame.at(4u));
            put(rt, word(rt, self + 0x20u) + 0x70u, next);
            total += length;
            failed = call_set(rt, ctx, 0x08A4F3CCu,
                          {word(rt, self + 0x20u), frame.at(0x1Au), byte_at(rt, self + 0x24u)}) != 0u;
        } else if (next < 0x43u) {
            if (next == 0x25u) {
                // 0x08A4E380..0x08A4E3F0 ('%'): a second parse; the pair carries that parse's length.
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total += length;
                const u32 state = word(rt, self + 0x20u);
                const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {token});
                put_half(rt, frame.at(0x34u), result.v1);
                put(rt, frame.at(0x30u), result.v0);
                put(rt, frame.at(0x0Eu), result.v0);
                put_half(rt, frame.at(0x12u), result.v1);
                failed = call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x0Eu), byte_at(rt, self + 0x24u)}) != 0u;
            } else {
                failed = fall_through(token);
            }
        } else if (next == 0x43u) {
            // 0x08A4E2B4..0x08A4E304 ('C'): the token is flushed through 0x08A4E6F4, the word 0x08A4DFB4 answers goes to
            // state+0x3C when the flag is set; a second parse and nothing afterwards.
            call_set(rt, ctx, 0x08A4E6F4u, {word(rt, self + 0x20u), 0u, byte_at(rt, self + 0x24u)});
            const u32 result = call_set(rt, ctx, 0x08A4DFB4u, {self, frame.at(0x20u)});
            if (byte_at(rt, self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, result);
            next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
            length = word(rt, frame.at(4u));
            put(rt, word(rt, self + 0x20u) + 0x70u, next);
            total += length;
        } else if (next == 0x5Bu) {
            // 0x08A4E3F4..0x08A4E4F0 ('['): the input byte at the cursor decides between two handlers.
            const u32 cursor = word(rt, frame.at(0x20u));
            if (byte_at(rt, cursor) == 0x43u) {
                put(rt, frame.at(0x20u), cursor + 1u);  // written in the 0x08A4E6F4 call's delay slot
                call_set(rt, ctx, 0x08A4E6F4u, {cursor, 0u, byte_at(rt, self + 0x24u)});
                const u32 result = call_set(rt, ctx, 0x08A4DFB4u, {self, frame.at(0x20u)});
                if (byte_at(rt, self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, result);
                put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total = total + 2u + length;
            } else {
                const GuestResult result = call_keep(rt, ctx, 0x08A4E01Cu, {self, frame.at(0x20u)});
                put_half(rt, frame.at(0x34u), result.v1);
                put(rt, frame.at(0x30u), result.v0);
                put(rt, frame.at(0x1Au), result.v0);
                put_half(rt, frame.at(0x1Eu), result.v1);
                const u32 base = total + 1u;
                put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total = base + length;
                failed = call_set(rt, ctx, 0x08A4F3CCu,
                              {word(rt, self + 0x20u), frame.at(0x1Au), byte_at(rt, self + 0x24u)}) != 0u;
            }
        } else {
            failed = fall_through(token);
        }
        if (failed) {
            ctx.gpr[2] = 0xFFFFFFFFu;  // s3 = -1 in the jump's delay slot, v0 = s3 at the exit
            return;
        }
        token = next;
        put(rt, frame.at(0u), word(rt, frame.at(4u)));  // the loop branch's delay slot
        if (next == 0u) {
            put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
            ctx.gpr[2] = total;
            return;
        }
    }
}

// ------------------------------------------------------------------------------------------------------------------
// 0x0886ECD4 (self = a0, arg = a1, command = a2): a camera/scene command dispatcher. a0 is the scene object, a1 an
// object whose first word leads to a callback, a2 the command text. The command is reduced to a four-character tag
// (0x08AC2690) and dispatched: DCOP, DCOT, CMOF and ANIM read two token payloads off the stack and hand them on,
// POSX/POSY/POSZ read two positions, CAMS copies three scalars into the scene at +0x7C/+0x80/+0x84. v0 is the entry
// guard's non-zero result, otherwise the tag constant a failed comparison left in v0, or the last handler's result.

// DCOP / DCOT / CMOF: token 0 into one stack buffer, its payload into [sp] through 0x08AC2910, token 1 into a
// second buffer, its payload into [sp + 0x3C] through 0x08AC2A8C, then the scene, the payload byte and the
// second payload to `target`. v0 = target's result.
void dispatch_token_pair(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                         u32 first_offset, u32 second_offset, u32 target) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC2910u, {first, frame.at(0u), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {first});
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    call_set(rt, ctx, 0x08AC2A8Cu, {second, frame.at(0x3Cu), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, target,
         {word(rt, self + 0x70u), rt.memory().load8(frame.at(0u)), word(rt, frame.at(0x3Cu))});
}

// POSX / POSY / POSZ: the same two-token read into two stack slots; the second token's payload pointer (v0 of
// 0x08AC2900) goes to 0x0886CBE8 with the scene part.
void dispatch_position(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                       u32 first_offset, u32 second_offset) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC28E8u, {first});  // a float the original drops
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC26DCu, {first});
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    const u32 payload = call_set(rt, ctx, 0x08AC2900u, {second});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, 0x0886CBE8u, {word(rt, self + 0x1Cu), frame.at(0x40u), payload});
}

// ANIM: with the object part present, the callback at word(word(a1) + 0xC) runs with the command's token length,
// then the scene's byte +0x7C is cleared, a bitfield in the stack word at +0x40 is set to 2 and the pair goes on
// to 0x0886F854 / 0x0886F894. v0 is the tag when the second object part is null, else 0x0886F894's result.
void dispatch_image(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 arg, u32 command,
                    u32 part2, u32 part5) {
    if (part5 == 0u) {
        ctx.gpr[2] = 0x414E494Du;  // "ANIM"
        return;
    }
    if (part2 != 0u) {
        const u32 callback = word(rt, word(rt, arg) + 0xCu);  // read in the 0x08AC26BC call's delay slot
        const u32 length = call_set(rt, ctx, 0x08AC26BCu, {command});
        (void)call_floats(rt, ctx, callback, {arg, length}, {});
        const u32 scene = word(rt, self + 0x70u);
        ctx.fpr[12] = float_at(rt, scene + 0x80u);
        ctx.fpr[13] = ctx.fpr[0];
        ctx.fpr[14] = float_at(rt, scene + 0x84u);
        call_floats(rt, ctx, 0x088725E4u, {part2, rt.memory().load8(scene + 0x7Cu)},
                    {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14]});
    }
    const u32 scene = word(rt, self + 0x70u);
    rt.memory().store8(scene + 0x7Cu, 0u);
    const u32 flags = word(rt, frame.at(0x40u));
    put(rt, frame.at(0x40u), (flags & ~0xE0u) | (2u << 5));
    call_set(rt, ctx, 0x0886F854u, {frame.at(0x40u), arg, command});
    call_set(rt, ctx, 0x0886F894u, {part5, frame.at(0x40u)});
}

void func_0886ECD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 command = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0u);

    // a0 = word(a0 + 0x1C) sits in the jal's delay slot; a1/a2 are still the caller's (0x0886B1CC reads a2).
    if (call_set(rt, ctx, 0x0886B1CCu, {word(rt, self + 0x1Cu), arg, command}) != 0u)
        return;  // v0 = the guard's result

    const u32 part2 = call_set(rt, ctx, 0x0886A9A0u, {self, 2u});
    const u32 part5 = call_set(rt, ctx, 0x0886A9A0u, {self, 5u});
    const u32 tag = call_set(rt, ctx, 0x08AC2690u, {command});

    if (tag == 0x44434F50u) {  // DCOP
        dispatch_token_pair(rt, ctx, frame, self, command, 0x10u, 0x0Cu, 0x088730B0u);
        return;
    }
    if (tag > 0x44434F50u) {
        if (tag == 0x504F5358u) {  // POSX; v0 = the sltu of the comparison when the object part is null
            if (part2 == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            dispatch_position(rt, ctx, frame, self, command, 0x38u, 0x34u);
            return;
        }
        if (tag > 0x504F5358u) {
            if (tag == 0x504F5359u) {  // POSY; v0 = the tag the delay slot loaded
                if (part2 == 0u) {
                    ctx.gpr[2] = 0x504F535Au;
                    return;
                }
                dispatch_position(rt, ctx, frame, self, command, 0x30u, 0x2Cu);
                return;
            }
            if (tag != 0x504F535Au) {  // POSZ
                ctx.gpr[2] = 0x504F535Au;
                return;
            }
            if (part2 == 0u) {
                ctx.gpr[2] = 0x504F535Au;
                return;
            }
            dispatch_position(rt, ctx, frame, self, command, 0x28u, 0x24u);
            return;
        }
        if (tag != 0x4443544Fu) {  // DCOT
            ctx.gpr[2] = 0x4443544Fu;
            return;
        }
        dispatch_token_pair(rt, ctx, frame, self, command, 0x08u, 0x04u, 0x08873260u);
        return;
    }
    if (tag == 0x43414D53u) {  // CAMS
        const u32 first = frame.at(0x20u);
        const u32 scene = word(rt, self + 0x70u);
        call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
        const u32 flag = call_set(rt, ctx, 0x08AC2894u, {first});
        rt.memory().store8(scene + 0x7Cu, static_cast<std::uint8_t>(flag));
        call_set(rt, ctx, 0x08AC26DCu, {first});
        const u32 second = frame.at(0x1Cu);
        const u32 scene2 = word(rt, self + 0x70u);
        call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
        call_floats(rt, ctx, 0x08AC28E8u, {second}, {});  // returns the float in $f0
        put_float(rt, scene2 + 0x80u, ctx.fpr[0]);
        call_set(rt, ctx, 0x08AC26DCu, {second});
        const u32 scene3 = word(rt, self + 0x70u);
        put_float(rt, scene3 + 0x84u, 1.0f);
        ctx.gpr[2] = scene3;  // v0 = the last scene load
        return;
    }
    if (tag == 0x434D4F46u) {  // CMOF
        dispatch_token_pair(rt, ctx, frame, self, command, 0x18u, 0x14u, 0x08873194u);
        return;
    }
    if (tag != 0x414E494Du) {  // ANIM
        ctx.gpr[2] = 0x414E494Du;
        return;
    }
    dispatch_image(rt, ctx, frame, self, arg, command, part2, part5);
}

} // namespace
} // namespace new_batch_main_464
} // namespace gt::game

#define NEWMAIN464(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_464::name, gt::ReturnKind::kind)
NEWMAIN464(0x089DA994u, func_089DA994, Word);
NEWMAIN464(0x08A4E198u, func_08A4E198, Word);
NEWMAIN464(0x0886ECD4u, func_0886ECD4, Word);

// ---- from main-session batch 465 (draft b3fb0f15a85d6ce6a35af231d8f50095c6f5d001) ----
// New batch, main session 465: two long functions whose first drafts mismatched the original in the gate, written again from
// `tools.disasm` as structured C. No names: none of the two has evidence for one; the comments describe the access shapes.
//
// What the gate saw on the first draft, and where this draft differs:
// - 0x08B02938 (commit 1e0dfee): "RAM at 0x09ED537C: original 63, decompiled F8" — that address is `container + 0x1C`, and
//   the draft wrote ONE index there. The asm computes two different ones with the same `sra 4` / `mult 0xEEEEEEEF` trick: the
//   index relative to `word(container + 0)` goes into the 2-byte list at +0x2C (0x08B02D30), and the index relative to
//   `*(word(container + 0x24))` into the halfwords at +0x1C / +0x1E (0x08B02CF8). The draft used the first one for both.
// - 0x088FD508 (commit 720e308): "v0: original 0x00000000, decompiled 0x00000001" with a2 = 0 — the first draft returned
//   0x089624FC's answer on that path. The asm zeroes v0 in the *delay slot* of `beqz $v0` (0x088FD544, a plain branch, so the
//   slot always runs), so `beqz $s1` at 0x088FD548 leaves the epilogue with v0 = 0. The rest of the body is the draft's,
//   re-read against the asm: the pair of `lw $a1, 0x4(...)` / `lw $a2, 0x0(...)` globals the 0x08BBC08C call passes in a1/a2
//   is now passed explicitly.
//
// Not drafted: 0x08C66844 (306 instructions, a number formatter). It addresses its locals through a frame pointer and a
// variable-length stack (`subu $sp, $sp, $ins(...)` at five sites, one of them inside a loop, plus an accumulated 0x100-byte
// table at fp + 0x20) and hands those buffers to its callees through a3/t2/t3. Reproducing the alloca'd buffers exactly is a
// precondition for every callee's behaviour and I could not pin it down with confidence: skipped, not guessed.
//
// tools.literal_check: 0xEEEEEEEF in 0x08B02938 needs `--allow 0x08B02938:0xEEEEEEEF` — the asm builds it as `lui $v1, 0xEEEE`
// then `ori $a1, $v1, 0xEEEF`, a pair into a register other than the lui's, which the tool cannot pair up.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_465 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call whose v0 / v1 / f0 stay in the registers as the original's `jal` leaves them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v0, offset(vtable); jalr v0`: v1 holds the vtable the slot came from, as the original loads it.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The ll / sc counters, one thread: a load, an add and a store. A decrement leaves the old value in a0 (its answer) and v0 = 1
// (the sc's success flag); the caller compares the old value, as the originals' `bne`/`bnel $a0, 1` does.
u32 atomic_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}
void atomic_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The 0xF0-byte element copy: 16-byte chunks, the loads of a chunk before its stores (0x08B02A4C / 0x08B02C7C).
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

// 0x08B02938 (a0 = a container of 0xF0-byte elements, a1 = the element to copy in): inserts or appends one element and
// returns it (0 when an append lands at the container's null end). The halfword at +0x0C is the selector: -1 appends (the
// element goes to the end pointer at +4 when it differs from the limit at +8; a null end stores the literal size 0xF0 as the
// new end, an end equal to the limit asks 0x08C48488(container, end, value) to grow the vector and copy), anything else copies
// the element into the slot at `*(word(container + 0x14)) + selector * 0xF0` (a negative selector leaves the slot at 0 and the
// element at 0, and the copy then faults — as it does in the original). 0x08C48120(frame + 0x60, container + 0x0C,
// frame + 0x14) runs between, with the three iterator-shaped blocks at frame + 0x04 / 0x38 / 0x48 it reads; the two words it is
// handed from frame + 0x44 and frame + 0x34 are dead stack the original copies from the same slots.
//
// Both paths meet in the same tail: the old selector goes to element + 0xE8, the element's index (the `>> 4` times 15's
// inverse modulo 2^32, i.e. a division by 0xF0) is written through a halfword pair (+0x1E when the first was -1, then +0x1C)
// and the count at +0x20 rises; when bit 7 of the value's +0xE2 is clear the index goes into the 2-byte list at +0x2C
// (0x08C47EA4 grows it; a null end stores 2 as the new end without the store).
void func_08B02938(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x90u);
    const u32 container = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const s32 selector = static_cast<s16>(half_u(rt, container + 0x0Cu));
    u32 element;  // s0
    if (selector == -1) {
        const u32 end = word(rt, container + 4u);  // t8
        if (end == word(rt, container + 8u)) {
            // The vector grows: the callee copies the element and writes the new end; t8 is only re-read here.
            (void)call(rt, ctx, 0x08C48488u, {container, end, value});
            element = word(rt, container + 4u) - 0xF0u;
        } else {
            if (end != 0u) copy_record(rt, end, value);
            const u32 new_end = end != 0u ? end + 0xF0u : 0xF0u;  // the `addiu` runs on the null end too
            put(rt, container + 4u, new_end);
            element = new_end - 0xF0u;
        }
        if (element == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    } else {
        const u32 table = word(rt, container + 0x14u);
        const u32 slot = selector >= 0 ? word(rt, table) + static_cast<u32>(selector) * 0xF0u : 0u;
        element = slot;
        put(rt, frame.at(0x04u), word(rt, frame.at(0x44u)));  // dead stack, as the original reads it
        put(rt, frame.at(0x08u), table);
        put(rt, frame.at(0x0Cu), slot);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), word(rt, frame.at(0x34u)));  // dead stack again
        put(rt, frame.at(0x18u), table);
        put(rt, frame.at(0x1Cu), slot);
        put(rt, frame.at(0x20u), 0u);
        put(rt, frame.at(0x38u), table);
        put(rt, frame.at(0x3Cu), slot);
        put(rt, frame.at(0x40u), 0u);
        put(rt, frame.at(0x48u), table);
        put(rt, frame.at(0x4Cu), slot);
        put(rt, frame.at(0x50u), 0u);
        (void)call(rt, ctx, 0x08C48120u, {frame.at(0x60u), container + 0x0Cu, frame.at(0x14u)});
        put(rt, frame.at(0x24u), word(rt, frame.at(0x60u)));
        put(rt, frame.at(0x28u), word(rt, frame.at(0x64u)));
        put(rt, frame.at(0x2Cu), word(rt, frame.at(0x68u)));
        put(rt, frame.at(0x30u), word(rt, frame.at(0x6Cu)));
        copy_record(rt, slot, value);
    }
    // One index per base: the vector at +0 (used for the list at +0x2C, 0x08B02CB4) and *(word(container + 0x24)) (used for
    // +0x1C / +0x1E, 0x08B02CD8). Both are `((element - base) >> 4) * 0xEEEEEEEF` truncated to a signed halfword, in the asm's
    // order (the first one before the +0xE8 store).
    const u32 index_in_vector = static_cast<u32>(static_cast<s16>(
        static_cast<u32>(static_cast<s32>(element - word(rt, container)) >> 4) * 0xEEEEEEEFu));
    const s32 previous = static_cast<s16>(half_u(rt, container + 0x1Cu));  // a0 at 0x08B02CC0
    put16(rt, element + 0xE8u, static_cast<u32>(previous));
    const u32 base = word(rt, word(rt, container + 0x24u));  // v1 then v0 at 0x08B02CD8
    const u32 index_in_node = static_cast<u32>(static_cast<s16>(
        static_cast<u32>(static_cast<s32>(element - base) >> 4) * 0xEEEEEEEFu));
    if (previous == -1) put16(rt, container + 0x1Cu + 2u, index_in_node);  // the beql's delay slot, when it was -1
    put16(rt, container + 0x1Cu, index_in_node);
    put(rt, container + 0x20u, word(rt, container + 0x20u) + 1u);
    if ((half_u(rt, value + 0xE2u) & 0x80u) == 0u) {
        const u32 end = word(rt, container + 0x30u);
        put16(rt, frame.at(0u), index_in_vector);  // the beq's delay slot, whatever it decides
        if (end == word(rt, container + 0x34u)) {
            (void)call(rt, ctx, 0x08C47EA4u, {container + 0x2Cu, end, frame.at(0u)});
        } else if (end != 0u) {
            put16(rt, end, index_in_vector);
            put(rt, container + 0x30u, word(rt, container + 0x30u) + 2u);
        } else {
            put(rt, container + 0x30u, 2u);  // a null end: the new end is the element's size, nothing stored
        }
    }
    ctx.gpr[2] = element;
}

// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted pair on self and a delegate. 0x089624FC(source,
// source, other) decides first (zero returns 0), and a null `other` returns 0 as well — the delay slot of that test zeroes v0.
// `other` answers virtual word 0x38 (v1 holds its vtable); two -1 answers return 0. A 0x548-byte object is allocated
// (0x08B62344), constructed by 0x088FCA30(object, source, other, 0) and given the vtable 0x08CC51A8; a 0x10-byte holder takes
// 0x08CC51B8 with the counts 1 / 1 and the object at +0x0C, and 0x08B8E380(frame + 4, object, object, 1) runs on it. The pair at
// self + 0x10 / 0x14 is replaced (the previous holder released through its counted vtable words 8 / 0x0C), the global pair at
// 0x08C8A4E8 is handed to 0x08BBC08C(frame + 8, ...), and the new object's owner word at +4 is locked (0x08B34888) and its
// +0x2C counter read: not zero builds a 0x14-byte node 0x08CC51D0 and links it into the owner's list at +0x34 / +0x38 (with the
// guarded static block 0x08D76498 behind the byte 0x08D761B8), zero invokes the delegate 0x08BBC08C answered with, where bit 0
// of its second word picks a member-function slot and the second word halved is the `this` adjustment. The owner is unlocked
// (0x08B34B24) and the holder released twice more. v0 = 1 on every later exit, 0 on the two early ones.
void func_088FD508(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];    // s2
    const u32 source = ctx.gpr[5];  // s3
    const u32 other = ctx.gpr[6];   // s1
    // a3 / t0-t3 are not set before this call: the callee sees the caller's own.
    if (call(rt, ctx, 0x089624FCu,
             {source, source, other, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (other == 0u) {  // the delay slot of the test above zeroed v0, so this answers 0, not the call's answer
        ctx.gpr[2] = 0u;
        return;
    }
    const GuestResult answered = virtual_call(rt, ctx, word(rt, other), 0x38u, {other});
    if (answered.v0 == 0xFFFFFFFFu && answered.v1 == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x548u});
    (void)call(rt, ctx, 0x088FCA30u, {object, source, other, 0u});
    put(rt, object, 0x08CC51A8u);
    put(rt, frame.at(0u), object);
    const u32 holder = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, holder + 4u, 1u);
    put(rt, holder, 0x08CC51B8u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0xCu, object);
    put(rt, frame.at(4u), holder);  // the delay slot of the call below
    (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object, 1u});
    const u32 previous = word(rt, self + 0x14u);  // s0
    put(rt, frame.at(0u), word(rt, self + 0x10u));
    put(rt, self + 0x14u, holder);
    put(rt, self + 0x10u, object);
    put(rt, frame.at(4u), previous);  // the delay slot of the test below
    if (previous != 0u) {
        if (atomic_decrement(rt, ctx, previous + 4u) == 1u) {
            (void)virtual_call(rt, ctx, word(rt, previous), 8u, {previous});
            if (atomic_decrement(rt, ctx, previous + 8u) == 1u)
                (void)virtual_call(rt, ctx, word(rt, previous), 0xCu, {previous});
        }
    }
    put(rt, frame.at(0x0Cu), word(rt, 0x08C8A4E8u + 4u));
    put(rt, frame.at(0x08u), word(rt, 0x08C8A4E8u));
    const GuestResult pair = call_keep(rt, ctx, 0x08BBC08Cu,
                                       {frame.at(8u), word(rt, 0x08C8A4E8u + 4u), word(rt, 0x08C8A4E8u)});
    const u32 keep = word(rt, self + 0x14u);  // s1, the holder just installed
    put(rt, frame.at(0x10u), pair.v0);
    put(rt, frame.at(0x14u), pair.v1);
    put(rt, frame.at(0x20u), pair.v0);
    put(rt, frame.at(0x24u), pair.v1);
    if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
    const u32 inserted = word(rt, self + 0x10u);  // s3
    const u32 owner = word(rt, object + 4u);      // s6, from s0 = a3 + 4 taken before the call above
    const u32 selector = word(rt, frame.at(0x14u));  // s2, a pointer with a tag in bit 0
    if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
    const u32 member = word(rt, frame.at(0x10u));  // s5
    (void)call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        const u32 slot = owner + 0x34u;  // s4: the node list
        if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
        const u32 node = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, node, 0x08CC51D0u);
        put(rt, node + 4u, inserted);
        put(rt, node + 8u, keep);
        if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
        put(rt, node + 0x10u, selector);
        put(rt, node + 0xCu, member);
        if (word(rt, slot) != node) {
            const u32 old_node = word(rt, slot + 4u);
            if (old_node == 0u) {
                put(rt, slot, node);  // the beql's delay slot, when it is taken
            } else {
                (void)call_indirect(rt, ctx, word(rt, word(rt, old_node)), {old_node});
                put(rt, slot + 4u, 0u);
                put(rt, slot, 0u);
                put(rt, slot, node);
            }
            // The guarded static block: its vtable word 0x08CC51E8 is installed once, behind the byte 0x08D761B8.
            if (byte_u(rt, 0x08D761B8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D761B8u}) != 0u) {
                put(rt, 0x08D76498u, 0x08CC51E8u);
                (void)call(rt, ctx, 0x08B64494u, {0x08D761B8u});
            }
            put(rt, slot + 4u, 0x08D76498u);
        }
        if (keep != 0u && atomic_decrement(rt, ctx, keep + 4u) == 1u) {
            (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
            if (atomic_decrement(rt, ctx, keep + 8u) == 1u)
                (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
        }
    } else {
        // The delegate: bit 0 of the second answer picks a member-function slot, halved it is the `this` adjustment.
        const u32 argument = inserted + static_cast<u32>(static_cast<s32>(selector) >> 1);
        const u32 target = (selector & 1u) != 0u ? word(rt, word(rt, argument) + member) : member;
        (void)call_indirect(rt, ctx, target, {argument});
    }
    (void)call(rt, ctx, 0x08B34B24u, {owner});
    if (keep == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (atomic_decrement(rt, ctx, keep + 4u) == 1u) {
        (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
        if (atomic_decrement(rt, ctx, keep + 8u) == 1u)
            (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
    }
    if (atomic_decrement(rt, ctx, keep + 4u) != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
    if (atomic_decrement(rt, ctx, keep + 8u) != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
    ctx.gpr[2] = 1u;
}
} // namespace
} // namespace new_batch_main_465
} // namespace gt::game

#define MAIN465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_465::name, gt::ReturnKind::kind)
MAIN465(0x088FD508u, func_088FD508, Word);
MAIN465(0x08B02938u, func_08B02938, Word);

