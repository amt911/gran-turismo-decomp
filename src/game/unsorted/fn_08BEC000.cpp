// Functions from 08BEC000 on, in address order.
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BEC1A4u, func_08BEC1A4, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC208: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC208u, func_08BEC208, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC27Cu, func_08BEC27C, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC2E0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC2E0u, func_08BEC2E0, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC354u, func_08BEC354, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC3B8: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC3B8u, func_08BEC3B8, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC42Cu, func_08BEC42C, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC490: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC490u, func_08BEC490, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC504u, func_08BEC504, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC568: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC568u, func_08BEC568, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC5DCu, func_08BEC5DC, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC640: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC640u, func_08BEC640, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC6B4u, func_08BEC6B4, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC718: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC718u, func_08BEC718, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC78Cu, func_08BEC78C, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC7F0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC7F0u, func_08BEC7F0, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEC864u, func_08BEC864, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDE00u);
    return func_089D6684(game, self);
}

GT_FUNCTION(0x08BEC874u, func_08BEC874, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDE00u);
    {
        Frame frame(game, 0x10u);
        func_089D6684(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEC8A8u, func_08BEC8A8, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76A60u));
        put(game, 0x08D76A60u, node);
    }
    return word(game, 0x08D76A60u);
}

GT_FUNCTION(0x08BEC8C4u, func_08BEC8C4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08974310(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEC8CCu, func_08BEC8CC, Void, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    func_08BEC8A8(game, self);
}

GT_FUNCTION(0x08BEC8E8u, func_08BEC8E8, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76A64u));
        put(game, 0x08D76A64u, node);
    }
    return word(game, 0x08D76A64u);
}

GT_FUNCTION(0x08BEC904u, func_08BEC904, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BEC8E8(game, self);
}

GT_FUNCTION(0x08BEC920u, func_08BEC920, Word, (Game &)) {
    return 0x08C8BD18u;
}

GT_FUNCTION(0x08BEC92Cu, func_08BEC92C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BEC934u, func_08BEC934, Word, (Game &)) {
    return 0x08C8BD18u;
}

GT_FUNCTION(0x08BEC940u, func_08BEC940, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BECBFCu, func_08BECBFC, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BECC44u, func_08BECC44, Void, (Game &game, u32 a0)) {
    func_08974E28(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BECC4Cu, func_08BECC4C, Word, (Game &game, u32 a0)) {
    return func_08974E9C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BECD5Cu, func_08BECD5C, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8BD5Cu + 4u), static_lo = word(game, 0x08C8BD5Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BECC54(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BECDA4u, func_08BECDA4, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76A50u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76A50u)) != 0u) {
            put(game, 0x08D76A68u + 16u, 0x08D76A68u + 4u);
            put(game, 0x08D76A68u + 20u, 0u);
            put(game, 0x08D76A68u + 4u, 0u);
            put(game, 0x08D76A68u + 8u, 0u);
            put(game, 0x08D76A68u + 12u, 0x08D76A68u + 4u);
            (void)func_08B64494(game, 0x08D76A50u);
            (void)func_08B77B1C(game, 0x089751ACu);
        }
    }
    return 0x08D76A68u;
}

GT_FUNCTION(0x08BECE24u, func_08BECE24, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76A58u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76A58u)) != 0u) {
            put(game, 0x08D76A80u + 16u, 0x08D76A80u + 4u);
            put(game, 0x08D76A80u + 20u, 0u);
            put(game, 0x08D76A80u + 4u, 0u);
            put(game, 0x08D76A80u + 8u, 0u);
            put(game, 0x08D76A80u + 12u, 0x08D76A80u + 4u);
            (void)func_08B64494(game, 0x08D76A58u);
            (void)func_08B77B1C(game, 0x089751BCu);
        }
    }
    return 0x08D76A80u;
}

