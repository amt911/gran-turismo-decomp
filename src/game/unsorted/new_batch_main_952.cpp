// New batch (main session 952): re-drafts of functions earlier batches left unverified, written as structured C from
// `tools.disasm`. Draft only — the differential gate decides which of them land. Every body keeps the original's exits
// (`v0` on each path), the call order and the memory it writes; arguments go in a0-a3 / t0-t3.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_952 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

struct Result {
    u32 v0;
    u32 v1;
};

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
Result call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return {result.v0, result.v1};
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `lw v0, slot(v); jalr v0`: the callee starts with v0 = its own address.
Result call_target(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}
u32 call_target_v0(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_target(rt, ctx, target, arguments).v0;
}

u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- two virtuals combined into a temporary (0x08A8B410 and its siblings) ---

// 0x08A8B410 (a0 = object with the fields at +0x18/+0x1C, a1 = output, a3 = pointer to a source): the source object
// runs its virtual at `virtual_offset` once and (reloaded) again, `middle` combines the object's +0x18/+0x1C with the
// second call's v0/v1, `last` builds the result at sp; the result is assigned to a1 when a1 is not sp and destroyed.
void build_from_two_virtuals(Runtime &rt, AllegrexContext &ctx, u32 assert_string, u32 virtual_offset, u32 middle,
                             u32 last) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    call_target(rt, ctx, word(rt, word(rt, object) + virtual_offset), {object});
    object = word(rt, source);
    const u32 first = word(rt, self + 0x18u);
    const u32 second = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    const Result inner = call_target(rt, ctx, word(rt, word(rt, object) + virtual_offset), {object});
    const Result combined = call_full(rt, ctx, middle, {first, second, inner.v0, inner.v1});
    call_full(rt, ctx, last, {frame.at(0u), second, combined.v0, combined.v1});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- group 2 ---

// 0x08AB6E80 (a0 = output, a1, a2 = pointer to a source): the source's virtual +0xC fills sp+4, 0x08AB6A50 turns it
// into the result at sp+8, which is assigned to a0 when a0 is not sp+8; both temporaries drop their counts. v0 = the
// last destroy's, or the static head 0x08D74FD0 when the second temporary is that head.

// 0x08B0E6B0 (a0 = object): under the 0x08B34888 lock, +0xEC/+0x104/+0x108 are cleared and the list at +0xFC is
// walked (each node's object runs its virtual +8 and +0x104 counts the nodes); an empty list runs the object's own
// virtual +0x24 with the byte at +0x68 cleared instead. When that byte was set the work goes on in 0x08B0DEB0.

// 0x08B327AC (a0 = object, a1 = a kind): a repeat of the kind at 0x08D69168 answers 1 at once; otherwise 0x08B324CC
// runs, kind 0 takes 0x08B2DBF0 with the word at 0x08CE0C80, kind 1 / 2 ask 0x08B322CC / 0x08B3265C about the object
// (0 answers 0), and anything else (or a non-zero answer) runs 0x08B2DC70, raises 0x08CE0C80 to the signed maximum
// with 0xDE as 0x08B2DBF0's argument and records the kind. v0 = 1 or 0.

// The shared body of 0x08B895E0 / 0x08C0DBBC (a0 = container with an end pointer at +4, a1 = destination, a2 = source):
// copies whole 0x20-byte elements of [source, word(a0+4)) (each through `element_copy` plus its +0x10 word), finishes
// the range through `finish`, shrinks the container's size by the copied byte count with the low five bits cleared.
// v0 = a1.
void copy_elements_and_shrink(Runtime &rt, AllegrexContext &ctx, u32 element_copy, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const s32 count = static_cast<s32>(word(rt, self + 4u) - source) >> 5;
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            if (from != out) {
                call(rt, ctx, element_copy, {out, from});
                put(rt, out + 0x10u, word(rt, from + 0x10u));
            }
            from += 0x20u;
            out += 0x20u;
        }
    }
    call(rt, ctx, finish, {out, word(rt, self + 4u), frame.at(0u)});
    const u32 size = word(rt, self + 4u);
    put(rt, self + 4u, size - ((source - destination) & ~31u));
    ctx.gpr[2] = destination;
}

