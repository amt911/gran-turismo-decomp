// Functions from 08BF0000 on, in address order.
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BF023Cu, func_08BF023C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF024Cu, func_08BF024C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF0288u, func_08BF0288, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF0298u, func_08BF0298, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF0628u, func_08BF0628, Void, (Game &game, u32 a0)) {
    func_089899EC(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF06B0u, func_08BF06B0, Word, (Game &game, u32 a0)) {
    return func_0898AA8C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0874u, func_08BF0874, Word, (Game &game, u32 a0)) {
    return func_0898D6D8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF087Cu, func_08BF087C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76B38u));
        put(game, 0x08D76B38u, node);
    }
    return word(game, 0x08D76B38u);
}

GT_FUNCTION(0x08BF0898u, func_08BF0898, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0898DA18(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF08A0u, func_08BF08A0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0898DA54(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (empty container accessor): see get_empty_container (guard, object, destructor).
GT_FUNCTION(0x08BF08A8u, func_08BF08A8, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76B30u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76B30u)) != 0u) {
            put(game, 0x08D76B3Cu + 16u, 0x08D76B3Cu + 4u);
            put(game, 0x08D76B3Cu + 20u, 0u);
            put(game, 0x08D76B3Cu + 4u, 0u);
            put(game, 0x08D76B3Cu + 8u, 0u);
            put(game, 0x08D76B3Cu + 12u, 0x08D76B3Cu + 4u);
            (void)func_08B64494(game, 0x08D76B30u);
            (void)func_08B77B1C(game, 0x0898FF78u);
        }
    }
    return 0x08D76B3Cu;
}

GT_FUNCTION(0x08BF0928u, func_08BF0928, Word, (Game &game, u32 a0)) {
    return func_0898FF88(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0930u, func_08BF0930, Void, (Game &game, u32 a0)) {
    func_08990720(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0938u, func_08BF0938, Word, (Game &game, u32 a0)) {
    return func_089912E8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0940u, func_08BF0940, Word, (Game &game, u32 a0)) {
    return func_0899218C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0948u, func_08BF0948, Void, (Game &game, u32 a0)) {
    func_089921A8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0950u, func_08BF0950, Word, (Game &game, u32 a0)) {
    return func_0899315C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0958u, func_08BF0958, Void, (Game &game, u32 a0)) {
    func_089931C0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0960u, func_08BF0960, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76B60u));
        put(game, 0x08D76B60u, node);
    }
    return word(game, 0x08D76B60u);
}

GT_FUNCTION(0x08BF097Cu, func_08BF097C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08993278(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF0984u, func_08BF0984, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF0960(game, self);
}

GT_FUNCTION(0x08BF09A0u, func_08BF09A0, Word, (Game &game, u32 a0)) {
    return func_08993F1C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF09A8u, func_08BF09A8, Void, (Game &game, u32 a0)) {
    func_08993F6C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF09B0u, func_08BF09B0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76B58u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76B58u)) != 0u) {
            put(game, 0x08D76B64u + 16u, 0x08D76B64u + 4u);
            put(game, 0x08D76B64u + 20u, 0u);
            put(game, 0x08D76B64u + 4u, 0u);
            put(game, 0x08D76B64u + 8u, 0u);
            put(game, 0x08D76B64u + 12u, 0x08D76B64u + 4u);
            (void)func_08B64494(game, 0x08D76B58u);
            (void)func_08B77B1C(game, 0x089941E0u);
        }
    }
    return 0x08D76B64u;
}

GT_FUNCTION(0x08BF0A30u, func_08BF0A30, Word, (Game &game, u32 a0)) {
    return func_089941F0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A38u, func_08BF0A38, Word, (Game &game, u32 a0)) {
    return func_08994DC4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A40u, func_08BF0A40, Void, (Game &game, u32 a0)) {
    func_08994E10(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A48u, func_08BF0A48, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76B88u));
        put(game, 0x08D76B88u, node);
    }
    return word(game, 0x08D76B88u);
}

GT_FUNCTION(0x08BF0A64u, func_08BF0A64, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089950FC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF0A6Cu, func_08BF0A6C, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF0A48(game, self);
}

GT_FUNCTION(0x08BF0A88u, func_08BF0A88, Word, (Game &game, u32 a0)) {
    return func_08995730(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A90u, func_08BF0A90, Void, (Game &game, u32 a0)) {
    func_0899574C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0A98u, func_08BF0A98, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76B80u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76B80u)) != 0u) {
            put(game, 0x08D76B8Cu + 16u, 0x08D76B8Cu + 4u);
            put(game, 0x08D76B8Cu + 20u, 0u);
            put(game, 0x08D76B8Cu + 4u, 0u);
            put(game, 0x08D76B8Cu + 8u, 0u);
            put(game, 0x08D76B8Cu + 12u, 0x08D76B8Cu + 4u);
            (void)func_08B64494(game, 0x08D76B80u);
            (void)func_08B77B1C(game, 0x089959C4u);
        }
    }
    return 0x08D76B8Cu;
}

