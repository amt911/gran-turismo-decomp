// Hot batch 63: more functions with branches or loops that the four pad routes reach (call probe as in batches 57-62). As in
// batches 60-62, each function's comment lists the branches the compared cases of the fast gate do not take (found with
// `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their
// addresses as names. Written from the asm; the generated code was only a reading aid.
//
// Families in this batch (same body, other constants): the range-copy / fill loops over func_08A6972C and func_08A76ABC, the
// "call the virtual destructor of every element" loops (strides 40 / 48), the clamp pair func_08C4045C / func_08C3FEB8 and the
// singleton accessors of an empty ordered container (a function-local static with a guard byte, table below).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <unordered_map>

namespace gt::game {
namespace hot_batch_63 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kConstructHolder = 0x08A6972Cu; // (dest, source): constructs *dest from the element source
constexpr std::uint32_t kAssignHolder = 0x08A76ABCu;    // (dest, source): the same for the holder type of func_08B856F4
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu;   // gt::core::holder_destroy
constexpr std::uint32_t kNil = 0x08A76AA0u;             // (holder *out): out = the global nil (src/game/adhoc/array.cpp)
constexpr std::uint32_t kGuardAcquire = 0x08B6441Cu;    // (guard) -> whether this caller must construct (C++ static locals)
constexpr std::uint32_t kGuardRelease = 0x08B64494u;    // (guard)
constexpr std::uint32_t kAtExit = 0x08B77B1Cu;          // (function): registers a destructor for exit
constexpr std::uint32_t kFileState = 0x08D74100u;       // the state block of the sce calls func_08B83C2C & co. pass in a0
constexpr std::uint32_t kFileStateReady = 0x08D740F8u;  // nonzero once that block is set up

// copy_range: for each word-sized slot of [first, last): `if (dest) callee(dest, element)`, the element and the destination advancing by 4;
// returns the destination after the last slot.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (returns the destination), a null destination (the call is skipped but the
// destination still advances: the delay slot of the loop's branch), and a range of more than one slot (the loop-back).
std::uint32_t copy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    std::uint32_t source = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (source != last) {
        do {
            if (destination != 0u) (void)call_guest(rt, ctx, callee, {destination, source});
            source += 4u;
            destination += 4u;
        } while (last != source);
    }
    return destination;
}

// fill_count: `count` times `if (p) callee(p, value)`, p advancing by 4 from `dest`; v0 is the last callee's result (untouched when none ran).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null p (the call is skipped, p still advances in the delay
// slot of the loop branch).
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

// destroy_range: the virtual call vtable[0](element) on each `stride`-byte element of [first, last); v0 is the last call's result.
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

// walk_nodes_virtual (all its branches are taken by the routes): for each node from *a0 to *a1 (a node's word 0 is the next node, word 4 the object), vtable[offset](object, x); v0 = x.
void walk_nodes_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t x = ctx.gpr[6];
    std::uint32_t node = word(rt, ctx.gpr[4]);
    const std::uint32_t end = word(rt, ctx.gpr[5]);
    {
        GuestFrame frame(ctx, 0x10u);
        if (node != end) {
            do {
                const std::uint32_t object = word(rt, node + 4u);
                (void)call_guest(rt, ctx, word(rt, word(rt, object) + offset), {object, x});
                node = word(rt, node);
            } while (node != end);
        }
    }
    ctx.gpr[2] = x;
}

// clamp_step: the two-bound step shared by func_08C4045C and func_08C3FEB8. `limits` holds the bounds (+8 lower, +12 upper) and the
// words +0 / +4 added to the value; the result replaces *p, and is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word +4 nonzero while +12 is 0 (loads the lower bound +8 in
// the delay slot of the bne, as when +12 is set), and a lower bound at or above the upper one (r2 = value < lower in the branch's delay slot, then
// word +4 when it holds, else word +0).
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

// The static of an accessor: an empty ordered container (words +4 / +8 cleared, +12 / +16 pointing at its header +4, +20 = 0) built the first
// time, under the guard byte, with its destructor registered for exit. Returns the container's address.
struct EmptyContainerStatic {
    std::uint32_t guard;
    std::uint32_t object;
    std::uint32_t destructor;
};

const std::unordered_map<std::uint32_t, EmptyContainerStatic> &container_table() {
    static const std::unordered_map<std::uint32_t, EmptyContainerStatic> table = {
        {0x08BF0630u, {0x08D76B08u, 0x08D76B14u, 0x0898AA7Cu}}, {0x08C0919Cu, {0x08D76E70u, 0x08D76E7Cu, 0x089E2ED4u}},
        {0x08C12FF8u, {0x08D77068u, 0x08D77074u, 0x08A08EE8u}}, {0x08C0FAF0u, {0x08D76FF8u, 0x08D77004u, 0x08A027B8u}},
        {0x08C14764u, {0x08D77090u, 0x08D7709Cu, 0x08A0E040u}}, {0x08BF4BE8u, {0x08D76C50u, 0x08D76C78u, 0x089A1564u}},
        {0x08BEF7E8u, {0x08D76AE0u, 0x08D76AECu, 0x089842C4u}}, {0x08BF4B68u, {0x08D76C48u, 0x08D76C60u, 0x089A1574u}},
        {0x08C0EEA8u, {0x08D76FA8u, 0x08D76FB4u, 0x089FEC08u}}, {0x08C0B478u, {0x08D76EE8u, 0x08D76EF4u, 0x089F4630u}},
    };
    return table;
}

} // namespace

