// Structured rewrites of functions from 08B05444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B05444 {

using namespace gt::game::structured;

} // namespace st_08B05444
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B05444;

// Converts the input record at `input` (float argument f12 is the scale) into two 64-bit values, through 0x08C45EA8 and
// the scratch record built by 0x08BBBECC, and writes them with 0x08C46508 to `out` and `out+0xC`; v0 is that last call's result.
GT_FUNCTION(0x08B057F0u, add_scaled_vector_pair, Void, (Game &game, Ptr<Object_08AFEC54_1> out, Ptr<Object_08B057F0_1> input, float scale)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    const u32 record = frame.at(0x10u);
    const u64 first = func_08C45EA8(game, input, scale);
    const Ptr<Vector3> first_low = static_cast<u32>(first);
    const u32 first_high = static_cast<u32>(first >> 32);
    bits(local_C) = first_high;
    put(game, frame.at(0x20u), first_low);
    put(game, frame.at(0x24u), first_high);
    put(game, frame.at(8u), first_low);
    scale_vector(game, record, first_low, &local_C);
    add_to_vector3(game, address_of(out->f0), record);
    const u64 second = func_08C45EA8(game, input + 0xCu, scale);
    const Ptr<Vector3> second_low = static_cast<u32>(second);
    const u32 second_high = static_cast<u32>(second >> 32);
    put(game, frame.at(4u), second_high);
    put(game, frame.at(0x20u), second_low);
    put(game, frame.at(0x24u), second_high);
    local_0 = second_low;
    scale_vector(game, record, second_low, frame.at(4u));
    add_to_vector3(game, address_of(out->fC), record);
}

} // namespace gt::game

