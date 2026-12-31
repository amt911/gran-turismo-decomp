#include "own_functions.hpp"

#include "decomp_registry.hpp"
#include "psprecomp/common.hpp"

#include <unordered_map>

namespace gt {
namespace {

struct Import {
    std::uint32_t slot;  // of the runtime's table of answers already found
    psprecomp::PspImport names;
};
std::unordered_map<std::uint32_t, Import> g_imports;

void import_stub(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const auto caller = psprecomp::capture_runtime_execution_context();
    const std::uint32_t at = ctx.pc, return_address = ctx.gpr[31];
    const Import &import = g_imports.at(at);
    rt.invoke_import_cached(import.slot, import.names.library, import.names.nid, ctx);
    // The answer may have changed the turn or gone on somewhere else: then the return is not this stub's.
    if (!rt.stopped() && psprecomp::runtime_execution_context_matches(caller) && ctx.pc == at) ctx.pc = return_address;
}

void not_installed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.stop("no function of ours is installed at " + psprecomp::hex32(ctx.pc) + ", called from " + psprecomp::hex32(ctx.gpr[31]) +
            ": this build has no recompiled code");
}

} // namespace

void register_own_functions(psprecomp::Runtime &runtime, std::span<const psprecomp::PspImport> imports) {
    for (const DecompiledFunction &function : decompiled_functions()) runtime.register_function(function.address, &not_installed, function.name);
    g_imports.clear();
    for (std::uint32_t slot = 0u; slot < imports.size(); ++slot) {
        g_imports.emplace(imports[slot].stub_address, Import{slot, imports[slot]});
        runtime.register_function(imports[slot].stub_address, &import_stub, imports[slot].library);
    }
}

} // namespace gt
