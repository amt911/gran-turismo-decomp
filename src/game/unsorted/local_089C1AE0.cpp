// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// When the object at self+0x78 exists: gets two floats from it, builds the transform, applies self+0x90/0x94 with those
// two floats (factor self+0xA0) and finishes with 0x089C1AD4.
GT_FUNCTION(0x089C1AE0u, func_089C1AE0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    const u32 object = word(game, self + 0x78u);
    if (object == 0u) return;
    func_0896A35C(game, object, 0u, 0u, first, second);
    func_089C172C(game, self, word(game, self + 0x78u));
    const float offset_y = float_at(game, self + 0x94u);
    const float offset_x = float_at(game, self + 0x90u);
    const float factor = float_at(game, self + 0xA0u);
    put_float(game, frame.at(0x14u), offset_y);
    put_float(game, frame.at(0x10u), offset_x);
    put_float(game, frame.at(0x1Cu), float_at(game, second));
    put_float(game, frame.at(0x18u), float_at(game, first));
    func_089C19E8(game, self, frame.at(0x10u), factor);
    func_089C1AD4(game, self);
}

// Builds three temporaries (two strings, the second from `text`) and stores the pair returned by 0x08C35350 for self+0x24 in
// the structure on the stack.
GT_FUNCTION(0x08AAE678u, func_08AAE678, Void, (Game &game, u32 self, u32 context, u32 text)) {
    Frame frame(game, 0x40u);
    const u32 first = frame.at(0x8u);
    const u32 second = frame.at(0xCu);
    func_08A6972C(game, first, context);
    func_08AAE214(game, second, text);
    const u64 found = func_08C35350(game, self + 0x24u, first);
    const u32 low = static_cast<u32>(found);
    put(game, frame.at(0x14u), static_cast<u32>(found >> 32));
    put(game, frame.at(0x0u), low);
    put8(game, frame.at(0x4u), u8_at(game, frame.at(0x14u)));
    put(game, frame.at(0x10u), low);
    gt_core_holder_destroy(game, second);
    func_08A69D68(game, first);
}

} // namespace gt::game
