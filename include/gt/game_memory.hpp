// Where the game's memory is. One game runs per process; the host says where at start, with gt::use_memory (gt/memory.hpp).
//
// Two forms, as the structs of gt/memory.hpp. Checked (the default): every access goes through GuestMemory. Plain (GT_PLAIN_MEMORY): the memory is
// where the PSP has it (host/game_window.hpp), so an address of the game is an address of this program; with GT_POINTER_BASE, for a system
// that does not give those addresses, one number is added.
#pragma once

#include "psprecomp/guest_memory.hpp"

#include <cstdint>
#include <cstring>

namespace gt::detail {

inline psprecomp::GuestMemory *memory = nullptr;

#ifdef GT_PLAIN_MEMORY

#ifdef GT_POINTER_BASE
inline std::uintptr_t window = 0u;
#else
inline constexpr std::uintptr_t window = 0u;
#endif

inline std::uint8_t *place(std::uint32_t address) { return reinterpret_cast<std::uint8_t *>(window + address); }

// The memory for an access without a type, with the names of GuestMemory. An address without memory is a fault.
struct PlainAccess {
    template <typename V>
    static V load(std::uint32_t address) {
        V value;
        std::memcpy(&value, place(address), sizeof(value));
        return value;
    }
    template <typename V>
    static void store(std::uint32_t address, V value) { std::memcpy(place(address), &value, sizeof(value)); }

    static std::uint8_t load8(std::uint32_t address) { return load<std::uint8_t>(address); }
    static std::uint16_t load16(std::uint32_t address) { return load<std::uint16_t>(address); }
    static std::uint32_t load32(std::uint32_t address) { return load<std::uint32_t>(address); }
    static void store8(std::uint32_t address, std::uint8_t value) { store(address, value); }
    static void store16(std::uint32_t address, std::uint16_t value) { store(address, value); }
    static void store32(std::uint32_t address, std::uint32_t value) { store(address, value); }
};
template <typename Runtime>
PlainAccess by_address(Runtime &) { return {}; }

#else

template <typename Runtime>
psprecomp::GuestMemory &by_address(Runtime &rt) { return rt.memory(); }

#endif

}  // namespace gt::detail
