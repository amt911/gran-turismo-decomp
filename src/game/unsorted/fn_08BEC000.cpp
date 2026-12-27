// Functions from 08BEC000 on, in address order.
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x08BEC1A4u, func_08BEC1A4, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC208: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC208u, func_08BEC208, Void, (Game &game, Ptr<Object_08BE9A88> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08BE9A88> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC27Cu, func_08BEC27C, Void, (Game &game, Ptr<Object_089B2E94> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC2E0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC2E0u, func_08BEC2E0, Void, (Game &game, Ptr<Object_089B2E94> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089B2E94> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC354u, func_08BEC354, Void, (Game &game, Ptr<Object_089765C0> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC3B8: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC3B8u, func_08BEC3B8, Void, (Game &game, Ptr<Object_089765C0> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089765C0> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC42Cu, func_08BEC42C, Void, (Game &game, Ptr<Object_08988BB8> self)) {
    const u32 text = self->f4.f0[0u];
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC490: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC490u, func_08BEC490, Void, (Game &game, Ptr<Object_08988BB8> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08988BB8> self = a0;
        const u32 characters = self->f4.f0[0u];
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC504u, func_08BEC504, Void, (Game &game, Ptr<Object_08988D50> self)) {
    const u32 text = self->f4.f0[0u];
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC568: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC568u, func_08BEC568, Void, (Game &game, Ptr<Object_08988D50> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08988D50> self = a0;
        const u32 characters = self->f4.f0[0u];
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC5DCu, func_08BEC5DC, Void, (Game &game, Ptr<Object_08988A28> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC640: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC640u, func_08BEC640, Void, (Game &game, Ptr<Object_08988A28> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08988A28> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC6B4u, func_08BEC6B4, Void, (Game &game, Ptr<Object_089B90B4> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC718: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC718u, func_08BEC718, Void, (Game &game, Ptr<Object_089B90B4> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089B90B4> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC78Cu, func_08BEC78C, Void, (Game &game, Ptr<Object_089883F0> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEC7F0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEC7F0u, func_08BEC7F0, Void, (Game &game, Ptr<Object_089883F0> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_089883F0> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEC864u, func_08BEC864, Word, (Game &game, Ptr<Object_0897434C> self)) {
    self->f0[0u].f0 = 0x08CCDE00u;
    return func_089D6684(game, address_of(self->f0[0u].f0));
}

GT_FUNCTION(0x08BEC874u, func_08BEC874, Void, (Game &game, Ptr<Object_0897434C> self)) {
    self->f0[0u].f0 = 0x08CCDE00u;
    {
        Frame frame(game, 0x10u);
        func_089D6684(game, address_of(self->f0[0u].f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEC8A8u, func_08BEC8A8, Word, (Game &game, Ptr<Object_08BEC8A8> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76A60u);
        put(game, 0x08D76A60u, node);
    }
    return word(game, 0x08D76A60u);
}

GT_FUNCTION(0x08BEC8C4u, func_08BEC8C4, Word, (Game &game, u32 a0, Ptr<Object_08974310_1> a1, u32 a2)) {
    return func_08974310(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEC8CCu, func_08BEC8CC, Void, (Game &game, Ptr<Object_08BEC8A8> self, u32 a1, Ptr<Object_08BEC8CC_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = a1;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    func_08BEC8A8(game, self);
}

GT_FUNCTION(0x08BEC8E8u, func_08BEC8E8, Word, (Game &game, Ptr<Object_08BEC8E8> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76A64u);
        put(game, 0x08D76A64u, node);
    }
    return word(game, 0x08D76A64u);
}

GT_FUNCTION(0x08BEC904u, func_08BEC904, Word, (Game &game, Ptr<Object_08BEC8E8> self, u32 a1, Ptr<Object_08BEC904_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = a1;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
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

GT_FUNCTION(0x08BECBFCu, func_08BECBFC, DoubleWord, (Game &game, Ptr<Object_08BECBFC> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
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

GT_FUNCTION(0x08BECD5Cu, func_08BECD5C, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08BECD5C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8BD5Cu + 4u);
    const u32 static_lo = word(game, 0x08C8BD5Cu);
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

GT_FUNCTION(0x08BED1A8u, func_08BED1A8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED1B8u, func_08BED1B8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BED2FCu, func_08BED2FC, Word, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08BED2FC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8BD64u + 4u);
    const u32 static_lo = word(game, 0x08C8BD64u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08BED1F4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BED344u, func_08BED344, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BED354u, func_08BED354, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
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
GT_FUNCTION(0x08BED390u, func_08BED390, Void, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BED390_1> position, Ptr<Object_08BED390_2> value)) {
    Frame frame(game, 0x60u);
    Ptr<Object_0897434C> end = pointer_cast<Object_0897434C>(self->f4);
    if (end == self->f8) {
        // Grow: count = (end - begin) / 0x30 through the compiler's multiply; the doubled count is
        // clamped by the asm's overflow test (which leaves 0xFFFFFFF0 as the byte count).
        const s32 current = static_cast<s32>(
            (static_cast<u32>(static_cast<s32>(end - self->f0) >> 4)) * 0xAAAAAAABu);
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
        const Ptr<Object_0897434C> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        const Ptr<Object_0897434C> first = func_08BE64BC(game, self->f0, position, block);
        if (first != 0u) {
            const u32 w4 = value->f4;
            const u32 w8 = value->f8;
            const float f0 = value->fC;
            const float f1 = value->f10;
            const float f2 = value->f14;
            const float f3 = value->f18;
            const float f4 = value->f1C;
            const float f5 = value->f20;
            const float f6 = value->f24;
            const float f7 = value->f28;
            const float f8 = value->f2C;
            first->f0[0u].f4 = w4;
            first->f0[0u].f8 = w8;
            first->f0[0u].fC = f0;
            first->f0[0u].f10 = f1;
            first->f0[0u].f14 = f2;
            first->f0[0u].f18 = f3;
            first->f0[0u].f1C = f4;
            first->f0[0u].f0 = 0x08CCDE00u;
            first->f0[0u].f20.f0 = f5;
            first->f0[0u].f20.f4 = f6;
            first->f0[0u].f28.f0 = f7;
            first->f0[0u].f28.f4 = f8;
        }
        const Ptr<Object_0897434C> old_end = pointer_cast<Object_0897434C>(self->f4);
        const Ptr<Object_0897434C> second = func_08BE64BC(game, position, old_end, first + 0x30u);
        func_08BE58F0(game, pointer_cast<Object_08BE58F0>(self->f0), self->f4, frame.at(0u));
        const Ptr<Object_0897434C> old_begin = pointer_cast<Object_0897434C>(self->f0);
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        self->f8 = block + bytes;
        self->f4 = pointer_cast<Object_08BECEAC_2>(second);
        self->f0 = pointer_cast<Object_089A0774>(block);
        return;
    }
    if (end != 0u) {
        // Copy the last element into the new slot [end].
        const Ptr<Object_08BED390_last> last = end - 0x30u;
        const u32 w4 = last->f4;
        const u32 w8 = last->f8;
        const float f0 = last->fC;
        const float f1 = last->f10;
        const float f2 = last->f14;
        const float f3 = last->f18;
        const float f4 = last->f1C;
        const float f5 = last->f20;
        const float f6 = last->f24;
        const float f7 = last->f28;
        const float f8 = last->f2C;
        end->f0[0u].f4 = w4;
        end->f0[0u].f8 = w8;
        end->f0[0u].fC = f0;
        end->f0[0u].f10 = f1;
        end->f0[0u].f14 = f2;
        end->f0[0u].f18 = f3;
        end->f0[0u].f1C = f4;
        end->f0[0u].f0 = 0x08CCDE00u;
        end->f0[0u].f20.f0 = f5;
        end->f0[0u].f20.f4 = f6;
        end->f0[0u].f28.f0 = f7;
        end->f0[0u].f28.f4 = f8;
        end = pointer_cast<Object_0897434C>(self->f4);
    }
    // Number of elements to shift: ((end - 0x30) - position) / 0x30, the low word of the product (the
    // byte distance is a multiple of 0x30 and the compiler uses the multiply's low half).
    const s32 shift_count = static_cast<s32>(
        (static_cast<u32>(static_cast<s32>((end - 0x30u) - position) >> 4)) * 0xAAAAAAABu);
    self->f4 = end + 0x30u;
    // The temporary element at frame+4, built from a2 (vtable word included).
    const u32 vw4 = value->f4;
    const u32 vw8 = value->f8;
    const float vf0 = value->fC;
    const float vf1 = value->f10;
    const float vf2 = value->f14;
    const float vf3 = value->f18;
    const float vf4 = value->f1C;
    const float vf5 = value->f20;
    const float vf6 = value->f24;
    const float vf7 = value->f28;
    const float vf8 = value->f2C;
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
            const Ptr<Object_08BED390_s> s = src - 0x2Cu;
            const Ptr<Object_08BED390_d> d = dst - 0x2Cu;
            const u32 w4 = s->f4;
            const u32 w8 = s->f8;
            const float f0 = s->fC;
            const float f1 = s->f10;
            const float f2 = s->f14;
            const float f3 = s->f18;
            const float f4 = s->f1C;
            const float f5 = s->f20;
            const float f6 = s->f24;
            const float f7 = s->f28;
            const float f8 = s->f2C;
            d->f4 = w4;
            d->f8 = w8;
            d->fC = f0;
            d->f10 = f1;
            d->f14 = f2;
            d->f18 = f3;
            d->f1C = f4;
            d->f20 = f5;
            d->f24 = f6;
            d->f28 = f7;
            d->f2C = f8;
            ++moved;
        } while (moved != shift_count);
    }
    // Copy the temporary into *position (the vtable word is left alone) and destroy the temporary.
    position->f4 = word(game, frame.at(8u));
    position->f8 = word(game, frame.at(0xCu));
    position->fC = float_at(game, frame.at(0x10u));
    position->f10 = float_at(game, frame.at(0x14u));
    position->f14 = float_at(game, frame.at(0x18u));
    position->f18 = float_at(game, frame.at(0x1Cu));
    position->f1C = float_at(game, frame.at(0x20u));
    position->f20 = float_at(game, frame.at(0x24u));
    position->f24 = float_at(game, frame.at(0x28u));
    position->f28 = float_at(game, frame.at(0x2Cu));
    position->f2C = float_at(game, frame.at(0x30u));
    put(game, frame.at(4u), 0x08CCDE00u);
    func_089D6684(game, frame.at(4u));
}

GT_FUNCTION(0x08BED7F0u, func_08BED7F0, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BED854: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED854u, func_08BED854, Void, (Game &game, Ptr<Object_08BE9A88> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08BE9A88> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BED8C8u, func_08BED8C8, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BED92C: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BED92Cu, func_08BED92C, Void, (Game &game, Ptr<Object_08BE9A88> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08BE9A88> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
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

GT_FUNCTION(0x08BEDC8Cu, func_08BEDC8C, Word, (Game &game, Ptr<Object_08A68D18> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A68CD4(game);
    return value;
}

GT_FUNCTION(0x08BEDCA8u, func_08BEDCA8, Word, (Game &game, Ptr<Object_08B1FEB8> a0)) {
    a0->f0 = 0x08CCE030u;
    return 0x08CCE030u;
}

GT_FUNCTION(0x08BEDCB8u, func_08BEDCB8, Void, (Game &game, Ptr<Object_08B1FEB8> self)) {
    self->f0 = 0x08CCE030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEDCC8u, func_08BEDCC8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCD0u, func_08BEDCD0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CCDFF8u;
    return 0x08CCDFF8u;
}

GT_FUNCTION(0x08BEDCE0u, func_08BEDCE0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDFF8u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEDCF0u, func_08BEDCF0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDCF8u, func_08BEDCF8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BEDD00u, func_08BEDD00, Word, (Game &game, Ptr<Object_08BEDD00> a0)) {
    a0->f4 = 4294967295u;
    return 4294967295u;
}

GT_FUNCTION(0x08BEDD0Cu, func_08BEDD0C, Word, (Game &game, Ptr<Object_08BEDD0C> self)) {
    return self->f202;
}

GT_FUNCTION(0x08BEDD14u, func_08BEDD14, Void, (Game &game, Ptr<Object_08BEDD14> self, u32 value)) {
    self->f202 = value;
}

GT_FUNCTION(0x08BEDD1Cu, func_08BEDD1C, Word, (Game &game, Ptr<Object_08BEDD1C> self)) {
    return self->f203;
}

GT_FUNCTION(0x08BEDD24u, func_08BEDD24, Void, (Game &game, Ptr<Object_08BEDD24> self, u32 value)) {
    self->f203 = value;
}

GT_FUNCTION(0x08BEDD2Cu, func_08BEDD2C, Word, (Game &game, Ptr<Object_08BEDD2C> self)) {
    return self->f204;
}

GT_FUNCTION(0x08BEDD34u, func_08BEDD34, Void, (Game &game, Ptr<Object_08BEDD34> self, u32 value)) {
    self->f204 = value;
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
GT_FUNCTION(0x08BEDD64u, func_08BEDD64, Void, (Game &game, Ptr<Object_08BEDD64> head)) {
    Ptr<Object_08BEDD64_next> node = head->f0;
    if (node == head) return;
    Frame frame(game, 0x10u);
    Ptr<Object_08BEDD64_next> next = node->f0;
    for (;;) {
        (void)gt_core_holder_destroy(game, address_of(node->f8));
        func_08A5BC54(game, node);
        node = next;
        if (head == next) break;
        next = node->f0;
    }
}

// func_08BEDDC4(list): destroys a circular list of {next, prev, holder at +8} nodes (12 bytes) other than the head `list`:
// each node's holder is destroyed (func_08A5B9EC(node + 8)) and the node freed (func_08A5BC54(node, 12, 4)).
GT_FUNCTION(0x08BEDDC4u, func_08BEDDC4, Void, (Game &game, Ptr<Object_08BEDDC4> head)) {
    Ptr<Object_08BEDDC4_next> node = head->f0;
    if (node == head) return;
    Frame frame(game, 0x10u);
    Ptr<Object_08BEDDC4_next> next = node->f0;
    for (;;) {
        (void)gt_core_holder_destroy(game, address_of(node->f8));
        func_08A5BC54(game, node);
        node = next;
        if (head == next) break;
        next = node->f0;
    }
}

// 0x08BEDF34 (a0 = sentinel, a1 = an argument, a2 = another): walks the circular list at *(a0) (nodes followed at
// +0) until it comes back to a0, and for every node whose +8 matches, allocates and copies it, then unlinks it.
GT_FUNCTION(0x08BEDF34u, func_08BEDF34, Void, (Game &game, Ptr<Object_08BEDF34> sentinel, u32 argument_value, Ptr<Object_089613A8> extra)) {
    Frame frame(game, 0x20u);
    Ptr<Object_08BEDE24_1> node = sentinel->f0;
    while (node != sentinel) {
        const Ptr<Object_08BEDE24_1> next = node->f0;
        const Ptr<Object_089FD6E0_1> element = node->f8.f0[0u];
        if (element == 0u) gt_core_null_object_check(game);
        const u32 matched = gt_game_isInstanceOf(game, element, argument_value);
        if (matched != 0u) {
            const u32 block = func_08A5BC20(game, 0xCu, 4u);
            const u32 target = block + 8u;
            if (target != 0u) func_089FDAC8(game, target, address_of(node->f8));
            func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_08BEDF34_block>(block)), extra);
            func_08BEDE24(game, sentinel, node);
        }
        node = next;
    }
}

GT_FUNCTION(0x08BEE014u, func_08BEE014, DoubleWord, (Game &game, Ptr<Object_08BEE014> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEE05Cu, func_08BEE05C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CCE030u;
    return 0x08CCE030u;
}

GT_FUNCTION(0x08BEE06Cu, func_08BEE06C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCE030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEE07Cu, func_08BEE07C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CCDFF8u;
    return 0x08CCDFF8u;
}

GT_FUNCTION(0x08BEE08Cu, func_08BEE08C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDFF8u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BEE500u, func_08BEE500, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08BEE500_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8BDE8u + 4u);
    const u32 static_lo = word(game, 0x08C8BDE8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BEE3F8(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BEE548u, func_08BEE548, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEE558u, func_08BEE558, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BEE594u, func_08BEE594, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BEE5A4u, func_08BEE5A4, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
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
GT_FUNCTION(0x08BEE82Cu, func_08BEE82C, Void, (Game &game, Ptr<Object_089FD5AC> list, u32 key)) {
    Frame frame(game, 0x20u);
    Ptr<Object_08BEDE24_1> node = list->f0;
    if (node == list) {
        return;
    }
    for (;;) {
        const Ptr<Object_08BEDE24_1> next = node->f0;
        if (func_089FD6E0(game, key, node->f8.f0[0u]) != 0u) {
            func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            gt_core_holder_destroy(game, address_of(node->f8));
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

GT_FUNCTION(0x08BEEA3Cu, func_08BEEA3C, Word, (Game &game, Ptr<Object_08BEEA3C> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76AC0u);
        put(game, 0x08D76AC0u, node);
    }
    return word(game, 0x08D76AC0u);
}

GT_FUNCTION(0x08BEEA58u, func_08BEEA58, Word, (Game &game, u32 a0, Ptr<Object_0897E4F0_1> a1, u32 a2)) {
    return func_0897E4F0(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BEEA60u, func_08BEEA60, Word, (Game &game, Ptr<Object_08BEEA3C> self, u32 a1, Ptr<Object_08BEEA60_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = a1;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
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
GT_FUNCTION(0x08BEEAA8u, func_08BEEAA8, Word, (Game &game, Ptr<Object_08BEEA94> self, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08A76AA0(game, temporary);
    call_pointer(game, self->f14, {temporary, first, 1u, second});
    return gt_core_holder_destroy(game, temporary);
}

GT_FUNCTION(0x08BEEBB4u, func_08BEEBB4, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, 0x08C8BF28u + 4u);
    const u32 first = word(game, 0x08C8BF28u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    func_08BEEB08(game, a0, a1, frame.at(0u), a2, a3);
}

GT_FUNCTION(0x08BEEBF0u, func_08BEEBF0, Word, (Game &game, Ptr<Object_08BEEA94> self)) {
    self->f0 = 0x08CCE118u;
    return func_08A982D4(game, address_of(self->f0));
}

GT_FUNCTION(0x08BEEC00u, func_08BEEC00, Void, (Game &game, Ptr<Object_08BEEA94> self)) {
    self->f0 = 0x08CCE118u;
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
GT_FUNCTION(0x08BEED1Cu, func_08BEED1C, Void, (Game &game, Ptr<Object_08BEED1C> self, Ptr<u8> text, u32 count)) {
    if (count == 0u) return;
    Frame frame(game, 0x20u);
    Ptr<u8> data = self->f0;
    const u32 length = word(game, data - 0xCu);
    u32 capacity;
    if (0x3FFFFFFCu - length < count) capacity = static_cast<u32>(func_08B5ADDC(game, 0x08CA3454u));
    else capacity = word(game, data - 8u);
    const u32 total = count + length;
    if (capacity < total || signed_of(word(game, data - 4u)) > 0) {
        if (text < data || data + length < text) {
            func_08B864EC(game, pointer_cast<Object_08808608>(self), total);
            data = self->f0;
        } else {
            const u32 offset = text - data;
            func_08B864EC(game, pointer_cast<Object_08808608>(self), total);
            data = self->f0;
            text = address_of(data[offset]);
        }
    }
    const Ptr<Object_0880D054_2> end = data + word(game, data - 0xCu);
    if (count == 1u) end->f0[0u] = *text;
    else gt_libc_memcpy(game, end, text, count);
    const Ptr<u8> current = self->f0;
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, total);
    current[total] = u8_at(game, 0x08CB7430u);
}

// func_08BEEE28(list): destroys a circular list of 12-byte nodes whose [8] is the characters of a string representation: for every node the representation (characters - 0xC) that is not the shared empty
// one (D_08D74FD0) gets func_08B60804(characters - 4, -1) (the reference count decrement); a result of 0 or less runs func_08B8542C(representation, &local); the node is freed by func_08A5BC54(node, 0xC, 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty list, a representation other than the shared empty one (the func_08B60804 decrement and, for an answer of 0 or less, func_08B8542C) and a list of more than one node; every compared node held the shared empty representation.
GT_FUNCTION(0x08BEEE28u, func_08BEEE28, Void, (Game &game, Ptr<Object_089613A8> head)) {
    Frame frame(game, 0x30u);
    Ptr<Object_08BEEE28_next> node = pointer_cast<Object_08BEEE28_next>(head->f0);
    if (node == head) return;
    for (;;) {
        const u32 characters = node->f8;
        const Ptr<Object_08BEEE28_next> next = node->f0;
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
GT_FUNCTION(0x08BEEF60u, func_08BEEF60, Void, (Game &game, Ptr<Object_08BEEF60> p, Ptr<Object_08808608> q)) {
    const Ptr<Object_08BEEF60_first_rep> first_rep = p->f0 - 12u;
    if (static_cast<s32>(first_rep->f8) < 0) first_rep->f8 = 0u;
    Ptr<Object_0880D054_2> second = q->f0[0u];
    const Ptr<Object_08BEEF60_second_rep> second_rep = second - 12u;
    if (static_cast<s32>(second_rep->f8) < 0) {
        second_rep->f8 = 0u;
        second = q->f0[0u];
    }
    const Ptr<Object_0880D054_2> first = p->f0;
    p->f0 = second;
    q->f0[0u] = first;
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

GT_FUNCTION(0x08BEF030u, func_08BEF030, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76AE8u);
        put(game, 0x08D76AE8u, node);
    }
    return word(game, 0x08D76AE8u);
}

// 0x08BEF08C (a0 = source, a1 = end, a2 = destination): copies floats from source to destination while the source advances
// (the source pointer is bumped in the delay slot of the null-destination test, so a null destination only skips the store
// once, and the destination still advances). v0 = the advanced destination.
GT_FUNCTION(0x08BEF08Cu, func_08BEF08C, Void, (Game &game, Ptr<float> source, u32 end, Ptr<float> dest)) {
    if (source == end) return;
    Ptr<float> next = source;
    for (;;) {
        ++next;  // `addiu v1, v1, 4` sits in the delay slot of `beqz dest` and runs either way
        if (dest != 0u) *dest = *source;
        source = next;
        ++dest;
        if (next == end) break;
    }
}

// func_08BEF0EC(dest, count, source): count times: if (dest) *dest = *source (a word, re-read each time: dest may cover source); dest += 4.
// v0 = count.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count == 0 (v0 = 0 from the delay slot), and a null dest (the copy is skipped, the count and dest still advance in the delay slots).
GT_FUNCTION(0x08BEF0ECu, func_08BEF0EC, Void, (Game &game, Ptr<u32> dest, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) *dest = *source;
        ++dest;
    } while (count != done);
}

GT_FUNCTION(0x08BEF140u, func_08BEF140, Void, (Game &, Ptr<Object_08BEF140> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08BEF1A8u, func_08BEF1A8, Void, (Game &game, Ptr<Object_08BEF1A8> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->f4 - last;
    Frame frame(game, 0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08BEF140(game, tail + first, vec->f4);
    vec->f4 -= bytes;
}

// func_08BEF574(this = a0, other = a1): assignment of a vector of 4-byte elements (begin / end / capacity-end words at +0 / +4 / +8); v0 = this. n = other's element count s5. this == other: nothing. Capacity < n: a new block func_08A5BC20(n * 4, 4), func_08BEF08C(other.begin, other.end, block, sp) copies, func_08BEEA84(begin, end, sp+3) destroys the old range,
// the old block is released with func_08A5BC54(begin, capacity bytes, 4) when it exists, begin = block, capacity-end = block + n * 4, end = begin + n * 4. Size >= n: func_08B79BAC(begin, other.begin, n * 4) (a memmove), func_08BEF140(begin + n * 4, end, sp+2) destroys the tail, end = begin + n * 4.
// Size < n: func_08B79BAC(begin, other.begin, size * 4), then func_08BEF08C(other.begin + ((end - begin) & ~3), other.end, end, sp+1) copies the rest; end = begin + n * 4.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (other == self) {`; `if (old != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old, bytes, 4u});`; `if (!(size < s5)) {`.
GT_FUNCTION(0x08BEF574u, func_08BEF574, Void, (Game &game, Ptr<Object_089ACCA0_1> self, Ptr<Object_08A0A12C_1> other)) {
    Frame frame(game, 0x40u);
    if (other == self) {
        return;
    }
    const Ptr<Object_08984824_answer> s2 = self->f0;
    const Ptr<u8> s3 = other->f0;
    const u32 s6 = other->f4;
    const u32 capacity = static_cast<u32>(signed_of(bits(self->f8) - s2) >> 2);
    const u32 s4 = s6 - s3;
    const u32 s5 = static_cast<u32>(signed_of(s4) >> 2);
    const u32 s7 = s5 << 2;
    u32 a0;
    if (capacity < s5) {
        const Ptr<Object_08984824_answer> block = func_08A5BC20(game, s7, 4u);
        func_08BEF08C(game, pointer_cast<float>(s3), s6, address_of(block->f0[0u]));
        func_08BEEA84(game, self->f0, self->f4);
        const Ptr<Object_08984824_answer> old = self->f0;
        if (old != 0u) (void)func_08A5BC54(game, old);
        bits(self->f8) = block + s7;
        self->f0 = block;
        a0 = s7;
    } else {
        const u32 size = static_cast<u32>(signed_of(self->f4 - s2) >> 2);
        if (!(size < s5)) {
            gt_libc_memmove(game, pointer_cast<u8>(s2), s3, s4);
            func_08BEF140(game, s2 + s4, self->f4);
            a0 = s5 << 2;
        } else {
            gt_libc_memmove(game, pointer_cast<u8>(s2), s3, size << 2);
            const Ptr<Object_08984824_answer> a2 = self->f4;
            const u32 used = (a2 - self->f0) & ~3u;
            func_08BEF08C(game, other->f0 + used, other->f4, address_of(a2->f0[0u]));
            a0 = s5 << 2;
        }
    }
    self->f4 = a0 + self->f0;
}

GT_FUNCTION(0x08BEF868u, func_08BEF868, Void, (Game &game, Ptr<Object_08A0B264> self)) {
    const u32 text = self->f4.f0[0u];
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEF8CC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF8CCu, func_08BEF8CC, Void, (Game &game, Ptr<Object_08A0B264> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08A0B264> self = a0;
        const u32 characters = self->f4.f0[0u];
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BEF940u, func_08BEF940, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD990u;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BEF9A4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BEF9A4u, func_08BEF9A4, Void, (Game &game, Ptr<Object_08BE9A88> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08BE9A88> self = a0;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CCD990u;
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

GT_FUNCTION(0x08BEFCDCu, func_08BEFCDC, Word, (Game &game, Ptr<Object_08BEFCDC> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76B10u);
        put(game, 0x08D76B10u, node);
    }
    return word(game, 0x08D76B10u);
}

GT_FUNCTION(0x08BEFCF8u, func_08BEFCF8, Word, (Game &game, u32 a0, Ptr<Object_08988FBC_1> a1, u32 a2)) {
    return func_08988FBC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BEFD00u, func_08BEFD00, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08988FF8(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BEFD08u, func_08BEFD08, Word, (Game &game, Ptr<Object_08BEFCDC> self, u32 a1, Ptr<Object_08BEFD08_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = a1;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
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

GT_FUNCTION(0x08BEFD4Cu, func_08BEFD4C, Word, (Game &, Ptr<u32> first)) {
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

GT_FUNCTION(0x08BEFE08u, func_08BEFE08, Void, (Game &game, Ptr<float> self, Ptr<Object_08A03ED8_1> a1)) {
    Frame frame(game, 0x10u);
    func_08A03ED8(game, self, a1);
}

GT_FUNCTION(0x08BEFEB0u, func_08BEFEB0, DoubleWord, (Game &game, Ptr<Object_08BEFEB0> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BEFEF8u, func_08BEFEF8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCE210u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEFF08u, func_08BEFF08, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCE210u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
