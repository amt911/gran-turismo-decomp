// Structured rewrites of functions from 08A65328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor: writes the class byte 7 at +4, the vtable 0x08CD29A8 at +0, sets up +8 and +0xC (with a2), then tail-calls 0x08A5D438(self + 0x18).
GT_FUNCTION(0x08A65328u, Class_08CD29A8_construct, Word, (Game &game, Ptr<Object_08A62518> self, Ptr<u32> source, u32 extra)) {
    {
        GT_FRAME(0x10u);
        put8(game, self + 4u, 7u);
        self->method_table = methods_08CD29A8;
        self->f4 &= 0xFFu;
        Symbol_copy(game, address_of(self->symbol), source);
        copy_construct_symbol_vector(game, self + 0xCu, extra);
    }
    return func_08A5D438(game, address_of(self->core_holder));
}

// Constructor: writes the class byte 7 at +4, the vtable 0x08CD29A8 at +0, sets up +8 and +0xC (with a2), then tail-calls 0x08A5D438(self + 0x18).
GT_FUNCTION(0x08A6538Cu, Class_08CD29A8_construct_2, Void, (Game &game, Ptr<Object_08A62518> self, Ptr<u32> source, u32 extra)) {
    {
        GT_FRAME(0x10u);
        put8(game, self + 4u, 7u);
        self->method_table = methods_08CD29A8;
        self->f4 &= 0xFFu;
        Symbol_copy(game, address_of(self->symbol), source);
        copy_construct_symbol_vector(game, self + 0xCu, extra);
    }
    func_08A5D438(game, address_of(self->core_holder));
}

// Constructor: class byte 0xB at +4, vtable 0x08CD2A48 at +0, sets +8 (with a1) and +0x14 (with a2), tail-calls 0x08A6972C(self + 0x18, a3).
GT_FUNCTION(0x08A656F8u, Class_08CD2A48_construct, Word, (Game &game, Ptr<Object_08A625E8> self, u32 second_argument, Ptr<u32> first, Ptr<u32> second)) {
    {
        GT_FRAME(0x10u);
        put8(game, self + 4u, 0xBu);
        self->method_table = methods_08CD2A48;
        self->f4 &= 0xFFu;
        copy_construct_symbol_vector(game, address_of(self->symbols), second_argument);
        Symbol_copy(game, self + 0x14u, first);
    }
    return Symbol_copy(game, self + 0x18u, second);
}

// Constructor: class byte 0xB at +4, vtable 0x08CD2A48 at +0, sets +8 (with a1) and +0x14 (with a2), tail-calls 0x08A6972C(self + 0x18, a3).
GT_FUNCTION(0x08A6576Cu, Class_08CD2A48_construct_2, Void, (Game &game, Ptr<Object_08A625E8> self, u32 second_argument, Ptr<u32> first, Ptr<u32> second)) {
    {
        GT_FRAME(0x10u);
        put8(game, self + 4u, 0xBu);
        self->method_table = methods_08CD2A48;
        self->f4 &= 0xFFu;
        copy_construct_symbol_vector(game, address_of(self->symbols), second_argument);
        Symbol_copy(game, self + 0x14u, first);
    }
    Symbol_copy(game, self + 0x18u, second);
}

// Once-initialised object: if flag 0x08CFF260 is clear and 0x08B6441C succeeds, builds 0x08CFF298 via 0x08A660EC,
// takes the flag and registers destructor 0x08A6619C. Returns 0x08CFF298.
GT_FUNCTION(0x08A66110u, func_08A66110, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<s8> once_flag = table_once_flag_3_is_ready;
    const Ptr<Object_08A63714> object = pointer_cast<Object_08A63714>(&g_08CFF298);
    if (*once_flag == 0 && static_cast<u32>(cxa_guard_acquire(game, once_flag)) != 0u) {
        Class_08CD2C28_construct_2(game, object);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(once_flag));
        libc_atexit(game, 0x08A6619Cu);
    }
    return object;
}