// func_08B590D0(): func_08C7AC48(0); then the object in the graphics state's word +52 (when set) is passed to func_08C7AC20(object, 0), and the word is
// cleared. v0 = that call's result, or 0.
void func_08B590D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08C7AC48u, {0u});
    const std::uint32_t object = word(rt, kGuState + 52u);
    ctx.gpr[2] = object;
    if (object != 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08C7AC20u, {object, 0u});
    put(rt, kGuState + 52u, 0u);
}

// func_08B58E28(a, b, c, d): the graphics state remembers (+128 = a, +132 = b, halves +148 = c, +150 = d, +152 = (c + 63) & ~63); then
// func_08C7AC08(a, (c + 63) & ~63, b, changed) (tail call), changed being 0 only when the old +132 was b and the old half +152 the new aligned value.
void func_08B58E28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5], c = ctx.gpr[6], d = ctx.gpr[7];
    const std::uint32_t aligned = (c + 63u) & ~63u;
    const bool same = word(rt, kGuState + 132u) == b && rt.memory().load16(kGuState + 152u) == aligned;
    rt.memory().store16(kGuState + 148u, static_cast<std::uint16_t>(c));
    rt.memory().store16(kGuState + 150u, static_cast<std::uint16_t>(d));
    rt.memory().store16(kGuState + 152u, static_cast<std::uint16_t>(aligned));
    put(rt, kGuState + 128u, a);
    put(rt, kGuState + 132u, b);
    tail_call(ctx, 0x08C7AC08u, {a, aligned, b, same ? 0u : 1u});
}

// func_08B83C84(a, b, c): 0x80420100 while the file block's ready word (0x08D740F8) is 0; 0x80420005 for a == 0 or a not 64-byte aligned;
// else func_08C7B058(block, a, b, c).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the ready word 0 and a null a (both return
// the constants).
void func_08B83C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5], c = ctx.gpr[6];
    if (word(rt, kFileStateReady) == 0u) {
        ctx.gpr[2] = 0x80420100u;
        return;
    }
    ctx.gpr[2] = 0x80420005u;
    if (a == 0u || (a & 63u) != 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08C7B058u, {kFileState, a, b, c});
}

void func_08C4130C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C415A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C4160C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }
void func_08C41674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { clamp_step(rt, ctx); }

// get_empty_container(): the accessor of a function-local static container. While its guard byte is 0 and func_08B6441C(guard) lets this caller build it,
// the container is made empty (+16 = +12 = its header at +4; +4, +8, +20 cleared), func_08B64494(guard) releases the guard and func_08B77B1C(destructor)
// registers the destructor for exit. v0 = the container's address. The three constants of each instance are in container_table().
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_08B6441C answering 0 (another caller is
// building it: only the address is returned).
void get_empty_container(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const EmptyContainerStatic &s = container_table().at(ctx.pc);
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(s.guard)) == 0 && call_guest(rt, ctx, kGuardAcquire, {s.guard}) != 0u) {
            put(rt, s.object + 16u, s.object + 4u);
            put(rt, s.object + 20u, 0u);
            put(rt, s.object + 4u, 0u);
            put(rt, s.object + 8u, 0u);
            put(rt, s.object + 12u, s.object + 4u);
            (void)call_guest(rt, ctx, kGuardRelease, {s.guard});
            (void)call_guest(rt, ctx, kAtExit, {s.destructor});
        }
    }
    ctx.gpr[2] = s.object;
}

} // namespace hot_batch_63
} // namespace gt::game

#define HOT63(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_63::name, gt::ReturnKind::kind)
// Written but not registered: func_088A964C is compared 0 (no route calls it: calls 0); func_08B590D0, func_08B58E28, func_08B83C84, func_08B83C2C and
// func_08B8421C are all "not comparable" (every case reaches a Sony import stub, func_08C7AC48 / 08C7AC08 / 08C7B058 / 08C7B0A0 / 08C7B0C0, that the
// harness can neither replay nor record).
// HOT63(0x08B590D0u, func_08B590D0, Word);
// HOT63(0x08B58E28u, func_08B58E28, Word);
// HOT63(0x08B83C84u, func_08B83C84, Word);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT63(0x08C4130Cu, func_08C4130C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C41374u, func_08C41374, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C415A4u, func_08C415A4, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C4160Cu, func_08C4160C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C41674u, func_08C41674, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
#define HOT63_CONTAINER(address) HOT63(address, get_empty_container, Word)
HOT63_CONTAINER(0x08BF0630u);
HOT63_CONTAINER(0x08C0919Cu);
HOT63_CONTAINER(0x08C12FF8u);
HOT63_CONTAINER(0x08C0FAF0u);
HOT63_CONTAINER(0x08C14764u);
HOT63_CONTAINER(0x08BF4BE8u);
HOT63_CONTAINER(0x08BEF7E8u);
HOT63_CONTAINER(0x08BF4B68u);
HOT63_CONTAINER(0x08C0EEA8u);
HOT63_CONTAINER(0x08C0B478u);
#undef HOT63_CONTAINER
#undef HOT63
