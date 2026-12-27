// Functions from 08C18000 on, in address order.
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C18CE4u, func_08C18CE4, Void, (Game &game, Ptr<Object_08C18CE4> self)) {
    self->f0 = 0x08CD05C0u;
    func_08B0DC70(game, pointer_cast<Object_08B0DBF8>(self));
}

GT_FUNCTION(0x08C18CF4u, func_08C18CF4, Void, (Game &game, Ptr<Object_08C18CE4> self)) {
    self->f0 = 0x08CD05C0u;
    {
        Frame frame(game, 0x10u);
        func_08B0DC70(game, pointer_cast<Object_08B0DBF8>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C18D28u, func_08C18D28, Void, (Game &game, Ptr<Object_08C18D28> sentinel)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    Ptr<Object_08C18D28_following> node = sentinel->f0;
    if (node == sentinel) return;
    for (;;) {
        const Ptr<Object_08C18D28_following> following = node->f0;
        const u32 holder = node->fC;
        if (holder != 0u) (void)gt_core_object_release_weak(game, holder);
        const u32 chars = node->f8;
        const u32 rep = chars - 0xCu;
        if (rep != kEmptyStringRep) {
            const s32 before = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
            if (before <= 0) (void)func_08B8542C(game, rep);
        }
        func_08A5BC54(game, node);
        node = following;
        if (sentinel == following) break;
    }
}

GT_FUNCTION(0x08C18E78u, func_08C18E78, Word, (Game &)) {
    return 0x08C8E348u;
}

GT_FUNCTION(0x08C18E84u, func_08C18E84, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C18E8Cu, func_08C18E8C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C18E94u, func_08C18E94, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D770E8u);
        put(game, 0x08D770E8u, node);
    }
    return word(game, 0x08D770E8u);
}

GT_FUNCTION(0x08C18ECCu, func_08C18ECC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D770E0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D770E0u)) != 0u) {
            put(game, 0x08D770ECu + 16u, 0x08D770ECu + 4u);
            put(game, 0x08D770ECu + 20u, 0u);
            put(game, 0x08D770ECu + 4u, 0u);
            put(game, 0x08D770ECu + 8u, 0u);
            put(game, 0x08D770ECu + 12u, 0x08D770ECu + 4u);
            (void)func_08B64494(game, 0x08D770E0u);
            (void)func_08B77B1C(game, 0x08A19ED4u);
        }
    }
    return 0x08D770ECu;
}

GT_FUNCTION(0x08C18F4Cu, func_08C18F4C, Word, (Game &)) {
    return 0x08C8E420u;
}

