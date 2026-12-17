// Big function 0x08C49F74 (a0 = first, a1 = last, a2 = destination): the uninitialized-copy of 0xF0-byte records,
// [first, last) onto the destination, one record per step; a null destination skips the copy but still advances (the
// original copies through lwl/lwr, so the records need not be aligned). Returns the destination past the last record.
// Fixed against the asm and verified with hand-built corpus cases (config/synth_corpus/08C49F74.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08C49F74 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kRecordBytes = 0xF0u;

void func_08C49F74(Runtime &rt, AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 target = ctx.gpr[6];
    if (source != last) {
        do {
            if (target != 0u) {
                for (u32 offset = 0u; offset < kRecordBytes; ++offset) {
                    rt.memory().store8(target + offset, static_cast<std::uint8_t>(rt.memory().load8(source + offset)));
                }
            }
            source += kRecordBytes;
            target += kRecordBytes;
        } while (source != last);
    }
    ctx.gpr[2] = target;
}

} // namespace
} // namespace big_08C49F74
} // namespace gt::game

GT_DECOMP(0x08C49F74u, gt::game::big_08C49F74::func_08C49F74, gt::ReturnKind::Word);
