// Synthetic decompiled file (made up, not game code): two registered functions, one calling the other directly,
// and an unregistered helper. Used by test_equiv_cli.py.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include <cstdint>
namespace gt::game::fixture_reduce {
namespace {
std::uint32_t twice(std::uint32_t value) {
    return value + value;  // helper body: kept
}
}  // namespace
void func_0B00B000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const char *text = "a } inside a string";  // B body marker
    (void)text;
    (void)rt;
    ctx.gpr[2] = twice(ctx.gpr[4]);
}
void func_0B00A000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[4] = twice(ctx.gpr[4]);
    func_0B00B000(rt, ctx);  /* A calls B directly { */
}
}  // namespace gt::game::fixture_reduce
#define FIXR(address, name, kind) \
    GT_DECOMP(address, gt::game::fixture_reduce::name, gt::ReturnKind::kind)
FIXR(0x0B00A000u, func_0B00A000, Word);
FIXR(0x0B00B000u, func_0B00B000, Word);
GT_DECOMP(0x0B00C000u, gt::core::named_thing, gt::ReturnKind::Void);
