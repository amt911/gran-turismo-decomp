// New batch main 556 (draft, unverified): hand-written structured C from tools.disasm, one function per address.
// Input shapes for the synthetic generator: shapes_main556.txt (session file; the verifying session adds them to
// config/synth_shapes.txt). Registration kinds: Word, except the tree-lookup family, whose original answers the node in
// v0 and the "inserted / found" flag in v1 (DoubleWord).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_556 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
// The asm builds x * 0x50 as (x << 4) + (x << 6); no immediate 0x50 appears in the disassembly.
u32 scaled_50(u32 value) { return (value << 4u) + (value << 6u); }

// The ll / sc counters as the single-threaded host sees them: the old value comes back / the counter is incremented in
// place (the asm's `ll`, `addiu`/`addiu -1`, `sc` retry loop, hot_batch_90).
u32 counted_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void counted_increment(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }

// The intrusive-pointer release the three 0x08BA7B0C-shaped assignments share: the strong count at +4, then the weak
// count at +8, with the virtual call at vtable slot 8 (and 0xC) each time a count reaches zero. A zero object is a no-op.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (counted_decrement(rt, object + 4u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (counted_decrement(rt, object + 8u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x08ABD44C (a0 = this): takes the lock at this+0x3C, zeroes the 0x20 bytes at sp+0x24, starts the scratch block at
// sp+8 through 0x08C3C4E0(scratch, matrix, 4), then, while the list at this+0x20 has entries (+0xC non-zero), pops one
// (0x08B344E0 lock, 0x08B79A88 accumulate, 0x08B24A60 consume) twice per pass and drains the deferred callbacks at
// sp+0/sp+4; finally 0x08C3C518(scratch) releases the block. The second 0x08B79A88 call of the body gets its arguments
// in the opposite order from the first (a0 = the product, a1 = sp), exactly as the asm builds them.
void func_08ABD44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const u32 scratch = frame.at(8u);
    const u32 matrix = frame.at(0x24u);
    for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
        put(rt, matrix + offset, 0u);
        put(rt, matrix + offset + 4u, 0u);
    }
    call_set(rt, ctx, 0x08C3C4E0u, {scratch, matrix, 4u});
    const u32 list = self + 0x20u;
    if (word(rt, list + 0xCu) != 0u) {
        const u32 lock = self + 0x3Cu;
        do {
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            call_set(rt, ctx, 0x08B344E0u, {lock});
            const u32 a = word(rt, list + 0x10u);
            const u32 b = word(rt, list + 8u);
            const u32 c = word(rt, list + 0x14u);
            call_set(rt, ctx, 0x08B79A88u, {frame.at(0u), a + b * c, c});
            call_set(rt, ctx, 0x08B24A60u, {list, 1u});
            call_set(rt, ctx, 0x08B3457Cu, {lock});
            const u32 low = word(rt, frame.at(0x18u));
            const u32 high = word(rt, frame.at(0x1Cu));
            const u32 value = word(rt, frame.at(0xCu));
            call_set(rt, ctx, 0x08B79A88u, {low + value * high, frame.at(0u), high});
            call_set(rt, ctx, 0x08B24A8Cu, {scratch, 1u});
        } while (word(rt, list + 0xCu) != 0u);
    }
    while (word(rt, frame.at(0x14u)) != 0u) {
        const u32 low = word(rt, frame.at(0x18u));
        const u32 high = word(rt, frame.at(0x1Cu));
        const u32 value = word(rt, frame.at(0x10u));
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        call_set(rt, ctx, 0x08B79A88u, {frame.at(0u), low + value * high, high});
        call_set(rt, ctx, 0x08B24A60u, {scratch, 1u});
        const u32 callback = word(rt, frame.at(0u));
        if (callback == 0u) continue;
        call_indirect(rt, ctx, callback, {word(rt, frame.at(4u))});
    }
    call_set(rt, ctx, 0x08C3C518u, {scratch});
}

// 0x08AC6FE0 (a0 = object, a1 / a2 = the two arguments of 0x08C7AB50): takes the lock 0x08B344E0(object), sets the
// byte at +0x28, opens 0x08C7AB50(a1, a2) into +0x2C, checks it through 0x08C7AB80, reads one word (0x08C7AB68) whose
// halved value goes to +0x38 with +0x30 = 2, reads another (0x08C7AB78) into +0x34 and three more (0x08C7AB70) into
// +0x3C / +0x40 / +0x44 (0x08C7AB60 cancels the three when they are ordered), clears +0x28 and releases the lock.
// v0 = 1 when everything succeeded, 0 on the first negative / non-zero failure code.