GT_FUNCTION(0x08BF0B18u, func_08BF0B18, Word, (Game &game, u32 a0)) {
    return func_089959D4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF0B20u, func_08BF0B20, Float, (Game &game, u32 self)) {
    return float_at(game, self + 292u);
}

GT_FUNCTION(0x08BF0B28u, func_08BF0B28, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000124u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0B30u, func_08BF0B30, Float, (Game &game, u32 self)) {
    return float_at(game, self + 296u);
}

GT_FUNCTION(0x08BF0B38u, func_08BF0B38, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000128u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0B40u, func_08BF0B40, Word, (Game &game, u32 self)) {
    return word(game, self + 288u);
}

GT_FUNCTION(0x08BF0B48u, func_08BF0B48, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 288u, value);
}

GT_FUNCTION(0x08BF0B50u, func_08BF0B50, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x12Cu) & 1u;
}

// func_0899D5C0 with other constants:
GT_FUNCTION(0x08BF0B5Cu, func_08BF0B5C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x12Cu) & ~(1u << 0)) | (bit << 0);
    put(game, self + 0x12Cu, value);
    return value;
}

GT_FUNCTION(0x08BF0B70u, func_08BF0B70, Float, (Game &game, u32 self)) {
    return float_at(game, self + 308u);
}

GT_FUNCTION(0x08BF0B78u, func_08BF0B78, Float, (Game &game, u32 self)) {
    return float_at(game, self + 312u);
}

GT_FUNCTION(0x08BF0B80u, func_08BF0B80, Float, (Game &game, u32 self)) {
    return float_at(game, self + 316u);
}

GT_FUNCTION(0x08BF0B88u, func_08BF0B88, Float, (Game &game, u32 self)) {
    return float_at(game, self + 320u);
}

GT_FUNCTION(0x08BF0B90u, func_08BF0B90, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000134u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0B98u, func_08BF0B98, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000138u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0BA0u, func_08BF0BA0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000013Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0BA8u, func_08BF0BA8, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000140u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BF0BB0u, func_08BF0BB0, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76BB0u));
        put(game, 0x08D76BB0u, node);
    }
    return word(game, 0x08D76BB0u);
}

GT_FUNCTION(0x08BF0BCCu, func_08BF0BCC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08995EA0(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser): see node_init_then (the tail target).
GT_FUNCTION(0x08BF0BD4u, func_08BF0BD4, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF0BB0(game, self);
}

GT_FUNCTION(0x08BF0BF0u, func_08BF0BF0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

GT_FUNCTION(0x08BF0C00u, func_08BF0C00, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C0Cu, func_08BF0C0C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C14u, func_08BF0C14, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C20u, func_08BF0C20, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C28u, func_08BF0C28, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C34u, func_08BF0C34, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C3Cu, func_08BF0C3C, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C48u, func_08BF0C48, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C50u, func_08BF0C50, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C5Cu, func_08BF0C5C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF0C64u, func_08BF0C64, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C70u, func_08BF0C70, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C78u, func_08BF0C78, Word, (Game &)) {
    return 0x08C8C1E4u;
}

GT_FUNCTION(0x08BF0C84u, func_08BF0C84, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BF0C8Cu, func_08BF0C8C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x24u;
}

// Copies 8-byte float pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BF0C9Cu, func_08BF0C9C, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        if (dst != 0u) {
            put(game, dst, bits_of(float_at(game, src)));
            put(game, dst + 4u, bits_of(float_at(game, src + 4u)));
        }
        src += 8u;
        dst += 8u;
    }
}

// 0x08BF0DA0: copies 8-byte elements from a2 into [a0, a1), advancing 8 bytes at a time;
// returns the end pointer (v0).
GT_FUNCTION(0x08BF0DA0u, func_08BF0DA0, Void, (Game &game, u32 dest, u32 last, u32 source)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    if (last != dest) {
        do {
            kept_f0 = float_at(game, source);
            put(game, dest, bits_of(kept_f0));
            kept_f1 = float_at(game, source + 4u);
            put(game, dest + 4u, bits_of(kept_f1));
            dest += 8u;
        } while (last != dest);
    }
}

// 0x08BF0DCC: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BF0DCCu, func_08BF0DCC, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    while (src != end) {
        if (dst != 0u) {
            kept_f0 = float_at(game, src);
            put(game, dst, bits_of(kept_f0));
            kept_f1 = float_at(game, src + 4u);
            put(game, dst + 4u, bits_of(kept_f1));
        }
        src += 8u;
        dst += 8u;
    }
}

