// Functions from 08C0C000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C0C010u, func_08C0C010, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76F10 == 0 && static_cast<u32>(func_08B6441C(game, &g_08D76F10)) != 0u) {
            g_08D76F2C = &g_08D76F20;
            g_08D76F30 = 0u;
            g_08D76F20 = 0u;
            g_08D76F24 = 0u;
            g_08D76F28 = &g_08D76F20;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D76F10));
            (void)func_08B77B1C(game, 0x089F6EE0u);
        }
    }
    return &g_08D76F1C;
}

GT_FUNCTION(0x08C0C090u, func_08C0C090, Word, (Game &game, u32 self)) {
    return func_089F6EF0(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C098u, func_08C0C098, Word, (Game &game, Ptr<Object_08BEB08C> self)) {
    self->f0 = methods_08CBE980;
    return func_08A982D4(game, address_of(self->f0));
}

GT_FUNCTION(0x08C0C0A8u, func_08C0C0A8, Void, (Game &game, Ptr<Object_08BEB08C> self)) {
    self->f0 = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_XXXXXXXX (call with pair): see call_with_pair.
GT_FUNCTION(0x08C0C1ECu, func_08C0C1EC, Word, (Game &game, Ptr<Object_08808D54> destination, u32 first, u32 second, Ptr<Object_08C0C1EC_3> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0C0E4_2, local_0, 0u);
    GT_LOCAL(Object_08C0C0E4_4, local_8, 8u);
    const u32 pair_second = pair->f4;
    const u32 pair_first = pair->f0;
    const u32 method_second = g_08C8DA00;
    const u32 method_first = method_08C8D9FC[0u];
    local_8.f4 = pair_second;
    local_8.f0 = pair_first;
    local_0.f0 = method_first;
    local_0.f4 = method_second;
    return func_08C0C0E4(game, destination, first, &local_0, second, &local_8);
}

GT_FUNCTION(0x08C0C238u, func_08C0C238, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0C248u, func_08C0C248, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08C0C284(this): vtable 0x08CCFC90, func_089F9B74(this + 48), func_089F9B74(this + 32), then func_089D6684(this) (tail call).
GT_FUNCTION(0x08C0C284u, func_08C0C284, Word, (Game &game, Ptr<Object_089F7908> self)) {
    self->f0 = methods_08CCFC90;
    {
        GT_FRAME(0x10u);
        (void)func_089F9B74(game, self + 48u);
        (void)func_089F9B74(game, self + 32u);
    }
    return func_089D6684(game, address_of(self->f0));
}

GT_FUNCTION(0x08C0C30Cu, func_08C0C30C, Word, (Game &game, Ptr<Object_08C0C30C> node)) {
    if (node != 0u) {
        node->fC = g_08D76F48;
        g_08D76F48 = node;
    }
    return g_08D76F48;
}

// func_089F78CC for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0C328u, func_08C0C328, Word, (Game &game, u32 subobject, Ptr<Object_089F78CC_1> pointer, u32 argument_value)) {
    return func_089F78CC(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0C330u, func_08C0C330, Void, (Game &game, Ptr<Object_08C0C30C> self, u32 value, Ptr<Object_08C0C330_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    func_08C0C30C(game, self);
}

GT_FUNCTION(0x08C0C34Cu, func_08C0C34C, Word, (Game &game, Ptr<Object_08C0C34C> node)) {
    if (node != 0u) {
        node->fC = g_08D76F4C;
        g_08D76F4C = node;
    }
    return g_08D76F4C;
}

GT_FUNCTION(0x08C0C368u, func_08C0C368, Word, (Game &game, Ptr<Object_08C0C34C> self, u32 value, Ptr<Object_08C0C368_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0C34C(game, self);
}

// ---- 0x08C0C384: 0x089FA280(&local, src); 0x089FA8B4(this, &local); 0x089F9B74(&local); v0 = this. ----
GT_FUNCTION(0x08C0C384u, func_08C0C384, Void, (Game &game, u32 self, Ptr<Object_089F9B34> src)) {
    GT_FRAME(0x20u);
    func_089FA280(game, frame.at(0u), src);
    func_089FA8B4(game, self, frame.at(0u));
    func_089F9B74(game, frame.at(0u));
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C0C3C4u, func_08C0C3C4, Void, (Game &game, Ptr<Object_089F9D80> self, Ptr<Object_089FA424_1> holder)) {
    {
        GT_FRAME(0x10u);
        func_089FA424(game, self, holder);
    }
}

GT_FUNCTION(0x08C0C3ECu, func_08C0C3EC, Word, (Game &)) {
    return data_08C8DA5C;
}

GT_FUNCTION(0x08C0C3F8u, func_08C0C3F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C400u, func_08C0C400, Word, (Game &)) {
    return data_08C8DA5C;
}

GT_FUNCTION(0x08C0C40Cu, func_08C0C40C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0C5F8u, func_08C0C5F8, DoubleWord, (Game &game, Ptr<Object_08C0C5F8> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0C640u, func_08C0C640, Void, (Game &game, u32 self)) {
    func_089F85E0(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C648u, func_08C0C648, Word, (Game &game, u32 self)) {
    return func_089F8674(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C758u, func_08C0C758, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0C758_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DAB4;
    const u32 static_lo = method_08C8DAB0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0C650(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0C7A0u, func_08C0C7A0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76F38 == 0 && static_cast<u32>(func_08B6441C(game, &g_08D76F38)) != 0u) {
            g_08D76F60 = &g_08D76F54;
            g_08D76F64 = 0u;
            g_08D76F54 = 0u;
            g_08D76F58 = 0u;
            g_08D76F5C = &g_08D76F54;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D76F38));
            (void)func_08B77B1C(game, 0x089F89C4u);
        }
    }
    return &g_08D76F50;
}

GT_FUNCTION(0x08C0C820u, func_08C0C820, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76F40 == 0 && static_cast<u32>(func_08B6441C(game, &g_08D76F40)) != 0u) {
            g_08D76F78 = &g_08D76F6C;
            g_08D76F7C = 0u;
            g_08D76F6C = 0u;
            g_08D76F70 = 0u;
            g_08D76F74 = &g_08D76F6C;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D76F40));
            (void)func_08B77B1C(game, 0x089F89D4u);
        }
    }
    return &g_08D76F68;
}

GT_FUNCTION(0x08C0C8A0u, func_08C0C8A0, Word, (Game &game, u32 self)) {
    return func_089F8A88(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0C8A8u, func_08C0C8A8, Word, (Game &game, Ptr<Object_08C0C3EC> self)) {
    self->f0 = methods_08CD4580;
    return func_08A8036C(game, address_of(self->f0));
}

GT_FUNCTION(0x08C0C8B8u, func_08C0C8B8, Void, (Game &game, Ptr<Object_08C0C3EC> self)) {
    self->f0 = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0C9FCu, func_08C0C9FC, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, Ptr<Object_08C0C9FC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0C8F4_2, local_0, 0u);
    GT_LOCAL(Object_08C0C8F4_3, local_8, 8u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DABC;
    const u32 static_lo = method_08C8DAB8[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    return func_08C0C8F4(game, owner, text, &local_0, &local_8);
}

GT_FUNCTION(0x08C0CA44u, func_08C0CA44, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0CA54u, func_08C0CA54, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0CB80u, func_08C0CB80, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->f0 = methods_08CCD990;
    if (rep == &g_08D74FD0) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CBE4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CBE4u, func_08C0CBE4, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = methods_08CCD990;
        if (header != &g_08D74FD0) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0CC58u, func_08C0CC58, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->f0 = methods_08CCD990;
    if (rep == &g_08D74FD0) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CCBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CCBCu, func_08C0CCBC, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = methods_08CCD990;
        if (header != &g_08D74FD0) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0CD30u, func_08C0CD30, Void, (Game &game, Ptr<Object_089FB5B4> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->f0 = methods_08CCD990;
    if (rep == &g_08D74FD0) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0CD94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0CD94u, func_08C0CD94, Void, (Game &game, Ptr<Object_089FB5B4> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_089FB5B4> self = value;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = methods_08CCD990;
        if (header != &g_08D74FD0) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

// func_08C0CECC(self, other): the assignment of a vector {begin, end, capacity} of 0x40-byte elements, built like vector_assign (func_08BECF40) but with the element count = byte length >> 6 and copy_element_0x40 as the element copy: other == self does nothing. room < count: block = func_08A5BC20(count << 6, 4), func_08C0CE08(other.begin, other.end, block, sp) copies into it, func_08BE5B74(self.begin, self.end, sp + 3) destroys the old ones,
// a non-null old block is freed with func_08A5BC54(begin, ((capacity - begin) >> 6) << 6, 4) and self = {block, block + bytes, block + bytes}. Otherwise size = (end - begin) >> 6: size >= count copies `count` elements and destroys the rest with func_08BE5988(begin + count * 0x40, end, sp + 2); size < count copies `size` and func_08C0CE08(other.begin + (self length & ~63), other.end, self.end, sp + 1) constructs the remaining ones.
// self.end = self.begin + count * 0x40 in the last two cases. v0 = self.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other != self) {`; `if (old_block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_block, units << 6, 4u});`; `if (!(size < count)) {`; `if (signed_of(count) > 0) {`; `for (u32 i = 0u; i != count; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(r`; `(void)call_set(rt, ctx, 0x08BE5988u, {dest, signed_of(count) > 0 ? word(rt, self + 4u) : end, frame.`; `if (signed_of(size) > 0) {`; `for (u32 i = 0u; i != size; ++i, dest += 0x40u, other_begin += 0x40u) copy_element_0x40(rt`
GT_FUNCTION(0x08C0CECCu, func_08C0CECC, Word, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BE5A78> other)) {
    GT_FRAME(0x30u);
    if (other != self) {
        Ptr<Object_089F7908> other_end = pointer_cast<Object_089F7908>(other->f4);
        Ptr<Object_08C0CECC_other_begin> other_begin = pointer_cast<Object_08C0CECC_other_begin>(other->f0);
        const Ptr<Object_08C0CE08_2> begin = pointer_cast<Object_08C0CE08_2>(self->f0);
        u32 count = static_cast<u32>(signed_of(other_end - other_begin) >> 6);
        const u32 room = static_cast<u32>(signed_of(self->f8 - begin) >> 6);
        u32 used;
        if (room < count) {
            const u32 bytes = count << 6;
            const Ptr<Object_08C0CE08_2> block = func_08A5BC20(game, bytes, 4u);
            func_08C0CE08(game, address_of(other_begin->f0[0u]), other_end, block);
            func_08BE5B74(game, pointer_cast<Object_08BE5B74>(self->f0), self->f4, frame.at(3u));
            const Ptr<Object_08C0CE08_2> old_block = pointer_cast<Object_08C0CE08_2>(self->f0);
            if (old_block != 0u) (void)func_08A5BC54(game, old_block);
            self->f8 = block + bytes;
            self->f0 = pointer_cast<Object_089A0774>(block);  // the delay slot of the j
            used = bytes;
        } else {
            const Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(self->f4);
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 6);
            if (!(size < count)) {
                u32 dest = begin;
                if (signed_of(count) > 0) {
                    for (u32 i = 0u; i != count; ++i, dest += 0x40u, ++other_begin) {
                                                                                                         const u32 w8 = other_begin->f0[0u].f8;
                                                                                                         const u32 wc = other_begin->f0[0u].fC;
                                                                                                         const u32 w10 = other_begin->f0[0u].f10;
                                                                                                         const u32 w14 = other_begin->f0[0u].f14;
                                                                                                         const u32 w18 = other_begin->f0[0u].f18;
                                                                                                         const u32 w1c = other_begin->f0[0u].f1C;
                                                                                                         const u32 w4 = other_begin->f0[0u].f4;
                                                                                                         put(game, dest + 8u, w8);
                                                                                                         put(game, dest + 0xCu, wc);
                                                                                                         put(game, dest + 0x10u, w10);
                                                                                                         put(game, dest + 0x14u, w14);
                                                                                                         put(game, dest + 0x18u, w18);
                                                                                                         put(game, dest + 0x1Cu, w1c);
                                                                                                         put(game, dest + 4u, w4);  // the delay slot of the first jal
                                                                                                         func_089FB570(game, dest + 0x20u, address_of(other_begin->f0[0u].f20));
                                                                                                         func_089FB570(game, dest + 0x30u, address_of(other_begin->f0[0u].f30));
                                                                                                     }
                }
                func_08BE5988(game, dest, signed_of(count) > 0 ? u32(self->f4) : end.address, frame.at(2u));
            } else {
                u32 dest = begin;
                if (signed_of(size) > 0) {
                    for (u32 i = 0u; i != size; ++i, dest += 0x40u, ++other_begin) {
                                                                                                        const u32 w8 = other_begin->f0[0u].f8;
                                                                                                        const u32 wc = other_begin->f0[0u].fC;
                                                                                                        const u32 w10 = other_begin->f0[0u].f10;
                                                                                                        const u32 w14 = other_begin->f0[0u].f14;
                                                                                                        const u32 w18 = other_begin->f0[0u].f18;
                                                                                                        const u32 w1c = other_begin->f0[0u].f1C;
                                                                                                        const u32 w4 = other_begin->f0[0u].f4;
                                                                                                        put(game, dest + 8u, w8);
                                                                                                        put(game, dest + 0xCu, wc);
                                                                                                        put(game, dest + 0x10u, w10);
                                                                                                        put(game, dest + 0x14u, w14);
                                                                                                        put(game, dest + 0x18u, w18);
                                                                                                        put(game, dest + 0x1Cu, w1c);
                                                                                                        put(game, dest + 4u, w4);  // the delay slot of the first jal
                                                                                                        func_089FB570(game, dest + 0x20u, address_of(other_begin->f0[0u].f20));
                                                                                                        func_089FB570(game, dest + 0x30u, address_of(other_begin->f0[0u].f30));
                                                                                                    }
                    other_begin = pointer_cast<Object_08C0CECC_other_begin>(other->f0);
                    other_end = pointer_cast<Object_089F7908>(other->f4);
                }
                const Ptr<Object_089F7908> this_end = pointer_cast<Object_089F7908>(self->f4);
                const u32 done_bytes = (this_end - self->f0) & ~63u;
                func_08C0CE08(game, other_begin + done_bytes, other_end, pointer_cast<Object_08C0CE08_2>(this_end));
            }
            used = count << 6;
        }
        self->f4 = self->f0 + used;
    }
    return self;
}

// func_08C0D7F8(first, last, dest) -> dest after the copy: for each 32-byte element, func_0896418C(dest, element) and dest[+16] = element[+16] (a null dest skipped).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (skipped; the source and the destination still advance).
GT_FUNCTION(0x08C0D7F8u, func_08C0D7F8, Word, (Game &game, Ptr<Object_08C0D7F8> source, u32 last, Ptr<Object_08BE6028> destination)) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    if (source != last) {
        do {
            const Ptr<Object_08C0D7F8> current = source;
            ++source;
            if (destination != 0u) {
                (void)func_0896418C(game, destination, current);
                answer = current->f10;
                destination->f0[0u].f10 = answer;
            }
            ++destination;
        } while (source != last);
    }
    return destination;
}

GT_FUNCTION(0x08C0D870u, func_08C0D870, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08C0DC90u, func_08C0DC90, Void, (Game &game, Ptr<Object_08C0DC90> value, u32 a1)) {
    GT_FRAME(0x20u);
    {
        Ptr<Object_08C0DC90> cursor = value;
        const u32 last = a1;
        while (cursor != last) {
            func_08BE5888(game, cursor->f0, cursor->f4);
            const u32 member = cursor->f0;
            ++cursor;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

GT_FUNCTION(0x08C0DCF0u, func_08C0DCF0, Void, (Game &game, Ptr<Object_08C0DCF0> value, Ptr<Object_08C0DCF0> a1)) {
    GT_FRAME(0x20u);
    {
        Ptr<Object_08C0DCF0> cursor = value;
        const Ptr<Object_08C0DCF0> last = a1;
        while (cursor != last) {
            func_08BE5888(game, cursor->f0, cursor->f4);
            const u32 member = cursor->f0;
            ++cursor;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

// Inserts `count` copies of the element range `elements` at `position` of a container of 12-byte elements
// {block at +0, end of the used part at +4, end of the block at +8}. A full block is replaced by a larger one;
// otherwise the range is copied to a temporary on the frame and the tail is shifted up to make room.
GT_FUNCTION(0x08C0E874u, func_08C0E874, Void, (Game &game, Ptr<Object_08C0E874> container, Ptr<Object_08C0DCF0> position, u32 count, Ptr<Object_08C0E1AC_2> elements)) {
    constexpr u32 element_estimate = 0xAAAAAAABu;  // the compiler's multiply for a division by 12
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);  // the original reads the count back from here after its calls
    if (count == 0u) return;
    const u32 room = static_cast<u32>(static_cast<s32>(container->f8 - container->f4) >> 2) * element_estimate;
    if (room < count) {
        const u32 used = static_cast<u32>(static_cast<s32>(container->f4 - container->f0) >> 2) * element_estimate;
        put(game, frame.at(0xCu), used);
        if (0x15555555u - used < count) func_08B5ADDC(game, text_08CA8644);
        const u32 grow = word(game, frame.at(used < count ? 0x20u : 0xCu));
        const u32 total = used + grow;
        const u32 bytes = total < used ? 0xFFFFFFFCu : total * 12u;
        const Ptr<Object_08C0DCF0> block = func_08A5BC20(game, bytes, 4u);
        const Ptr<Object_08C0DCF0> inserted = func_08C0E0F8(game, container->f0, position, block);
        func_08C0E1AC(game, inserted, word(game, frame.at(0x20u)), elements);
        const Ptr<Object_08C0DCF0> new_end = func_08C0E0F8(game, position, container->f4, word(game, frame.at(0x20u)) * 12u + inserted);
        func_08C0DC90(game, pointer_cast<Object_08C0DC90>(container->f0), container->f4);
        const Ptr<Object_08C0DCF0> old_block = container->f0;
        if (old_block != 0u) {
            container->f8;  // the size of the old block, which the release does not read
            func_08A5BC54(game, old_block);
        }
        container->f8 = block + bytes;
        container->f4 = new_end;
        container->f0 = block;
        return;
    }
    const u32 range_begin = elements->f0;
    const u32 range_size = (elements->f4 - range_begin) & ~0x1Fu;
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    const Ptr<Object_08BE6028> copy = static_cast<u32>(gt_libc_memalign(game, 0x10u, range_size));
    put(game, frame.at(0x18u), copy + range_size);
    put(game, frame.at(0x10u), copy);
    put(game, frame.at(0x14u), copy);
    const u32 copy_end = func_08C0D7F8(game, elements->f0, elements->f4, copy);
    put(game, frame.at(0x14u), copy_end);
    const Ptr<Object_08C0DCF0> end = container->f4;
    const u32 shifted = static_cast<u32>(static_cast<s32>(end - position) >> 2);
    const u32 after = shifted * element_estimate;
    const u32 wanted = word(game, frame.at(0x20u));
    if (wanted < after) {
        func_08C0E054(game, end - wanted * 12u, end, end);
        u32 added = word(game, frame.at(0x20u));
        const u32 moved = end - added * 12u;
        const u32 steps = static_cast<u32>(static_cast<s32>(moved - position) >> 2) * element_estimate;
        container->f4 = container->f4 + added * 12u;
        if (static_cast<s32>(steps) > 0) {
            u32 source = end - 0xCu;
            u32 target = moved - 0xCu;
            for (u32 done = 0u;;) {
                if (source != target) func_08C0E654(game, source, target);
                if (++done == steps) break;
                source -= 0xCu;
                target -= 0xCu;
            }
            added = word(game, frame.at(0x20u));
        }
        func_08C0E814(game, position, position + added * 12u, frame.at(0x10u));
    } else {
        const u32 range = frame.at(0x10u);
        func_08C0E30C(game, end, wanted - after, range);
        const Ptr<Object_08C0DCF0> filled = container->f4 + (word(game, frame.at(0x20u)) - after) * 12u;
        container->f4 = filled;
        func_08C0E258(game, position, end, filled);
        container->f4 = container->f4 + (shifted << 2);
        func_08C0E814(game, position, end, range);
    }
    const u32 copy_block = word(game, frame.at(0x10u));
    func_08BE5888(game, copy_block, word(game, frame.at(0x14u)));
    if (word(game, frame.at(0x10u)) != 0u) gt_libc_free(game, word(game, frame.at(0x10u)));
}

// 0x08C0EBC0 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 12-byte elements, each through 0x08C0E654 when destination and source differ, appends through
// 0x08C0DCF0 and shrinks the container's size by the copied byte count with the low two bits cleared.
// v0 = a1, v1 = the new size.
GT_FUNCTION(0x08C0EBC0u, func_08C0EBC0, Void, (Game &game, Ptr<Object_08C0E874> self, Ptr<Object_08C0DCF0> destination, u32 source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->f4 - source)) >> 2) * 0xAAAAAAABu);
    Ptr<Object_08C0DCF0> out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            if (out != from) func_08C0E654(game, out, from);
            from += 0xCu;
            ++out;
        }
    }
    func_08C0DCF0(game, out, self->f4);
    const Ptr<Object_08C0DCF0> size = self->f4;
    const Ptr<Object_08C0DCF0> new_size = size - ((source - destination) & ~3u);
    self->f4 = new_size;
}

GT_FUNCTION(0x08C0EC9Cu, func_08C0EC9C, Word, (Game &game, u32 self)) {
    return func_089FC76C(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECA4u, func_08C0ECA4, Void, (Game &game, u32 self)) {
    func_089FC788(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECACu, func_08C0ECAC, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_08D76F88;
        g_08D76F88 = node;
    }
    return g_08D76F88;
}

// func_089FC908 for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0ECC8u, func_08C0ECC8, Word, (Game &game, u32 subobject, Ptr<Object_089FC908_1> pointer, u32 argument_value)) {
    return func_089FC908(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0ECD0u, func_08C0ECD0, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0ECAC(game, self);
}

GT_FUNCTION(0x08C0ECECu, func_08C0ECEC, Word, (Game &game, u32 self)) {
    return func_089FCFB8(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECF4u, func_08C0ECF4, Void, (Game &game, u32 self)) {
    func_089FD040(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0ECFCu, func_08C0ECFC, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76F80 == 0 && static_cast<u32>(func_08B6441C(game, &g_08D76F80)) != 0u) {
            g_08D76F9C = &g_08D76F90;
            g_08D76FA0 = 0u;
            g_08D76F90 = 0u;
            g_08D76F94 = 0u;
            g_08D76F98 = &g_08D76F90;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D76F80));
            (void)func_08B77B1C(game, 0x089FD3E4u);
        }
    }
    return &g_08D76F8C;
}

GT_FUNCTION(0x08C0ED7Cu, func_08C0ED7C, Word, (Game &game, u32 self)) {
    return func_089FD3F4(game, self + 0xFFFFFFC8u);
}

// func_08C0ED84(list, pos, x): a 12-byte node (func_08A5BC20(12, 4)) whose holder at +8 is set by func_089FDAC8(node + 8, x) (skipped when
// node + 8 is 0), linked before `pos` (func_08B5C078(node, pos)); v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): node + 8 == 0 (the holder set is skipped).
GT_FUNCTION(0x08C0ED84u, func_08C0ED84, Void, (Game &game, Ptr<Object_089FD5AC>, Ptr<Object_089613A8> pos, Ptr<u32> x)) {
    GT_FRAME(0x10u);
    const u32 node = func_08A5BC20(game, 12u, 4u);
    if (node + 8u != 0u) (void)func_089FDAC8(game, node + 8u, x);
    (void)func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_08C0ED84_node>(node)), pos);
}

