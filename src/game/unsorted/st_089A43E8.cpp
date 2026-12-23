// Structured rewrites of functions from 089A43E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A43E8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `data` (header 0xC bytes before, count at data - 4) unless it is the shared empty one.
static void release_string_065(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Returns the word at `offset` of the object in a0, read while holding the lock at 0x08CF4994.
static void locked_field_065(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {0x08CF4994u});
    const u32 value = word(rt, object + offset);
    call(rt, ctx, guest::heap_unlock, {0x08CF4994u});
    give(ctx, value);
}

// One step of the owner's sub-state (+0x1C) on the child at `child_offset`: starts it (virtual +0x1B0) once, then
// tells whether the sub-state is 1 and the child (if any) has flag 0x40000 of +0x60 clear.
static bool child_done_065(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 child_offset) {
    if (word(rt, owner + 0x1Cu) == 0u) {
        const u32 child = word(rt, owner + child_offset);
        put(rt, owner + 0x1Cu, 1u);
        if (child != 0u) call_virtual(rt, ctx, child, 0x1B0u, {child});
    }
    if (word(rt, owner + 0x1Cu) != 1u) return false;
    const u32 child = word(rt, owner + child_offset);
    return child == 0u || (word(rt, child + 0x60u) & 0x40000u) == 0u;
}

} // namespace

// When a2 > 0: asks the item held at *a3 (virtual +0xC) for a string, looks it up with the object 0x089A354C gives,
// wraps the answer in a new bool object and stores that in the holder a0.
void func_089A43E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 text = frame.at(0x4u);
    const u32 source = frame.at(0x8u);
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x089A354Cu, {source, argument(ctx, 1)});
    const u32 unit = word(rt, source);
    if (unit == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 item = word(rt, holder);
    if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4BF4u});
    call_virtual(rt, ctx, item, 0xCu, {text, item});
    const u32 found = call(rt, ctx, 0x089A32C4u, {unit, text});
    call(rt, ctx, guest::new_bool_object, {result, found});
    const u32 object = word(rt, result);
    if (owner != result) call(rt, ctx, guest::holder_reset, {owner, object});
    call(rt, ctx, guest::holder_destroy, {result});
    release_string_065(rt, ctx, word(rt, text), frame.at(0x0u));
    call(rt, ctx, guest::holder_destroy, {source});
}

// When a2 > 0: takes a string from the first argument object (*a3, virtual +0xC), looks it up in the unit made from a1,
// and stores in the holder a0 an object built from the result (0x08A44D9C) or, when there is none, from 0x08CF6ED8.
void func_089A44F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4BF4u});
    const u32 text = frame.at(0x10u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 unit_holder = frame.at(0xCu);
    call(rt, ctx, 0x089A354Cu, {unit_holder, source});
    const u32 unit = word(rt, unit_holder);
    if (unit == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 kind = frame.at(0x1u);
    const u32 detail = frame.at(0x14u);
    const u32 found = call(rt, ctx, 0x089A3348u, {unit, text, kind, detail});
    call(rt, ctx, guest::holder_destroy, {unit_holder});
    const u32 detail_value = word(rt, detail);
    u32 made;
    if (found == 0u) {
        made = frame.at(0x8u);
        call(rt, ctx, 0x08A44960u, {made, 0x08CF6ED8u, detail_value});
    } else {
        made = frame.at(0x4u);
        call(rt, ctx, 0x08A44D9Cu, {made, found, detail_value, u8_at(rt, kind)});
    }
    if (out != made) call(rt, ctx, guest::holder_reset, {out, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    release_string_065(rt, ctx, word(rt, text), frame.at(0x0u));
}

// Stores the shared value *a2 (weak reference) under the string key a1 in the map at a0 + 0x154, inserting the key
// if it is missing; a key that already holds a live value is left alone.
void func_089A4EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value_at = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 given_value = word(rt, value_at);
    if (given_value == 0u) {
        give(ctx, given_value);
        return;
    }
    const u32 map = owner + 0x154u;
    const u32 found = call(rt, ctx, 0x08BF6204u, {map, key});
    const u32 end = owner + 0x158u;
    u32 slot;
    if (found != end) {
        slot = found + 0x14u;
        const u32 held = word(rt, slot);
        if (held != 0u) {
            const u32 uses = word(rt, held + 4u);
            if (uses != 0u) {
                give(ctx, uses);
                return;
            }
        }
    } else {
        u32 node = call(rt, ctx, 0x08BF6164u, {map, key});
        bool insert = node == end;
        if (!insert) {
            const u32 text = word(rt, key);
            const u32 length = word(rt, text - 0xCu);
            const u32 node_text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, node_text - 0xCu);
            const u32 shorter = node_length < length ? node_length : length;
            s32 order = signed_of(length - node_length);
            const u32 compared = call(rt, ctx, guest::memcmp, {text, word(rt, node + 0x10u), shorter});
            if (compared != 0u) order = signed_of(compared);
            insert = order < 0;
        }
        if (insert) {
            const u32 entry = frame.at(0xCu);  // {key string, weak pointer}
            call(rt, ctx, 0x08B88F44u, {entry, key});
            put(rt, entry + 4u, 0u);
            node = call(rt, ctx, 0x08BF70B4u, {map, node, entry});
            const u32 pending = word(rt, entry + 4u);
            if (pending != 0u) call(rt, ctx, guest::object_release_weak, {pending});
            release_string_065(rt, ctx, word(rt, entry), frame.at(0x0u));
        }
        slot = node + 0x14u;
    }
    const u32 value = word(rt, value_at);
    give(ctx, value);
    if (value != 0u) call(rt, ctx, guest::object_retain_weak, {value});
    const u32 old = word(rt, slot);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, slot, value);
}