// 0x08BF0E04: copies a1 pairs of floats from a2 to a0, skipping the write when a0 is 0; v0 = a1 (0 when a1 is 0).
GT_FUNCTION(0x08BF0E04u, func_08BF0E04, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    if (count == 0u) {  return; }
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            put_float(game, destination, float_at(game, source));
            put_float(game, destination + 4u, float_at(game, source + 4u));
        }
        destination += 8u;
    } while (count != copied);
}

// 0x08BF0E8C, besides the copy: v1, f0 and f1 end as the original's last copy leaves them (v1 = that source record + 0x20,
// f0 = its float at +0x20, f1 = its float at +0x1C); they keep the caller's values when nothing is copied.
GT_FUNCTION(0x08BF0E8Cu, func_08BF0E8C, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                // lwc1/swc1 move the bits of each word: the copy is word for word (no float value is rebuilt on the way),
                // while f0/f1 keep the loaded floats as the asm leaves them.
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    put(game, destination + offset, word(game, source + offset));
                    put(game, destination + offset + 4u, word(game, source + offset + 4u));
                }
                put(game, destination + 0x20u, word(game, source + 0x20u));
            }
            source += 0x24u;
            destination += 0x24u;
        } while (source != end);
    }
    return destination;
}

GT_FUNCTION(0x08BF0F4Cu, func_08BF0F4C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x24u;
}

GT_FUNCTION(0x08BF100Cu, func_08BF100C, Void, (Game &game, u32 source, u32 end, u32 out)) {
    constexpr u32 kRecord = 0x24u;
    if (source == end) {
        return;
    }
    for (;;) {
        if (out != 0u) {
            for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, out + offset, word(game, source + offset));
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
}

GT_FUNCTION(0x08BF1070u, func_08BF1070, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// 0x08BF111C: copies a1 pairs of floats from a2 to a0, skipping the write when a0 is 0; v0 = a1 (0 when a1 is 0).
GT_FUNCTION(0x08BF111Cu, func_08BF111C, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    if (count == 0u) {  return; }
    u32 copied = 0u;
    do {
        ++copied;
        if (destination != 0u) {
            put_float(game, destination, float_at(game, source));
            put_float(game, destination + 4u, float_at(game, source + 4u));
        }
        destination += 8u;
    } while (count != copied);
}

// 0x08BF114C: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BF114Cu, func_08BF114C, Word, (Game &game, u32 src, u32 end, u32 dst)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    while (src != end) {
        if (dst != 0u) {
            kept_f0 = float_at(game, src);
            put(game, dst, bits_of(kept_f0));
            kept_f1 = float_at(game, src + 4u);
            put(game, dst + 4u, bits_of(kept_f1));
        }
        src += 8u;
        dst += 8u;
    }
    return dst;
}

GT_FUNCTION(0x08BF1250u, func_08BF1250, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF19D4u, func_08BF19D4, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76BA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76BA8u)) != 0u) {
            put(game, 0x08D76BB4u + 16u, 0x08D76BB4u + 4u);
            put(game, 0x08D76BB4u + 20u, 0u);
            put(game, 0x08D76BB4u + 4u, 0u);
            put(game, 0x08D76BB4u + 8u, 0u);
            put(game, 0x08D76BB4u + 12u, 0x08D76BB4u + 4u);
            (void)func_08B64494(game, 0x08D76BA8u);
            (void)func_08B77B1C(game, 0x089978B8u);
        }
    }
    return 0x08D76BB4u;
}

GT_FUNCTION(0x08BF1A54u, func_08BF1A54, Word, (Game &game, u32 a0)) {
    return func_089978C8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A5Cu, func_08BF1A5C, Word, (Game &game, u32 a0)) {
    return func_08997A4C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A64u, func_08BF1A64, Void, (Game &game, u32 a0)) {
    func_08997B2C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF1A6Cu, func_08BF1A6C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1A7Cu, func_08BF1A7C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF1AB8u, func_08BF1AB8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1AC8u, func_08BF1AC8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF1B04u, func_08BF1B04, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1B14u, func_08BF1B14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF1B50u, func_08BF1B50, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF1B60u, func_08BF1B60, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF2294u, func_08BF2294, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C258u + 4u), static_lo = word(game, 0x08C8C258u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BF218C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BF2FB0u, func_08BF2FB0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF2FC0u, func_08BF2FC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF3104u, func_08BF3104, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C268u + 4u), static_lo = word(game, 0x08C8C268u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BF2FFC(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BF314Cu, func_08BF314C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF315Cu, func_08BF315C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF32A0u, func_08BF32A0, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C278u + 4u), static_lo = word(game, 0x08C8C278u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BF3198(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BF32E8u, func_08BF32E8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BF32F8u, func_08BF32F8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF3334u, func_08BF3334, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76BD8u));
        put(game, 0x08D76BD8u, node);
    }
    return word(game, 0x08D76BD8u);
}