// The tree lookup the six members below repeat (they differ only in their own insert helper): walk from the root at
// this+8 comparing the key object held by *a1 against every node's key (the size header at key-0xC, the bytes through
// 0x08B36170, whose t3 the caller leaves untouched — it compares it with itself before writing it, so its value cannot
// change the answer), then a second comparison the other way round; a non-negative answer answers the node with v1 = 0, a
// negative one inserts through `link(this, 0, anchor, a1)` and answers v1 = 1. The anchor is the last node visited (or
// this+4 when the tree is empty), and it only asks 0x08B5F174 for a node when it is not the end word at this+0xC.
void tree_lookup(Runtime &rt, AllegrexContext &ctx, u32 link) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, self + 8u);
    u32 anchor = self + 4u;
    bool negative = false;
    bool insert = false;
    if (node != 0u) {
        for (;;) {
            const u32 key = word(rt, holder);
            const u32 key_size = word(rt, key - 0xCu);
            const u32 node_key = word(rt, node + 0x10u);
            const u32 node_size = word(rt, node_key - 0xCu);
            const u32 compare = call_set(rt, ctx, 0x08B36170u,
                                         {key, node_key, node_size < key_size ? node_size : key_size, ctx.gpr[11]});
            u32 delta = key_size - node_size;
            if (compare != 0u) delta = compare;
            negative = (delta >> 31u) != 0u;
            const u32 next = negative ? word(rt, node + 8u) : word(rt, node + 0xCu);
            anchor = node;
            if (next == 0u) break;
            node = next;
        }
        if (negative) {
            if (anchor == word(rt, self + 0xCu)) {
                insert = true;
            } else {
                node = call_set(rt, ctx, 0x08B5F174u, {anchor});
            }
        }
    } else if (anchor == word(rt, self + 0xCu)) {
        insert = true;
    } else {
        node = call_set(rt, ctx, 0x08B5F174u, {anchor});
    }
    u32 flag = 0u;
    if (!insert) {
        const u32 node_key = word(rt, node + 0x10u);
        const u32 key = word(rt, holder);
        const u32 node_size = word(rt, node_key - 0xCu);
        const u32 key_size = word(rt, key - 0xCu);
        const u32 compare = call_set(rt, ctx, 0x08B36170u,
                                     {node_key, key, key_size < node_size ? key_size : node_size, ctx.gpr[11]});
        u32 delta = node_size - key_size;
        if (compare != 0u) delta = compare;
        if (signed_of(delta) < 0) {
            insert = true;
        }
    }
    if (insert) {
        node = call_set(rt, ctx, link, {self, 0u, anchor, holder});
        flag = 1u;
    }
    // v1 comes back from the byte the original stores at sp+0xC and reloads as a word (`sb` then `lw`).
    put8(rt, frame.at(0xCu), flag);
    ctx.gpr[2] = node;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

void func_08B948FC(Runtime &rt, AllegrexContext &ctx) { tree_lookup(rt, ctx, 0x08B947FCu); }
void func_08BF6F58(Runtime &rt, AllegrexContext &ctx) { tree_lookup(rt, ctx, 0x08BF6E48u); }
void func_08C334A0(Runtime &rt, AllegrexContext &ctx) { tree_lookup(rt, ctx, 0x08C333A0u); }