// When *a2 is set and the map at a0 + 0x16C passes the 0x08BF63A8 check: finds the string key a1 (inserting a default
// record if missing) and assigns *a2 to the holder at +0x14 of the record.
void func_089A54A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 wanted = word(rt, output);
    if (wanted == 0u) {
        give(ctx, wanted);
        return;
    }
    const u32 map = self + 0x16Cu;
    const u32 first = call(rt, ctx, 0x08BF63A8u, {map});
    const u32 end = self + 0x170u;
    if (first != end) return;
    u32 record = call(rt, ctx, 0x08BF6308u, {map, key});
    bool insert = record == end;
    if (!insert) {
        const u32 text = word(rt, key);
        const u32 length = word(rt, text - 0xCu);
        const u32 record_text = word(rt, record + 0x10u);
        const u32 record_length = word(rt, record_text - 0xCu);
        const u32 shorter = record_length < length ? record_length : length;
        s32 order = signed_of(length - record_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {text, word(rt, record + 0x10u), shorter});
        if (compared != 0u) order = signed_of(compared);
        insert = order < 0;
    }
    if (insert) {
        const u32 fallback = frame.at(0x4u);
        const u32 entry = frame.at(0x10u);  // {key string, holder}
        const u32 built = frame.at(0x14u);
        call(rt, ctx, guest::holder_copy_2, {fallback, 0x08CF6ED8u});
        call(rt, ctx, 0x08B88F44u, {entry, key});
        call(rt, ctx, 0x089FE2F0u, {built, fallback});
        record = call(rt, ctx, 0x08BF76A8u, {map, record, entry});
        call(rt, ctx, guest::holder_destroy, {built});
        release_string_065(rt, ctx, word(rt, entry), frame.at(0x0u));
        call(rt, ctx, guest::holder_destroy, {fallback});
    }
    const u32 target = record + 0x14u;
    if (output != target) call(rt, ctx, guest::holder_reset, {target, word(rt, output)});
}

// Empties the tree at a0 + 0x16C: destroys the nodes from the root and resets the header.
void func_089A56E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0) + 0x16Cu;
    const u32 header = argument(ctx, 0) + 0x170u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08BF7980u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, header);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, header);
    put(rt, tree + 8u, 0u);
}

// Constructor of the object in a0: base init, vtables, flags at +0x138, an empty list at +0x13C and two empty trees
// at +0x154 and +0x16C.
void func_089A5BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089A2528u, {object});
    put(rt, object, 0x08CBAD20u);
    put(rt, object + 0x38u, 0x08CBAF78u);
    put(rt, object + 0x120u, 0u);
    put(rt, object + 0x124u, 0u);
    give(ctx, 0x08CBAF78u);
    call(rt, ctx, 0x08B85EB8u, {object + 0x128u, 0x08CA4F10u, frame.at(0x0u)});

    const u32 empty_text = 0x08D74FDCu;
    u32 flags = word(rt, object + 0x138u);
    flags = with_bit_field(flags, 0u, 0u, 4u) | 0x10u;
    flags = with_bit_field(flags, 0u, 5u, 2u);
    put(rt, object + 0x138u, flags);
    put(rt, object + 0x130u, empty_text);
    const u32 list = object + 0x13Cu;
    put(rt, object + 0x12Cu, empty_text);
    put(rt, object + 0x134u, 0u);
    const u32 option = u8_at(rt, 0x08CF38F0u);
    put(rt, list, list);
    flags = with_bit_field(flags, option, 7u, 1u) | 0x100u;
    flags = with_bit_field(flags, 0u, 9u, 1u);
    put(rt, object + 0x138u, flags);
    put(rt, list + 4u, list);
    put(rt, object + 0x144u, 0u);
    put(rt, object + 0x148u, 0u);
    put(rt, object + 0x14Cu, 0u);
    give(ctx, 0x08CF0000u);
    call(rt, ctx, 0x089F09DCu, {object + 0x150u, 0x08CF6ED8u, option, list});

    const u32 first_tree = object + 0x154u;
    const u32 second_tree = object + 0x16Cu;
    const u32 first_header = object + 0x158u;
    const u32 second_header = object + 0x170u;
    put(rt, first_tree + 0x14u, 0u);
    put(rt, first_tree + 0x10u, first_header);
    put(rt, first_tree + 4u, 0u);
    put(rt, first_tree + 8u, 0u);
    put(rt, first_tree + 0xCu, first_header);
    put(rt, second_tree + 0x10u, second_header);
    put(rt, second_tree + 4u, 0u);
    put(rt, second_tree + 0x14u, 0u);
    put(rt, second_tree + 8u, 0u);
    put(rt, second_tree + 0xCu, second_header);
    const u32 state = word(rt, object + 0x110u) | 1u;
    put(rt, object + 0x110u, state);
    give(ctx, state);
    call(rt, ctx, 0x0896A824u, {object, 0u, first_header, second_header});
    const u32 options = word(rt, object + 0x60u) | 8u;
    put(rt, object + 0x60u, options);
    give(ctx, options);
}

