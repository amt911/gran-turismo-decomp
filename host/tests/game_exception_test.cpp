// What the game throws, as a C++ exception (host/game_exception.hpp).
#include "game_exception.hpp"

#include <cstdio>
#include <vector>

using gt::Game;
using std::uint32_t;

namespace {

int failures = 0;
void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

constexpr uint32_t kThrows = 0x08900000u, kMiddle = 0x08900100u, kStack = 0x09F00000u, kException = 0x09000040u, kType = 0x09000100u;
int came_back = 0;
std::vector<int> cleaned;

void throws(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = 0xBADu;
    Game game{rt, ctx};
    gt::raise(game, kException);
    ++came_back;
    ctx.pc = ctx.gpr[31];
}
void middle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x30u);
    const gt::OnException one([] { cleaned.push_back(1); });
    const gt::OnException two([] { cleaned.push_back(2); });
    (void)gt::call_guest(rt, ctx, kThrows, {});
    ctx.pc = ctx.gpr[31];
}

} // namespace

int main() {
    psprecomp::Runtime rt;
    rt.register_function(kThrows, &throws, "test_throws");
    rt.register_function(kMiddle, &middle, "test_middle");
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = kStack, ctx.gpr[18] = 0x112u;
    Game game{rt, ctx};
    for (const uint32_t header : {kException - 0x30u, kException - 0x2Cu}) rt.memory().store32(header, kType);
    rt.memory().store32(kType + 4u, kType + 8u), rt.memory().store32(kType + 8u, 0x00633361u);  // "a3c"
    const auto as_it_was = [&] {
        return ctx.gpr[29] == kStack && ctx.gpr[18] == 0x112u && !gt::call_place.caught && gt::call_place.depth == 0u && gt::call_place.registers == nullptr && !rt.stopped();
    };
    const auto call = [&] { (void)gt::call_guest(rt, ctx, kMiddle, {}); };
    uint32_t handled = 0u;
    const auto handler = [&](uint32_t exception) { handled = exception; check(as_it_was(), "the handler runs with nothing of the body left"); };

    gt::exceptions_in_cpp = true;
    gt::catching(game, call, handler);
    check(handled == kException && came_back == 0 && cleaned == std::vector<int>{2, 1} && as_it_was(), "caught through two calls, and each one cleans up, the last first");

    handled = 0u, cleaned.clear();
    gt::catching(game, [] {}, handler);
    check(handled == 0u && as_it_was(), "nothing thrown, nothing handled");

    call();
    check(came_back == 1 && cleaned.empty() && as_it_was(), "nobody catches: the one that threw goes on, and nobody has cleaned up");

    uint32_t outer = 0u;
    gt::catching(game, [&] { gt::catching(game, call, [&](uint32_t exception) { handled = exception; gt::raise(game, exception + 4u); }); }, [&](uint32_t exception) { outer = exception; });
    check(handled == kException && outer == kException + 4u && as_it_was(), "a handler throws again, to the next one out");

    came_back = 0, handled = 0u;
    gt::catching(game, call, [&](uint32_t exception) { handled = exception; gt::raise(game, exception), ++came_back; });
    check(handled == kException && came_back == 1 && as_it_was(), "and to nobody when there is no other");

    const auto number = [&](bool one_that_throws) {
        return gt::catching(game, [&]() -> uint32_t { if (one_that_throws) call(); return 5u; }, [](uint32_t) -> uint32_t { return 6u; });
    };
    check(number(false) == 5u && number(true) == 6u && as_it_was(), "what the body or the handler gives back");

    // A function that does not come back from its last call.
    const auto leaves = [&] {
        gt::GuestFrame frame(ctx, 0x40u);
        gt::leave_through(game, frame, kThrows, 0x08900234u, {7u, 8u});
    };
    handled = 0u, gt::exceptions_in_cpp = true;
    gt::catching(game, leaves, handler);
    check(handled == kException && as_it_was(), "the last call throws, and the handler gets it");
    gt::exceptions_in_cpp = false;
    leaves();
    check(ctx.pc == kThrows && ctx.gpr[31] == 0x08900234u && ctx.gpr[4] == 7u && ctx.gpr[5] == 8u && ctx.gpr[29] == kStack - 0x40u,
          "for the original's unwinder the frame stays, with the original's return address");
    ctx.gpr[29] = kStack;

    gt::exceptions_in_cpp = false, came_back = 0, handled = 0u;
    gt::catching(game, call, handler);
    check(handled == 0u && came_back == 1 && as_it_was(), "in the gate only the body runs, and nothing is caught in C++");

    if (failures == 0) std::puts("game_exception: ok");
    return failures == 0 ? 0 : 1;
}