GT_FUNCTION(0x08C0EE44u, func_08C0EE44, Word, (Game &)) {
    return data_08C8DB34;
}

GT_FUNCTION(0x08C0EE50u, func_08C0EE50, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C0EE58u, func_08C0EE58, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_08D76FB0;
        g_08D76FB0 = node;
    }
    return g_08D76FB0;
}

// func_089FE4F8 for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0EE74u, func_08C0EE74, Word, (Game &game, u32 subobject, Ptr<Object_089FE4F8_1> pointer, u32 argument_value)) {
    return func_089FE4F8(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0EE7Cu, func_08C0EE7C, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0EE58(game, self);
}

GT_FUNCTION(0x08C0EE98u, func_08C0EE98, Word, (Game &game, u32 self)) {
    return func_089FE9AC(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EEA0u, func_08C0EEA0, Void, (Game &game, u32 self)) {
    func_089FE9C8(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF28u, func_08C0EF28, Word, (Game &game, u32 self)) {
    return func_089FEC18(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0EF30u, func_08C0EF30, Word, (Game &game, Ptr<Object_08C0EF30> self)) {
    return self->f94;
}

GT_FUNCTION(0x08C0EF38u, func_08C0EF38, Void, (Game &game, Ptr<Object_08C0EF38> self, u32 value)) {
    self->f94 = value;
}

GT_FUNCTION(0x08C0EF40u, func_08C0EF40, Word, (Game &game, Ptr<Object_08C0ECAC> node)) {
    if (node != 0u) {
        node->fC = g_08D76FD8;
        g_08D76FD8 = node;
    }
    return g_08D76FD8;
}

// func_089FF214 for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0EF5Cu, func_08C0EF5C, Word, (Game &game, u32 subobject, Ptr<Object_089FF214_1> pointer, u32 argument_value)) {
    return func_089FF214(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0EF64u, func_08C0EF64, Word, (Game &game, Ptr<Object_08C0ECAC> self, u32 name, Ptr<Object_08C0ECD0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = name;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0EF40(game, self);
}

GT_FUNCTION(0x08C0EF80u, func_08C0EF80, Word, (Game &)) {
    return data_08C8DB50;
}

GT_FUNCTION(0x08C0EF8Cu, func_08C0EF8C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F02Cu, func_08C0F02C, DoubleWord, (Game &game, Ptr<Object_08C0F02C> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0F074u, func_08C0F074, Word, (Game &game, u32 self)) {
    return func_089FFDA0(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F07Cu, func_08C0F07C, Void, (Game &game, u32 self)) {
    func_089FFDE4(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F084u, func_08C0F084, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76FD0 == 0 && static_cast<u32>(func_08B6441C(game, &g_08D76FD0)) != 0u) {
            g_08D76FEC = &g_08D76FE0;
            g_08D76FF0 = 0u;
            g_08D76FE0 = 0u;
            g_08D76FE4 = 0u;
            g_08D76FE8 = &g_08D76FE0;
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D76FD0));
            (void)func_08B77B1C(game, 0x089FFF5Cu);
        }
    }
    return &g_08D76FDC;
}

GT_FUNCTION(0x08C0F104u, func_08C0F104, Word, (Game &game, u32 self)) {
    return func_089FFF6C(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0F498u, func_08C0F498, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0F4A8u, func_08C0F4A8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0F4E4u, func_08C0F4E4, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->f4;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->f0 = methods_08CCD990;
    if (rep == &g_08D74FD0) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C0F548: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C0F548u, func_08C0F548, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->f4;
        const u32 header = characters - 0xCu;
        self->f0 = methods_08CCD990;
        if (header != &g_08D74FD0) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0F5BCu, func_08C0F5BC, Word, (Game &game, Ptr<Object_08C0F5BC> node)) {
    if (node != 0u) {
        node->fC = g_08D77000;
        g_08D77000 = node;
    }
    return g_08D77000;
}

// func_08A0048C for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0F5D8u, func_08C0F5D8, Word, (Game &game, u32 subobject, Ptr<Object_08A0048C_1> pointer, u32 argument_value)) {
    return func_08A0048C(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0F5E0u, func_08C0F5E0, Word, (Game &game, Ptr<Object_08C0F5BC> self, u32 value, Ptr<Object_08C0F5E0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C0F5BC(game, self);
}

GT_FUNCTION(0x08C0F5FCu, func_08C0F5FC, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F608u, func_08C0F608, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F610u, func_08C0F610, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F61Cu, func_08C0F61C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0F624u, func_08C0F624, Word, (Game &)) {
    return data_08C8DBA4;
}

GT_FUNCTION(0x08C0F630u, func_08C0F630, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0F6D0u, func_08C0F6D0, DoubleWord, (Game &game, Ptr<Object_08C0F6D0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0FAA4u, func_08C0FAA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0FAB4u, func_08C0FAB4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0FB70u, func_08C0FB70, Word, (Game &game, u32 self)) {
    return func_08A027C8(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA0u, func_08C0FDA0, Void, (Game &game, u32 self)) {
    func_08A0284C(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDA8u, func_08C0FDA8, Word, (Game &game, u32 self)) {
    return func_08A028F4(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0FDB0u, func_08C0FDB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FDC0u, func_08C0FDC0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0FF04u, func_08C0FF04, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0FF04_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8DC1C;
    const u32 static_lo = method_08C8DC18[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0FDFC(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0FF4Cu, func_08C0FF4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C0FF5Cu, func_08C0FF5C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