GT_FUNCTION(0x08BF3350u, func_08BF3350, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08999708(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF3358u, func_08BF3358, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF3334(game, self);
}

GT_FUNCTION(0x08BF3374u, func_08BF3374, Word, (Game &game, u32 a0)) {
    return func_0899A490(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF337Cu, func_08BF337C, Void, (Game &game, u32 a0)) {
    func_0899A4E0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF3384u, func_08BF3384, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76BD0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76BD0u)) != 0u) {
            put(game, 0x08D76BDCu + 16u, 0x08D76BDCu + 4u);
            put(game, 0x08D76BDCu + 20u, 0u);
            put(game, 0x08D76BDCu + 4u, 0u);
            put(game, 0x08D76BDCu + 8u, 0u);
            put(game, 0x08D76BDCu + 12u, 0x08D76BDCu + 4u);
            (void)func_08B64494(game, 0x08D76BD0u);
            (void)func_08B77B1C(game, 0x0899A784u);
        }
    }
    return 0x08D76BDCu;
}

GT_FUNCTION(0x08BF3404u, func_08BF3404, Word, (Game &game, u32 a0)) {
    return func_0899A794(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF3414u, func_08BF3414, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 288u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF3424u, func_08BF3424, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 290u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF3434u, func_08BF3434, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 292u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF3444u, func_08BF3444, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 294u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF3454u, func_08BF3454, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 296u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF3464u, func_08BF3464, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 298u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08BF346Cu, func_08BF346C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76C00u));
        put(game, 0x08D76C00u, node);
    }
    return word(game, 0x08D76C00u);
}

GT_FUNCTION(0x08BF3488u, func_08BF3488, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0899AA2C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BF3490u, func_08BF3490, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BF346C(game, self);
}

GT_FUNCTION(0x08BF34ACu, func_08BF34AC, Word, (Game &)) {
    return 0x08C8C374u;
}

GT_FUNCTION(0x08BF34B8u, func_08BF34B8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF3558u, func_08BF3558, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF35A0u, func_08BF35A0, Word, (Game &game, u32 a0)) {
    return func_0899AFE8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF35A8u, func_08BF35A8, Void, (Game &game, u32 a0)) {
    func_0899B004(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF37C0u, func_08BF37C0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76BF8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76BF8u)) != 0u) {
            put(game, 0x08D76C04u + 16u, 0x08D76C04u + 4u);
            put(game, 0x08D76C04u + 20u, 0u);
            put(game, 0x08D76C04u + 4u, 0u);
            put(game, 0x08D76C04u + 8u, 0u);
            put(game, 0x08D76C04u + 12u, 0x08D76C04u + 4u);
            (void)func_08B64494(game, 0x08D76BF8u);
            (void)func_08B77B1C(game, 0x0899B170u);
        }
    }
    return 0x08D76C04u;
}

GT_FUNCTION(0x08BF3840u, func_08BF3840, Word, (Game &game, u32 a0)) {
    return func_0899B180(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BF39C4u, func_08BF39C4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF39D4u, func_08BF39D4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BF3A10u, func_08BF3A10, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BF3A74: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BF3A74u, func_08BF3A74, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BF3AE8u, func_08BF3AE8, Word, (Game &game, u32 self)) {
    return word(game, self + 64u);
}

GT_FUNCTION(0x08BF3AF0u, func_08BF3AF0, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 64u, value);
}

GT_FUNCTION(0x08BF3AF8u, func_08BF3AF8, Word, (Game &)) {
    return 0x08C8C420u;
}

GT_FUNCTION(0x08BF3B04u, func_08BF3B04, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BF3B0Cu, func_08BF3B0C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BF3BACu, func_08BF3BAC, Word, (Game &)) {
    return 0x08C8C420u;
}

GT_FUNCTION(0x08BF3BB8u, func_08BF3BB8, Word, (Game &)) {
    return 20u;
}

// func_08BE8EE4 with other constants:
GT_FUNCTION(0x08BF3BC0u, func_08BF3BC0, Word, (Game &game)) {
    return word(game, 0x0u);
}

GT_FUNCTION(0x08BF3BC8u, func_08BF3BC8, Void, (Game &)) {
}

GT_FUNCTION(0x08BF3BD0u, func_08BF3BD0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA2C10(game, self, a1);
}

GT_FUNCTION(0x08BF3BF8u, func_08BF3BF8, Word, (Game &game, u32 a0)) {
    return func_08AA2920(game, a0);
}

GT_FUNCTION(0x08BF3C00u, func_08BF3C00, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BF3C48u, func_08BF3C48, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BF3C58u, func_08BF3C58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
