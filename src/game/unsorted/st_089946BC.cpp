// Structured rewrites of functions from 089946BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089946BC {

using namespace gt::game::structured;

namespace {

// The shared body of 0x0899C884 and 0x0899C900: base constructor, vtable, weak-retained object at +0x20, then the members at +0x24 and +0x28.
static void construct_linked_object_566(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 last_source = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x089B9EA4u, {self, argument(ctx, 1), target, source});
        put(rt, self, 0x08CBCAB0u);
        put(rt, self + 0x20u, target);
        give(ctx, 0x08CBCAB0u);
        if (target != 0u) call(rt, ctx, guest::object_retain_weak, {target});
        call(rt, ctx, 0x08A76ABCu, {self + 0x24u, source});
    }
    tail_call(ctx, 0x08A983E8u, {self + 0x28u, last_source});
}

} // namespace

// Constructor of the object in a0: base constructor, its two vtables, then the members at +0x118 and +0x11C from 0x08CF6ED8.
void func_089946BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A02B98u, {self});
        put(rt, self, 0x08CC8EC0u);
        put(rt, self + 0x38u, 0x08CC9118u);
        give(ctx, 0x08CC9118u);
        call(rt, ctx, 0x08A0EB5Cu, {self + 0x118u, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A0EB5Cu, {self + 0x11Cu, 0x08CF6ED8u});
}

// Destructor of the object in a0: its two vtables, the holders at +0x11C and +0x118, then the base destructor.
void func_08994DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC8EC0u);
        put(rt, self + 0x38u, 0x08CC9118u);
        give(ctx, 0x08CC9118u);
        call(rt, ctx, guest::holder_destroy, {self + 0x11Cu});
        call(rt, ctx, guest::holder_destroy, {self + 0x118u});
    }
    tail_call(ctx, 0x08A0298Cu, {self});
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the words at +0x120..+0x128 cleared.
void func_0899501C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089946BCu, {self});
    put(rt, self, 0x08CC9AE8u);
    put(rt, self + 0x38u, 0x08CC9D40u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x120u, 0u);
    put(rt, self + 0x124u, 0u);
    give(ctx, 0x08CC9AE8u);
}

// Sets up the object in a0: passes a temporary string (0x08CA4294) to its virtual +0x108, replaces the weak-held object at +0x38
// with the one from 0x08994488, and registers two callback pairs.
void func_08995794(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 string = frame.at(0x4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    give(ctx, vtable);
    call(rt, ctx, 0x08B85EB8u, {string, 0x08CA4294u, frame.at(0x1u)});
    call(rt, ctx, method, {self, string});

    // Release the temporary: its reference-counted header sits 0xC bytes before the text.
    const u32 text = word(rt, string);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }

    const u32 fresh = call(rt, ctx, 0x08994488u);
    if (fresh != 0u) call(rt, ctx, guest::object_retain_weak, {fresh});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, fresh);

    call(rt, ctx, 0x08B878E8u, {self, 0x08CA42A4u, 0x089955D4u, 0x089955D4u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA423Cu, 0x089954A0u, 0x089954A0u});
}

// Waits until 0x0899639C(a0) returns 2, running 0x08B1A844 and 0x089C4558(1) between polls.
void func_089963EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    while (call(rt, ctx, 0x0899639Cu, {object}) != 2u) {
        call(rt, ctx, 0x08B1A844u);
        call(rt, ctx, 0x089C4558u, {1u});
    }
}

// Returns the float at +0x18 of what 0x089952D8 gives for the word at a0+0x124, or 0 when the word or that result is null.
void func_089996B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = word(rt, self + 0x124u);
    give(ctx, handle);
    if (handle == 0u || call(rt, ctx, 0x089952D8u, {handle}) == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089952D8u, {word(rt, self + 0x124u)});
    give_float(ctx, float_at(rt, entry + 0x18u));
}

// Under the lock at 0x08CF45FC, returns the node at a0+0x138 if it exists and its word +4 is set, else 0.
void func_089999CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {0x08CF45FCu});
    const u32 node = word(rt, self + 0x138u);
    const u32 found = node != 0u && word(rt, node + 4u) != 0u ? node : 0u;
    call(rt, ctx, guest::heap_unlock, {0x08CF45FCu});
    give(ctx, found);
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the six halfwords at +0x120..+0x12A cleared.
void func_0899A984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089946BCu, {self});
    put(rt, self, 0x08CC9138u);
    put(rt, self + 0x38u, 0x08CC9390u);
    put16(rt, self + 0x12Au, 0u);
    put16(rt, self + 0x120u, 0u);
    put16(rt, self + 0x122u, 0u);
    put16(rt, self + 0x124u, 0u);
    put16(rt, self + 0x126u, 0u);
    put16(rt, self + 0x128u, 0u);
    give(ctx, 0x08CC9138u);
}

