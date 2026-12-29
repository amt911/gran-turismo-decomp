// The console with its wireless switch off. What needs a network is in absent_answers.cpp.
#include "platform/answers.hpp"
#include "platform/console.hpp"

#include <array>

namespace gt {

s32 host::net_init(u32, u32, u32, u32, u32) { return 0; }
u32 host::wlan_get_switch_state() { return 0u; }

s32 host::wlan_get_ether_addr(u32 address) {
    constexpr std::array<std::uint8_t, 6> kOurs{0x02u, 0u, 0u, 0u, 0u, 0x01u};  // one that no maker of cards uses
    if (memory().contains(address, sizeof kOurs)) store(address, kOurs);
    return 0;
}

}  // namespace gt
