// Big function 0x08830554: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`,
// a2 = argc, a3 = argv, an array of Refs).
//
// 0x088297A8 casts the Ref to its class (null reports through 0x08A5BB7C) and 0x088294D0 reads the field +0x18 of the
// object (the viewer the call works on). With at least one argument, its virtual slot +0x30 answers a number (the
// flag); the answer is 0 otherwise. A new Array (0x08A98A70) collects, for each index below the viewer's count
// (0x0885EC1C), the entry 0x0885EC28 finds (a null entry is skipped): a pair Array of two (0x08A98C1C) whose first
// slot is the index boxed as an Int (0x08A85B1C) and whose second is the entry boxed together with the flag
// (0x08857EE4). The pair is appended to the result Array's vector at +0x14 (a copy when there is room,
// 0x08B8A03C otherwise). The Array is assigned to the result slot (0x08A5BAD8) before the local Refs are released
// (0x08A5B9EC). v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830554 {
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

constexpr u32 kCastToSelf = 0x088297A8u;
constexpr u32 kViewer = 0x088294D0u;
constexpr u32 kCount = 0x0885EC1Cu;
constexpr u32 kEntry = 0x0885EC28u;
constexpr u32 kNewArrayEmpty = 0x08A98A70u;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kBoxInt = 0x08A85B1Cu;
constexpr u32 kBoxEntry = 0x08857EE4u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kVectorInsert = 0x08B8A03Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;

} // namespace

void func_08830554(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const u32 box = frame.at(0x0u);      // the entry box Ref
    const u32 index_box = frame.at(0x4u);  // the boxed index Ref
    const u32 self = frame.at(0x8u);     // `self` cast
    const u32 result = frame.at(0xCu);   // the result Array
    const u32 pair = frame.at(0x10u);    // the pair Array

    (void)call_set(rt, ctx, kCastToSelf, {self, self_ref});
    if (word(rt, self) == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2F8u});
    const u32 viewer = call_set(rt, ctx, kViewer, {word(rt, self)}).v0;
    (void)call_set(rt, ctx, kReleaseRef, {self});

    u32 flag = 0u;
    if (argc > 0) {
        const u32 first = word(rt, argv);
        if (first == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2B4u});
        flag = call_set(rt, ctx, word(rt, word(rt, first) + 0x30u), {first}).v0;
    }

    (void)call_set(rt, ctx, kNewArrayEmpty, {result});
    for (s32 index = 0;; ++index) {
        const s32 count = static_cast<s32>(call_set(rt, ctx, kCount, {viewer}).v0);
        if (!(index < count)) break;
        const u32 entry = call_set(rt, ctx, kEntry, {viewer, static_cast<u32>(index)}).v0;
        if (entry == 0u) continue;

        (void)call_set(rt, ctx, kNewArray, {pair, 2u});
        u32 slot = word(rt, word(rt, pair) + 0x14u);
        (void)call_set(rt, ctx, kBoxInt, {index_box, static_cast<u32>(index)});
        if (slot != index_box) (void)call_set(rt, ctx, kAssignRef, {slot, word(rt, index_box)});
        (void)call_set(rt, ctx, kReleaseRef, {index_box});

        slot = word(rt, word(rt, pair) + 0x14u) + 4u;
        (void)call_set(rt, ctx, kBoxEntry, {box, entry, flag});
        if (slot != box) (void)call_set(rt, ctx, kAssignRef, {slot, word(rt, box)});
        (void)call_set(rt, ctx, kReleaseRef, {box});

        const u32 array = word(rt, result);
        if (array == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9B1F8u});
        const u32 items = array + 0x14u;
        u32 end = word(rt, items + 4u);
        if (end == word(rt, items + 8u)) {
            (void)call_set(rt, ctx, kVectorInsert, {items, end, pair});
        } else {
            if (end != 0u) {
                (void)call_set(rt, ctx, kCopyRef, {end, pair});
                end = word(rt, items + 4u);
            }
            put(rt, items + 4u, end + 4u);
        }
        (void)call_set(rt, ctx, kReleaseRef, {pair});
    }
    if (result_slot != result) (void)call_set(rt, ctx, kAssignRef, {result_slot, word(rt, result)});
    (void)call_set(rt, ctx, kReleaseRef, {result});
}

} // namespace big_08830554
} // namespace gt::game

GT_DECOMP(0x08830554u, gt::game::big_08830554::func_08830554, gt::ReturnKind::Word);
