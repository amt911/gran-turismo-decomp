// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object from option: clears four words at +0xC, stores 0x08969244(option) at +0xC, then builds three member
// objects (0x08A7BFD0 with the literals 0x08C98400 / 08 / 10) into +0x10, +0x14 and +0x18 and marks +8 ready (1).
GT_FUNCTION(0x0880B184u, initialize_from_option, Void, (Game &game, Ptr<Object_0880B184> self, u32, Ptr<Object_0880B184_2> option)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    for (u32 i = 0u; i < 4u; ++i) self->fC[i] = 0u;
    GT_LOCAL(u32, name_holder, 0xCu);
    GT_LOCAL(u32, text, 0x10u);
    mWidget_holder_from(game, address_of(name_holder), option);
    const u32 first = name_holder;
    gt_core_holder_destroy(game, &name_holder);
    self->fC[0u] = first;
    // One entry: the literal lives in its own stack slot, and the member is stored before the literal is released.
    auto build = [&](Ptr<u32> literal, u32 string_address, u32 object, u32 member) {
        Symbol_from_text(game, pointer_cast<Object_08A69B3C>(literal), string_address);
        func_08969160(game, &text);
        lookup_named_value_by_key(game, object, address_of(text), literal);
        const u32 value = text;
        gt_core_holder_destroy(game, &text);
        put(game, self + member, value);
        Symbol_release(game, literal);
    };
    build(&local_8, text_08C98400, first, 0x10u);
    const u32 second = self->fC[1u];
    build(&local_4, text_08C98408, second, 0x14u);
    build(&local_0, text_08C98410, second, 0x18u);
    self->is_enabled = 1u;
}

} // namespace gt::game
