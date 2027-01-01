// The console of a test. The played form has no memory of its own: there it needs the window of the PSP's addresses (host/game_window.hpp).
// One at a time: the window is always at the same addresses.
#pragma once

#include "psprecomp/runtime.hpp"
#ifdef GT_PLAIN_MEMORY
#include "game_window.hpp"
#include "gt/memory_access.hpp"
#endif

namespace gt {

#ifdef GT_PLAIN_MEMORY
struct TestWindow {
    GameWindow window;
};

struct TestRuntime : private TestWindow, public psprecomp::Runtime {
    TestRuntime() : psprecomp::Runtime(window.ram(), window.video()) {
        memory().give(GameWindow::kStacks, window.stacks());
        use_memory(memory());
    }
};
#else
using TestRuntime = psprecomp::Runtime;
#endif

}  // namespace gt
