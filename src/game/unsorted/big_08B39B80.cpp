// 0x08B39B80 (a0 = result object, a1 = parser state, a2 = pointer to a status word): builds a handle for the status in *a2 (6, 7, 8 or 4
// choose how), updates *a2 and returns the result object holding the handle. v0 = a0. The handle objects are {vtable, counted block}
// pairs on the frame: a block keeps its use count at +4 and is destroyed through slot 1 of its vtable (0x08C50CCC destroys a handle,
// 0x08C50DA8 builds one from two sources); the compiler inlined the release / retain / assignment everywhere.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B39B80 {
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
// The virtual call: the callee is slot `offset` of the vtable the object's first word points at; a0 = object.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> rest = {}) {
    const u32 target = word(rt, word(rt, object) + offset);
    if (rest.size() == 0u) return call(rt, ctx, target, {object});
    if (rest.size() == 1u) return call(rt, ctx, target, {object, *rest.begin()});
    return call(rt, ctx, target, {object, *rest.begin(), *(rest.begin() + 1)});
}

constexpr u32 kEmptyHandle = 0x08CDA908u;      // the vtable word of an empty handle object (with a zero block pointer after it)
constexpr u32 kHandleOwner = 0x08CDA8F8u;      // the vtable word the result object gets when it holds a block
constexpr u32 kHandleDestroy = 0x08C50CCCu;    // destroys a handle object
constexpr u32 kHandleMake = 0x08C50DA8u;       // (dst, count, a, b): builds a handle object from two sources

// Drops one use of the counted block (the original's inlined release): the block's count at +4 goes down and, at zero, slot 1 of its vtable runs.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    const u32 count = word(rt, block + 4u) - 1u;
    put(rt, block + 4u, count);
    if (count == 0u) call_virtual(rt, ctx, block, 4u);
}
void retain_block(Runtime &rt, u32 block) {
    if (block != 0u) put(rt, block + 4u, word(rt, block + 4u) + 1u);
}
// destination = source for two handle objects (block pointers at +4), as the original's inlined assignment does it: nothing happens for
// the same object; the old block is released, the new one shared. The store of the pointer happens even when it is null.
void assign_handle(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination == source) return;
    release_block(rt, ctx, word(rt, destination + 4u));
    const u32 block = word(rt, source + 4u);
    put(rt, destination + 4u, block);
    retain_block(rt, block);
}
void make_handle(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 count, u32 a, u32 b) {
    call(rt, ctx, kHandleMake, {destination, count, a, b});
}
void destroy_handle(Runtime &rt, AllegrexContext &ctx, u32 object) { call(rt, ctx, kHandleDestroy, {object}); }
void empty_handle(Runtime &rt, u32 object) {
    put(rt, object, kEmptyHandle);
    put(rt, object + 4u, 0u);
}

