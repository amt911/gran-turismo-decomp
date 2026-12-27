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
    Frame frame(game, 0x20u);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    if (position >= length) return 0u;
    const u32 remaining = call_virtual(game, object, 0xD8u, {object}).v0 - position;
    if (count < remaining) count = call_virtual(game, object, 0xD8u, {object}).v0 - position;
    frame.close();
    return gt_libc_memcpy(game, object + text_offset + position, source, count);
}

} // namespace

// Copies a range from the text field at offset 0x18 to source, clamping it to the field length.
GT_FUNCTION(0x08A5DAB8u, func_08A5DAB8, Word, (Game &game, Ptr<Object_08A5D750> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A5F674u, func_08A5F674, Word, (Game &game, Ptr<Object_08A5F3B8> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A72F34u, func_08A72F34, Word, (Game &game, Ptr<Object_08A72CF8> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A82D30u, func_08A82D30, Word, (Game &game, Ptr<Object_08A82AA0> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A85704u, func_08A85704, Word, (Game &game, Ptr<Object_08A8548C> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A87A38u, func_08A87A38, Word, (Game &game, Ptr<Object_08A876C8> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x18), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08A8ABD4u, func_08A8ABD4, Word, (Game &game, Ptr<Object_08A8A838> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x18u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A95CA8u, func_08A95CA8, Word, (Game &game, Ptr<Object_08A95A6C> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08A975C8u, func_08A975C8, Word, (Game &game, Ptr<Object_08A9737C> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies a range from the text field at offset 0x14 to source, clamping it to the field length.
GT_FUNCTION(0x08AAFE14u, func_08AAFE14, Word, (Game &game, Ptr<Object_08AAFBB8> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

// Copies from a string at a1 (copy_out, text offset 0x14), tail-calling memcpy 0x08B79A88.
GT_FUNCTION(0x08AB1598u, func_08AB1598, Word, (Game &game, Ptr<Object_08AB133C> object, u32 position, Ptr<u8> source, u32 count)) {
    return copy_out(game, object, position, source, count, 0x14u);
}

} // namespace gt::game
