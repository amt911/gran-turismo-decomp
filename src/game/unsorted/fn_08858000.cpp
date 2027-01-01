// Functions from 08858000 on, in address order.
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// set_car_from_arguments(out, key, count, list): s5 = 0, or with count >= 2 the virtual slot 0x30 of list[1] (null: gt_core_null_object_check(D_08C9E14C (0x08C9E14C)) first) answers it. The holder sp[0xC] = mCarParameter_holder_from(sp + 0xC, key) (null: gt_core_null_object_check(D_08C9E188 (0x08C9E188)) first) is given to reset_car_parameter(sp[0xC], s5) and destroyed. With count <= 0 that is all (v0 = the destroy call's).
// Otherwise o = list[0]: null gives *out = adhoc_new_bool_object(sp + 8, 0) (assigned with gt_core_holder_reset unless it is out, destroyed); else when gt_game_isInstanceOf(o, mCarThin_the_class()) answers zero MCarParameter_setCarCode(out, key, count, list) ends, and otherwise t = mCarThin_holder_from(sp + 0x10, list), s1 = func_08854678(mCarParameter_holder_from(sp + 4, key)'s object (null: D_08C9E188 first)) with sp + 4 destroyed,
// set_car_code(s1, _, sp[0x10][0x18], sp[0x10][0x1C]) (null: gt_core_null_object_check(D_08C9E548 (0x08C9E548)) first) and CarParameter_set_color(s1, halfword sp[0x10][0x20]), then *out = adhoc_new_bool_object(sp, 1) (assigned unless it is out) and sp and sp + 0x10 are destroyed. v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (!(signed_of(count) < 2)) {`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});`; `if (first == 0u) {`; `if (out != made) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, made)});`; `if (call_set(rt, ctx, 0x08A76F20u, {first, scene}) == 0u) {`; `const u32 record = frame.at(0x10u), temporary = frame.at(4u);`; `if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E548u});`
GT_FUNCTION(0x08858090u, set_car_from_arguments, Void, (Game &game, u32 out, Ptr<Object_0881BF5C_2> key, u32 count, Ptr<Object_08855990_3> list)) {
    GT_FRAME(0x40u);
    u32 named = 0u;  // s5
    if (!(signed_of(count) < 2)) {
        const Ptr<Object_08858090_object> object = list->f4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        named = call_pointer(game, object->method_table->f30, {object}).v0;
    }
    GT_LOCAL(u32, holder, 0xCu);
    mCarParameter_holder_from(game, &holder, key);
    u32 object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    reset_car_parameter(game, object, named);
    gt_core_holder_destroy(game, &holder);
    if (signed_of(count) <= 0) return;
    const u32 first = list->car_code;
    if (first == 0u) {
        GT_LOCAL(u32, made, 8u);
        adhoc_new_bool_object(game, address_of(made), 0u);
        if (out != address_of(made)) (void)gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return;
    }
    const u32 scene = mCarThin_the_class(game);
    if (gt_game_isInstanceOf(game, first, scene) == 0u) {
        MCarParameter_setCarCode(game, out, key, count, list);
        return;
    }
    GT_LOCAL(u32, record, 0x10u);
    GT_LOCAL(u32, temporary, 4u);
    mCarThin_holder_from(game, &record, list);
    mCarParameter_holder_from(game, &temporary, key);
    object = temporary;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 target = func_08854678(game, object);
    gt_core_holder_destroy(game, &temporary);  // s1 = target is the delay slot's
    u32 source = record;
    if (source == 0u) (void)gt_core_null_object_check(game);
    set_car_code(game, target, 0u, Ptr<Object_08858090_source>(source)->f18, Ptr<Object_08858090_source>(source)->f1C);
    source = record;
    if (source == 0u) (void)gt_core_null_object_check(game);
    CarParameter_set_color(game, target, static_cast<u32>(static_cast<s32>(static_cast<s16>(Ptr<Object_08858090_source_v2>(source)->f20))));
    GT_LOCAL(u32, made, 0u);
    adhoc_new_bool_object(game, address_of(made), 1u);
    if (out != address_of(made)) (void)gt_core_holder_reset(game, out, made);
    gt_core_holder_destroy(game, &made);
    gt_core_holder_destroy(game, &record);
}

