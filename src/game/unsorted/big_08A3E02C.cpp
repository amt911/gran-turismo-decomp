// Big function 0x08A3E02C: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`).
//
// 0x08A3D8B0 casts the Ref to its class (null reports through 0x08A5BB7C) and the object's field +0x14 is a table
// header of two pointers: word 0 is the table in the machine's own byte order, word 1 the one in the other order
// (its words are byte-swapped on reading, the original's `wsbw`). Each table starts with the entry count (+0xC) and
// holds 16-byte entries from +0x10: a C-string pointer at +0x10 and a 32-bit number at +0x18.
// The native builds an Array (0x08A98C1C) of that many pairs: each pair is an Array of two, the first slot a String
// object (0x08B85EB8 builds the std::string, 0x08A6D2D4 the object) and the second an Int64 object (0x08A83160, the
// number sign-extended). The outer Array is assigned to the result slot (0x08A5BAD8) before the local Refs are
// released (0x08A5B9EC). v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3E02C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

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

// The original's `wsbw`: the bytes of a word in reverse order.
u32 swap_bytes(u32 value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

constexpr u32 kCastToSelf = 0x08A3D8B0u;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kNewString = 0x08A6D2D4u;
constexpr u32 kNewInt64 = 0x08A83160u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

} // namespace

void func_08A3E02C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 int_cell = frame.at(0x4u);     // the Int64 object Ref
    const u32 text = frame.at(0x8u);         // the std::string
    const u32 text_cell = frame.at(0xCu);    // the String object Ref
    const u32 self = frame.at(0x10u);        // `self` cast
    const u32 outer = frame.at(0x14u);       // the outer Array
    const u32 pair = frame.at(0x18u);        // the pair Array
    const u32 allocator = frame.at(0x1u);    // the std::string allocator argument
    put(rt, frame.at(0x20u), result_slot);

    (void)call_set(rt, ctx, kCastToSelf, {self, self_ref});
    if (word(rt, self) == 0u) (void)call_set(rt, ctx, kNullRef, {0x08CAD8CCu});
    const u32 table = word(rt, word(rt, self) + 0x14u);
    (void)call_set(rt, ctx, kReleaseRef, {self});

    const u32 native_table = word(rt, table);
    u32 count;
    if (native_table != 0u) count = word(rt, native_table + 0xCu);
    else count = swap_bytes(word(rt, word(rt, table + 4u) + 0xCu));

    (void)call_set(rt, ctx, kNewArray, {outer, count});
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            (void)call_set(rt, ctx, kNewArray, {pair, 2u});
            const u32 first_slot = word(rt, word(rt, pair) + 0x14u);
            const u32 entry_offset = index << 4;
            u32 name;
            if (word(rt, table) != 0u) name = word(rt, word(rt, table) + entry_offset + 0x10u);
            else name = swap_bytes(word(rt, word(rt, table + 4u) + entry_offset + 0x20u));
            (void)call_set(rt, ctx, kStringFromCString, {text, name, allocator});
            (void)call_set(rt, ctx, kNewString, {text_cell, text});
            if (first_slot != text_cell) (void)call_set(rt, ctx, kAssignRef, {first_slot, word(rt, text_cell)});
            (void)call_set(rt, ctx, kReleaseRef, {text_cell});

            const u32 rep = word(rt, text) - 0xCu;
            if (rep != kEmptyStringRep) {
                if (static_cast<s32>(call_set(rt, ctx, kExchangeAndAdd, {word(rt, text) - 4u, 0xFFFFFFFFu}).v0) <= 0)
                    (void)call_set(rt, ctx, kStringRepDestroy, {rep, frame.at(0u)});
            }

            const u32 second_slot = word(rt, word(rt, pair) + 0x14u) + 4u;
            u32 number;
            if (word(rt, table) != 0u) number = word(rt, word(rt, table) + entry_offset + 0x18u);
            else number = swap_bytes(word(rt, word(rt, table + 4u) + entry_offset + 0x28u));
            (void)call_set(rt, ctx, kNewInt64, {int_cell, 0u, number, static_cast<u32>(static_cast<s32>(number) >> 31)});
            if (second_slot != int_cell) (void)call_set(rt, ctx, kAssignRef, {second_slot, word(rt, int_cell)});
            (void)call_set(rt, ctx, kReleaseRef, {int_cell});

            const u32 outer_slot = word(rt, word(rt, outer) + 0x14u) + index * 4u;
            if (outer_slot != pair) (void)call_set(rt, ctx, kAssignRef, {outer_slot, word(rt, pair)});
            (void)call_set(rt, ctx, kReleaseRef, {pair});
        }
    }
    if (word(rt, frame.at(0x20u)) != outer) (void)call_set(rt, ctx, kAssignRef, {word(rt, frame.at(0x20u)), word(rt, outer)});
    (void)call_set(rt, ctx, kReleaseRef, {outer});
}

} // namespace big_08A3E02C
} // namespace gt::game

GT_DECOMP(0x08A3E02Cu, gt::game::big_08A3E02C::func_08A3E02C, gt::ReturnKind::Word);
