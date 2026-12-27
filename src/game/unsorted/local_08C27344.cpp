// Functions that share the helpers of this file.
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
    Frame frame(game, 0x40u);
    const u32 first_low = word(game, first);
    const u32 first_high = word(game, first + 4u);
    const u32 second_low = word(game, second);
    const u32 second_high = word(game, second + 4u);
    func_08A69B3C(game, frame.at(8u), text);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, frame.at(8u));
    put(game, object, table);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, self, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace

// Makes the paired object with table 0x08CD3F18 and gives it to `self`; `first` and `second` point at two words each.
GT_FUNCTION(0x08C27344u, func_08C27344, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> text, u32 first, u32 second)) {
    make_paired_object(game, self, text, first, second, 0x08CD3F18u);
}

// Makes the paired object with table 0x08CD3DB0 and gives it to `self`; `first` and `second` point at two words each.
GT_FUNCTION(0x08C27B50u, func_08C27B50, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> text, u32 first, u32 second)) {
    make_paired_object(game, self, text, first, second, 0x08CD3DB0u);
}

} // namespace gt::game