GT_FUNCTION(0x08BECEA4u, func_08BECEA4, Word, (Game &game, u32 a0)) {
    return func_08975270(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BED1A8u, func_08BED1A8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED1B8u, func_08BED1B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BED2FCu, func_08BED2FC, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8BD64u + 4u), static_lo = word(game, 0x08C8BD64u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08BED1F4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BED344u, func_08BED344, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED354u, func_08BED354, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

// --- 0x08BED390 ---
// vector<T>::insert at a position; T is 0x30 bytes (word 0 = vtable, words +4 / +8, floats +0xC..+0x2C).
// When the vector is full it grows (0x08B35840 allocates, 0x08BE64BC moves the two ranges, 0x08BE58F0
// destroys the old ones); otherwise the last element is copied into the free slot, the tail is shifted up
// one slot (fields +4..+0x2C, the destination's vtable word left alone), the stack temporary built from
// a2 is copied into *position and destroyed by 0x089D6684.
GT_FUNCTION(0x08BED390u, func_08BED390, Void, (Game &game, u32 self, u32 position, u32 value)) {
    Frame frame(game, 0x60u);
    u32 end = word(game, self + 4u);
    if (end == word(game, self + 8u)) {
        // Grow: count = (end - begin) / 0x30 through the compiler's multiply; the doubled count is
        // clamped by the asm's overflow test (which leaves 0xFFFFFFF0 as the byte count).
        const s32 current = static_cast<s32>(
            (static_cast<u32>(static_cast<s32>(end - word(game, self)) >> 4)) * 0xAAAAAAABu);
        s32 count = current;
        if (count == 0x05555555) count = static_cast<s32>(static_cast<u32>(func_08B5ADDC(game, 0x08CA2DA8u)));
        u32 bytes;
        if (count == 0) {
            bytes = 0x30u;  // a0 = 1, a0 * 0x30
        } else {
            const u32 grown = static_cast<u32>(count) << 1;
            if (grown < static_cast<u32>(count)) {
                bytes = 0xFFFFFFF0u;
            } else {
                bytes = (grown << 6) - (grown << 4);
            }
        }
        const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        const u32 first = func_08BE64BC(game, word(game, self), position, block);
        if (first != 0u) {
            const u32 w4 = word(game, value + 4u);
            const u32 w8 = word(game, value + 8u);
            const float f0 = float_at(game, value + 0xCu);
            const float f1 = float_at(game, value + 0x10u);
            const float f2 = float_at(game, value + 0x14u);
            const float f3 = float_at(game, value + 0x18u);
            const float f4 = float_at(game, value + 0x1Cu);
            const float f5 = float_at(game, value + 0x20u);
            const float f6 = float_at(game, value + 0x24u);
            const float f7 = float_at(game, value + 0x28u);
            const float f8 = float_at(game, value + 0x2Cu);
            put(game, first + 4u, w4);
            put(game, first + 8u, w8);
            put_float(game, first + 0xCu, f0);
            put_float(game, first + 0x10u, f1);
            put_float(game, first + 0x14u, f2);
            put_float(game, first + 0x18u, f3);
            put_float(game, first + 0x1Cu, f4);
            put(game, first, 0x08CCDE00u);
            put_float(game, first + 0x20u, f5);
            put_float(game, first + 0x24u, f6);
            put_float(game, first + 0x28u, f7);
            put_float(game, first + 0x2Cu, f8);
        }
        const u32 old_end = word(game, self + 4u);
        const u32 second = func_08BE64BC(game, position, old_end, first + 0x30u);
        func_08BE58F0(game, word(game, self), word(game, self + 4u), frame.at(0u));
        const u32 old_begin = word(game, self);
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        put(game, self + 8u, block + bytes);
        put(game, self + 4u, second);
        put(game, self, block);
        return;
    }
    if (end != 0u) {
        // Copy the last element into the new slot [end].
        const u32 last = end - 0x30u;
        const u32 w4 = word(game, last + 4u);
        const u32 w8 = word(game, last + 8u);
        const float f0 = float_at(game, last + 0xCu);
        const float f1 = float_at(game, last + 0x10u);
        const float f2 = float_at(game, last + 0x14u);
        const float f3 = float_at(game, last + 0x18u);
        const float f4 = float_at(game, last + 0x1Cu);
        const float f5 = float_at(game, last + 0x20u);
        const float f6 = float_at(game, last + 0x24u);
        const float f7 = float_at(game, last + 0x28u);
        const float f8 = float_at(game, last + 0x2Cu);
        put(game, end + 4u, w4);
        put(game, end + 8u, w8);
        put_float(game, end + 0xCu, f0);
        put_float(game, end + 0x10u, f1);
        put_float(game, end + 0x14u, f2);
        put_float(game, end + 0x18u, f3);
        put_float(game, end + 0x1Cu, f4);
        put(game, end, 0x08CCDE00u);
        put_float(game, end + 0x20u, f5);
        put_float(game, end + 0x24u, f6);
        put_float(game, end + 0x28u, f7);
        put_float(game, end + 0x2Cu, f8);
        end = word(game, self + 4u);
    }
    // Number of elements to shift: ((end - 0x30) - position) / 0x30, the low word of the product (the
    // byte distance is a multiple of 0x30 and the compiler uses the multiply's low half).
    const s32 shift_count = static_cast<s32>(
        (static_cast<u32>(static_cast<s32>((end - 0x30u) - position) >> 4)) * 0xAAAAAAABu);
    put(game, self + 4u, end + 0x30u);
    // The temporary element at frame+4, built from a2 (vtable word included).
    const u32 vw4 = word(game, value + 4u);
    const u32 vw8 = word(game, value + 8u);
    const float vf0 = float_at(game, value + 0xCu);
    const float vf1 = float_at(game, value + 0x10u);
    const float vf2 = float_at(game, value + 0x14u);
    const float vf3 = float_at(game, value + 0x18u);
    const float vf4 = float_at(game, value + 0x1Cu);
    const float vf5 = float_at(game, value + 0x20u);
    const float vf6 = float_at(game, value + 0x24u);
    const float vf7 = float_at(game, value + 0x28u);
    const float vf8 = float_at(game, value + 0x2Cu);
    put(game, frame.at(4u), 0x08CCDE00u);
    put(game, frame.at(8u), vw4);
    put(game, frame.at(0xCu), vw8);
    put_float(game, frame.at(0x10u), vf0);
    put_float(game, frame.at(0x14u), vf1);
    put_float(game, frame.at(0x18u), vf2);
    put_float(game, frame.at(0x1Cu), vf3);
    put_float(game, frame.at(0x20u), vf4);
    put_float(game, frame.at(0x24u), vf5);
    put_float(game, frame.at(0x28u), vf6);
    put_float(game, frame.at(0x2Cu), vf7);
    put_float(game, frame.at(0x30u), vf8);
    if (shift_count > 0) {
        u32 src = end - 4u;
        u32 dst = end + 0x2Cu;
        s32 moved = 0;
        do {
            src -= 0x30u;
            dst -= 0x30u;
            const u32 s = src - 0x2Cu;
            const u32 d = dst - 0x2Cu;
            const u32 w4 = word(game, s + 4u);
            const u32 w8 = word(game, s + 8u);
            const float f0 = float_at(game, s + 0xCu);
            const float f1 = float_at(game, s + 0x10u);
            const float f2 = float_at(game, s + 0x14u);
            const float f3 = float_at(game, s + 0x18u);
            const float f4 = float_at(game, s + 0x1Cu);
            const float f5 = float_at(game, s + 0x20u);
            const float f6 = float_at(game, s + 0x24u);
            const float f7 = float_at(game, s + 0x28u);
            const float f8 = float_at(game, s + 0x2Cu);
            put(game, d + 4u, w4);
            put(game, d + 8u, w8);
            put_float(game, d + 0xCu, f0);
            put_float(game, d + 0x10u, f1);
            put_float(game, d + 0x14u, f2);
            put_float(game, d + 0x18u, f3);
            put_float(game, d + 0x1Cu, f4);
            put_float(game, d + 0x20u, f5);
            put_float(game, d + 0x24u, f6);
            put_float(game, d + 0x28u, f7);
            put_float(game, d + 0x2Cu, f8);
            ++moved;
        } while (moved != shift_count);
    }
    // Copy the temporary into *position (the vtable word is left alone) and destroy the temporary.
    put(game, position + 4u, word(game, frame.at(8u)));
    put(game, position + 8u, word(game, frame.at(0xCu)));
    put_float(game, position + 0xCu, float_at(game, frame.at(0x10u)));
    put_float(game, position + 0x10u, float_at(game, frame.at(0x14u)));
    put_float(game, position + 0x14u, float_at(game, frame.at(0x18u)));
    put_float(game, position + 0x18u, float_at(game, frame.at(0x1Cu)));
    put_float(game, position + 0x1Cu, float_at(game, frame.at(0x20u)));
    put_float(game, position + 0x20u, float_at(game, frame.at(0x24u)));
    put_float(game, position + 0x24u, float_at(game, frame.at(0x28u)));
    put_float(game, position + 0x28u, float_at(game, frame.at(0x2Cu)));
    put_float(game, position + 0x2Cu, float_at(game, frame.at(0x30u)));
    put(game, frame.at(4u), 0x08CCDE00u);
    func_089D6684(game, frame.at(4u));
}

GT_FUNCTION(0x08BED7F0u, func_08BED7F0, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BED854: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED854u, func_08BED854, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BED8C8u, func_08BED8C8, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BED92C: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED92Cu, func_08BED92C, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEDC58u, func_08BEDC58, Word, (Game &game, u32 a0)) {
    return func_08976B80(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC60u, func_08BEDC60, Void, (Game &game, u32 a0)) {
    func_08976B9C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC68u, func_08BEDC68, Word, (Game &game, u32 a0)) {
    return func_089770A4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC70u, func_08BEDC70, Void, (Game &game, u32 a0)) {
    func_089770C0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEDC78u, func_08BEDC78, Word, (Game &)) {
    return 0x08C8BDBCu;
}

GT_FUNCTION(0x08BEDC84u, func_08BEDC84, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BEDC8Cu, func_08BEDC8C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A68CD4(game);
    return value;
}

GT_FUNCTION(0x08BEDCA8u, func_08BEDCA8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCE030u);
    return 0x08CCE030u;
}

GT_FUNCTION(0x08BEDCB8u, func_08BEDCB8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE030u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEDCC8u, func_08BEDCC8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCD0u, func_08BEDCD0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCDFF8u);
    return 0x08CCDFF8u;
}

GT_FUNCTION(0x08BEDCE0u, func_08BEDCE0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDFF8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEDCF0u, func_08BEDCF0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCF8u, func_08BEDCF8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDD00u, func_08BEDD00, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x4u, 4294967295u);
    return 4294967295u;
}

