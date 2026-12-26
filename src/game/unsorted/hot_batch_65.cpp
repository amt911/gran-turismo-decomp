// Hot batch 65: more small functions with branches or loops that the five pad routes reach (call probe as in batches 57-64, now with the
// options route). As in batches 60-64, each function's comment lists the branches the compared cases of the fast gate do not take
// (found with `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their addresses as
// names. Written from the asm; the generated code was only a reading aid (it gives the relocated constants).
//
// Families: pointer-to-member-function call thunks, "call a function on every element of a range" loops (strides 8 / 0x30 / 0x40 / 0x60),
// element copy loops that skip a null destination, the "move the three words out of a smart pointer, call the erase function, free the
// node" quartet, the destructors that release a holder through its vtable, and the "release the holder, then operator delete" tails.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3): the ones it leaves alone keep the
// caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_65 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kDelete = 0x08B64654u;  // (object): operator delete
constexpr std::uint32_t kNodeFree = 0x08B35254u; // (node): frees / releases one node

// vtable[0](holder, value): the release call every holder-owning object makes on its holder.
std::uint32_t release_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder, std::uint32_t value) {
    return call_guest(rt, ctx, word(rt, word(rt, holder)), {holder, value});
}

// (ptmf, this, argument): a pointer to member function {+4 function or vtable offset, +8 this adjustment * 2 | virtual flag}.
// Calls it with a0 = this + adjustment, a1 = argument (a2 / a3 as the caller had them); v0 = its result.
void call_member_pointer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t ptmf = ctx.gpr[4], self = ctx.gpr[5], argument = ctx.gpr[6];
    const std::uint32_t tagged = word(rt, ptmf + 8u);
    const std::uint32_t target_this = self + static_cast<std::uint32_t>(static_cast<std::int32_t>(tagged) >> 1);
    std::uint32_t function;
    if ((tagged & 1u) != 0u) {
        const std::uint32_t offset = word(rt, ptmf + 4u);
        function = word(rt, word(rt, target_this) + offset);
    } else {
        function = word(rt, ptmf + 4u);
    }
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, function, {target_this, argument});
}

// callee(p) on every 8-byte slot of [first, last); v0 = the last result (untouched for an empty range).
void call_each_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    std::uint32_t p = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (p == last) return;
    do {
        const std::uint32_t current = p;
        p += 8u;
        ctx.gpr[2] = call_guest(rt, ctx, callee, {current});
    } while (p != last);
}

// The virtual call vtable[0](element) on each `stride`-byte element of [first, last); v0 = the last call's result.
void destroy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t stride) {
    std::uint32_t element = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    if (element == last) return;
    GuestFrame frame(ctx, 0x10u);
    do {
        const std::uint32_t current = element;
        const std::uint32_t function = word(rt, word(rt, current));
        element += stride;
        ctx.gpr[2] = call_guest(rt, ctx, function, {current});
    } while (last != element);
}

// callee(p) for `count` slots of `stride` bytes from `first`, then a tail call of `then` with a0 = this.
void call_each_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first_offset, std::uint32_t stride,
                    std::uint32_t count, std::uint32_t callee, std::uint32_t then) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t p = self + first_offset;
    {
        GuestFrame frame(ctx, 0x10u);
        for (std::uint32_t i = 0; i < count; ++i) {
            ctx.gpr[2] = call_guest(rt, ctx, callee, {p});
            p += stride;
        }
    }
    tail_call(ctx, then, {self});
}

// (box, a1): takes the three words {+0, +4, +8} out of *box (clearing them), builds {+4: first, +8: second, +0xC: third} in a frame and calls
// callee(first, second, &frame); then, when the frame's word at +4 is not null, kNodeFree(that word). v0 = that word (0: no call) or the call's result.
void drain_box(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    const std::uint32_t box = ctx.gpr[4];
    const std::uint32_t first = word(rt, box), second = word(rt, box + 4u), third = word(rt, box + 8u);
    put(rt, box + 8u, 0u);
    put(rt, box, 0u);
    put(rt, box + 4u, 0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0xCu), third);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(8u), second);
    (void)call_guest(rt, ctx, callee, {first, second, frame.at(0u)});
    const std::uint32_t result = word(rt, frame.at(4u));
    ctx.gpr[2] = result;
    if (result != 0u) ctx.gpr[2] = call_guest(rt, ctx, kNodeFree, {result});
}

// The destructor of an object that owns a holder: this[0] = first vtable; when the holder this[value + 4] is set, vtable[0](holder, this[value])
// and both words cleared; this[0] = final vtable (= v0).
void release_and_reset(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t value_offset, std::uint32_t first_table,
                       std::uint32_t final_table) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, first_table);
    const std::uint32_t holder = word(rt, self + value_offset + 4u);
    if (holder != 0u) {
        {
            GuestFrame frame(ctx, 0x10u);
            (void)release_holder(rt, ctx, holder, word(rt, self + value_offset));
        }
        put(rt, self + value_offset, 0u);
        put(rt, self + value_offset + 4u, 0u);
    }
    put(rt, self, final_table);
    ctx.gpr[2] = final_table;
}

