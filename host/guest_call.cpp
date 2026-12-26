#include "guest_call.hpp"

#include "direct_call.hpp"
#include "fiber.hpp"
#include "kernel_isolation.hpp"

#include "psprecomp/common.hpp"

#include <string>

namespace gt {
namespace {

constexpr std::uint64_t kMaxSteps = 50'000'000u;
constexpr unsigned kArgumentRegisters[] = {4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};

} // namespace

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
    const std::uint32_t sentinel = fiber::on_fiber() ? fiber::return_address() : kCallReturnSentinel;
    ctx.gpr[31] = sentinel;
    ctx.pc = address;
    std::uint64_t generation = psprecomp::runtime_thread_switch_generation();
    for (std::uint64_t step = 0; ctx.pc != sentinel; ++step) {
        if (rt.stopped()) throw GuestStopped{};
        // As the dispatcher: a callee that blocked resumes at its return address, inside a generated unit.
        const auto function = rt.dispatch_function_at(ctx.pc);
        if (function == nullptr || step >= kMaxSteps) {
            rt.stop("call_guest(" + psprecomp::hex32(address) + "): no function at " + psprecomp::hex32(ctx.pc) +
                    " or no return");
            return {};
        }
        function(rt, ctx);
        ctx.gpr[0] = 0u;
        if (kernel_isolation_broken()) return {};  // a harness case gave up; its result is discarded
        if (rt.stopped()) return {};  // the callee stopped the runtime: this call ends, the next one throws
        // Back here: a thread switch inside the callee is over. Suspending again would only cost a dispatch more than a direct call.
        if (ctx.pc == sentinel && fiber::on_fiber()) generation = psprecomp::runtime_thread_switch_generation();
        (void)rt.dispatch_boundary(ctx);  // as the dispatcher: time advances, a poll lets other threads run
        if (!psprecomp::runtime_thread_switch_generation_matches(generation)) {
            if (!fiber::on_fiber()) {
                rt.stop("call_guest(" + psprecomp::hex32(address) +
                        "): the callee switched PSP threads outside a fiber (harness diff run?)");
                return {};
            }
            fiber::suspend(ctx);  // back when this thread returns to `sentinel`
            generation = psprecomp::runtime_thread_switch_generation();
        }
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
