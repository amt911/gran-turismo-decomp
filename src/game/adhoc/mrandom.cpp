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
    func_08A85940(game, holder, argument);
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
    Frame frame(game, 0x40u);
    const u32 lo = integer_argument(game, frame.at(0x10u), argv);
    const u32 hi = integer_argument(game, frame.at(0xCu), argv + 4u);
    if (argc == 2u) {
        const float span = static_cast<float>(signed_of(hi - lo));
        const float drawn = func_08B1ECFC(game, span) + static_cast<float>(signed_of(lo));
        return_integer(game, result, frame.at(0x8u), truncated_word(drawn));
        return;
    }
    const u32 seed = argv->f8;
    if (seed == 0u) gt_core_null_object_check(game);
    const u32 state = frame.at(0x4u);
    put(game, state, to_int(game, seed));
    const float drawn = func_08BB9130(game, state, static_cast<float>(signed_of(lo)), static_cast<float>(signed_of(hi)));
    return_integer(game, result, frame.at(0x0u), truncated_word(drawn));
}

} // namespace gt::game
