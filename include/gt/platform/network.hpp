// The network: access points and games between consoles. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 net_term = 0x08C7ADF0u;
inline constexpr u32 net_init = 0x08C7ADF8u;
inline constexpr u32 net_adhoc_ptp_close = 0x08C7AE00u;
inline constexpr u32 net_adhoc_ptp_send = 0x08C7AE08u;
inline constexpr u32 net_adhoc_pdp_create = 0x08C7AE10u;
inline constexpr u32 net_adhoc_poll_socket = 0x08C7AE18u;
inline constexpr u32 net_adhoc_pdp_delete = 0x08C7AE20u;
inline constexpr u32 net_adhoc_ptp_open = 0x08C7AE28u;
inline constexpr u32 net_adhoc_ptp_recv = 0x08C7AE30u;
inline constexpr u32 net_adhoc_ptp_accept = 0x08C7AE38u;
inline constexpr u32 net_adhoc_term = 0x08C7AE40u;
inline constexpr u32 net_adhoc_pdp_send = 0x08C7AE48u;
inline constexpr u32 net_adhoc_pdp_recv = 0x08C7AE50u;
inline constexpr u32 net_adhoc_ptp_listen = 0x08C7AE58u;
inline constexpr u32 net_adhoc_init = 0x08C7AE60u;
inline constexpr u32 net_adhoc_ptp_connect = 0x08C7AE68u;
inline constexpr u32 net_adhoc_matching_init = 0x08C7AE70u;
inline constexpr u32 net_adhoc_matching_stop = 0x08C7AE78u;
inline constexpr u32 net_adhoc_matching_select_target = 0x08C7AE80u;
inline constexpr u32 net_adhoc_matching_term = 0x08C7AE88u;
inline constexpr u32 net_adhoc_matching_cancel_target_with_opt = 0x08C7AE90u;
inline constexpr u32 net_adhoc_matching_start = 0x08C7AE98u;
inline constexpr u32 net_adhoc_matching_get_members = 0x08C7AEA0u;
inline constexpr u32 net_adhoc_matching_create = 0x08C7AEA8u;
inline constexpr u32 net_adhoc_matching_cancel_target = 0x08C7AEB0u;
inline constexpr u32 net_adhoc_matching_delete = 0x08C7AEB8u;
inline constexpr u32 net_adhoc_matching_send_data = 0x08C7AEC0u;
inline constexpr u32 net_adhocctl_scan = 0x08C7AEC8u;
inline constexpr u32 net_adhocctl_add_handler = 0x08C7AED0u;
inline constexpr u32 net_adhocctl_disconnect = 0x08C7AED8u;
inline constexpr u32 net_adhocctl_join = 0x08C7AEE0u;
inline constexpr u32 net_adhocctl_del_handler = 0x08C7AEE8u;
inline constexpr u32 net_adhocctl_get_state = 0x08C7AEF0u;
inline constexpr u32 net_adhocctl_get_scan_info = 0x08C7AEF8u;
inline constexpr u32 net_adhocctl_get_name_by_addr = 0x08C7AF00u;
inline constexpr u32 net_adhocctl_term = 0x08C7AF08u;
inline constexpr u32 net_adhocctl_get_parameter = 0x08C7AF10u;
inline constexpr u32 net_adhocctl_init = 0x08C7AF18u;
inline constexpr u32 net_apctl_get_info = 0x08C7AF20u;
inline constexpr u32 net_apctl_del_handler = 0x08C7AF28u;
inline constexpr u32 net_apctl_get_state = 0x08C7AF30u;
inline constexpr u32 net_apctl_add_handler = 0x08C7AF38u;
inline constexpr u32 net_apctl_term = 0x08C7AF40u;
inline constexpr u32 net_apctl_init = 0x08C7AF48u;
inline constexpr u32 net_inet_init = 0x08C7AF50u;
inline constexpr u32 net_inet_term = 0x08C7AF58u;
inline constexpr u32 wlan_get_ether_addr = 0x08C7B1F0u;
inline constexpr u32 wlan_get_switch_state = 0x08C7B1F8u;
}  // namespace stub

// sceNetTerm
inline s32 net_term(Game &game) { return signed_of(call_address(game, stub::net_term, {}).v0); }

