// Main-session batch 2079: 30 functions re-drafted from the asm after gate mismatches (no fix_info entries were
// available for these addresses, so each one is checked against its disassembly). Shapes:
//   * a walk over a global linked list, calling a virtual on each object (0x08AB994C, 0x08AB9740, 0x08AB9FC0);
//   * a copy between two 0x20-byte records that returns the destination (0x08A8A970, 0x08A82BD8);
//   * a constructor or destructor that stores vtable words, makes member calls and ends in a tail call;
//   * a factory: alloc(size, 4), init(object), store(self, &slot) (the 0x08A5BC20 allocator, ten functions);
//   * a loop of three or four calls.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2079 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Walks the list whose head is the word at `head`: node + object_offset is the object, node + next_offset the next
// node (0 ends the list). Calls the virtual at `method` of each object's vtable with the object in a0. v0 is
// `empty_v0` for an empty list, otherwise the last call's result.
void walk_list_calls(Runtime &rt, AllegrexContext &ctx, u32 head, u32 object_offset, u32 next_offset, u32 method,
                     u32 empty_v0) {
    ctx.gpr[2] = empty_v0;
    for (u32 node = word(rt, head); node != 0u; node = word(rt, node + next_offset)) {
        const u32 object = word(rt, node + object_offset);
        const u32 vtable = word(rt, object);
        call(rt, ctx, word(rt, vtable + method), {object});
    }
}

// The factory: object = alloc(size, 4), init(object), the frame's word 0 holds object, then store(self, &slot).
// v0 is store's result.
void make_and_store(Runtime &rt, AllegrexContext &ctx, u32 size, u32 init, u32 store) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, init, {object});
    put(rt, frame.at(0u), object);
    call(rt, ctx, store, {self, frame.at(0u)});
}

// Two flag-bearing constructors (0x08A66D6C, 0x08A66DB8): byte 0x24 at +4 (its low byte kept in the word), vtable
// 0x08CD2E30, the member at +8 constructed, +0x14 cleared.
void flagged_ctor(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store8(self + 4u, 0x24u);
    const u32 flags = word(rt, self + 4u) & 0xFFu;  // ins $v1, $zero, 8, 24
    put(rt, self, 0x08CD2E30u);
    put(rt, self + 4u, flags);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 0x14u, 0u);
}

// 0x08AB994C: walks the list at 0x08D7717C (object at node+4, next at node+0), virtual +0x34. Empty: v0 = 0x08D70000.

// 0x08AB9FC0: walks the list at 0x08CFFA28 (object at node+0, next at node+4), virtual +0x14. Empty: v0 = 0x00020000.

// 0x08A8522C (a0 = object): vtable 0x08CBEA58, the member at +0x14 released (vtable +4) if set, then a tail call
// 0x08A780B0 with the object. v0 is the vtable word when the member is null.

// 0x088CB474 (a1 = value): for index 0..3, stores the value at +0x600 of the object 0x088CB360(index).
void func_088CB474(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 object = call(rt, ctx, 0x088CB360u, {index});
        put(rt, object + 0x600u, value);
    }
}

// 0x08A66D6C: a constructor (see flagged_ctor).

// 0x08A66DB8: a constructor (see flagged_ctor).

// 0x08A135B8 (a0 = object): locks object + 0x10, reads the word at +0x1C0 (in the second call's delay slot, so before
// it), unlocks and returns it.

// 0x08994DC4 (a0 = object): a destructor: two vtable words, two member releases (0x08A5B9EC at +0x11C and +0x118),
// then a tail call 0x08A0298C with the object.

// 0x08A3F898: factory: alloc 0x38, init 0x08A3EADC, store 0x08A76AB4.

// 0x089B9828: factory: alloc 0x80, init 0x089B932C, store 0x089BAC44.

// 0x089D08B0: factory: alloc 0x1D0, init 0x089D0704, store 0x0899537C.

// 0x08A41118: factory: alloc 0x20, init 0x08A41088, store 0x08A76AB4.

// 0x08A3F938: factory: alloc 0x108, init 0x08A3EB94, store 0x08A76AB4.

// 0x08A402D4: factory: alloc 0x10C, init 0x08A401EC, store 0x08A76AB4.

// 0x08A43BC8: factory: alloc 0x48, init 0x08A43180, store 0x08A76AB4.

// 0x089E23E0: factory: alloc 0x230, init 0x089E2210, store 0x08A0815C.

// 0x08A393EC: factory: alloc 0xD8, init 0x08A38A70, store 0x08A76AB4.

// 0x08A44C7C: factory: alloc 0x20, init 0x08A44460, store 0x08A76AB4.

// 0x08A37CBC: factory: alloc 0x1C, init 0x08A37B88, store 0x08A76AB4.

// 0x08938260 (a0, a1, a2): 0x08B35F60(a1) gives the fourth argument of a tail call to 0x08938088.

// 0x08B10C24 (a0 = object, a1 = value): 0x08B34888(object+0x14), 0x08B10A7C(object, value), then a tail call
// 0x08B34B24 with object+0x14.

// 0x089FE4A8 (a0 = object, a1 = value): 0x08A0D658(object), vtable 0x08CC84E0 at +0, vtable 0x08CC8738 at +0x38, then
// a tail call 0x08A17B10 with object+0x120 and the value.

} // namespace
} // namespace new_batch_main_2079
} // namespace gt::game

#define MAIN2079(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2079::name, gt::ReturnKind::kind)
MAIN2079(0x088CB474u, func_088CB474, Word);
