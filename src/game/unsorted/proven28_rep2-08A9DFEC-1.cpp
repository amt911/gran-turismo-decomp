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

// 0x08AEED10 (a0, a1, a2, a3, t0, t1, t2): under the semaphore at global +0x4F4 (locked with (sema, 1, 0)) the seven
// arguments are stored at entry `global +0x500 + (index << 5)` of a 32-byte record ring whose length is the word at +0x504,
// with a zero closing word; the index (+0x508) wraps, the counter at +0x510 is bumped, the semaphore at +0x4F8 is signalled
// and the one at +0x4F0 last, whose result is v0. A zero ring length makes the original break (div by zero).
// 0x08A9DFEC (a0 = this): stores the vtable at 0, tells 0x08A9DCB0(1), releases +0x78, +0x74, +0x4C, then the allocator
// blocks at +0x48 and +0x44 (each unless it is the empty sentinel 0x08D74FD0; 0x08B8542C takes the block with sp+1 or sp as
// its second argument), the handles at +0x40, +0x3C, +0x38, +0x34, then +0x2C and +0x24, the pair at +0xC (+0x14 as the
// second argument), and finally this to 0x08A5BB5C.
void func_08A9DFEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    put(rt, self, 0x08CD48C0u);
    call_keeping(rt, ctx, 0x08A9DCB0u, {1u});
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x78u});
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x74u});
    call_keeping(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    const u32 first = word(rt, self + 0x48u);
    ctx.gpr[3] = first;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[18] = 0x08D74FD0u;
    ctx.gpr[17] = first - 0xCu;
    if (first - 0xCu != 0x08D74FD0u) {
        call_keeping(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        ctx.gpr[5] = frame.at(1u);  // set in the branch's delay slot, taken or not
        if (static_cast<s32>(ctx.gpr[2]) <= 0)
            call_keeping(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
    }
    const u32 second = word(rt, self + 0x44u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[17] = second - 0xCu;
    if (second - 0xCu != 0x08D74FD0u) {
        call_keeping(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        ctx.gpr[5] = frame.at(0u);  // set in the branch's delay slot, taken or not
        if (static_cast<s32>(ctx.gpr[2]) <= 0)
            call_keeping(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
    }
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x40u});
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x3Cu});
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
    call_keeping(rt, ctx, 0x08A5B9ECu, {self + 0x34u});
    call_keeping(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call_keeping(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    call_keeping(rt, ctx, 0x08C301B0u, {self + 0x0Cu, word(rt, self + 0x14u)});
    call_keeping(rt, ctx, 0x08A5BB5Cu, {self});
}

} // namespace
} // namespace new_batch_main_192_p28
} // namespace gt::game

#define NEW192(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_192_p28::name, gt::ReturnKind::kind)
NEW192(0x08A9DFECu, func_08A9DFEC, Word);