GT_FUNCTION(0x08BEDD0Cu, func_08BEDD0C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 514u);
}

GT_FUNCTION(0x08BEDD14u, func_08BEDD14, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 514u, value);
}

GT_FUNCTION(0x08BEDD1Cu, func_08BEDD1C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 515u);
}

GT_FUNCTION(0x08BEDD24u, func_08BEDD24, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 515u, value);
}

GT_FUNCTION(0x08BEDD2Cu, func_08BEDD2C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 516u);
}

GT_FUNCTION(0x08BEDD34u, func_08BEDD34, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 516u, value);
}

GT_FUNCTION(0x08BEDD3Cu, func_08BEDD3C, Word, (Game &)) {
    return 0x08C8BDBCu;
}

GT_FUNCTION(0x08BEDD48u, func_08BEDD48, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEDD50u, func_08BEDD50, Word, (Game &)) {
    return 0x08C8BDBCu;
}

GT_FUNCTION(0x08BEDD5Cu, func_08BEDD5C, Word, (Game &)) {
    return 36u;
}

// func_08BEDD64(list): the nodes {next, prev, holder at +8} (12 bytes) other than the head are destroyed one by one (func_08A5B9EC(node + 8), then
// freed).
GT_FUNCTION(0x08BEDD64u, func_08BEDD64, Void, (Game &game, u32 head)) {
    u32 node = word(game, head);
    if (node == head) return;
    Frame frame(game, 0x10u);
    u32 next = word(game, node);
    for (;;) {
        (void)gt_core_holder_destroy(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
        if (head == next) break;
        next = word(game, node);
    }
}

// func_08BEDDC4(list): destroys a circular list of {next, prev, holder at +8} nodes (12 bytes) other than the head `list`:
// each node's holder is destroyed (func_08A5B9EC(node + 8)) and the node freed (func_08A5BC54(node, 12, 4)).
GT_FUNCTION(0x08BEDDC4u, func_08BEDDC4, Void, (Game &game, u32 head)) {
    u32 node = word(game, head);
    if (node == head) return;
    Frame frame(game, 0x10u);
    u32 next = word(game, node);
    for (;;) {
        (void)gt_core_holder_destroy(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
        if (head == next) break;
        next = word(game, node);
    }
}

// 0x08BEDF34 (a0 = sentinel, a1 = an argument, a2 = another): walks the circular list at *(a0) (nodes followed at
// +0) until it comes back to a0, and for every node whose +8 matches, allocates and copies it, then unlinks it.
GT_FUNCTION(0x08BEDF34u, func_08BEDF34, Void, (Game &game, u32 sentinel, u32 argument_value, u32 extra)) {
    Frame frame(game, 0x20u);
    u32 node = word(game, sentinel);
    while (node != sentinel) {
        const u32 next = word(game, node);
        const u32 element = word(game, node + 8u);
        if (element == 0u) gt_core_null_object_check(game);
        const u32 matched = gt_game_isInstanceOf(game, element, argument_value);
        if (matched != 0u) {
            const u32 block = func_08A5BC20(game, 0xCu, 4u);
            const u32 target = block + 8u;
            if (target != 0u) func_089FDAC8(game, target, node + 8u);
            func_08B5C078(game, block, extra);
            func_08BEDE24(game, sentinel, node);
        }
        node = next;
    }
}

GT_FUNCTION(0x08BEE014u, func_08BEE014, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEE05Cu, func_08BEE05C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCE030u);
    return 0x08CCE030u;
}

GT_FUNCTION(0x08BEE06Cu, func_08BEE06C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE030u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEE07Cu, func_08BEE07C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCDFF8u);
    return 0x08CCDFF8u;
}