// mCarParameter_serialize_to_map(out, key): s5 = func_088546F0(key), the holder sp[0x1C] = hMap_new_object(sp + 0x1C) (its object o: null: gt_core_null_object_check(D_08C9E554 (0x08C9E554))) and two callbacks are run on o by their virtual slot 0xA0 (read before the call that builds their argument): first Symbol_from_text(sp + 8, D_08C9E55C (0x08C9E55C)) names a new 0x18-byte block (allocate_memory(0x18, 4), SlotObject_construct(block), block[0] = D_08CB6B88 (0x08CB6B88),
// Symbol_copy(block + 0x14, sp + 8), Holder_copy(sp + 0x18, sp + 0xC) with sp[0xC] = block) and slot 0xA0(o, sp + 0x18, sp + 0x14) runs with sp + 0x14 = adhoc_new_integer_object(sp + 0x14, func_088A747C(s5)); then sp + 0x20 = make_holder_from_source(sp + 0x20, 0, func_088A6C78(), 0x10) and func_088A6F74(s5, sp[0x20][0x14]) follow, and the same again with D_08C9E564 (0x08C9E564) on the holder re-read (null: the same
// handler): the slot 0xA0(o, sp + 0x10, sp + 0x20). Then Holder_copy_3(out, sp + 0x1C) and the holders sp + 0x10, sp + 0x20, sp + 0x1C are destroyed (gt_core_holder_destroy); v0 = out.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E554u});`
GT_FUNCTION(0x08858298u, mCarParameter_serialize_to_map, Word, (Game &game, Ptr<Object_0881B068> out, Ptr<Object_088546F0> key)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_20, 0x20u);
    const u32 kBlockVtable = methods_of_hSymbol;
    const Ptr<Object_088A6F74> scene = func_088546F0(game, key);
    GT_LOCAL(u32, holder, 0x1Cu);
    hMap_new_object(game, &holder);
    u32 target = holder;
    if (target == 0u) (void)gt_core_null_object_check(game);
    u32 callback = Ptr<Object_08858298_target>(target)->f0->fA0;
    Symbol_from_text(game, &local_8, text_08C9E55C);
    u32 block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(Ptr<Object_08858298_block>(block)));
    Ptr<Object_08858298_block>(block)->f0 = kBlockVtable;
    Symbol_copy(game, address_of(Ptr<Object_08858298_block>(block)->f14), &local_8.symbol);
    local_C = block;  // the delay slot of the jal
    Holder_copy(game, &local_18, address_of(local_C));
    Symbol_release(game, &local_8.symbol);
    const u32 found = func_088A747C(game, scene);
    adhoc_new_integer_object(game, address_of(local_14), found);
    call_address(game, callback, {target, address_of(local_18), address_of(local_14)});
    gt_core_holder_destroy(game, &local_14);
    gt_core_holder_destroy(game, &local_18);
    const u32 length = func_088A6C78(game);
    make_holder_from_source(game, address_of(local_20), 0u, length, 0x10u);
    func_088A6F74(game, scene, word(game, local_20 + 0x14u));
    target = holder;
    if (target == 0u) (void)gt_core_null_object_check(game);
    callback = Ptr<Object_08858298_target_v2>(target)->f0->fA0;
    Symbol_from_text(game, &local_0, text_08C9E564);
    block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(Ptr<Object_08858298_block_v2>(block)));
    Ptr<Object_08858298_block_v2>(block)->f0 = kBlockVtable;
    Symbol_copy(game, address_of(Ptr<Object_08858298_block_v2>(block)->f14), &local_0.symbol);
    local_4 = block;  // the delay slot of the jal
    Holder_copy(game, &local_10, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    call_address(game, callback, {target, address_of(local_10), address_of(local_20)});
    gt_core_holder_destroy(game, &local_10);
    Holder_copy_3(game, out, &holder);
    gt_core_holder_destroy(game, &local_20);
    gt_core_holder_destroy(game, &holder);
    return out;
}

