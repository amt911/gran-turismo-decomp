// shape_batch_69: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_69 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// Clears the entries of a pointer array (func_08C221B0): drops each non-null element through its
// virtual slot 0xC4 with a freshly built argument (func_08A76AA0 / func_08A76ABC, released with
// func_08A5B9EC), or when the flag byte at +0xC is set rebuilds a sub-array around the last entry
// and drops it through slot 0xC4 before the trailing entries go. Null elements and a null object
// are reported through func_08A5BB7C(0x08CB0284).
// Assigns the elements of a list value to the word(self+8) targets of a multiple assignment (`a, b, c = list`); targets may be null. With the
// byte +0xC set the last target takes the rest as a list of its own. A value that is no list is put in a list of one first; targets
// past the end get the value 0x08A76AA0 makes (0x08A98A70, an empty list, for a last target that takes the rest).
void func_08C221B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 thread = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x70u);
    const u32 value = frame.at(0x1Cu);
    const u32 made = frame.at(0x20u);
    const auto report_null = [&](u32 pointer) {
        if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    };
    const auto method = [&](u32 object, u32 offset) { return word(rt, word(rt, object) + offset); };
    const auto destroy = [&](u32 holder) { call(rt, ctx, 0x08A5B9ECu, {holder}); };
    const auto element = [&](u32 out, u32 index) {  // out = the list's element `index`
        const u32 list = word(rt, value);
        report_null(list);
        call_indirect(rt, ctx, method(list, 0x84u), {out, list, index});
    };
    const auto assign = [&](u32 target, u32 holder) {
        call_indirect(rt, ctx, method(target, 0xC4u), {target, holder});
        destroy(holder);
    };

    const u32 targets = call(rt, ctx, 0x08A6159Cu, {thread, word(rt, self + 8u)});
    const u32 source = call(rt, ctx, 0x08A6158Cu, {thread});
    call(rt, ctx, 0x08A76ABCu, {value, source});
    const u32 object = word(rt, source);
    report_null(object);
    if (call_indirect(rt, ctx, method(object, 0x78u), {object}) == 0u) {
        call(rt, ctx, 0x08A98C1Cu, {made, 1u});
        const u32 first = word(rt, word(rt, made) + 0x14u);
        if (first != source) call(rt, ctx, 0x08A5BAD8u, {first, word(rt, source)});
        call(rt, ctx, 0x08A5BAD8u, {value, word(rt, made)});
        destroy(made);
    }

    const u32 list = word(rt, value);
    const s32 count = static_cast<s32>(word(rt, self + 8u));
    report_null(list);
    const s32 total = static_cast<s32>(call_indirect(rt, ctx, method(list, 0x7Cu), {list}));
    const s32 last = count - 1;
    const u32 last_slot = targets + static_cast<u32>(last) * 4u;
    const auto target_at = [&](s32 index) { return word(rt, targets + static_cast<u32>(index) * 4u); };
    if (total >= count) {
        for (s32 i = 0; i < last; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            element(frame.at(0x18u), static_cast<u32>(i));
            assign(target, frame.at(0x18u));
        }
        u32 target = word(rt, last_slot);
        if (target != 0u && rt.memory().load8(self + 0xCu) == 0u) {
            element(frame.at(0x14u), static_cast<u32>(last));
            assign(target, frame.at(0x14u));
        } else if (target != 0u) {
            const s32 rest = total - last;
            const u32 item = frame.at(0x10u);
            call(rt, ctx, 0x08A98C1Cu, {made, static_cast<u32>(rest)});
            for (s32 i = 0; i < rest; ++i) {
                const u32 slot = word(rt, word(rt, made) + 0x14u) + static_cast<u32>(i) * 4u;
                element(item, static_cast<u32>(i + last));
                if (slot != item) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, item)});
                destroy(item);
            }
            target = word(rt, last_slot);
            report_null(target);
            assign(target, made);
        }
    } else {
        for (s32 i = 0; i < total; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            element(frame.at(0xCu), static_cast<u32>(i));
            assign(target, frame.at(0xCu));
        }
        for (s32 i = total; i < last; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            call(rt, ctx, 0x08A76AA0u, {frame.at(8u)});
            assign(target, frame.at(8u));
        }
        const u32 target = word(rt, last_slot);
        if (target != 0u) {
            const bool takes_rest = rt.memory().load8(self + 0xCu) != 0u;
            const u32 holder = frame.at(takes_rest ? 0u : 4u);
            call(rt, ctx, takes_rest ? 0x08A98A70u : 0x08A76AA0u, {holder});
            assign(target, holder);
        }
    }
    call(rt, ctx, 0x08A61584u, {thread, value});
    destroy(value);
}



} // namespace shape_batch_69

} // namespace gt::game

#define SHAPE69(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_69::name, gt::ReturnKind::kind)
} // namespace gt::game

SHAPE69(0x08C221B0u, func_08C221B0, Void);
