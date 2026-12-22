// Big function 0x08A819B4 (a0 = the scope `this`, a1 = a pointer to the Ref holding an iterable object).
//
// The iterable's virtual slot +0xA8 makes an iterator Ref (null Refs report through 0x08A5BB7C and carry on, as in
// the original). Each round asks the iterator's inner iterator (field +0x14) for its virtual slot +8 (is there one);
// when yes, slot +0xC steps it, and the current Ref (the inner iterator's field +4, copied by 0x08A76ABC) is turned
// into its key by the current object's virtual slot +0x84 (flag 0). 0x08A818A0 looks the key up in `this`; when it
// finds something, the current object's slot +0x84 with flag 1 gives the value, which goes to `this`'s virtual
// slot +0xA0 together with the found Ref. Every local Ref is released (0x08A5B9EC) at the end of its round.
// v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A819B4 {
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

constexpr u32 kLookup = 0x08A818A0u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;
constexpr u32 kIterableText = 0x08CB15A0u;
constexpr u32 kIteratorText = 0x08CB1604u;

} // namespace

void func_08A819B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 scope = ctx.gpr[4];
    const u32 iterable_ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 value = frame.at(0x0u);     // the value Ref
    const u32 key = frame.at(0x4u);       // the key Ref
    const u32 iterator = frame.at(0x8u);  // the iterator Ref
    const u32 current = frame.at(0xCu);   // the current Ref
    const u32 found = frame.at(0x10u);    // the lookup's Ref

    u32 iterable = word(rt, iterable_ref);
    if (iterable == 0u) (void)call_set(rt, ctx, kNullRef, {kIterableText});
    (void)call_set(rt, ctx, word(rt, word(rt, iterable) + 0xA8u), {iterator, iterable});

    for (;;) {
        u32 holder = word(rt, iterator);
        if (holder == 0u) (void)call_set(rt, ctx, kNullRef, {kIteratorText});
        u32 inner = word(rt, holder + 0x14u);
        if (call_set(rt, ctx, word(rt, word(rt, inner) + 0x8u), {inner}).v0 == 0u) break;
        inner = word(rt, holder + 0x14u);
        (void)call_set(rt, ctx, word(rt, word(rt, inner) + 0xCu), {inner});

        holder = word(rt, iterator);
        if (holder == 0u) (void)call_set(rt, ctx, kNullRef, {kIteratorText});
        (void)call_set(rt, ctx, kCopyRef, {current, word(rt, holder + 0x14u) + 4u});
        u32 object = word(rt, current);
        if (object == 0u) (void)call_set(rt, ctx, kNullRef, {kIterableText});
        (void)call_set(rt, ctx, word(rt, word(rt, object) + 0x84u), {key, object, 0u});
        (void)call_set(rt, ctx, kLookup, {found, scope, key});
        (void)call_set(rt, ctx, kReleaseRef, {key});

        if (word(rt, found) != 0u) {
            object = word(rt, current);
            const u32 setter = word(rt, word(rt, scope) + 0xA0u);
            if (object == 0u) (void)call_set(rt, ctx, kNullRef, {kIterableText});
            (void)call_set(rt, ctx, word(rt, word(rt, object) + 0x84u), {value, object, 1u});
            (void)call_set(rt, ctx, setter, {scope, found, value});
            (void)call_set(rt, ctx, kReleaseRef, {value});
        }
        (void)call_set(rt, ctx, kReleaseRef, {found});
        (void)call_set(rt, ctx, kReleaseRef, {current});
    }
    (void)call_set(rt, ctx, kReleaseRef, {iterator});
}

} // namespace big_08A819B4
} // namespace gt::game

GT_DECOMP(0x08A819B4u, gt::game::big_08A819B4::func_08A819B4, gt::ReturnKind::Word);