// Reads the attribute named at 0x08C9E55C of the object *a1; when its virtual slot 0x3C is 0x65 (func_088A57F4), the
// attribute named at 0x08C9E564 goes, through its virtual slot 0xDC(it, 0), to func_088A6DE4(func_08854678(self), ...).
// The object and the attributes report 0x08C9E14C through gt_core_null_object_check when null.
GT_FUNCTION(0x088584A0u, mCarParameter_read_from_object_attributes, Word, (Game &game, Ptr<Object_0881B068> self, u32 holder)) {
    GT_FRAME(0x50u);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    GT_LOCAL(u32, first, 0x18u);
    GT_LOCAL(u32, second, 0x1Cu);
    {
        Ptr<Object_088584A0_object> object = checked(word(game, holder));
        u32 tmp = frame.at(8u);
        u32 holder = frame.at(0xCu);
        u32 key = frame.at(0x14u);
        const u32 method = object->f0->f9C;
        Symbol_from_text(game, tmp, text_08C9E55C);
        const Ptr<hSymbol> node = allocate_memory(game, 0x18u, 4u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(node));
        node->method_table = pointer_cast<u8>(methods_of_hSymbol);
        Symbol_copy(game, address_of(node->symbol_value), tmp);
        put(game, holder, node);
        Holder_copy(game, key, holder);
        Symbol_release(game, tmp);
        call_address(game, method, {address_of(first), object, key});
        gt_core_holder_destroy(game, key);
    }
    const Ptr<Object_088584A0_value> value = checked(first);
    u32 loaded = value->f0;
    const u32 answer = word(game, loaded + 0x3Cu);
    const u32 kind = call_pointer(game, answer, {value}).v0;
    const u32 wanted = func_088A57F4(game);
    if (kind == wanted) {
        {
            Ptr<Object_088584A0_object_v2> object = checked(word(game, holder));
            u32 tmp = frame.at(0u);
            u32 holder = frame.at(4u);
            u32 key = frame.at(0x10u);
            const u32 method = object->f0->f9C;
            Symbol_from_text(game, tmp, text_08C9E564);
            const Ptr<hSymbol> node = allocate_memory(game, 0x18u, 4u);
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(node));
            node->method_table = pointer_cast<u8>(methods_of_hSymbol);
            Symbol_copy(game, address_of(node->symbol_value), tmp);
            put(game, holder, node);
            Holder_copy(game, key, holder);
            Symbol_release(game, tmp);
            call_address(game, method, {address_of(second), object, key});
            gt_core_holder_destroy(game, key);
        }
        const Ptr<Object_0881AFA0_1> context = func_08854678(game, self);
        const Ptr<Object_088584A0_other> other = checked(second);
        loaded = other->f0;
        const u32 answer_2 = word(game, loaded + 0xDCu);
        const Ptr<Object_088A6C80_1> data = call_pointer(game, answer_2, {other, 0u}).v0;
        func_088A6DE4(game, context, data);
        gt_core_holder_destroy(game, &second);
    }
    return gt_core_holder_destroy(game, &first);
}

GT_FUNCTION(0x088586B4u, mCarObject_the_class, Word, (Game &game)) {
    return g_mcarobject_class;
}

// More function-local statics (create_flagged_module() stored in a word, static_init_store).
GT_FUNCTION(0x088586C0u, mCarObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcarobject_class = result;
    return result;
}