// Static initialiser (a0 = 1, a1 = 0xFFFF): sets up two static objects and registers six named values, copied from the
// 8-byte entries at 0x08C8C380, last entry first.
void func_0899AAD0(Runtime &rt, AllegrexContext &ctx) {
    if (argument(ctx, 0) != 1u) {
        give(ctx, 1u);
        return;
    }
    if (argument(ctx, 1) != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    GuestFrame frame(ctx, 0x40u);
    give(ctx, 0xFFFFu);
    call(rt, ctx, 0x08A92114u, {0x08CF4634u, 0x08CA45F4u, 0x130u, 0x0899A900u, 0x0899B490u, 0x0899A924u});
    call(rt, ctx, 0x0897D534u, {0x08CF4624u, 0x08CA45F4u, 0x0899B204u, 0x0899B1C0u});

    static constexpr u32 names[6] = {0x08CA4650u, 0x08CA4644u, 0x08CA4630u, 0x08CA4620u, 0x08CA4610u, 0x08CA4600u};
    for (s32 index = 5; index >= 0; --index) {
        const u32 entry = 0x08C8C380u + static_cast<u32>(index) * 8u;
        const u32 copy = frame.at(static_cast<u32>(index) * 8u);
        const u32 low = word(rt, entry), high = word(rt, entry + 4u);
        put(rt, copy, low);
        put(rt, copy + 4u, high);
        give(ctx, entry);
        const u32 slot = 0x08CF4650u + static_cast<u32>(index) * 0x10u;
        call(rt, ctx, 0x08BF3490u, {slot, names[index], copy, 0x08CF4624u, low, high});
    }
}

// Sets the four halfwords at a0+0x120..+0x126 from a1, a2, a3, t0; a negative or unchanged value is skipped, a change sets
// bit 3 of the flags at +0xE4.
void func_0899AC9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    for (u32 index = 0u; index < 4u; ++index) {
        const s32 value = signed_of(argument(ctx, index + 1u));
        if (value < 0) continue;
        const u32 field = record + 0x120u + index * 2u;
        const s32 current = s16_at(rt, field);
        give(ctx, static_cast<u32>(current));
        if (value == current) continue;
        const u32 flags = word(rt, record + 0xE4u) | 8u;
        put16(rt, field, static_cast<u32>(value));
        put(rt, record + 0xE4u, flags);
        give(ctx, flags);
    }
}

// Constructor of the object in a0: a1-a3 go to the base constructor, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
void func_0899C884(Runtime &rt, AllegrexContext &ctx) {
    construct_linked_object_566(rt, ctx);
}

// The same constructor as 0x0899C884: a1-a3 go to the base, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
void func_0899C900(Runtime &rt, AllegrexContext &ctx) {
    construct_linked_object_566(rt, ctx);
}

} // namespace st_089946BC
} // namespace gt::game

GT_DECOMP(0x089946BCu, gt::game::st_089946BC::func_089946BC, gt::ReturnKind::Word);
GT_DECOMP(0x08994DC4u, gt::game::st_089946BC::func_08994DC4, gt::ReturnKind::Word);
GT_DECOMP(0x0899501Cu, gt::game::st_089946BC::func_0899501C, gt::ReturnKind::Word);
GT_DECOMP(0x08995794u, gt::game::st_089946BC::func_08995794, gt::ReturnKind::Word);
GT_DECOMP(0x089963ECu, gt::game::st_089946BC::func_089963EC, gt::ReturnKind::Word);
GT_DECOMP(0x089996B8u, gt::game::st_089946BC::func_089996B8, gt::ReturnKind::Float);
GT_DECOMP(0x089999CCu, gt::game::st_089946BC::func_089999CC, gt::ReturnKind::Word);
GT_DECOMP(0x0899A984u, gt::game::st_089946BC::func_0899A984, gt::ReturnKind::Word);
GT_DECOMP(0x0899AAD0u, gt::game::st_089946BC::func_0899AAD0, gt::ReturnKind::Word);
GT_DECOMP(0x0899AC9Cu, gt::game::st_089946BC::func_0899AC9C, gt::ReturnKind::Word);
GT_DECOMP(0x0899C884u, gt::game::st_089946BC::func_0899C884, gt::ReturnKind::Word);
GT_DECOMP(0x0899C900u, gt::game::st_089946BC::func_0899C900, gt::ReturnKind::Word);
