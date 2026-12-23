// Structured rewrites of functions from 08B5B3E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5B3E4 {

using namespace gt::game::structured;

namespace {

// The throw pilots of this batch: each builds a string from a0 into a local {ptr, byte} holder, allocates an 8-byte exception,
// runs its class constructor (exception, string), drops the string's reference and throws the exception (never returns).
[[maybe_unused]] static void throw_from_string_423(Runtime &rt, AllegrexContext &ctx, u32 construct, u32 throw_returns, u32 type_info,
                                  u32 destructor) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = argument(ctx, 0);
    const u32 string = frame.at(4u);
    call(rt, ctx, 0x08C74A68u, {string, text, frame.at(1u)});
    const u32 exception = call(rt, ctx, 0x08B61E98u, {8u});
    call(rt, ctx, construct, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    if (rep != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08C74884u, {rep, frame.at(0u)});
        }
    }
    gt::throw_call(frame, ctx, 0x08B62498u, throw_returns, {exception, type_info, destructor});
}

} // namespace

// Sets the vtable word at self (a0) to 0x08CDAE40. The node behind self (link word at +4, less 0xC) is unlinked when it is
// not the list head 0x08D77498: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08C74884(node, sp). Then
// 0x08B640F4(self) and 0x08B64654(self) run; v0 is the last call's.
void func_08B5B3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAE40u);
    if (node != 0x08D77498u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08C74884u, {node, frame.at(0u)});
    }
    call(rt, ctx, 0x08B640F4u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// Static constructor forwarding to 0x08B61B90(0x08D6E118, 0x08C95D4C, 0) with a tail call.
void func_08B5C218(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B61B90u, {0x08D6E118u, 0x08C95D4Cu, 0u});
}

} // namespace st_08B5B3E4
} // namespace gt::game

GT_DECOMP(0x08B5B3E4u, gt::game::st_08B5B3E4::func_08B5B3E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C218u, gt::game::st_08B5B3E4::func_08B5C218, gt::ReturnKind::Word);