// 0x08B39B80 (a0 = result object, a1 = parser state, a2 = pointer to a status word): builds a handle for the status in *a2 (6, 7, 8 or 4 choose how),
// updates *a2 and returns the result object holding the handle. v0 = a0.
void func_08B39B80(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xF0u);
    const u32 result = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    const u32 status = ctx.gpr[6];
    const u32 current = frame.at(0xA8u);  // the handle being built
    call(rt, ctx, 0x08B398CCu, {current});
    if (word(rt, current + 4u) != 0u) {
        const u32 code = word(rt, status);
        if (code == 6u) {
            const u32 piece = frame.at(0xA0u), empty = frame.at(0x98u);
            empty_handle(rt, empty);
            make_handle(rt, ctx, piece, 3u, current, empty);
            assign_handle(rt, ctx, current, piece);
            destroy_handle(rt, ctx, piece);
            destroy_handle(rt, ctx, empty);
            put(rt, status, call(rt, ctx, 0x08B39148u, {state}));
        } else if (code == 7u) {
            const u32 empty = frame.at(0x80u), outer = frame.at(0x88u), piece = frame.at(0x90u);
            empty_handle(rt, empty);
            make_handle(rt, ctx, outer, 3u, current, empty);
            call(rt, ctx, 0x08B395ACu, {piece, state, current, outer});
            assign_handle(rt, ctx, current, piece);
            destroy_handle(rt, ctx, piece);
            destroy_handle(rt, ctx, outer);
            destroy_handle(rt, ctx, empty);
            put(rt, status, call(rt, ctx, 0x08B39148u, {state}));
        } else if (code == 8u) {
            const u32 first = frame.at(0x60u), second = frame.at(0x68u), outer = frame.at(0x70u), piece = frame.at(0x78u);
            empty_handle(rt, first);
            empty_handle(rt, second);
            make_handle(rt, ctx, outer, 5u, second, first);
            make_handle(rt, ctx, piece, 2u, outer, current);
            assign_handle(rt, ctx, current, piece);
            destroy_handle(rt, ctx, piece);
            destroy_handle(rt, ctx, outer);
            destroy_handle(rt, ctx, first);
            destroy_handle(rt, ctx, second);
            put(rt, status, call(rt, ctx, 0x08B39148u, {state}));
        } else if (code == 4u) {
            const u32 first = frame.at(0), count = frame.at(4u), held = frame.at(0xB0u);
            const u32 found = call(rt, ctx, 0x08B38B40u, {state, first, count});
            put(rt, status, found);
            if (found != 5u) {
                put(rt, status, call(rt, ctx, 0x08B388D4u, {0x08CB5620u}));
                put(rt, result, kEmptyHandle);
                put(rt, result + 4u, 0u);
                destroy_handle(rt, ctx, current);
                ctx.gpr[2] = result;
                return;
            }
            if (word(rt, count) == 0u) {
                const u32 empty = frame.at(0x58u);
                empty_handle(rt, empty);
                make_handle(rt, ctx, held, 3u, current, empty);
                destroy_handle(rt, ctx, empty);
            } else {
                empty_handle(rt, held);
            }
            // The first loop: from *first up to *count, each step folds the element into `held`.
            s32 index = static_cast<s32>(word(rt, first));
            if (index < static_cast<s32>(word(rt, count))) {
                do {
                    if (word(rt, held + 4u) == 0u) {
                        const u32 empty_a = frame.at(0x38u), empty_b = frame.at(0x40u), five = frame.at(0x48u), two = frame.at(0x50u);
                        put(rt, frame.at(0x44u), 0u);
                        put(rt, empty_b, kEmptyHandle);
                        put(rt, frame.at(0x3Cu), 0u);
                        put(rt, empty_a, kEmptyHandle);
                        make_handle(rt, ctx, five, 5u, empty_b, empty_a);
                        make_handle(rt, ctx, two, 2u, five, current);
                        assign_handle(rt, ctx, held, two);
                        destroy_handle(rt, ctx, two);
                        destroy_handle(rt, ctx, five);
                        destroy_handle(rt, ctx, empty_a);
                        destroy_handle(rt, ctx, empty_b);
                    } else {
                        const u32 empty_a = frame.at(0x10u), empty_b = frame.at(0x18u), five = frame.at(0x20u), two = frame.at(0x28u), one = frame.at(0x30u);
                        put(rt, frame.at(0x1Cu), 0u);
                        put(rt, empty_b, kEmptyHandle);
                        put(rt, frame.at(0x14u), 0u);
                        put(rt, empty_a, kEmptyHandle);
                        make_handle(rt, ctx, five, 5u, empty_b, empty_a);
                        make_handle(rt, ctx, two, 2u, five, current);
                        make_handle(rt, ctx, one, 1u, two, held);
                        assign_handle(rt, ctx, held, one);
                        destroy_handle(rt, ctx, one);
                        destroy_handle(rt, ctx, two);
                        destroy_handle(rt, ctx, five);
                        destroy_handle(rt, ctx, empty_a);
                        destroy_handle(rt, ctx, empty_b);
                    }
                    ++index;
                } while (index < static_cast<s32>(word(rt, count)));
            }
            // The second loop: *first more steps, each appends `current` to `held` (or starts it from `current`).
            if (static_cast<s32>(word(rt, first)) > 0) {
                const u32 one = frame.at(8u);
                s32 step = 0;
                do {
                    if (word(rt, held + 4u) != 0u) {
                        make_handle(rt, ctx, one, 1u, current, held);
                        assign_handle(rt, ctx, held, one);
                        destroy_handle(rt, ctx, one);
                    } else if (held != current) {
                        const u32 block = word(rt, current + 4u);
                        if (block != 0u) {
                            put(rt, held + 4u, block);
                            put(rt, block + 4u, word(rt, block + 4u) + 1u);
                        } else {
                            put(rt, held + 4u, block);
                        }
                    }
                    ++step;
                } while (step < static_cast<s32>(word(rt, first)));
            }
            assign_handle(rt, ctx, current, held);
            put(rt, status, call(rt, ctx, 0x08B39148u, {state}));
            destroy_handle(rt, ctx, held);
        }
    }
    // The common ending: the result object takes the block of `current`.
    {
        const u32 block = word(rt, current + 4u);
        put(rt, result, kHandleOwner);
        put(rt, result + 4u, block);
        retain_block(rt, block);
        put(rt, result, kEmptyHandle);
    }
    destroy_handle(rt, ctx, current);
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08B39B80
} // namespace gt::game

GT_DECOMP(0x08B39B80u, gt::game::big_08B39B80::func_08B39B80, gt::ReturnKind::Word);
