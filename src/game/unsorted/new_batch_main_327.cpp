// New batch, main session 327. One function, 0x08864B60 (3696 bytes), written by hand as structured C from
// `tools.disasm`. Draft batch: not verified by the differential gate yet.
//
// a0 is an object whose state lives at +0x44CC: a 16-byte element (two smart pointers, {+0, +4} and {+8,
// +0xC}) and, at +0x44DC, the sub-object 0x08B907C4 constructs (four smart pointers at +0, +8, +0x10,
// +0x18 and a std::vector of 16-byte elements at +0x20). a1 is a count, a2 and a3 the two words the first
// element is built from (0x08963418). 0x088659D0 calls this with the object at +0x44CC and the count.
//
// The refcount code is the engine's shared_ptr: a libstdc++ control block, use count at +4, weak count at
// +8, vtable slots 2 (dispose) and 3 (destroy); src/core/refcount.cpp documents the same shape for the
// objects that carry their own counts. Every wait reads the 64-bit value 0x089626C8 answers for the state
// object: when both halves pass their thresholds the element and the vector are built, otherwise the same
// four members at +0x44DC are cleared and the pair at +0x44CC is copied down.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_327 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose callee answers a 64-bit value in v0/v1 (0x089626C8 does).
struct Pair {
    u32 low;
    u32 high;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}

// `lw v1, 0(control); lw v0, slot(v1); jalr v0` with a0 = control: the control block's virtual at `slot`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 control, u32 slot) {
    const u32 table = word(rt, control);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, {control}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The use count at +4 goes up (the ll/sc loop of the original; v0 ends as its success flag).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// The use count at +4 goes down: the last strong reference disposes of the contents (slot 2) and drops the
// weak reference at +8, whose last one destroys the block (slot 3). A null block is left alone, and so is
// v0 (the original's `beqz` path leaves it as it was).
u32 release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return ctx.gpr[2];
    const u32 strong = word(rt, control + 4u);
    put(rt, control + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong == 1u) {
        (void)call_virtual(rt, ctx, control, 0x08u);
        const u32 weak = word(rt, control + 8u);
        put(rt, control + 8u, weak - 1u);
        ctx.gpr[2] = 1u;
        if (weak == 1u) (void)call_virtual(rt, ctx, control, 0x0Cu);
    }
    return ctx.gpr[2];
}

// `destination` is a smart pointer {pointer, control}: the new pointer word is stored first, then the new
// control block is retained, the previous one released and the word stored. The same control block keeps
// its counts untouched (the compiler's early-out).
void assign(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 pointer, u32 control) {
    const u32 previous = word(rt, destination + 4u);
    put(rt, destination, pointer);
    if (control == previous) return;
    retain(rt, ctx, control);
    release(rt, ctx, previous);
    put(rt, destination + 4u, control);
}

// One 16-byte vector element: two smart pointers, {+0, +4} and {+8, +0xC}. `construct` at the vector's
// _M_finish copies both and retains each control block (0x08865150..0x088651A8).
void construct_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    const u32 second = word(rt, source + 4u);
    put(rt, destination + 4u, second);
    retain(rt, ctx, second);
    put(rt, destination + 8u, word(rt, source + 8u));
    const u32 fourth = word(rt, source + 0xCu);
    put(rt, destination + 0xCu, fourth);
    retain(rt, ctx, fourth);
}

// 0x089626C8(state): the 64-bit value the waits compare (v0 = low, v1 = high).
Pair wait_value(Runtime &rt, AllegrexContext &ctx, u32 state) {
    return call_pair(rt, ctx, 0x089626C8u, {state});
}