GT_FUNCTION(0x08BEE08Cu, func_08BEE08C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDFF8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEE500u, func_08BEE500, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8BDE8u + 4u), static_lo = word(game, 0x08C8BDE8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BEE3F8(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BEE548u, func_08BEE548, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEE558u, func_08BEE558, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BEE594u, func_08BEE594, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BEE5A4u, func_08BEE5A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

// 0x08BEE82C (a0 = the list head, a1 = the key): walks the list from word(a0) while func_089FD6E0(key, node's word at
// +8) answers nonzero: func_08B5C094(node), func_08A5B9EC(node + 8) and func_08A5BC54(node, 0xC, 4) free it. A head that
// is the list itself returns it; otherwise v0 = the node that closed the walk.
GT_FUNCTION(0x08BEE82Cu, func_08BEE82C, Void, (Game &game, u32 list, u32 key)) {
    Frame frame(game, 0x20u);
    u32 node = word(game, list);
    if (node == list) {
        return;
    }
    for (;;) {
        const u32 next = word(game, node);
        if (func_089FD6E0(game, key, word(game, node + 8u)) != 0u) {
            func_08B5C094(game, node);
            gt_core_holder_destroy(game, node + 8u);
            func_08A5BC54(game, node);
        }
        node = next;
        if (node == list) {
            return;
        }
    }
}

// func_XXXXXXXX (empty container accessor): see get_empty_container.
GT_FUNCTION(0x08BEE9BCu, func_08BEE9BC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76A98u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76A98u)) != 0u) {
            put(game, 0x08D76AA0u + 16u, 0x08D76AA0u + 4u);
            put(game, 0x08D76AA0u + 20u, 0u);
            put(game, 0x08D76AA0u + 4u, 0u);
            put(game, 0x08D76AA0u + 8u, 0u);
            put(game, 0x08D76AA0u + 12u, 0x08D76AA0u + 4u);
            (void)func_08B64494(game, 0x08D76A98u);
            (void)func_08B77B1C(game, 0x0897D65Cu);
        }
    }
    return 0x08D76AA0u;
}

