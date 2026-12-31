// Unit tests for host/own_functions.hpp: what the dispatcher finds in the game without recompiled code.
#include "own_functions.hpp"

#include "decomp_registry.hpp"

#include <cstdio>
#include <string>
#include <vector>

namespace {
int failures = 0;
void check(bool ok, const std::string &what) {
    if (!ok) std::fprintf(stderr, "FAIL: %s\n", what.c_str()), ++failures;
}
void ours(psprecomp::Runtime &, psprecomp::AllegrexContext &) {}
std::vector<gt::DecompiledFunction> written{{0x08900000u, "func_08900000", &ours, gt::ReturnKind::Void}};

psprecomp::AllegrexContext call(psprecomp::Runtime &rt, std::uint32_t address) {
    psprecomp::AllegrexContext ctx;
    ctx.pc = address;
    ctx.gpr[31] = 0x08900444u;
    rt.function_at(address)(rt, ctx);
    return ctx;
}
} // namespace

std::vector<gt::DecompiledFunction> &gt::decompiled_functions() { return written; }

int main() {
    const std::vector<psprecomp::PspImport> imports{{"sceFirst", 0x11u, 0x08C7A7F8u}, {"sceSecond", 0x22u, 0x08C7A800u}};
    {
        psprecomp::Runtime rt(32u * 1024u * 1024u);
        unsigned first = 0u, second = 0u;
        rt.register_hle("sceFirst", 0x11u, [&](psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++first; ctx.gpr[2] = 7u; });
        rt.register_hle("sceSecond", 0x22u, [&](psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++second; ctx.pc = 0x08900888u; });
        gt::register_own_functions(rt, imports);
        const auto answered = call(rt, 0x08C7A7F8u);
        check(first == 1u && second == 0u && answered.gpr[2] == 7u, "the import of that address answers");
        check(answered.pc == 0x08900444u, "and goes back to who called it");
        check(call(rt, 0x08C7A800u).pc == 0x08900888u && second == 1u, "an import that goes on somewhere else is let go there");
        check(rt.function_at(0x08900004u) == nullptr && !rt.stopped(), "nothing at an address that is not a function");
    }
    {
        psprecomp::Runtime rt(32u * 1024u * 1024u);
        gt::register_own_functions(rt, imports);
        check(rt.function_at(0x08900000u) != nullptr && rt.function_at(0x08900000u) != &ours, "a place for a registered function");
        call(rt, 0x08900000u);
        check(rt.stopped() && rt.stop_reason().find("0x08900000") != std::string::npos && rt.stop_reason().find("0x08900444") != std::string::npos,
              "a function that was not installed stops the run with its address and who called it: " + rt.stop_reason());
    }
    if (failures == 0) std::puts("own_functions: ok");
    return failures == 0 ? 0 : 1;
}
