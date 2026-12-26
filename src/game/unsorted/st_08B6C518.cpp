// Structured rewrites of functions from 08B6C518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6C518 {

using namespace gt::game::structured;

namespace {

static u64 load_double_zr918(Runtime &rt, u32 address) {
    const u32 low = word(rt, address);
    const u32 high = word(rt, address + 4u);
    return static_cast<u64>(high) << 32 | low;
}
static void store_double_zr918(Runtime &rt, u32 address, u64 value) {
    put(rt, address, static_cast<u32>(value));
    put(rt, address + 4u, static_cast<u32>(value >> 32));
}

} // namespace

} // namespace st_08B6C518
} // namespace gt::game

