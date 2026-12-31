// A thread of the game for a test: a body with a C++ stack of its own, where the game's addresses reach. The test links host/platform/turns.cpp.
#pragma once

#include "direct_call.hpp"
#include "guest_call.hpp"
#include "platform/turns.hpp"

#include <functional>

constexpr std::int32_t kTestThread = 1000, kOtherThread = 1001;

// Runs the body on a thread until it ends, and gives the registers that it leaves. One that the end of the game stops is over too.
inline psprecomp::AllegrexContext on_a_thread(psprecomp::Runtime &rt, const std::function<void(gt::Game &)> &body) {
    psprecomp::AllegrexContext registers{};
    registers.gpr[29] = 0x09F00000u;
    gt::turns::start(kTestThread, [&] {
        gt::Game game{rt, registers};
        try {
            body(game);
        } catch (const gt::GuestStopped &) {
        }
        gt::turns::leave();
    });
    gt::turns::run(kTestThread);
    return registers;
}

// Another thread that runs `work` each time that it is given the turn, and gives it back.
inline void other_thread(const std::function<void()> &work) {
    gt::turns::start(kOtherThread, [work] {
        for (;;) {
            work();
            gt::turns::give(kTestThread);
        }
    });
}