GT_FUNCTION(0x088586E4u, mCarObject_forget_class, Word, (Game &game)) {
    g_mcarobject_class = 0u;
    return ((data_car_object_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x088586F0u, mCarObject_holder_class, Word, (Game &game)) {
    return mCarObject_the_class(game);
}

GT_FUNCTION(0x088586F8u, func_088586F8, Void, (Game &)) {
}

GT_FUNCTION(0x08858700u, func_08858700, Void, (Game &)) {
}

GT_FUNCTION(0x08858708u, mCarObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_car_object_class_record, text_08C9E578, 0x1Cu, 0x088586C0u, 0x08858BD4u, 0x088586E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08858764u, func_08858764, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0885876Cu, func_0885876C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08858774u, func_08858774, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0885877Cu, func_0885877C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08858784u, mCarObject_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08858784_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCarObject_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08858870u, MCarObject_finalize, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        mCarObject_holder_from(game, slot, source);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x088588ACu, mCarObject_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mCarObject_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08858958u, MCarObject_initialize, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        mCarObject_holder_from(game, slot, source);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

// Constructor: a base, a new member and a pointer to a function-local static.
GT_FUNCTION(0x08858BE0u, mCarObject_construct_2, Void, (Game &game, Ptr<mCarObject> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCarObject;
    const Ptr<Object_088A3654> member = static_cast<u32>(operator_new(game, 0x430u));
    construct_mcar_object_member(game, member);
    self->member.f0 = member;
    if (g_car_object_is_ready->is_initialized == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_car_object_is_ready))) != 0) {
        g_car_object_methods = methods_08CBF308;
        cxa_guard_release(game, &g_car_object_is_ready);
    }
    self->member.f4 = &g_car_object_methods;
}

// Constructor: vtable 0x08CBD128u at +0; a member of 0x430u bytes from 0x08B62344, built by 0x088A4D18u, at +0x14u.
// Its function-local static at 0x08D751F8u (guard byte 0x08D751F0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBF308u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08858C90u, mCarObject_construct, Void, (Game &game, Ptr<mCarObject> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mCarObject;
    const Ptr<Object_088A3654> member = static_cast<u32>(operator_new(game, 0x430u));
    construct_mcar_object_member(game, member);
    self->member.f0 = member;
    const Ptr<Object_08858C90_handle> handle = address_of(self->member);
    const Ptr<s8> guard = pointer_cast<s8>(&g_car_object_is_ready);
    const Ptr<u32> object = &g_car_object_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBF308;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08858D40u, mCarObject_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mCarObject> object = allocate_memory(game, 0x1Cu, 0x4u);
    mCarObject_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08858D90u, mCarObject_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mCarObject_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08858DD0u, mCarObject_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mCarObject> block = allocate_memory(game, 0x1Cu, 4u);
    mCarObject_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// define_module_integer_constants: same shape as walk_table_entries, but the slot at sp+4 gets the *allocated entry itself* (the
// allocator's v0, kept in $s0 at 0885A71C), not the constructor's v0 — that one is discarded (v0 is reloaded with
// the table address at 0885A738). Written out here so define_module_integer_constants_2 / walk_table_entries_2 keep the helper they share.
GT_FUNCTION(0x0885A6BCu, define_module_integer_constants, Word, (Game &game, Ptr<Object_0885A6BC> owner)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0);
    Symbol_from_text(game, sp, text_08C9EFD4);
    const Ptr<hModule> entry = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, entry, sp);
    put(game, sp + 4u, entry);
    Holder_copy(game, sp + 0xCu, sp + 4u);
    Symbol_release(game, sp);
    Ptr<Object_0885A6BC_cursor> cursor = &g_integer_constants_cursor;
    do {
        const Ptr<Object_08808D54> head = word(game, sp + 0xCu);
        if (head == 0u) gt_core_null_object_check(game);
        const u32 object = cursor->f0;
        const u32 argument_value = cursor->f4;
        ++cursor;
        adhoc_new_integer_object(game, sp + 8u, argument_value);
        call_named_method_with_argument(game, head, object, sp + 8u);
        gt_core_holder_destroy(game, sp + 8u);
    } while (cursor != data_integer_constants_end_1);
    const Ptr<Object_08808D54> owned = owner->owned_object;
    if (owned == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owned, sp + 0xCu);
    return gt_core_holder_destroy(game, sp + 0xCu);
}

