// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct StaticObjectShape {
    u32 vtable;
    u32 size;
    u32 initialiser;
    u32 guard;
    u32 object;
    u32 object_vtable;
};

u32 static_object_constructor(Game &game, u32 self, const StaticObjectShape &shape) {
    u32 result = 0u;
    func_0887E1E0(game, self);
    put(game, self, shape.vtable);
    const u32 block = static_cast<u32>(operator_new(game, shape.size));
    call_address(game, shape.initialiser, {block});
    put(game, self + 0xCu, block);
    result = 0x08D70000u;
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (shape.guard)))));
    if (flag == 0u) {
        const u32 built = static_cast<u32>(cxa_guard_acquire(game, shape.guard)); result = built;
        if (built != 0u) {
            put(game, shape.object, shape.object_vtable);
            result = static_cast<u32>(cxa_guard_release(game, shape.guard));
        }
    }
    put(game, self + 0x10u, shape.object);
    return result;
}

// lookup_key_in_tree(tree, index, key) and look_up_by_name(tree, index, key): the key is kept on the stack; end = tree + index * 8; for a non-null tree, found = LOOKUP(tree, end, &key) (lower_bound_by_name_3 / lower_bound_by_name_2);
// a result other than `end` whose first word passes gt_libc_strcmp(found[0], key) == 0 is the answer, else 0 (a null tree answers 0 too).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null tree (the `beqz` to 08C40CDC / 08C40BE8), a lookup that answers `end` (the `beq`) and gt_libc_strcmp answering non-zero (the final `beqz`): every compared call finds the entry (answer = the entry).
u32 lookup_in_tree(Game &game, u32 tree, u32 index, u32 key, u32 lookup) {
    GT_FRAME(0x20u);
    const u32 end = tree + (index << 3);
    put(game, frame.at(0u), key);
    u32 found = 0u;
    if (tree != 0u) {
        const u32 result = call_address(game, lookup, {tree, end, frame.at(0u)}).v0;
        if (result != end) {
            const u32 verdict = gt_libc_strcmp(game, word(game, result), word(game, frame.at(0u)));
            if (verdict == 0u) found = result;
        }
    }
    return found;
}

// CarParameter_set_rear_tire_category(this, value) and CarParameter_set_front_tire_category(this, value): find_entry_by_rank_and_value(this[0][0x4C0], K, value) answers a pair (v0, v1) (K = 0x1A / 0x19); unless both words are -1 the object at this[0] + this[0][8] * 0x180 + 0x38 is handed on
// to set_setup_value_by_kind(object, 0 when v0 == -1 else K, v0, v1) and the answer is 1; both words -1 give 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): find_entry_by_rank_and_value answering a pair whose first word is -1 (the `bne` not taken: value = 0 for the call) and the pair (-1, -1) (answer 0 without a call); every compared call has a first word other than -1.
u32 lookup_then_apply(Game &game, u32 self, u32 value, u32 kind) {
    GT_FRAME(0x10u);
    const u32 owner = word(game, self);
    const u64 pair = find_entry_by_rank_and_value(game, word(game, owner + 0x4C0u), kind, value);
    u32 result = kind;
    if (static_cast<u32>(pair) == 0xFFFFFFFFu) {
        result = 0u;
        if (static_cast<u32>(pair >> 32) == 0xFFFFFFFFu) {
            return 0u;
        }
    }
    const u32 current = word(game, self);
    const u32 slot = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (current + 8u)))));
    high_word_before(game, slot);
    const u32 object = current + (slot << 9) - (slot << 7) + 0x38u;
    set_setup_value_by_kind(game, object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    return 1u;
}

} // namespace

// func_088744FC(this): the shape above with vtable 0x08CBFA98, a 28-byte block (func_08874338), guard 0x08D753C8, object 0x08D753D0 (vtable 0x08CBFAC0). v0 as the last instructions leave it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): cxa_guard_acquire answering 0 (the `beqz` to 08874590, nothing built); the guard-set path is taken by some calls.
GT_FUNCTION(0x088744FCu, func_088744FC, Void, (Game &game, Ptr<Object_088738E8> self)) {
    GT_FRAME(0x10u);
    static_object_constructor(game, self, {methods_08CBFA98, 0x1Cu, 0x08874338u, &g_guarded_object_is_ready, &g_guarded_object_methods, methods_08CBFAC0});
}

// construct_node_with_overrides(this): the shape above with vtable 0x08CC1460, a 0x1980-byte block (reset_records_for_constructed_object), guard 0x08D75E38, object 0x08D75E40 (vtable 0x08CC14C0); then set_four_override_values(this, 0) as a tail call.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): cxa_guard_acquire answering 0 (the `beqz` to 088844B8, nothing built); the guard-set path is taken by some calls.
GT_FUNCTION(0x08884420u, construct_node_with_overrides, Void, (Game &game, Ptr<Object_0887E1B0> self)) {
    {
        GT_FRAME(0x20u);
        static_object_constructor(game, self, {methods_08CC1460, 0x1980u, 0x08884314u, &g_override_node_is_ready, &g_override_node, methods_08CC14C0});
    }
    set_four_override_values(game, pointer_cast<Object_088824F8>(self), 0u);
}

GT_FUNCTION(0x088A6494u, CarParameter_set_front_tire_category, Word, (Game &game, Ptr<Object_088A6494> self, u32 category)) {
    return lookup_then_apply(game, self, category, 0x19u);
}

GT_FUNCTION(0x088A6508u, CarParameter_set_rear_tire_category, Word, (Game &game, Ptr<Object_088A6494> self, u32 category)) {
    return lookup_then_apply(game, self, category, 0x1Au);
}

GT_FUNCTION(0x08C40B9Cu, look_up_by_name, Word, (Game &game, Ptr<Object_08AF92E8_2> tree, u32 count, u32 key)) {
    return lookup_in_tree(game, tree, count, key, 0x08C40B10u);
}

GT_FUNCTION(0x08C40C90u, lookup_key_in_tree, Word, (Game &game, u32 tree, u32 index, u32 key)) {
    return lookup_in_tree(game, tree, index, key, 0x08C40C04u);
}

} // namespace gt::game
