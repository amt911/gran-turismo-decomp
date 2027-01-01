// What the game throws, as a C++ exception (docs/superpowers/specs/2026-12-31-last-22-design.md). The original walks the PSP's stack with tables; here the
// functions on the way give back what they hold, as C++ does.
//
//     catching(game, [&] { read_a_number(game, stream); }, [&](u32 exception) { ... });   // the handler runs with nothing of the body left
//
// Only in the program that is played with every function decompiled (`exceptions_in_cpp`). In a case of the gate, and with recompiled code on the way, a throw goes
// to the original's unwinder, where the gate compares it, and `catching` is only its body.
#pragma once

#include "jump_out.hpp"

#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <string>
#include <utility>

namespace gt {

constexpr std::uint32_t kUnwinderRaise = 0x08B758A4u, kUnwinderRaiseAgain = 0x08B75B04u;

struct GameException {
    std::uint32_t exception;  // the address that the original gives to its unwinder: 0x20 before the object that was thrown
};

class Catches {
public:
    Catches() : before_(call_place.caught) { call_place.caught = true; }
    ~Catches() { call_place.caught = before_; }
    Catches(const Catches &) = delete;
    Catches &operator=(const Catches &) = delete;

private:
    bool before_;
};

// Runs `body`, and `handler` with the exception when one comes out of it. The handler may throw again: that one goes further out. What the body gives back is
// given back; the handler gives back the same type.
template <typename Body, typename Handler>
auto catching(Game &game, Body &&body, Handler &&handler) -> decltype(body()) {
    if (!exceptions_in_cpp) return std::forward<Body>(body)();
    const CallersRegisters callers(game.ctx);
    std::uint32_t caught = 0u;
    try {
        const Catches open;
        return std::forward<Body>(body)();
    } catch (const GameException &exception) {
        caught = exception.exception;
    }
    callers.give_back(game.ctx);
    return std::forward<Handler>(handler)(caught);
}

// What a function gives back only when an exception goes through it.
template <typename CleanUp>
class OnException {
public:
    explicit OnException(CleanUp clean_up) : clean_up_(std::move(clean_up)), before_(std::uncaught_exceptions()) {}
    ~OnException() {
        if (exceptions_in_cpp && std::uncaught_exceptions() > before_) clean_up_();
    }
    OnException(const OnException &) = delete;
    OnException &operator=(const OnException &) = delete;

private:
    CleanUp clean_up_;
    int before_;
};

// Throws to the innermost `catching`. Comes back when nobody catches, as the original's unwinder: whoever threw ends the program then, and the log says what it was.
inline void raise(Game &game, std::uint32_t exception) {
    auto &memory = game.rt.memory();
    memory.store32(exception - 8u, exception + 0x20u);  // the object, for begin_catch to give: the original's unwinder writes it on the way
    if (call_place.caught) throw GameException{exception};
    std::string name;  // of the type of the object that was thrown, as the compiler wrote it
    for (std::uint32_t at = memory.load32(memory.load32(exception - 0x30u) + 4u); name.size() < 100u && memory.load8(at) != 0u; ++at) name += static_cast<char>(memory.load8(at));
    std::cerr << "[game] it threw " << name << " and nobody catches it\n";
}

// The call that a function ends with when it does not come back from it: what throws, or ends the program. In a case of the gate the original's unwinder reads the
// stack of this function, so its frame stays there and the return address is the original's.
template <typename AnyFrame>
void leave_through(Game &game, AnyFrame &frame, std::uint32_t function, std::uint32_t return_address, std::initializer_list<std::uint32_t> arguments) {
    if (exceptions_in_cpp) {
        (void)call_guest(game.rt, game.ctx, function, arguments);
        return;
    }
    if constexpr (requires { frame.leave_by_throw(); }) frame.leave_by_throw();
    else frame.release();
    game.ctx.gpr[31] = return_address;
    tail_call(game.ctx, function, arguments);
}

} // namespace gt
