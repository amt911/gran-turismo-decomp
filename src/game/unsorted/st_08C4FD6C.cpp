// Structured rewrites of functions from 08C4FD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4FD6C {

using namespace gt::game::structured;

namespace {

// A value below `limit` stays as it is; the others are moved up by `span`.
static u32 wrapped_r258(u32 value, u32 limit, u32 span) {
    return value < limit ? value : value + span;
}

// 0x08B1EF70(source)'s scale times `factor`, truncated as an unsigned integer the way the compiler does it.
static u32 scaled_to_unsigned_r258(float scale, u32 factor) {
    const float product = scale * static_cast<float>(factor);
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace

} // namespace st_08C4FD6C
} // namespace gt::game