GT_FUNCTION(0x08C18F58u, func_08C18F58, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C18F60u, func_08C18F60, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C18F6Cu, func_08C18F6C, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C18F74u, func_08C18F74, Word, (Game &game, Ptr<Object_08A23F00> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A2379C(game);
    return value;
}

GT_FUNCTION(0x08C18F90u, func_08C18F90, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C18F9Cu, func_08C18F9C, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C18FA4u, func_08C18FA4, Word, (Game &game, Ptr<Object_08A2150C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A214C8(game);
    return value;
}

GT_FUNCTION(0x08C18FC0u, func_08C18FC0, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C18FCCu, func_08C18FCC, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C18FD4u, func_08C18FD4, Word, (Game &game, Ptr<Object_08A20858> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A20814(game);
    return value;
}

GT_FUNCTION(0x08C18FF0u, func_08C18FF0, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C18FFCu, func_08C18FFC, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19004u, func_08C19004, Word, (Game &game, Ptr<Object_08A1D658> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A1CAD0(game);
    return value;
}

GT_FUNCTION(0x08C19020u, func_08C19020, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C1902Cu, func_08C1902C, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19034u, func_08C19034, Word, (Game &game, Ptr<Object_08A1C49C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A1C0B0(game);
    return value;
}

GT_FUNCTION(0x08C19050u, func_08C19050, Word, (Game &)) {
    return 0x08C8E428u;
}

GT_FUNCTION(0x08C1905Cu, func_08C1905C, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19064u, func_08C19064, Word, (Game &game, Ptr<Object_08A1B650> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A1B2DC(game);
    return value;
}

GT_FUNCTION(0x08C19080u, func_08C19080, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0D70u;
    return 0x08CD0D70u;
}

GT_FUNCTION(0x08C19090u, func_08C19090, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0D70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1915Cu, func_08C1915C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0D70u;
    return 0x08CD0D70u;
}

GT_FUNCTION(0x08C1916Cu, func_08C1916C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0D70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1917Cu, func_08C1917C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0DA0u;
    return 0x08CD0DA0u;
}

GT_FUNCTION(0x08C1918Cu, func_08C1918C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0DA0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1922Cu, func_08C1922C, Word, (Game &game, Ptr<Object_08C1919C> a0)) {
    a0->f0 = 0x08CD0DA0u;
    return 0x08CD0DA0u;
}

GT_FUNCTION(0x08C1923Cu, func_08C1923C, Void, (Game &game, Ptr<Object_08C1919C> self)) {
    self->f0 = 0x08CD0DA0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1924Cu, func_08C1924C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0DD0u;
    return 0x08CD0DD0u;
}

GT_FUNCTION(0x08C1925Cu, func_08C1925C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0DD0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C19328u, func_08C19328, Word, (Game &game, Ptr<Object_08C1926C> a0)) {
    a0->f0 = 0x08CD0DD0u;
    return 0x08CD0DD0u;
}

GT_FUNCTION(0x08C19338u, func_08C19338, Void, (Game &game, Ptr<Object_08C1926C> self)) {
    self->f0 = 0x08CD0DD0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C193ECu, func_08C193EC, Void, (Game &game, Ptr<Object_08C193EC> self, u32 a1, u32 a2, u32)) {
    const u32 result = func_08C19348(game, a1, static_cast<u32>(static_cast<s32>(static_cast<s8>(a2))));
    self->f0 = result;
}

GT_FUNCTION(0x08C19420u, func_08C19420, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0E00u;
    return 0x08CD0E00u;
}

GT_FUNCTION(0x08C19430u, func_08C19430, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0E00u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C19588u, func_08C19588, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E580u + 0x4u);
    const u32 first = word(game, 0x08C8E580u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C195BCu, func_08C195BC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E588u + 0x4u);
    const u32 first = word(game, 0x08C8E588u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C195F0u, func_08C195F0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E590u + 0x4u);
    const u32 first = word(game, 0x08C8E590u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C19624u, func_08C19624, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E598u + 0x4u);
    const u32 first = word(game, 0x08C8E598u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C19658u, func_08C19658, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E5A0u + 0x4u);
    const u32 first = word(game, 0x08C8E5A0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1968Cu, func_08C1968C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E5A8u + 0x4u);
    const u32 first = word(game, 0x08C8E5A8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C196C0u, func_08C196C0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E5B0u + 0x4u);
    const u32 first = word(game, 0x08C8E5B0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C194B8(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C197C4u, func_08C197C4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E5B8u + 0x4u);
    const u32 first = word(game, 0x08C8E5B8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C196F4(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C197F8u, func_08C197F8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E5C0u + 0x4u);
    const u32 first = word(game, 0x08C8E5C0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C196F4(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1982Cu, func_08C1982C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD0E00u;
    return 0x08CD0E00u;
}

GT_FUNCTION(0x08C1983Cu, func_08C1983C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0E00u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C198ECu, func_08C198EC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E5D8u + 0x4u);
    const u32 first = word(game, 0x08C8E5D8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19920u, func_08C19920, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E5E0u + 0x4u);
    const u32 first = word(game, 0x08C8E5E0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19954u, func_08C19954, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E5E8u + 0x4u);
    const u32 first = word(game, 0x08C8E5E8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19988u, func_08C19988, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E5F0u + 0x4u);
    const u32 first = word(game, 0x08C8E5F0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C199BCu, func_08C199BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E5F8u + 0x4u);
    const u32 first = word(game, 0x08C8E5F8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C199F0u, func_08C199F0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E600u + 0x4u);
    const u32 first = word(game, 0x08C8E600u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19A24u, func_08C19A24, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E608u + 0x4u);
    const u32 first = word(game, 0x08C8E608u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1984C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19B40u, func_08C19B40, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E610u + 0x4u);
    const u32 first = word(game, 0x08C8E610u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C19A58(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C19B74u, func_08C19B74, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E618u + 0x4u);
    const u32 first = word(game, 0x08C8E618u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C19A58(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

// func_08C19BEC(this) -> the virtual +0x8 of the object at +0x14 (its result), or 0 without one.
GT_FUNCTION(0x08C19BECu, func_08C19BEC, Word, (Game &game, Ptr<Object_08C19BEC> a0)) {
    const Ptr<Object_08C19BEC_object> object = a0->f14;
    if (object == 0u) return 0u;
    Frame frame(game, 0x10u);
    return call_pointer(game, object->f0->f8, {object}).v0;
}

GT_FUNCTION(0x08C19C20u, func_08C19C20, Word, (Game &game, Ptr<Object_08C19C20> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B1E2D4(game, pointer_cast<Object_08B1E11C>(self), a1);
        self->f0 = 0x08CD0E18u;
        self->f14 = 0u;
    }
    return func_08B1E1C0(game, self);
}

GT_FUNCTION(0x08C19C58u, func_08C19C58, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C19C60u, func_08C19C60, Word, (Game &game, Ptr<Object_08C19C20> self)) {
    self->f0 = 0x08CD0E18u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C19C70u, func_08C19C70, Void, (Game &game, Ptr<Object_08C19C20> self)) {
    self->f0 = 0x08CD0E18u;
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C19CA4u, func_08C19CA4, Void, (Game &game, Ptr<Object_08C19CA4> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C19CACu, func_08C19CAC, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CD0E48u;
}

GT_FUNCTION(0x08C19CDCu, func_08C19CDC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0E48u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// func_08C19CEC(object, a1, flag): func_08C19CAC(object, a1, flag) then object[0] = the vtable D_08CD0E30 and the byte object[0x10] = flag & 0xFF. v0 = the vtable.
GT_FUNCTION(0x08C19CECu, func_08C19CEC, Word, (Game &game, Ptr<Object_08C19CEC> object, u32 a1, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    func_08C19CAC(game, address_of(object->f0), a1);
    object->f10 = static_cast<u8>(flag);
    object->f0 = 0x08CD0E30u;
    return 0x08CD0E30u;
}

GT_FUNCTION(0x08C19D74u, func_08C19D74, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0E48u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08C19D84u, func_08C19D84, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD0E48u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C19DB8u, func_08C19DB8, Word, (Game &game, Ptr<Object_08C19CEC> self)) {
    self->f0 = 0x08CD0E30u;
    return func_08C19CDC(game, address_of(self->f0));
}

GT_FUNCTION(0x08C19DC8u, func_08C19DC8, Void, (Game &game, Ptr<Object_08C19CEC> self)) {
    self->f0 = 0x08CD0E30u;
    {
        Frame frame(game, 0x10u);
        func_08C19CDC(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C19DFCu, func_08C19DFC, Word, (Game &game, Ptr<Object_08C19CEC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08C19E04u, func_08C19E04, Void, (Game &game, Ptr<Object_08C19CEC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08C19E0Cu, func_08C19E0C, Void, (Game &)) {
}

GT_FUNCTION(0x08C19E14u, func_08C19E14, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19E20u, func_08C19E20, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C19E28u, func_08C19E28, Word, (Game &game, Ptr<Object_08A43CD4> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A43C90(game);
    return value;
}

GT_FUNCTION(0x08C19E44u, func_08C19E44, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19E50u, func_08C19E50, Word, (Game &)) {
    return 152u;
}

GT_FUNCTION(0x08C19E58u, func_08C19E58, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C19E60u, func_08C19E60, Word, (Game &game, Ptr<Object_08A3E9E0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3E980(game);
    return value;
}

GT_FUNCTION(0x08C19E7Cu, func_08C19E7C, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19E88u, func_08C19E88, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C19E90u, func_08C19E90, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C19E98u, func_08C19E98, Word, (Game &game, Ptr<Object_08A3EA98> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3E98C(game);
    return value;
}

GT_FUNCTION(0x08C19EB4u, func_08C19EB4, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19EC0u, func_08C19EC0, Word, (Game &)) {
    return 264u;
}

GT_FUNCTION(0x08C19EC8u, func_08C19EC8, Word, (Game &game, Ptr<Object_08A3EB50> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3E998(game);
    return value;
}

GT_FUNCTION(0x08C19EE4u, func_08C19EE4, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19EF0u, func_08C19EF0, Word, (Game &)) {
    return 268u;
}

GT_FUNCTION(0x08C19EF8u, func_08C19EF8, Word, (Game &game, Ptr<Object_08A40080> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3E9A4(game);
    return value;
}

GT_FUNCTION(0x08C19F14u, func_08C19F14, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19F20u, func_08C19F20, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19F28u, func_08C19F28, Word, (Game &game, Ptr<Object_08A3DB0C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3D6CC(game);
    return value;
}

GT_FUNCTION(0x08C19F44u, func_08C19F44, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19F50u, func_08C19F50, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19F58u, func_08C19F58, Word, (Game &game, Ptr<Object_08A31880> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A315F0(game);
    return value;
}

GT_FUNCTION(0x08C19F74u, func_08C19F74, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19F80u, func_08C19F80, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C19F88u, func_08C19F88, Word, (Game &game, Ptr<Object_08A31D00> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A31CBC(game);
    return value;
}

GT_FUNCTION(0x08C19FA4u, func_08C19FA4, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19FB0u, func_08C19FB0, Word, (Game &)) {
    return 2524u;
}

GT_FUNCTION(0x08C19FB8u, func_08C19FB8, Word, (Game &game, Ptr<Object_08A37D58> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A37D0C(game);
    return value;
}

GT_FUNCTION(0x08C19FD4u, func_08C19FD4, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C19FE0u, func_08C19FE0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C19FE8u, func_08C19FE8, Word, (Game &game, Ptr<Object_08A378C8> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A375F0(game);
    return value;
}

GT_FUNCTION(0x08C1A004u, func_08C1A004, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C1A010u, func_08C1A010, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C1A018u, func_08C1A018, Word, (Game &game, Ptr<Object_08A330E0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3309C(game);
    return value;
}

GT_FUNCTION(0x08C1A034u, func_08C1A034, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C1A040u, func_08C1A040, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08C1A048u, func_08C1A048, Word, (Game &game, Ptr<Object_08A3CB7C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A3CB38(game);
    return value;
}

GT_FUNCTION(0x08C1A064u, func_08C1A064, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C1A070u, func_08C1A070, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C1A078u, func_08C1A078, Word, (Game &game, Ptr<Object_08A34AB8> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A34088(game);
    return value;
}

GT_FUNCTION(0x08C1A094u, func_08C1A094, Word, (Game &)) {
    return 0x08C8E648u;
}

GT_FUNCTION(0x08C1A0A0u, func_08C1A0A0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C1A0A8u, func_08C1A0A8, Word, (Game &game, Ptr<Object_08A36D70> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A36D2C(game);
    return value;
}

// func_XXXXXXXX (member_virtual_tail): see member_virtual_tail (member offset, vtable offset, slot).
GT_FUNCTION(0x08C1A0C4u, func_08C1A0C4, Word, (Game &game, Ptr<Object_08C1A0C4> a0)) {
    const Ptr<Object_08C1A0C4_member> member = a0->f14;
    if (member == 0u) return 0u;
    const Ptr<Object_08C1A0C4_vtable> vtable = member->f0;
    const u32 target = vtable->f8;
    low_word_before(game, target);
    return call_pointer(game, target, {member}).v0;
}

GT_FUNCTION(0x08C1A0F0u, func_08C1A0F0, Void, (Game &game, Ptr<Object_08C1A0F0> a0, u32 a1)) {
    Ptr<Object_08C1A0F0_answer> answer = 0u;
    u32 kept_r25 = 0u;
    const Ptr<Object_08C1A0F0_object> object = a0->f14;
    if (object == 0u) return;
    answer = object->f0;
    kept_r25 = answer->fC;
    call_address(game, kept_r25, {object, a1});
}

GT_FUNCTION(0x08C1A168u, func_08C1A168, Void, (Game &game, Ptr<Object_08C1A168> a0, float f0)) {
    Ptr<Object_08C1A168_answer> answer = 0u;
    u32 kept_r25 = 0u;
    const Ptr<Object_08C1A168_object> object = a0->f14;
    if (object == 0u) return;
    answer = object->f0;
    kept_r25 = answer->fC;
    call_address(game, kept_r25, {object}, {f0});
}

GT_FUNCTION(0x08C1A1B8u, func_08C1A1B8, Word, (Game &game, Ptr<Object_08C1A1B8> a0)) {
    const Ptr<Object_08C1A1B8_member> member = a0->f14;
    if (member == 0u) return 0u;
    const Ptr<Object_08C1A1B8_vtable> vtable = member->f0;
    const u32 target = vtable->f8;
    low_word_before(game, target);
    return call_pointer(game, target, {member}).v0;
}

GT_FUNCTION(0x08C1A21Cu, func_08C1A21C, Word, (Game &game, Ptr<Object_08C1A21C> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B1E2D4(game, pointer_cast<Object_08B1E11C>(self), a1);
        self->f0 = 0x08CD1D88u;
        self->f14 = 0u;
    }
    return func_08B1E1C0(game, self);
}

GT_FUNCTION(0x08C1A2C4u, func_08C1A2C4, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->f0 = 0x08CD1D40u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2D4u, func_08C1A2D4, Word, (Game &game, Ptr<Object_08C1A21C> self)) {
    self->f0 = 0x08CD1D88u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2E4u, func_08C1A2E4, Word, (Game &game, Ptr<Object_08C1A254> self)) {
    self->f0 = 0x08CD1DA0u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A2F4u, func_08C1A2F4, Word, (Game &game, Ptr<Object_08C1A28C> self)) {
    self->f0 = 0x08CD1DB8u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A304u, func_08C1A304, Void, (Game &game, Ptr<Object_08C1A21C> self)) {
    self->f0 = 0x08CD1D88u;
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A338u, func_08C1A338, Word, (Game &game, Ptr<Object_08C19C20> self)) {
    self->f0 = 0x08CD0E18u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A348u, func_08C1A348, Word, (Game &game, Ptr<Object_08C1A348> self)) {
    self->f0 = 0x08CD1DE8u;
    return func_08C1A338(game, pointer_cast<Object_08C19C20>(self));
}

GT_FUNCTION(0x08C1A358u, func_08C1A358, Void, (Game &game, Ptr<Object_08C1A348> self)) {
    self->f0 = 0x08CD1DE8u;
    {
        Frame frame(game, 0x10u);
        func_08C1A338(game, pointer_cast<Object_08C19C20>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A38Cu, func_08C1A38C, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->f0 = 0x08CD1D40u;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C1A39Cu, func_08C1A39C, Word, (Game &game, Ptr<Object_08C1A39C> self)) {
    self->f0 = 0x08CD1DD0u;
    return func_08C1A38C(game, pointer_cast<Object_08C1A1E4>(self));
}

GT_FUNCTION(0x08C1A3ACu, func_08C1A3AC, Void, (Game &game, Ptr<Object_08C1A39C> self)) {
    self->f0 = 0x08CD1DD0u;
    {
        Frame frame(game, 0x10u);
        func_08C1A38C(game, pointer_cast<Object_08C1A1E4>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A3E0u, func_08C1A3E0, Void, (Game &game, Ptr<Object_08C1A1E4> self)) {
    self->f0 = 0x08CD1D40u;
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A414u, func_08C1A414, Void, (Game &game, Ptr<Object_08C1A254> self)) {
    self->f0 = 0x08CD1DA0u;
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A448u, func_08C1A448, Void, (Game &game, Ptr<Object_08C1A28C> self)) {
    self->f0 = 0x08CD1DB8u;
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A57Cu, func_08C1A57C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08C1A584u, func_08C1A584, Void, (Game &)) {
}

GT_FUNCTION(0x08C1A58Cu, func_08C1A58C, Void, (Game &game, Ptr<Object_08C1A58C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A594u, func_08C1A594, Void, (Game &game, Ptr<Object_08C1A254> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A59Cu, func_08C1A59C, Void, (Game &game, Ptr<Object_08C1A59C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A5A4u, func_08C1A5A4, Void, (Game &game, Ptr<Object_08C1A5A4> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C1A5ACu, func_08C1A5AC, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CD1D70u;
}

GT_FUNCTION(0x08C1A5DCu, func_08C1A5DC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1D70u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// Stores the vtable 0x08CD1D58 into self, and f12 into self + 0x10, after 0x08C1A5AC(self); the caller's f20 is kept.
GT_FUNCTION(0x08C1A5ECu, func_08C1A5EC, Void, (Game &game, Ptr<Object_08C1A5EC> self, u32 a1, float f0)) {
    float kept_f20 = 0.0f;
    Frame frame(game, 0x20u);
    kept_f20 = f0;
    {
        func_08C1A5AC(game, address_of(self->f0), a1);
    }
    bits(self->f10) = bits_of(kept_f20);
    self->f0 = 0x08CD1D58u;
}

GT_FUNCTION(0x08C1A674u, func_08C1A674, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1D70u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08C1A684u, func_08C1A684, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1D70u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A6B8u, func_08C1A6B8, Word, (Game &game, Ptr<Object_08C1A5EC> self)) {
    self->f0 = 0x08CD1D58u;
    return func_08C1A5DC(game, address_of(self->f0));
}

GT_FUNCTION(0x08C1A6C8u, func_08C1A6C8, Void, (Game &game, Ptr<Object_08C1A5EC> self)) {
    self->f0 = 0x08CD1D58u;
    {
        Frame frame(game, 0x10u);
        func_08C1A5DC(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A6FCu, func_08C1A6FC, Float, (Game &game, Ptr<Object_08C1A5EC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08C1A704u, func_08C1A704, Void, (Game &game, Ptr<Object_08C1A5EC> a0, float f0)) {
    a0->f10 = f0;
}

GT_FUNCTION(0x08C1A7B4u, func_08C1A7B4, Word, (Game &game, Ptr<Object_08C1A28C> a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 source = a0->fC;
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
        func_08B84C84(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A7FCu, func_08C1A7FC, Word, (Game &game, Ptr<Object_08C1A254> a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 source = a0->fC;
        const Ptr<Object_08B84C34> object = static_cast<u32>(func_08B62344(game, 0x14u));
        func_08B84C34(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A844u, func_08C1A844, Word, (Game &game, Ptr<Object_08C1A21C> a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 source = a0->fC;
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
        func_08B84E84(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C1A88Cu, func_08C1A88C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E18u;
    return 0x08CD1E18u;
}

GT_FUNCTION(0x08C1A89Cu, func_08C1A89C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E18u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1A968u, func_08C1A968, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E18u;
    return 0x08CD1E18u;
}

GT_FUNCTION(0x08C1A978u, func_08C1A978, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E18u;
    func_08B64654(game, self);
}

// Creates (a0 == 0) or destroys (a0 != 0) a global singleton and returns it.
GT_FUNCTION(0x08C1A988u, func_08C1A988, Word, (Game &game, u32 a0)) {
    const u32 destroy = a0 & 0xFFu;
    Frame frame(game, 0x20u);
    if (destroy != 0) {
        const u32 current = word(game, 0x08D77154u);
        if (current != 0) gt_core_object_release(game, current);
        put(game, 0x08D77154u, 0u);
    } else {
        const u32 current = word(game, 0x08D77154u);
        if (current != 0) {
            return current;
        }
        const Ptr<Object_08A2DE64> created = func_08A5BC20(game, 0x14u, 4u);
        func_08A2DED0(game, created);
        put(game, 0x08D77154u, created);
        gt_core_object_retain(game, created);
        func_08A9DD14(game, frame.at(0u));
        const Ptr<Object_08A9BACC> thread = word(game, frame.at(0u));
        if (thread == 0) gt_core_null_object_check(game);
        func_08A9BACC(game, thread, 0x08C1A988u);
        gt_core_holder_destroy(game, frame.at(0u));
    }
    return word(game, 0x08D77154u);
}

GT_FUNCTION(0x08C1AA40u, func_08C1AA40, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A30A18(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08C1AB38u, func_08C1AB38, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    Frame frame(game, 0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

GT_FUNCTION(0x08C1ADA8u, func_08C1ADA8, Void, (Game &game, Ptr<Object_08C1ADA8> a0, u32 a1)) {
    a0->f14 = static_cast<u16>(a1);
}

GT_FUNCTION(0x08C1ADB0u, func_08C1ADB0, Word, (Game &game, Ptr<Object_08C1ADB0> self)) {
    return self->f16;
}

GT_FUNCTION(0x08C1ADB8u, func_08C1ADB8, Void, (Game &game, Ptr<Object_08C1ADB8> self, u32 value)) {
    self->f16 = value;
}

GT_FUNCTION(0x08C1ADC0u, func_08C1ADC0, Word, (Game &game, Ptr<Object_08C1ADC0> self)) {
    return self->f17;
}

GT_FUNCTION(0x08C1ADC8u, func_08C1ADC8, Void, (Game &game, Ptr<Object_08C1ADC8> self, u32 value)) {
    self->f17 = value;
}

GT_FUNCTION(0x08C1ADD0u, func_08C1ADD0, Word, (Game &game, Ptr<Object_08C1ADD0> self)) {
    return self->f18;
}

GT_FUNCTION(0x08C1ADD8u, func_08C1ADD8, Void, (Game &game, Ptr<Object_08C1ADD8> self, u32 value)) {
    self->f18 = value;
}

GT_FUNCTION(0x08C1ADE0u, func_08C1ADE0, Word, (Game &game, Ptr<Object_08C1ADE0> self)) {
    return self->f19;
}

GT_FUNCTION(0x08C1ADE8u, func_08C1ADE8, Void, (Game &game, Ptr<Object_08C1ADE8> self, u32 value)) {
    self->f19 = value;
}

GT_FUNCTION(0x08C1ADF0u, func_08C1ADF0, Word, (Game &game, Ptr<Object_08C1ADF0> self)) {
    return self->f1A;
}

GT_FUNCTION(0x08C1ADF8u, func_08C1ADF8, Void, (Game &game, Ptr<Object_08C1ADF8> self, u32 value)) {
    self->f1A = value;
}

GT_FUNCTION(0x08C1AED0u, func_08C1AED0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6A0u + 0x4u);
    const u32 first = word(game, 0x08C8E6A0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1AF04u, func_08C1AF04, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6A8u + 0x4u);
    const u32 first = word(game, 0x08C8E6A8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1AF38u, func_08C1AF38, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6B0u + 0x4u);
    const u32 first = word(game, 0x08C8E6B0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1AF6Cu, func_08C1AF6C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6B8u + 0x4u);
    const u32 first = word(game, 0x08C8E6B8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1AFA0u, func_08C1AFA0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6C0u + 0x4u);
    const u32 first = word(game, 0x08C8E6C0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1AFD4u, func_08C1AFD4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6C8u + 0x4u);
    const u32 first = word(game, 0x08C8E6C8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B008u, func_08C1B008, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8E6D0u + 0x4u);
    const u32 first = word(game, 0x08C8E6D0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C1AE00(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B03Cu, func_08C1B03C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A337A8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08C1B11Cu, func_08C1B11C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E6F8u + 0x4u);
    const u32 first = word(game, 0x08C8E6F8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B150u, func_08C1B150, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E700u + 0x4u);
    const u32 first = word(game, 0x08C8E700u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B184u, func_08C1B184, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E708u + 0x4u);
    const u32 first = word(game, 0x08C8E708u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B1B8u, func_08C1B1B8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E710u + 0x4u);
    const u32 first = word(game, 0x08C8E710u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B1ECu, func_08C1B1EC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E718u + 0x4u);
    const u32 first = word(game, 0x08C8E718u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B220u, func_08C1B220, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E720u + 0x4u);
    const u32 first = word(game, 0x08C8E720u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B254u, func_08C1B254, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E728u + 0x4u);
    const u32 first = word(game, 0x08C8E728u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B288u, func_08C1B288, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8E730u + 0x4u);
    const u32 first = word(game, 0x08C8E730u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C1B07C(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C1B374u, func_08C1B374, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E48u;
    return 0x08CD1E48u;
}

GT_FUNCTION(0x08C1B384u, func_08C1B384, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E48u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1B394u, func_08C1B394, Void, (Game &game, Ptr<Object_08C1B394>, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08C1B414u, func_08C1B414, Word, (Game &game, Ptr<Object_08C1B394> a0)) {
    a0->f0 = 0x08CD1E48u;
    return 0x08CD1E48u;
}

GT_FUNCTION(0x08C1B424u, func_08C1B424, Void, (Game &game, Ptr<Object_08C1B394> self)) {
    self->f0 = 0x08CD1E48u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1B434u, func_08C1B434, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A37E90(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08C1B474u, func_08C1B474, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E70u;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08C1B490u, func_08C1B490, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E70u;
    return 0x08CD1E70u;
}

GT_FUNCTION(0x08C1B4A0u, func_08C1B4A0, Word, (Game &game, Ptr<Object_08C1B4A0> self)) {
    self->f0 = 0x08CD1E60u;
    {
        Frame frame(game, 0x10u);
        func_08B28DC4(game, self + 0x110u);
    }
    return func_08C1B490(game, address_of(self->f0));
}

GT_FUNCTION(0x08C1B50Cu, func_08C1B50C, Void, (Game &game, Ptr<Object_08C1B4A0> self)) {
    self->f0 = 0x08CD1E60u;
    {
        Frame frame(game, 0x10u);
        func_08B28DC4(game, self + 272u);
        func_08C1B490(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1B54Cu, func_08C1B54C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E70u;
    return 0x08CD1E70u;
}

GT_FUNCTION(0x08C1B55Cu, func_08C1B55C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1B6B0u, func_08C1B6B0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD1E98u;
    return 0x08CD1E98u;
}

GT_FUNCTION(0x08C1B6C0u, func_08C1B6C0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD1E98u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C1B78Cu, func_08C1B78C, Word, (Game &game, Ptr<Object_08C1B6D0> a0)) {
    a0->f0 = 0x08CD1E98u;
    return 0x08CD1E98u;
}

GT_FUNCTION(0x08C1B79Cu, func_08C1B79C, Void, (Game &game, Ptr<Object_08C1B6D0> self)) {
    self->f0 = 0x08CD1E98u;
    func_08B64654(game, self);
}

// Descent from the root at header+8 (children +0xC / +8, key text at +0x10 with its length in the word before it), comparing
// the key at [a1] with 0x08B36170 over the shorter length, then by length; answers the last node whose order was negative (header+4 when
// none).
GT_FUNCTION(0x08C1BA58u, func_08C1BA58, Word, (Game &game, Ptr<Object_0896BF44> header, Ptr<Object_08808608> key_ref)) {
    Frame frame(game, 0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(header->f4.f4.f0);
    Ptr<Object_08B5F174> result = address_of(header->f4);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->f0[0u];
        do {
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const Ptr<Object_08838DA8_1> text = node->f10.f0;
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            const u32 shorter = word(game, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = gt_libc_memcmp(game, key, text, shorter);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = node->fC.f0;
            } else {
                result = node;
                node = node->f8.f0;
            }
        } while (node != 0u);
    }
    return result;
}

// Same descent as 0x08C1BA58 (same asm).
GT_FUNCTION(0x08C1BC9Cu, func_08C1BC9C, Word, (Game &game, Ptr<Object_0896BF44> header, Ptr<Object_08808608> key_ref)) {
    Frame frame(game, 0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(header->f4.f4.f0);
    Ptr<Object_08B5F174> result = address_of(header->f4);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->f0[0u];
        do {
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const Ptr<Object_08838DA8_1> text = node->f10.f0;
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            const u32 shorter = word(game, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = gt_libc_memcmp(game, key, text, shorter);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = node->fC.f0;
            } else {
                result = node;
                node = node->f8.f0;
            }
        } while (node != 0u);
    }
    return result;
}

// func_08C1BE44(map, force_left, hint, key): inserts a node into the red-black tree whose header is map + 4. The node goes left (flag 1) when force_left is set, the hint is the header, or the key string
// compares below the hint's key (func_08B36170 on the lengths' minimum, the length difference breaking a tie); a node of 0x18 bytes is allocated (func_08A5BC20(0x18, 4)), its key copy-constructed
// (func_08B88F44(node + 0x10, key), func_08A40C44(node + 0x14, key + 4)), func_08B5F2B8(flag, node, hint, header) links and rebalances it, map[5] is incremented. v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): force_left set or the hint being the header (the node goes left without a comparison, s6 = 1), a comparison that answers 0 (the length difference decides) and a null allocation (the key copy is skipped).
GT_FUNCTION(0x08C1BE44u, func_08C1BE44, Word, (Game &game, Ptr<Object_08C1BE44> map, u32 force_left, Ptr<Object_08C1BE44_2> hint, Ptr<Object_08808608> key)) {
    const u32 header = map + 4u;
    Frame frame(game, 0x30u);
    u32 left = 1u;
    if (force_left == 0u && hint != header) {
        left = 0u;
        const Ptr<Object_08838DA8_1> data = key->f0[0u];
        const Ptr<Object_08838DA8_1> hint_key = hint->f10;
        u32 difference = word(game, data - 0xCu);
        put(game, frame.at(0u), difference);
        const u32 hint_length = word(game, hint_key - 0xCu);
        const u32 shorter = hint_length < difference ? hint_length : difference;
        put(game, frame.at(4u), hint_length);
        difference -= hint_length;
        const u32 result = gt_libc_memcmp(game, data, hint_key, shorter);
        if (result != 0u) difference = result;
        if (static_cast<s32>(difference) < 0) left = 1u;
    }
    const Ptr<Object_08B5F2B8_1> node = func_08A5BC20(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        func_08B88F44(game, node + 0x10u, key);
        func_08A40C44(game, address_of(node->f14), key + 4u);
    }
    func_08B5F2B8(game, left, node, pointer_cast<Object_08B5F2B8_1>(hint), header);
    map->f14 += 1u;
    return node;
}

} // namespace gt::game