// define_module_integer_constants_2: builds a 0x38-byte entry for the type name at 0x08C9F2E8, links it into the list at sp + 0xC,
// walks the three (object, callback) pairs at 0x08CDCEC8 until 0x08CDCEE8 (error text 0x08C9EFE8 on both null
// checks) and then releases the list from *a0. sp + 4 holds the allocation answer of allocate_memory: the original
// copies v0 into s0 in the delay slot of the jal to hModule_construct, i.e. before that call, and stores s0 after it
// (hModule_construct answers s0 + 0x20, which is not what the frame slot gets).
GT_FUNCTION(0x0885AEF0u, define_module_integer_constants_2, Word, (Game &game, Ptr<Object_0885AEF0> owner)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0);
    Symbol_from_text(game, sp, text_08C9F2E8);
    const Ptr<hModule> entry = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, entry, sp);
    put(game, sp + 4u, entry);
    Holder_copy(game, sp + 0xCu, sp + 4u);
    Symbol_release(game, sp);
    Ptr<Object_0885AEF0_cursor> cursor = &g_integer_constants_cursor_2;
    do {
        const Ptr<Object_08808D54> head = word(game, sp + 0xCu);  // reloaded in the delay slot of the loop's bne
        if (head == 0u) gt_core_null_object_check(game);
        const u32 object = cursor->f0;
        const u32 argument_value = cursor->f4;
        ++cursor;  // the delay slot of the jal to adhoc_new_integer_object
        adhoc_new_integer_object(game, sp + 8u, argument_value);
        call_named_method_with_argument(game, head, object, sp + 8u);
        gt_core_holder_destroy(game, sp + 8u);
    } while (cursor != data_integer_constants_end_2);
    const Ptr<Object_08808D54> owned = owner->owned_object;
    if (owned == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owned, sp + 0xCu);
    return gt_core_holder_destroy(game, sp + 0xCu);
}

// 0x0885BBB0 (store = holder, value = a word): v0 = *store; the word goes to *(v0 + 0xC).
GT_FUNCTION(0x0885BBB0u, RaceOperator_set_window_max, Word, (Game &game, Ptr<Object_0885BBB0> store, u32 value)) {
    const Ptr<Object_0885BBB0_result> object = store->f0;
    object->window_max = value;
    return object;
}

// Stores the two words of the id at +0x28 and +0x2C of the object found at +0, and returns that object.
GT_FUNCTION(0x0885BBC8u, RaceOperator_set_personal_id, Word, (Game &game, Ptr<Object_0885BBC8> self, u32, u32 id_low, u32 id_high)) {
    const Ptr<Object_0885BBC8_result> holder = self->holder;
    holder->id_low = id_low;
    holder->id_high = id_high;
    return holder;
}

GT_FUNCTION(0x0885BBE8u, func_0885BBE8, Void, (Game &game, Ptr<Object_0885BBE8> self)) {
    func_0885E414(game, self->f4);
}

// Templates of their families (pending members; the other members are the batch 152 rows below).
GT_FUNCTION(0x0885BC9Cu, RaceOperator_with_ghost, Word, (Game &game, Ptr<Object_0885BC9C> self)) {
    const u32 value = self->with_ghost;
    return u8_at(game, value + 24u);
}

