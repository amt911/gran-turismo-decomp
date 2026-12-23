// Structured rewrites of functions from 08C28418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28418 {

using namespace gt::game::structured;

// Builds a 0x24-byte object for `owner` (second argument), copies into it the two words of `range` (third) and of `pair`
// (fourth), wraps it in a holder and hands that holder to the first argument.
void func_08C28418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 range = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 range_second = word(rt, range + 4u);
    const u32 range_first = word(rt, range);
    const u32 pair_first = word(rt, pair);
    const u32 pair_second = word(rt, pair + 4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, owner});
    put(rt, object, 0x08CD4180u);
    // The original tests for the empty range (0x08B867AC, 0) here, but stores the same two words either way.
    put(rt, object + 0x18u, range_second);
    put(rt, object + 0x14u, range_first);
    put(rt, object + 0x20u, pair_second);
    put(rt, object + 0x1Cu, pair_first);
    put(rt, frame.at(0u), object);
    give(ctx, range_second);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u), range_first, 0x08B84000u});
    call(rt, ctx, 0x08A7C5C8u, {self, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C286C4 and returns the count.
void func_08C2973C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = call(rt, ctx, 0x08C287ACu, {self, key});
    const u32 last = call(rt, ctx, 0x08C295D0u, {self, key});
    u32 count = 0u;
    for (u32 node = first; node != last; ++count) node = call(rt, ctx, 0x08B5F100u, {node});
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call(rt, ctx, 0x08C286C4u, {self, first, last});
    give(ctx, count);
}

// Takes the range that the two arguments select (its first and last node), counts its nodes, passes the range to
// 0x08C2BD64 and returns the count.
void func_08C2BE98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = call(rt, ctx, 0x08C2B064u, {self, key});
    const u32 last = call(rt, ctx, 0x08C2B09Cu, {self, key});
    u32 count = 0u;
    for (u32 node = first; node != last; ++count) node = call(rt, ctx, 0x08B5F100u, {node});
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call(rt, ctx, 0x08C2BD64u, {self, first, last});
    give(ctx, count);
}

