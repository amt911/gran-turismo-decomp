// 0x08A79AEC (a0 = the Adhoc result holder, a1 = a collection object, NOT a Ref): the collection's copy, as a new
// Adhoc value handed back through the holder:
//   * an array (vtable slot 0x78): a new array of the same size (slot 0x7C, 0x08A98C1C) whose elements are copied
//     one by one (slot 0x84 builds each into a frame Ref, 0x08A5BAD8 assigns it into the new element);
//   * a dictionary (vtable slot 0x90): a new dictionary (0x08A813F4) filled by walking the source with its iterator
//     (slot 0xA8; the iterator's slot 0x8 asks whether another pair is left, slot 0xC steps and builds the pair
//     array), each pair's element 0 / 1 (slot 0x84) given to the new dictionary's slot 0xA0 (set);
//   * anything else: the holder is cleared (0x08A76AA0).
// A null Ref sends the error 0x08A5BB7C (the original goes on reading through it). The result is the holder.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A79AEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kNewDictionary = 0x08A813F4u;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kClearRef = 0x08A76AA0u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kIteratorText = 0x08CB0E90u;
constexpr u32 kDictionaryText = 0x08CB0F20u;
constexpr u32 kPairText = 0x08CB0E38u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A virtual call: the slot of the object's vtable.
u32 slot(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// The original's `bnez ref; error` before it reads through a Ref's object.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 ref_slot, u32 text) {
    const u32 object = word(rt, ref_slot);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {text});
    return object;
}

void func_08A79AEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 result = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 container = frame.at(0xCu);
    if (call_indirect(rt, ctx, slot(rt, object, 0x78u), {object}) != 0u) {
        const u32 size = call_indirect(rt, ctx, slot(rt, object, 0x7Cu), {object});
        (void)call(rt, ctx, kNewArray, {container, size});
        if (size != 0u) {
            const u32 element = frame.at(8u);
            u32 index = 0u;
            do {
                const u32 target = word(rt, word(rt, container) + 0x14u) + 4u * index;
                const u32 method = slot(rt, object, 0x84u);
                (void)call_indirect(rt, ctx, method, {element, object, index});
                ++index;
                if (target != element) (void)call(rt, ctx, kAssign, {target, word(rt, element)});
                (void)call(rt, ctx, kDestroy, {element});
            } while (index != size);
        }
        (void)call(rt, ctx, kCopyRef, {result, container});
        (void)call(rt, ctx, kDestroy, {container});
        ctx.gpr[2] = result;
        return;
    }
    if (call_indirect(rt, ctx, slot(rt, object, 0x90u), {object}) == 0u) {
        (void)call(rt, ctx, kClearRef, {result});
        ctx.gpr[2] = result;
        return;
    }
    const u32 iterator_ref = frame.at(0x10u);
    const u32 pair_ref = frame.at(0x14u);
    const u32 key_slot = frame.at(4u);
    const u32 value_slot = frame.at(0u);
    (void)call(rt, ctx, kNewDictionary, {container});
    (void)call_indirect(rt, ctx, slot(rt, object, 0xA8u), {iterator_ref, object});
    for (;;) {
        u32 holder = checked(rt, ctx, iterator_ref, kIteratorText);
        u32 inner = word(rt, holder + 0x14u);
        if (call_indirect(rt, ctx, slot(rt, inner, 0x8u), {inner}) == 0u) break;
        inner = word(rt, holder + 0x14u);
        (void)call_indirect(rt, ctx, slot(rt, inner, 0xCu), {inner, container});
        holder = checked(rt, ctx, iterator_ref, kIteratorText);
        (void)call(rt, ctx, kCopyRef, {pair_ref, word(rt, holder + 0x14u) + 4u});
        const u32 dictionary = checked(rt, ctx, container, kDictionaryText);
        const u32 setter = slot(rt, dictionary, 0xA0u);
        u32 pair = checked(rt, ctx, pair_ref, kPairText);
        (void)call_indirect(rt, ctx, slot(rt, pair, 0x84u), {key_slot, pair, 0u});
        pair = checked(rt, ctx, pair_ref, kPairText);
        (void)call_indirect(rt, ctx, slot(rt, pair, 0x84u), {value_slot, pair, 1u});
        (void)call_indirect(rt, ctx, setter, {dictionary, key_slot, value_slot});
        (void)call(rt, ctx, kDestroy, {value_slot});
        (void)call(rt, ctx, kDestroy, {key_slot});
        (void)call(rt, ctx, kDestroy, {pair_ref});
    }
    (void)call(rt, ctx, kCopyRef, {result, container});
    (void)call(rt, ctx, kDestroy, {iterator_ref});
    (void)call(rt, ctx, kDestroy, {container});
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08A79AEC
} // namespace gt::game

GT_DECOMP(0x08A79AECu, gt::game::big_08A79AEC::func_08A79AEC, gt::ReturnKind::Word);
