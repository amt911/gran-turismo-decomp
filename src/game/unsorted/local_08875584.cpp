// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 parse_unless_empty(Game &game, u32 context, u32 text, u32 empty_result) {
    const s32 first = s8_at(game, text);
    GT_FRAME(0x10u);
    if (first == 0) return empty_result;
    return is_text_either_match(game, context, text);
}

u32 read_varint(Game &game, u32 bytes, u32 out) {
    u32 shift = 0u;
    u32 value = 0u;
    u32 byte;
    do {
        byte = u8_at(game, bytes);
        bytes += 1u;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while ((byte & 0x80u) != 0u);
    put(game, out, value);
    return bytes;
}

// A table of 384-byte records; the signed byte at +8 of the table selects the current one.
u32 current_record(Game &game, u32 self) {
    const u32 table = word(game, self);
    const u32 index = static_cast<u32>(s8_at(game, table + 8u));
    return table + index * 384u;
}

} // namespace

// 0 for an empty text, else what is_text_either_match gives for it.
GT_FUNCTION(0x08875584u, parse_text_or_zero, Word, (Game &game, u32 context, Ptr<u8> text)) {
    return parse_unless_empty(game, context, text, 0u);
}

// 1 for an empty text, else what is_text_either_match gives for it.
GT_FUNCTION(0x088755B4u, parse_text_or_one, Word, (Game &game, u32 context, Ptr<u8> text)) {
    return parse_unless_empty(game, context, text, 1u);
}

// Passes the object held at `holder` and the value on to func_08893258.
GT_FUNCTION(0x0889367Cu, func_0889367C, Void, (Game &game, Ptr<Object_0889367C> holder, u32 value)) {
    func_08893258(game, holder->f0, value);
}

// func_08896ED8 of the member at +8.
GT_FUNCTION(0x08896EE0u, func_08896EE0, Void, (Game &game, Ptr<Object_08866510_4> object)) {
    func_08896ED8(game, address_of(object->codes));
}

// Signed halfword at +0x192 of the current record.
GT_FUNCTION(0x088A62C4u, CarParameter_quicktune_power, Word, (Game &game, u32 self)) {
    return static_cast<u32>(Ptr<Object_088A62C4_given>(current_record(game, self))->f192);
}

// Unsigned halfword at +0x190 of the current record.
GT_FUNCTION(0x088A6304u, CarParameter_quicktune_weight, Word, (Game &game, u32 self)) {
    return Ptr<Object_088A6304_given>(current_record(game, self))->f190;
}

// Unsigned byte at +0x15A of the current record.
GT_FUNCTION(0x088A6344u, CarParameter_quicktune_maxspeed, Word, (Game &game, u32 self)) {
    return Ptr<Object_088A6344_given>(current_record(game, self))->f15A;
}

// Unsigned byte at +0x198 of the current record.
GT_FUNCTION(0x088A63D4u, CarParameter_quicktune_chassis_performance, Word, (Game &game, u32 self)) {
    return Ptr<Object_088A63D4_given>(current_record(game, self))->f198;
}

// func_0892779C of the object held at +0x1E0.
GT_FUNCTION(0x089260F4u, func_089260F4, Word, (Game &game, Ptr<Object_0891A6BC> object)) {
    return func_0892779C(game, object->f1E0);
}

// Calls func_08925BA4.
GT_FUNCTION(0x089272F4u, func_089272F4, Void, (Game &game, Ptr<Object_08927278>)) {
    func_08925BA4(game);
}

// find_value_in_slot(SpecDB_instance(), object, 34).
GT_FUNCTION(0x08931014u, get_specdb_slot_34_value, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> found = SpecDB_instance(game);
    frame.close();
    return find_value_in_slot(game, found, object, 34u);
}

// Makes `object` the pending one, first shutting down the previous one if its flag byte is set.
GT_FUNCTION(0x08A2DDE4u, set_pending_object, Void, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    const u32 pending = g_pdi_network;
    if (pending != 0u && g_pdi_network_is_constructed != 0u) {
        release_member_and_clear_current(game, pending);
        operator_delete(game, pending);
        g_pdi_network = 0u;
        g_pdi_network_is_constructed = 0u;
    }
    g_pdi_network = object;
    g_pdi_network_is_constructed = 0u;
}

// set_normalized_directory_path(get_current_thread_object(), object).
GT_FUNCTION(0x08A5CC14u, set_current_thread_directory, Void, (Game &game, Ptr<Object_08A5CC14> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA3F44> target = get_current_thread_object(game);
    frame.close();
    set_normalized_directory_path(game, target, object);
}

// Passes the object held at `holder` and the float on to func_08AC328C.
GT_FUNCTION(0x08AC3384u, func_08AC3384, Void, (Game &game, Ptr<Object_08AC3384> holder, float value)) {
    func_08AC328C(game, holder->f0, value);
}

// func_08B1BE28 of the second argument.
GT_FUNCTION(0x08B1BE30u, func_08B1BE30, Word, (Game &game, Ptr<Object_08B1BE30>, Ptr<Object_08B1BE28> self)) {
    return func_08B1BE28(game, self);
}

// Calls func_08B2DBD8 with 6.
GT_FUNCTION(0x08B2DBE8u, func_08B2DBE8, Void, (Game &game)) {
    func_08B2DBD8(game, 6u);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B63614u, read_unsigned_varint, Word, (Game &game, Ptr<u8> bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B727A4u, read_unsigned_varint_2, Word, (Game &game, Ptr<u8> bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B75D14u, read_unsigned_varint_3, Word, (Game &game, Ptr<u8> bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// func_08B6166C of the member at +0x24.
GT_FUNCTION(0x08C53F8Cu, func_08C53F8C, Word, (Game &game, Ptr<Object_08C53F8C> object)) {
    return func_08B6166C(game, address_of(object->f24));
}

} // namespace gt::game