// sceNetInit
inline s32 net_init(Game &game, u32 pool_bytes, u32 callout_priority, u32 callout_stack, u32 interrupt_priority, u32 interrupt_stack) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::net_init, &host::net_init, pool_bytes, callout_priority, callout_stack,
        interrupt_priority, interrupt_stack);
    return signed_of(call_address(game, stub::net_init, {pool_bytes, callout_priority, callout_stack, interrupt_priority, interrupt_stack}).v0);
}

// sceNetAdhocPtpClose
inline s32 net_adhoc_ptp_close(Game &game, s32 socket, s32 flags) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_close, {static_cast<u32>(socket), static_cast<u32>(flags)}).v0);
}

// sceNetAdhocPtpSend
inline s32 net_adhoc_ptp_send(Game &game, s32 socket, u32 data, u32 bytes, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_send, {static_cast<u32>(socket), data, bytes, static_cast<u32>(timeout),
        static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocPdpCreate
inline s32 net_adhoc_pdp_create(Game &game, u32 address, s32 port, s32 buffer_bytes, u32 flags) {
    return signed_of(call_address(game, stub::net_adhoc_pdp_create, {address, static_cast<u32>(port), static_cast<u32>(buffer_bytes), flags}).v0);
}

// sceNetAdhocPollSocket
inline s32 net_adhoc_poll_socket(Game &game, u32 sockets, s32 count, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_poll_socket, {sockets, static_cast<u32>(count), static_cast<u32>(timeout),
        static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocPdpDelete
inline s32 net_adhoc_pdp_delete(Game &game, s32 socket, s32 flags) {
    return signed_of(call_address(game, stub::net_adhoc_pdp_delete, {static_cast<u32>(socket), static_cast<u32>(flags)}).v0);
}

// sceNetAdhocPtpOpen
inline s32 net_adhoc_ptp_open(Game &game, u32 address, s32 port, u32 peer, s32 peer_port, s32 buffer_bytes, s32 retry_delay, s32 retries, s32 flags) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_open, {address, static_cast<u32>(port), peer, static_cast<u32>(peer_port),
        static_cast<u32>(buffer_bytes), static_cast<u32>(retry_delay), static_cast<u32>(retries), static_cast<u32>(flags)}).v0);
}

// sceNetAdhocPtpRecv
inline s32 net_adhoc_ptp_recv(Game &game, s32 socket, u32 data, u32 bytes, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_recv, {static_cast<u32>(socket), data, bytes, static_cast<u32>(timeout),
        static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocPtpAccept
inline s32 net_adhoc_ptp_accept(Game &game, s32 socket, u32 peer, u32 peer_port, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_accept, {static_cast<u32>(socket), peer, peer_port, static_cast<u32>(timeout),
        static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocTerm
inline s32 net_adhoc_term(Game &game) { return signed_of(call_address(game, stub::net_adhoc_term, {}).v0); }

// sceNetAdhocPdpSend
inline s32 net_adhoc_pdp_send(Game &game, s32 socket, u32 peer, u32 peer_port, u32 data, s32 bytes, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_pdp_send, {static_cast<u32>(socket), peer, peer_port, data, static_cast<u32>(bytes),
        static_cast<u32>(timeout), static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocPdpRecv
inline s32 net_adhoc_pdp_recv(Game &game, s32 socket, u32 peer, u32 peer_port, u32 data, u32 bytes, u32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_pdp_recv, {static_cast<u32>(socket), peer, peer_port, data, bytes, timeout,
        static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocPtpListen
inline s32 net_adhoc_ptp_listen(Game &game, u32 address, s32 port, s32 buffer_bytes, s32 retry_delay, s32 retries, s32 backlog, s32 flags) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_listen, {address, static_cast<u32>(port), static_cast<u32>(buffer_bytes),
        static_cast<u32>(retry_delay), static_cast<u32>(retries), static_cast<u32>(backlog), static_cast<u32>(flags)}).v0);
}

// sceNetAdhocInit
inline s32 net_adhoc_init(Game &game) { return signed_of(call_address(game, stub::net_adhoc_init, {}).v0); }

// sceNetAdhocPtpConnect
inline s32 net_adhoc_ptp_connect(Game &game, s32 socket, s32 timeout, s32 nonblocking) {
    return signed_of(call_address(game, stub::net_adhoc_ptp_connect, {static_cast<u32>(socket), static_cast<u32>(timeout), static_cast<u32>(nonblocking)}).v0);
}

// sceNetAdhocMatchingInit
inline s32 net_adhoc_matching_init(Game &game, u32 pool_bytes) { return signed_of(call_address(game, stub::net_adhoc_matching_init, {pool_bytes}).v0); }

// sceNetAdhocMatchingStop
inline s32 net_adhoc_matching_stop(Game &game, s32 matching) {
    return signed_of(call_address(game, stub::net_adhoc_matching_stop, {static_cast<u32>(matching)}).v0);
}

// sceNetAdhocMatchingSelectTarget
inline s32 net_adhoc_matching_select_target(Game &game, s32 matching, u32 peer, s32 option_bytes, u32 option) {
    return signed_of(call_address(game, stub::net_adhoc_matching_select_target, {static_cast<u32>(matching), peer, static_cast<u32>(option_bytes), option}).v0);
}

// sceNetAdhocMatchingTerm
inline s32 net_adhoc_matching_term(Game &game) { return signed_of(call_address(game, stub::net_adhoc_matching_term, {}).v0); }

// sceNetAdhocMatchingCancelTargetWithOpt
inline s32 net_adhoc_matching_cancel_target_with_opt(Game &game, s32 matching, u32 peer, s32 option_bytes, u32 option) {
    return signed_of(call_address(game, stub::net_adhoc_matching_cancel_target_with_opt, {static_cast<u32>(matching), peer, static_cast<u32>(option_bytes),
        option}).v0);
}

// sceNetAdhocMatchingStart
inline s32 net_adhoc_matching_start(Game &game, s32 matching, s32 event_priority, s32 event_stack, s32 input_priority, s32 input_stack, s32 hello_bytes,
        u32 hello) {
    return signed_of(call_address(game, stub::net_adhoc_matching_start, {static_cast<u32>(matching), static_cast<u32>(event_priority),
        static_cast<u32>(event_stack), static_cast<u32>(input_priority), static_cast<u32>(input_stack), static_cast<u32>(hello_bytes), hello}).v0);
}

// sceNetAdhocMatchingGetMembers
inline s32 net_adhoc_matching_get_members(Game &game, s32 matching, u32 bytes, u32 list) {
    return signed_of(call_address(game, stub::net_adhoc_matching_get_members, {static_cast<u32>(matching), bytes, list}).v0);
}

// sceNetAdhocMatchingCreate
// (mode, max_peers, port, buffer_bytes, hello_delay, ping_delay, init_count, message_delay; the ninth, the handler, at the start of the caller's
// frame in the emulated stack: the caller writes it there)
inline s32 net_adhoc_matching_create(Game &game, s32 mode, s32 max_peers, s32 port, s32 buffer_bytes, s32 hello_delay, s32 ping_delay, s32 init_count,
                                     s32 message_delay) {
    return signed_of(call_address(game, stub::net_adhoc_matching_create, {static_cast<u32>(mode), static_cast<u32>(max_peers), static_cast<u32>(port),
        static_cast<u32>(buffer_bytes), static_cast<u32>(hello_delay), static_cast<u32>(ping_delay), static_cast<u32>(init_count),
        static_cast<u32>(message_delay)}).v0);
}

// sceNetAdhocMatchingCancelTarget
inline s32 net_adhoc_matching_cancel_target(Game &game, s32 matching, u32 peer) {
    return signed_of(call_address(game, stub::net_adhoc_matching_cancel_target, {static_cast<u32>(matching), peer}).v0);
}

// sceNetAdhocMatchingDelete
inline s32 net_adhoc_matching_delete(Game &game, s32 matching) {
    return signed_of(call_address(game, stub::net_adhoc_matching_delete, {static_cast<u32>(matching)}).v0);
}

// sceNetAdhocMatchingSendData
inline s32 net_adhoc_matching_send_data(Game &game, s32 matching, u32 peer, s32 bytes, u32 data) {
    return signed_of(call_address(game, stub::net_adhoc_matching_send_data, {static_cast<u32>(matching), peer, static_cast<u32>(bytes), data}).v0);
}

// sceNetAdhocctlScan
inline s32 net_adhocctl_scan(Game &game) { return signed_of(call_address(game, stub::net_adhocctl_scan, {}).v0); }

// sceNetAdhocctlAddHandler
inline s32 net_adhocctl_add_handler(Game &game, u32 handler, u32 argument) {
    return signed_of(call_address(game, stub::net_adhocctl_add_handler, {handler, argument}).v0);
}

// sceNetAdhocctlDisconnect
inline s32 net_adhocctl_disconnect(Game &game) { return signed_of(call_address(game, stub::net_adhocctl_disconnect, {}).v0); }

// sceNetAdhocctlJoin
inline s32 net_adhocctl_join(Game &game, u32 scan_info) { return signed_of(call_address(game, stub::net_adhocctl_join, {scan_info}).v0); }

// sceNetAdhocctlDelHandler
inline s32 net_adhocctl_del_handler(Game &game, u32 handler) { return signed_of(call_address(game, stub::net_adhocctl_del_handler, {handler}).v0); }

// sceNetAdhocctlGetState
inline s32 net_adhocctl_get_state(Game &game, u32 state) { return signed_of(call_address(game, stub::net_adhocctl_get_state, {state}).v0); }

// sceNetAdhocctlGetScanInfo
inline s32 net_adhocctl_get_scan_info(Game &game, u32 bytes, u32 list) {
    return signed_of(call_address(game, stub::net_adhocctl_get_scan_info, {bytes, list}).v0);
}

// sceNetAdhocctlGetNameByAddr
inline s32 net_adhocctl_get_name_by_addr(Game &game, u32 address, u32 name) {
    return signed_of(call_address(game, stub::net_adhocctl_get_name_by_addr, {address, name}).v0);
}

// sceNetAdhocctlTerm
inline s32 net_adhocctl_term(Game &game) { return signed_of(call_address(game, stub::net_adhocctl_term, {}).v0); }

// sceNetAdhocctlGetParameter
inline s32 net_adhocctl_get_parameter(Game &game, u32 parameters) { return signed_of(call_address(game, stub::net_adhocctl_get_parameter, {parameters}).v0); }

// sceNetAdhocctlInit
inline s32 net_adhocctl_init(Game &game, s32 stack_bytes, s32 priority, u32 product) {
    return signed_of(call_address(game, stub::net_adhocctl_init, {static_cast<u32>(stack_bytes), static_cast<u32>(priority), product}).v0);
}

// sceNetApctlGetInfo
inline s32 net_apctl_get_info(Game &game, s32 code, u32 info) {
    return signed_of(call_address(game, stub::net_apctl_get_info, {static_cast<u32>(code), info}).v0);
}

// sceNetApctlDelHandler
inline s32 net_apctl_del_handler(Game &game, u32 handler) { return signed_of(call_address(game, stub::net_apctl_del_handler, {handler}).v0); }

// sceNetApctlGetState
inline s32 net_apctl_get_state(Game &game, u32 state) { return signed_of(call_address(game, stub::net_apctl_get_state, {state}).v0); }

// sceNetApctlAddHandler
inline s32 net_apctl_add_handler(Game &game, u32 handler, u32 argument) {
    return signed_of(call_address(game, stub::net_apctl_add_handler, {handler, argument}).v0);
}

// sceNetApctlTerm
inline s32 net_apctl_term(Game &game) { return signed_of(call_address(game, stub::net_apctl_term, {}).v0); }

// sceNetApctlInit
inline s32 net_apctl_init(Game &game, s32 stack_bytes, s32 priority) {
    return signed_of(call_address(game, stub::net_apctl_init, {static_cast<u32>(stack_bytes), static_cast<u32>(priority)}).v0);
}

// sceNetInetInit
inline s32 net_inet_init(Game &game) { return signed_of(call_address(game, stub::net_inet_init, {}).v0); }

// sceNetInetTerm
inline s32 net_inet_term(Game &game) { return signed_of(call_address(game, stub::net_inet_term, {}).v0); }

// sceWlanGetEtherAddr
inline s32 wlan_get_ether_addr(Game &game, u32 address) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wlan_get_ether_addr, &host::wlan_get_ether_addr, address);
    return signed_of(call_address(game, stub::wlan_get_ether_addr, {address}).v0);
}

// sceWlanGetSwitchState
inline u32 wlan_get_switch_state(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wlan_get_switch_state, &host::wlan_get_switch_state);
    return call_address(game, stub::wlan_get_switch_state, {}).v0;
}

}  // namespace gt::platform
