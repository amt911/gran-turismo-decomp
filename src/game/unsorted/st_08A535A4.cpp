// Structured rewrites of functions from 08A535A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared body of the two identical constructors 0x08A582D0 and 0x08A58394.
static u32 construct_owner_holder_r236(Game &game, u32 self, u32 owner) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB7730u);
    func_08A52A98(game, self + 0x14u, owner);
    const u32 object = word(game, owner);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x120u, {object}).v0;
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A56018(game, block, 0u, answer, 0u, 0u);
    put(game, frame.at(0u), block);
    result = gt_core_holder_copy_2(game, self + 0x18u, frame.at(0u));
    put(game, self + 0x1Cu, 0u);
    return result;
}

// Returns *(self+0x54) unchanged when it is not negative. Otherwise builds a value from
// (key, third, count, extra), wraps it in a 0x18-byte node (vtable 0x08CD1F48) and inserts it into
// the map at self+0x38 under `key`, or copies its payload into the entry already there.
GT_FUNCTION(0x08A535A4u, func_08A535A4, Void, (Game &game, u32 self, u32 key, u32 third, u32 count, u32 extra)) {
    Frame frame(game, 0x60u);
    const u32 flag = word(game, self + 0x54u);
    if (signed_of(flag) >= 0) return;
    const u32 value = frame.at(0x10u);
    const u32 handle = frame.at(0x14u);
    func_08A52A98(game, value, third);
    if (signed_of(count) >= 0) {
        const u32 block = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, block, value, count);
        put(game, frame.at(8u), block);
        func_08A52AB0(game, frame.at(0xCu), frame.at(8u));
        if (value != frame.at(0xCu))
            gt_core_holder_reset(game, value, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    func_08A5B828(game, node);
    put(game, node, 0x08CD1F48u);
    func_08A52A98(game, node + 0xCu, value);
    put(game, node + 0x10u, extra);
    put(game, node + 0x14u, 0xFFFFFFFFu);
    const u32 map = self + 0x38u;
    const u32 map_end = self + 0x3Cu;
    put(game, frame.at(4u), node);
    gt_core_holder_copy_2(game, handle, frame.at(4u));
    const u32 entry = func_08C1D288(game, map, key);
    const u32 holder = word(game, handle);
    if (map_end != entry) {
        const u32 slot = entry + 0x14u;
        const u32 copy = frame.at(0x18u);
        func_08A590CC(game, copy, slot);
        const u32 target = word(game, handle);
        u32 source = word(game, copy);
        if (target == 0u) {
            gt_core_null_object_check(game);
            source = word(game, copy);
        }
        if (source == 0u) gt_core_null_object_check(game);
        const u32 payload = word(game, source + 0x14u);
        put(game, target + 0x14u, payload);
        if (slot != handle) gt_core_holder_reset(game, slot, word(game, handle));
        gt_core_holder_destroy(game, copy);
    } else {
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 payload = word(game, map + 0x14u);
        put(game, holder + 0x14u, payload);
        const u32 lower = func_08C1D250(game, map, key);
        u32 result = lower;
        bool missing = map_end == lower;
        if (!missing) {
            const u32 found = word(game, lower + 0x10u);
            missing = word(game, key) < found;
        }
        if (missing) {
            const u32 empty = frame.at(0u);
            const u32 inserted = frame.at(0x1Cu);
            const u32 text = frame.at(0x20u);
            gt_core_holder_copy_2(game, empty, 0x08CF6ED8u);
            func_08A6972C(game, inserted, key);
            func_08A590CC(game, text, empty);
            result = func_08C1D530(game, map, lower, inserted);
            gt_core_holder_destroy(game, text);
            func_08A69D68(game, inserted);
            gt_core_holder_destroy(game, empty);
        }
        const u32 slot = result + 0x14u;
        if (slot != handle) gt_core_holder_reset(game, slot, word(game, handle));
    }
    gt_core_holder_destroy(game, handle);
    gt_core_holder_destroy(game, value);
}

// Constructor (self, owner): sets the vtable 0x08CB7730, initialises the member at +0x14 with `owner`, stores the result of the
// owner's virtual +0x120 in a 0x18-byte block built by 0x08A56018 and holds it through 0x08A5BAB8 at self+0x18.
GT_FUNCTION(0x08A582D0u, func_08A582D0, Word, (Game &game, u32 self, u32 owner)) {
    return construct_owner_holder_r236(game, self, owner);
}

// Constructor variant (self, owner), identical to 08A582D0: vtable 0x08CB7730, member +0x14, and the owner's virtual +0x120
// answer wrapped in a 0x18-byte block held at self+0x18 with self+0x1C cleared.
GT_FUNCTION(0x08A58394u, func_08A58394, Void, (Game &game, u32 self, u32 owner)) {
    construct_owner_holder_r236(game, self, owner);
}

// Deleting destructor of self: vtable 0x08CCB980, pops the frames of the vector at +0x24 (virtual +0xC then +0x4 each),
// 0x08A72B94(self+0x3C), destroys the holders at +0x54 and +0x4C, empties the vector (0x08C1FBC4) and frees its storage,
// releases the weak reference at +0x1C, runs the base destructor 0x08A780B0 and frees self (0x5C bytes).
GT_FUNCTION(0x08A63B5Cu, func_08A63B5C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCB980u);
    const u32 vector = self + 0x24u;
    while (signed_of(word(game, vector + 4u) - word(game, self + 0x24u)) >> 2 != 0) {
        const u32 object = word(game, word(game, vector + 4u) - 4u);
        call_virtual(game, object, 0xCu, {object, self});
        call_virtual(game, object, 4u, {object});
        put(game, vector + 4u, word(game, vector + 4u) - 4u);
    }
    func_08A72B94(game, word(game, self + 0x3Cu));
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, self + 0x4Cu);
    func_08C1FBC4(game, word(game, self + 0x24u), word(game, vector + 4u));
    const u32 data = word(game, self + 0x24u);
    if (data != 0u) func_08A5BC54(game, data);
    const u32 weak = word(game, self + 0x1Cu);
    if (weak != 0u) gt_core_object_release_weak(game, weak);
    func_08A780B0(game, self);
    func_08A5BC54(game, self);
}

// Builds a description string in a local stream: fixed labels, 0x08A5D454(object) and the word at +4 of the object at
// +0x14, then 0x08B88F44(out, stream) writes it to `out`. Releases the temporary string and frees it when
// 0x08B60804(header - 4, -1) answers <= 0 via 0x08B8542C(inner, sp). Arguments: out, object. Returns out.
GT_FUNCTION(0x08A7531Cu, func_08A7531C, Word, (Game &game, u32 out, u32 object)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 local = frame.at(4u);
    func_08AAB5DC(game, local);
    func_08AABA8C(game, local, 0x08CB0D5Cu);
    const u32 name = func_08A5D454(game, object);
    const u32 named = func_08AABA8C(game, local, name);
    func_08AABA8C(game, named, 0x08CB0D70u);
    u32 stream = func_08AABA8C(game, local, 0x08CB0D74u);
    const u32 field = word(game, word(game, object + 0x14u) + 4u);
    stream = func_08AABA8C(game, stream, field);
    func_08AABA8C(game, stream, 0x08CB0D78u);
    const u32 finished = func_08AAB540(game, local);
    func_08B88F44(game, out, finished);
    const u32 header = word(game, local);
    const u32 inner = header - 0xCu;
    if (inner != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, header - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, inner);
    }
    return out;
}

} // namespace gt::game
