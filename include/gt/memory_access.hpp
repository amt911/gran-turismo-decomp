// The game's memory for whoever has an address and not a pointer: the host's readers of lists and pictures, the mods, the dumps.
//
// `gt::Memory` has one name and two classes. In the program that compares with the original (and in every one with recompiled code) it is the
// recompiler's emulated memory. In the program that is played it is this one: the memory is where the PSP has it (host/game_window.hpp), so an address
// is a pointer, and what is left is to say no to an address that has nothing (docs/superpowers/plans/2026-12-31-no-emulated-memory.md).
#pragma once

#include "psprecomp/common.hpp"
#ifndef GT_OWN_RUNTIME
#include "psprecomp/guest_memory.hpp"
#endif

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <span>
#include <string>

namespace gt {

class PlacedMemory {
public:
    static constexpr std::uint32_t kVideo = 0x04000000u, kVideoSize = 0x200000u, kVideoSpan = 4u * kVideoSize;  // the same 2 MB, four times in a row
    static constexpr std::uint32_t kMain = 0x08000000u;

    // `base` is where this program has the game's address 0. Everything is mapped and stays so while this lives.
    PlacedMemory(std::uint8_t *base, std::uint32_t main_bytes) : base_(reinterpret_cast<std::uintptr_t>(base)), main_bytes_(main_bytes) {
        if (main_bytes < kLongestValue) throw psprecomp::Error("The game needs more memory than that");
    }
    PlacedMemory(const PlacedMemory &) = delete;
    PlacedMemory &operator=(const PlacedMemory &) = delete;

    // One more piece that the console does not have, already at its place: the stacks of the threads.
    void give(std::uint32_t address, std::span<std::uint8_t> memory) {
        if (memory.data() != place(canonical(address))) throw psprecomp::Error("The memory given for " + hexadecimal(address) + " is not at its place");
        given_ = address, given_bytes_ = static_cast<std::uint32_t>(memory.size());
    }

    [[nodiscard]] std::uint32_t size() const noexcept { return main_bytes_; }
    [[nodiscard]] std::uint32_t vram_size() const noexcept { return kVideoSize; }
    // Without the bits that say how the PSP reaches it (without cache, as the kernel).
    [[nodiscard]] static constexpr std::uint32_t canonical(std::uint32_t address) noexcept { return address & 0x1FFFFFFFu; }

    [[nodiscard]] bool contains(std::uint32_t address, std::size_t length = 1u) const noexcept {
        const std::uint32_t at = canonical(address);
        return inside(at, length, kMain, main_bytes_) || (at != kVideo + kVideoSpan && inside(at, length, kVideo, kVideoSpan)) || inside(at, length, given_, given_bytes_);
    }
    // `length` bytes in a row, or null. The end of the video memory is an end, although its first bytes come again after it.
    [[nodiscard]] std::uint8_t *raw_pointer(std::uint32_t address, std::size_t length) const noexcept {
        const std::uint32_t at = canonical(address);
        const bool video = at - kVideo < kVideoSpan;
        if (!contains(address, length) || (video && (at - kVideo) % kVideoSize + length > kVideoSize)) return nullptr;
        return video ? place(kVideo + (at - kVideo) % kVideoSize) : place(at);
    }

    [[nodiscard]] std::uint8_t load8(std::uint32_t address) const { return load<std::uint8_t>(address); }
    [[nodiscard]] std::uint16_t load16(std::uint32_t address) const { return load<std::uint16_t>(address); }
    [[nodiscard]] std::uint32_t load32(std::uint32_t address) const { return load<std::uint32_t>(address); }
    void store8(std::uint32_t address, std::uint8_t value) { store(address, value); }
    void store16(std::uint32_t address, std::uint16_t value) { store(address, value); }
    void store32(std::uint32_t address, std::uint32_t value) { store(address, value); }

    void memory_barrier() const noexcept { std::atomic_thread_fence(std::memory_order_seq_cst); }

