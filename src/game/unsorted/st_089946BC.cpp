// Structured rewrites of functions from 089946BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089946BC {

using namespace gt::game::structured;

namespace {

} // namespace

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

} // namespace st_089946BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089946BC;

// The shared body of 0x0899C884 and 0x0899C900: base constructor, vtable, weak-retained object at +0x20, then the members at +0x24 and +0x28.
static u32 construct_linked_object_566(Game &game, u32 self, u32 a1, u32 target, u32 source, u32 last_source) {
    {
        Frame frame(game, 0x20u);
        func_089B9EA4(game, self, a1);
        put(game, self, 0x08CBCAB0u);
        put(game, self + 0x20u, target);
        if (target != 0u) gt_core_object_retain_weak(game, target);
        func_08A76ABC(game, self + 0x24u, source);
    }
    return func_08A983E8(game, self + 0x28u, last_source);
}

// Constructor of the object in a0: base constructor, its two vtables, then the members at +0x118 and +0x11C from 0x08CF6ED8.
GT_FUNCTION(0x089946BCu, func_089946BC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08A02B98(game, self);
        put(game, self, 0x08CC8EC0u);
        put(game, self + 0x38u, 0x08CC9118u);
        func_08A0EB5C(game, self + 0x118u, 0x08CF6ED8u);
    }
    func_08A0EB5C(game, self + 0x11Cu, 0x08CF6ED8u);
}

// Destructor of the object in a0: its two vtables, the holders at +0x11C and +0x118, then the base destructor.
GT_FUNCTION(0x08994DC4u, func_08994DC4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC8EC0u);
        put(game, self + 0x38u, 0x08CC9118u);
        gt_core_holder_destroy(game, self + 0x11Cu);
        gt_core_holder_destroy(game, self + 0x118u);
    }
    return func_08A0298C(game, self);
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the words at +0x120..+0x128 cleared.
GT_FUNCTION(0x0899501Cu, func_0899501C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089946BC(game, self);
    put(game, self, 0x08CC9AE8u);
    put(game, self + 0x38u, 0x08CC9D40u);
    put(game, self + 0x128u, 0u);
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    return 0x08CC9AE8u;
}

// Sets up the object in a0: passes a temporary string (0x08CA4294) to its virtual +0x108, replaces the weak-held object at +0x38
// with the one from 0x08994488, and registers two callback pairs.
GT_FUNCTION(0x08995794u, func_08995794, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 string = frame.at(0x4u);
    const u32 vtable = word(game, self);
    const u32 method = word(game, vtable + 0x108u);
    func_08B85EB8(game, string, 0x08CA4294u, frame.at(0x1u));
    call_address(game, method, {self, string});

    // Release the temporary: its reference-counted header sits 0xC bytes before the text.
    const u32 text = word(game, string);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 count = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (count <= 0) func_08B8542C(game, header);
    }

    const u32 fresh = func_08994488(game);
    if (fresh != 0u) gt_core_object_retain_weak(game, fresh);
    const u32 old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, fresh);

    func_08B878E8(game, self, 0x08CA42A4u, 0x089955D4u, 0x089955D4u);
    return func_08B878E8(game, self, 0x08CA423Cu, 0x089954A0u, 0x089954A0u);
}

// Waits until 0x0899639C(a0) returns 2, running 0x08B1A844 and 0x089C4558(1) between polls.
GT_FUNCTION(0x089963ECu, func_089963EC, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    while ((result = func_0899639C(game, object)) != 2u) {
        func_08B1A844(game);
        func_089C4558(game, 1u);
    }
    return result;
}

// Returns the float at +0x18 of what 0x089952D8 gives for the word at a0+0x124, or 0 when the word or that result is null.
GT_FUNCTION(0x089996B8u, func_089996B8, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = word(game, self + 0x124u);
    if (handle == 0u || func_089952D8(game, handle) == 0u) {
        return 0.0f;
    }
    const u32 entry = func_089952D8(game, word(game, self + 0x124u));
    return float_at(game, entry + 0x18u);
}

// Under the lock at 0x08CF45FC, returns the node at a0+0x138 if it exists and its word +4 is set, else 0.
GT_FUNCTION(0x089999CCu, func_089999CC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF45FCu);
    const u32 node = word(game, self + 0x138u);
    const u32 found = node != 0u && word(game, node + 4u) != 0u ? node : 0u;
    gt_libc_page_heap_heap_unlock(game, 0x08CF45FCu);
    return found;
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the six halfwords at +0x120..+0x12A cleared.
GT_FUNCTION(0x0899A984u, func_0899A984, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089946BC(game, self);
    put(game, self, 0x08CC9138u);
    put(game, self + 0x38u, 0x08CC9390u);
    put16(game, self + 0x12Au, 0u);
    put16(game, self + 0x120u, 0u);
    put16(game, self + 0x122u, 0u);
    put16(game, self + 0x124u, 0u);
    put16(game, self + 0x126u, 0u);
    put16(game, self + 0x128u, 0u);
    return 0x08CC9138u;
}

// Static initialiser (a0 = 1, a1 = 0xFFFF): sets up two static objects and registers six named values, copied from the
// 8-byte entries at 0x08C8C380, last entry first.
GT_FUNCTION(0x0899AAD0u, func_0899AAD0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    if (a0 != 1u) {
        return 1u;
    }
    if (a1 != 0xFFFFu) {
        return 0xFFFFu;
    }
    Frame frame(game, 0x40u);
    func_08A92114(game, 0x08CF4634u, 0x08CA45F4u, 0x130u, 0x0899A900u, 0x0899B490u, 0x0899A924u);
    result = func_0897D534(game, 0x08CF4624u, 0x08CA45F4u, 0x0899B204u, 0x0899B1C0u);

    static constexpr u32 names[6] = {0x08CA4650u, 0x08CA4644u, 0x08CA4630u, 0x08CA4620u, 0x08CA4610u, 0x08CA4600u};
    for (s32 index = 5; index >= 0; --index) {
        const u32 entry = 0x08C8C380u + static_cast<u32>(index) * 8u;
        const u32 copy = frame.at(static_cast<u32>(index) * 8u);
        const u32 low = word(game, entry), high = word(game, entry + 4u);
        put(game, copy, low);
        put(game, copy + 4u, high);
        const u32 slot = 0x08CF4650u + static_cast<u32>(index) * 0x10u;
        result = func_08BF3490(game, slot, names[index], copy);
    }
    return result;
}

// Constructor of the object in a0: a1-a3 go to the base constructor, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
GT_FUNCTION(0x0899C884u, func_0899C884, Word, (Game &game, u32 self, u32 a1, u32 target, u32 source, u32 last_source)) {
    return construct_linked_object_566(game, self, a1, target, source, last_source);
}

// The same constructor as 0x0899C884: a1-a3 go to the base, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
GT_FUNCTION(0x0899C900u, func_0899C900, Void, (Game &game, u32 self, u32 a1, u32 target, u32 source, u32 last_source)) {
    construct_linked_object_566(game, self, a1, target, source, last_source);
}

} // namespace gt::game

GT_DECOMP(0x0899AC9Cu, gt::game::st_089946BC::func_0899AC9C, gt::ReturnKind::Word);
