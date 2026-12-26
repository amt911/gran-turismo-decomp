// Structured rewrites of functions from 08C28418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C286C4 and returns the count.
GT_FUNCTION(0x08C2973Cu, func_08C2973C, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 first = func_08C287AC(game, self, key);
    const u32 last = func_08C295D0(game, self, key);
    u32 count = 0u;
    for (u32 node = first; node != last; ++count) node = func_08B5F100(game, node);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), last);
    func_08C286C4(game, self, first, last);
}

// Calls the getter held as a member pointer at +0x14/+0x18 of the first argument on the object `*second`, then calls the
// method at +0x24/+0x28 on what it returned, with a temporary holder built from the third argument.
GT_FUNCTION(0x08C29D7Cu, func_08C29D7C, Word, (Game &game, u32 self, u32 object_slot, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 getter_flags = word(game, self + 0x18u);
    const u32 object = word(game, object_slot);
    const u32 getter = word(game, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(getter_flags) >> 1);
    u32 getter_target = getter;
    if ((getter_flags & 1u) != 0u) getter_target = word(game, word(game, adjusted) + getter);
    const u32 result = call_pointer(game, getter_target, {adjusted, object, getter, getter_flags}).v0;

    const u32 method_flags = word(game, self + 0x28u);
    const u32 base = result + static_cast<u32>(signed_of(method_flags) >> 1);
    u32 method;
    if ((method_flags & 1u) != 0u) {
        const u32 offset = word(game, self + 0x24u);
        const u32 entry = word(game, base) + offset;
        method = word(game, entry);
    } else {
        method = word(game, self + 0x24u);
    }
    func_08BF7BE0(game, frame.at(0u), source);
    call_pointer(game, method, {base, frame.at(0u)});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Frees a tree of 0x18-byte nodes from the second argument: the child at +0xC (recursively), the members at +0x14 and
// +0x10 and the node itself, then the next node at +8. The first argument is only passed down.
GT_FUNCTION(0x08C2AE10u, func_08C2AE10, Void, (Game &game, u32 self, u32 node)) {
    Frame frame(game, 0x20u);
    while (node != 0u) {
        func_08C2AE10(game, self, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        gt_core_holder_destroy(game, node + 0x14u);
        func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        node = next;
    }
}

// Frees every 0xC-byte node of the circular list whose sentinel is the argument: the holder at +8, then the node.
GT_FUNCTION(0x08C2AF5Cu, func_08C2AF5C, Void, (Game &game, u32 sentinel)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, sentinel);
    while (node != sentinel) {
        const u32 next = word(game, node);
        gt_core_holder_destroy(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
    }
}

// Frees a tree of 0x24-byte nodes from the second argument: the child at +0xC (recursively), the string at +0x1C (unless
// it is the empty one), the member at +0x10 and the node itself, then the next node at +8.
GT_FUNCTION(0x08C2BA70u, func_08C2BA70, Void, (Game &game, u32 self, u32 node)) {
    Frame frame(game, 0x30u);
    while (node != 0u) {
        func_08C2BA70(game, self, word(game, node + 0xCu));
        const u32 characters = word(game, node + 0x1Cu);
        const u32 next = word(game, node + 8u);
        const u32 representation = characters - 0xCu;
        if (representation != 0x08D74FD0u) {
            const s32 uses_before = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (uses_before <= 0) func_08B8542C(game, representation);
        }
        func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        node = next;
    }
}

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C2BD64 and returns the count.
GT_FUNCTION(0x08C2BE98u, func_08C2BE98, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 first = func_08C2B064(game, self, key);
    const u32 last = func_08C2B09C(game, self, key);
    u32 count = 0u;
    for (u32 node = first; node != last; ++count) node = func_08B5F100(game, node);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), last);
    func_08C2BD64(game, self, first, last);
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
GT_FUNCTION(0x08C2C2F0u, func_08C2C2F0, Void, (Game &game, u32 record, u32 count, u32 source)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        func_08A6972C(game, record, source);
        const u32 value = word(game, source + 4u);
        put(game, record + 4u, value);
        func_08A76ABC(game, record + 8u, source + 8u);
    }
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
GT_FUNCTION(0x08C2C3F0u, func_08C2C3F0, Void, (Game &game, u32 record, u32 count, u32 source)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        func_08A6972C(game, record, source);
        const u32 value = word(game, source + 4u);
        put(game, record + 4u, value);
        func_08A76ABC(game, record + 8u, source + 8u);
    }
}

// Erases the holder at `position` (second argument) from the vector whose end pointer is at +4 of the first argument:
// the later holders move down one place and the last is destroyed. Returns `position`.
GT_FUNCTION(0x08C2E0ACu, func_08C2E0AC, Void, (Game &game, u32 vector, u32 position)) {
    Frame frame(game, 0x20u);
    u32 source = position + 4u;
    u32 end = word(game, vector + 4u);
    if (source != end) {
        const s32 count = signed_of(end - source) >> 2;
        if (count > 0) {
            u32 target = position;
            for (s32 index = 0; index != count; ++index, source += 4u, target += 4u) {
                if (source != target) gt_core_holder_reset(game, target, word(game, source));
            }
            end = word(game, vector + 4u);
        }
    }
    end -= 4u;
    put(game, vector + 4u, end);
    gt_core_holder_destroy(game, end);
}

} // namespace gt::game
