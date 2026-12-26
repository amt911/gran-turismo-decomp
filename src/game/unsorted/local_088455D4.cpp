// Functions that share the helpers of this file.
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};

constexpr StreamSlots kByteSlots{1u, 4u, 8u};

constexpr StreamSlots kWideSlots{4u, 0xCu, 0x10u};

void read_stream(Game &game, u32 stream, Frame &frame, const StreamSlots &slots, u32 tag, bool vtable_in_a2 = true) {
    u32 answer = 0u;
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    const u32 descriptor = frame.at(slots.descriptor);
    const u32 vtable = word(game, stream);
    put(game, frame.at(slots.text), kEmptyRepresentation + 0xCu);
    put(game, frame.at(slots.text + 4u), 0xFFFFFFFFu);
    put(game, frame.at(slots.text + 8u), frame.at(slots.value));
    put(game, descriptor, tag);
    answer = word(game, vtable + 8u);
    if (vtable_in_a2) call_pointer(game, answer, {stream, descriptor, vtable});
    else call_address(game, answer, {stream, descriptor});
    const u32 data = word(game, frame.at(slots.text));
    put(game, descriptor, 0x08CCD990u);
    {
        const u32 representation = data - 0xCu;
        if (representation != kEmptyRepresentation) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, representation);
        }
    }
}

} // namespace

// Sets up the object at a0 from the source a1: vtable 0x08CBD788, a buffer from 0x08B62344(8) that 0x08893F7C and 0x08893C40 fill,
// stored at +0x14; the global string 0x08D751A8 (made with 0x08B6441C / 0x08B64494 while the byte at 0x08D751A0 is 0) goes to +0x18.
GT_FUNCTION(0x088455D4u, func_088455D4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, self);
    }
    put(game, self, 0x08CBD788u);
    const u32 buffer = static_cast<u32>(func_08B62344(game, 8u));
    func_08893F7C(game, buffer);
    func_08893C40(game, buffer, source);
    put(game, self + 0x14u, buffer);
    if (sext(u8_at(game, 0x08D751A0u), 8) == 0u) {
        const u32 present = static_cast<u32>(func_08B6441C(game, 0x08D751A0u));
        if (present != 0u) {
            put(game, 0x08D751A8u, 0x08CBEC38u);
            func_08B64494(game, 0x08D751A0u);
        }
    }
    put(game, self + 0x18u, 0x08D751A8u);
}

GT_FUNCTION(0x08971A00u, func_08971A00, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    answer = u8_at(game, frame.at(1u));
    return func_089666F8(game, self, answer == 0u ? 0u : 3u);
}

GT_FUNCTION(0x08975FDCu, func_08975FDC, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    read_stream(game, a1, frame, kWideSlots, 0x08CCDA08u, false);
    return func_08974618(game, self, frame.at(4u));
}

GT_FUNCTION(0x089EBF78u, func_089EBF78, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x150u);
    kept_v1 = (flags & ~(1u << 3u)) | (flag << 3u);
    put(game, self + 0x150u, kept_v1);
    return flag;
}

GT_FUNCTION(0x089EC038u, func_089EC038, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x150u);
    kept_v1 = (flags & ~(1u << 2u)) | (flag << 2u);
    put(game, self + 0x150u, kept_v1);
    return flag;
}

GT_FUNCTION(0x089EC0F8u, func_089EC0F8, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x150u);
    kept_v1 = (flags & ~(1u << 1u)) | (flag << 1u);
    put(game, self + 0x150u, kept_v1);
    return flag;
}

// Reads a byte from the stream a1 into bit 0 of the word at self + 0x150 (the flag helper).
// Reads a byte from the stream a1 (tag 0x08CCD9C0) and sets bit 0 of the word at self + 0x150 to (byte != 0).
GT_FUNCTION(0x089EC1B8u, func_089EC1B8, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x150u);
    kept_v1 = (flags & ~(1u << 0u)) | (flag << 0u);
    put(game, self + 0x150u, kept_v1);
    return flag;
}

GT_FUNCTION(0x08A0A7ACu, func_08A0A7AC, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x1A0u);
    kept_v1 = (flags & ~(1u << 0u)) | (flag << 0u);
    put(game, self + 0x1A0u, kept_v1);
    return flag;
}

// Reads a byte from the stream a1 into bit 1 of the word at self + 0x1A0 (the flag helper).
GT_FUNCTION(0x08A0AC10u, func_08A0AC10, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    read_stream(game, a1, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = u8_at(game, frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(game, self + 0x1A0u);
    kept_v1 = (flags & ~(1u << 1u)) | (flag << 1u);
    put(game, self + 0x1A0u, kept_v1);
    return flag;
}

// Object byte +0x34 (signed) that is not negative: func_08C7AB38(byte), func_08C7A988(0x2710), the byte becomes -1, and the
// handle at 0x08D41AD0+0x474 is released (func_08C7AA20). The halfword +0x30 then drops one of the counters at +0x48C (0x1000)
// or +0x488 (0x1001) before func_08C7AA08 releases the handle again. Otherwise the byte is returned unchanged.
GT_FUNCTION(0x08AEC800u, func_08AEC800, Void, (Game &game, u32 self)) {
    const u32 base = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    const s32 index = static_cast<s32>(sext(u8_at(game, self + 0x34u), 8));
    if (index < 0) return;
    call_address(game, 0x08C7AB38u, {static_cast<u32>(index)});
    call_address(game, 0x08C7A988u, {0x2710u});
    put8(game, self + 0x34u, 0xFFu);
    call_address(game, 0x08C7AA20u, {word(game, base + 0x474u), 1u, 0u});
    const s32 kind = static_cast<s32>(sext(u16_at(game, self + 0x30u), 16));
    if (kind == 0x1000) put(game, base + 0x48Cu, word(game, base + 0x48Cu) - 1u);
    else if (kind == 0x1001) put(game, base + 0x488u, word(game, base + 0x488u) - 1u);
    call_address(game, 0x08C7AA08u, {word(game, base + 0x474u), 1u});
}

} // namespace gt::game
