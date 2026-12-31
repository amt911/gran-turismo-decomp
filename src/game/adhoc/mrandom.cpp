// MRandom: the Adhoc module scripts draw random numbers from (name: GT's own script registration,
// config/symbol_addrs.txt).
//
// MRandom::GetValue(result, argc, argv) with argc >= 2: argv[0], argv[1] are integers lo, hi.
//   - two arguments: lo + random_float(hi - lo), truncated;
//   - three or more: random_float_between(lo, hi, &state), truncated, where state is argv[2]'s
//     integer value (a seed the script supplies; the callee may advance it, the copy is discarded).
// The result is a new Adhoc integer object. Fewer than two arguments: the result is left alone.
// Integer -> float and float -> integer conversions are the FPU's (cvt.s.w, trunc.w.s).
// Harness: 10/10 cases to the menu, all two-argument draws; the seeded path has no case yet.
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using namespace gt::game::natives;

// MRandom: the Adhoc module scripts draw random numbers from (name: GT's own script registration,
// config/symbol_addrs.txt).
//
// MRandom::GetValue(result, argc, argv) with argc >= 2: argv[0], argv[1] are integers lo, hi.
//   - two arguments: lo + random_float(hi - lo), truncated;
//   - three or more: random_float_between(lo, hi, &state), truncated, where state is argv[2]'s
//     integer value (a seed the script supplies; the callee may advance it, the copy is discarded).
// The result is a new Adhoc integer object. Fewer than two arguments: the result is left alone.
// Integer -> float and float -> integer conversions are the FPU's (cvt.s.w, trunc.w.s).
// Harness: 10/10 cases to the menu, all two-argument draws; the seeded path has no case yet.

// The value of the integer object behind an argument. `holder` is in the frame of the caller.
u32 integer_argument(Game &game, u32 holder, u32 argument) {
    convert_to_integer_2(game, holder, argument);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A855E8(game, object);
    gt_core_holder_destroy(game, holder);
    return value;
}

} // namespace

// MRandom::GetValue: see above.
GT_FUNCTION(0x08A38170u, MRandom_GetValue, Void, (Game &game, u32 result, u32 argc, Ptr<Object_08A38170_2> argv)) {  // today: GetValue
    if (signed_of(argc) <= 1) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    const u32 lo = integer_argument(game, address_of(local_10), argv);
    const u32 hi = integer_argument(game, address_of(local_C), argv + 4u);
    if (argc == 2u) {
        const float span = static_cast<float>(signed_of(hi - lo));
        const float drawn = get_random_scaled_float(game, span) + static_cast<float>(signed_of(lo));
        return_integer(game, result, frame.at(0x8u), truncated_word(drawn));
        return;
    }
    const u32 seed = argv->seed;
    if (seed == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, state, 4u);
    state = to_int(game, seed);
    const float drawn = get_random_float_in_range(game, address_of(state), static_cast<float>(signed_of(lo)), static_cast<float>(signed_of(hi)));
    return_integer(game, result, frame.at(0x0u), truncated_word(drawn));
}

} // namespace gt::game
