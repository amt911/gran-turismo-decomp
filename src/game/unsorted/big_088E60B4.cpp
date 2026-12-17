// Big function 0x088E60B4 (a0 = the update object: word 0 = the queue holder, word 4 = an optional second holder).
// Under the locks of both holders (0x08B344E0 / 0x08B3457C on holder + 0xC4), asks 0x088ECA80(holder) for the current
// entry (32-byte records). A zero entry only unlocks. An entry whose byte +8 is zero is dropped (0x088ECA54(holder,
// entry[1]) then 0x088ECAA4). Otherwise 0x088ECA38(holder) picks the path: without it the holder's virtual slot 0x54
// (holder, entry, sp, sp + 4) makes `second`; the update record at sp + 8 {+0 zero, +4 holder[0xC0], +8 entry[0],
// +0xC entry[1], +0x10 -1, the entry words and -1 as written below} goes to the holder's callback at +0xB4 (or to 0x088EDD5C when
// both `second` and the cursor exist). 0x088ECAA4(holder) closes the update, then both holders unlock.
// The delay slots matter for the argument registers: a1 = entry[1] reaches 0x088ECA54, a1 = holder[0x548] reaches
// 0x088EE154 and a3 = holder reaches the callback and 0x088EDD5C. v0 is the last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E60B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kCurrentEntry = 0x088ECA80u;
constexpr u32 kHasCursor = 0x088ECA38u;
constexpr u32 kDropEntry = 0x088ECA54u;
constexpr u32 kClose = 0x088ECAA4u;
constexpr u32 kRewind = 0x088EE154u;
constexpr u32 kApply = 0x088EDD5Cu;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}
// The same through a function pointer already in v0.
GuestResult call_pointer(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

void func_088E60B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call_full(rt, ctx, kLock, {word(rt, self) + 0xC4u});
    if (word(rt, self + 4u) != 0u) call_full(rt, ctx, kLock, {word(rt, self + 4u) + 0xC4u});
    const auto unlock = [&] {
        const u32 other = word(rt, self + 4u);
        if (other != 0u) call_full(rt, ctx, kUnlock, {other + 0xC4u});
        call_full(rt, ctx, kUnlock, {word(rt, self) + 0xC4u});
    };
    const u32 entry = call_full(rt, ctx, kCurrentEntry, {word(rt, self)}).v0;
    if (entry == 0u) {
        unlock();
        return;
    }
    if (rt.memory().load8(entry + 8u) == 0u) {
        call_full(rt, ctx, kDropEntry, {word(rt, self), word(rt, entry + 4u)});
        call_full(rt, ctx, kClose, {word(rt, self)});
        unlock();
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    u32 second = 0u;
    if (call_full(rt, ctx, kHasCursor, {word(rt, self)}).v0 == 0u) {
        const u32 holder = word(rt, self);
        second = call_virtual(rt, ctx, holder, 0x54u, {holder, entry, frame.at(0u), frame.at(4u)}).v0;
    }
    u32 host = word(rt, self);
    if (second != 0u) {
        const u32 marker = word(rt, host + 0x548u);
        if (marker != 0xFFFFFFFFu && marker == word(rt, host + 0x54Cu)) call_full(rt, ctx, kRewind, {host, marker});
        host = word(rt, self);
    }
    const u32 callback = word(rt, host + 0xB4u);
    if (callback != 0u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), word(rt, host + 0xC0u));
        const u32 cursor = word(rt, frame.at(4u));
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), word(rt, entry + 4u));
        put8(rt, frame.at(0x20u), 0u);
        if (cursor == 0u || second == 0u) {
            put(rt, frame.at(0x10u), word(rt, entry));
            put(rt, frame.at(0x1Cu), 0u);
            call_pointer(rt, ctx, callback, {0u, frame.at(8u), word(rt, host + 0xBCu), host});
        } else {
            put(rt, frame.at(0x10u), word(rt, frame.at(0u)));
            put(rt, frame.at(0x1Cu), cursor);
            call_full(rt, ctx, kApply, {host, second, frame.at(8u), host});
        }
        host = word(rt, self);
    }
    call_full(rt, ctx, kClose, {host});
    unlock();
}

} // namespace
} // namespace big_088E60B4
} // namespace gt::game

GT_DECOMP(0x088E60B4u, gt::game::big_088E60B4::func_088E60B4, gt::ReturnKind::Word);