// 0x0885BCC0 (a0 = a holder; v0 = 1 when an entry was taken, else 0): the holder's base (a0's word +0) has a count at +0x30 and a cursor at
// +0x34; while the count is not zero and the cursor is below it (signed), the cursor is incremented and the entry at base + 8 * cursor passes its
// words +0x38 and +0x3C to 0x0885EBC4(holder's word +4, count, those two), answering 1.
GT_FUNCTION(0x0885BCC0u, forward_series, Word, (Game &game, Ptr<Object_0885BCC0> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885BCC0_base> base = holder->base;
    const u32 count = base->count;
    const u32 current = base->current;
    u32 answer = 0u;
    if (count != 0u && static_cast<s32>(current) < static_cast<s32>(count)) {
        base->current = current + 0x1u;
        const Ptr<Object_0885BCC0_base> reloaded = holder->base;
        const u32 entry = (reloaded->current << 3) + reloaded;
        func_0885EBC4(game, holder->f4, count, word(game, entry + 0x38u), word(game, entry + 0x3Cu));
        answer = 1u;
    }
    return answer;
}

GT_FUNCTION(0x0885BD24u, RaceOperator_get_current_series_race_number, Word, (Game &game, Ptr<Object_0885BD24> self)) {
    return self->f0->f34;
}

GT_FUNCTION(0x0885BD30u, RaceOperator_get_max_series_race, Word, (Game &game, Ptr<Object_0885BD30> self)) {
    return self->f0->f30;
}

GT_FUNCTION(0x0885BEA4u, RaceOperator_game_condition, Word, (Game &game, Ptr<Object_0885BEA4> self)) {
    return self->f0->f80;
}

GT_FUNCTION(0x0885BEB0u, func_0885BEB0, Word, (Game &game, Ptr<Object_0885BEB0> self)) {
    return self->f0->f80;
}

GT_FUNCTION(0x0885BEC8u, RaceOperator_gadget_condition, Word, (Game &game, Ptr<Object_0885BEC8> self)) {
    return self->f0->f84;
}

GT_FUNCTION(0x0885BED4u, func_0885BED4, Word, (Game &game, Ptr<Object_0885BED4> self)) {
    return self->f0->f84;
}

// With value null: clears the byte at word(operation)+0x19 and returns word(operation) in v0. Otherwise copies the 0x80 bytes at value in groups of four words
// into word(word(operation)+0x88), then stores the two words at value+0x80 as the destination's first two words, and sets the byte at word(operation)+0x19 to 1
// (v0 = 1). Leaves v1 = the word at value+0x80.
GT_FUNCTION(0x0885BEE0u, RaceOperator_set_race_build_parameter, Word, (Game &game, Ptr<Object_0885BEE0> operation, Ptr<Object_0885BEE0_1> value)) {
    const Ptr<Object_0885BEE0> object = operation;
    const Ptr<Object_0885BEE0_1> source = value;
    if (source == 0u) {
        const Ptr<Object_0885BEE0_result> answer = object->f0;
        const Ptr<Object_0885BEE0_result> result = answer;
        answer->f19 = 0u;
        return result;
    }
    const Ptr<Object_0885BEE0_result> header = object->f0;
    const Ptr<Object_0885BEE0_end> end = address_of(source->end);
    u32 from = source;
    Ptr<Object_08844478_1> to = header->extra;
    do {
        const u32 w0 = word(game, from);
        const u32 w1 = word(game, from + 4u);
        const u32 w2 = word(game, from + 8u);
        const u32 w3 = word(game, from + 0xCu);
        to->f0 = w0;
        from += 0x10u;
        ++to;
        put(game, to - 0xCu, w1);
        put(game, to - 8u, w2);
        put(game, to - 4u, w3);
    } while (from != end);
    const u32 last_lo = end->last_lo;
    const u32 last_hi = end->last_hi;
    to->f4 = last_hi;
    to->f0 = last_lo;
    object->f0->f19 = 1u;  // word(operation) again: the copy can have written over it
    return 1u;
}

GT_FUNCTION(0x0885BF50u, RaceOperator_race_build_parameter, Word, (Game &game, Ptr<Object_0885BEE0> self)) {
    return self->f0->extra;
}

} // namespace gt::game
