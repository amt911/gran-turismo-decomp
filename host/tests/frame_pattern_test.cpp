// A build with GT_FRAME_PATTERN: every byte of a new frame is the one the environment says (CMakeLists.txt runs this with two of them, in both forms).
#include <cstdio>
#include <cstdlib>

#include "game_window.hpp"
#include "gt/locals.hpp"

namespace {

constexpr gt::u32 kStackTop = 0x09FF0000u;

int wrong_local(gt::Game &game, unsigned expected) {
    static_cast<void>(game);
    GT_FRAME(0x20u);
    GT_LOCAL(gt::u32, first, 0u);
    GT_LOCAL(gt::u8, last, 0x1Fu);
    const bool good = first == expected * 0x01010101u && last == expected;
    first = 1u;  // so that a second frame in the same place cannot be right by chance
    last = 1u;
    return good ? 0 : 1;
}

int wrong_shared(gt::Game &game, unsigned expected) {
    GT_SHARED_FRAME(0x20u);
    auto &memory = game.rt.memory();
    const bool good = memory.load32(frame.at(0u)) == expected * 0x01010101u && memory.load8(frame.at(0x1Fu)) == expected && memory.load8(kStackTop) == 0u;
    memory.store32(frame.at(0u), 1u);
    memory.store8(frame.at(0x1Fu), 1u);
    return good ? 0 : 1;
}

int wrong_variable(gt::Game &game, unsigned expected) {
    gt::GuestVarFrame frame(game.ctx, 0x10u);
    const gt::u32 block = frame.alloca_bytes(0x40u, 15u, 4u);
    auto &memory = game.rt.memory();
    const bool good = memory.load32(block) == expected * 0x01010101u && memory.load32(frame.at(0xCu)) == expected * 0x01010101u;
    memory.store32(block, 1u);
    memory.store32(frame.at(0xCu), 1u);
    return good ? 0 : 1;
}

} // namespace

int main(int, char **argv) {
    const unsigned expected = static_cast<unsigned>(std::strtoul(argv[1], nullptr, 0));
#ifdef GT_PLAIN_MEMORY
    const gt::GameWindow window;
    psprecomp::Runtime runtime(window.ram(), window.video());
    // Without a thread the arrays of these functions are in the program's own stack, which no address of the game reaches: only their contents matter here.
#else
    psprecomp::Runtime runtime;
#endif
    gt::use_memory(runtime.memory());
    psprecomp::AllegrexContext context;
    context.gpr[29] = kStackTop;
    gt::Game game{runtime, context};
    int wrong = 0;
    for (int again = 0; again < 2; ++again) wrong += wrong_local(game, expected) + wrong_shared(game, expected) + wrong_variable(game, expected);
    if (wrong != 0) {
        std::fprintf(stderr, "%d new frames are not filled with %#x\n", wrong, expected);
        return 1;
    }
    std::puts("frame_pattern tests passed");
}