// 0x08864B60(a0 = state object, a1 = count, a2 + a3 = the words the first element is built from).
void func_08864B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xE0u);
    const u32 self = ctx.gpr[4];             // s2
    const u32 count = ctx.gpr[5];            // s6
    const u32 first_word = ctx.gpr[6];       // s0
    const u32 second_word = ctx.gpr[7];      // s1
    const u32 state = self + 0x44CCu;        // s3: the element the waits and the pair read

    // 0x089624FC(&state): the pair is already built (either pointer word set) -> nothing to do, v0 = 1.
    if (call(rt, ctx, 0x089624FCu, {state}) != 0u) return;

    // 0x08864BA8: the element {a2, a3} built into the local at sp+0x74 and copied into the pair at +0x44CC.
    put(rt, frame.at(0x30u), second_word);
    put(rt, frame.at(0x2Cu), first_word);
    call(rt, ctx, 0x08963418u, {frame.at(0x74u), frame.at(0x2Cu)});
    assign(rt, ctx, state, word(rt, frame.at(0x74u)), word(rt, frame.at(0x78u)));
    assign(rt, ctx, state + 8u, word(rt, frame.at(0x7Cu)), word(rt, frame.at(0x80u)));
    call(rt, ctx, 0x08B8ED98u, {frame.at(0x74u)});   // the local's destructor

    // 0x08864D00: the two value pairs the constructors below read, and the four temporary smart pointers
    // (+0x84, +0x8C, +0x94, +0x9C) plus the element vector (+0xA4), all empty.
    put(rt, frame.at(0x38u), 0x00113000u);
    put(rt, frame.at(0x40u), 0x00142800u);
    for (const u32 offset : {0x84u, 0x88u, 0x8Cu, 0x90u, 0x94u, 0x98u, 0x9Cu, 0xA0u, 0xA4u, 0xA8u, 0xACu})
        put(rt, frame.at(offset), 0u);

    // 0x08864D54: two waits; only when both halves of the value pass their thresholds is the element path
    // taken, otherwise the state at +0x44DC is only cleared and the pair copied down (the `else` below).
    const Pair current = wait_value(rt, ctx, state);
    put(rt, frame.at(0x28u), current.high);
    put(rt, frame.at(0xB0u), current.low);
    put(rt, frame.at(0xB4u), current.high);
    put(rt, frame.at(0x24u), current.low);
    bool build = false;
    if (current.low > 0x00068FFFu) {
        const Pair later = wait_value(rt, ctx, state);
        put(rt, frame.at(0x1Cu), later.low);
        put(rt, frame.at(0xB0u), later.low);
        put(rt, frame.at(0xB4u), later.high);
        put(rt, frame.at(0x20u), later.high);
        build = later.high > 0x00112FFFu;
    }

    if (!build) {
        // 0x08864D9C: the two temporaries take copies of the pair at +0x44CC, then straight to the members.
        assign(rt, ctx, frame.at(0x84u), word(rt, state), word(rt, state + 4u));
        assign(rt, ctx, frame.at(0x8Cu), word(rt, state + 8u), word(rt, state + 0xCu));
    } else {
        // 0x08865940: the element built from {0x69000, 0x113000} fills the two temporaries.
        put(rt, frame.at(0x34u), 0x00069000u);
        call(rt, ctx, 0x08962AC0u, {frame.at(0x64u), state, frame.at(0x34u)});
        assign(rt, ctx, frame.at(0x84u), word(rt, frame.at(0x64u)), word(rt, frame.at(0x68u)));
        assign(rt, ctx, frame.at(0x8Cu), word(rt, frame.at(0x6Cu)), word(rt, frame.at(0x70u)));
        release(rt, ctx, word(rt, frame.at(0x70u)));
        release(rt, ctx, word(rt, frame.at(0x68u)));

        // 0x088650E4: room for `count` elements, then one wait per element; a wait that no longer passes
        // abandons the vector where it is (the element loop's `break`), a full run reads the closing element.
        call(rt, ctx, 0x08B904D8u, {frame.at(0xA4u), count});
        bool completed = true;
        if (static_cast<s32>(count) > 0) {
            completed = false;
            for (u32 index = 0u;;) {
                const Pair head = wait_value(rt, ctx, state);
                put(rt, frame.at(0x18u), head.high);
                put(rt, frame.at(0xB0u), head.low);
                put(rt, frame.at(0xB4u), head.high);
                put(rt, frame.at(0x14u), head.low);
                if (head.low <= 0x0002BBFFu) break;
                const Pair tail = wait_value(rt, ctx, state);
                put(rt, frame.at(0x0Cu), tail.low);
                put(rt, frame.at(0xB0u), tail.low);
                put(rt, frame.at(0xB4u), tail.high);
                put(rt, frame.at(0x10u), tail.high);
                if (tail.high <= 0x001427FFu) break;

                // 0x08865974: the element built from {0x6BC00, 0x142800}, appended to the vector: at
                // _M_finish while there is room, else 0x08B8F81C (the reallocating insert) does it.
                put(rt, frame.at(0x3Cu), 0x0006BC00u);
                call(rt, ctx, 0x08962AC0u, {frame.at(0x54u), state, frame.at(0x3Cu)});
                const u32 finish = word(rt, frame.at(0xA8u));
                if (finish != word(rt, frame.at(0xACu))) {
                    if (finish != 0u) construct_element(rt, ctx, finish, frame.at(0x54u));
                    put(rt, frame.at(0xA8u), word(rt, frame.at(0xA8u)) + 0x10u);
                } else {
                    call(rt, ctx, 0x08B8F81Cu, {frame.at(0xA4u), finish, frame.at(0x54u)});
                }
                release(rt, ctx, word(rt, frame.at(0x60u)));
                release(rt, ctx, word(rt, frame.at(0x58u)));
                if (++index == count) {
                    completed = true;
                    break;
                }
            }
        }
        if (completed) {
            // 0x088652A0: the closing element from the value's two words becomes the third and fourth
            // temporaries, and the element's own references are dropped.
            const Pair value = wait_value(rt, ctx, state);
            put(rt, frame.at(0x04u), value.low);
            put(rt, frame.at(0xB0u), value.low);
            put(rt, frame.at(0x08u), value.high);
            put(rt, frame.at(0xB4u), value.high);
            call(rt, ctx, 0x08962AC0u, {frame.at(0x44u), state, frame.at(0x04u)});
            assign(rt, ctx, frame.at(0x94u), word(rt, frame.at(0x44u)), word(rt, frame.at(0x48u)));
            assign(rt, ctx, frame.at(0x9Cu), word(rt, frame.at(0x4Cu)), word(rt, frame.at(0x50u)));
            release(rt, ctx, word(rt, frame.at(0x50u)));
            release(rt, ctx, word(rt, frame.at(0x48u)));
        }
    }

    // 0x088654D8: the four members of the sub-object at s4 = self+0x44DC take the temporaries in order, the
    // vector is copied into the member at s4+0x20, the local vector's elements are destroyed and its buffer freed.
    const u32 members = self + 0x44DCu;
    assign(rt, ctx, members, word(rt, frame.at(0x84u)), word(rt, frame.at(0x88u)));
    assign(rt, ctx, members + 8u, word(rt, frame.at(0x8Cu)), word(rt, frame.at(0x90u)));
    assign(rt, ctx, members + 0x10u, word(rt, frame.at(0x94u)), word(rt, frame.at(0x98u)));
    assign(rt, ctx, members + 0x18u, word(rt, frame.at(0x9Cu)), word(rt, frame.at(0xA0u)));
    call(rt, ctx, 0x08B90024u, {members + 0x20u, frame.at(0xA4u)});
    call(rt, ctx, 0x08B8FE44u, {word(rt, frame.at(0xA4u)), word(rt, frame.at(0xA8u)), frame.at(0u)});
    if (word(rt, frame.at(0xA4u)) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, frame.at(0xA4u))});

    // 0x08865790: the temporaries still hold their own references; release them in reverse order. Each
    // null one is skipped and leaves v0 as the previous operation did, which is what the function answers.
    release(rt, ctx, word(rt, frame.at(0xA0u)));
    release(rt, ctx, word(rt, frame.at(0x98u)));
    release(rt, ctx, word(rt, frame.at(0x90u)));
    release(rt, ctx, word(rt, frame.at(0x88u)));
}

} // namespace
} // namespace new_batch_main_327
} // namespace gt::game

#define NEW_MAIN327(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_327::name, gt::ReturnKind::kind)
NEW_MAIN327(0x08864B60u, func_08864B60, Word);
