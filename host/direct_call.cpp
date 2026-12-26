#include "direct_call.hpp"

#include <map>

namespace gt {
namespace {

struct Direct {
    bool *flag = nullptr;  // null: no converted function at this address
    bool allowed = false;
    bool held = false;

    void apply() const {
        if (flag != nullptr) *flag = allowed && !held;
    }
};

std::map<std::uint32_t, Direct> &directs() {  // built by the registrars, before main
    static std::map<std::uint32_t, Direct> table;
    return table;
}

} // namespace

DirectRegistrar::DirectRegistrar(std::uint32_t address, bool *flag) { directs()[address].flag = flag; }

void allow_direct_calls(std::uint32_t address) {
    Direct &direct = directs()[address];
    direct.allowed = true;
    direct.apply();
}

void hold_direct_calls(std::uint32_t address, bool hold) {
    Direct &direct = directs()[address];
    direct.held = hold;
    direct.apply();
}

void after_direct_call(Game &game) {
    // The scheduler saves the thread with the pc it continues at: this fiber's return address, as after a call_guest.
    const std::uint32_t pc = game.ctx.pc;
    const std::uint64_t generation = psprecomp::runtime_thread_switch_generation();
    game.ctx.pc = fiber::on_fiber() ? fiber::return_address() : kCallReturnSentinel;
    (void)game.rt.dispatch_boundary(game.ctx);
    if (!psprecomp::runtime_thread_switch_generation_matches(generation)) {
        if (!fiber::on_fiber()) {
            game.rt.stop("a direct call switched PSP threads outside a fiber");
            throw GuestStopped{};
        }
        fiber::suspend(game.ctx);
    }
    game.ctx.pc = pc;
}

} // namespace gt
