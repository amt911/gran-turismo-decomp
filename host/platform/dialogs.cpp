// The console's dialogs for a message and for connecting to a network (utility_dialog.hpp), and what a person chose in its menu.
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/dialogs.hpp"
#include "platform/scheduler.hpp"
#include "utility_dialog.hpp"

#include <algorithm>
#include <array>
#include <string_view>

namespace gt {
namespace {

using dialogs::Kind;
using host::memory;

constexpr s32 kNoSuchSetting = static_cast<s32>(0x80110103u);

dialogs::Dialogs dialog;

s32 answer(u32 code) { return static_cast<s32>(code); }

}  // namespace

void host::start_dialogs() { dialog = {}; }

s32 host::utility_msg_dialog_init_start(u32 parameters) { return answer(dialog.start(Kind::Message, memory(), parameters)); }
s32 host::utility_msg_dialog_get_status() { return answer(dialog.status(Kind::Message)); }
s32 host::utility_msg_dialog_update(s32) { return answer(dialog.update(Kind::Message, memory())); }
s32 host::utility_msg_dialog_shutdown_start() { return answer(dialog.shut_down(Kind::Message)); }
s32 host::utility_msg_dialog_abort() { return answer(dialog.abort(Kind::Message)); }
s32 host::utility_netconf_init_start(u32 parameters) { return answer(dialog.start(Kind::Network, memory(), parameters)); }
s32 host::utility_netconf_get_status() { return answer(dialog.status(Kind::Network)); }
s32 host::utility_netconf_update(s32) { return answer(dialog.update(Kind::Network, memory())); }
s32 host::utility_netconf_shutdown_start() { return answer(dialog.shut_down(Kind::Network)); }

s32 host::utility_get_system_param_int(u32 id, u32 value) {
    // From 2: channel of the ad hoc network (0, automatic), power saving of the wireless (no), form of the date (year first), of the time (24 hours), time
    // zone (Greenwich), summer time (no), language (1, English), and the button that accepts (1, the cross).
    constexpr std::array<u32, 8> kChosen{0u, 0u, 0u, 0u, 0u, 0u, 1u, 1u};
    if (!memory().contains(value, 4u) || id < 2u || id - 2u >= kChosen.size()) return kNoSuchSetting;
    memory().store32(value, kChosen[id - 2u]);
    return 0;
}

s32 host::utility_get_system_param_string(u32 id, u32 text, s32) {
    constexpr u32 kNickname = 1u;
    std::array<char, 128> name{};
    if (id != kNickname || !memory().contains(text, sizeof name)) return kNoSuchSetting;
    std::ranges::copy(std::string_view("PLAYER"), name.begin());
    store(text, name);
    return 0;
}

// A module takes about 25 ms to load, and the others run meanwhile (measured in PPSSPP): without it the threads of the start take their turns in another order.
s32 host::utility_load_module(u32) { return static_cast<s32>(threads::pause(25'000u)); }
s32 host::utility_unload_module(u32) { return 0; }

}  // namespace gt
