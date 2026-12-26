// Structured rewrites of functions from 08B65728 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B65728 {

using namespace gt::game::structured;

namespace {

// The ios part of a stream (its virtual base): the offset is stored at table - 0xC.
static u32 ios_of_r3091(Runtime &rt, u32 stream) { return stream + word(rt, word(rt, stream) - 0xCu); }

} // namespace

} // namespace st_08B65728
} // namespace gt::game

