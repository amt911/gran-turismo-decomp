// Structured rewrites of functions from 0898D3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of an object (a0 = self): runs the base constructor, installs the vtables and embedded members, and
// finishes with the 0x0896A9C4 initialiser given a {256.0, 24.0} float pair in the frame.
GT_FUNCTION(0x0898D3DCu, func_0898D3DC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CBC030u);
    put(game, self + 0x38u, 0x08CBC26Cu);
    func_08984824(game, self + 0xF0u);
    func_089CC6C0(game, self + 0x1E0u);
    put(game, self + 0x1F4u, 0x08D74FDCu);
    put(game, self + 0x1E4u, 0u);
    put8(game, self + 0x1E8u, 0u);
    put8(game, self + 0x1E9u, 0u);
    put8(game, self + 0x1EAu, 0u);
    put8(game, self + 0x1EBu, 0u);
    put(game, self + 0x1ECu, 0u);
    put(game, self + 0x1F0u, 0u);
    put_float(game, frame.at(0x4u), 256.0f);
    put_float(game, frame.at(0x0u), 24.0f);
    func_0896A9C4(game, self, 0u, 0u, frame.at(0x4u), frame.at(0x0u));
}

// Looks up an object through the frame's smart pointer (0x0898E170), copies the two floats at object+0x170 into
// object+0x1EC, then destroys the pointer; the missing object is reported to 0x08A5BB7C.
GT_FUNCTION(0x0898E210u, MTextBoxFace_resetScale, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_0898E170(game, frame.at(0x0u), a1);
    const u32 object = word(game, frame.at(0x0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 base = object + 0x130u;
    const u32 first = word(game, base + 0x40u);
    const u32 second = word(game, base + 0x44u);
    put(game, base + 0xBCu, first);
    put(game, base + 0xC0u, second);
    return gt_core_holder_destroy(game, frame.at(0x0u));
}

// When a2 > 0, looks up an object through the frame's smart pointer (0x0898E170), hands it with a3 to 0x0898E268
// (reporting a null one to 0x08A5BB7C) and destroys the pointer.
GT_FUNCTION(0x0898E2F4u, func_0898E2F4, Void, (Game &game, u32, u32 a1, u32 count, u32 extra)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    func_0898E170(game, frame.at(0x0u), a1);
    const u32 object = word(game, frame.at(0x0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_0898E268(game, object, extra);
    gt_core_holder_destroy(game, frame.at(0x0u));
}

// Constructor of an object (a0 = self): builds the callback list in the frame, allocates a 0x38-byte object and
// attaches it to self, then registers five (name, callback) pairs on self's holder; returns self.
GT_FUNCTION(0x08991490u, func_08991490, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A69B3C(game, frame.at(0x0u), 0x08CA3F0Cu);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, frame.at(0x0u));
    put(game, frame.at(0x4u), object);
    func_08A76AB4(game, self, frame.at(0x4u));
    func_08A69D68(game, frame.at(0x0u));
    struct Pair {
        u32 name, callback;
    };
    static constexpr Pair pairs[] = {{0x08CA3F20u, 0x08A11E08u}, {0x08CA3F28u, 0x08A11E10u},
                                     {0x08CA3F2Cu, 0x08A11E18u}, {0x08CA3F34u, 0x08A11E20u},
                                     {0x08CA3F44u, 0x08A11E28u}};
    for (const Pair &pair : pairs) {
        const u32 holder = word(game, self);
        if (holder == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, holder, pair.name, pair.callback);
    }
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
GT_FUNCTION(0x08991B10u, func_08991B10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089FF16C(game, self);
    put(game, self, 0x08CCC310u);
    put(game, self + 0x38u, 0x08CCC4F0u);
    put(game, self + 0xA0u, 0u);
    put(game, self + 0x9Cu, 0u);
    return 0x08CCC310u;
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
GT_FUNCTION(0x08991B54u, func_08991B54, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089FF16C(game, self);
    put(game, self, 0x08CCC310u);
    put(game, self + 0x38u, 0x08CCC4F0u);
    put(game, self + 0xA0u, 0u);
    put(game, self + 0x9Cu, 0u);
}

// Destructor (a0 = self): sets the vtables 0x08CCC098 / 0x08CCC2F0, releases the weak references at +0x130 and
// +0x12C when set, then tail-calls 0x08A0DD40.
GT_FUNCTION(0x0899315Cu, func_0899315C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCC098u);
        put(game, self + 0x38u, 0x08CCC2F0u);
        const u32 first = word(game, self + 0x130u);
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = word(game, self + 0x12Cu);
        if (second != 0u) gt_core_object_release_weak(game, second);
    }
    return func_08A0DD40(game, self);
}

// Under the heap lock, returns the node at self+0x144 when it is set and its word at +4 is nonzero, else 0.
GT_FUNCTION(0x08993668u, func_08993668, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF442Cu);
    const u32 node = word(game, self + 0x144u);
    u32 result = 0u;
    if (node != 0u && word(game, node + 4u) != 0u) result = node;
    gt_libc_page_heap_heap_unlock(game, 0x08CF442Cu);
    return result;
}

// Destructor (a0 = self): sets the vtables 0x08CC89D0 / 0x08CC8C28, releases the weak reference at +0x144 when set,
// then tail-calls 0x08A0DD40.
GT_FUNCTION(0x08993F1Cu, func_08993F1C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x144u);
        put(game, self, 0x08CC89D0u);
        put(game, self + 0x38u, 0x08CC8C28u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_08A0DD40(game, self);
}

// Constructor (a0 = self): calls 0x08A02B98, sets the vtable word 0x08CC8EC0 at +0 and 0x08CC9118 at +0x38, then
// runs 0x08A0EB5C on self+0x118 and tail-calls it on self+0x11C, both with 0x08CF6ED8.
GT_FUNCTION(0x08994660u, func_08994660, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08A02B98(game, self);
        put(game, self, 0x08CC8EC0u);
        put(game, self + 0x38u, 0x08CC9118u);
        func_08A0EB5C(game, self + 0x118u, 0x08CF6ED8u);
    }
    func_08A0EB5C(game, self + 0x11Cu, 0x08CF6ED8u);
}

} // namespace gt::game
