// Structured rewrites of functions from 08C3A0A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3A0A8 {

using namespace gt::game::structured;

// Calls two member function pointers of self (+0x14/+0x18, then +0x1C/+0x20) starting at *holder (a2) to build a text, and
// stores it in `text` (a1). t0 and `text` are the arguments of 0x08AA2920, whose result goes to the second member.
void func_08C3A0A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 parameter = call(rt, ctx, 0x08AA2920u, {argument(ctx, 4), text});

    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, holder);
    const u32 slot = word(rt, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(member) >> 1);
    u32 target = slot;
    if ((member & 1u) != 0u) {
        const u32 entry = word(rt, adjusted) + slot;
        give(ctx, entry);
        target = word(rt, entry);
    }
    const u32 first = call(rt, ctx, target, {adjusted, member, slot, target});

    const u32 next_member = word(rt, self + 0x20u);
    const u32 next_adjusted = first + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_slot = word(rt, self + 0x1Cu);
        next_target = word(rt, word(rt, next_adjusted) + next_slot);
    } else {
        next_target = word(rt, self + 0x1Cu);
    }
    const u32 built = frame.at(0u);
    const u32 shaped = frame.at(4u);
    call_pointer(rt, ctx, next_target, {built, next_adjusted, parameter});

    call(rt, ctx, 0x08C2DC0Cu, {shaped, built});
    if (text != shaped) call(rt, ctx, guest::holder_reset, {text, word(rt, shaped)});
    call(rt, ctx, guest::holder_destroy, {shaped});
    call(rt, ctx, guest::holder_destroy, {built});
}

// Destructor of the object at a0: clears the list at +0x14 and frees its storage, then destroys the base parts and the
// object itself (0x20 bytes).
void func_08C3BDF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 list = self + 0x14u;
    put(rt, self, 0x08CD5E80u);
    const u32 list_end = word(rt, list + 4u);
    call(rt, ctx, 0x08C351DCu, {word(rt, list), list_end, frame.at(0u)});
    const u32 begin = word(rt, list);
    const u32 bytes = static_cast<u32>(signed_of(word(rt, list + 8u) - begin) >> 2) * 4u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    put(rt, self, 0x08CD5E30u);
    give(ctx, 0x08CD5E30u);
    call(rt, ctx, guest::holder_destroy, {self + 0xCu});
    call(rt, ctx, 0x08A5BB5Cu, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x20u, 4u});
}

// Destructor of the object at a0: drops its reference on the string at +0x14 (unless it is the shared empty one), then
// destroys the base parts and the object itself (0x18 bytes).
void func_08C3BE94(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 text = word(rt, self + 0x14u);
    const u32 header = text - 0xCu;
    put(rt, self, 0x08CD5E58u);
    if (header != 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    put(rt, self, 0x08CD5E30u);
    give(ctx, 0x08CD5E30u);
    call(rt, ctx, guest::holder_destroy, {self + 0xCu});
    call(rt, ctx, 0x08A5BB5Cu, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x18u, 4u});
}

// Destructor of the object at a0 that keeps its memory: drops its reference on the string at +0x14 (unless it is the shared
// empty one), then destroys the base parts.
void func_08C3BFB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 text = word(rt, self + 0x14u);
    const u32 header = text - 0xCu;
    put(rt, self, 0x08CD5E58u);
    if (header != 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    put(rt, self, 0x08CD5E30u);
    give(ctx, 0x08CD5E30u);
    call(rt, ctx, guest::holder_destroy, {self + 0xCu});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

// Address of entry `index` (a1) in the area described by a0: base (+4) and entry size (+0xC) rounded up to 128 bytes. 0 when
// the index is negative or the address is not below base + size (+8).
void func_08C3C3C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 area = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 base = word(rt, area + 4u);
    const u32 entry_size = word(rt, area + 0xCu);
    const u32 size = word(rt, area + 8u);
    const u32 address = ((base + 0x7Fu) & ~0x7Fu) + index * ((entry_size + 0x7Fu) & ~0x7Fu);
    give(ctx, address < base + size ? address : 0u);
}

// Constructor of the object at a0 (vtable 0x08CD6350): the base constructor 0x08B24954 with a1, a size of 8 and a2.
void func_08C3C4E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08B24954u, {self, argument(ctx, 1), 8u, argument(ctx, 2)});
    put(rt, self, 0x08CD6350u);
    give(ctx, 0x08CD6350u);
}

// Constructor of the object at a0 (vtable 0x08CD6708): the base constructor 0x08B24954 with a1, a size of 0x1000 and a2.
void func_08C3CC64(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08B24954u, {self, argument(ctx, 1), 0x1000u, argument(ctx, 2)});
    put(rt, self, 0x08CD6708u);
    give(ctx, 0x08CD6708u);
}

