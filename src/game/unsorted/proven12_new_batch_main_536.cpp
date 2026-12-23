// New batch 536 (main session). Hand-written structured C from tools.disasm; the shapes in /tmp/.../shapes_main536.txt
// feed the synthetic generator (these functions no route reaches with useful inputs). Every body says what the asm
// showed: which registers it reads, which the delay slots carry into the calls, and what v0 is on each exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_536_p12 {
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
// A direct `jal` whose caller reads the callee's v1 next (the delay slot of the following call copies it): keep it.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A direct `jal` with float arguments ($f12..) and a float result.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }

// ---- The bound-callable predicates -----------------------------------------------------------------------------------
// Shared shape: a3 points at a slot holding the callable, the callable's vtable slot 0x5C is invoked with (a0 = a temporary
// answer block, a1 = the callable), the answer is compared with the word at a0-entry +0x14, and the 0/1 goes to
// 0x08A97A6C. 0x08A5BB7C (the bad-function-call throw) is only called when the slot is null. Every exit: v0 is
// 0x08A69D68's answer.
void callable_vs_member(Runtime &rt, AllegrexContext &ctx, bool at_least) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 answer_block = frame.at(0u);
    const u32 temporary = frame.at(4u);
    const u32 callable = word(rt, ctx.gpr[7]);
    if (callable == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB044Cu});
    const u32 vtable = word(rt, callable);
    const u32 slot = word(rt, vtable + 0x5Cu);
    const u32 answer = call_indirect(rt, ctx, slot, {answer_block, callable});
    const u32 bound = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A97A6Cu, {temporary, at_least ? static_cast<u32>(answer >= bound) : static_cast<u32>(bound >= answer)});
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    ctx.gpr[2] = call(rt, ctx, 0x08A69D68u, {answer_block});
}

// 0x08A69E50: sltu (answer < bound) then xori 1 -> the answer is at least the bound.

// 0x08A69F94: sltu (bound < answer) then xori 1 -> the bound is at least the answer (so the answer is at most it).

// 0x08A6A0D8: xor of the two words, then sltu zero -> the answer differs from the bound.

// ---- The two-argument predicate builders -----------------------------------------------------------------------------
// Shared shape: a3's callable is invoked through vtable slot 0x58 with (a0 = the callable, a1 = the slot); the words at
// a0-entry +0x18 / +0x1C, that answer and the v1 the virtual call left go to a comparison helper (0x08B712B0 / 0x08B71394 /
// 0x08B6683C / 0x08B71B30), whose answer and v1 build the predicate with 0x08A8B098. 0x08A8B098 reads a0/a2/a3 only.
void predicate_from_member_call(Runtime &rt, AllegrexContext &ctx, u32 compare) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[5];
    const u32 first = word(rt, ctx.gpr[4] + 0x18u);
    const u32 second = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 callable = word(rt, ctx.gpr[7]);
    if (callable == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1BE8u});
    const u32 vtable = word(rt, callable);
    const u32 slot = word(rt, vtable + 0x58u);
    const u32 answer = call_indirect(rt, ctx, slot, {callable, slot});
    const u32 left_v1 = ctx.gpr[3];  // the delay slot of the compare call copies the virtual call's v1 into a3
    const GuestResult compared = call_result(rt, ctx, compare, {first, second, answer, left_v1});
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), second, compared.v0, compared.v1});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x08A8B858: the same up to the compare, but its answer is a signed status: slti (answer < 0) then xori 1 -> answer >= 0,
// and that byte goes to 0x08A97A6C instead of the 0x08A8B098 predicate.
void func_08A8B858(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[5];
    const u32 first = word(rt, ctx.gpr[4] + 0x18u);
    const u32 second = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 callable = word(rt, ctx.gpr[7]);
    if (callable == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1BE8u});
    const u32 vtable = word(rt, callable);
    const u32 slot = word(rt, vtable + 0x58u);
    const u32 answer = call_indirect(rt, ctx, slot, {callable, slot});
    const u32 left_v1 = ctx.gpr[3];
    const GuestResult compared = call_result(rt, ctx, 0x08B71B30u, {first, second, answer, left_v1});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), static_cast<u32>(static_cast<s32>(compared.v0) >= 0)});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// ---- One-offs --------------------------------------------------------------------------------------------------------