GT_FUNCTION(0x08BEEA3Cu, func_08BEEA3C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76AC0u));
        put(game, 0x08D76AC0u, node);
    }
    return word(game, 0x08D76AC0u);
}

GT_FUNCTION(0x08BEEA58u, func_08BEEA58, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0897E4F0(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BEEA60u, func_08BEEA60, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BEEA3C(game, self);
}

GT_FUNCTION(0x08BEEA7Cu, func_08BEEA7C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0897E52C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BEEA84u, func_08BEEA84, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BEEA94u, func_08BEEA94, Word, (Game &)) {
    return 0x08C8BF14u;
}

GT_FUNCTION(0x08BEEAA0u, func_08BEEAA0, Word, (Game &)) {
    return 24u;
}

// func_08BEEAA8(self, first, second): a value object made by func_08A76AA0 in the frame goes to the function at
// self->+0x14 as (temp, first, 1, second), then is destroyed.
GT_FUNCTION(0x08BEEAA8u, func_08BEEAA8, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08A76AA0(game, temporary);
    call_pointer(game, word(game, self + 0x14u), {temporary, first, 1u, second});
    return gt_core_holder_destroy(game, temporary);
}

GT_FUNCTION(0x08BEEBB4u, func_08BEEBB4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, 0x08C8BF28u + 4u);
    const u32 first = word(game, 0x08C8BF28u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    func_08BEEB08(game, a0, a1, frame.at(0u), a2, a3);
}

GT_FUNCTION(0x08BEEBF0u, func_08BEEBF0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE118u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEEC00u, func_08BEEC00, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE118u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08BEED1C(self, text, count) -> self: the libstdc++ copy-on-write string append(text, count). Over the maximum size
// func_08B5ADDC(0x08CA3454) reports the length error; when the capacity is short or the rep is shared the rep is
// reallocated by func_08B864EC(self, new length) (text keeps its offset when it points into the old buffer); the count
// bytes are copied (one inline, otherwise func_08B79A88), and the rep's count and length are updated and the string ends
// with the terminator byte at 0x08CB7430.
GT_FUNCTION(0x08BEED1Cu, func_08BEED1C, Void, (Game &game, u32 self, u32 text, u32 count)) {
    if (count == 0u) return;
    Frame frame(game, 0x20u);
    u32 data = word(game, self);
    const u32 length = word(game, data - 0xCu);
    u32 capacity;
    if (0x3FFFFFFCu - length < count) capacity = static_cast<u32>(func_08B5ADDC(game, 0x08CA3454u));
    else capacity = word(game, data - 8u);
    const u32 total = count + length;
    if (capacity < total || signed_of(word(game, data - 4u)) > 0) {
        if (text < data || data + length < text) {
            func_08B864EC(game, self, total);
            data = word(game, self);
        } else {
            const u32 offset = text - data;
            func_08B864EC(game, self, total);
            data = word(game, self);
            text = data + offset;
        }
    }
    const u32 end = data + word(game, data - 0xCu);
    if (count == 1u) put8(game, end, u8_at(game, text));
    else gt_libc_memcpy(game, end, text, count);
    const u32 current = word(game, self);
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, total);
    put8(game, current + total, u8_at(game, 0x08CB7430u));
}

// func_08BEEE28(list): destroys a circular list of 12-byte nodes whose [8] is the characters of a string representation: for every node the representation (characters - 0xC) that is not the shared empty
// one (D_08D74FD0) gets func_08B60804(characters - 4, -1) (the reference count decrement); a result of 0 or less runs func_08B8542C(representation, &local); the node is freed by func_08A5BC54(node, 0xC, 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty list, a representation other than the shared empty one (the func_08B60804 decrement and, for an answer of 0 or less, func_08B8542C) and a list of more than one node; every compared node held the shared empty representation.
GT_FUNCTION(0x08BEEE28u, func_08BEEE28, Void, (Game &game, u32 head)) {
    Frame frame(game, 0x30u);
    u32 node = word(game, head);
    if (node == head) return;
    for (;;) {
        const u32 characters = word(game, node + 8u);
        const u32 next = word(game, node);
        const u32 representation = characters - 0xCu;
        if (representation != 0x08D74FD0u) {
            const u32 answer = func_08B60804(game, characters - 4u, 0xFFFFFFFFu);
            if (!(signed_of(answer) > 0)) (void)func_08B8542C(game, representation);
        }
        func_08A5BC54(game, node);
        node = next;
        if (next == head) break;
    }
}

GT_FUNCTION(0x08BEEEC8u, func_08BEEEC8, Void, (Game &game, u32 a0)) {
    func_0897EA6C(game, a0 + 0xFFFFFFC8u);
}

// func_08BEEF60(p, q): swaps the words *p and *q (two string data pointers) after resetting a negative count (word +8 of data - 12) to 0 in each; v0
// = the old *p. Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative count in *p or in *q (reset
// to 0).
GT_FUNCTION(0x08BEEF60u, func_08BEEF60, Void, (Game &game, u32 p, u32 q)) {
    const u32 first_rep = word(game, p) - 12u;
    if (static_cast<s32>(word(game, first_rep + 8u)) < 0) put(game, first_rep + 8u, 0u);
    u32 second = word(game, q);
    const u32 second_rep = second - 12u;
    if (static_cast<s32>(word(game, second_rep + 8u)) < 0) {
        put(game, second_rep + 8u, 0u);
        second = word(game, q);
    }
    const u32 first = word(game, p);
    put(game, p, second);
    put(game, q, first);
}

GT_FUNCTION(0x08BEEFA0u, func_08BEEFA0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76AB8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76AB8u)) != 0u) {
            put(game, 0x08D76AC4u + 16u, 0x08D76AC4u + 4u);
            put(game, 0x08D76AC4u + 20u, 0u);
            put(game, 0x08D76AC4u + 4u, 0u);
            put(game, 0x08D76AC4u + 8u, 0u);
            put(game, 0x08D76AC4u + 12u, 0x08D76AC4u + 4u);
            (void)func_08B64494(game, 0x08D76AB8u);
            (void)func_08B77B1C(game, 0x0897FC38u);
        }
    }
    return 0x08D76AC4u;
}

