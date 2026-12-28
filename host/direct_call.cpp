#include "direct_call.hpp"

#include <algorithm>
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

struct Imports {
    std::uint32_t first = 1u, last = 0u;  // none
};
Imports imports;
SystemCallObserver observer = nullptr;

void apply_to_system_calls() {
    const auto &table = directs();
    system_calls_direct = imports.first <= imports.last && std::none_of(table.lower_bound(imports.first), table.upper_bound(imports.last),
                                                                        [](const auto &entry) { return entry.second.held; });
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
    apply_to_system_calls();
}

void allow_direct_system_calls(std::uint32_t first, std::uint32_t last) {
    imports = {first, last};
    apply_to_system_calls();
}

void watch_system_calls(SystemCallObserver hears) { observer = hears; }
void note_system_call(std::uint32_t import) {
    if (observer != nullptr) observer(import);
}

void after_direct_call(Game &game) {
    if (game.rt.stopped()) return;  // the callee stopped the game: this call ends, the next one throws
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
