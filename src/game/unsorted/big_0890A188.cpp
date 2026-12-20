// Big function 0x0890A188 (a0 = word kept at task+0x40, a1 = source block {w0, holder, w8, holder}, a2 = text, a3 = word,
// t0 = flag byte, t1 = pointer to the user pointer, t2 = pointer to {value, holder}): builds a 0x16C-byte task object
// (vtable 0x08CC5588, entry 0x08BD8780 at +0x30), registers it with the user (a counter at user+0x2C guarded by the
// lock pair 0x08B34888 / 0x08B34B24), runs its entry once and drops every reference it took. Sibling of 0x08961EF0.
//   * task: +0x38 = pair[0], +0x3C = pair[1] (retained), +0x40 = a0, +0x44..+0x50 = source copy (holders at +0x48
//     and +0x50 retained), +0x54 = text built by 0x08B93CD8, +0x58 = a3, +0x68 / +0x6C and +0x140..+0x154, +0x15C..+0x168 = 0;
//     when the flag byte is set 0x0890AD68(task + 0x5C, task + 0x6C, text) fills +0x68.
//   * the user's counter is raised four times (each in its own lock / unlock pair); a 0x14-byte control block
//     {vtable 0x08CC55C8, 1, 1, task, user} is kept at frame +8 and the task at frame +4.
//   * three "scope exits" follow, each lock; if the counter is 0 -> unlock, destroy the owner at +0x38 through its
//     virtual 0 and run 0x08B28BE0 / 0x08B64654; else decrement, and when the counter reaches 0 take the pending
//     pair {+0x34, +0x38}, run 0x08B34C1C when the byte at +0x30 is set, unlock and call virtual 8 of the first and
//     virtual 0 of the second.
//   * between them: virtual 4 of the task when frame +8 is 0, 0x08BD6600(frame +8, task + 0x20, task), the entry
//     0x08BD8780(frame +4), and the release of the control block; the last step releases the pair's holder.
// v0 is whatever the last instruction left: 1 after a successful ll/sc, the last callee's result otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0890A188 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kFlush = 0x08B34C1Cu;
constexpr u32 kFinishA = 0x08B28BE0u;
constexpr u32 kFinishB = 0x08B64654u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// jalr through slot `slot` of the vtable of `value`; v1 = the table, v0 = the slot (what the asm loads last).
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 value, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, value);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// One more reference on a non-null holder (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    put(rt, value + 4u, word(rt, value + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference; the virtuals run as the counters reach zero.
void release(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    const u32 count = word(rt, value + 4u);
    put(rt, value + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, value, 0x08u, {value});
    const u32 weak = word(rt, value + 8u);
    put(rt, value + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, value, 0x0Cu, {value});
}

// raise the user's counter inside one lock / unlock pair
void use_user(Runtime &rt, AllegrexContext &ctx, u32 user) {
    call(rt, ctx, kLock, {user});
    ctx.gpr[2] = word(rt, user + 0x2Cu) + 1u;
    put(rt, user + 0x2Cu, ctx.gpr[2]);
    call(rt, ctx, kUnlock, {user});
}

// lock; counter == 0 -> destroy the pending owner and finish; else decrement and run what the counter freed.
void scope_exit(Runtime &rt, AllegrexContext &ctx, u32 user) {
    call(rt, ctx, kLock, {user});
    ctx.gpr[2] = word(rt, user + 0x2Cu);
    if (ctx.gpr[2] == 0u) {
        call(rt, ctx, kUnlock, {user});
        const u32 owner = word(rt, user + 0x38u);
        if (owner != 0u) {
            call_slot(rt, ctx, owner, 0u, {owner, word(rt, user + 0x34u)});
            put(rt, user + 0x38u, 0u);
            put(rt, user + 0x34u, 0u);
        }
        call(rt, ctx, kFinishA, {user});
        call(rt, ctx, kFinishB, {user});
        return;
    }
    u32 first = 0u;
    u32 second = 0u;
    ctx.gpr[2] = word(rt, user + 0x2Cu) - 1u;
    put(rt, user + 0x2Cu, ctx.gpr[2]);
    ctx.gpr[3] = word(rt, user + 0x2Cu);
    if (ctx.gpr[3] == 0u) {
        ctx.gpr[2] = word(rt, user + 0x34u);
        if (ctx.gpr[2] != 0u) {
            second = word(rt, user + 0x38u);
            first = ctx.gpr[2];
            put(rt, user + 0x34u, 0u);
            put(rt, user + 0x38u, 0u);
        }
        ctx.gpr[2] = rt.memory().load8(user + 0x30u);
        if (ctx.gpr[2] != 0u) call(rt, ctx, kFlush, {user});
    }
    call(rt, ctx, kUnlock, {user});
    if (first != 0u) call_slot(rt, ctx, first, 8u, {first});
    if (second != 0u) call_slot(rt, ctx, second, 0u, {second, first});
}

