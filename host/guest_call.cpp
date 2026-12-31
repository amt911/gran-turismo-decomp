#include "guest_call.hpp"

#include "direct_call.hpp"
#include "kernel_isolation.hpp"
#include "known_difference.hpp"

#include "psprecomp/common.hpp"

#include <string>
#include <utility>

namespace gt {
namespace {

constexpr std::uint64_t kMaxSteps = 50'000'000u;
constexpr unsigned kArgumentRegisters[] = {4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};

struct Inside {
    CallPlace before = call_place;
    explicit Inside(psprecomp::AllegrexContext &registers) { call_place = {&registers, before.depth + 1u, before.landing, before.caught}; }
    ~Inside() { call_place = before; }
    Inside(const Inside &) = delete;
    Inside &operator=(const Inside &) = delete;
};

} // namespace

CallPlace call_place;
std::uint32_t depth_with_filled_stack = 0u;
bool call_counted = false;
bool turn_lost_in_count = false;
bool exceptions_in_cpp = false;
bool counted_from_outside = false;
bool called_from_outside = false;

void count_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    turn_lost_in_count = false;
    if (std::exchange(call_counted, false)) return;
    (void)rt.dispatch_boundary(ctx);
    rt.chain_again();
}

GuestResult call_guest_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                            std::span<const std::uint32_t> arguments, std::span<const float> float_arguments) {
    psprecomp::AllegrexContext ctx = caller;
    unsigned next = 0u;
    for (const std::uint32_t argument : arguments) {
        if (next < std::size(kArgumentRegisters)) ctx.gpr[kArgumentRegisters[next++]] = argument;
    }
    unsigned next_float = 12u;  // EABI: $f12-$f19
    for (const float argument : float_arguments) {
        if (next_float <= 19u) ctx.fpr[next_float++] = argument;
    }
    const Inside inside(ctx);
    const std::uint32_t depth = call_place.depth;
    if (depth == depth_with_filled_stack) [[unlikely]] {
        for (std::uint32_t at = ctx.gpr[29] - kFilledStack; at != ctx.gpr[29]; ++at) rt.memory().store8(at, kUnwritten[at % 4u]);
    }
    const std::uint64_t changes = psprecomp::runtime_thread_switch_generation();
    bool outside = std::exchange(called_from_outside, false);
    const std::uint32_t sentinel = kernel_isolated() ? kCallReturnSentinel : kCallReturns + 4u * depth;
    ctx.gpr[31] = sentinel;
    ctx.pc = address;
    for (std::uint64_t step = 0; ctx.pc != sentinel; ++step) {
        if (rt.stopped()) throw GuestStopped{};
        if (const std::uint32_t from = ctx.pc - kCallReturns; from < 4u * depth) throw JumpedOut{from / 4u, ctx};
        if (ctx.pc == 0u && step != 0u && sentinel != kCallReturnSentinel) throw JumpedOut{0u, ctx};  // a thread's own function returns to 0
        for (const Landing *open = call_place.landing; open != nullptr; open = open->outer) {
            if (ctx.pc == open->return_address && ctx.gpr[29] == open->stack) throw JumpedTo{open->place, ctx.gpr[2]};
        }
        // As the dispatcher: a function may go on in the middle of a generated unit.
        const auto function = depth < kMostCalls ? rt.dispatch_function_at(ctx.pc) : nullptr;
        if (function == nullptr || step >= kMaxSteps) {
            rt.stop("call_guest(" + psprecomp::hex32(address) + "): no function at " + psprecomp::hex32(ctx.pc) +
                    " or no return");
            return {};
        }
        try {
            function(rt, ctx);
        } catch (const JumpedOut &jump) {
            if (jump.depth != depth) throw;
            ctx = jump.registers;  // it returned, and that was counted where it was seen
            continue;
        }
        ctx.gpr[0] = 0u;
        if (kernel_isolation_broken()) return {};  // a harness case gave up; its result is discarded
        if (rt.stopped()) return {};  // the callee stopped the runtime: this call ends, the next one throws
        counted_from_outside = outside;
        count_call(rt, ctx);
        counted_from_outside = false;
        // The callee goes on somewhere else (a jump to another function, a longjmp) after the turn changed inside it. The clock has always counted that twice: the
        // console went on with such a thread from outside of all its calls, until this one returns.
        if (ctx.pc == sentinel || outside || psprecomp::runtime_thread_switch_generation_matches(changes)) continue;
        outside = true;
        if (turn_lost_in_count) continue;
        counted_from_outside = true;
        count_call(rt, ctx);
        counted_from_outside = false;
    }
    // The callee's VFPU state reaches the caller: no calling convention saves the VFPU, and GT's graphics library
    // leaves matrices there for later calls (a decompiled caller lost them before, unseen until the harness
    // compared the VFPU).
    caller.vfpu = ctx.vfpu;
    caller.vfpu_ctrl = ctx.vfpu_ctrl;
    return GuestResult{ctx.gpr[2], ctx.fpr[0], ctx.gpr[3], ctx.gpr[5]};
}

GuestResult call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                       std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    return call_guest_with(rt, caller, address, {arguments.begin(), arguments.size()}, {float_arguments.begin(), float_arguments.size()});
}

std::uint32_t call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                         std::initializer_list<std::uint32_t> arguments) {
    return call_guest(rt, caller, address, arguments, {}).v0;
}

} // namespace gt
