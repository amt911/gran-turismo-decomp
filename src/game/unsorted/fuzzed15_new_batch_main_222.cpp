// Main-session batch 222: hand-written structured C from tools.disasm for functions no earlier batch drafted.
// None of them is verified yet; the input shapes live in /tmp/claude-1000/shapes_main222.txt.
// Left out on purpose: 0x08B6AF7C (the libm log kernel that hot_batch_112's 0x08B67418 calls) and 0x08B5FB4C (a
// libstdc++ stream-buffer extractor: `sb` of the delimiter, streambuf vtable slots 0x24 / 0x28) are statically linked
// SDK code, which is not a decompilation target while game code is (AGENTS.md § Target); 0x089B14F0 is game code but
// built out of libstdc++ container internals (a vector copy, then a map/tree insert with `operator new` and the tree
// rebalancing helpers 0x08BF9104 / 0x08BF99BC), so it could not be read with enough confidence in this session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_222_f15 {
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
// A callee that takes its first argument in a float register ($f12) as well.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, slot(vtable); jalr v0` with a0 = self, its result read as a float: `call_indirect` leaves v0 = the target
// at the callee's entry and v0 / v1 / f0 as the callee left them.
float virtual_float(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot) {
    return call_indirect(rt, ctx, word(rt, word(rt, self) + slot), {self}, {}).f0;
}
// The release build's `assert(holder)` (0x08A5BB7C is `jr $ra; nop`): a null holder keeps going, as the original does.
void check_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    if (holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {message});
}
constexpr u32 kEmptyHolderCheck = 0x08CA7EB4u;
constexpr u32 kObjectCheck = 0x08CA7F04u;
constexpr u32 kElementCheck = 0x08CA7E0Cu;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;

// 0x08C481C8 (a0 = first record, a1 = end pointer, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, both walking by 0xF0. A null destination skips the record it lands on — the test is made every
// iteration, so a walk that starts null copies from the second record to 0xF0. v0 = the destination after the last
// record, i.e. a2 itself when a1 == a0.
void func_08C481C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 source = ctx.gpr[4];
    u32 destination = ctx.gpr[6];
    if (end == source) {
        ctx.gpr[2] = destination;
        return;
    }
    do {
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
        }
        source += 0xF0u;
        destination += 0xF0u;
    } while (end != source);
    ctx.gpr[2] = destination;
}

// 0x088C686C (a1 = object with a vtable, a2 = keyframe block): the block's +0x10 and +0x14 add up to a fraction that
// wraps into [0, length) with the object's virtual length (vtable slot 0x14), once by subtracting and once, when it is
// below half a keyframe, by adding. The block's +0x8 feeds a temporary array (0x088C50B8 builds it, 0x088C50C4 returns
// element `index` of it, 0x40 bytes each) whose +0x14 fields are the keyframes. v0 = the index of the keyframe below the
// fraction, -1 below the first and the count at or past the last. The block's flags (+0) pick what is written into it:
// bit 0 the position at +0x28..+0x30, bit 2 the heading at +0x34..+0x3C (0x08B4A430 is atan2f, 0x08B498AC sincos),
// bit 1 the four words at +0x18..+0x24 taken from both elements' +0x38 / +0x3C.

// 0x089EEA4C = MGraphFace::changePoints (Adhoc native, registrar 0x383108): with a1 = the face's holder, a2 = argument
// count and a3 = the argument holders, it copy-assigns `count` points into the face's own list (count at +0x264, 8-byte
// points at +0x268) starting at the index the second argument answers through vtable slot 0x3C. The first argument is
// read as an array (0x08A98674) whose elements are two-number arrays; each point takes element[0] and element[1]. Fewer
// than two arguments mean index 0, and the copy never passes the face's own point count. Ends with 0x089EDEDC, which
// rebuilds the segment lengths (+0xA68 flag, +0xA6C distances). a0 (the native's result holder) is not touched.

// 0x08A54104 (a0 = container, a1 = output object, a2 = a holder): with *a2 empty, walks the container's node list
// (head at a0+0x44, sentinel a0+0x3C, next through 0x08B5F16C) and for each node builds a record with 0x08A57B54(
// sp+0xC, node[0x14]+0xC, a1+0x18, node[0x14][0x10] plus either a1+0x1C or a1[0x18][0xC]) and hands it to
// 0x08A56824(record, a2). With *a2 set, it asks that object's vtable slot 0x90 for permission and then iterates the
// object's cursor (slot 0xA8 fills one, slot 8 tests it, slot 0xC advances): each element's [0x14]+4 is turned into a
// pair by 0x08A76ABC, whose elements 0/1 go through slots 0x84 / 0x5C and then to 0x08A565C0(a1, first, second).

// 0x088B7F74 (a0 = object with a plane at +0x20, a1 / a2 = two objects whose positions are at +0x28..+0x30 and their
// offset triples at +0x64..+0x6C): a culling test of the two positions against the object's plane, then
// 0x088B723C(a0, f12 = reach) finds a shared list; 0x088B75D8(found, a1+0x28, a2+0x28, a0+0x40) fills it, whose
// entries (8 bytes, count at +0x40) are rescaled and finally reversed. v0 is the address a2+0x64 on the culling exits,
// 0 after the first null answer, 0x088B75D8's result when the list is empty, and found + 8 * (count/2 - 1) after a
// reversal.

} // namespace
} // namespace new_batch_main_222_f15
} // namespace gt::game

#define MAIN222(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_222_f15::name, gt::ReturnKind::kind)
MAIN222(0x08C481C8u, func_08C481C8, Word);