void func_08B895E0(Runtime &rt, AllegrexContext &ctx) { copy_elements_and_shrink(rt, ctx, 0x089641C4u, 0x08B892A0u); }

// 0x08C206DC (a0 = object, a1 = output): 0x08A98C1C fills sp from the object's +8, 0x08A6159C builds a list of that
// many entries, and the object at sp runs its virtual +0x88 once per entry; 0x08A61584 hands the list back and the
// temporary at sp is destroyed. v0 = the destroy's.

// 0x08C40088 (a0 = output, a1 = begin, a2 = end, a3 = a {table, size, kind} range): every 0x20-byte element of
// [begin, end) runs the base at table + size/2 (a word from a table of tables when size is odd) with the kind byte; the
// range header is then copied to the output. v0 = a0.

// 0x08833D44 (a0 = output, a1): a temporary at sp+4 comes from 0x08A2DA98, 0x088297A8 turns a1 into the one at sp,
// 0x088294D0 / 0x0885EDF8 reduce it, the first temporary's +0x14 through 0x08A2D1B8 is combined by 0x088D9F2C; the
// value is assigned to a0 when it is not sp+4. Both temporaries are destroyed; v0 = the last destroy's.

// 0x0885D3A0 (a0 = object): destroys the two 0x30-byte elements ending at +0x188 (0x088978B4), runs 0x088A7548 on
// +0x120, then the same for the pair ending at +0x118 (when present and not empty) and for the one ending at +0x58;
// the work goes on in 0x088A7548 with +0x50.

// 0x08898570 (a0 = object, a1, a2, a3): 0x088F8D58 makes the base whose +0x20 0x08897470 fills from a3; with an object
// at +0x40 and a non-null a3, a kind of 1 runs 0x0889854C and then 0x088970E0 / 0x088984E4 on the owner; anything else
// runs the owner's virtual +0x14 with a zeroed three-word record at sp. v0 keeps the last call's on every exit.

