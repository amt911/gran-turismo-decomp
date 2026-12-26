// New batch main-123 (main session draft, unverified): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C. Draft: the differential gate has not run on any of them yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_123 {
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
// A guest call that leaves v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v0 = the vtable (object[0]), the callee = vtable[offset].
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call_keep(rt, ctx, function, arguments);
}
u32 load8(Runtime &rt, u32 a) { return rt.memory().load8(a); }
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x088F9658 (a0 = owner, a1 = request, a2 = source): refreshes the byte at state+0x14 through the helper's virtual +8, asks
// `source` (virtual +0x28) for an item, resizes the entry list of the owner's state to the item's size (virtual +8) and fills it from the
// item (virtual +0xC), then 0x08B1C324(list, index). v0 = the last call's result, or the item when the request has no list.
void func_088F9658(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 owner = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 state = word(rt, owner + 8u);
    if (load8(rt, state + 0x14u) == 0u) {
        const u32 helper = word(rt, state + 0x10u);
        if (helper != 0u) {
            const GuestResult flag = call_virtual(rt, ctx, helper, 8u, {helper, state + 4u});
            rt.memory().store8(state + 0x14u, static_cast<std::uint8_t>(flag.v0));
        }
    }
    const u32 object = word(rt, owner + 8u); // s1: loaded in the delay slot of the next virtual call
    const GuestResult made = call_virtual(rt, ctx, source, 0x28u, {source});
    const u32 item = made.v0;
    if (item == 0u) return;
    const u32 list = object + 0x40u;
    const u32 request_list = word(rt, request + 0x10u);
    const u32 old_index = word(rt, list + 4u);
    if (request_list == 0u) return;
    call(rt, ctx, 0x08B1BEECu, {list, request_list});
    const u32 index = word(rt, list + 4u);
    const u32 old_entry = object + old_index * 12u + 0x10u;
    const u32 old_vector = old_entry + 0xCu; // s7
    const u32 old_begin = word(rt, old_vector);
    const u32 old_end = word(rt, old_vector + 4u);
    const s32 old_count = static_cast<s32>(old_end - old_begin) >> 5;
    const u32 vector = object + index * 12u + 0x10u + 0xCu; // s1
    const u32 wanted = call_virtual(rt, ctx, item, 8u, {item, old_begin}).v0;
    for (u32 offset = 0x10u; offset < 0x30u; offset += 4u) put(rt, frame.at(offset), 0u);
    const u32 first = word(rt, vector);
    const u32 last = word(rt, vector + 4u);
    const u32 have = static_cast<u32>(static_cast<s32>(last - first) >> 5);
    if (wanted < have) {
        call(rt, ctx, 0x08BBA6ACu, {vector, first + (wanted << 5), last});
    } else {
        call(rt, ctx, 0x08BBB178u, {vector, last, wanted - have, frame.at(0x10u)});
    }
    u32 cursor = word(rt, vector);
    if (static_cast<s32>(wanted) > 0) {
        u32 i = 0;
        do {
            const GuestResult got = call_virtual(rt, ctx, item, 0xCu, {item, i, frame.at(0u)});
            const bool in_range = static_cast<s32>(i) < old_count;
            if (got.v0 != 0u || !in_range) {
                call(rt, ctx, 0x088FFFF8u, {cursor, frame.at(0u)});
            } else {
                const u32 from = word(rt, old_vector) + (i << 5);
                u32 words[8];
                for (u32 k = 0; k < 8u; ++k) words[k] = word(rt, from + 4u * k);
                for (u32 k = 0; k < 8u; ++k) put(rt, cursor + 4u * k, words[k]);
            }
            ++i;
            cursor += 0x20u;
        } while (i != wanted);
    }
    call(rt, ctx, 0x08B1C324u, {list, index});
}

// 0x088800F4 (a0 = object, a1, a2 = a name id): two guard calls (non-zero ends with that v0), then by the four-character code of a2 pulls
// a value from the stream built at sp+0x14 into the object's table at +0x74 (+4).

// 0x08860890 (a0 = object): for each of the four slots of the table at +0x4120 (0x50 bytes each), reconciles the slot's selection with the
// entity list at +0x3F50; v0 = 4 after the loop, or the word +0x3F50 (0) when there is no list.

// 0x08936A00 (a0 = object, a1 = text): finds the text among the nine strings of 0x08CDDE0C (index 0 when none), and when that differs
// from the word at +8 stores it and rebuilds the 0x2C slot descriptions: for every slot the checker 0x08936498 accepts, composes a
// message from the object's name tables and hands it to the slot's handler. v0 = the last handler's result (or the index when unchanged).

// Copies the 0xED bytes of the 13-byte-tailed block the compiler moves with a mix of word and halfword loops.
void copy_block(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0; i < 0xEDu; ++i) rt.memory().store8(to + i, static_cast<std::uint8_t>(rt.memory().load8(from + i)));
}

// One shared-pointer release (single-threaded ll/sc): the strong count at +4 drops; when it was 1 the object's virtual +8 disposes it and
// the weak count at +8 drops, when that was 1 too the virtual +0xC destroys it. v0 follows the asm: 1 after each successful sc, then the virtual's result.
void release_member(Runtime &rt, AllegrexContext &ctx, u32 member) {
    if (member == 0u) return;
    u32 old = word(rt, member + 4u);
    put(rt, member + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call_virtual(rt, ctx, member, 8u, {member});
    old = word(rt, member + 8u);
    put(rt, member + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call_virtual(rt, ctx, member, 0xCu, {member});
}

// 0x08AE8A1C (a0 = object, a1 = parameters): scales the object's offsets by the parameters' 12-bit factors (flag bits of the halfword at
// a1+2), optionally squares them (mode byte at +0x50 == 1), and for each of the +0x36 entries with a non-negative id at +0x38.. calls
// 0x08AEF874(id, 4, record, 0) with the record on the stack. v0 = 0 after the loop, or the (non-positive) entry count.
s32 mul12(s32 a, s32 b) { return static_cast<s32>(static_cast<u32>(a) * static_cast<u32>(b)) >> 12; }
s32 mul7(s32 a, s32 b) { return static_cast<s32>(static_cast<u32>(a) * static_cast<u32>(b)) >> 7; }
s32 signed_square12(s32 value) {
    const s32 square = mul12(value, value);
    return value < 0 ? -square : square;
}
// A null dereference check of the compiler's smart pointers: a null pointer calls the assert helper with the message and goes on.
void require(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}

} // namespace
} // namespace new_batch_main_123
} // namespace gt::game

#define NEWM123(address, name) GT_DECOMP(address, gt::game::new_batch_main_123::name, gt::ReturnKind::Word)
NEWM123(0x088F9658u, func_088F9658);