// 0x08AC36E0 (a0 = object, a1 = a name): when the object's handle word is not negative it is torn down (0x08AC2CDC);
// with a non-empty name the object's +0xC area is filled (0x08B0EB48, 0x180 bytes) and the open result stored: +4 = -1,
// +8 = 0, +0 = handle, byte +0xC cleared when the handle is negative. v0 = 1 when opened, 0 otherwise.

// 0x08AC7384 (a0 = object, a1/a2/a3 = three output words): the object is locked (0x08B344E0), 0x08C7AB30 reads three
// words for the handle at +0x2C into the frame, they are copied to the outputs on success (byte +0x28 set on failure),
// and the object is unlocked. v0 = 1 on success, 0 otherwise.

// 0x08B28524 (a0 = object): the +4 count must be positive; 0x08B28470 answering non-zero gives 1. Otherwise, when +0x64 is
// above 0xFFFF it is clamped and 0x8000 bytes from the buffer at +0x5C (starting 0x7FFF in) are pushed through
// 0x08B272D4 one at a time. v0 = 0x08B279BC's answer, or 1 on the early exit.

// 0x08B2D4E0: a three-step open sequence. Each step records its number in 0x08D68CFC before the call; a negative answer
// unwinds through 0x08B2D45C (which reads that word, not its own arguments). v0 = the last status read (s0).

// 0x08C0E054 (a0 = first element, a1 = one past the last, a2 = output): for every 12-byte element a block of
// (end - begin) rounded down to 32 bytes is allocated (0x08B35840) and the element moved into it (0x08C0D7F8); the output
// triple gets begin / constructed-end / begin+size. v0 = the output cursor one past the last element written.

// 0x08C3216C / 0x08C322AC (a0 = unused, a1 = tree, a2 = holder of the node): find the node (0x08C317CC / 0x08C318D0) into
// the frame, then either release the helper's temporary with 0x08C3141C / 0x08C3144C or destroy the found node's value
// through vtable slot 0xF4 and release the temporary. v0 = 0x08A5B9EC's answer.
void map_erase(Runtime &rt, AllegrexContext &ctx, u32 find, u32 release) {
    GuestFrame frame(ctx, 0x20u);
    const u32 tree = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 position = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, find, {tree, position});
    const u32 node = word(rt, holder);
    u32 result;
    if (node == 0u) {
        call(rt, ctx, release, {temporary, position, word(rt, position), word(rt, position + 4u)});
        if (holder != temporary) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, temporary)});
        result = call(rt, ctx, 0x08A5B9ECu, {temporary});
    } else {
        const u32 vtable = word(rt, node);
        const u32 destructor = word(rt, vtable + 0xF4u);
        call(rt, ctx, release, {frame.at(0u), position, word(rt, position), word(rt, position + 4u)});
        call_indirect(rt, ctx, destructor, {node, frame.at(0u)});
        result = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[2] = result;
}


// 0x0885765C (a0 = destination, a1 = allocator): 0x088547C4 builds a handle at sp+4 (null throws at 0x08A5BB7C),
// 0x08854678 turns it into a number, the handle is released, the number is scaled by 1e-4 (0x38D1B717 as a float, cvt.s.w
// then mul.s) and handed to 0x08A87EEC as $f12. v0 = 0x08A5B9EC's answer.

// 0x08878A18 / 0x08878AC0 (a0 = object, a1 = value, the second one passes a2 = 1 instead of 0): two 0x08AB85F0/0x08AB856C
// temporaries, 0x088757EC(object, number), then 0x08876188(object, value, flag, 0). The tail destroys the temporary at
// sp+4: 0x08B60804 on its sentinel (a positive answer ends it) re-reads 0x08D75298. v0 = the sentinel when the first check
// matches, else 0x08B60804's answer when positive, else 0x08B93554's.
void side_effect_sequence(Runtime &rt, AllegrexContext &ctx, u32 selector) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {temporary});
    call(rt, ctx, 0x08AB856Cu, {temporary});
    const u32 number = call(rt, ctx, 0x08AB856Cu, {temporary});
    call(rt, ctx, 0x088757ECu, {self, number});
    call(rt, ctx, 0x08876188u, {self, value, selector, 0u});
    const u32 word_at = word(rt, temporary);
    u32 result = 0x08D75298u;
    if (word_at - 0xCu != 0x08D75298u) {
        const u32 status = call(rt, ctx, 0x08B60804u, {word_at - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(status) > 0) {
            result = status;
        } else {
            result = call(rt, ctx, 0x08B93554u, {word_at - 0xCu, frame.at(0u)});
        }
    }
    ctx.gpr[2] = result;
}


