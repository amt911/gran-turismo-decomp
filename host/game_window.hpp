// The PSP's addresses in this program. Game address `a` is at `base() + a`, in a window of 4 GB of addresses.
//
// By default the window starts at 0: an address of the game is a pointer of the program, with nothing to add. A system that does not give the low
// addresses needs GT_POINTER_BASE, which puts the window where there is room (docs/superpowers/specs/2026-12-28-native-memory-design.md).
//
// What the window holds, as on the console: the main memory at 0x08000000 and the video memory at 0x04000000 (its 2 MB, four times in a row),
// and both once more with 0x40000000 (without cache) and with 0x80000000 (the kernel's) added. And what the console does not have: 63 MB at 0x00100000 for
// the stacks of the threads (host/platform/turns.hpp). There, because the graphics chip's addresses have 28 bits, and because the game's memset and memcpy take
// an address with bit 26 for video memory, and leave its blocks of 64 bytes as they were: at 0x0C000000 they did that with local variables. The rest
// of the addresses have nothing: reading there is a fault.
#pragma once

#include <cstdint>
#include <span>

namespace gt {

class GameWindow {
public:
    // Throws std::runtime_error when an address that it needs is taken, and says which.
    explicit GameWindow(std::uint32_t ram_bytes = 32u * 1024u * 1024u);
    ~GameWindow();
    GameWindow(const GameWindow &) = delete;
    GameWindow &operator=(const GameWindow &) = delete;

    std::span<std::uint8_t> ram() const { return ram_; }
    std::span<std::uint8_t> video() const { return video_; }
    static constexpr std::uint32_t kStacks = 0x00100000u;
    std::span<std::uint8_t> stacks() const { return stacks_; }
    std::uint8_t *base() const { return base_; }

private:
    void release();

    std::uint8_t *base_{};
    std::span<std::uint8_t> ram_{}, video_{}, stacks_{};
    std::span<std::uint8_t> views_[16]{};  // everything mapped, to give it back
    unsigned view_count_{};
};

}  // namespace gt
