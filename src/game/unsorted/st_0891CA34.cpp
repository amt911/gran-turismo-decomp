// Structured rewrites of functions from 0891CA34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0891CA34 {

using namespace gt::game::structured;

namespace {

static void clear_record_463(Runtime &rt, AllegrexContext &ctx, u32 record) {
    call(rt, ctx, guest::memset, {record, 0u, 0x48u});
}

} // namespace

} // namespace st_0891CA34
} // namespace gt::game