GT_FUNCTION(0x08BEF020u, func_08BEF020, Word, (Game &game, u32 a0)) {
    return func_0897FC48(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEF028u, func_08BEF028, Word, (Game &game, u32 a0)) {
    return func_0898325C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BEF030u, func_08BEF030, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76AE8u));
        put(game, 0x08D76AE8u, node);
    }
    return word(game, 0x08D76AE8u);
}

// 0x08BEF08C (a0 = source, a1 = end, a2 = destination): copies floats from source to destination while the source advances
// (the source pointer is bumped in the delay slot of the null-destination test, so a null destination only skips the store
// once, and the destination still advances). v0 = the advanced destination.
GT_FUNCTION(0x08BEF08Cu, func_08BEF08C, Void, (Game &game, u32 source, u32 end, u32 dest)) {
    if (source == end) return;
    u32 next = source;
    for (;;) {
        next += 4u;  // `addiu v1, v1, 4` sits in the delay slot of `beqz dest` and runs either way
        if (dest != 0u) put_float(game, dest, float_at(game, source));
        source = next;
        dest += 4u;
        if (next == end) break;
    }
}

// func_08BEF0EC(dest, count, source): count times: if (dest) *dest = *source (a word, re-read each time: dest may cover source); dest += 4.
// v0 = count.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (v0 = 0 from the delay slot), and a null dest (the copy is skipped, the count and dest still advance in the delay slots).
GT_FUNCTION(0x08BEF0ECu, func_08BEF0EC, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) put(game, dest, word(game, source));
        dest += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08BEF140u, func_08BEF140, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BEF1A8u, func_08BEF1A8, Void, (Game &game, u32 vec, u32 first, u32 last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = word(game, vec + 4u) - last;
    Frame frame(game, 0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BEF140(game, tail + first, word(game, vec + 4u));
    put(game, vec + 4u, word(game, vec + 4u) - bytes);
}

// func_08BEF574(this = a0, other = a1): assignment of a vector of 4-byte elements (begin / end / capacity-end words at +0 / +4 / +8); v0 = this. n = other's element count s5. this == other: nothing. Capacity < n: a new block func_08A5BC20(n * 4, 4), func_08BEF08C(other.begin, other.end, block, sp) copies, func_08BEEA84(begin, end, sp+3) destroys the old range,
// the old block is released with func_08A5BC54(begin, capacity bytes, 4) when it exists, begin = block, capacity-end = block + n * 4, end = begin + n * 4. Size >= n: func_08B79BAC(begin, other.begin, n * 4) (a memmove), func_08BEF140(begin + n * 4, end, sp+2) destroys the tail, end = begin + n * 4.
// Size < n: func_08B79BAC(begin, other.begin, size * 4), then func_08BEF08C(other.begin + ((end - begin) & ~3), other.end, end, sp+1) copies the rest; end = begin + n * 4.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (other == self) {`; `if (old != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old, bytes, 4u});`; `if (!(size < s5)) {`.
GT_FUNCTION(0x08BEF574u, func_08BEF574, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x40u);
    if (other == self) {
        return;
    }
    const u32 s2 = word(game, self);
    const u32 s3 = word(game, other);
    const u32 s6 = word(game, other + 4u);
    const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - s2) >> 2);
    const u32 s4 = s6 - s3;
    const u32 s5 = static_cast<u32>(signed_of(s4) >> 2);
    const u32 s7 = s5 << 2;
    u32 a0;
    if (capacity < s5) {
        const u32 block = func_08A5BC20(game, s7, 4u);
        func_08BEF08C(game, s3, s6, block);
        func_08BEEA84(game, word(game, self), word(game, self + 4u));
        const u32 old = word(game, self);
        if (old != 0u) (void)func_08A5BC54(game, old);
        put(game, self + 8u, block + s7);
        put(game, self, block);
        a0 = s7;
    } else {
        const u32 size = static_cast<u32>(signed_of(word(game, self + 4u) - s2) >> 2);
        if (!(size < s5)) {
            gt_libc_memmove(game, s2, s3, s4);
            func_08BEF140(game, s2 + s4, word(game, self + 4u));
            a0 = s5 << 2;
        } else {
            gt_libc_memmove(game, s2, s3, size << 2);
            const u32 a2 = word(game, self + 4u);
            const u32 used = (a2 - word(game, self)) & ~3u;
            func_08BEF08C(game, word(game, other) + used, word(game, other + 4u), a2);
            a0 = s5 << 2;
        }
    }
    put(game, self + 4u, a0 + word(game, self));
}

