// Synthetic code in the recompiler's style (made up, not game code): the context and memory helpers the generated
// units call, compiled against the verification headers. Used by test_equiv_headers.py.
#include "psprecomp/runtime.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
void original_0B000000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &aot_mem = rt.memory();
    ctx.set_fpu_condition(!(std::isnan(ctx.fpr[2]) || std::isnan(ctx.fpr[0])) && ctx.fpr[2] < ctx.fpr[0]);
    if (ctx.fpu_condition()) {
        ctx.fpr[1] = std::bit_cast<float>(ctx.fpu_float_to_word_ct<1u>(ctx.fpr[0]));
    }
    ctx.gpr[4] = (rt.memory().aot_load_word_left(ctx.gpr[2] + static_cast<std::uint32_t>(3), ctx.gpr[4]));
    rt.memory().aot_store_word_right(ctx.gpr[16] + static_cast<std::uint32_t>(0), ctx.gpr[4]);
    aot_mem.aot_store32(ctx.gpr[29] + static_cast<std::uint32_t>(4), ctx.gpr[4]);
}
