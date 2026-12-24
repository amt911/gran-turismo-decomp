// Structured rewrites of functions from 089FC8B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FC8B0 {

using namespace gt::game::structured;

// Tails into 0x089FC7D0 with the global pointer at 0x08CF5B5C; v0 holds 0x08CF0000 on entry.
void func_089FC8B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FC7D0u, {word(rt, 0x08CF5B5Cu)});
}

// Tails into 0x089FC944 with the constants 1 and 0xFFFF.
void func_089FCA04(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FC944u, {1u, 0xFFFFu});
}

// Tails into 0x089FD1BC with the global pointer at 0x08CF5B88; v0 holds 0x08CF0000 on entry.
void func_089FD2B4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FD1BCu, {word(rt, 0x08CF5B88u)});
}

// Creates an object with 0x08C0ECFC and, unless its field at +0x14 is set, forwards the call to 0x089BCC58 with the self pointer.
void func_089FD3F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C0ECFCu);
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089BCC58u, {self});
}

// Tails into 0x089FD9E8 with the constants 1 and 0xFFFF.
void func_089FDA38(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FD9E8u, {1u, 0xFFFFu});
}

// Tails into 0x089FDE5C with the global pointer at 0x08CF5BBC; v0 holds 0x08CF0000 on entry.
void func_089FDF74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FDE5Cu, {word(rt, 0x08CF5BBCu)});
}

// Tails into 0x089FDFF0 with the constants 1 and 0xFFFF.
void func_089FE040(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FDFF0u, {1u, 0xFFFFu});
}

// Tails into 0x089FE04C with the global pointer at 0x08CF5BD8; v0 holds 0x08CF0000 on entry.
void func_089FE114(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FE04Cu, {word(rt, 0x08CF5BD8u)});
}

// Tails into 0x089FE61C with the constants 1 and 0xFFFF.
void func_089FE710(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FE61Cu, {1u, 0xFFFFu});
}

// Constructor: installs the vtables 0x08CC8738 at +0x38 and 0x08CC84E0 at +0, then calls the base constructor 0x08A0DD40(self).
void func_089FE990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x38u, 0x08CC8738u);
    put(rt, self, 0x08CC84E0u);
    tail_call(ctx, 0x08A0DD40u, {self});
}

// Constructor: installs the vtables 0x08CC8738 at +0x38 and 0x08CC84E0 at +0, then calls the base constructor 0x08A0DD40(self).
void func_089FE9AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x38u, 0x08CC8738u);
    put(rt, self, 0x08CC84E0u);
    tail_call(ctx, 0x08A0DD40u, {self});
}

// Tails into 0x089FEA10 with the global pointer at 0x08CF5C08; v0 holds 0x08CF0000 on entry.
void func_089FEAD8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FEA10u, {word(rt, 0x08CF5C08u)});
}

} // namespace st_089FC8B0
} // namespace gt::game

GT_DECOMP(0x089FC8B0u, gt::game::st_089FC8B0::func_089FC8B0, gt::ReturnKind::Word);
GT_DECOMP(0x089FCA04u, gt::game::st_089FC8B0::func_089FCA04, gt::ReturnKind::Word);
GT_DECOMP(0x089FD2B4u, gt::game::st_089FC8B0::func_089FD2B4, gt::ReturnKind::Word);
GT_DECOMP(0x089FD3F4u, gt::game::st_089FC8B0::func_089FD3F4, gt::ReturnKind::Word);
GT_DECOMP(0x089FDA38u, gt::game::st_089FC8B0::func_089FDA38, gt::ReturnKind::Word);
GT_DECOMP(0x089FDF74u, gt::game::st_089FC8B0::func_089FDF74, gt::ReturnKind::Word);
GT_DECOMP(0x089FE040u, gt::game::st_089FC8B0::func_089FE040, gt::ReturnKind::Word);
GT_DECOMP(0x089FE114u, gt::game::st_089FC8B0::func_089FE114, gt::ReturnKind::Word);
GT_DECOMP(0x089FE710u, gt::game::st_089FC8B0::func_089FE710, gt::ReturnKind::Word);
GT_DECOMP(0x089FE990u, gt::game::st_089FC8B0::func_089FE990, gt::ReturnKind::Word);
GT_DECOMP(0x089FE9ACu, gt::game::st_089FC8B0::func_089FE9AC, gt::ReturnKind::Word);
GT_DECOMP(0x089FEAD8u, gt::game::st_089FC8B0::func_089FEAD8, gt::ReturnKind::Word);
