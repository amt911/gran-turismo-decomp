// Structured rewrites of functions from 08B31AB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tests the object's status: when virtual slot 0x64 answers non-zero, func_08C7AF30 fills a status word and the result is
// (status == 4); otherwise when slot 0x60 answers non-zero, func_08C7AEF0 fills it and the result is (status == 1);
// 0 when neither applies or the import call fails.
GT_FUNCTION(0x08B31AB4u, Class_08CDA730_is_network_up, Word, (Game &game, Ptr<Object_08B31950> object)) {
    GT_FRAME(0x20u);
    if (call_virtual(game, object, 0x64u, {object}).v0 != 0u) {
        if (platform::net_apctl_get_state(game, frame.at(0u)) < 0) {
            return 0u;
        }
        return word(game, frame.at(0u)) == 4u ? 1u : 0u;
    }
    if (call_virtual(game, object, 0x60u, {object}).v0 == 0u) {
        return 0u;
    }
    if (platform::net_adhocctl_get_state(game, frame.at(0u)) < 0) {
        return 0u;
    }
    return word(game, frame.at(0u)) == 1u ? 1u : 0u;
}

// If the global word at 0x08CE0C88 is non-negative, calls func_08C7AF28 with it; then calls func_08C7AF40 and func_08C7AF58
// and tail-calls 0x08B2EE2C with the descriptor at 0x08D690FC.
GT_FUNCTION(0x08B32350u, terminate_network_2, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 value = g_08CE0C88;
    if (signed_of(value) >= 0) platform::net_apctl_del_handler(game, value);
    platform::net_apctl_term(game);
    platform::net_inet_term(game);
    frame.close();
    unload_module_2(game, &g_network_module_entry_102);
}

// Tail-calls construct_or_destroy_static_object with (0, 0xFFFF).
GT_FUNCTION(0x08B32A1Cu, func_08B32A1C, Word, (Game &game)) {
    return construct_or_destroy_static_object(game, 0u, 0xFFFFu);
}

// Tail-calls construct_or_destroy_static_object with (1, 0xFFFF).
GT_FUNCTION(0x08B32A28u, func_08B32A28, Word, (Game &game)) {
    return construct_or_destroy_static_object(game, 1u, 0xFFFFu);
}

// Tail-calls construct_or_destroy_static_objects_2 with (1, 0xFFFF).
GT_FUNCTION(0x08B32EACu, func_08B32EAC, Void, (Game &game)) {
    construct_or_destroy_static_objects_2(game, 1u, 0xFFFFu);
}

// Tail-calls construct_or_destroy_static_objects_2 with (0, 0xFFFF).
GT_FUNCTION(0x08B32EB8u, func_08B32EB8, Void, (Game &game)) {
    construct_or_destroy_static_objects_2(game, 0u, 0xFFFFu);
}

// Tail-calls func_08B330E0 with (1, 0xFFFF).
GT_FUNCTION(0x08B33198u, func_08B33198, Word, (Game &game)) {
    return func_08B330E0(game, 1u, 0xFFFFu);
}

// Tail-calls func_08B330E0 with (0, 0xFFFF).
GT_FUNCTION(0x08B331A4u, func_08B331A4, Word, (Game &game)) {
    return func_08B330E0(game, 0u, 0xFFFFu);
}

// Tail-calls run_static_init_or_teardown_2 with (1, 0xFFFF).
GT_FUNCTION(0x08B333B0u, func_08B333B0, Void, (Game &game)) {
    run_static_init_or_teardown_2(game, 1u, 0xFFFFu);
}

// Tail-calls run_static_init_or_teardown_2 with (0, 0xFFFF).
GT_FUNCTION(0x08B333BCu, func_08B333BC, Void, (Game &game)) {
    run_static_init_or_teardown_2(game, 0u, 0xFFFFu);
}

// Tail-calls construct_or_destroy_static with (1, 0xFFFF).
GT_FUNCTION(0x08B33930u, func_08B33930, Void, (Game &game)) {
    construct_or_destroy_static(game, 1u, 0xFFFFu);
}

} // namespace gt::game
