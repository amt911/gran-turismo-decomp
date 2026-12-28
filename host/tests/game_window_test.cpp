// Unit tests of the window of PSP addresses (host/game_window.hpp). Built twice: at 0 and, with GT_POINTER_BASE, anywhere.
#include "game_window.hpp"

#include "psprecomp/runtime.hpp"

#include <csignal>
#include <cstdio>
#include <exception>
#include <memory>
#include <string>

#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

template <typename F>
bool faults(F what) {
    std::fflush(nullptr);
    const pid_t child = fork();
    if (child == 0) {
        std::signal(SIGSEGV, SIG_DFL);
        what();
        _exit(0);
    }
    int status = 0;
    waitpid(child, &status, 0);
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGSEGV;
}

std::string refused() {
    try {
        const gt::GameWindow window;
    } catch (const std::exception &e) {
        return e.what();
    }
    return "";
}

}  // namespace

int main() {
    auto window = std::make_unique<gt::GameWindow>();
    const auto at = [&](std::uint32_t address) -> volatile std::uint32_t & {
        return *reinterpret_cast<volatile std::uint32_t *>(reinterpret_cast<std::uintptr_t>(window->base()) + address);
    };
#ifdef GT_POINTER_BASE
    check(window->base() != nullptr, "the window is somewhere");
#else
    check(window->base() == nullptr, "an address is a pointer");
#endif
    check(window->ram().size() == 0x2000000u && window->video().size() == 0x200000u, "32 MB and 2 MB");
    check(window->ram().data() == reinterpret_cast<const volatile std::uint8_t *>(&at(0x08000000u)), "the main memory is at 0x08000000");
    check(window->video().data() == reinterpret_cast<const volatile std::uint8_t *>(&at(0x04000000u)), "the video memory is at 0x04000000");
    check(at(0x08900000u) == 0u && at(0x09FFFFFCu) == 0u, "it starts empty, to its last word");

    at(0x08900000u) = 0x11223344u;
    check(at(0x48900000u) == 0x11223344u && at(0x88900000u) == 0x11223344u, "the same memory without cache and for the kernel");
    at(0x48900004u) = 5u;
    check(at(0x08900004u) == 5u, "and what is written there");
    at(0x04000010u) = 6u;
    check(at(0x04200010u) == 6u && at(0x04600010u) == 6u && at(0x44000010u) == 6u, "the video memory repeats");

    check(faults([&] { at(0x10u) = 1u; }) && faults([&] { at(0x0A000000u) = 1u; }) && faults([&] { at(0x07FFFFFCu) = 1u; }), "nothing around");
    check(!faults([&] { at(0x08900000u) = 0x11223344u; }), "and a good address is good");

    // GuestMemory over the window: the same bytes, whoever writes them.
    psprecomp::Runtime runtime(window->ram(), window->video());
    auto &memory = runtime.memory();
    check(memory.load32(0x08900000u) == 0x11223344u && memory.load32(0x04000010u) == 6u, "GuestMemory reads what a pointer wrote");
    memory.store32(0x08900008u, 7u);
    memory.store32(0x44000014u, 8u);
    check(at(0x08900008u) == 7u && at(0x04000014u) == 8u, "and a pointer what GuestMemory wrote");
    check(memory.size() == 0x2000000u && memory.vram_size() == 0x200000u && memory.raw_pointer(0x08000000u, 4u) == window->ram().data(), "its sizes");

    // The stacks of the threads: memory of the window that the PSP does not have.
    const auto stacks = window->stacks();
    check(stacks.size() == 0x3F00000u && stacks.data() == reinterpret_cast<const volatile std::uint8_t *>(&at(0x00100000u)), "63 MB at 0x00100000");
    // The game's memset (08B36018) and memcpy take an address with bit 26 for video memory and leave its blocks of 64 bytes out.
    check(((gt::GameWindow::kStacks | (gt::GameWindow::kStacks + stacks.size() - 1u)) & 0x04000000u) == 0u, "no address of a variable looks like video memory");
    const auto outside = [&](std::uint32_t address) {
        try {
            (void)memory.load32(address);
        } catch (const std::exception &) {
            return memory.raw_pointer(address, 4u) == nullptr && !memory.contains(address, 4u);
        }
        return false;
    };
    check(outside(0x00100000u), "GuestMemory does not know them by itself");
    memory.give(0x00100000u, stacks);
    at(0x00223450u) = 0x99AABBCCu;
    check(memory.load32(0x00223450u) == 0x99AABBCCu && memory.load16(0x00223452u) == 0x99AAu && memory.load8(0x00223451u) == 0xBBu, "and reads them once told");
    check(memory.aot_load32(0x00223450u) == 0x99AABBCCu && memory.raw_pointer(0x00223450u, 4u) == stacks.data() + 0x123450u, "in every way");
    memory.store32(0x03FFFFFCu, 1u);
    memory.aot_store32(0x00100000u, 2u);
    check(at(0x03FFFFFCu) == 1u && at(0x00100000u) == 2u, "from the first word to the last");
    at(0x00223450u) = 0x01020304u;
    memory.aot_copy_lz_match(0x00223454u, 0x00223450u, 4u);
    memory.aot_copy_lz_match(0x08900010u, 0x00223450u, 4u);
    check(at(0x00223454u) == 0x01020304u && at(0x08900010u) == 0x01020304u, "a copy inside them, and one to the main memory");
    check(outside(0x000FFFFCu) && outside(0x0C000000u) && !memory.contains(0x03FFFFFEu, 4u), "and nothing around them");
    psprecomp::Runtime own;
    own.memory().store32(0x08900000u, 1u);
    check(own.memory().load32(0x08900000u) == 1u && at(0x08900000u) == 0x11223344u, "a GuestMemory with its own memory is apart");

#ifndef GT_POINTER_BASE
    const std::string second = refused();
    check(second.find("0x08000000-0x0A000000") != std::string::npos, "a second window is refused, and the message says which addresses");
    check(at(0x08900000u) == 0x11223344u, "and the first one is whole");
    window.reset();
    void *other = mmap(reinterpret_cast<void *>(0x44000000ul), 4096u, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    check(refused().find("0x44000000-") != std::string::npos, "one taken view is enough");
    check(faults([] { *reinterpret_cast<volatile int *>(0x08900000ul) = 1; }), "and what had been mapped is given back");
    munmap(other, 4096u);
    check(refused().empty(), "with everything free it can be made again");
#else
    const gt::GameWindow second;
    check(second.base() != window->base(), "two windows live together");
#endif

    if (failures == 0) std::puts("game_window: all tests passed");
    return failures == 0 ? 0 : 1;
}
