// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// The shared body of func_088FDB9C / func_088FDC78 -> a float of a block tagged 'Gcif' (big-endian at +0): -1.0 unless the
// tag matches and index < func_088FDA60(block); otherwise the byte-swapped word at +field of func_088FDA84(block, index).
float tagged_float(Game &game, u32 block, u32 index, u32 field) {
    constexpr u32 kTag = 0x47636966u;
    if (__builtin_bswap32(word(game, block)) != kTag) {
        return -1.0f;
    }
    Frame frame(game, 0x10u);
    const u32 count = func_088FDA60(game, block);
    if (!(signed_of(index) < signed_of(count))) {
        return -1.0f;
    }
    const u32 entry = func_088FDA84(game, block, index);
    return std::bit_cast<float>(__builtin_bswap32(word(game, entry + field)));
}

} // namespace

// func_088FDB9C(block, index) -> tagged_float over +4.
GT_FUNCTION(0x088FDB9Cu, func_088FDB9C, Float, (Game &game, Ptr<Object_088FD9AC> block, u32 index)) {
    return tagged_float(game, block, index, 4u);
}

// func_088FDC78(block, index) -> tagged_float over +0.
GT_FUNCTION(0x088FDC78u, func_088FDC78, Float, (Game &game, Ptr<Object_088FD9AC> block, u32 index)) {
    return tagged_float(game, block, index, 0u);
}

} // namespace gt::game