// Returns the word at +0x18 of the object in a0, read under the lock at 0x08CF4994.
void func_089A6EA4(Runtime &rt, AllegrexContext &ctx) {
    locked_field_065(rt, ctx, 0x18u);
}

// Returns the word at +0x1C of the object in a0, read under the lock at 0x08CF4994.
void func_089A6F38(Runtime &rt, AllegrexContext &ctx) {
    locked_field_065(rt, ctx, 0x1Cu);
}

// Returns the word at +0x14 of the object in a0, read under the lock at 0x08CF4994.
void func_089A70D4(Runtime &rt, AllegrexContext &ctx) {
    locked_field_065(rt, ctx, 0x14u);
}

// Under the lock, advances the state (+0x18) of the owner a0 when the child being waited on (+0x20, then +0x24) is
// done, mirrors it to +0x38 and, unless it reached 3, calls 0x089A8978(a1, the object 0x089A717C gave).
void func_089A7414(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = call(rt, ctx, 0x089A717Cu, {owner, context});
        if (object == 0u) return;
        call(rt, ctx, guest::heap_lock, {0x08CF4994u});
        u32 state = word(rt, owner + 0x18u);
        if (state == 0u) {
            if (child_done_065(rt, ctx, owner, 0x20u)) {
                state = 1u;
                put(rt, owner + 0x18u, state);
                put(rt, owner + 0x1Cu, 0u);
            } else {
                state = word(rt, owner + 0x18u);
            }
        } else if (state == 2u) {
            if (child_done_065(rt, ctx, owner, 0x24u)) {
                state = 3u;
                put(rt, owner + 0x1Cu, 2u);
                put(rt, owner + 0x18u, state);
            } else {
                state = word(rt, owner + 0x18u);
            }
        }
        put(rt, owner + 0x38u, state);
        give(ctx, 3u);
        if (state != 3u) call(rt, ctx, 0x089A8978u, {context, object});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF4994u});
}

} // namespace st_089A43E8
} // namespace gt::game

GT_DECOMP(0x089A43E8u, gt::game::st_089A43E8::func_089A43E8, gt::ReturnKind::Word);
GT_DECOMP(0x089A44F0u, gt::game::st_089A43E8::func_089A44F0, gt::ReturnKind::Word);
GT_DECOMP(0x089A4EFCu, gt::game::st_089A43E8::func_089A4EFC, gt::ReturnKind::Word);
GT_DECOMP(0x089A54A0u, gt::game::st_089A43E8::func_089A54A0, gt::ReturnKind::Word);
GT_DECOMP(0x089A56E0u, gt::game::st_089A43E8::func_089A56E0, gt::ReturnKind::Word);
GT_DECOMP(0x089A5BCCu, gt::game::st_089A43E8::func_089A5BCC, gt::ReturnKind::Word);
GT_DECOMP(0x089A6EA4u, gt::game::st_089A43E8::func_089A6EA4, gt::ReturnKind::Word);
GT_DECOMP(0x089A6F38u, gt::game::st_089A43E8::func_089A6F38, gt::ReturnKind::Word);
GT_DECOMP(0x089A70D4u, gt::game::st_089A43E8::func_089A70D4, gt::ReturnKind::Word);
GT_DECOMP(0x089A7414u, gt::game::st_089A43E8::func_089A7414, gt::ReturnKind::Word);
