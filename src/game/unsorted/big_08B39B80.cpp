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

} // namespace
} // namespace big_08B39B80
} // namespace gt::game