// 0x088B276C / 0x088B4E94 / 0x088C3548 / 0x088C4868: empties the list whose head lives at 0x08D75F5C. Every node below
// 0x08D75F60 is handed to 0x08BB1534 (four bytes at a time), then the head is re-armed: +0xC = its own address, +0x10, +0x14,
// +0x1C, +0x20, +0x24 = 0, 0x08BB1324(head, *head, *(head+4)) and 0x08BB1304(*head, *(head+4), sp). v0 = 0x08BB1304's,
// or 0x08B35254's when the head word is still set.
void reset_global_list(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 head = 0x08D75F5Cu;
    u32 cursor = word(rt, head + 4u);
    while (cursor != word(rt, head)) {
        const u32 previous = cursor - 4u;
        call(rt, ctx, 0x08BB1534u, {word(rt, previous)});
        cursor = previous;
    }
    call(rt, ctx, 0x08BB1324u, {head, word(rt, head), word(rt, head + 4u)});
    put(rt, head + 0xCu, 0x08D75F68u);
    put(rt, head + 0x10u, 0u);
    put(rt, head + 0x1Cu, 0u);
    put(rt, head + 0x20u, 0u);
    put(rt, head + 0x24u, 0u);
    put(rt, head + 0x14u, 0u);
    ctx.gpr[2] = head + 0xCu;  // 0x088B27C8, v0 across the call
    u32 result = call(rt, ctx, 0x08BB1304u, {word(rt, head), word(rt, head + 4u), frame.at(0u)});
    const u32 node = word(rt, head);
    if (node != 0u) result = call(rt, ctx, 0x08B35254u, {node});
    ctx.gpr[2] = result;
}

void func_088B4E94(Runtime &rt, AllegrexContext &ctx) { reset_global_list(rt, ctx); }
void func_088C3548(Runtime &rt, AllegrexContext &ctx) { reset_global_list(rt, ctx); }

// 0x088DE348 (a0 = object): 0x088E4AA8(*+0x640) gates a 0x088E59A0; 0x088DA168(object) > 0 returns it. Otherwise the
// vtable slot 0x70 of the object at +0x148 is asked for a value, 0x088E49D0(*+0x640, value), 0x088DE24C(object, 1, 0) and
// 0x088E57CC(*+0x640) run, and the epilogue's sp pop feeds a tail call to 0x088D9BBC(object, 1, 0).
void func_088DE348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) != 0u)
            call(rt, ctx, 0x088E59A0u, {word(rt, self + 0x640u)});
        const s32 status = static_cast<s32>(call(rt, ctx, 0x088DA168u, {self}));
        if (status > 0) {
            ctx.gpr[2] = static_cast<u32>(status);
            return;
        }
        const u32 owner = word(rt, self + 0x148u);
        const u32 vtable = word(rt, owner);
        const u32 slot = word(rt, vtable + 0x70u);
        const u32 object = word(rt, self + 0x640u);  // read in the jalr's delay slot, before the virtual call
        const u32 value = call_indirect(rt, ctx, slot, {owner});
        call(rt, ctx, 0x088E49D0u, {object, value});
        const u32 released = word(rt, self + 0x640u);
        call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});
        call(rt, ctx, 0x088E57CCu, {released});
    }
    tail_call(ctx, 0x088D9BBCu, {self, 1u, 0u});
}

// 0x08A3FAD8 / 0x08A3FCB0 (a0 = destination): two temporaries are built (0x08A3F684/0x08A3F848 or 0x08A3F76C), each must be
// non-null (0x08A5BB7C), the words at +0x14 of the second and +0x1C of the first go to 0x08B2171C, the destination takes the
// second temporary's word, and both temporaries are released. v0 = the last release's answer.
void pair_apply(Runtime &rt, AllegrexContext &ctx, u32 first_build) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[4];
    const u32 first_slot = frame.at(0u);
    const u32 second_slot = frame.at(4u);
    call(rt, ctx, first_build, {first_slot});
    call(rt, ctx, 0x08A3F848u, {second_slot});
    const u32 first = word(rt, first_slot);
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADA84u});
    const u32 second = word(rt, second_slot);
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADA5Cu});
    call(rt, ctx, 0x08B2171Cu, {second + 0x14u, first + 0x1Cu});
    if (destination != second_slot) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, second_slot)});
    call(rt, ctx, 0x08A5B9ECu, {second_slot});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {first_slot});
}


