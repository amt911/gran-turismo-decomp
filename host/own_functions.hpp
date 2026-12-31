// The game without recompiled code: what the dispatcher finds at an address is a function of ours or an import, never code that the
// recompiler generated. Built with -DGT_RECOMPILED=OFF; plan docs/superpowers/plans/2026-12-31-without-recompiled-code.md.
#pragma once

#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"

#include <span>

namespace gt {

// The place of each registered function (install_decompiled puts the function itself there) and the import stubs, which the game also
// calls through pointers. What nobody wrote, or GT_DECOMP_ONLY leaves out, stops the run and says its address and who called it.
void register_own_functions(psprecomp::Runtime &runtime, std::span<const psprecomp::PspImport> imports);

} // namespace gt
