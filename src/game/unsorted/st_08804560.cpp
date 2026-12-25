// Structured rewrites of functions from 08804560 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08804560 {

using namespace gt::game::structured;

// Calls 0x0880451C with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804560(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880451Cu, {1u, 0xFFFFu});
}

// Calls 0x0880451C with the constants 0 and 0xFFFF; takes no arguments of its own.
void func_0880456C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880451Cu, {0u, 0xFFFFu});
}

// Calls 0x08804578 with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804610(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804578u, {1u, 0xFFFFu});
}

// Calls 0x08804578 with the constants 0 and 0xFFFF; takes no arguments of its own.
void func_0880461C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804578u, {0u, 0xFFFFu});
}

// Calls 0x088046AC with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804BF4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088046ACu, {1u, 0xFFFFu});
}

// Calls 0x088046AC with the constants 0 and 0xFFFF; takes no arguments of its own.
void func_08804C00(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088046ACu, {0u, 0xFFFFu});
}

// Calls 0x08804C0C with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804E34(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804C0Cu, {1u, 0xFFFFu});
}

// Calls 0x08804C0C with the constants 0 and 0xFFFF; takes no arguments of its own.
void func_08804E40(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804C0Cu, {0u, 0xFFFFu});
}

// Calls 0x08804E4C with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804F88(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804E4Cu, {1u, 0xFFFFu});
}

// Calls 0x08804E4C with the constants 0 and 0xFFFF; takes no arguments of its own.
void func_08804F94(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804E4Cu, {0u, 0xFFFFu});
}

// Calls 0x08804FA0 with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08804FDC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804FA0u, {1u, 0xFFFFu});
}

// Calls 0x08804FE8 with the constants 1 and 0xFFFF; takes no arguments of its own.
void func_08805028(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08804FE8u, {1u, 0xFFFFu});
}

} // namespace st_08804560
} // namespace gt::game

GT_DECOMP(0x08804560u, gt::game::st_08804560::func_08804560, gt::ReturnKind::Word);
GT_DECOMP(0x0880456Cu, gt::game::st_08804560::func_0880456C, gt::ReturnKind::Word);
GT_DECOMP(0x08804610u, gt::game::st_08804560::func_08804610, gt::ReturnKind::Word);
GT_DECOMP(0x0880461Cu, gt::game::st_08804560::func_0880461C, gt::ReturnKind::Word);
GT_DECOMP(0x08804BF4u, gt::game::st_08804560::func_08804BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08804C00u, gt::game::st_08804560::func_08804C00, gt::ReturnKind::Word);
GT_DECOMP(0x08804E34u, gt::game::st_08804560::func_08804E34, gt::ReturnKind::Word);
GT_DECOMP(0x08804E40u, gt::game::st_08804560::func_08804E40, gt::ReturnKind::Word);
GT_DECOMP(0x08804F88u, gt::game::st_08804560::func_08804F88, gt::ReturnKind::Word);
GT_DECOMP(0x08804F94u, gt::game::st_08804560::func_08804F94, gt::ReturnKind::Word);
GT_DECOMP(0x08804FDCu, gt::game::st_08804560::func_08804FDC, gt::ReturnKind::Word);
GT_DECOMP(0x08805028u, gt::game::st_08804560::func_08805028, gt::ReturnKind::Word);
