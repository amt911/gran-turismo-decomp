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
GT_FUNCTION(0x08AA0528u, func_08AA0528, Void, (Game &game, Ptr<Object_08AA0528> out, u32 text_arg)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), text_arg, frame.at(0x1u));
    const u32 handle = func_08A69530(game, &local_8);
    const u32 text = local_8;
    const u32 header = text - 0xCu;
    if (header != &g_08D74FD0) {
        const u32 remaining = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, header);
    }
    if (handle != 0u) {
        func_08A9DD14(game, address_of(local_C));
        func_08A85C88(game, &local_10);
        const u32 key = local_C;
        if (key == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08AA0528_entry_slot> entry_slot = func_08A9BD30(game, key);
        const u32 entry = entry_slot->f0;
        if (entry == 0u) gt_core_null_object_check(game);
        Symbol_from_text(game, &local_4, text_arg);
        func_08A7BFD0(game, entry, address_of(local_10), address_of(local_4));
        Symbol_release(game, &local_4.f0);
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
GT_FUNCTION(0x08AA0984u, func_08AA0984, Void, (Game &game, Ptr<Object_08AA0984> out, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    func_08A85C88(game, &local_0);
    const u32 answer = func_08AA0690(game, address_of(local_0), first, second, third);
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
GT_FUNCTION(0x08AA191Cu, func_08AA191C, Void, (Game &game, u32 object, Ptr<u8> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0u), 1u});
    *out = s8_at(game, frame.at(0u)) != 0 ? 1u : 0u;
}

// Stores the 16-bit `value` big-endian in a frame buffer and passes it to the object's virtual slot 0x10C with length 2.
GT_FUNCTION(0x08AA19DCu, func_08AA19DC, Void, (Game &game, u32 self, u32 raw_value)) {
    const s32 value = static_cast<s16>(raw_value);
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 2u; ++i) put8(game, frame.at(i), static_cast<u32>(value >> (8 - 8 * static_cast<s32>(i))));
    call_virtual(game, self, 0x10Cu, {self, frame.at(0u), 2u});
}

// Reads 4 bytes through the stream's virtual slot 0x110 into a frame buffer, assembles them big-endian into a word and
// stores that word at `out`; v0 is the word.
GT_FUNCTION(0x08AA1C2Cu, func_08AA1C2C, Void, (Game &game, u32 object, Ptr<Object_08AA1C2C_1> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0u), 4u});
    out->f0 = 0u;
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value = (value << 8u) | u8_at(game, frame.at(i));
    out->f0 = value;
}

// Reads a big-endian float word with 0x08AA1C2C into a frame slot and stores it as a float at first.
GT_FUNCTION(0x08AA1E74u, func_08AA1E74, Void, (Game &game, u32 object, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA1C2C_1, local_0, 0u);
    func_08AA1C2C(game, object, &local_0);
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
GT_FUNCTION(0x08AA4330u, func_08AA4330, Void, (Game &game, Ptr<Object_08AA4330> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 empty_rep = &g_08D74FD0;
    self->f4 = empty_rep + 0xCu;
    self->f0 = 0u;
    func_08B864EC(game, address_of(self->f4), 0x80u);
    func_08AA45F8(game, address_of(local_4));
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
GT_FUNCTION(0x08AA4468u, func_08AA4468, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CB2CDC);
    const Ptr<Object_08A7D4E4> record = allocate_memory(game, 0x38u, 4u);
    func_08A7E914(game, record, &local_0.f0);
    put(game, frame.at(4u), record);
    Holder_copy(game, out, frame.at(4u));
    Symbol_release(game, &local_0.f0);
    const auto register_callback = [&game, out](u32 name, u32 function) {
        const Ptr<Object_08A8220C> object = *out;
        if (object == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, pointer_cast<Object_08808D54>(object), name, function);
    };
    register_callback(text_08CB2CEC, 0x08AA575Cu);
    register_callback(text_08CB2CF8, 0x08AA53C4u);
    register_callback(text_08CB2D04, 0x08AA4B5Cu);
    register_callback(text_08CB2D10, 0x08AA4A54u);
    register_callback(text_08CB2D1C, 0x08AA49B8u);
    register_callback(text_08CB2D2C, 0x08AA48E0u);
}

} // namespace gt::game

