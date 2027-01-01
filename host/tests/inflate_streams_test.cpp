// What inflate_file (src/game/unsorted/inflate_streams.cpp) does after the decompressor ends: no route tells the two ways of ending it apart, and the gate cannot
// run it alone, because it waits for another thread. Read from the original (0x08B18210-0x08B18254): only a writer that failed is not waited for.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "jump_out.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <cstdlib>
#include <vector>

namespace gt {
std::vector<DecompiledFunction> &decompiled_functions() {  // the game's is in the harness (host/diff_harness.cpp)
    static std::vector<DecompiledFunction> functions;
    return functions;
}
} // namespace gt

// What inflate_streams.cpp calls: always through the program's table of functions here (`direct` is false), where the stand-ins below are.
namespace gt::game {
bool func_08B24D6C_direct = false;
gt::Result<gt::ReturnKind::Void> func_08B24D6C_body(Game &, Ptr<Object_08B24D6C>) { std::abort(); }
bool init_halfword_reader_direct = false;
gt::Result<gt::ReturnKind::Void> init_halfword_reader_body(Game &, Ptr<Object_08B24DA4>, u32, u32) { std::abort(); }
bool wait_for_signal_locked_direct = false;
gt::Result<gt::ReturnKind::Word> wait_for_signal_locked_body(Game &, Ptr<Object_08ACD404_1>) { std::abort(); }
bool signal_waiter_locked_direct = false;
gt::Result<gt::ReturnKind::Word> signal_waiter_locked_body(Game &, Ptr<Object_08ACD404_1>) { std::abort(); }
bool RecursiveLock_acquire_direct = false;
gt::Result<gt::ReturnKind::Void> RecursiveLock_acquire_body(Game &, Ptr<Object_08ACD404_1>) { std::abort(); }
bool RecursiveLock_release_direct = false;
gt::Result<gt::ReturnKind::DoubleWord> RecursiveLock_release_body(Game &, Ptr<Object_08ACD404_1>) { std::abort(); }
bool inflate_compressed_stream_direct = false;
gt::Result<gt::ReturnKind::Word> inflate_compressed_stream_body(Game &, Ptr<Object_08B24DA4>) { std::abort(); }
} // namespace gt::game

using gt::Game;
using std::uint32_t;

namespace {

int failures = 0;
void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

constexpr uint32_t kSelf = 0x09000000u, kMethods = 0x09010000u, kStack = 0x09F00000u, kInflateFile = 0x08B181E0u;
#ifdef GT_PLAIN_MEMORY
constexpr uint32_t kFrame = 0u;  // the function's local variables are in the program's own stack (include/gt/locals.hpp)
#else
constexpr uint32_t kFrame = 0x20u;  // the original's
#endif
constexpr uint32_t kStart = 0x08900000u, kFinish = 0x08900100u;
uint32_t ends_with = 0u;
std::vector<uint32_t> order;  // 1 the tables, 2 the start, 3 the decompressor, 4 the end

void give_back(psprecomp::AllegrexContext &ctx) { ctx.pc = ctx.gpr[31]; }
void tables(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    check(ctx.gpr[4] == kSelf && rt.memory().load32(kSelf + 0x1874u) == 0u, "the count of the input is 0 before the tables are made");
    order.push_back(1u), give_back(ctx);
}
void start(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { order.push_back(2u), give_back(ctx); }
void decompressor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    order.push_back(3u);
    if (ends_with == 0u) return give_back(ctx);
    Game game{rt, ctx};
    gt::GuestFrame frame(ctx, 0x40u);
    gt::jump_out(game, frame, kSelf + 0x1878u, ends_with, 0x08B173DCu);
}
void finish(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    check(ctx.gpr[4] == kSelf && ctx.gpr[5] == 1u, "the end is asked for with 1");
    order.push_back(4u), give_back(ctx);
}

} // namespace

void inflate_file(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (const gt::DecompiledFunction &function : gt::decompiled_functions())
        if (function.address == kInflateFile) return gt::run_decompiled(rt, ctx, function.fn, kInflateFile);
    std::abort();
}

int main() {
    gt::TestRuntime rt;
    rt.register_function(kInflateFile, &inflate_file, "inflate_file");
    rt.register_function(0x08B24D6Cu, &tables, "tables");
    rt.register_function(0x08B25968u, &decompressor, "decompressor");
    rt.register_function(kStart, &start, "start");
    rt.register_function(kFinish, &finish, "finish");
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = kStack;
    auto &memory = rt.memory();
    memory.store32(kSelf, kMethods), memory.store32(kMethods + 0x18u, kStart), memory.store32(kMethods + 0x1Cu, kFinish);
    const auto after = [&](uint32_t code) {
        ends_with = code, order.clear(), memory.store32(kSelf + 0x1874u, 5u);
        (void)gt::call_guest(rt, ctx, kInflateFile, {kSelf});
        if (rt.stopped()) std::fprintf(stderr, "stopped: %s\n", rt.stop_reason().c_str()), std::exit(1);
        check(ctx.gpr[29] == kStack && gt::call_place.landing == nullptr && gt::call_place.depth == 0u, "nothing is left open");
        return order;
    };
    using Order = std::vector<uint32_t>;
    check(after(0u) == Order{1u, 2u, 3u, 4u}, "a decompressor that ends by itself: the last block is waited for");
    check(after(1u) == Order{1u, 2u, 3u, 4u}, "the input is over: the same");
    check(after(2u) == Order{1u, 2u, 3u}, "the writer failed: nothing to wait for");
    check(memory.load32(kSelf + 0x1878u + 0x28u) == 0x08B18218u && memory.load32(kSelf + 0x1878u + 0x20u) == kStack - kFrame, "the block is the original's");
    if (failures == 0) std::puts("inflate_streams: ok");
    return failures == 0 ? 0 : 1;
}