// 0x08938188 (a0 = object, a1 = key): a binary search over the table at word(a0+4) (8-byte elements, keys at +0x14)
// narrowed by 0x08938088 about (object, key, middle, base); the found element's key answers, else -1.
void func_08938188(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 base = call(rt, ctx, 0x08B35F60u, {key});
    const u32 table = word(rt, self + 4u);
    const u32 count = word(rt, table + 4u);
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 high = count;
    u32 low = 0xFFFFFFFFu;
    for (;;) {
        const u32 middle = sra(low + high, 1);
        const u32 answer = call(rt, ctx, 0x08938088u, {self, key, middle, base});
        if (answer == 0u) {
            if (static_cast<s32>(middle) < 0 || middle >= count) break;
            ctx.gpr[2] = word(rt, table + middle * 8u + 0x14u);
            return;
        }
        if (static_cast<s32>(answer) <= 0) {
            high = middle;
        } else {
            low = middle;
        }
        if (high == low + 1u) break;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// 0x0897F474 (a0 = output, a1, a2, a3 = pointer to a source): a temporary at sp+8 comes from 0x0897E844, the source's
// virtual +0xC fills sp+4, 0x0897F34C combines them, the head at sp+4 drops its count and the temporary is destroyed.
// v0 = the last destroy's.

// 0x089C121C / 0x089C1368 (a3 = pointer to a source): a temporary at sp+8 comes from 0x089BEE4C, the source's virtual
// +0xC fills sp+4, the site's own call (with the temporary's head at a0 + `second_offset`) turns it into the result, the
// head at sp+4 drops its count and the temporary at sp+8 is destroyed. v0 = the last destroy's.
void build_from_source(Runtime &rt, AllegrexContext &ctx, u32 second_call, u32 second_offset) {
    GuestFrame frame(ctx, 0x30u);
    const u32 source = ctx.gpr[7];
    call(rt, ctx, 0x089BEE4Cu, {frame.at(8u)});
    const u32 first = word(rt, frame.at(8u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5EB4u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5E6Cu});
    call_target(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    call(rt, ctx, second_call, {first + second_offset, frame.at(4u)});
    const u32 temporary = word(rt, frame.at(4u));
    const u32 head = temporary - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}


// 0x08A52EC4 (a0 = output, a1, a2 = a count, a3 = pointer to a source): with a positive count the source's virtual
// +0x3C gives a value (else -1), 0x08A52A18 fills sp, 0x08A52D3C builds the result at sp+4 from it, which is assigned
// to a0 when a0 is not sp+4; both temporaries are destroyed. v0 = the last destroy's.

// 0x08A5EEA4 (a0 = object with a 64-bit value at +0x18/+0x1C, a1 = output, a3 = pointer to a source): the source's
// virtual +0x50 is the shift amount, the value is shifted left into (low, high), 0x08B6EE4C picks the half and
// 0x08A5DEE8 builds the result at sp, which is assigned to a1 when a1 is not sp and destroyed. v0 = the destroy's.

// 0x08ACC504 (a0 = object): under the 0x08B34888 lock 0x08C7B1C8 gives a state. A set byte at +0x8C with a state
// outside 1..4 makes 0x08C7B170 create the object at +0x98 (recorded at +0x90, +0x8D set when it failed); any other
// state 2/3 runs 0x08C7B1B8(1) / 0x08C7B1A0 and state 0 with +0x8D set hands the value at +0x2D8 to +0x94 through
// 0x08B34CA0. The object's +0x60 is released by 0x08B34B24.

// 0x08ACE4F4 (a0 = object): stores the vtable 0x08CD6B28 at +0 and tears down the sub-object pairs ending at +0x420 and
// +0x334 (when not empty), then +0x164 and +0x40; the rest goes on in 0x08B64654.

// 0x08AEE608: waits until 0x08C7B118's bit 0x20 is set, answering 1 then (naming the assert sites at 0x08C924C4 /
// 0x08C924D4 with the flag at 0x08CDFB3C), and answers 0 when 0x08AD9E64 says so in between; 0x08C7A988 waits 0xC350.

// 0x08B0E784 (a0 = object, a1 = a flag byte): under the 0x08B34888 lock every node of the list at +0xFC has its
// object's virtual +0xC called with the flag; with an empty list and a set flag the object's own virtual +0x24 runs with
// the byte at +0x68 cleared. When that byte was set the work goes on in 0x08B0DEB0.

// 0x08B1916C (a0 = object, a1 = a begin, a2 = an end or 0): 0x08B19154 seeds a walk at sp; every node's string at +8
// is compared byte for byte with [begin, end) (or, with end == 0, checked by 0x08B35FD8), the node answers the address
// when it matches and 0x08B18CEC moves to the next node. v0 = the node or 0.

// 0x08B94DF8 (a0 = tree with the root at +8 and its end node at +0xC, a1 = pointer to a key): a binary search on the
// signed key words at +0x10; an existing key answers its node, a new one is created by 0x08B94D30 through 0x08B5F174
// when the walk lands on the end node. The byte written at sp+4 is 1 when a node was created; v1 is the word at sp+4.
void tree_find_or_insert_signed(Runtime &rt, AllegrexContext &ctx, u32 create) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, self + 8u);
    u32 found = self + 4u;
    bool goes_left = false;
    u32 answer = 0u;
    u32 written = 0u;
    if (node != 0u) {
        const u32 key_value = word(rt, key);
        for (;;) {
            goes_left = static_cast<s32>(key_value) < static_cast<s32>(word(rt, node + 0x10u));
            const u32 child = goes_left ? word(rt, node + 8u) : word(rt, node + 0xCu);
            found = node;
            if (child == 0u) break;
            node = child;
        }
        if (!goes_left) {
            if (static_cast<s32>(word(rt, node + 0x10u)) < static_cast<s32>(word(rt, key))) {
                answer = call(rt, ctx, create, {self, 0u, found, key});
                written = 1u;
            } else {
                answer = node;
            }
            put8(rt, frame.at(4u), written);
            ctx.gpr[3] = word(rt, frame.at(4u));
            ctx.gpr[2] = answer;
            return;
        }
    }
    if (found == word(rt, self + 0xCu)) {
        answer = call(rt, ctx, create, {self, 0u, found, key});
        written = 1u;
    } else {
        const u32 fetched = call(rt, ctx, 0x08B5F174u, {found});
        if (static_cast<s32>(word(rt, fetched + 0x10u)) < static_cast<s32>(word(rt, key))) {
            answer = call(rt, ctx, create, {self, 0u, found, key});
            written = 1u;
        } else {
            answer = fetched;
        }
    }
    put8(rt, frame.at(4u), written);
    ctx.gpr[3] = word(rt, frame.at(4u));
    ctx.gpr[2] = answer;
}

void func_08B94DF8(Runtime &rt, AllegrexContext &ctx) { tree_find_or_insert_signed(rt, ctx, 0x08B94D30u); }

// The shared body of 0x08BECB24 / 0x08C10B60 (a0 = object, a2 = pointer to a base, t0 = a value): 0x08AA2A30 and the
// site's own call make two temporaries, then the size/pointer pairs at +0x14/+0x18 and +0x1C/+0x20 select two calls of
// the base's element (an odd size selects a word from a table), the second with the temporary's pointer.
void two_temporary_lookup(Runtime &rt, AllegrexContext &ctx, u32 frame_bytes, u32 make) {
    const u32 self = ctx.gpr[4];
    const u32 base = word(rt, ctx.gpr[6]);
    const u32 argument = ctx.gpr[8];
    GuestFrame frame(ctx, frame_bytes);
    call(rt, ctx, 0x08AA2A30u, {argument});
    const u32 made = call(rt, ctx, make, {frame.at(0u), argument + 4u});
    const u32 size1 = word(rt, self + 0x18u);
    const u32 inner1 = word(rt, self + 0x14u);
    const u32 at1 = base + sra(size1, 1);
    const u32 target1 = (size1 & 1u) != 0u ? word(rt, word(rt, at1) + inner1) : inner1;
    const u32 first = call(rt, ctx, target1, {at1, size1});
    const u32 size2 = word(rt, self + 0x20u);
    const u32 inner2 = word(rt, self + 0x1Cu);
    const u32 at2 = first + sra(size2, 1);
    const u32 target2 = (size2 & 1u) != 0u ? word(rt, word(rt, at2) + inner2) : inner2;
    call_target(rt, ctx, target2, {at2, made, frame.at(0u)});
}


// 0x08C2BC8C (a0 = tree with the root at +8 and its end node at +0xC, a1 = pointer to a key): the unsigned twin of
// 0x08B94DF8 (its compares are `sltu`); a new node is created by 0x08C2BB8C through 0x08B5F174. The byte written at
// sp+4 is 1 when a node was created; v1 is the word at sp+4.
void func_08C2BC8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, self + 8u);
    u32 found = self + 4u;
    bool goes_left = false;
    u32 answer = 0u;
    u32 written = 0u;
    if (node != 0u) {
        const u32 key_value = word(rt, key);
        for (;;) {
            goes_left = key_value < word(rt, node + 0x10u);
            const u32 child = goes_left ? word(rt, node + 8u) : word(rt, node + 0xCu);
            found = node;
            if (child == 0u) break;
            node = child;
        }
        if (!goes_left) {
            if (word(rt, node + 0x10u) < word(rt, key)) {
                answer = call(rt, ctx, 0x08C2BB8Cu, {self, 0u, found, key});
                written = 1u;
            } else {
                answer = node;
            }
            put8(rt, frame.at(4u), written);
            ctx.gpr[3] = word(rt, frame.at(4u));
            ctx.gpr[2] = answer;
            return;
        }
    }
    if (found == word(rt, self + 0xCu)) {
        answer = call(rt, ctx, 0x08C2BB8Cu, {self, 0u, found, key});
        written = 1u;
    } else {
        const u32 fetched = call(rt, ctx, 0x08B5F174u, {found});
        if (word(rt, fetched + 0x10u) < word(rt, key)) {
            answer = call(rt, ctx, 0x08C2BB8Cu, {self, 0u, found, key});
            written = 1u;
        } else {
            answer = fetched;
        }
    }
    put8(rt, frame.at(4u), written);
    ctx.gpr[3] = word(rt, frame.at(4u));
    ctx.gpr[2] = answer;
}

} // namespace
} // namespace new_batch_main_952
} // namespace gt::game

#define NEW952(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_952::name, gt::ReturnKind::kind)
NEW952(0x08938188u, func_08938188, Word);
NEW952(0x08B895E0u, func_08B895E0, Word);
NEW952(0x08B94DF8u, func_08B94DF8, Word);
NEW952(0x08C2BC8Cu, func_08C2BC8C, Word);