// Slot number of the address a1 in the pool a0 (+4 first slot, +8 area size, +0xC slot size, both rounded up to 4), or -1
// when it is outside the area or not at the start of a slot.
void func_08C3E24C(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 address = argument(ctx, 1);
    const u32 start = word(rt, pool + 4u);
    const u32 first = (start + 3u) & ~3u;
    u32 number = 0xFFFFFFFFu;
    if (address >= first && address < start + word(rt, pool + 8u)) {
        const u32 offset = address - first;
        const u32 slot_size = (word(rt, pool + 0xCu) + 3u) & ~3u;
        if (slot_size != 0u && offset % slot_size == 0u) number = offset / slot_size;
    }
    give(ctx, number);
}

// Calls the first virtual function of the object of every 8-byte entry in [a0, a1) with a2, and returns a2.
void func_08C3EB78(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 parameter = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 entry = first; entry != end; entry += 8u) {
        const u32 object = word(rt, entry);
        call_virtual(rt, ctx, object, 0u, {object, parameter});
    }
    give(ctx, parameter);
}

// Partial sort of the 8-byte pairs (value, float key) by key: 0x08C3E840 makes a heap of [a0, a1), each pair of [a1, a2) with
// a smaller key than the top replaces it (0x08C3E6F0 sifts), and 0x08C3ED78 finishes on [a0, a1).
void func_08C3EE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x08C3E840u, {base, middle, end});
        if (middle < end) {
            const u32 count = static_cast<u32>(signed_of(middle - base) >> 3);
            for (u32 entry = middle; entry < end; entry += 8u) {
                const float key = float_at(rt, entry + 4u);
                if (key < float_at(rt, base + 4u)) {
                    const u32 value = word(rt, entry);
                    put_float(rt, frame.at(4u), key);
                    const u32 top_value = word(rt, base);
                    put(rt, frame.at(0u), value);
                    const u32 top_key = word(rt, base + 4u);
                    put(rt, entry, top_value);
                    put(rt, entry + 4u, top_key);
                    give(ctx, value);
                    call(rt, ctx, 0x08C3E6F0u, {base, 0u, count, frame.at(0u)});
                }
            }
        }
        give(ctx, 0u);  // the failed `entry < end` test
    }
    tail_call(ctx, 0x08C3ED78u, {base, middle});
}

// Destructor step of the object at a0 (vtable 0x08CD7000): hands the word at +4 to the first virtual function of the object
// at +8, if there is one, clears both and goes on to 0x08AF20E8.
void func_08C3F180(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD7000u);
        give(ctx, 0x08CD7000u);
        const u32 owner = word(rt, self + 8u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, self + 4u)});
            put(rt, self + 8u, 0u);
            put(rt, self + 4u, 0u);
        }
    }
    tail_call(ctx, 0x08AF20E8u, {self});
}

// Destructor of the object at a0: releases the contents at +4/+8 (0x08B8E4D0), frees the storage at +4 and runs the base
// destructor 0x08B64654.
void func_08C3F524(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 begin = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    put(rt, self, 0x08CD70F8u);
    give(ctx, 0x08CD70F8u);
    call(rt, ctx, 0x08B8E4D0u, {begin, end, frame.at(0u)});
    const u32 storage = word(rt, self + 4u);
    give(ctx, storage);
    if (storage != 0u) call(rt, ctx, guest::free, {storage});
    put(rt, self, 0x08CD7118u);
    give(ctx, 0x08CD7118u);
    call(rt, ctx, 0x08B64654u, {self});
}

} // namespace st_08C3A0A8
} // namespace gt::game

GT_DECOMP(0x08C3A0A8u, gt::game::st_08C3A0A8::func_08C3A0A8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BDF8u, gt::game::st_08C3A0A8::func_08C3BDF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BE94u, gt::game::st_08C3A0A8::func_08C3BE94, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BFB8u, gt::game::st_08C3A0A8::func_08C3BFB8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C3C8u, gt::game::st_08C3A0A8::func_08C3C3C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C4E0u, gt::game::st_08C3A0A8::func_08C3C4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CC64u, gt::game::st_08C3A0A8::func_08C3CC64, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E24Cu, gt::game::st_08C3A0A8::func_08C3E24C, gt::ReturnKind::Word);
GT_DECOMP(0x08C3EB78u, gt::game::st_08C3A0A8::func_08C3EB78, gt::ReturnKind::Word);
GT_DECOMP(0x08C3EE20u, gt::game::st_08C3A0A8::func_08C3EE20, gt::ReturnKind::Word);
GT_DECOMP(0x08C3F180u, gt::game::st_08C3A0A8::func_08C3F180, gt::ReturnKind::Word);
GT_DECOMP(0x08C3F524u, gt::game::st_08C3A0A8::func_08C3F524, gt::ReturnKind::Word);
