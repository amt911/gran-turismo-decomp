// Structured rewrites of functions from 08B50C18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50C18 {

using namespace gt::game::structured;

// Tail call to 0x08B50BF8 with a0 copied into a1 in the delay slot (a0 stays as it was).
void func_08B50C18(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B50BF8u, {argument(ctx, 0), argument(ctx, 0)});
}

// Tail call to 0x08B50C20 with a0 copied into a1 in the delay slot (a0 stays as it was).
void func_08B50C84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B50C20u, {argument(ctx, 0), argument(ctx, 0)});
}

// Tail call to 0x08B50C8C with a0 copied into a1 in the delay slot (a0 stays as it was).
void func_08B50D70(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B50C8Cu, {argument(ctx, 0), argument(ctx, 0)});
}

} // namespace st_08B50C18
} // namespace gt::game

GT_DECOMP(0x08B50C18u, gt::game::st_08B50C18::func_08B50C18, gt::ReturnKind::Word);
GT_DECOMP(0x08B50C84u, gt::game::st_08B50C18::func_08B50C84, gt::ReturnKind::Word);
GT_DECOMP(0x08B50D70u, gt::game::st_08B50C18::func_08B50D70, gt::ReturnKind::Word);
