// Structured rewrites of functions from 08AB9E18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08AB9D48 with (0, 0xFFFF).
GT_FUNCTION(0x08AB9E18u, func_08AB9E18, Word, (Game &game)) {
    return init_or_destroy_globals_2(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08AB9D48 with (1, 0xFFFF).
GT_FUNCTION(0x08AB9E24u, func_08AB9E24, Word, (Game &game)) {
    return init_or_destroy_globals_2(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA200 with (0, 0xFFFF).
GT_FUNCTION(0x08ABA24Cu, func_08ABA24C, Word, (Game &game)) {
    return func_08ABA200(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08ABA200 with (1, 0xFFFF).
GT_FUNCTION(0x08ABA258u, func_08ABA258, Word, (Game &game)) {
    return func_08ABA200(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA6A4 with (1, 0xFFFF).
GT_FUNCTION(0x08ABA744u, func_08ABA744, Word, (Game &game)) {
    return init_or_destroy_static_pair_mutex(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA6A4 with (0, 0xFFFF).
GT_FUNCTION(0x08ABA750u, func_08ABA750, Word, (Game &game)) {
    return init_or_destroy_static_pair_mutex(game, 0u, 0xFFFFu);
}

// holder: if *holder is an object, tail-calls its vtable slot +0x34 with the object; otherwise returns 0.
GT_FUNCTION(0x08ABB550u, query_held_object, Word, (Game &game, Ptr<Object_08ABB550> holder)) {
    if (holder == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABB550_object> object = holder->held_object;
    if (object == 0u) {
        return 0u;
    }
    const u32 vtable = object->f0;
    return call_table(game, vtable, 0x34u, {object}).v0;
}

// Tail-calls 0x08ABB5AC with (1, 0xFFFF).
GT_FUNCTION(0x08ABB5E4u, func_08ABB5E4, Void, (Game &game)) {
    run_static_initializer_2(game, 1u, 0xFFFFu);
}

// holder: if *holder is an object, tail-calls its vtable slot +0x44 with (object, holder); otherwise returns untouched.
GT_FUNCTION(0x08ABB678u, stop_started_voice, Void, (Game &game, Ptr<Object_08ABB678> holder)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABB678_object> object = holder->started_voice;
    if (object == 0u) return;
    const Ptr<Object_08ABB678_vtable> vtable = object->method_table;
    call_address(game, vtable->f44, {object, holder});
}

// (holder, value): if *holder is an object, tail-calls its vtable slot +0x78 with (object, holder, value & 0xFF); otherwise returns untouched.
GT_FUNCTION(0x08ABBEF8u, set_held_object_flag, Void, (Game &game, Ptr<Object_08ABBEF8> holder, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    if (holder == 0u) return;
    const Ptr<Object_08ABBEF8_object> object = holder->held_object;
    if (object == 0u) return;
    const Ptr<Object_08ABBEF8_vtable> vtable = object->method_table;
    call_address(game, vtable->set_flag_method, {object, holder, value});
}

} // namespace gt::game
