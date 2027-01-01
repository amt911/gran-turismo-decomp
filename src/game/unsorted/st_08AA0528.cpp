// Structured rewrites of functions from 08AA0528 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0528 {

using namespace gt::game::structured;

} // namespace st_08AA0528
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA0528;

// Formats `argument` into the text at frame+8, parses it with a temporary stream, runs the lookup pipeline and stores
// the resulting value at `out`. Returns 1 when a value was stored, 0 otherwise.
GT_FUNCTION(0x08AA0528u, read_int_global_by_name, Void, (Game &game, Ptr<Object_08AA0528> out, u32 text_arg)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), text_arg, frame.at(0x1u));
    const u32 handle = forward_to_global_object(game, &local_8);
    const u32 text = local_8;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, header);
    }
    if (handle != 0u) {
        acquire_initialized_instance(game, address_of(local_C));
        make_zero_int_holder(game, &local_10);
        const u32 key = local_C;
        if (key == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08AA0528_entry_slot> entry_slot = get_third_member_after_lock_2(game, key);
        const u32 entry = entry_slot->entry;
        if (entry == 0u) gt_core_null_object_check(game);
        Symbol_from_text(game, &local_4, text_arg);
        lookup_named_value_by_key(game, entry, address_of(local_10), address_of(local_4));
        Symbol_release(game, &local_4.symbol);
        const Ptr<Object_0881B068> pending = local_10;
        if (pending != 0u) {
            const u32 stored = func_08A855E8(game, pending);
            out->f0 = stored;
        }
        gt_core_holder_destroy(game, &local_10);
        gt_core_holder_destroy(game, &local_C);
    }
}

// Fills a scratch record, parses first..third into it, and if that succeeds with a value, converts it and stores the result at
// `out`. Returns 1 when stored, 0 otherwise; the scratch is released either way.
GT_FUNCTION(0x08AA0984u, read_keyed_global_int, Void, (Game &game, Ptr<Object_08AA0984> out, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    make_zero_int_holder(game, &local_0);
    const u32 answer = query_named_global_with_keys(game, address_of(local_0), first, second, third);
    if (answer != 0u) {
        const Ptr<Object_0881B068> value = local_0;
        if (value != 0u) {
            const u32 stored = func_08A855E8(game, value);
            out->f0 = stored;
        }
    }
    gt_core_holder_destroy(game, &local_0);
}

// Depending on the flag at *second, creates an integer object (value 1 or 0) in a local holder, resets `self` to it when
// self is not the holder, and releases the holder.
GT_FUNCTION(0x08AA0D0Cu, adhoc_init_29CDAC_nilp, Word, (Game &game, u32 self, u32, Ptr<Object_08AA0D0C_2> object)) {
    const u32 flag = object->f0;
    GT_FRAME(0x20u);
    const Ptr<u32> holder = flag == 0u ? frame.at(4u) : frame.at(0u);
    const u32 value = flag == 0u ? 1u : 0u;
    adhoc_new_integer_object(game, holder, value);
    if (self != holder) gt_core_holder_reset(game, self, *holder);
    return gt_core_holder_destroy(game, holder);
}

// Calls the object's virtual slot 0x110 with (object, &byte, 1) and stores at first whether the byte came back non-zero.
GT_FUNCTION(0x08AA191Cu, read_bool, Void, (Game &game, u32 object, Ptr<u8> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0u), 1u});
    *out = s8_at(game, frame.at(0u)) != 0 ? 1u : 0u;
}

// Stores the 16-bit `value` big-endian in a frame buffer and passes it to the object's virtual slot 0x10C with length 2.
GT_FUNCTION(0x08AA19DCu, write_int16_big_endian, Void, (Game &game, u32 self, u32 raw_value)) {
    const s32 value = static_cast<s16>(raw_value);
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 2u; ++i) put8(game, frame.at(i), static_cast<u32>(value >> (8 - 8 * static_cast<s32>(i))));
    call_virtual(game, self, 0x10Cu, {self, frame.at(0u), 2u});
}

// Reads 4 bytes through the stream's virtual slot 0x110 into a frame buffer, assembles them big-endian into a word and
// stores that word at `out`; v0 is the word.
GT_FUNCTION(0x08AA1C2Cu, read_uint32_big_endian, Void, (Game &game, u32 object, Ptr<Object_08AA1C2C_1> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0u), 4u});
    out->f0 = 0u;
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value = (value << 8u) | u8_at(game, frame.at(i));
    out->f0 = value;
}

// Reads a big-endian float word with 0x08AA1C2C into a frame slot and stores it as a float at first.
GT_FUNCTION(0x08AA1E74u, read_float_big_endian, Void, (Game &game, u32 object, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA1C2C_1, local_0, 0u);
    read_uint32_big_endian(game, object, &local_0);
    const float value = float_of(local_0.f0);
    *out = bits_of(value);
}

// Calls the object at *self's virtual slot 0x44 (reporting 0x08CB2B50 when it is null).
GT_FUNCTION(0x08AA29A8u, func_08AA29A8, Word, (Game &game, Ptr<Object_08AA29A8> self)) {
    GT_FRAME(0x10u);
    const u32 object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x44u, {object}).v0;
}

// Initialises the object's string member at self+4 from a local one and releases the local's representation unless it is
// the empty one.
GT_FUNCTION(0x08AA4330u, construct_with_fixed_string_2, Void, (Game &game, Ptr<Object_08AA4330> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 empty_rep = &g_empty_string_sentinel;
    self->f4 = empty_rep + 0xCu;
    self->f0 = 0u;
    reserve_byte_string_capacity(game, address_of(self->f4), 0x80u);
    construct_fixed_string(game, address_of(local_4));
    String_assign(game, address_of(self->f4), &local_4);
    const u32 data = local_4;
    const u32 rep = data - 0xCu;
    if (rep != empty_rep) {
        const u32 remaining = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, rep);
    }
}

// Builds a descriptor at `out`: creates a 0x38-byte record, installs it, and registers six callback pairs on the object
// at *out. Returns `out`.
GT_FUNCTION(0x08AA4468u, create_module_with_six_methods, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CB2CDC);
    const Ptr<hModule> record = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, record, &local_0.symbol);
    put(game, frame.at(4u), record);
    Holder_copy(game, out, frame.at(4u));
    Symbol_release(game, &local_0.symbol);
    const auto register_callback = [&game, out](u32 name, u32 function) {
        const Ptr<Object_08A8220C> object = *out;
        if (object == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(object), name, function);
    };
    register_callback(text_08CB2CEC, 0x08AA575Cu);
    register_callback(text_08CB2CF8, 0x08AA53C4u);
    register_callback(text_08CB2D04, 0x08AA4B5Cu);
    register_callback(text_08CB2D10, 0x08AA4A54u);
    register_callback(text_08CB2D1C, 0x08AA49B8u);
    register_callback(text_08CB2D2C, 0x08AA48E0u);
}

} // namespace gt::game