// Once-initialised object: if flag 0x08CFF258 is clear and 0x08B6441C succeeds, builds 0x08CFF2A0 via 0x08A661E0,
// takes the flag and registers destructor 0x08A66290. Returns 0x08CFF2A0.
GT_FUNCTION(0x08A66204u, func_08A66204, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<s8> once_flag = table_once_flag_2_is_ready;
    const Ptr<Object_08A63714> object = pointer_cast<Object_08A63714>(&g_08CFF2A0);
    if (*once_flag == 0 && static_cast<u32>(cxa_guard_acquire(game, once_flag)) != 0u) {
        Class_08CD2C50_construct_2(game, object);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(once_flag));
        libc_atexit(game, 0x08A66290u);
    }
    return object;
}

// Constructor of self: class byte 0x24 at +4 (rest of word cleared), vtable 0x08CD2E30 at +0, member +8 constructed by 0x08A75D04, +0x14 cleared.
GT_FUNCTION(0x08A66DB8u, Class_08CD2E30_construct_2, Word, (Game &game, Ptr<Object_08A66D6C> self, u32 src)) {
    GT_FRAME(0x10u);
    put8(game, self + 4u, 0x24u);
    const u32 flags = self->flags & 0xFFu;
    self->method_table = methods_08CD2E30;
    self->flags = flags;
    const u32 result = copy_construct_symbol_vector(game, address_of(self->f8), src);
    put(game, self + 0x14u, 0u);
    return result;
}

// Constructor of self: class byte 0x26 at +4 (rest of word cleared), vtable 0x08CD2E80 at +0, member +8 constructed by 0x08A75D04, +0x14 cleared.
GT_FUNCTION(0x08A67074u, Class_08CD2E80_construct, Word, (Game &game, Ptr<Object_08A67074> self, u32 src)) {
    GT_FRAME(0x10u);
    put8(game, self + 4u, 0x26u);
    const u32 flags = self->flags & 0xFFu;
    self->method_table = methods_08CD2E80;
    self->flags = flags;
    const u32 result = copy_construct_symbol_vector(game, address_of(self->f8), src);
    put(game, self + 0x14u, 0u);
    return result;
}

// Allocates a 0x10-byte block with 0x08A5BC14, initialises it with 0x08A68700(block, a1, a0, a1) and returns the block.
GT_FUNCTION(0x08A6872Cu, func_08A6872C, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A61978> block = allocate_memory_16(game, 0x10u);
    Class_08CD3410_construct_2(game, block, second, first, second);
    return block;
}

// Once-initialised object: if flag 0x08CFF210 is clear and 0x08B6441C succeeds, builds 0x08CFF2E8 via 0x08A68C18,
// takes the flag and registers destructor 0x08A68CC8. Returns 0x08CFF2E8.
GT_FUNCTION(0x08A68C3Cu, func_08A68C3C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<s8> once_flag = table_once_flag_1_is_ready;
    const Ptr<Object_08A63714> object = pointer_cast<Object_08A63714>(&g_08CFF2E8);
    if (*once_flag == 0 && static_cast<u32>(cxa_guard_acquire(game, once_flag)) != 0u) {
        Class_08CD3610_construct_2(game, object);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(once_flag));
        libc_atexit(game, 0x08A68CC8u);
    }
    return object;
}

// Calls the virtual at vtable+0x108(self, arg, word(arg - 0xC)) where arg = word(object), then tail-calls 0x08A68D78(self, 0xA).
GT_FUNCTION(0x08A68E00u, write_line, Void, (Game &game, Ptr<Object_08A68D78> self, Ptr<Object_08A68E00_1> object)) {
    {
        GT_FRAME(0x10u);
        const u32 arg = object->f0;
        const u32 third = word(game, arg - 0xCu);
        call_virtual(game, self, 0x108u, {self, arg, third});
    }
    func_08A68D78(game, self, 0xAu);
}

// Copies source into out via 0x08A7026C(out, 0x08CF6ED8), then tail-calls 0x08A68EA8(out, source).
GT_FUNCTION(0x08A68F54u, hTextWriter_holder_from, Void, (Game &game, u32 out, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_08A7026C(game, out, &g_empty_holder);
    }
    hTextWriter_take_or_empty(game, out, source);
}

} // namespace gt::game
