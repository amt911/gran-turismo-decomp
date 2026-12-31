// gt::until_jump and gt::jump_out (host/jump_out.hpp): ending the calls up to one that waits, from decompiled code and from the game's own longjmp.
#include "jump_out.hpp"

#include <bit>
#include <cstdio>

using gt::Game;
using std::uint32_t;

namespace {

int failures = 0;
void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr uint32_t kPlace = 0x08D00000u, kOther = 0x08D00100u, kReturns = 0x08B18218u;
constexpr uint32_t kDeep = 0x08900000u, kOriginalJump = 0x08900100u, kMiddle = 0x08900200u;
constexpr uint32_t kStack = 0x09F00000u;

uint32_t jump_to = kPlace, went_on = 0u, longjmp_place = 0u, longjmp_code = 0u, longjmp_stack = 0u, longjmp_returns = 0u;

// As the game's: loads the registers of the block in a0 and goes on where it was filled.
void longjmp(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const uint32_t block = ctx.gpr[4];
    longjmp_place = block, longjmp_code = ctx.gpr[5], longjmp_stack = ctx.gpr[29], longjmp_returns = ctx.gpr[31];
    for (unsigned n = 0u; n < 8u; ++n) ctx.gpr[16u + n] = rt.memory().load32(block + 4u * n);
    ctx.gpr[29] = rt.memory().load32(block + 0x20u);
    ctx.gpr[31] = rt.memory().load32(block + 0x28u);
    ctx.gpr[2] = ctx.gpr[5];
    ctx.pc = ctx.gpr[31] != 0u ? ctx.gpr[31] : gt::kCallReturns + 4u;  // none: back to who called
}
void deep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    Game game{rt, ctx};
    gt::GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = 0xBADu, ctx.fpr[20] = 0.0f;  // recompiled code on the way uses the registers that its caller keeps
    gt::jump_out(game, frame, jump_to, 7u, 0x08900040u);
}
void original_jump(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[29] -= 0x40u;
    ctx.gpr[4] = jump_to, ctx.gpr[5] = 9u;
    ctx.pc = gt::kLongjmp;
}
void middle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x30u);
    (void)gt::call_guest(rt, ctx, ctx.gpr[4], {});
    ++went_on;
    ctx.pc = ctx.gpr[31];
}

int g_boundaries = 0;
void count_boundary(psprecomp::Runtime &, psprecomp::AllegrexContext &) { ++g_boundaries; }

} // namespace

int main() {
    psprecomp::Runtime rt;
    rt.register_function(kDeep, &deep, "test_deep");
    rt.register_function(kOriginalJump, &original_jump, "test_original_jump");
    rt.register_function(kMiddle, &middle, "test_middle");
    rt.register_function(gt::kLongjmp, &longjmp, "test_longjmp");
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = kStack;
    for (unsigned n = 16u; n < 24u; ++n) ctx.gpr[n] = 0x100u + n;
    ctx.gpr[30] = 0x130u;
    ctx.fpr[20] = 2.5f, ctx.fpr[31] = -1.0f;
    Game game{rt, ctx};
    const auto nothing_left = [&] {
        for (unsigned n = 16u; n < 24u; ++n)
            if (ctx.gpr[n] != 0x100u + n) return false;
        return ctx.gpr[30] == 0x130u && ctx.fpr[20] == 2.5f && ctx.gpr[29] == kStack && gt::call_place.landing == nullptr && gt::call_place.depth == 0u && gt::call_place.registers == nullptr && !rt.stopped();
    };

    bool ran = false;
    check(gt::until_jump(game, kPlace, kReturns, [&] { ran = true; }) == 0u && ran && nothing_left(), "a body that ends by itself gives 0");
    auto &memory = rt.memory();
    check(memory.load32(kPlace) == 0x110u && memory.load32(kPlace + 0x1Cu) == 0x117u && memory.load32(kPlace + 0x20u) == kStack &&
              memory.load32(kPlace + 0x24u) == 0x130u && memory.load32(kPlace + 0x28u) == kReturns &&
              memory.load32(kPlace + 0x2Cu) == std::bit_cast<uint32_t>(2.5f) && memory.load32(kPlace + 0x58u) == std::bit_cast<uint32_t>(-1.0f),
          "the block has what setjmp writes");

    const auto through = [&](uint32_t function) {
        return [&game, function] {
            const gt::GuestFrame frame(game.ctx, 0x50u);
            (void)gt::call_guest(game.rt, game.ctx, kMiddle, {function});
            ++went_on;
        };
    };
    check(gt::until_jump(game, kPlace, kReturns, through(kDeep)) == 7u && went_on == 0u && nothing_left(), "a jump out of two calls gives its code");
    check(longjmp_place == 0u, "and does not need the game's longjmp");
    check(gt::until_jump(game, kPlace, kReturns, through(kOriginalJump)) == 9u && went_on == 0u && nothing_left(), "the game's longjmp lands in the same place");
    check(longjmp_place == kPlace, "having run");
    const std::initializer_list<uint32_t> own = {1u, 2u, 3u};  // what the original's function had in s0, s1 and s2 by then
    check(gt::until_jump(game, kPlace, kReturns, through(kOriginalJump), own) == 9u && nothing_left(), "the block's registers are not the caller's");
    check(memory.load32(kPlace) == 1u && memory.load32(kPlace + 8u) == 3u && memory.load32(kPlace + 0xCu) == 0x113u, "and the block has the function's own");

    // One inside another: each jump goes to its own.
    uint32_t inner = 77u;
    jump_to = kOther;
    const auto both = [&](uint32_t function) {
        return gt::until_jump(game, kOther, kReturns + 4u, [&] { inner = gt::until_jump(game, kPlace, kReturns, through(function)); });
    };
    check(both(kDeep) == 7u && inner == 77u && nothing_left(), "a jump goes over a place that is not its own");
    check(both(kOriginalJump) == 9u && inner == 77u && nothing_left(), "and so does the game's longjmp");
    jump_to = kPlace;
    check(both(kDeep) == 0u && inner == 7u && nothing_left(), "the inner one ends alone");

    // Nobody waits in C++: the game's longjmp runs, with the arguments, the stack and the return address of the original's call.
    longjmp_place = 0u;
    memory.store32(kOther + 0x28u, 0u);
    jump_to = kOther;
    (void)gt::call_guest(rt, ctx, kDeep, {});
    check(longjmp_place == kOther && longjmp_code == 7u && longjmp_stack == kStack - 0x20u && longjmp_returns == 0x08900040u, "without a place the original's longjmp is called");
    check(nothing_left(), "and nothing is left either");

    // The clock of the console: setjmp, the function that jumps and longjmp are a call each.
    jump_to = kPlace;
    psprecomp::set_runtime_starvation_hook(&count_boundary, 1u);
    (void)gt::until_jump(game, kPlace, kReturns, [&] { (void)gt::call_guest(rt, ctx, kDeep, {}); });
    const int ours = g_boundaries;
    (void)gt::until_jump(game, kPlace, kReturns, [&] { (void)gt::call_guest(rt, ctx, kOriginalJump, {}); });
    psprecomp::set_runtime_starvation_hook(nullptr, 0u);
    check(ours == 3 && g_boundaries == 6, "both ways take the same time");

    if (failures == 0) std::puts("jump_out: ok");
    return failures == 0 ? 0 : 1;
}
