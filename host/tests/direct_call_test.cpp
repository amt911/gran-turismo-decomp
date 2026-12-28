// Unit tests for host/direct_call.hpp: a function written with typed parameters (GT_FUNCTION), entered from guest code through its
// adapter, called directly, and called through the dispatcher when direct calls are off or a mod hooks its address.
#include "direct_call.hpp"
#include "fiber.hpp"
#include "gt/game/typed.hpp"
#include "gt/memory.hpp"

#include "game_window.hpp"

#include <cstdio>
#include <functional>
#include <string>
#include <vector>

using gt::Game;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using gt::Ptr;

GT_STRUCT(Thing, 0x8) {
    GT_STRUCT_BEGIN(Thing, 0x8)
    GT_MEMBER(u32, count, 0x4);
};

// What the generated header holds (include/gt/functions/*.hpp).
GT_DECLARE(0x08900000u, mix, Float, (Game &game, s32 a0, float f0, u32 a1, float f1), (game, a0, f0, a1, f1))
GT_DECLARE(0x08900100u, wide, DoubleWord, (Game &game, u32 a0, u32 a1), (game, a0, a1))
GT_DECLARE(0x08900200u, factorial, Word, (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08900300u, store_it, Void, (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08900400u, sleeps, Word, (Game &game), (game))
GT_DECLARE(0x08900500u, tail, Word, (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08900B00u, hands_on, Word, (Game &game, u32 a0, u32 a1, float f0), (game, a0, a1, f0))
GT_DECLARE(0x08900D00u, ends_in_a_method, Void, (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08900E00u, ends_in_a_function, Void, (Game &game, u32 a0), (game, a0))
GT_DECLARE_VARIADIC(0x08901000u, sum_of, Word, (Game &game, u32 a0, auto... more), (game, a0, more...), (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08901100u, count_of, Word, (Game &game, Ptr<Thing> thing, float f0), (game, thing, f0))
GT_DECLARE_GUEST(0x08900600u, guest_add, Word, (Game &game, u32 a0, u32 a1), (game, a0, a1))
GT_DECLARE_GUEST(0x08900600u, guest_more, Word, (Game &game, u32 a0, auto... more), (game, a0, more...))  // as a function with `...`

namespace {
int failures = 0;
int bodies_run = 0;
u32 stored = 0u, stack_seen = 0u;

void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

constexpr u32 kBlocking = 0x08900700u, kAfterWake = 0x08900800u, kThreadB = 0x08900900u, kMethod = 0x08900C00u, kGivesAll = 0x08900F00u, kCallerReturn = 0x08A00000u;
}  // namespace

GT_FUNCTION(0x08900000u, mix, Float, (Game &, s32 a, float x, u32 b, float y)) { return static_cast<float>(a) * x + static_cast<float>(b) * y; }
GT_FUNCTION(0x08900100u, wide, DoubleWord, (Game &, u32 low, u32 high)) { return static_cast<std::uint64_t>(high) << 32 | low; }
GT_FUNCTION(0x08900200u, factorial, Word, (Game &game, u32 n)) {
    ++bodies_run;
    return n < 2u ? 1u : n * factorial(game, n - 1u);
}
GT_FUNCTION(0x08900300u, store_it, Void, (Game &game, u32 value)) {
    gt::Frame frame(game, 0x20u);
    stack_seen = game.ctx.gpr[29];
    stored = value;
}
GT_FUNCTION(0x08901100u, count_of, Word, (Game &, Ptr<Thing> thing, float more)) { return thing->count + static_cast<u32>(more); }
GT_FUNCTION(0x08900400u, sleeps, Word, (Game &game)) { return gt::call_guest(game.rt, game.ctx, kBlocking, {}) + 1u; }
// Calls a method that takes more than this function writes down: the rest is what its own caller passed, still in the registers.
GT_FUNCTION(0x08900B00u, hands_on, Word, (Game &game, u32 object, u32, float)) { return gt::call_guest(game.rt, game.ctx, kMethod, {object}); }
// Declared without a result, but the original jumps to the last callee: what that one returns is what the caller gets.
GT_FUNCTION(0x08900D00u, ends_in_a_method, Void, (Game &game, u32 object)) { gt::game::structured::call_address(game, kGivesAll, {object}); }
GT_FUNCTION(0x08900E00u, ends_in_a_function, Void, (Game &game, u32 value)) { (void)factorial(game, value); }
// sum_of(count, ...): as printf finds what follows its format.
GT_FUNCTION(0x08901000u, sum_of, Word, (Game &game, u32 count)) {
    u32 sum = 0u;
    for (u32 n = 0u; n < count; ++n) sum += gt::game::structured::later_argument(game, n + 1u);
    return sum;
}
GT_FUNCTION(0x08900500u, tail, Word, (Game &game, u32 value)) {
    gt::Frame frame(game, 0x40u);
    const u32 sum = guest_add(game, value, 1u);
    frame.close();  // the original gives its frame back before it jumps
    store_it(game, sum);
    return factorial(game, sum);
}

// Local variables that other functions reach by their address.
GT_DECLARE(0x08901200u, fill, Void, (Game &game, Ptr<Thing> thing, u32 place, u32 value), (game, thing, place, value))
GT_FUNCTION(0x08901200u, fill, Void, (Game &game, Ptr<Thing> thing, u32 place, u32 value)) {
    thing->count = value;
    gt::game::structured::put(game, place, value + 1u);
}
GT_DECLARE(0x08901300u, with_locals, Word, (Game &game, u32 depth), (game, depth))
GT_FUNCTION(0x08901300u, with_locals, Word, (Game &game, u32 depth)) {
    namespace st = gt::game::structured;
    GT_FRAME(0x40u);
    GT_LOCAL(Thing, thing, 0x10u);
    GT_LOCAL(u32, number, 0x18u);
    GT_LOCAL(float, ratio, 0x1Cu);
    GT_LOCAL(Ptr<Thing>, link, 0x20u);
    GT_LOCAL(gt::u8[8], text, 0x24u);
    stack_seen = game.ctx.gpr[29];
    fill(game, &thing, gt::address_of(number), depth);
    ratio = 0.5f;
    link = &thing;
    text[2] = 3;
    st::put8(game, frame.at(0x27u), 4u);
    if (st::word(game, frame.at(0x14u)) != depth || link->count != depth || gt::address_of(thing) != frame.at(0x10u)) return 0u;
    if (gt::pointer_cast<gt::u32>(&thing) != frame.at(0x10u) || gt::pointer_cast<float>(&number) != frame.at(0x18u)) return 0u;
    if (gt::address_of(number) != frame.at(0x18u) || gt::address_of(text[1]) != frame.at(0x25u) || gt::address_of(link) != frame.at(0x20u)) return 0u;
    const u32 below = depth == 0u ? 0u : with_locals(game, depth - 1u);  // its variables are others
    (void)sleeps(game);                                                    // another thread runs meanwhile
    number += 1u;
    return below + thing.count + number + static_cast<u32>(ratio * 2.0f) + text[2] + text[3];
}

// As sprintf: it keeps the registers of its arguments at the end of its frame and reads the list on into its caller's.
GT_DECLARE_VARIADIC(0x08901400u, sum_of_list, Word, (Game &game, u32 count, auto... more), (game, count, more...), (Game &game, u32 count), (game, count))
GT_FUNCTION(0x08901400u, sum_of_list, Word, (Game &game, u32 count)) {
    GT_SHARED_FRAME(0x30u);
    for (u32 n = 1u; n < 8u; ++n) gt::game::structured::put(game, frame.at(0x10u + 4u * n), gt::game::structured::later_argument(game, n));
    u32 sum = 0u;
    for (u32 n = 0u; n < count; ++n) sum += gt::game::structured::word(game, frame.at(0x14u + 4u * n));
    return sum;
}
GT_DECLARE(0x08901500u, with_nine, Word, (Game &game), (game))
GT_FUNCTION(0x08901500u, with_nine, Word, (Game &game)) {
    GT_SHARED_FRAME(0x20u);
    GT_LOCAL(u32, eighth, 0u);
    GT_LOCAL(float, own, 0x10u);
    eighth = 800u;
    own = 1.0f;
    gt::game::structured::put(game, frame.at(4u), 9000u);
    const u32 sum = sum_of_list(game, 9u, 1u, 2u, 3u, 4u, 5u, 6u, 7u);
    return sum + (own == 1.0f && gt::address_of(eighth) == frame.at(0u) && game.ctx.gpr[29] == frame.at(0u) ? 0u : 1u);
}

namespace {

void add(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] + ctx.gpr[5];
    ctx.gpr[9] = 0xDEADu;
    ctx.pc = ctx.gpr[31];
}

void method(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] * 100u + ctx.gpr[5] * 10u + static_cast<u32>(ctx.fpr[12]);
    ctx.pc = ctx.gpr[31];
}

void gives_all(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] + 70u;
    ctx.gpr[3] = 5u;
    ctx.fpr[0] = 2.5f;
    ctx.pc = ctx.gpr[31];
}

psprecomp::AllegrexContext thread_a{};
void blocking(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    thread_a = ctx;
    thread_a.pc = kAfterWake;
    psprecomp::set_runtime_thread_identity(2, "B");
    ctx = psprecomp::AllegrexContext{};
    ctx.pc = kThreadB;
}
void after_wake(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 7u;
    ctx.pc = ctx.gpr[31];
}
void thread_b(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    psprecomp::set_runtime_thread_identity(1, "A");
    ctx = thread_a;
}

// The dispatcher's part of --decomp on: every converted function installed at its address, each entry on a fiber.
template <gt::DecompiledFn Fn, u32 Address>
void installed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { gt::fiber::run(rt, ctx, Fn, Address); }

// Runs `body` as a decompiled function that the dispatcher entered, until the thread is back at its caller.
psprecomp::AllegrexContext on_a_fiber(psprecomp::Runtime &rt, std::function<void(Game &)> body) {
    static std::function<void(Game &)> current;
    current = std::move(body);
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = 0x09F00000u;
    ctx.gpr[31] = kCallerReturn;
    gt::fiber::run(rt, ctx, [](psprecomp::Runtime &r, psprecomp::AllegrexContext &c) { Game game{r, c}; current(game); }, 0x08900A00u);
    for (int step = 0; step < 64 && ctx.pc != kCallerReturn && !rt.stopped(); ++step) {
        const auto function = rt.function_at(ctx.pc);
        if (function == nullptr) break;
        function(rt, ctx);
    }
    return ctx;
}

u32 results(Game &game) {  // every function once; the same answer whichever way the calls go
    u32 hash = 0u;
    const auto add_in = [&](u32 value) { hash = hash * 31u + value; };
    add_in(static_cast<u32>(mix(game, -3, 0.5f, 2u, 4.0f) * 100.0f));
    const std::uint64_t pair = wide(game, 5u, 9u);
    add_in(static_cast<u32>(pair));
    add_in(static_cast<u32>(pair >> 32));
    add_in(factorial(game, 5u));
    add_in(tail(game, 4u));
    add_in(stored);
    add_in(sleeps(game));
    add_in(game.ctx.gpr[29]);
    return hash;
}

}  // namespace

std::vector<gt::DecompiledFunction> &gt::decompiled_functions() {  // host/diff_harness.cpp's, which needs the whole host
    static std::vector<DecompiledFunction> table;
    return table;
}

int main() {
#ifdef GT_PLAIN_MEMORY
    const gt::GameWindow window;
    psprecomp::Runtime rt(window.ram(), window.video());
    rt.memory().give(gt::GameWindow::kStacks, window.stacks());
    gt::fiber::stacks_from(window.stacks());
#else
    psprecomp::Runtime rt;
#endif
    rt.register_function(0x08900000u, &installed<&mix_entry, 0x08900000u>, "mix");
    rt.register_function(0x08900100u, &installed<&wide_entry, 0x08900100u>, "wide");
    rt.register_function(0x08900200u, &installed<&factorial_entry, 0x08900200u>, "factorial");
    rt.register_function(0x08900300u, &installed<&store_it_entry, 0x08900300u>, "store_it");
    rt.register_function(0x08901100u, &installed<&count_of_entry, 0x08901100u>, "count_of");
    rt.register_function(0x08900400u, &installed<&sleeps_entry, 0x08900400u>, "sleeps");
    rt.register_function(0x08900500u, &installed<&tail_entry, 0x08900500u>, "tail");
    rt.register_function(0x08900600u, &add, "guest_add");
    rt.register_function(0x08900B00u, &installed<&hands_on_entry, 0x08900B00u>, "hands_on");
    rt.register_function(kMethod, &method, "method");
    rt.register_function(kGivesAll, &gives_all, "gives_all");
    rt.register_function(0x08900D00u, &installed<&ends_in_a_method_entry, 0x08900D00u>, "ends_in_a_method");
    rt.register_function(0x08900E00u, &installed<&ends_in_a_function_entry, 0x08900E00u>, "ends_in_a_function");
    rt.register_function(0x08901000u, &installed<&sum_of_entry, 0x08901000u>, "sum_of");
    rt.register_function(kBlocking, &blocking, "blocking");
    rt.register_function(kAfterWake, &after_wake, "after_wake");
    rt.register_function(kThreadB, &thread_b, "thread_b");
    psprecomp::set_runtime_thread_identity(1, "A");

    const auto &registered = gt::decompiled_functions();
    check(registered.size() == 15u && registered[1].address == 0x08900100u && registered[1].returns == gt::ReturnKind::DoubleWord &&
              std::string(registered[1].name) == "wide", "a converted function registers itself like any decompiled one");

    // From guest code: the adapter reads integers from a0.. and floats from f12.., numbered apart, and stores the result.
    psprecomp::AllegrexContext ctx{};
    {
        gt::Game game{rt, ctx};
        check(guest_more(game, 40u, 2u) == 42u, "what follows the parameters of a function with `...` is passed too");
    }
    ctx.gpr[4] = 3u, ctx.gpr[5] = 2u, ctx.fpr[12] = 0.5f, ctx.fpr[13] = 4.0f, ctx.gpr[2] = 0x55u;
    mix_entry(rt, ctx);
    check(ctx.fpr[0] == 9.5f && ctx.gpr[2] == 0x55u, "integers and floats are numbered apart; a float result goes to f0 alone");
    wide_entry(rt, ctx);
    check(ctx.gpr[2] == 3u && ctx.gpr[3] == 2u, "a pair goes to v0 (low) and v1 (high)");
    ctx.gpr[2] = 0x55u;
    store_it_entry(rt, ctx);
    check(ctx.gpr[2] == 0x55u && stored == 3u, "a function without a result leaves v0 alone");

    // A pointer to an object is an address in a register, whichever way the call goes.
    gt::use_memory(rt.memory());
    rt.memory().store32(0x08001004u, 40u);
    ctx.gpr[4] = 0x08001000u, ctx.fpr[12] = 2.0f;
    count_of_entry(rt, ctx);
    check(ctx.gpr[2] == 42u, "a pointer to an object comes from its register");
    u32 count_through = 0u, count_direct = 0u;
    on_a_fiber(rt, [&](Game &game) { count_through = count_of(game, Ptr<Thing>(0x08001000u), 3.0f); });
    gt::allow_direct_calls(0x08901100u);
    on_a_fiber(rt, [&](Game &game) { count_direct = count_of(game, 0x08001000u, 4.0f); });
    check(count_through == 43u && count_direct == 44u, "a pointer to an object is passed on through the dispatcher and directly");

    u32 through = 0u, direct = 0u, hooked = 0u;
    check(!factorial_direct, "direct calls are off until the installer allows them");
    on_a_fiber(rt, [&](Game &game) { through = results(game); });
    for (const u32 address : {0x08900000u, 0x08900100u, 0x08900200u, 0x08900300u, 0x08900400u, 0x08900500u}) gt::allow_direct_calls(address);
    check(factorial_direct && mix_direct, "the installer allows them function by function");
    const psprecomp::AllegrexContext end = on_a_fiber(rt, [&](Game &game) { direct = results(game); });
    check(through != 0u && direct == through, "the same results through the dispatcher and directly, also over a thread switch");
    check(end.pc == kCallerReturn && end.gpr[29] == 0x09F00000u && !rt.stopped(), "the thread is back at its caller with its stack");
    check(stack_seen == 0x09F00000u - 0x20u, "a frame closed before the last call does not lower the callee's stack");

    // What a function passes on without naming it is in the registers, as after the original's call.
    u32 on_through = 0u, on_direct = 0u;
    on_a_fiber(rt, [&](Game &game) { on_through = hands_on(game, 1u, 2u, 3.0f); });
    gt::allow_direct_calls(0x08900B00u);
    on_a_fiber(rt, [&](Game &game) { on_direct = hands_on(game, 1u, 2u, 3.0f); });
    check(on_through == 123u && on_direct == 123u, "the arguments of a direct call are in the registers too");

    // A function with `...` finds what follows its parameters in the registers, however it is called.
    u32 sum_through = 0u, sum_direct = 0u;
    on_a_fiber(rt, [&](Game &game) { sum_through = sum_of(game, 3u, 10u, 20u, 30u) + sum_of(game, 7u, 1u, 1u, 1u, 1u, 1u, 1u, 100u); });
    gt::allow_direct_calls(0x08901000u);
    check(sum_of_direct, "a function with `...` can be called directly");
    on_a_fiber(rt, [&](Game &game) { sum_direct = sum_of(game, 3u, 10u, 20u, 30u) + sum_of(game, 7u, 1u, 1u, 1u, 1u, 1u, 1u, 100u); });
    check(sum_through == 166u && sum_direct == 166u, "and reads all of them, through the dispatcher and directly");

    // Local variables: in the plain form in this program's stack, which the game can reach; in the checked one where the original has them.
    rt.register_function(0x08901200u, &installed<&fill_entry, 0x08901200u>, "fill");
    rt.register_function(0x08901400u, &installed<&sum_of_list_entry, 0x08901400u>, "sum_of_list");
    rt.register_function(0x08901500u, &installed<&with_nine_entry, 0x08901500u>, "with_nine");
    for (const bool direct : {false, true}) {
        if (direct) for (const u32 address : {0x08901400u, 0x08901500u}) gt::allow_direct_calls(address);
        u32 nine = 0u;
        on_a_fiber(rt, [&](Game &game) { nine = with_nine(game); });
        check(nine == 9828u, "the arguments that do not fit in the registers are found in the caller's frame");
    }
    rt.register_function(0x08901300u, &installed<&with_locals_entry, 0x08901300u>, "with_locals");
    u32 locals_through = 0u, locals_direct = 0u;
    on_a_fiber(rt, [&](Game &game) { locals_through = with_locals(game, 2u); });
    for (const u32 address : {0x08901200u, 0x08901300u}) gt::allow_direct_calls(address);
    on_a_fiber(rt, [&](Game &game) { locals_direct = with_locals(game, 2u); });
    check(locals_through == 36u && locals_direct == 36u, "the local variables are reached by their address, over calls and thread switches");
#ifdef GT_PLAIN_MEMORY
    check(stack_seen == 0x09F00000u, "and take nothing of the emulated stack");
#else
    check(stack_seen == 0x09F00000u - 3u * 0x40u, "and take what the original takes of the stack");
#endif

    // The registers of the caller that a few functions store where another one reads them.
    {
        psprecomp::AllegrexContext caller{};
        caller.gpr[29] = 0x09F00000u, caller.gpr[16] = 0x1111u, caller.gpr[31] = 0x2222u, caller.fpr[20] = 1.5f, caller.fpr[21] = 2.5f;
        Game game{rt, caller};
        gt::Frame frame(game, 0x20u);
        {
            const gt::game::structured::Saved saved(game, frame, {{16u, 0x10u}, {31u, 0x14u}});
            gt::game::structured::save_floats(game, frame, 0x18u, 2u);
            gt::game::structured::VisibleRegisters visible(game);
            visible.set(0u, 0x3333u);
            check(caller.gpr[16] == 0x3333u, "a register shown to the callees holds the given value");
        }
        check(caller.gpr[16] == 0x1111u, "and the caller's again afterwards");
        check(rt.memory().load32(frame.at(0x10u)) == 0x1111u && rt.memory().load32(frame.at(0x14u)) == 0x2222u &&
                  rt.memory().load32(frame.at(0x18u)) == 0x3FC00000u && rt.memory().load32(frame.at(0x1Cu)) == 0x40200000u,
              "the saved registers are in their slots of the frame");
        {
            const gt::game::structured::SavedFloats floats(game, frame, 0x18u, 2u);
            caller.fpr[20] = 7.0f, caller.fpr[21] = 8.0f;
        }
        check(caller.fpr[20] == 1.5f && caller.fpr[21] == 2.5f, "and the float registers come back from theirs");
    }

    // And so is a result: a function that ends with another hands on what that one returned, declared or not.
    const auto handed_on = [&](bool directly) {
        for (const u32 address : {0x08900200u, 0x08900D00u, 0x08900E00u}) directly ? gt::allow_direct_calls(address) : gt::hold_direct_calls(address, true);
        gt::GuestResult method_result, function_result, nested;
        on_a_fiber(rt, [&](Game &game) {
            method_result = gt::call_guest(game.rt, game.ctx, 0x08900D00u, {7u}, {});
            function_result = gt::call_guest(game.rt, game.ctx, 0x08900E00u, {5u}, {});
            ends_in_a_method(game, 8u);
            nested = {game.ctx.gpr[2], game.ctx.fpr[0], game.ctx.gpr[3], 0u};
        });
        for (const u32 address : {0x08900200u, 0x08900D00u, 0x08900E00u}) gt::hold_direct_calls(address, false);
        return method_result.v0 == 77u && method_result.v1 == 5u && method_result.f0 == 2.5f && function_result.v0 == 120u && nested.v0 == 78u &&
               nested.v1 == 5u && nested.f0 == 2.5f;
    };
    check(handed_on(false), "what a last call returned is in the registers (dispatcher)");
    check(handed_on(true), "what a last call returned is in the registers (direct calls)");

    // A mod that hooks the address sees every call, also those of converted callers.
    static int seen = 0;
    static psprecomp::Runtime::RecompiledFunction original = rt.function_at(0x08900200u);
    rt.register_function(0x08900200u, [](psprecomp::Runtime &r, psprecomp::AllegrexContext &c) { ++seen; original(r, c); }, "hook");
    gt::hold_direct_calls(0x08900200u, true);
    check(!factorial_direct && mix_direct, "a hooked function goes through the dispatcher, the others do not");
    on_a_fiber(rt, [&](Game &game) { hooked = factorial(game, 4u); });
    check(hooked == 24u && seen == 4, "the hook runs at each of the four nested calls");
    gt::hold_direct_calls(0x08900200u, false);
    rt.register_function(0x08900200u, original, "unhooked");
    seen = 0;
    on_a_fiber(rt, [&](Game &game) { hooked = factorial(game, 4u); });
    check(factorial_direct && hooked == 24u && seen == 0, "and it is direct again when the mod goes");
    gt::hold_direct_calls(0x08900600u, true);  // an address nobody converted: nothing to hold

    // The scheduler counts one dispatch per direct call, as it does through the dispatcher.
    static int boundaries;
    psprecomp::set_runtime_starvation_hook([](psprecomp::Runtime &, psprecomp::AllegrexContext &) { ++boundaries; }, 1u);
    bodies_run = boundaries = 0;
    on_a_fiber(rt, [&](Game &game) { (void)factorial(game, 6u); });
    const int direct_boundaries = boundaries;
    check(bodies_run == 6, "each call runs the body once");
    gt::hold_direct_calls(0x08900200u, true);
    boundaries = 0;
    on_a_fiber(rt, [&](Game &game) { (void)factorial(game, 6u); });
    check(direct_boundaries == 6 && boundaries == 6, "six calls, six dispatches, both ways");
    gt::hold_direct_calls(0x08900200u, false);

    // A thread switch at that boundary, with no import involved: the frames wait for their thread, which continues where it was.
    psprecomp::set_runtime_starvation_hook([](psprecomp::Runtime &, psprecomp::AllegrexContext &c) {
        if (++boundaries != 3) return;
        thread_a = c;
        psprecomp::set_runtime_thread_identity(2, "B");
        c = psprecomp::AllegrexContext{};
        c.pc = kThreadB;
    }, 1u);
    boundaries = 0;
    u32 switched = 0u;
    const std::uint64_t suspensions = gt::fiber::suspensions();
    const psprecomp::AllegrexContext last = on_a_fiber(rt, [&](Game &game) { switched = factorial(game, 6u); });
    psprecomp::set_runtime_starvation_hook(nullptr, 0u);
    check(switched == 720u && gt::fiber::suspensions() == suspensions + 1u, "a switch between two direct calls loses nothing");
    check(last.pc == kCallerReturn && last.gpr[31] == kCallerReturn && last.gpr[29] == 0x09F00000u && !rt.stopped(),
          "and the thread returns to its caller");

    // A callee that waited for another thread inside is back when it returns: its callers do not wait again, whichever way they called it.
    const auto waits = [&](bool directly) {
        gt::hold_direct_calls(0x08900400u, !directly);
        const std::uint64_t before = gt::fiber::suspensions();
        u32 woken = 0u;
        on_a_fiber(rt, [&](Game &game) { woken = sleeps(game); });
        gt::hold_direct_calls(0x08900400u, false);
        return woken == 0u ? 0u : gt::fiber::suspensions() - before;
    };
    check(waits(true) == 1u, "one wait inside a direct call suspends the thread once");
    check(waits(false) == 1u, "and once through the dispatcher");

    // A stopped runtime: the direct call unwinds to the fiber, as call_guest does.
    bool went_on = false;
    rt.stop("test");
    on_a_fiber(rt, [&](Game &game) { (void)factorial(game, 3u); went_on = true; });
    check(!went_on && !gt::fiber::on_fiber(), "a direct call on a stopped runtime unwinds");

    if (failures == 0) std::puts("direct_call: all tests passed");
    return failures == 0 ? 0 : 1;
}
