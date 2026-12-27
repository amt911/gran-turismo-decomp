// Array: Adhoc's array class (initializer 0x297404: resize, push, pop, join, sort, ...). An array
// object keeps its elements in a std::vector of holders at +0x14 (begin) / +0x18 (end).
#include "gt/types/08A9.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

/*
#include "gt/functions/NONE.hpp"
*/
using namespace gt::game::natives;

} // namespace

// array.resize() -> element count; array.resize(n): truncate to n, or grow with nils.
// Arguments: result holder, self holder, argument count and argument array.
GT_FUNCTION(0x08A9B05Cu, Array_resize, Void, (Game &game, u32 result, Ptr<Object_0881E0AC_3> self, u32 argc, Ptr<u32> argv)) {
    constexpr u32 kElements = 0x14u;  // std::vector<holder>: begin, end, capacity
    Frame frame(game, 0x30u);
    if (argc == 0u) {
        const u32 array = frame.at(0x8u);
        func_08A98674(game, array, self);
        const Ptr<Object_08A9B05C_elements> elements = word(game, array) + kElements;  // NULL is not checked
        const auto count = static_cast<s32>(elements->f4 - elements->f0) >> 2;
        return_integer(game, result, frame.at(0xCu), static_cast<u32>(count));
        gt_core_holder_destroy(game, array);
        return;
    }
    if (argc != 1u) return;
    const u32 array = frame.at(0x4u);
    func_08A98674(game, array, self);
    const Ptr<Object_08A9B05C_elements_v2> elements = word(game, array) + kElements;
    const u32 wanted = to_int(game, *argv);
    const u32 nil = frame.at(0x0u);
    func_08A76AA0(game, nil);
    const u32 begin = elements->f0;
    const Ptr<u32> end = elements->f4;
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (wanted < size)
        func_08B85798(game, pointer_cast<Object_089E8408_current>(elements), begin + wanted * 4u, end);
    else
        func_08B85F30(game, pointer_cast<Object_089E8408_current>(elements), end, wanted - size, nil);
    gt_core_holder_destroy(game, nil);
    gt_core_holder_destroy(game, array);
}

} // namespace gt::game
