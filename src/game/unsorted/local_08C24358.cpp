// Functions that share the helpers of this file.
#include "gt/globals/08CD3.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- a freshly allocated 0x24-byte object (allocator 0x08A5BC20, constructor 0x08A80214(object, a1)), with the vtable `vtable`
// and the two word pairs at a2 / a3 stored at +0x14/+0x18 and +0x1C/+0x20, is put in a frame slot, handed to 0x08A5D414 and
// 0x08A7C5C8(a0, slot copy) and the copy released with 0x08A5B9EC.
void new_registered_object(Game &game, u32 holder, u32 argument_value, u32 first_pair, u32 second_pair, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 second_low = word(game, second_pair);
    const u32 first_low = word(game, first_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, object, argument_value);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, holder, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace

GT_FUNCTION(0x08C24358u, func_08C24358, Void, (Game &game, Ptr<Object_08808D54> holder, u32 argument_value, Ptr<Object_08C24358_2> first_pair, Ptr<Object_08C24358_3> second_pair)) {
    new_registered_object(game, holder, argument_value, first_pair, second_pair, methods_08CD36E0);
}

} // namespace gt::game