void func_0890A188(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 word40 = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    const u32 word58 = ctx.gpr[7];
    const u32 flag = ctx.gpr[8] & 0xFFu;
    const u32 user_ref = ctx.gpr[9];
    const u32 pair = ctx.gpr[10];
    const u32 block = word(rt, pair + 4u);
    const u32 held = word(rt, pair);
    retain(rt, ctx, block);
    const u32 task = call(rt, ctx, 0x08B62344u, {0x16Cu});
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD8780u);
    put(rt, task, 0x08CC5588u);
    ctx.gpr[2] = 0x08BD8780u;
    ctx.gpr[3] = 0x08CC5588u;
    put(rt, task + 0x38u, held);
    put(rt, task + 0x20u, 0u);
    put(rt, task + 0x24u, 0u);
    put(rt, task + 0x28u, 0u);
    put(rt, task + 0x2Cu, 0u);
    put(rt, task + 0x34u, 0u);
    put(rt, task + 0x3Cu, block);
    retain(rt, ctx, block);
    put(rt, task + 0x40u, word40);
    ctx.gpr[2] = word(rt, source);
    put(rt, task + 0x44u, ctx.gpr[2]);
    ctx.gpr[2] = word(rt, source + 4u);
    put(rt, task + 0x48u, ctx.gpr[2]);
    retain(rt, ctx, ctx.gpr[2]);
    ctx.gpr[2] = word(rt, source + 8u);
    put(rt, task + 0x4Cu, ctx.gpr[2]);
    ctx.gpr[2] = word(rt, source + 0xCu);
    put(rt, task + 0x50u, ctx.gpr[2]);
    retain(rt, ctx, ctx.gpr[2]);
    call(rt, ctx, 0x08B93CD8u, {task + 0x54u, text, frame.at(0u)});
    put(rt, task + 0x58u, word58);
    put(rt, task + 0x68u, 0u);
    put(rt, task + 0x6Cu, 0u);
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(rt, task + offset, 0u);
    for (u32 offset = 0x15Cu; offset <= 0x168u; offset += 4u) put(rt, task + offset, 0u);
    if (flag != 0u) {
        call(rt, ctx, 0x0890AD68u, {task + 0x5Cu, task + 0x6Cu, word(rt, task + 0x54u)});
        put(rt, task + 0x68u, ctx.gpr[2]);
    }
    const u32 user = word(rt, user_ref);

    use_user(rt, ctx, user);
    put(rt, frame.at(4u), task);
    use_user(rt, ctx, user);
    use_user(rt, ctx, user);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x14u});
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 0x08CC55C8u;
    put(rt, control + 4u, 1u);
    put(rt, control + 8u, 1u);
    put(rt, control, 0x08CC55C8u);
    put(rt, control + 0xCu, task);
    put(rt, control + 0x10u, user);
    use_user(rt, ctx, user);
    put(rt, frame.at(8u), control);

    scope_exit(rt, ctx, user);
    ctx.gpr[2] = word(rt, frame.at(8u));
    if (ctx.gpr[2] == 0u) call_slot(rt, ctx, task, 4u, {task});
    scope_exit(rt, ctx, user);
    call(rt, ctx, 0x08BD6600u, {frame.at(8u), task + 0x20u, task});
    call(rt, ctx, 0x08BD8780u, {word(rt, frame.at(4u))});
    release(rt, ctx, word(rt, frame.at(8u)));
    scope_exit(rt, ctx, user);
    release(rt, ctx, block);
}

} // namespace
} // namespace big_0890A188
} // namespace gt::game

GT_DECOMP(0x0890A188u, gt::game::big_0890A188::func_0890A188, gt::ReturnKind::Word);
