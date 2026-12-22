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
void func_08C221B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x34u), owner);
    const u32 array = call(rt, ctx, 0x08A6159Cu, {word(rt, self + 0x8u), owner});
    put(rt, frame.at(0x30u), array);
    const u32 count_holder = call(rt, ctx, 0x08A6158Cu, {word(rt, frame.at(0x34u))});
    put(rt, frame.at(0x1Cu), count_holder);
    put(rt, frame.at(0x20u), 0u);
    call(rt, ctx, 0x08A76ABCu, {frame.at(0x1Cu), count_holder});
    u32 object = word(rt, count_holder);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
        object = word(rt, count_holder);
    }
    const u32 vtbl = word(rt, object);
    const u32 probe = call_indirect(rt, ctx, word(rt, vtbl + 0x78u), {object});
    if (probe == 0u) {
        put(rt, frame.at(0x20u), 0u);
        call(rt, ctx, 0x08A98C1Cu, {frame.at(0x20u), 1u});
        const u32 inner = word(rt, word(rt, frame.at(0x20u)) + 0x14u);
        if (inner != count_holder) {
            call(rt, ctx, 0x08A5BAD8u, {inner, word(rt, count_holder)});
        }
        if (frame.at(0x1Cu) != frame.at(0x20u)) {
            call(rt, ctx, 0x08A5BAD8u, {frame.at(0x1Cu), word(rt, frame.at(0x20u))});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
    }
    object = word(rt, frame.at(0x1Cu));
    const u32 size = word(rt, self + 0x8u);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    }
    const u32 vtbl2 = word(rt, object);
    const u32 total = call_indirect(rt, ctx, word(rt, vtbl2 + 0x7Cu), {object});
    const u32 last = size - 1u;
    if (!(static_cast<s32>(total) < static_cast<s32>(size))) {
        if (static_cast<s32>(last) > 0) {
            for (u32 i = 0; i != last; ++i) {
                const u32 item = word(rt, array + i * 4u);
                if (item != 0u) {
                    const u32 drop = word(rt, word(rt, item) + 0xC4u);
                    u32 tmp = word(rt, frame.at(0x1Cu));
                    if (tmp == 0u) {
                        call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
                    }
                    put(rt, frame.at(0x18u), 0u);
                    call_indirect(rt, ctx, word(rt, word(rt, tmp) + 0x84u),
                                  {frame.at(0x18u), tmp, i});
                    call_indirect(rt, ctx, drop, {item, frame.at(0x18u)});
                    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
                }
            }
        }
        const u32 slot = word(rt, array + last * 4u);
        if (slot != 0u) {
            if (static_cast<s32>(total) <= 0) {
                call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
            }
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x08A98C1Cu, {frame.at(0x20u), 1u});
            for (u32 i = 0; i != total; ++i) {
                const u32 elem = word(rt, word(rt, frame.at(0x20u)) + 0x14u) + i * 4u;
                u32 tmp = word(rt, frame.at(0x1Cu));
                if (tmp == 0u) {
                    call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
                }
                put(rt, frame.at(0x10u), 0u);
                call_indirect(rt, ctx, word(rt, word(rt, tmp) + 0x84u),
                              {frame.at(0x10u), tmp, last + i});
                if (elem != frame.at(0x10u)) {
                    call(rt, ctx, 0x08A5BAD8u, {elem, word(rt, frame.at(0x10u))});
                }
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            }
            u32 last_obj = word(rt, array + last * 4u);
            if (last_obj == 0u) {
                call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
                last_obj = word(rt, array + last * 4u);
            }
            call_indirect(rt, ctx, word(rt, word(rt, last_obj) + 0xC4u), {last_obj, frame.at(0x20u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
        }
        call(rt, ctx, 0x08A61584u, {word(rt, frame.at(0x34u)), frame.at(0x1Cu)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        return;
    }
    if (static_cast<s32>(total) > 0) {
        for (u32 i = 0; i != total; ++i) {
            const u32 item = word(rt, array + i * 4u);
            if (item != 0u) {
                const u32 drop = word(rt, word(rt, item) + 0xC4u);
                u32 tmp = word(rt, frame.at(0x1Cu));
                if (tmp == 0u) {
                    call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
                }
                put(rt, frame.at(0xCu), 0u);
                call_indirect(rt, ctx, word(rt, word(rt, tmp) + 0x84u), {frame.at(0xCu), tmp, i});
                call_indirect(rt, ctx, drop, {item, frame.at(0xCu)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
            }
        }
    }
    if (static_cast<s32>(total) < static_cast<s32>(last)) {
        const u32 rest = last - total;
        for (u32 i = 0; i != rest; ++i) {
            const u32 item = word(rt, array + (total + i) * 4u);
            if (item != 0u) {
                const u32 drop = word(rt, word(rt, item) + 0xC4u);
                call(rt, ctx, 0x08A76AA0u, {frame.at(0x8u)});
                call_indirect(rt, ctx, drop, {item, frame.at(0x8u)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
            }
        }
    }
    const u32 tail_obj = word(rt, array + last * 4u);
    if (tail_obj != 0u) {
        if (word(rt, self + 0xCu) == 0u) {
            const u32 drop = word(rt, word(rt, tail_obj) + 0xC4u);
            call(rt, ctx, 0x08A76AA0u, {frame.at(0x4u)});
            call_indirect(rt, ctx, drop, {tail_obj, frame.at(0x4u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
        } else {
            const u32 drop = word(rt, word(rt, tail_obj) + 0xC4u);
            call(rt, ctx, 0x08A98A70u, {frame.at(0x0u)});
            call_indirect(rt, ctx, drop, {tail_obj, frame.at(0x0u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
        }
    }
    call(rt, ctx, 0x08A61584u, {word(rt, frame.at(0x34u)), frame.at(0x1Cu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
}



} // namespace shape_batch_69

} // namespace gt::game

#define SHAPE69(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_69::name, gt::ReturnKind::kind)
} // namespace gt::game

SHAPE69(0x08C221B0u, func_08C221B0, Void);
