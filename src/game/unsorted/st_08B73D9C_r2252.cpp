// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r2252 {

using namespace gt::game::structured;

namespace {

// A register the original leaves changed: it runs on into the next function without restoring it, or a callee saves it.
static u32 &kept_register_r2252(AllegrexContext &ctx, unsigned number) { return ctx.gpr[number]; }

} // namespace

} // namespace st_08B73D9C_r2252
} // namespace gt::game

