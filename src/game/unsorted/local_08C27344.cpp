// Functions that share the helpers of this file.
#include "gt/globals/08CD3.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a 0x24-byte object from `text` through a temporary at sp+8, sets its table and the two word pairs (`first` at +0x14,
// `second` at +0x1C), wraps it in a holder and hands that to `self`.
void make_paired_object(Game &game, u32 self, u32 text, u32 first, u32 second, u32 table) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    const u32 first_low = word(game, first);
    const u32 first_high = word(game, first + 4u);
    const u32 second_low = word(game, second);
    const u32 second_high = word(game, second + 4u);
    Symbol_from_text(game, &local_8, text);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, object, address_of(local_8));
    put(game, object, table);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    Symbol_release(game, &local_8.symbol);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace

// Makes the paired object with table 0x08CD3F18 and gives it to `self`; `first` and `second` point at two words each.
GT_FUNCTION(0x08C27344u, make_paired_object_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 first, u32 second)) {
    make_paired_object(game, self, text, first, second, methods_08CD3F18);
}

// Makes the paired object with table 0x08CD3DB0 and gives it to `self`; `first` and `second` point at two words each.
GT_FUNCTION(0x08C27B50u, make_paired_object_3, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 first, u32 second)) {
    make_paired_object(game, self, text, first, second, methods_08CD3DB0);
}

} // namespace gt::game
