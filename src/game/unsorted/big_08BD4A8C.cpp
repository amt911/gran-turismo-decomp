// Big function 0x08BD4A8C: one step of a task object (a0 = object), the entry of the tasks 0x08BD.. builds. See the
// description below; drafted in batch 270 and repaired against the asm, re-checked here with a hand-built corpus.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD4A8C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v1, 0(object); lw v0, offset(v1); jalr v0` call: v0 starts as the target, which an empty virtual returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// One `ll/sc` count down of the word at `address`: true when the old value was 1 (the count reached zero). Leaves
// a0 = the old value, v1 = the address and v0 = 1, like the loop's last pass.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[4] = old;
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The same as a count up; a0 is not written (every increment loop here takes its `ll` into v0).
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old;
}
// The shared-object release the destructors repeat: the use count (+4) goes down and, when that was the last use, the
// virtual slot 8 runs; then the weak count (+8) goes down and, when that was the last one, slot 0xC runs (a0 = object).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// 0x08BD4A8C (a0 = object): one step of a task object. A scoped reference to the object's member at +0x20 / +0x24 is built
// in the frame (0x08BD3C3C), the object's virtual slot 0xC runs with (object, 0) (a `jalr $v1`, so an empty override answers
// the vtable), and the word at +4 picks the step: 0 (start: 0x08AC04B4(object, 0, object + 0x3C, 1, 0), the state becomes
// 0xFA, slot 0xC(object, &reference), then the virtual slot 8 of the word at +8), 0xFA (the worker path: the holder at +8's
// member at +0xA8 is looked at, a copy of the record member at +0xB8 goes to +0x7C, then under the lock at +0x6C of the
// object 0x089624EC(word(+0x38) + 4) answers a record whose members at +0 and +4 are copied (0x08B2CB18, 0x80 bytes) into
// the object's +8, a 0x18-byte holder {0x08CC2F90, 1, 1, the copy's answer, the record's +0, the record's +4} is allocated
// (0x08B62344), and the new reference is put at +0x84 after releasing the old one; 0x08B8E380(&holder, value, value) runs
// and stores the holder at +0x80, then the state becomes 0x107 and 0x08AC0448(object, +0x80, +0x7C, &reference) ends the
// step) and 0x107 (0x08AF771C(+0x80, 0), 0x08AF7B0C(+0x80, -1), then word(+0x38)'s +0x13C takes the word at +0x80 and its
// +0x140 takes the shared object at +0x84, releasing the old one). Every arm ends in the epilogue, which releases the
// reference's +4 with the two-count release; the arm that is not one of the three states does nothing else.
void func_08BD4A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    (void)call(rt, ctx, 0x08BD3C3Cu, {frame.at(8u), self});
    {   // the virtual slot 0xC(object, 0) is `jalr $v1`: v0 still holds the vtable, and an empty override answers it
        const u32 table = word(rt, self);
        const u32 slot = word(rt, table + 0xCu);
        ctx.gpr[2] = table;
        ctx.gpr[3] = slot;
        const GuestResult result = call_guest(rt, ctx, slot, {self, 0u}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    const u32 state = word(rt, self + 4u);

    // The tail the 0xFA arm shares: `holder` is the word at sp + 4 (the new 0x18-byte holder, or zero).
    const auto finish = [&](u32 holder) {
        if (holder != 0u) (void)count_up(rt, ctx, holder + 4u);
        const u32 previous = word(rt, self + 0x84u);
        put(rt, self + 0x80u, word(rt, frame.at(0u)));
        if (holder != previous) {
            if (holder != 0u) (void)count_up(rt, ctx, holder + 4u);
            release_shared(rt, ctx, previous);
            put(rt, self + 0x84u, holder);
        }
        release_shared(rt, ctx, holder);
        release_shared(rt, ctx, word(rt, frame.at(4u)));
        put(rt, self + 4u, 0x107u);
        (void)call(rt, ctx, 0x08AC0448u, {self, word(rt, self + 0x80u), word(rt, self + 0x7Cu), frame.at(8u)});
    };

    if (state == 0xFAu) {
        const u32 worker = word(rt, self + 8u);
        ctx.gpr[3] = word(rt, worker + 0xA8u);
        ctx.gpr[2] = worker + 0xA8u;   // the delay slot of the taken branch
        if (word(rt, worker + 0xA8u) == 0u) {
            put(rt, self + 0x7Cu, word(rt, worker + 0xA8u + 0x10u));
            const u32 found = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 4u});
            const u32 record = word(rt, found);
            u32 copied = word(rt, self + 0x7Cu);
            if (record == 0u) {
                put(rt, frame.at(0u), 0u);
                put(rt, frame.at(4u), 0u);
                finish(0u);
            } else {
                const u32 lock = record + 0x6Cu;
                (void)call(rt, ctx, 0x08B34888u, {lock});
                copied = call(rt, ctx, 0x08B2CB18u, {record + 8u, copied, 0x80u});
                (void)call(rt, ctx, 0x08B34B24u, {lock});
                u32 member = word(rt, found + 4u);
                const u32 inner = record;
                put(rt, frame.at(0u), copied);
                if (member != 0u) {   // three references to the record's member, then one handed to the holder
                    (void)count_up(rt, ctx, member + 4u);
                    (void)count_up(rt, ctx, member + 4u);
                    (void)count_up(rt, ctx, member + 4u);
                }
                const u32 holder = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, holder + 4u, 1u);
                put(rt, holder + 0u, 0x08CC2F90u);
                put(rt, holder + 8u, 1u);
                put(rt, holder + 0xCu, copied);
                put(rt, holder + 0x10u, inner);
                put(rt, holder + 0x14u, member);
                if (member != 0u) (void)count_up(rt, ctx, member + 4u);
                put(rt, frame.at(4u), holder);
                release_shared(rt, ctx, member);
                if (word(rt, frame.at(4u)) == 0u) {   // the allocation failed: the record is looked at again under its lock
                    const u32 record_lock = inner + 0x6Cu;
                    (void)call(rt, ctx, 0x08B34888u, {record_lock});
                    (void)call(rt, ctx, 0x08B2CE7Cu, {inner + 8u, copied});
                    if (call(rt, ctx, 0x08B2D1A8u, {inner + 8u}) == word(rt, inner + 0x68u))
                        (void)call(rt, ctx, 0x08B34CA0u, {record_lock});
                    (void)call(rt, ctx, 0x08B34B24u, {record_lock});
                }
                release_shared(rt, ctx, member);
                (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), copied, copied});
                release_shared(rt, ctx, member);
                finish(word(rt, frame.at(4u)));
            }
        }
    } else if (state == 0x107u) {
        const u32 worker = word(rt, self + 8u);
        ctx.gpr[3] = word(rt, worker + 0xA8u);
        ctx.gpr[2] = worker;
        if (word(rt, worker + 0xA8u) == 0u) {
            (void)call(rt, ctx, 0x08AF771Cu, {word(rt, self + 0x80u), 0u});
            (void)call(rt, ctx, 0x08AF7B0Cu, {word(rt, self + 0x80u), 0xFFFFFFFFu});
            const u32 owner = word(rt, self + 0x38u);
            const u32 previous = word(rt, owner + 0x140u);
            put(rt, owner + 0x13Cu, word(rt, self + 0x80u));
            ctx.gpr[2] = owner;   // `lw v0, 0x38(s1)` / `lw v1, 0x80(s1)` / `lw a0, 0x140(v0)` stay when the words are equal
            ctx.gpr[3] = word(rt, self + 0x80u);
            ctx.gpr[4] = previous;
            const u32 source = word(rt, self + 0x84u);
            if (source != previous) {
                if (source != 0u) (void)count_up(rt, ctx, source + 4u);
                release_shared(rt, ctx, previous);
                put(rt, owner + 0x140u, source);
            }
        }
    } else if (state == 0u) {
        (void)call(rt, ctx, 0x08AC04B4u, {self, 0u, self + 0x3Cu, 1u, 0u});
        put(rt, self + 4u, 0xFAu);
        const u32 table = word(rt, self);
        const u32 slot = word(rt, table + 0xCu);
        ctx.gpr[3] = table;   // `lw v0, 0xC(v1); jalr v0`: v0 starts as the target, v1 as the vtable
        ctx.gpr[2] = slot;
        const GuestResult result = call_guest(rt, ctx, slot, {self, frame.at(8u)}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        const u32 worker = word(rt, self + 8u);
        (void)call_virtual(rt, ctx, worker, 8u, {worker});
    } else {
        ctx.gpr[3] = state;   // neither arm: v0 still holds the 0x107 compared against, v1 the state
        ctx.gpr[2] = 0x107u;
    }
    release_shared(rt, ctx, word(rt, frame.at(0xCu)));
}

} // namespace
} // namespace big_08BD4A8C
} // namespace gt::game

GT_DECOMP(0x08BD4A8Cu, gt::game::big_08BD4A8C::func_08BD4A8C, gt::ReturnKind::Word);
