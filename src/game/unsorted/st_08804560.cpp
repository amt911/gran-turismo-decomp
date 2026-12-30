// Structured rewrites of functions from 08804560 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x0880451C with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804560u, func_08804560, Word, (Game &game)) {
    return run_static_init_or_destroy(game, 1u, 0xFFFFu);
}

// Calls 0x0880451C with the constants 0 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x0880456Cu, func_0880456C, Word, (Game &game)) {
    return run_static_init_or_destroy(game, 0u, 0xFFFFu);
}

// Calls 0x08804578 with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804610u, func_08804610, Word, (Game &game)) {
    return func_08804578(game, 1u, 0xFFFFu);
}

// Calls 0x08804578 with the constants 0 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x0880461Cu, func_0880461C, Word, (Game &game)) {
    return func_08804578(game, 0u, 0xFFFFu);
}

// Calls 0x088046AC with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804BF4u, func_08804BF4, Void, (Game &game)) {
    init_or_destroy_script_bindings(game, 1u, 0xFFFFu);
}

// Calls 0x088046AC with the constants 0 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804C00u, func_08804C00, Void, (Game &game)) {
    init_or_destroy_script_bindings(game, 0u, 0xFFFFu);
}

// Calls 0x08804C0C with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804E34u, func_08804E34, Void, (Game &game)) {
    init_or_destroy_global_bindings(game, 1u, 0xFFFFu);
}

// Calls 0x08804C0C with the constants 0 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804E40u, func_08804E40, Void, (Game &game)) {
    init_or_destroy_global_bindings(game, 0u, 0xFFFFu);
}

// Calls 0x08804E4C with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804F88u, func_08804F88, Void, (Game &game)) {
    initialize_or_destroy_globals(game, 1u, 0xFFFFu);
}

// Calls 0x08804E4C with the constants 0 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804F94u, func_08804F94, Void, (Game &game)) {
    initialize_or_destroy_globals(game, 0u, 0xFFFFu);
}

// Calls 0x08804FA0 with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08804FDCu, func_08804FDC, Word, (Game &game)) {
    return link_static_list_node(game, 1u, 0xFFFFu);
}

// Calls 0x08804FE8 with the constants 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x08805028u, func_08805028, Word, (Game &game)) {
    return link_static_list_node_2(game, 1u, 0xFFFFu);
}

} // namespace gt::game