// Calls the getter held as a member pointer at +0x14/+0x18 of the first argument on the object `*second`, then calls the
// method at +0x24/+0x28 on what it returned, with a temporary holder built from the third argument.
void func_08C29D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object_slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 getter_flags = word(rt, self + 0x18u);
    const u32 object = word(rt, object_slot);
    const u32 getter = word(rt, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(getter_flags) >> 1);
    u32 getter_target = getter;
    if ((getter_flags & 1u) != 0u) getter_target = word(rt, word(rt, adjusted) + getter);
    const u32 result = call_pointer(rt, ctx, getter_target, {adjusted, object, getter, getter_flags});

    const u32 method_flags = word(rt, self + 0x28u);
    const u32 base = result + static_cast<u32>(signed_of(method_flags) >> 1);
    u32 method;
    if ((method_flags & 1u) != 0u) {
        const u32 offset = word(rt, self + 0x24u);
        const u32 entry = word(rt, base) + offset;
        method = word(rt, entry);
        give(ctx, entry);
    } else {
        method = word(rt, self + 0x24u);
        give(ctx, 0u);
    }
    call(rt, ctx, 0x08BF7BE0u, {frame.at(0u), source});
    call_pointer(rt, ctx, method, {base, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Frees a tree of 0x18-byte nodes from the second argument: the child at +0xC (recursively), the members at +0x14 and
// +0x10 and the node itself, then the next node at +8. The first argument is only passed down.
void func_08C2AE10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    while (node != 0u) {
        call(rt, ctx, 0x08C2AE10u, {self, word(rt, node + 0xCu)});
        const u32 next = word(rt, node + 8u);
        call(rt, ctx, guest::holder_destroy, {node + 0x14u});
        call(rt, ctx, 0x08A69D68u, {node + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        node = next;
    }
}

// Frees every 0xC-byte node of the circular list whose sentinel is the argument: the holder at +8, then the node.
void func_08C2AF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        const u32 next = word(rt, node);
        call(rt, ctx, guest::holder_destroy, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}

// Frees a tree of 0x24-byte nodes from the second argument: the child at +0xC (recursively), the string at +0x1C (unless
// it is the empty one), the member at +0x10 and the node itself, then the next node at +8.
void func_08C2BA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    while (node != 0u) {
        call(rt, ctx, 0x08C2BA70u, {self, word(rt, node + 0xCu)});
        const u32 characters = word(rt, node + 0x1Cu);
        const u32 next = word(rt, node + 8u);
        const u32 representation = characters - 0xCu;
        give(ctx, characters);
        if (representation != 0x08D74FD0u) {
            const s32 uses_before = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
            if (uses_before <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
        }
        call(rt, ctx, 0x08A69D68u, {node + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {node, 0x24u, 4u});
        node = next;
    }
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
void func_08C2C2F0(Runtime &rt, AllegrexContext &ctx) {
    u32 record = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        call(rt, ctx, 0x08A6972Cu, {record, source});
        const u32 value = word(rt, source + 4u);
        put(rt, record + 4u, value);
        give(ctx, value);
        call(rt, ctx, 0x08A76ABCu, {record + 8u, source + 8u});
    }
}

// Constructs `count` (second argument) 12-byte records from the first argument on, each a copy of the one record at the
// third argument.
void func_08C2C3F0(Runtime &rt, AllegrexContext &ctx) {
    u32 record = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != count; ++index, record += 0xCu) {
        if (record == 0u) continue;
        call(rt, ctx, 0x08A6972Cu, {record, source});
        const u32 value = word(rt, source + 4u);
        put(rt, record + 4u, value);
        give(ctx, value);
        call(rt, ctx, 0x08A76ABCu, {record + 8u, source + 8u});
    }
}

// Erases the holder at `position` (second argument) from the vector whose end pointer is at +4 of the first argument:
// the later holders move down one place and the last is destroyed. Returns `position`.
void func_08C2E0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 source = position + 4u;
    u32 end = word(rt, vector + 4u);
    if (source != end) {
        const s32 count = signed_of(end - source) >> 2;
        if (count > 0) {
            u32 target = position;
            for (s32 index = 0; index != count; ++index, source += 4u, target += 4u) {
                if (source != target) call(rt, ctx, guest::holder_reset, {target, word(rt, source)});
            }
            end = word(rt, vector + 4u);
        }
    }
    end -= 4u;
    put(rt, vector + 4u, end);
    call(rt, ctx, guest::holder_destroy, {end});
    give(ctx, position);
}

// Copies the two holders (second and third arguments) to the stack, asks the object at +4 of the first argument (virtual
// +0xCC, mode 2) to fill a third holder and returns what virtual +0x30 of its object answers.
void func_08C2E1DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_source = argument(ctx, 1);
    const u32 second_source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 produced = frame.at(0u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A76AA0u, {first});
    call(rt, ctx, 0x08A76AA0u, {second});
    if (first != first_source) call(rt, ctx, guest::holder_reset, {first, word(rt, first_source)});
    if (second != second_source) call(rt, ctx, guest::holder_reset, {second, word(rt, second_source)});
    call(rt, ctx, 0x08A76AA0u, {produced});
    const u32 object = word(rt, self + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
    call_virtual(rt, ctx, object, 0xCCu, {object, produced, 2u, first});
    const u32 made = word(rt, produced);
    if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
    const u32 result = call_virtual(rt, ctx, made, 0x30u, {made});
    call(rt, ctx, guest::holder_destroy, {produced});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
    give(ctx, result);
}

// Heap sift of holders: in `array` of `length`, moves the hole at index `start` down to a leaf, taking the child the
// comparator object (fifth argument, virtual +8) picks, then 0x08C2EA68 pushes a copy of `value` up from there.
void func_08C2EB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 comparator = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    u32 hole = start;
    u32 right = start * 2u + 2u;
    while (signed_of(right) < signed_of(length)) {
        const u32 left = right - 1u;
        u32 child_slot = array + left * 4u;
        const u32 right_slot = array + right * 4u;
        u32 child = right;
        if (call_virtual(rt, ctx, comparator, 8u, {comparator, right_slot, child_slot}) != 0u) {
            child = left;
        } else {
            child_slot = right_slot;
        }
        const u32 hole_slot = array + hole * 4u;
        hole = child;
        if (hole_slot != child_slot) call(rt, ctx, guest::holder_reset, {hole_slot, word(rt, child_slot)});
        right = child * 2u + 2u;
    }
    if (length == right) {
        const u32 left = right - 1u;
        const u32 left_slot = array + left * 4u;
        const u32 hole_slot = array + hole * 4u;
        if (hole_slot != left_slot) call(rt, ctx, guest::holder_reset, {hole_slot, word(rt, left_slot)});
        hole = left;
    }
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), value});
    call(rt, ctx, 0x08C2EA68u, {array, hole, start, frame.at(0u), comparator});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08C28418
} // namespace gt::game

GT_DECOMP(0x08C28418u, gt::game::st_08C28418::func_08C28418, gt::ReturnKind::Word);
GT_DECOMP(0x08C2973Cu, gt::game::st_08C28418::func_08C2973C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2BE98u, gt::game::st_08C28418::func_08C2BE98, gt::ReturnKind::Word);
GT_DECOMP(0x08C29D7Cu, gt::game::st_08C28418::func_08C29D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2AE10u, gt::game::st_08C28418::func_08C2AE10, gt::ReturnKind::Word);
GT_DECOMP(0x08C2AF5Cu, gt::game::st_08C28418::func_08C2AF5C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2BA70u, gt::game::st_08C28418::func_08C2BA70, gt::ReturnKind::Word);
GT_DECOMP(0x08C2C2F0u, gt::game::st_08C28418::func_08C2C2F0, gt::ReturnKind::Word);
GT_DECOMP(0x08C2C3F0u, gt::game::st_08C28418::func_08C2C3F0, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E0ACu, gt::game::st_08C28418::func_08C2E0AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E1DCu, gt::game::st_08C28418::func_08C2E1DC, gt::ReturnKind::Word);
GT_DECOMP(0x08C2EB94u, gt::game::st_08C28418::func_08C2EB94, gt::ReturnKind::Word);
