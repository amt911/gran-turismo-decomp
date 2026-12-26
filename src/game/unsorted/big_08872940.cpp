// Big function 0x08872940 (a0 = a 3-float output, a1 = this): 0x0886B920(word(this + 8), 0x08C9F8A0, 0) looks an object
// up by name, and this's word +0x5C is a record whose word +0x10 (the kind) selects the output:
//   * kind 2 takes the three floats at this + 0x2C;
//   * kind 3 takes the same, then subtracts the vector at this + 0x20 (0x08B4AA68), normalizes the result with the
//     record's word +0x14 as the target length (0x08B4A720 squared length, sqrt, 0x08B4A5E8 scale) and adds the vector
//     at this + 0x20 back (0x08B4AA34);
//   * kind 0 or 1 asks the found object's virtual at +0x28 (object, sp, 0x08C9F8A4) and takes three floats from the
//     frame at +0x30; without an object (and every kind above 3) the output is zero.
// Last the record (read again) offset at +0x18 is added (0x08B4AA34(out, out, record + 0x18)). v0 = the output.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08872940 {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

} // namespace big_08872940
} // namespace gt::game

