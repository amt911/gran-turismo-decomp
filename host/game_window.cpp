#include "game_window.hpp"

#include <array>
#include <cstdio>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <cerrno>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace gt {
namespace {

constexpr std::uint32_t kRam = 0x08000000u, kVideo = 0x04000000u, kVideoBytes = 2u * 1024u * 1024u, kVideoTimes = 4u;
constexpr std::uint32_t kStacksBytes = kVideo - GameWindow::kStacks;
constexpr std::array<std::uint32_t, 3> kViews{0u, 0x40000000u, 0x80000000u};
#ifdef GT_POINTER_BASE
constexpr std::uint64_t kWindowBytes = 0x100000000u + 0x1000000u;  // every address, and a field after the last one
#endif

std::string hexadecimal(std::uint64_t value) {
    char text[20];
    std::snprintf(text, sizeof(text), "0x%08llX", static_cast<unsigned long long>(value));
    return text;
}

[[noreturn]] void taken(std::uint32_t address, std::size_t bytes) {
    throw std::runtime_error("the addresses " + hexadecimal(address) + "-" + hexadecimal(address + std::uint64_t{bytes}) +
                             " are not free in this process: the game's memory goes there (build with GT_POINTER_BASE to put it elsewhere)");
}

#ifdef _WIN32

using Block = HANDLE;
Block new_block(std::size_t bytes) {
    const HANDLE block = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0u, static_cast<DWORD>(bytes), nullptr);
    if (block == nullptr) throw std::runtime_error("no memory for the game");
    return block;
}
void close_block(Block block) { CloseHandle(block); }
const Block kNoBlock = nullptr;  // memory of one place alone
bool map(Block block, std::uint8_t *at, std::size_t bytes) {
    if (block == kNoBlock) return VirtualAlloc(at, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) == at;
    return MapViewOfFileEx(block, FILE_MAP_ALL_ACCESS, 0u, 0u, bytes, at) == at;
}
void unmap(std::span<std::uint8_t> view) {
    if (!UnmapViewOfFile(view.data())) VirtualFree(view.data(), 0u, MEM_RELEASE);
}

#else

using Block = int;
Block new_block(std::size_t bytes) {
    const int block = static_cast<int>(syscall(SYS_memfd_create, "game", MFD_CLOEXEC));  // Android's library has the function since 11 only, its kernel before
    if (block < 0 || ftruncate(block, static_cast<off_t>(bytes)) != 0) throw std::runtime_error("no memory for the game");
    return block;
}
void close_block(Block block) { close(block); }
constexpr Block kNoBlock = -1;  // memory of one place alone, which is taken as it is used
bool map(Block block, std::uint8_t *at, std::size_t bytes) {
#ifdef GT_POINTER_BASE
    constexpr int kPlace = MAP_FIXED;  // inside the window, which is ours
#else
    constexpr int kPlace = MAP_FIXED_NOREPLACE;
#endif
    const int kind = block == kNoBlock ? MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE : MAP_SHARED;
    void *got = mmap(at, bytes, PROT_READ | PROT_WRITE, kind | kPlace, block, 0);
    if (got == MAP_FAILED) return false;
    if (got != at) {  // a kernel older than MAP_FIXED_NOREPLACE takes the address as a wish
        munmap(got, bytes);
        return false;
    }
    if (block != kNoBlock) madvise(got, bytes, MADV_HUGEPAGE);
    return true;
}
void unmap(std::span<std::uint8_t> view) { munmap(view.data(), view.size()); }

#endif

}  // namespace

GameWindow::GameWindow(std::uint32_t ram_bytes) {
#ifdef GT_POINTER_BASE
#ifdef _WIN32
#error "GT_POINTER_BASE is not written for Windows, which has not needed it"
#endif
    void *window = mmap(nullptr, kWindowBytes, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (window == MAP_FAILED) throw std::runtime_error("no 4 GB of addresses for the game's memory");
    base_ = static_cast<std::uint8_t *>(window);
#endif
    const Block ram = new_block(ram_bytes), video = new_block(kVideoBytes);
    const auto place = [this](Block block, std::uint32_t address, std::uint32_t bytes) {
        std::uint8_t *at = reinterpret_cast<std::uint8_t *>(reinterpret_cast<std::uintptr_t>(base_) + address);
        if (!map(block, at, bytes)) return false;
        views_[view_count_++] = {at, bytes};
        return true;
    };
    std::uint32_t failed = 0u, failed_bytes = 0u;  // the first address that could not be had
    const auto need = [&](Block block, std::uint32_t address, std::uint32_t bytes) {
        if (failed == 0u && !place(block, address, bytes)) failed = address, failed_bytes = bytes;
    };
    for (const std::uint32_t view : kViews) {
        need(ram, view + kRam, ram_bytes);
        for (std::uint32_t i = 0u; i < kVideoTimes; ++i) need(video, view + kVideo + i * kVideoBytes, kVideoBytes);
    }
    need(kNoBlock, kStacks, kStacksBytes);
    close_block(ram);
    close_block(video);
    if (failed != 0u) {
        release();
        taken(failed, failed_bytes);
    }
    ram_ = views_[0];
    video_ = views_[1];
    stacks_ = views_[view_count_ - 1u];
}

GameWindow::~GameWindow() { release(); }

void GameWindow::release() {
#ifdef GT_POINTER_BASE
    munmap(base_, kWindowBytes);
#else
    for (unsigned i = 0u; i < view_count_; ++i) unmap(views_[i]);
#endif
    view_count_ = 0u;
}

}  // namespace gt
