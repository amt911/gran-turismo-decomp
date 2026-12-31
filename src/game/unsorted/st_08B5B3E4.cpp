// Structured rewrites of functions from 08B5B3E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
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
    if (rep != &g_empty_string_rep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08C74884u, {rep, frame.at(0u)});
        }
    }
    gt::throw_call(frame, ctx, 0x08B62498u, throw_returns, {exception, type_info, destructor});
}

} // namespace

} // namespace st_08B5B3E4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B5B3E4;

// Sets the vtable word at self (a0) to 0x08CDAE40. The node behind self (link word at +4, less 0xC) is unlinked when it is
// not the list head 0x08D77498: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08C74884(node, sp). Then
// 0x08B640F4(self) and 0x08B64654(self) run; v0 is the last call's.
GT_FUNCTION(0x08B5B3E4u, IosFailure_destroy_and_free, Void, (Game &game, Ptr<Object_08B5B3DC> self)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = self->message;
    const u32 node = link - 0xCu;
    self->method_table = methods_08CDAE40;
    if (node != &g_empty_string_rep && static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, node);
    }
    func_08B640F4(game, address_of(self->method_table));
    operator_delete(game, self);
}

// Static constructor forwarding to 0x08B61B90(0x08D6E118, 0x08C95D4C, 0) with a tail call.
GT_FUNCTION(0x08B5C218u, func_08B5C218, Word, (Game &game)) {
    return func_08B61B90(game, &g_lazy_word, data_08C95D4C);
}

} // namespace gt::game
