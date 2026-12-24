// New batch 192 (main session): script-attribute accessors, convert-and-assign members and two destructors that no route
// reaches, written as structured C from `tools/disasm` and meant for verification by synthetic cases. The input shapes
// the generator needs are listed per address in /tmp/claude-1000/shapes_main192.txt (format: config/synth_shapes.txt).
//  - 0x088530C4..0x08853AEC: eleven unsigned-halfword script attributes (one accessor each): a0 = the text, a2 = 0 to
//    read and > 0 to write, a3 = a pointer to the holder of the object the attribute belongs to; the same shape as
//    batch 20's attribute accessors;
//  - 0x0884A07C..0x0884B8C0: eight members of one class's convert-and-assign family: a2 > 0 converts and assigns,
//    a2 <= 0 reads the value into the caller's text;
//  - 0x089D05FC / 0x08A9DFEC: destructors that release their members, then their allocator blocks;
//  - 0x08AEED10: pushes a seven-word record into the ring buffer at 0x08D41AD0 under its semaphore.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_192_p28 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee-saved registers a function keeps values in: stored into its frame where its prologue stores them (a callee
// can read the stack below its caller's frame), given back when it returns.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    ~Saved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- the attribute accessor family (0x088530C4 .. 0x08853AEC) --------------------------------------------------


// --- the convert-and-assign family (0x0884A07C .. 0x0884B8C0) -------------------------------------------------


// --- the destructors ------------------------------------------------------------------------------------------
// 0x089D05FC (a0 = this): stores the two vtables (0 and +0x38), releases the four handles at +0x188..+0x17C, then walks the
// two 0xC-byte elements at +0x16C and +0x160 downwards from end (+0x178) to begin (+0x160) releasing each one's block,
// releases +0x154, then the block at +0x150 (unless it is the empty sentinel 0x08D74FD0) and finally 0x08995714(this).

// A guest call of 0x08A9DFEC: besides v0, the v1 and a1 the callee leaves stay in the context, as after the original's
// `jal` (the function never writes v1 again on its way out, and later callees see both registers).
void call_keeping(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
}

} // namespace
} // namespace new_batch_main_192_p28
} // namespace gt::game

#define NEW192(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_192_p28::name, gt::ReturnKind::kind)
