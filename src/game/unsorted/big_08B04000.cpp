// Big function 0x08B04000 (a0 = the world object). Draft from the equivalence fuzzer, re-read against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B04000 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set the way the original sets them before its `jal`: a callee that reads a
// register the call does not pass sees what an earlier, different call left there (batches 93/96).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
             std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The same, keeping v1 (a 64-bit answer split over the pair: the caller stores both halves).
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: at the `jalr` v1 holds the vtable and v0 the target.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int16_t>(half_at(rt, address))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// MIPS `ins rt, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------
// 0x08B04000 (a0 = the object): two passes. (1) From the signed index at +0x1C, walk the 240-byte elements of the array
// the pointer at +0x24 holds (next index at +0xE8, negative ends): each element whose halfword at +0xE2 lacks 0x80 is
// handed to 0x08B00DF0 and, unless its flags say otherwise (bit 2 set, bit 0x4000 set, and bit 14 of the 6-byte table
// entry at +0x7C + 6*(+0xEA) set), the element's flags lose bit 14. (2) For the slot at +0xC0, the index list
// [0x2C, 0x30): each later element is compared by its float at +0x98 + 4*slot against the current element's at
// +0xA4 + 4*slot and, unless a flag or a predicate says otherwise, merged (0x08AFD540, 0x08AFFA70, the two virtuals at
// +0xDC's slot 8); the round closes with 0x08B02FD4's report and 0x08B00E90. The cursor advances one index per round.
// v0 = the final cursor, 0 on an early out, else 0x08B0151C's answer.
void func_08B04000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];  // s3
    GuestFrame frame(ctx, 0x60u);
    // First pass: the chain of 240-byte elements from the signed index at +0x1C (a negative one starts nowhere).
    const u32 holder = word(rt, self + 0x24u);  // s1: word(holder) is the element array
    const s32 first_index = signed_half_at(rt, self + 0x1Cu);
    u32 element = 0u;  // s0
    if (first_index >= 0) element = word(rt, holder) + static_cast<u32>(first_index * 240);
    while (element != 0u) {
        if ((half_at(rt, element + 0xE2u) & 0x80u) == 0u) {
            call_set(rt, ctx, 0x08B00DF0u, {element, self, self + 0x1Cu, ctx.gpr[7]});
            const u32 flags = half_at(rt, element + 0xE2u);       // v1
            const u32 cleared = insert_bits(flags, 0u, 14u, 1u);  // a1, in the branch's delay slot
            if ((flags & 0x4u) == 0u) {
                put_half(rt, element + 0xE2u, cleared);
            } else if ((flags & 0x4000u) == 0u) {
                put_half(rt, element + 0xE2u, cleared);
            } else {
                const s32 table_index = signed_half_at(rt, element + 0xEAu);
                const u32 entry = word(rt, self + 0x7Cu) + static_cast<u32>(table_index * 6);
                if (((half_at(rt, entry + 2u) >> 14) & 1u) == 0u) put_half(rt, element + 0xE2u, cleared);
            }
        }
        const s32 next_index = signed_half_at(rt, element + 0xE8u);
        element = next_index < 0 ? 0u : word(rt, holder) + static_cast<u32>(next_index * 240);
    }
    call_set(rt, ctx, 0x08B020ECu, {self});
    call_set(rt, ctx, 0x08B030A8u, {self, word(rt, self + 0xC0u)});
    call_set(rt, ctx, 0x08B0151Cu, {self});
    const u32 end = word(rt, self + 0x30u);  // s5
    u32 cursor = word(rt, self + 0x2Cu);     // s7
    if (end == cursor) {                     // the delay slot at 0x08B0413C leaves v0 = the cursor
        ctx.gpr[2] = cursor;
        return;
    }
    while (end != cursor) {
        const u32 next_cursor = cursor + 2u;  // s4: the round advances the cursor by one index
        const s32 index = signed_half_at(rt, cursor);
        const u32 current = word(rt, self) + static_cast<u32>(index * 240);  // s1
        const u32 found_first = call_set(rt, ctx, 0x08B023C4u, {self, current});
        if (found_first == 0u) return;  // v0 = 0
        u32 found = found_first;        // s6
        u32 flags = half_at(rt, current + 0xE2u);  // a2
        if ((flags & 0x4u) == 0u && (flags & 0x10u) == 0u) {  // 0x08B04180 tests the halfword just loaded (v1), not +0xC0
            const u32 first_answer = call_set(rt, ctx, 0x08AFE0C4u, {current, self, static_cast<u32>(index)});
            const u32 second_answer = call_set(rt, ctx, 0x08B00770u,
                                               {current, self, static_cast<u32>(index), byte_at(rt, self + 0xC4u)});
            // Both answers zero counts as a change, so the pair at +0xE6 goes to 0; otherwise it is set to 0x7fff.
            put_half(rt, current + 0xE6u, (first_answer | second_answer) != 0u ? 0u : 0x7FFFu);
            flags = half_at(rt, current + 0xE2u);
        }
        const u32 slot_bytes = word(rt, self + 0xC0u) << 2;              // t0
        const float probe = float_at(rt, current + slot_bytes + 0xA4u);  // f20
        if (end != next_cursor) {
            for (u32 inner = next_cursor; inner != end; inner += 2u) {
                // The first candidate's slot comes from t0 above; later ones re-read the slot word (0x08B041F4).
                const u32 candidate_slot = inner == next_cursor ? slot_bytes : (word(rt, self + 0xC0u) << 2);
                const u32 candidate = word(rt, self) + static_cast<u32>(signed_half_at(rt, inner) * 240);  // s0
                if (probe < float_at(rt, candidate + candidate_slot + 0x98u)) break;
                if ((flags & 0x20u) != 0u && half_at(rt, current + 0xE0u) == half_at(rt, candidate + 0xE0u)) continue;
                if ((flags & 0x4u) != 0u && (half_at(rt, candidate + 0xE2u) & 0x4u) != 0u) continue;
                if (call_set(rt, ctx, 0x08AFD540u, {current, candidate}) == 0u) {
                    flags = half_at(rt, current + 0xE2u);
                    continue;
                }
                // 0x08AFFA70 takes the round's cursor index in a2 and the inner one in t0.
                const u32 inner_index = static_cast<u32>(signed_half_at(rt, inner));
                if (call_set(rt, ctx, 0x08AFFA70u, {self, current, static_cast<u32>(index), candidate, inner_index}) ==
                    0u) {
                    flags = half_at(rt, current + 0xE2u);
                    continue;
                }
                // Both elements drop bit 2 of their flags and hand each other's +0xE6 halfword on.
                put_half(rt, current + 0xE2u, insert_bits(half_at(rt, current + 0xE2u), 0u, 2u, 1u));
                put_half(rt, candidate + 0xE2u, insert_bits(half_at(rt, candidate + 0xE2u), 0u, 2u, 1u));
                call_set(rt, ctx, 0x08AFD524u, {current, static_cast<u32>(signed_half_at(rt, candidate + 0xE6u))});
                call_set(rt, ctx, 0x08AFD524u, {candidate, static_cast<u32>(signed_half_at(rt, current + 0xE6u))});
                const u32 merged = call_set(rt, ctx, 0x08B02FD4u, {self, found, current, candidate});
                if (merged == 0u) return;  // v0 = 0
                found = merged;
                // Each element reports the index through the virtual at vtable + 8: the current one the inner index,
                // the candidate the round's cursor index.
                const u32 current_object = word(rt, current + 0xDCu);
                if (current_object != 0u) {
                    call_indirect(rt, ctx, word(rt, word(rt, current_object) + 8u), {current_object, inner_index});
                }
                const u32 candidate_object = word(rt, candidate + 0xDCu);
                if (candidate_object != 0u) {
                    call_indirect(rt, ctx, word(rt, word(rt, candidate_object) + 8u),
                                  {candidate_object, static_cast<u32>(index)});
                }
                flags = half_at(rt, current + 0xE2u);
            }
        }
        // The round closes on the current element.
        if ((flags & 0x4u) == 0u) put_half(rt, found + 2u, insert_bits(half_at(rt, found + 2u), 0u, 14u, 1u));
        // 0x08B00E90 reads t1 before writing it: nothing here writes t1, so the caller's leftover is handed on
        // (tools.arg_reads).
        call_set(rt, ctx, 0x08B00E90u, {current, self, flags, ctx.gpr[7], slot_bytes, ctx.gpr[9]});
        put_half(rt, current + 0xE4u, 0xFFFFu);
        cursor = next_cursor;  // s7 = s4 (v0 too, at 0x08B04338)
        put(rt, current + 0xD4u, 0u);
    }
    ctx.gpr[2] = cursor;
}

} // namespace big_08B04000
} // namespace gt::game

GT_DECOMP(0x08B04000u, gt::game::big_08B04000::func_08B04000, gt::ReturnKind::Word);
