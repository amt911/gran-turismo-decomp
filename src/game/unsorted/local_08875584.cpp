// Functions that share the helpers of this file.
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
    Frame frame(game, 0x10u);
    if (first == 0) return empty_result;
    return func_0887552C(game, context, text);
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

// 0 for an empty text, else what func_0887552C gives for it.
GT_FUNCTION(0x08875584u, func_08875584, Word, (Game &game, u32 context, u32 text)) {
    return parse_unless_empty(game, context, text, 0u);
}

// 1 for an empty text, else what func_0887552C gives for it.
GT_FUNCTION(0x088755B4u, func_088755B4, Word, (Game &game, u32 context, u32 text)) {
    return parse_unless_empty(game, context, text, 1u);
}

// Passes the object held at `holder` and the value on to func_08893258.
GT_FUNCTION(0x0889367Cu, func_0889367C, Void, (Game &game, u32 holder, u32 value)) {
    func_08893258(game, word(game, holder), value);
}

// func_08896ED8 of the member at +8.
GT_FUNCTION(0x08896EE0u, func_08896EE0, Void, (Game &game, u32 object)) {
    func_08896ED8(game, object + 8u);
}

// Signed halfword at +0x192 of the current record.
GT_FUNCTION(0x088A62C4u, CarParameter_quicktune_power, Word, (Game &game, u32 self)) {
    return static_cast<u32>(s16_at(game, current_record(game, self) + 0x192u));
}

// Unsigned halfword at +0x190 of the current record.
GT_FUNCTION(0x088A6304u, CarParameter_quicktune_weight, Word, (Game &game, u32 self)) {
    return u16_at(game, current_record(game, self) + 0x190u);
}

// Unsigned byte at +0x15A of the current record.
GT_FUNCTION(0x088A6344u, CarParameter_quicktune_maxspeed, Word, (Game &game, u32 self)) {
    return u8_at(game, current_record(game, self) + 0x15Au);
}

// Unsigned byte at +0x198 of the current record.
GT_FUNCTION(0x088A63D4u, CarParameter_quicktune_chassis_performance, Word, (Game &game, u32 self)) {
    return u8_at(game, current_record(game, self) + 0x198u);
}

// func_0892779C of the object held at +0x1E0.
GT_FUNCTION(0x089260F4u, func_089260F4, Word, (Game &game, u32 object)) {
    return func_0892779C(game, word(game, object + 0x1E0u));
}

// Calls func_08925BA4.
GT_FUNCTION(0x089272F4u, func_089272F4, Void, (Game &game, u32)) {
    func_08925BA4(game);
}

// func_089364AC(func_089363FC(), object, 34).
GT_FUNCTION(0x08931014u, func_08931014, DoubleWord, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 found = func_089363FC(game);
    frame.close();
    return func_089364AC(game, found, object, 34u);
}

// Makes `object` the pending one, first shutting down the previous one if its flag byte is set.
GT_FUNCTION(0x08A2DDE4u, func_08A2DDE4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 pending = word(game, 0x08CF6648u);
    if (pending != 0u && u8_at(game, 0x08CF664Cu) != 0u) {
        func_08B097AC(game, pending);
        func_08B64654(game, pending);
        put(game, 0x08CF6648u, 0u);
        put8(game, 0x08CF664Cu, 0u);
    }
    put(game, 0x08CF6648u, object);
    put8(game, 0x08CF664Cu, 0u);
}

// func_08AA3F44(func_08A5CB28(), object).
GT_FUNCTION(0x08A5CC14u, func_08A5CC14, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 target = func_08A5CB28(game);
    frame.close();
    func_08AA3F44(game, target, object);
}

// Passes the object held at `holder` and the float on to func_08AC328C.
GT_FUNCTION(0x08AC3384u, func_08AC3384, Void, (Game &game, u32 holder, float value)) {
    func_08AC328C(game, word(game, holder), value);
}

// func_08B1BE28 of the second argument.
GT_FUNCTION(0x08B1BE30u, func_08B1BE30, Word, (Game &game, u32, u32 self)) {
    return func_08B1BE28(game, self);
}

// Calls func_08B2DBD8 with 6.
GT_FUNCTION(0x08B2DBE8u, func_08B2DBE8, Void, (Game &game)) {
    func_08B2DBD8(game, 6u);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B63614u, func_08B63614, Word, (Game &game, u32 bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B727A4u, func_08B727A4, Word, (Game &game, u32 bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// Reads a base-128 varint at `bytes` into *out; returns the pointer past its last byte.
GT_FUNCTION(0x08B75D14u, func_08B75D14, Word, (Game &game, u32 bytes, u32 out)) {
    return read_varint(game, bytes, out);
}

// func_08B6166C of the member at +0x24.
GT_FUNCTION(0x08C53F8Cu, func_08C53F8C, Word, (Game &game, u32 object)) {
    return func_08B6166C(game, object + 0x24u);
}

} // namespace gt::game
