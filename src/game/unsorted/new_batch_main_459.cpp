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
