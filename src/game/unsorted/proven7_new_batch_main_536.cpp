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
namespace new_batch_main_536_p7 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }

// ---- The bound-callable predicates -----------------------------------------------------------------------------------

// 0x08A69E50: sltu (answer < bound) then xori 1 -> the answer is at least the bound.

// 0x08A69F94: sltu (bound < answer) then xori 1 -> the bound is at least the answer (so the answer is at most it).

// 0x08A6A0D8: xor of the two words, then sltu zero -> the answer differs from the bound.

// ---- The two-argument predicate builders -----------------------------------------------------------------------------

// 0x08A8B858: the same up to the compare, but its answer is a signed status: slti (answer < 0) then xori 1 -> answer >= 0,
// and that byte goes to 0x08A97A6C instead of the 0x08A8B098 predicate.

// ---- One-offs --------------------------------------------------------------------------------------------------------
// 0x08AC36E0 (a0 = object, a1 = a name): when the object's handle word is not negative it is torn down (0x08AC2CDC);
// with a non-empty name the object's +0xC area is filled (0x08B0EB48, 0x180 bytes) and the open result stored: +4 = -1,
// +8 = 0, +0 = handle, byte +0xC cleared when the handle is negative. v0 = 1 when opened, 0 otherwise.
void func_08AC36E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    if (static_cast<s32>(word(rt, self)) >= 0) call(rt, ctx, 0x08AC2CDCu, {self, name});
    u32 opened = 0u;
    if (name != 0u && signed_byte(rt, name) != 0 &&
        call(rt, ctx, 0x08B0EB48u, {name, self + 0xCu, 0x180u}) != 0u) {
        const u32 handle = call(rt, ctx, 0x08C7A850u, {self + 0xCu});
        put(rt, self + 4u, 0xFFFFFFFFu);
        put(rt, self, handle);
        put(rt, self + 8u, 0u);
        if (static_cast<s32>(handle) >= 0) {
            opened = 1u;
        } else {
            put_byte(rt, self + 0xCu, 0u);
        }
    }
    ctx.gpr[2] = opened;
}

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

void func_08C322AC(Runtime &rt, AllegrexContext &ctx) { map_erase(rt, ctx, 0x08C318D0u, 0x08C3144Cu); }

// 0x0885765C (a0 = destination, a1 = allocator): 0x088547C4 builds a handle at sp+4 (null throws at 0x08A5BB7C),
// 0x08854678 turns it into a number, the handle is released, the number is scaled by 1e-4 (0x38D1B717 as a float, cvt.s.w
// then mul.s) and handed to 0x08A87EEC as $f12. v0 = 0x08A5B9EC's answer.



// 0x088DE348 (a0 = object): 0x088E4AA8(*+0x640) gates a 0x088E59A0; 0x088DA168(object) > 0 returns it. Otherwise the
// vtable slot 0x70 of the object at +0x148 is asked for a value, 0x088E49D0(*+0x640, value), 0x088DE24C(object, 1, 0) and
// 0x088E57CC(*+0x640) run, and the epilogue's sp pop feeds a tail call to 0x088D9BBC(object, 1, 0).


// 0x08ACBC78 (a0 = object, a1 = unused scalar): the object's state block (*object + 0xA8) is locked, *object prepared
// (0x08ACBC10); when bytes +0xA5 and +0xA4 are both clear, 0x08ACB788(*object) runs, the vtable slot 0x1C is called and
// byte +0xA5 set. The block is unlocked. v0 = 1 when that arm ran, else 0.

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


} // namespace
} // namespace new_batch_main_536_p7
} // namespace gt::game

#define NEW536(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_536_p7::name, gt::ReturnKind::kind)
NEW536(0x08AC36E0u, func_08AC36E0, Word);
NEW536(0x08C322ACu, func_08C322AC, Word);
