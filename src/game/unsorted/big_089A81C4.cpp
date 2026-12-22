// Big function 0x089A81C4 (a0 = a request object, a1 = the argument handed to its watchers): its completion.
//
// 0x089A717C answers the object's target (+0x14); without one nothing happens. Under the global lock 0x08CF4994 (taken
// and dropped by each accessor) the old state (+0x18, 0x089A6EA4) and flag (+0x1C, 0x089A6F38) are read, then state 3 and
// flag 2 are stored (0x089A6EF0, 0x089A6F84). The watchers at +0x2C and +0x30 (state 0; in state 1 the one at +0x2C only
// while the flag is clear) and the one at +0x34 (all states) are called through their virtual slot +0xCC with an argument
// array of three Refs (empty, `arg`, `self`) and argc 2. Then, under the lock, the objects at +0x20 and +0x24 are told
// to finish (slot +0x1B8), the six Ref members +0x20..+0x34 are reset to the empty Ref, +0x38 = 3, the lock is dropped, and
// the target is called through its slot +0x164 with `arg`. v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089A81C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kMutex = 0x08CF4994u;
constexpr u32 kGetTarget = 0x089A717Cu;
constexpr u32 kGetState = 0x089A6EA4u;
constexpr u32 kGetFlag = 0x089A6F38u;
constexpr u32 kSetState = 0x089A6EF0u;
constexpr u32 kSetFlag = 0x089A6F84u;
constexpr u32 kRefEmpty = 0x08A76AA0u;
constexpr u32 kRefFromPtr = 0x08A76AACu;
constexpr u32 kRefCopy = 0x08A0FD28u;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;
constexpr u32 kEmptyRefGlobal = 0x08CF6ED8u;
constexpr u32 kWatcherNullMessage = 0x08CA4F34u;

// One watcher call: args = [empty, Ref(arg), Ref(self)] (three Refs at frame +0x68), the watcher's slot +0xCC with
// (watcher, args, 2, &args[1]), then the three Refs released from the last.
void notify(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 arg, u32 member) {
    const u32 args = frame.at(0x68u);
    const u32 second = frame.at(0x6Cu);
    const u32 third = frame.at(0x70u);
    const u32 temp_arg = frame.at(0x64u);
    const u32 temp_self = frame.at(0x5Cu);

    (void)call_set(rt, ctx, kRefEmpty, {args});
    for (u32 slot = second; slot != frame.at(0x74u); slot += 4u) (void)call_set(rt, ctx, kRefEmpty, {slot});
    put(rt, frame.at(0x60u), arg);
    (void)call_set(rt, ctx, kRefFromPtr, {temp_arg, frame.at(0x60u)});
    (void)call_set(rt, ctx, kAssign, {second, word(rt, temp_arg)});
    (void)call_set(rt, ctx, kRelease, {temp_arg});
    put(rt, frame.at(0x58u), self);
    (void)call_set(rt, ctx, kRefFromPtr, {temp_self, frame.at(0x58u)});
    (void)call_set(rt, ctx, kAssign, {third, word(rt, temp_self)});
    (void)call_set(rt, ctx, kRelease, {temp_self});

    const u32 watcher = word(rt, self + member);
    if (watcher == 0u) (void)call_set(rt, ctx, kNullRef, {kWatcherNullMessage});
    const u32 vptr = word(rt, watcher);
    const u32 slot_target = word(rt, vptr + 0xCCu);
    ctx.gpr[2] = vptr;  // `lw v0, 0(s0); lw v1, 0xCC(v0); jalr v1`
    ctx.gpr[3] = slot_target;
    (void)call_set(rt, ctx, slot_target, {watcher, args, 2u, second});
    for (u32 slot = third;; slot -= 4u) {
        (void)call_set(rt, ctx, kRelease, {slot});
        if (slot == second) break;
    }
    (void)call_set(rt, ctx, kRelease, {args});
}

// The Ref member at self + member is replaced by a copy of the empty Ref (made in `temp`).
void reset_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 member, u32 temp, u32 maker) {
    (void)call_set(rt, ctx, maker, {temp, kEmptyRefGlobal});
    (void)call_set(rt, ctx, kAssign, {self + member, word(rt, temp)});
    (void)call_set(rt, ctx, kRelease, {temp});
}

// Tells the object at self + member to finish through its virtual slot +0x1B8.
void finish_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 member) {
    const u32 object = word(rt, self + member);
    if (object == 0u) return;
    const u32 vptr = word(rt, object);
    const u32 slot_target = word(rt, vptr + 0x1B8u);
    ctx.gpr[3] = vptr;  // `lw v1, 0(a0); lw v0, 0x1B8(v1); jalr v0`
    ctx.gpr[2] = slot_target;
    (void)call_set(rt, ctx, slot_target, {object});
}

} // namespace

void func_089A81C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0xA0u);

    const u32 target = call_set(rt, ctx, kGetTarget, {self}).v0;
    if (target == 0u) return;  // v0 = 0
    const u32 state = call_set(rt, ctx, kGetState, {self}).v0;
    const u32 flag = call_set(rt, ctx, kGetFlag, {self}).v0;
    (void)call_set(rt, ctx, kSetState, {self, 3u});
    (void)call_set(rt, ctx, kSetFlag, {self, 2u});

    if (state == 0u) {
        if (word(rt, self + 0x2Cu) != 0u) notify(rt, ctx, frame, self, arg, 0x2Cu);
        if (word(rt, self + 0x30u) != 0u) notify(rt, ctx, frame, self, arg, 0x30u);
    } else if (state == 1u) {
        if (flag == 0u && word(rt, self + 0x2Cu) != 0u) notify(rt, ctx, frame, self, arg, 0x2Cu);
        if (word(rt, self + 0x30u) != 0u) notify(rt, ctx, frame, self, arg, 0x30u);
    }
    if (word(rt, self + 0x34u) != 0u) notify(rt, ctx, frame, self, arg, 0x34u);

    (void)call_set(rt, ctx, kLock, {kMutex});
    finish_member(rt, ctx, self, 0x20u);
    finish_member(rt, ctx, self, 0x24u);
    reset_member(rt, ctx, self, 0x20u, frame.at(0x14u), kRefCopy);
    reset_member(rt, ctx, self, 0x24u, frame.at(0x10u), kRefCopy);
    reset_member(rt, ctx, self, 0x28u, frame.at(0x0Cu), kRefFromPtr);
    reset_member(rt, ctx, self, 0x2Cu, frame.at(0x08u), kRefFromPtr);
    reset_member(rt, ctx, self, 0x30u, frame.at(0x04u), kRefFromPtr);
    reset_member(rt, ctx, self, 0x34u, frame.at(0x00u), kRefFromPtr);
    put(rt, self + 0x38u, 3u);
    (void)call_set(rt, ctx, kUnlock, {kMutex});

    const u32 vptr = word(rt, target);
    const u32 slot_target = word(rt, vptr + 0x164u);
    ctx.gpr[3] = vptr;  // `lw v1, 0(s4); lw v0, 0x164(v1); jalr v0`
    ctx.gpr[2] = slot_target;
    (void)call_set(rt, ctx, slot_target, {target, arg});
}

} // namespace big_089A81C4
} // namespace gt::game

GT_DECOMP(0x089A81C4u, gt::game::big_089A81C4::func_089A81C4, gt::ReturnKind::Word);