    // The names by which the drawing library asks for the same (lcs-recomp's ge_renderer.cpp).
    static constexpr std::uint32_t kVramPhysicalBase = kVideo;
    [[nodiscard]] std::uint8_t aot_load8(std::uint32_t address) const { return load8(address); }
    [[nodiscard]] std::uint16_t aot_load16(std::uint32_t address) const { return load16(address); }
    [[nodiscard]] std::uint32_t aot_load32(std::uint32_t address) const { return load32(address); }
    void aot_store16(std::uint32_t address, std::uint16_t value) { store16(address, value); }
    void aot_store32(std::uint32_t address, std::uint32_t value) { store32(address, value); }

    void copy_in(std::uint32_t address, std::span<const std::uint8_t> data) {
        std::uint8_t *to = checked(address, data.size());
        // In order, 2 MB at a time: what is longer than the video memory writes its first bytes twice, and the last ones stay.
        for (std::size_t piece; !data.empty(); data = data.subspan(piece), to += piece) {
            piece = std::min<std::size_t>(data.size(), kVideoSize);
            std::memmove(to, data.data(), piece);
        }
    }
    void copy_out(std::uint32_t address, std::span<std::uint8_t> data) const {
        if (const std::uint8_t *from = checked(address, data.size()); !data.empty()) std::memmove(data.data(), from, data.size());
    }
    void zero(std::uint32_t address, std::size_t length) {
        if (std::uint8_t *to = checked(address, length); length != 0u) std::memset(to, 0, length);
    }

    [[nodiscard]] std::string read_c_string(std::uint32_t address, std::size_t most = 256u) const {
        std::string text;
        for (std::size_t i = 0u; i < most; ++i) {
            const char letter = static_cast<char>(load8(address + static_cast<std::uint32_t>(i)));
            if (letter == '\0') return text;
            text.push_back(letter);
        }
        throw psprecomp::Error("Unterminated text of the game at " + hexadecimal(address));
    }
    [[nodiscard]] std::span<const std::uint8_t> bytes() const noexcept { return {place(kMain), main_bytes_}; }
    [[nodiscard]] std::span<const std::uint8_t> vram_bytes() const noexcept { return {place(kVideo), kVideoSize}; }

private:
    // Without adding: an address near the end and a long length would come out small.
    static bool inside(std::uint32_t at, std::size_t length, std::uint32_t from, std::uint32_t bytes) noexcept {
        return at >= from && at - from <= bytes && length <= bytes - (at - from) && bytes != 0u;
    }
    static std::string hexadecimal(std::uint32_t address) {
        char text[11];
        std::snprintf(text, sizeof text, "0x%08X", static_cast<unsigned>(address));
        return text;
    }
    [[nodiscard]] std::uint8_t *place(std::uint32_t at) const noexcept { return reinterpret_cast<std::uint8_t *>(base_ + at); }
    static constexpr std::uint32_t kLongestValue = 4u;
    [[noreturn, gnu::noinline, gnu::cold]] static void refuse(std::uint32_t address) { throw psprecomp::Error("The game has no memory at " + hexadecimal(address)); }
    [[nodiscard]] std::uint8_t *checked(std::uint32_t address, std::size_t length) const {
        if (!contains(address, length)) refuse(address);
        return place(canonical(address));
    }
    // One value. The drawing reads and writes millions of them, so the two usual places take one comparison each; `checked` says the rest.
    template <typename V>
    [[nodiscard]] std::uint8_t *one(std::uint32_t address) const {
        static_assert(sizeof(V) <= kLongestValue);
        const std::uint32_t at = canonical(address);
        if (at - kMain <= main_bytes_ - sizeof(V)) [[likely]] return place(at);
        if (at - kVideo <= kVideoSpan - sizeof(V)) return place(at);
        return checked(address, sizeof(V));
    }
    template <typename V>
    [[nodiscard]] V load(std::uint32_t address) const {
        V value;
        std::memcpy(&value, one<V>(address), sizeof value);
        return value;
    }
    template <typename V>
    void store(std::uint32_t address, V value) { std::memcpy(one<V>(address), &value, sizeof value); }

    std::uintptr_t base_;
    std::uint32_t main_bytes_, given_ = 0u, given_bytes_ = 0u;
};

#ifdef GT_OWN_RUNTIME
using Memory = PlacedMemory;
#else
using Memory = psprecomp::GuestMemory;
#endif

}  // namespace gt
