// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Copies the section's fields from `buffer` to `out` (+0xE / +0x10 with 0x7C added; +0x1A / +0x1B plus source+0x15E); when
// get_front_tire_category(source) / get_rear_tire_category(source) answer 6..10, bytes +0x18 / +0x19 also go to out+0x1E2 / +0x1E4,
// respectively out+0x1E3 / +0x1E5.
GT_FUNCTION(0x0892DC20u, copy_record_fields_2, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, Ptr<Object_0892DC20_2> buffer)) {
    GT_FRAME(0x10u);
    out->f22 = buffer->f14;
    out->f2A = buffer->fE + 0x7Cu;
    out->f2B = buffer->f10 + 0x7Cu;
    out->f1A = buffer->f4;
    out->f20 = buffer->f6;
    out->f24 = buffer->f15;
    out->f27 = buffer->f16;
    out->f10 = buffer->f0;
    out->f1A = buffer->f4;
    out->f20 = buffer->f6;
    out->f3A = buffer->f6;
    out->f27 = buffer->f16;
    out->f10 = buffer->f0;
    out->f2 = buffer->f17;
    out->f38 = buffer->f1A + u8_at(game, source + 0x15Eu);
    out->f39 = buffer->f1B + u8_at(game, source + 0x15Eu);
    if (get_front_tire_category(game, source) - 6u < 5u) {
        out->f1E2 = buffer->f18;
        out->f1E4 = buffer->f19;
    }
    if (get_rear_tire_category(game, source) - 6u < 5u) {
        out->f1E3 = buffer->f18;
        out->f1E5 = buffer->f19;
    }
}

} // namespace gt::game
