// gt::PlacedMemory against the recompiler's emulated memory: each operation, at each edge, on both; the answers, the errors and the bytes left are the
// same. Built twice: with the window at 0 and, with GT_POINTER_BASE, anywhere.
#include "gt/memory_access.hpp"

#include "game_window.hpp"
#include "psprecomp/guest_memory.hpp"

#include <cstdio>
#include <optional>
#include <random>
#include <vector>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
int failures = 0;

void check(bool condition, const char *what, u32 address = 0u, std::size_t length = 0u) {
    if (condition) return;
    if (++failures < 30) std::fprintf(stderr, "FAIL: %s at %08X, %zu bytes\n", what, address, length);
}

template <typename F>
auto answer(F what) -> std::optional<decltype(what())> {
    try {
        return what();
    } catch (const psprecomp::Error &) {
        return std::nullopt;
    }
}

// Both write in the same memory, so what the first leaves would hide what the second does not: the bytes are put back in between.
template <typename F>
void compare_write(psprecomp::GuestMemory &old, gt::PlacedMemory &placed, u32 at, std::size_t length, const char *what, F write) {
    const bool there = old.contains(at, length) && length != 0u;
    std::vector<u8> before(there ? length : 0u), first(before.size()), second(before.size());
    if (there) old.copy_out(at, before);
    const auto one = answer([&] { return write(old), 0; });
    if (there) old.copy_out(at, first), old.copy_in(at, before);
    const auto two = answer([&] { return write(placed), 0; });
    if (there) old.copy_out(at, second);
    check(one == two, what, at, length);
    if (first != second) std::fputs("what it left: ", stderr), check(false, what, at, length);
}

constexpr u32 kGiven = gt::GameWindow::kStacks, kGivenBytes = 0x4000u;

void compare(psprecomp::GuestMemory &old, gt::PlacedMemory &placed, u32 ram, std::mt19937 &random) {
    std::vector<u32> places;
    for (const u32 edge : {0u, kGiven, kGiven + kGivenBytes, 0x04000000u, 0x04200000u, 0x04600000u, 0x04800000u, 0x08000000u, 0x08000000u + ram, 0x1FFFFFFFu, 0x08345678u})
        for (int near = -9; near <= 9; ++near)
            for (const u32 view : {0u, 0x20000000u, 0x40000000u, 0x80000000u, 0xE0000000u}) places.push_back((edge + static_cast<u32>(near)) | view);
    for (const u32 at : places) {
        check(answer([&] { return old.load8(at); }) == answer([&] { return placed.load8(at); }), "load8", at);
        check(answer([&] { return old.load16(at); }) == answer([&] { return placed.load16(at); }), "load16", at);
        check(answer([&] { return old.load32(at); }) == answer([&] { return placed.load32(at); }), "load32", at);
        check(answer([&] { return old.read_c_string(at, 6u); }) == answer([&] { return placed.read_c_string(at, 6u); }), "read_c_string", at);
        const u32 value = random();
        compare_write(old, placed, at, 1u, "store8", [&](auto &memory) { memory.store8(at, static_cast<u8>(value)); });
        compare_write(old, placed, at, 2u, "store16", [&](auto &memory) { memory.store16(at, static_cast<std::uint16_t>(value)); });
        compare_write(old, placed, at, 4u, "store32", [&](auto &memory) { memory.store32(at, value); });
        for (const std::size_t length : {std::size_t{0u}, std::size_t{1u}, std::size_t{7u}, std::size_t{64u}, std::size_t{0x200000u}, std::size_t{0x200001u}}) {
            check(old.contains(at, length) == placed.contains(at, length), "contains", at, length);
            const u8 *a = old.raw_pointer(at, length), *b = placed.raw_pointer(at, length);
            check(length == 0u || a == b, "raw_pointer", at, length);
            std::vector<u8> data(length), first(length, 1u), second(length, 1u);
            for (u8 &byte : data) byte = static_cast<u8>(random());
            check(answer([&] { return old.copy_out(at, first), 0; }) == answer([&] { return placed.copy_out(at, second), 0; }) && first == second, "copy_out", at, length);
            compare_write(old, placed, at, length, "copy_in", [&](auto &memory) { memory.copy_in(at, data); });
            if (length <= 64u) compare_write(old, placed, at, length, "zero", [&](auto &memory) { memory.zero(at, length); });
        }
    }
}

void run(u32 megabytes) {
    gt::GameWindow window(megabytes << 20u);
    psprecomp::GuestMemory old(window.ram(), window.video());
    old.give(kGiven, window.stacks().first(kGivenBytes));
    gt::PlacedMemory placed(window.base(), megabytes << 20u);
    check(!placed.contains(kGiven), "nothing is there before it is given");
    placed.give(kGiven, window.stacks().first(kGivenBytes));
    check(!answer([&] { return placed.give(kGiven, window.ram().first(16u)), 0; }), "memory that is somewhere else is not given");
    std::mt19937 random(megabytes);
    compare(old, placed, megabytes << 20u, random);

    check(placed.size() == old.size() && placed.vram_size() == old.vram_size(), "the sizes");
    check(placed.bytes().data() == old.bytes().data() && placed.bytes().size() == old.bytes().size(), "the main memory whole");
    check(placed.vram_bytes().data() == old.vram_bytes().data() && placed.vram_bytes().size() == old.vram_bytes().size(), "the video memory whole");

    // A piece that does not fit is refused whole, with nothing of it written.
    const u32 end = 0x08000000u + (megabytes << 20u);
    placed.store32(end - 4u, 0x11223344u);
    const std::vector<u8> eight(8u, 0xEEu);
    check(!answer([&] { return placed.copy_in(end - 4u, eight), 0; }) && placed.load32(end - 4u) == 0x11223344u, "what does not fit leaves nothing");
    // The emulated memory says yes to this one: its sum goes around.
    check(!placed.contains(0x08000010u, ~std::size_t{0u}) && placed.raw_pointer(0x08000010u, ~std::size_t{0u}) == nullptr, "a length that goes around");
    // The same bytes from its four places and its views.
    placed.store32(0x04000040u, 0xCAFEF00Du);
    check(placed.load32(0x44200040u) == 0xCAFEF00Du && placed.load32(0x04600040u) == 0xCAFEF00Du, "the views of the video memory");
    try {
        (void)placed.load32(0x00000004u);
        check(false, "an address without memory");
    } catch (const psprecomp::Error &error) {
        check(std::string(error.what()).find("0x00000004") != std::string::npos, "the error says the address");
    }
}

}  // namespace

int main() {
    run(32u);
    run(64u);
    if (failures == 0) std::puts("memory_access: ok");
    return failures == 0 ? 0 : 1;
}