// Erases the subtree under `node` (right subtrees by recursion on the child at +0xC, then along the chain at +8), freeing each node.
void erase_tree(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_address) {
    const std::uint32_t tree = ctx.gpr[4];
    std::uint32_t node = ctx.gpr[5];
    if (node == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    do {
        (void)call_guest(rt, ctx, self_address, {tree, word(rt, node + 0xCu)});
        const std::uint32_t next = word(rt, node + 8u);
        ctx.gpr[2] = call_guest(rt, ctx, kNodeFree, {node});
        node = next;
    } while (node != 0u);
}

// clamp_step (also in batch 63): `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to the value; *p becomes 0 for a zero
// *p, else *p + (word +0 or +4 chosen by comparing *p, unsigned, with the bounds); the result is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): *p != 0 with the upper bound +12 equal to 0 (the word +4 nonzero: the lower
// bound +8 is loaded in the delay slot of the bne and the compares go on as with +12 set; the word +4 zero: *p = word +0 + *p, v0 the same, the lw / addu sitting in the
// j's delay slot) and a lower bound at or above the upper one (sltu of *p with the lower bound, then word +4 when it holds, else word +0), as for func_08C4045C of batch 63.
void clamp_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t limits = ctx.gpr[4], p = ctx.gpr[5];
    const std::uint32_t x = word(rt, p);
    std::uint32_t result = 0u;
    if (x != 0u) {
        const std::uint32_t upper = word(rt, limits + 12u);
        std::uint32_t lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(rt, limits + 8u);
        } else if (word(rt, limits + 4u) != 0u) {
            lower = word(rt, limits + 8u);
        } else {
            bounded = false;
            result = word(rt, limits) + x;
        }
        if (bounded) {
            std::uint32_t base;
            if (lower < upper) base = x < upper ? word(rt, limits) : word(rt, limits + 4u);
            else base = x < lower ? word(rt, limits + 4u) : word(rt, limits);
            result = base + x;
        }
    }
    put(rt, p, result);
    ctx.gpr[2] = result;
}

// `count` times `if (p) callee(p, value)`, p advancing by 4 from a0; v0 is the last callee's result (untouched when none ran).
void fill_count(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    const std::uint32_t count = ctx.gpr[5], value = ctx.gpr[6];
    std::uint32_t p = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) return;
    std::uint32_t done = 0u;
    do {
        ++done;
        if (p != 0u) ctx.gpr[2] = call_guest(rt, ctx, callee, {p, value});
        p += 4u;
    } while (count != done);
}

} // namespace

// func_08C15F9C(first, last, dest) -> dest after the copy: each 16-byte element (four words, all read before any is written) of [first, last)
// goes to dest (a null dest only advancing). An empty range returns dest.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (v0 = a2 from the delay slot of the first beq), a null dest (the copy is skipped, dest still advances in the delay slot of the loop branch).
void func_08C15F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t source = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    ctx.gpr[2] = destination;
    if (source == last) return;
    do {
        const std::uint32_t current = source;
        source += 16u;
        if (destination != 0u) {
            const std::uint32_t w3 = word(rt, current + 12u), w0 = word(rt, current), w1 = word(rt, current + 4u), w2 = word(rt, current + 8u);
            put(rt, destination, w0);
            put(rt, destination + 4u, w1);
            put(rt, destination + 8u, w2);
            put(rt, destination + 12u, w3);
        }
        destination += 16u;
    } while (source != last);
    ctx.gpr[2] = destination;
}

// func_08C4B568(first, last, dest) -> dest after the copy: each 0x18-byte element of [first, last) goes to dest (read all six words first), a null dest only advancing.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (v0 = dest from the delay slot of jr), a null dest (the copy is skipped, dest still advances in the delay slot of the loop branch).
void func_08C4B568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t source = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    if (source != last) {
        do {
            const std::uint32_t current = source;
            source += 0x18u;
            if (destination != 0u) {
                std::uint32_t w[6];
                w[5] = word(rt, current + 0x14u);
                for (unsigned i = 0; i < 5u; ++i) w[i] = word(rt, current + 4u * i);
                for (unsigned i = 0; i < 6u; ++i) put(rt, destination + 4u * i, w[i]);
            }
            destination += 0x18u;
        } while (source != last);
    }
    ctx.gpr[2] = destination;
}