// 0x08ACBC78 (a0 = object, a1 = an argument passed on): the object's state block (*object + 0xA8) is locked, *object
// prepared (0x08ACBC10); when bytes +0xA5 and +0xA4 are both clear, 0x08ACB788(*object, a1) runs, the vtable slot 0x1C is called and
// byte +0xA5 set. The block is unlocked. v0 = 1 when that arm ran, else 0.
void func_08ACBC78(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    u32 result = 0u;
    const u32 state = word(rt, self) + 0xA8u;
    call(rt, ctx, 0x08B34888u, {state});
    call(rt, ctx, 0x08ACBC10u, {word(rt, self)});
    const u32 object = word(rt, self);
    if (rt.memory().load8(object + 0xA5u) == 0u && rt.memory().load8(object + 0xA4u) == 0u) {
        call(rt, ctx, 0x08ACB788u, {object, arg});   // a1 = the entry a1 (s1), set in the bnez delay slot
        result = 1u;
        const u32 handle = word(rt, self);
        const u32 vtable = word(rt, handle);
        const u32 slot = word(rt, vtable + 0x1Cu);
        call_indirect(rt, ctx, slot, {handle});
        put_byte(rt, word(rt, self) + 0xA5u, 1u);
    }
    call(rt, ctx, 0x08B34B24u, {state});
    ctx.gpr[2] = result;
}

// 0x08B0E4B8 (a0 = object): locks +4, sums the float each node's vtable slot 0x14 answers (walking +8 from +0xFC), starting
// from the signed integer at +0x108 converted to float, and divides by the count at +0x104 when it is non-zero. Unlocks.
// Returns the ratio in $f0 (1.0 when there is no count).

// 0x08C2B458 (a0 = list head): destroys every node between the head and itself. Per node: 0x08C2AA40(word(+0xC),
// word(+0x10), sp), 0x08A5BC54(word(+0xC), (word(+0x14) - word(+0xC)) & ~3, 4) when that word is set, 0x08A69D68(+8),
// 0x08A5BC54(node, 0x18, 4). v0 = the last 0x08A5BC54's; an empty list leaves v0 alone.

// 0x08C323EC / 0x08C32494 / 0x08C3267C (a0 = unused, a1 = tree, a2 = holder of the new node): the key is the halfword /
// byte / signed halfword left at sp by the find helper (0x08C31AD8 / 0x08C31BE0 / 0x08C31B5C); the insert helper
// (0x08C31490 / 0x08C314D8 / 0x08C31550) gets it, then either the temporary is assigned to the holder or the found node's
// vtable slot 0xF4 is called with the temporary, which is released. v0 = 0x08A5B9EC's answer.
enum class KeyKind { UnsignedHalf, UnsignedByte, SignedHalf };
u32 shape_key(Runtime &rt, u32 at, KeyKind kind) {
    switch (kind) {
    case KeyKind::UnsignedHalf: return rt.memory().load16(at);
    case KeyKind::UnsignedByte: return rt.memory().load8(at);
    case KeyKind::SignedHalf: return static_cast<u32>(signed_half(rt, at));
    }
    return 0u;
}
void tree_insert(Runtime &rt, AllegrexContext &ctx, u32 find, u32 insert, KeyKind kind) {
    GuestFrame frame(ctx, 0x30u);
    const u32 tree = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 key_at = frame.at(0u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, find, {tree, key_at});
    const u32 node = word(rt, holder);
    u32 result;
    if (node == 0u) {
        call(rt, ctx, insert, {frame.at(8u), shape_key(rt, key_at, kind)});
        if (holder != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, frame.at(8u))});
        result = call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    } else {
        const u32 vtable = word(rt, node);
        const u32 destructor = word(rt, vtable + 0xF4u);
        call(rt, ctx, insert, {temporary, shape_key(rt, key_at, kind)});
        call_indirect(rt, ctx, destructor, {node, temporary});
        result = call(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    ctx.gpr[2] = result;
}


} // namespace
} // namespace new_batch_main_536_p12
} // namespace gt::game

#define NEW536(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_536_p12::name, gt::ReturnKind::kind)
NEW536(0x08A8B858u, func_08A8B858, Word);
NEW536(0x088B4E94u, func_088B4E94, Word);
NEW536(0x088C3548u, func_088C3548, Word);
NEW536(0x088DE348u, func_088DE348, Word);
NEW536(0x08ACBC78u, func_08ACBC78, Word);
