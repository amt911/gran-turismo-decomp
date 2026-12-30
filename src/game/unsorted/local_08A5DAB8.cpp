// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies part of a text field to a destination, clamping the range to the field length and tail-calling memcpy.
u32 copy_out(Game &game, u32 object, u32 position, u32 source, u32 count, u32 text_offset) {
    GT_FRAME(0x20u);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    if (position >= length) return 0u;
    const u32 remaining = call_virtual(game, object, 0xD8u, {object}).v0 - position;
    if (count < remaining) count = call_virtual(game, object, 0xD8u, {object}).v0 - position;
    frame.close();
    return gt_libc_memcpy(game, object + text_offset + position, source, count);
}

} // namespace

// Copies a range from the text field at offset 0x18 to source, clamping it to the field length.
GT_FUNCTION(0x08A5DAB8u, hULong_copy_bytes, Word, (Game &game, Ptr<hULong> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A5F674u, hUInt_copy_bytes, Word, (Game &game, Ptr<hUInt> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A72F34u, hShort_copy_bytes, Word, (Game &game, Ptr<hShort> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A82D30u, hLong_copy_bytes, Word, (Game &game, Ptr<hLong> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A85704u, hInt_copy_bytes, Word, (Game &game, Ptr<hInt> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A87A38u, hFloat_copy_bytes, Word, (Game &game, Ptr<hFloat> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A8ABD4u, hDouble_copy_bytes, Word, (Game &game, Ptr<hDouble> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A95CA8u, hByte_copy_bytes, Word, (Game &game, Ptr<hByte> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A975C8u, hBool_copy_bytes, Word, (Game &game, Ptr<hBool> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08AAFE14u, hUShort_copy_bytes, Word, (Game &game, Ptr<hUShort> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08AB1598u, hUByte_copy_bytes, Word, (Game &game, Ptr<hUByte> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

} // namespace gt::game
