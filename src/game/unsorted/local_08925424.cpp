// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 alloc(Game &game, u32 size) { return static_cast<u32>(func_08B62344(game, size)); }
// An object of two words: the table of functions and a zero.
u32 vtable_object(Game &game, u32 vtable) {
    const u32 object = alloc(game, 8u);
    put(game, object, vtable);
    put(game, object + 4u, 0u);
    return object;
}

} // namespace

// Builds the object at self: clears its fields and the two sub-objects at +0x200 and +0x220, then creates the chain of builders
// and keeps some of them at +0x250..+0x280. Gives what the last builder returns.
GT_FUNCTION(0x08925424u, func_08925424, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 sub_a = self + 0x200u;
    const u32 sub_b = self + 0x220u;
    const u32 object_vtable = 0x08CC5E20u;
    const float fifty = 50.0f;

    func_08926D60(game, self);
    put(game, self, 0x08CC5DC8u);
    put(game, self + 0x248u, 0xFFFFFFFFu);
    put(game, self + 0x244u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put8(game, self + 0x24Cu + i, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);
    put(game, sub_a + 4u, 0u);
    put(game, sub_a + 8u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x214u, 0u);
    put(game, self + 0x210u, 0u);
    put_float(game, sub_a + 0x18u, fifty);
    put(game, sub_a + 0x1Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, sub_b, 0u);
    put(game, sub_b + 4u, 0u);
    put(game, sub_b + 8u, 0u);
    put(game, self + 0x22Cu, 0u);
    put(game, self + 0x234u, 0u);
    put(game, self + 0x230u, 0u);
    put_float(game, sub_b + 0x18u, fifty);
    put(game, sub_b + 0x1Cu, 0u);
    put_float(game, self + 0x1F8u, 33.0f);
    for (u32 i = 0u; i < 13u; ++i) put(game, self + 0x250u + 4u * i, 0u);
    put(game, self + 0x284u, 0u);

    // Chain of builders: each allocation is handed to the builder with the previous object.
    const u32 first_holder = vtable_object(game, object_vtable);
    const u32 first = alloc(game, 0x14u);
    func_0891FC34(game, first, first_holder, sub_a, self, 1u);
    const u32 second = alloc(game, 0x38u);
    func_08922B98(game, second, first, self);
    const u32 third = alloc(game, 0x2E8u);
    func_08924B30(game, third, second, self, 0u);
    const u32 fourth = alloc(game, 0x1D4u);
    func_08920E78(game, fourth, third, self, 0u);
    const u32 fifth = alloc(game, 0x10u);
    func_0891FC94(game, fifth, fourth, self);
    const u32 at_250 = alloc(game, 0x14u);
    func_08920218(game, at_250, fifth, self);
    put(game, self + 0x250u, at_250);

    const u32 sixth_holder = vtable_object(game, object_vtable);
    const u32 sixth = alloc(game, 0x14u);
    func_0891FC34(game, sixth, sixth_holder, sub_a, self, 7u);
    const u32 seventh = alloc(game, 0xF8u);
    func_08922CF8(game, seventh, sixth, self);
    const u32 eighth = alloc(game, 0x2E8u);
    func_08924B30(game, eighth, seventh, self, 1u);
    const u32 ninth = alloc(game, 0x1D4u);
    func_08920E78(game, ninth, eighth, self, 1u);
    const u32 tenth = alloc(game, 0x10u);
    func_0891FC94(game, tenth, ninth, self);
    const u32 at_254 = alloc(game, 0x14u);
    func_08922B04(game, at_254, tenth, self);
    put(game, self + 0x254u, at_254);

    const u32 root = alloc(game, 0x30u);
    func_089211D4(game, root, 0u, self);
    const u32 root_next = alloc(game, 0x10u);
    func_0891FC94(game, root_next, root, self);
    const u32 root_last = alloc(game, 0x14u);
    func_0891FC34(game, root_last, root_next, sub_a, self, 9u);
    const u32 at_25c = alloc(game, 0x10u);
    func_0891FCD8(game, at_25c, root_last, sub_a, self);
    put(game, self + 0x25Cu, at_25c);

    const u32 holder_260 = vtable_object(game, object_vtable);
    const u32 step_260 = alloc(game, 0x10u);
    func_0891FC94(game, step_260, holder_260, self);
    const u32 at_260 = alloc(game, 0x14u);
    func_0891FC34(game, at_260, step_260, sub_a, self, 0x25u);
    put(game, self + 0x260u, at_260);

    const u32 holder_264 = vtable_object(game, object_vtable);
    const u32 step_264 = alloc(game, 0x10u);
    func_0891FC94(game, step_264, holder_264, self);
    const u32 at_264 = alloc(game, 0x14u);
    func_0891FC34(game, at_264, step_264, sub_a, self, 0x25u);
    put(game, self + 0x264u, at_264);

    const u32 holder_268 = vtable_object(game, object_vtable);
    const u32 step_268 = alloc(game, 0x10u);
    func_0891FC94(game, step_268, holder_268, self);
    const u32 built_268 = alloc(game, 0x14u);
    func_0891FC34(game, built_268, step_268, sub_a, self, 0x25u);
    const u32 at_268 = alloc(game, 0x14u);
    func_08920218(game, at_268, built_268, self);
    put(game, self + 0x268u, at_268);

    const u32 holder_26c = vtable_object(game, object_vtable);
    const u32 at_26c = alloc(game, 0x14u);
    func_0891FC34(game, at_26c, holder_26c, sub_a, self, 0x27u);
    put(game, self + 0x26Cu, at_26c);

    const u32 holder_258 = vtable_object(game, object_vtable);
    const u32 step_258 = alloc(game, 0x14u);
    func_0891FC34(game, step_258, holder_258, sub_a, self, 7u);
    const u32 at_258 = alloc(game, 0x2E8u);
    func_08924B30(game, at_258, step_258, self, 2u);
    put(game, self + 0x258u, at_258);

    const u32 holder_278 = vtable_object(game, object_vtable);
    const u32 step_278 = alloc(game, 0xCu);
    func_0891FD28(game, step_278, holder_278, self);
    const u32 at_278 = alloc(game, 0x14u);
    func_0891FC34(game, at_278, step_278, sub_b, self, 0x27u);
    put(game, self + 0x278u, at_278);

    // Object 0x08CC5E40 with its own vtable; the 0x08CC5E60 object gets no zero word.
    const u32 holder_270 = vtable_object(game, 0x08CC5E40u);
    const u32 step_270 = alloc(game, 0x10u);
    func_0891FC94(game, step_270, holder_270, self);
    const u32 at_270 = alloc(game, 8u);
    func_08925FE4(game, at_270, step_270);
    put(game, at_270, 0x08CC5E60u);
    put(game, self + 0x270u, at_270);

    const u32 holder_280 = vtable_object(game, object_vtable);
    const u32 step_280 = alloc(game, 0x38u);
    func_089214F0(game, step_280, holder_280, self, 0u);
    const u32 at_280 = alloc(game, 0x2E8u);
    func_08924B30(game, at_280, step_280, self, 2u);
    put(game, self + 0x280u, at_280);

    const u32 holder_274 = vtable_object(game, object_vtable);
    const u32 at_274 = alloc(game, 0x38u);
    func_089214F0(game, at_274, holder_274, self, 0u);
    put(game, self + 0x274u, at_274);

    const u32 holder_27c = vtable_object(game, object_vtable);
    const u32 at_27c = alloc(game, 0x38u);
    const u32 left = func_089214F0(game, at_27c, holder_27c, self, 1u);
    put(game, self + 0x27Cu, at_27c);
    return left;
}

} // namespace gt::game