// func_08C4B35C(dest, count, source): `count` times (a non-null dest) copies the 0x70 bytes at source to dest in 16-byte blocks (four words read, then four
// written), dest advancing by 0x70. v0 = the first word of the last block read (untouched when nothing was copied).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (returns at once), a null dest (the beqzl takes its delay slot: the counter advances, the copy is skipped; the routes always pass a set dest).
void func_08C4B35C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t count = ctx.gpr[5], source = ctx.gpr[6];
    std::uint32_t p = ctx.gpr[4];
    if (count == 0u) return;
    for (std::uint32_t done = 1; ; ++done) {
        if (p != 0u) {
            for (std::uint32_t block = 0; block < 0x70u; block += 16u) {
                const std::uint32_t w0 = word(rt, source + block), w1 = word(rt, source + block + 4u), w2 = word(rt, source + block + 8u),
                                    w3 = word(rt, source + block + 12u);
                ctx.gpr[2] = w0;
                put(rt, p + block, w0);
                put(rt, p + block + 4u, w1);
                put(rt, p + block + 8u, w2);
                put(rt, p + block + 12u, w3);
            }
        }
        p += 0x70u;
        if (done == count) break;
    }
}

// func_08C4B740 / func_08C4B7A0 / func_08C4B800 / func_08C4B860(box): see drain_box, callees func_08C498B4 / func_08C498C4 / func_08C498D4 / func_08C499B0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the frame's word +4 left null by the callee (v0 = 0, no free).
void func_08C4B740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { drain_box(rt, ctx, 0x08C498B4u); }
void func_08C4B7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { drain_box(rt, ctx, 0x08C498C4u); }
void func_08C4B800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { drain_box(rt, ctx, 0x08C498D4u); }
void func_08C4B860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { drain_box(rt, ctx, 0x08C499B0u); }

// func_088824F8(this, vec): the object o = this[3]. A non-null vec sets bit 4 of o[0x16E0 / 4] and copies its four floats to o + 0xDA8 / 0xE60 / 0xF18 / 0xFD0
// (o re-read before every store, as the original does); a null vec clears that bit. v0 = o (last re-read) or the new flag word.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null vec (the flag cleared by ins in the branch's target; v0 = the new flag word).
void func_088824F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], vec = ctx.gpr[5];
    if (vec == 0u) {
        const std::uint32_t object = word(rt, self + 12u);
        const std::uint32_t flags = word(rt, object + 0x16E0u) & ~0x10u;
        ctx.gpr[2] = flags;
        ctx.gpr[3] = object;
        put(rt, object + 0x16E0u, flags);
        return;
    }
    std::uint32_t object = word(rt, self + 12u);
    put(rt, object + 0x16E0u, word(rt, object + 0x16E0u) | 0x10u);
    std::uint32_t value = word(rt, vec);
    object = word(rt, self + 12u);
    put(rt, object + 0xDA8u, value);
    object = word(rt, self + 12u);
    value = word(rt, vec + 4u);
    put(rt, object + 0xE60u, value);
    value = word(rt, vec + 8u);
    object = word(rt, self + 12u);
    put(rt, object + 0xF18u, value);
    object = word(rt, self + 12u);
    value = word(rt, vec + 12u);
    put(rt, object + 0xFD0u, value);
    ctx.gpr[2] = object;
}

// func_08C40FA4 / func_08C4100C / func_08C41074 / func_08C411D4 / func_08C413DC / func_08C41444 / func_08C4199C(limits, p): seven instances of the
// clamp step (the same instruction sequence as func_08C4045C of batch 63, compared op by op with the branch targets masked): see clamp_step.
void func_08C40FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C413DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
} // namespace hot_batch_65
} // namespace gt::game

#define HOT65(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_65::name, gt::ReturnKind::kind)
HOT65(0x08C4B35Cu, func_08C4B35C, Word);
// Written but not registered: no route reaches it (compared 0 in all five routes of the fast gate).
// Written but not registered: they write memory and no compared case of the five routes changed any (the box / vector / elements the routes
// pass leave the stores no visible effect: empty ranges, zero boxes, or values equal to what was there), so the gate cannot see their stores;
// func_08BDADAC is reached by no route (compared 0).
// HOT65(0x08C15F9Cu, func_08C15F9C, Word);
// HOT65(0x08C4B568u, func_08C4B568, Word);
// HOT65(0x08C4B740u, func_08C4B740, Word);
// HOT65(0x08C4B7A0u, func_08C4B7A0, Word);
// HOT65(0x08C4B800u, func_08C4B800, Word);
// HOT65(0x08C4B860u, func_08C4B860, Word);
// HOT65(0x088824F8u, func_088824F8, Word);
// func_08C40FA4 and func_08C413DC (clamp instances) only ever saw a zero *p, so their store of 0 over 0 changed nothing:
// HOT65(0x08C40FA4u, func_08C40FA4, Word);
// HOT65(0x08C413DCu, func_08C413DC, Word);