// The record copy the three members below repeat (byte-identical bodies): a0 = first source record, a1 = one past the
// last, a2 = destination (each record is 0x1C bytes: a word, then two 16-bit vectors at +4 and +0x10 with begin / end /
// capacity words). Every vector gets 0x08B35DA0(count * 2) bytes and is filled through 0x08BDD8D8 (first) or 0x08BDD910
// (second). v0 = the destination cursor after the last record.
void copy_record_range(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 cursor = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    for (u32 source = begin; source != end; source += 0x1Cu) {
        if (cursor != 0u) {
            put(rt, cursor, word(rt, source));
            const u32 first_begin = word(rt, source + 4u);
            const s32 first_count = signed_of(word(rt, source + 8u) - first_begin) >> 1;
            put(rt, cursor + 4u, 0u);
            put(rt, cursor + 8u, 0u);
            put(rt, cursor + 0xCu, 0u);
            u32 first_size = 0u;
            u32 first_buffer = 0u;
            if (first_count != 0) {
                first_size = static_cast<u32>(first_count) << 1u;
                first_buffer = call_set(rt, ctx, 0x08B35DA0u, {first_size});
            }
            put(rt, cursor + 8u, first_buffer);
            put(rt, cursor + 4u, first_buffer);
            put(rt, cursor + 0xCu, first_buffer + first_size);
            const u32 first_end = call_set(rt, ctx, 0x08BDD8D8u, {word(rt, source + 4u), word(rt, source + 8u),
                                                                   first_buffer, frame.at(1u)});
            put(rt, cursor + 0xCu, first_end);
            put(rt, cursor + 8u, first_end);
            const u32 second_begin = word(rt, source + 0x10u);
            const s32 second_count = signed_of(word(rt, source + 0x14u) - second_begin) >> 1;
            put(rt, cursor + 0x10u, 0u);
            put(rt, cursor + 0x14u, 0u);
            put(rt, cursor + 0x18u, 0u);
            u32 second_size = 0u;
            u32 second_buffer = 0u;
            if (second_count != 0) {
                second_size = static_cast<u32>(second_count) << 1u;
                second_buffer = call_set(rt, ctx, 0x08B35DA0u, {second_size});
            }
            put(rt, cursor + 0x14u, second_buffer);
            put(rt, cursor + 0x10u, second_buffer);
            put(rt, cursor + 0x18u, second_buffer + second_size);
            const u32 second_end = call_set(rt, ctx, 0x08BDD910u, {word(rt, source + 0x10u),
                                                                    word(rt, source + 0x14u), second_buffer,
                                                                    frame.at(0u)});
            put(rt, cursor + 0x18u, second_end);
            put(rt, cursor + 0x14u, second_end);
        }
        cursor += 0x1Cu;
    }
    ctx.gpr[2] = cursor;
}


// The counted-record assignment the three members below repeat (only their range finalizer differs): a0 = container
// whose word +4 is the end pointer, a1 = destination, a2 = source, eight bytes per record — the first word copied, the
// second an intrusive pointer (increment the incoming count, release the old one), i.e. a `bnel` that stores the new
// pointer only when the old count did not reach zero. Then the family finalizer (cursor, end, sp), and +4 is reduced by
// (source - destination) with its low three bits cleared. v0 = the destination.
void assign_counted_range(Runtime &rt, AllegrexContext &ctx, u32 finalizer) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 count = static_cast<u32>(signed_of(word(rt, self + 4u) - source) >> 3);
    u32 cursor = destination;
    if (signed_of(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 from = source + i * 8u;
            const u32 target = destination + i * 8u;
            put(rt, target, word(rt, from));
            const u32 incoming = word(rt, from + 4u);
            if (incoming != word(rt, target + 4u)) {
                if (incoming != 0u) counted_increment(rt, incoming + 4u);
                release_counted(rt, ctx, word(rt, target + 4u));
                put(rt, target + 4u, incoming);
            }
        }
        cursor = destination + count * 8u;
    }
    call_set(rt, ctx, finalizer, {cursor, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~7u));
    ctx.gpr[2] = destination;
}


// 0x08BE6244 (a0 = container, a1 = destination, a2 = source): ((*this+4 - source) >> 5) * 0xAAAAAAAB records of 0x60
// bytes are copied one by one — two words, five floats, then the sub-objects at +0x20 and +0x40 (0x089641C4 each time
// they are not the same object, their word +0x10 copied after) — then 0x08BE59D4(cursor, *this+4, sp) finishes and the
// container's end pointer is reduced by (source - destination) with its low five bits cleared. v0 = the destination.

// 0x0885F938 (a0 = this, a1 = index, a2 = two 0x30-byte records, a3 = value, t0 = count (negative taken as zero), t1 /
// t2 = two flags kept as bytes): for each of the two records 0x088D698C(this+0x5AC) counts something and a positive
// answer gets 0x08897130(record); unless 0x088977D4(record) answers -1, 0x0889715C / 0x088975B4 set the flags, the entry
// selected by the signed byte at this+0x4120+index*0x50+i+4 (or the t2 flag for -1) is adjusted through 0x0885DF24, and
// 0x088F8A84(this+0x5B4, index, count) finishes in a tail call.

} // namespace
} // namespace new_batch_main_556
} // namespace gt::game

#define NEW556(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_556::name, gt::ReturnKind::kind)
NEW556(0x08ABD44Cu, func_08ABD44C, Word);
NEW556(0x08B948FCu, func_08B948FC, DoubleWord);
NEW556(0x08BF6F58u, func_08BF6F58, DoubleWord);
NEW556(0x08C334A0u, func_08C334A0, DoubleWord);
