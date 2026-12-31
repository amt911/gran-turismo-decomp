// The game's program as the console sees it: one module loaded, its places and sizes, and its way to end itself. (Sony's
// libraries are modules too on a PSP; here they are this host, and no list has them.)
#pragma once

#include "gt/memory_access.hpp"
#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace gt::own_module {

inline constexpr std::uint32_t kId = 0x112u;
// The reason of a run that the game itself ended: a normal end.
inline constexpr std::string_view kEnded = "The game ended itself";

struct Part {
    std::uint32_t address{};
    std::uint32_t size{};
};

struct Module {
    std::string name;
    std::uint16_t attributes{};
    std::array<std::uint8_t, 2> version{};
    std::uint32_t entry{};
    std::uint32_t gp{};
    std::vector<Part> parts;  // at most four, as the console's own record has
    std::uint32_t code_bytes{};
    std::uint32_t data_bytes{};
    std::uint32_t zero_bytes{};  // of variables that start at 0
};

Module describe(const psprecomp::Elf32Image &program, const psprecomp::PspModuleInfo &info, std::uint32_t load_base);

// The record of sceKernelQueryModuleInfo, at `at`: there is memory for all of it.
inline constexpr std::uint32_t kInfoBytes = 0x60u;
void write_info(gt::Memory &memory, std::uint32_t at, const Module &module);

} // namespace gt::own_module
