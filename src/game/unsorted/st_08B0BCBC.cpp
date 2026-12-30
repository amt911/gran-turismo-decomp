// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BCBC {

using namespace gt::game::structured;

namespace {

// `wsbw`: the two bytes of each halfword change places.
static u32 swap_half_bytes_627(u32 value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

// An empty string object {data, capacity 0x80, 0} over `buffer`.
static void open_string_627(Runtime &rt, u32 string, u32 buffer) {
    put(rt, string, buffer);
    put(rt, string + 4u, 0x80u);
    put(rt, string + 8u, 0u);
    put8(rt, buffer, 0u);
}

// Copies the 0x3C-byte record that 0x08B0EC60 fills in.
static void copy_record_627(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08B0BCBC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0BCBC;

// Looks up the object for a0 (0x08B0C43C) and hands (object, a0, a1) to its method at vtable +0x98; 0 when there is none.
GT_FUNCTION(0x08B0C454u, forward_value_to_device, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        GT_FRAME(0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0u;
        }
        method = Ptr<Object_08B0C454_object>(object)->f0->f98;
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x94; -1 when there is none.
GT_FUNCTION(0x08B0C4B8u, forward_request_to_device, Word, (Game &game, Ptr<Object_08AC0290_1> handle)) {
    u32 object;
    u32 method;
    {
        GT_FRAME(0x10u);
        object = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(handle));
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = Ptr<Object_08B0C4B8_object>(object)->f0->f94;
    }
    return call_pointer(game, method, {object, handle}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x90; -1 when there is none.
GT_FUNCTION(0x08B0C508u, call_handle_virtual_with_value, Word, (Game &game, Ptr<Object_08AC0290_1> handle, u32 value)) {
    u32 object;
    u32 method;
    {
        GT_FRAME(0x10u);
        object = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(handle));
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = Ptr<Object_08B0C508_object>(object)->f0->f90;
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1, 1) to its method at vtable +0x84; -1 when there is none.
GT_FUNCTION(0x08B0C650u, forward_value_with_flag, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        GT_FRAME(0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = Ptr<Object_08B0C650_object>(object)->f0->f84;
    }
    return call_pointer(game, method, {object, handle, value, 1u}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x80; -1 when there is none.
GT_FUNCTION(0x08B0C6B8u, forward_value_to_device_2, Word, (Game &game, Ptr<Object_08B0C6B8> handle, u32 value)) {
    u32 object;
    u32 method;
    {
        GT_FRAME(0x10u);
        object = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(handle));
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = Ptr<Object_08B0C6B8_object>(object)->f0->f80;
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Destructor of the object at a0: installs its vtable, closes it, destroys the member at +0x20 and the base parts.
GT_FUNCTION(0x08B0C7C4u, Class_08CD7B80_destroy_and_free, Void, (Game &game, Ptr<Object_08AC0290_1> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD7B80;
        close_and_release_file(game, object);
        Class_08CD7C38_destroy(game, address_of(object->archive_data));
        func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(object));
    }
    operator_delete(game, object);
}

// Opens the object at a0 on a block taken from its pool at +0x20 (a1), with settings a2, a3 and t0.
// v0 = the status of 0x08B0C880, or -1 when no block was given.
GT_FUNCTION(0x08B0C8D8u, open_with_pool_block, Word, (Game &game, Ptr<Object_08AC0290_1> object, u32 name, Ptr<Object_08AC04B4_4> mode, u32 field_7c, u32 field_94)) {
    GT_FRAME(0x20u);
    close_and_release_file(game, object);
    const Ptr<Object_08AC0248_1> block = func_08B0EA48(game, object + 0x20u, name);
    object->stream = block;
    if (block == 0u) {
        object->f4 = 2u;
        return 0xFFFFFFFFu;
    }
    put(game, block + 0x54u, object);
    set_optional_three_words(game, object->stream, mode);
    put(game, object->stream + 0x7Cu, field_7c);
    put(game, object->stream + 0x94u, field_94);
    func_08B0DF0C(game, object->stream);
    const u32 status = open_file_through_device(game, object);
    if (signed_of(status) < 0) detach_and_release_object(game, object);
    return status;
}

// 0x08B0C8D8 with mode 0.
GT_FUNCTION(0x08B0C99Cu, func_08B0C99C, Word, (Game &game, Ptr<Object_08AC0290_1> object, u32 name, u32 field_7c, u32 field_94)) {
    static_cast<void>(game.rt);
    return open_with_pool_block(game, object, name, 0u, field_7c, field_94);
}

// Constructor of the object at a0: the base one (0x08B0CBCC), then its vtable, the function at +0x18 and empty fields.
GT_FUNCTION(0x08B0CD6Cu, Class_08CD7B68_construct_2, Void, (Game &game, Ptr<Object_08B0C23C> object)) {
    GT_FRAME(0x10u);
    Class_08CD7B50_construct_2(game, pointer_cast<Object_08B0CBCC>(object));
    object->f18 = 0x08B0C9B8u;
    object->f20 = 0u;
    object->f24 = 0u;
    object->method_table = methods_08CD7B68;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    object->f1C = 0u;
}

// Calls the method at vtable +0x3C of the object at a0; a zero answer falls through to the method at +0x60.
GT_FUNCTION(0x08B0D01Cu, Class_08CD7B98_try_primary_then_fallback, Word, (Game &game, Ptr<Object_08B0CE8C> object)) {
    u32 result = 0u;
    u32 table;
    u32 method;
    {
        GT_FRAME(0x10u);
        if ((result = call_virtual(game, object, 0x3Cu, {object}).v0) != 0u) return result;
        table = object->method_table;
        method = Ptr<Object_08B0D01C_table>(table)->f60;
    }
    low_word_before(game, table);
    return call_address(game, method, {object}).v0;
}

} // namespace gt::game

