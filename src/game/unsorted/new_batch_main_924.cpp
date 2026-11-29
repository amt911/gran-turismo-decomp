// New batch main 924: functions the earlier drafts left unregistered (no comparable synthetic case yet). Structured C from
// `tools.disasm`; no names, none has evidence.
// Twenty-four are one shape: a getter fills a guard object on the frame, its word 0 is the target (a null one trips the
// assert at 0x08A5BB7C), an action runs on it and the guard's destructor (0x08A5B9EC, a0 = the frame) closes it — v0 is
// the destructor's, exactly as the epilogue leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_924 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// getter(sp); target = word(sp); assert if null; action(target + action_offset); destructor(sp). v0 = the last call's.
void guarded_action(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 assertion, u32 action, u32 action_offset) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, getter, {frame.at(0u)});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {assertion});
    call(rt, ctx, action, {target + action_offset});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The same, but the action's a0 is the member pointer at +member_offset of the target (`lw a0, member(s0)`).
void guarded_action_member(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 assertion, u32 action,
                           u32 member_offset) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, getter, {frame.at(0u)});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {assertion});
    call(rt, ctx, action, {word(rt, target + member_offset)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x0880AE0C: the guarded action 0x0880AA94 on the member pointer at +0xE8 of the object 0x0880AD24 provides.

// 0x08979A20: the guarded action 0x0897999C on the object 0x08978000 provides.

// 0x0897DB90: the guarded action 0x0897D738 on the object 0x0897DB50 provides.

// 0x0897E948: the guarded action 0x0897E2E0 on the object 0x0897E844 provides.

// 0x0897E9E0: the same object, the guarded action 0x0897E404.

// 0x08990144: the guarded action 0x0899000C on the object 0x0898E170 provides.

// 0x089A415C: the guarded action 0x089A4070 on the object 0x089A354C provides.

// 0x089A4D6C: the same object, the guarded action 0x089A4CBC.

// 0x089A53B0: the same object, the guarded action 0x089A5360.

// 0x089BF92C: the guarded action 0x089BF8EC on the object 0x089BEE4C provides.

// 0x089C11D0: the same object, the guarded action 0x089C10C8.

// 0x089C2278: the guarded action 0x089C1AE0 on the object 0x089C2238 provides.

// 0x089C22C4: the same object, the guarded action 0x08A0F16C.

// 0x089C5CB8: the guarded action 0x089C4FDC on the object 0x089C5850 provides.

// 0x08A146EC: the guarded action 0x08A14418 on the object 0x08A14610 provides.

// 0x08A14FF0: the same object, the guarded action 0x08A14D94.

// 0x08A20D48: the guarded action 0x08A20858 on the object 0x08A20CC8 provides.

// 0x08A23D78: the guarded action 0x08A23A34 on the object 0x08A23C8C provides.

// 0x08A23DC4: the same object, the guarded action 0x08A23BA0.

// 0x08A34404: the guarded action 0x08A3412C on the object 0x08A343C4 provides.

// 0x08A34450: the same object, the guarded action 0x08A3420C.

// 0x08A355FC: the guarded action 0x08A35114 on the object 0x08A354EC provides.

// 0x08A35694: the same object, the guarded action 0x08A3533C.

// 0x08A39230: the guarded action 0x08A38BD4 on the object 0x08A391F0 provides.

// 0x08A3927C: the same object, the guarded action 0x08A38B14.

// 0x088B13CC (a0 = object, a1 = a byte): builds the block {0x08CC3020, 7, byte a1} on the frame and calls the virtual
// at +0x30 of the object's vtable (word(a0)) with (that object, the object's +4 word, the block).
void func_088B13CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self);
    rt.memory().store8(frame.at(8u), static_cast<std::uint8_t>(value));
    put(rt, frame.at(4u), 7u);
    put(rt, frame.at(0u), 0x08CC3020u);
    const u32 target = word(rt, word(rt, object) + 0x30u);
    call_indirect(rt, ctx, target, {object, word(rt, self + 4u), frame.at(0u)});
}

// 0x088B160C: the same with the block {0x08CC3050, 5, word a1}.
void func_088B160C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self);
    put(rt, frame.at(8u), value);
    put(rt, frame.at(4u), 5u);
    put(rt, frame.at(0u), 0x08CC3050u);
    const u32 target = word(rt, word(rt, object) + 0x30u);
    call_indirect(rt, ctx, target, {object, word(rt, self + 4u), frame.at(0u)});
}

// 0x08A139E4 (a0 = object): locks object + 0x10, reads the byte at +0x782 (in the unlock call's delay slot, so before
// it), unlocks and returns it zero-extended.

// 0x08A35114 (a0 = object): 0x08A34E98(object, 0), 0x08A35088(object), then the word at +0x1C goes to the tail call
// 0x08A3A6FC (a null one trips the assert).

// 0x08C762D4 (a0, a1, a2, a3 = a container holder, t0 = a count, t1 = a limit): when the container's size
// (word(word(a3))[-0xC]) is at least the count, tail-calls 0x08C75FF8 with the container advanced by the count and
// min(limit, size - count) as the fifth argument; otherwise reports through 0x08B5AEDC, which does not return.

} // namespace
} // namespace new_batch_main_924
} // namespace gt::game

#define NEW924(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_924::name, gt::ReturnKind::kind)
NEW924(0x088B13CCu, func_088B13CC, Word);
NEW924(0x088B160Cu, func_088B160C, Word);