GT_FUNCTION(0x08BEF868u, func_08BEF868, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEF8CC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF8CCu, func_08BEF8CC, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEF940u, func_08BEF940, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEF9A4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF9A4u, func_08BEF9A4, Void, (Game &game, u32 a0)) {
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

GT_FUNCTION(0x08BEFC30u, func_08BEFC30, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEFCDCu, func_08BEFCDC, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76B10u));
        put(game, 0x08D76B10u, node);
    }
    return word(game, 0x08D76B10u);
}

GT_FUNCTION(0x08BEFCF8u, func_08BEFCF8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08988FBC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BEFD00u, func_08BEFD00, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08988FF8(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEFD08u, func_08BEFD08, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BEFCDC(game, self);
}

GT_FUNCTION(0x08BEFD24u, func_08BEFD24, Word, (Game &)) {
    return 0x08C8C0C4u;
}

GT_FUNCTION(0x08BEFD30u, func_08BEFD30, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEFD38u, func_08BEFD38, Word, (Game &)) {
    return 0x08C8C0C4u;
}

GT_FUNCTION(0x08BEFD44u, func_08BEFD44, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BEFD4Cu, func_08BEFD4C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BEFDECu, func_08BEFDEC, Word, (Game &)) {
    return 0x08C8C0C4u;
}

GT_FUNCTION(0x08BEFDF8u, func_08BEFDF8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BEFE00u, func_08BEFE00, Void, (Game &)) {
}

GT_FUNCTION(0x08BEFE08u, func_08BEFE08, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A03ED8(game, self, a1);
}

GT_FUNCTION(0x08BEFEB0u, func_08BEFEB0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEFEF8u, func_08BEFEF8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEFF08u, func_08BEFF08, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
