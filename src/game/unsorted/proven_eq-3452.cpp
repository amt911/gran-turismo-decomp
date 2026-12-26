// New batch main-3452 (draft for the equivalence proof, tools.equiv). Phase A functions, structured C from tools.disasm.
// Every body keeps the original's calls (targets, argument registers, order), its memory writes and its v0 on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3452 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08A13E20 (a0 = object): block = 0x08A5BC20(0x7C0, 4); second = 0x08A12C54(block); the word `second` is stored at the frame's
// bottom and 0x089C15F4(object, sp) returns v0.

// 0x089BFD4C (a0 = object): *object = 0x08CCA568, +0x38 = 0x08CCA7A8; calls 0x08B28DC4(object + 0x2B0), 0x08A5B9EC(object + 0x264),
// 0x08A19DD4(object + 0x22C); tail call 0x089E2430(object).

// 0x0886A7B0 (a0 = object): sub = object + 0x4238; 0x0886BFC0(sub); word +0x4240 = 0x08CBF6E8; 0x0886D88C(sub); 0x08B28DC4(object + 0x4210);
// tail call 0x08875138(object + 8).

// 0x08B0D120 (no arguments): walks the list at 0x08D7734C; each item's virtual at +0x3C must answer nonzero for every item; v0 = 1 when
// all answer nonzero (or the list is empty), else the first 0 answer.

// 0x08B0D414 (no arguments): the same walk as 0x08B0D120 over the list at 0x08D7734C, with the virtual at +0x1C.

// 0x08A75AE0 (a0 = object): 0x08C24F04(word +0, word +4, sp); begin = word +0; end = word +8; when begin != 0, 0x08A5BC54(begin,
// (end - begin) rounded down to 4 (arithmetic shifts), 4). v0 = begin unless that call runs.

} // namespace
} // namespace new_batch_main_3452
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3452::name, gt::ReturnKind::kind)
