// Functions from 08B98000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B982C0u, func_08B982C0, Word, (Game &game)) {
    return func_08B981C8(game);
}

GT_FUNCTION(0x08B98F98u, func_08B98F98, Word, (Game &game, Ptr<Object_08B9774C> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B98FA8u, func_08B98FA8, Void, (Game &game, Ptr<Object_08B9774C> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

// Builds an inner object and its shared block, then a 0x68-byte object from it and from the shared pointer at `source` (two words:
// pointer, control block), hands that object over in a shared pointer, and drops the three local references.
GT_FUNCTION(0x08B98FB8u, create_object_from_shared_source, Void, (Game &game, Ptr<Object_08B98FB8> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_08B97610> inner = static_cast<u32>(operator_new(game, 0x30u));
    Class_08CC2F78_construct(game, pointer_cast<Object_088AFB34>(inner));
    inner->method_table = pointer_cast<Object_08B9774C_answer>(methods_08CBFCA8);
    inner->f2C = 0u;
    put(game, frame.at(8u), inner);
    const Ptr<Object_08B9774C> inner_block = static_cast<u32>(operator_new(game, 0x10u));
    inner_block->method_table = methods_08CBFCC0;
    inner_block->f4 = 1u;
    inner_block->f8 = 1u;
    inner_block->child = inner;
    local_C = inner_block;
    ignore_variadic_arguments(game, address_of(local_C), inner, inner, 1u);
    put(game, frame.at(0x10u), source->holder);
    const Ptr<Object_08874820_new_block> source_block = source->block;
    put(game, frame.at(0x14u), source_block);
    retain_block(game, source_block);
    const Ptr<Object_088B0418> object = static_cast<u32>(operator_new(game, 0x68u));
    Class_08CC2FC0_construct(game, object, frame.at(0x10u), frame.at(8u));
    local_0 = object;
    const Ptr<Object_08B97770> object_block = static_cast<u32>(operator_new(game, 0x10u));
    object_block->method_table = methods_08CBFBF8;
    object_block->f4 = 1u;
    object_block->f8 = 1u;
    object_block->child = object;
    put(game, frame.at(4u), object_block);
    replace_refcounted_slot(game, frame.at(4u), object == 0u ? 0u : object + 0x20u, object);
    // The object's value as the slot holds it now, not the address of the slot.
    load_next_listed_entry(game, local_0);
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, local_C);
}

GT_FUNCTION(0x08B99208u, func_08B99208, Word, (Game &game, Ptr<Object_08B977B8> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B99218u, func_08B99218, Void, (Game &game, Ptr<Object_08B977B8> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B99228u, func_08B99228, Word, (Game &game, Ptr<Object_08B97770> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B99238u, func_08B99238, Void, (Game &game, Ptr<Object_08B97770> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B99248u, func_08B99248, Word, (Game &game, Ptr<Object_08B97794> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B99258u, func_08B99258, Void, (Game &game, Ptr<Object_08B97794> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B994B4u, func_08B994B4, Word, (Game &game, Ptr<Object_08B977DC> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B994C4u, func_08B994C4, Void, (Game &game, Ptr<Object_08B977DC> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B994D4u, func_08B994D4, Word, (Game &game, Ptr<Object_08B994D4> self)) {
    return self->f8;
}

GT_FUNCTION(0x08B994DCu, func_08B994DC, Word, (Game &game, Ptr<Object_08B994DC> self)) {
    return self->f24;
}

GT_FUNCTION(0x08B994E4u, func_08B994E4, Word, (Game &game, Ptr<Object_08B994E4> self, u32 index)) {
    return self->fC[index];
}

GT_FUNCTION(0x08B994F4u, set_inactive_slot_word_3, Word, (Game &game, Ptr<Object_08B994F4> self, u32 value)) {
    const u32 current = self->f25;
    const Ptr<Object_08B994F4_result> object = self->slots[1u - current].f0;
    if (object != 0u) object->f4 = value;
    return object;
}

GT_FUNCTION(0x08B9951Cu, func_08B9951C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B99524u, func_08B99524, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9952Cu, func_08B9952C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B99534u, func_08B99534, Word, (Game &game, Ptr<Object_08B99534> self)) {
    return self->f4;
}

GT_FUNCTION(0x08B9953Cu, func_08B9953C, Word, (Game &game, Ptr<Object_08B9953C> self)) {
    const Ptr<Object_08B9953C_vtable> vtable = self->f0;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08B995A4u, get_inactive_slot_word_3, Word, (Game &game, Ptr<Object_08B995A4> self)) {
    const u32 current = self->current_slot;
    const Ptr<Object_08B995A4_buffer> buffer = self->f14[1u - current].f0;
    u32 value = 0u;
    if (buffer != 0u) value = buffer->f4;
    return value;
}

GT_FUNCTION(0x08B995D0u, Class_08CBFD90_call_child_virtual, Word, (Game &game, Ptr<Object_08B995D0> self)) {
    const Ptr<Object_088759BC> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08B995D0_answer> answer = object->method_table;
    const u32 method_address = answer->f4;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x08B995F4u, Class_08CBFD78_call_child_virtual, Word, (Game &game, Ptr<Object_08B995F4> self)) {
    const Ptr<Object_088756C8> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_088756C8_kept_v1> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Destructor (object): stores the vtable and releases the shared-pointer blocks at +0x28, +0x20, +0x14 and +0xC.
// The last block's destroy call (virtual +0xC) is the function's tail call. v0 is what the last step left there.
GT_FUNCTION(0x08B99ED0u, Class_08CBFCE0_destroy_2, Word, (Game &game, Ptr<Object_088759BC> object)) {
    GT_FRAME(0x10u);
    u32 left = methods_08CC2F78;
    object->method_table = pointer_cast<Object_08B995D0_answer>(methods_08CC2F78);
    for (const u32 offset : {0x28u, 0x20u, 0x14u}) {
        const u32 shared = word(game, object + offset);
        if (shared == 0u) continue;
        left = 1u;
        if (!count_down(game, shared + 4u)) continue;
        call_virtual(game, shared, 8u, {shared});
        if (count_down(game, shared + 8u)) left = call_virtual(game, shared, 0xCu, {shared}).v0;
    }
    const Ptr<Object_08B99ED0_block> block = object->block;
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_08B99ED0_table> table = block->table;
    const u32 destroy = table->destroy_method;
    low_word_before(game, table);
    frame.close();
    return call_address(game, destroy, {block}).v0;
}

GT_FUNCTION(0x08B9A238u, func_08B9A238, Word, (Game &game, Ptr<Object_08B995D0> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B9A248u, func_08B9A248, Void, (Game &game, Ptr<Object_08B995D0> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

// Builds an object of 0x2C bytes and one of 0x68 bytes that uses it and the shared pointer at `source` (+0 object, +4 block),
// hands both on, and drops the local references.
GT_FUNCTION(0x08B9A258u, construct_objects_from_shared_source, Void, (Game &game, Ptr<Object_08B9A258> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_088759BC> inner = static_cast<u32>(operator_new(game, 0x2Cu));
    Class_08CC2F78_construct(game, pointer_cast<Object_088AFB34>(inner));
    inner->method_table = pointer_cast<Object_08B995D0_answer>(methods_08CBFCE0);
    put(game, frame.at(8u), inner);
    const Ptr<Object_08B995D0> inner_block = static_cast<u32>(operator_new(game, 0x10u));
    inner_block->method_table = methods_08CBFD90;
    inner_block->f4 = 1u;
    inner_block->f8 = 1u;
    inner_block->child = inner;
    local_C = inner_block;
    ignore_variadic_arguments(game, address_of(local_C), inner, inner, 1u);
    const u32 holder = source->f4;
    const u32 value = source->f0;
    put(game, frame.at(0x14u), holder);
    put(game, frame.at(0x10u), value);
    retain_block(game, holder);
    const Ptr<Object_088B0418> outer = static_cast<u32>(operator_new(game, 0x68u));
    Class_08CC2FC0_construct(game, outer, frame.at(0x10u), frame.at(8u));
    local_0 = outer;
    const Ptr<Object_08B97770> outer_block = static_cast<u32>(operator_new(game, 0x10u));
    outer_block->f4 = 1u;
    outer_block->child = outer;
    outer_block->method_table = methods_08CBFBF8;
    outer_block->f8 = 1u;
    put(game, frame.at(4u), outer_block);
    replace_refcounted_slot(game, frame.at(4u), outer == 0u ? 0u : outer + 0x20u, outer);
    load_next_listed_entry(game, local_0);
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, local_C);
}

GT_FUNCTION(0x08B9A4A4u, func_08B9A4A4, Word, (Game &game, Ptr<Object_08B995F4> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B9A4B4u, func_08B9A4B4, Void, (Game &game, Ptr<Object_08B995F4> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9A574u, func_08B9A574, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08B9A584u, func_08B9A584, Void, (Game &, Ptr<u32> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08B9A880u, Class_08CBFDE8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFDE8;
    return methods_08CBFDE8;
}

GT_FUNCTION(0x08B9A890u, Class_08CBFDE8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFDE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9A8A0u, func_08B9A8A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE40;
    return methods_08CBFE40;
}

GT_FUNCTION(0x08B9A8B0u, func_08B9A8B0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE40;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9A938u, func_08B9A938, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE40;
    return methods_08CBFE40;
}

GT_FUNCTION(0x08B9A948u, func_08B9A948, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE40;
    operator_delete(game, self);
}

// clear_seven_words_3(this): seven zero words from +0. func_08B8ED84(this): four. func_08B487AC(this): the word +0 and the byte +4.
GT_FUNCTION(0x08B9AB4Cu, clear_seven_words_3, Void, (Game &game, Ptr<Object_08B9AB4C> self)) {
    self->f18 = 0u;
    for (u32 at = 0; at <= 20u; at += 4u) put(game, self + at, 0u);
}

GT_FUNCTION(0x08B9AB6Cu, Class_08CBFE28_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_0887AA74> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_holder_and_records(game, object);
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08B9ABB0u, Class_08CBFEB0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEB0;
    return methods_08CBFEB0;
}

GT_FUNCTION(0x08B9ABC0u, Class_08CBFEB0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEB0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9ABD0u, func_08B9ABD0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEF0;
    return methods_08CBFEF0;
}

GT_FUNCTION(0x08B9ABE0u, func_08B9ABE0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9AD28u, func_08B9AD28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEF0;
    return methods_08CBFEF0;
}

GT_FUNCTION(0x08B9AD38u, func_08B9AD38, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFEF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9AD48u, Class_08CBFF70_destroy, Word, (Game &game, Ptr<Object_08B9AD48> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9AD58u, Class_08CBFF70_destroy_and_free, Void, (Game &game, Ptr<Object_08B9AD48> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9AD68u, Class_08CBFF88_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9AD78u, Class_08CBFF88_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9AD88u, Class_08CC00C0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9AD98u, Class_08CC00C0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// func_XXXXXXXX (static linked object): see static_object_linked.
GT_FUNCTION(0x08B9ADA8u, func_08B9ADA8, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_f == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_f)) != 0u) {
            g_record_type_descriptor_a = data_record_type_descriptor;
            g_08D757D8 = 0u;
            g_global_list_entry_a = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_global_list_entry_a));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_f));
        }
    }
    return &g_global_list_entry_a;
}

GT_FUNCTION(0x08B9AE64u, func_08B9AE64, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AE6Cu, func_08B9AE6C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AE74u, func_08B9AE74, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AE7Cu, func_08B9AE7C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AE84u, func_08B9AE84, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AE8Cu, func_08B9AE8C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AE94u, func_08B9AE94, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AE9Cu, func_08B9AE9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AEA4u, func_08B9AEA4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AEACu, func_08B9AEAC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AEB4u, func_08B9AEB4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AEBCu, func_08B9AEBC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AEC4u, func_08B9AEC4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AECCu, func_08B9AECC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AED4u, func_08B9AED4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AEDCu, func_08B9AEDC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AEE4u, func_08B9AEE4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AEECu, func_08B9AEEC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AEF4u, func_08B9AEF4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AEFCu, func_08B9AEFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AF04u, func_08B9AF04, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF0Cu, func_08B9AF0C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AF14u, func_08B9AF14, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AF1Cu, func_08B9AF1C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF24u, func_08B9AF24, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AF2Cu, func_08B9AF2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AF34u, func_08B9AF34, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF3Cu, func_08B9AF3C, Word, (Game &game, Ptr<Object_08B9AF3C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF44u, func_08B9AF44, Word, (Game &game, Ptr<Object_08B9AF44> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF4Cu, func_08B9AF4C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF54u, func_08B9AF54, Word, (Game &game, Ptr<Object_08B9AF54> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF5Cu, func_08B9AF5C, Word, (Game &game, Ptr<Object_08B9AF5C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF64u, func_08B9AF64, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF6Cu, func_08B9AF6C, Word, (Game &game, Ptr<Object_08B9AF6C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF74u, func_08B9AF74, Word, (Game &game, Ptr<Object_08B9AF74> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF7Cu, func_08B9AF7C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF84u, func_08B9AF84, Word, (Game &game, Ptr<Object_08B9AF84> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF8Cu, func_08B9AF8C, Word, (Game &game, Ptr<Object_08B9AF8C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AF94u, func_08B9AF94, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AF9Cu, func_08B9AF9C, Word, (Game &game, Ptr<Object_08B9AF9C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFA4u, func_08B9AFA4, Word, (Game &game, Ptr<Object_08B9AFA4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFACu, func_08B9AFAC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AFB4u, func_08B9AFB4, Word, (Game &game, Ptr<Object_08B9AFB4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFBCu, func_08B9AFBC, Word, (Game &game, Ptr<Object_08B9AFBC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFC4u, func_08B9AFC4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AFCCu, func_08B9AFCC, Word, (Game &game, Ptr<Object_08B9AFCC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFD4u, func_08B9AFD4, Word, (Game &game, Ptr<Object_08B9AFD4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9AFDCu, func_08B9AFDC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AFE4u, func_08B9AFE4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9AFECu, func_08B9AFEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9AFF4u, func_08B9AFF4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9AFFCu, func_08B9AFFC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B004u, func_08B9B004, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B00Cu, func_08B9B00C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B014u, func_08B9B014, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B01Cu, func_08B9B01C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B024u, func_08B9B024, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B02Cu, func_08B9B02C, Word, (Game &game, u32, Ptr<Object_08B9B02C_1> object)) {
    const u32 count = object->f3FC + 1u;
    object->f3FC = count;
    return count;
}

// Copies the 0x3FC-byte block at a2 to a1.
GT_FUNCTION(0x08B9B064u, Class_08CBFF28_copy_1020_byte_block, Word, (Game &game, u32, Ptr<Object_08B9B064_1> destination, u32 source)) {
    const u32 end = source + 0x3F0u;
    for (; source != end; source += 0x10u, ++destination) {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        destination->f0 = first;
        destination->f4 = second;
        destination->f8 = third;
        destination->fC = fourth;
    }
    const u32 last = word(game, source + 8u);
    const u32 head = word(game, source);
    const u32 next = word(game, source + 4u);
    destination->f8 = last;
    destination->f0 = head;
    destination->f4 = next;
    return last;
}

GT_FUNCTION(0x08B9B0B4u, func_08B9B0B4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B0BCu, func_08B9B0BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B0C4u, func_08B9B0C4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B0CCu, func_08B9B0CC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B0D4u, func_08B9B0D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B0DCu, func_08B9B0DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B0E4u, func_08B9B0E4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B0ECu, func_08B9B0EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B0F4u, func_08B9B0F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B0FCu, func_08B9B0FC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B104u, func_08B9B104, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B10Cu, func_08B9B10C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B114u, func_08B9B114, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B11Cu, func_08B9B11C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B124u, func_08B9B124, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B12Cu, func_08B9B12C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B134u, func_08B9B134, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B13Cu, func_08B9B13C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B144u, func_08B9B144, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B14Cu, func_08B9B14C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B154u, func_08B9B154, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B15Cu, func_08B9B15C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B164u, func_08B9B164, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B16Cu, func_08B9B16C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B174u, func_08B9B174, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B17Cu, func_08B9B17C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B184u, func_08B9B184, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B18Cu, func_08B9B18C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B194u, func_08B9B194, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B19Cu, func_08B9B19C, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B1A4u, func_08B9B1A4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B1ACu, func_08B9B1AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B1B4u, func_08B9B1B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B1BCu, func_08B9B1BC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B9B1C4u, func_08B9B1C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B9B1CCu, func_08B9B1CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B1D4u, func_08B9B1D4, Word, (Game &game, Ptr<Object_08B9B1D4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B1DCu, func_08B9B1DC, Word, (Game &game, Ptr<Object_08B9B1D4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B1E4u, func_08B9B1E4, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B1ECu, func_08B9B1EC, Word, (Game &game, u32, Ptr<Object_08B9B1EC_1> object)) {
    const u32 count = object->f10 + 1u;
    object->f10 = count;
    return count;
}

GT_FUNCTION(0x08B9B260u, func_08B9B260, Word, (Game &game, u32, Ptr<Object_08B9B260_1> object)) {
    const u32 count = object->f3EC + 1u;
    object->f3EC = count;
    return count;
}

// Class_08CBFF28_copy_1020_byte_block with other constants:
GT_FUNCTION(0x08B9B298u, Class_08CC01D0_copy_1004_byte_block, Word, (Game &game, u32, Ptr<Object_08B9B298_1> destination, u32 source)) {
    const u32 end = source + 0x3E0u;
    for (; source != end; source += 0x10u, ++destination) {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        destination->f0 = first;
        destination->f4 = second;
        destination->f8 = third;
        destination->fC = fourth;
    }
    const u32 last = word(game, source + 8u);
    const u32 head = word(game, source);
    const u32 next = word(game, source + 4u);
    destination->f8 = last;
    destination->f0 = head;
    destination->f4 = next;
    return last;
}

GT_FUNCTION(0x08B9B2E8u, func_08B9B2E8, Word, (Game &game, u32, Ptr<Object_08B9B2E8_1> object)) {
    const u32 count = object->f10 + 1u;
    object->f10 = count;
    return count;
}

// Copies four words from a2 to a1.
GT_FUNCTION(0x08B9B320u, Class_08CC0BF8_copy_four_words, Word, (Game &game, u32, Ptr<Object_08B9B320_1> destination, Ptr<Object_08B9B320_2> source)) {
    const u32 fourth = source->fC;
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    destination->fC = fourth;
    destination->f0 = first;
    destination->f4 = second;
    destination->f8 = third;
    return fourth;
}

GT_FUNCTION(0x08B9B344u, func_08B9B344, Word, (Game &game, u32, Ptr<Object_08B9B344_1> object)) {
    const u32 count = object->f74 + 1u;
    object->f74 = count;
    return count;
}

// Copies a 0x74-byte structure from a2 to a1.
GT_FUNCTION(0x08B9B37Cu, Class_08CC07C8_copy_116_byte_block, Void, (Game &game, u32, Ptr<Object_08B9B37C_1> to, u32 from)) {
    const u32 end = from + 0x70u;
    do {
        const u32 a = word(game, from + 0x0u);
        const u32 b = word(game, from + 0x4u);
        const u32 c = word(game, from + 0x8u);
        const u32 d = word(game, from + 0xCu);
        to->f0 = a;
        to->f4 = b;
        to->f8 = c;
        to->fC = d;
        from += 0x10u;
        ++to;
    } while (from != end);
    const u32 last = word(game, from);
    to->f0 = last;
}

GT_FUNCTION(0x08B9B3BCu, func_08B9B3BC, Word, (Game &game, Ptr<Object_08B9B3BC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B3C4u, func_08B9B3C4, Word, (Game &game, Ptr<Object_08B9B3C4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B3CCu, func_08B9B3CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B3D4u, func_08B9B3D4, Word, (Game &game, u32, Ptr<Object_08B9B3D4_1> object)) {
    const u32 count = object->f1C + 1u;
    object->f1C = count;
    return count;
}

// Copies a 7-word record.
GT_FUNCTION(0x08B9B40Cu, Class_08CC05C8_copy_seven_words, Word, (Game &game, u32, Ptr<Object_08B9B40C_1> out, Ptr<Object_08B9B40C_2> source)) {
    const u32 last = source->f18;
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = source->f0[i];
    out->f18 = last;
    for (u32 i = 0u; i < 6u; ++i) out->f0[i] = fields[i];
    return last;
}

GT_FUNCTION(0x08B9B448u, func_08B9B448, Word, (Game &game, u32, Ptr<Object_08B9B448_1> object)) {
    const u32 count = object->f1C + 1u;
    object->f1C = count;
    return count;
}

// Class_08CC05C8_copy_seven_words with other constants:
GT_FUNCTION(0x08B9B480u, Class_08CC02D8_copy_seven_words, Word, (Game &game, u32, Ptr<Object_08B9B480_1> out, Ptr<Object_08B9B480_2> source)) {
    const u32 last = source->f18;
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = source->f0[i];
    out->f18 = last;
    for (u32 i = 0u; i < 6u; ++i) out->f0[i] = fields[i];
    return last;
}

GT_FUNCTION(0x08B9B4BCu, func_08B9B4BC, Word, (Game &game, u32, Ptr<Object_08B9B4BC_1> object)) {
    const u32 count = object->f4 + 1u;
    object->f4 = count;
    return count;
}

// Copies a word from the third argument to the second.
GT_FUNCTION(0x08B9B4F4u, func_08B9B4F4, Word, (Game &game, u32, Ptr<Object_08B9B4F4_1> object, Ptr<Object_08B9B4F4_2> source)) {
    const u32 value = source->f0;
    object->f0 = value;
    return value;
}

GT_FUNCTION(0x08B9B500u, func_08B9B500, Word, (Game &game, u32, Ptr<Object_08B9B500_1> object)) {
    const u32 count = object->f4 + 1u;
    object->f4 = count;
    return count;
}

// func_08B9B4F4 with other constants:
GT_FUNCTION(0x08B9B538u, func_08B9B538, Word, (Game &game, u32, Ptr<Object_08B9B538_1> object, Ptr<Object_08B9B538_2> source)) {
    const u32 value = source->f0;
    object->f0 = value;
    return value;
}

GT_FUNCTION(0x08B9B544u, func_08B9B544, Word, (Game &game, Ptr<Object_08B9B544> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B54Cu, func_08B9B54C, Word, (Game &game, Ptr<Object_08B9B54C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B9B554u, func_08B9B554, Void, (Game &)) {
}

GT_FUNCTION(0x08B9B55Cu, func_08B9B55C, Word, (Game &game, u32, Ptr<Object_08B9B55C_1> object)) {
    const u32 count = object->fC + 1u;
    object->fC = count;
    return count;
}

// Copies three words from a2 to a1.
GT_FUNCTION(0x08B9B594u, Class_08CC0D08_copy_three_words, Word, (Game &game, u32, Ptr<Object_08B9B594_1> destination, Ptr<Object_08B9B594_2> source)) {
    const u32 third = source->f8;
    const u32 first = source->f0;
    const u32 second = source->f4;
    destination->f8 = third;
    destination->f0 = first;
    destination->f4 = second;
    return third;
}

GT_FUNCTION(0x08B9B614u, func_08B9B614, Word, (Game &game, u32, Ptr<Object_08B9B614_1> object)) {
    const u32 count = object->f4 + 1u;
    object->f4 = count;
    return count;
}

// Copies a byte from the third argument to the second.
GT_FUNCTION(0x08B9B64Cu, func_08B9B64C, Word, (Game &game, u32, Ptr<u8> destination, Ptr<u8> source)) {
    const u32 value = *source;
    *destination = static_cast<u8>(value);
    return value;
}

GT_FUNCTION(0x08B9B658u, func_08B9B658, Word, (Game &game, u32, Ptr<Object_08B9B658_1> object)) {
    const u32 count = object->f4 + 1u;
    object->f4 = count;
    return count;
}

// Copies a float from the third argument to the second.
GT_FUNCTION(0x08B9B690u, func_08B9B690, Float, (Game &game, u32, Ptr<float> destination, Ptr<float> source)) {
    const float value = *source;
    *destination = value;
    return value;
}

GT_FUNCTION(0x08B9B69Cu, func_08B9B69C, Word, (Game &game, u32, Ptr<Object_08B9B69C_1> object)) {
    const u32 count = object->f4 + 1u;
    object->f4 = count;
    return count;
}

GT_FUNCTION(0x08B9B6D4u, func_08B9B6D4, Word, (Game &game, u32, Ptr<Object_08B9B6D4_1> object, Ptr<Object_08B9B6D4_2> source)) {
    const u32 value = source->f0;
    object->f0 = value;
    return value;
}

// copy_pointed_three_words(out, source): the three words that *source points at are copied to out[0], out[4], out[8] (the pointer is read again before each word). v0 = *source.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x08B9B6E0u, copy_pointed_three_words, Void, (Game &game, Ptr<Object_08B9B6E0> out, Ptr<Object_08B9B6E0_1> source)) {
    Ptr<Object_08B9B6E0_pointer> pointer = source->f0;
    out->f0 = pointer->f0;
    pointer = source->f0;
    out->f4 = pointer->f4;
    pointer = source->f0;
    const u32 last = pointer->f8;
    out->f8 = last;
}

// func_XXXXXXXX (copy four floats): see copy_four_floats.
GT_FUNCTION(0x08B9B708u, copy_pointed_four_floats, Void, (Game &game, u32 dest, Ptr<Object_08B9B708_1> source)) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        const u32 block = source->f0;
        const u32 value = word(game, block + offset);
        put(game, dest + offset, value);
    }
}

GT_FUNCTION(0x08B9B73Cu, copy_pointed_four_words, Void, (Game &game, u32 dest, Ptr<Object_08B9B73C_1> source)) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        const u32 block = source->f0;
        const u32 value = word(game, block + offset);
        put(game, dest + offset, value);
    }
}

GT_FUNCTION(0x08B9B770u, copy_pointed_four_words_2, Void, (Game &game, u32 dest, Ptr<Object_08B9B770_1> source)) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        const u32 block = source->f0;
        const u32 value = word(game, block + offset);
        put(game, dest + offset, value);
    }
}

GT_FUNCTION(0x08B9BB28u, func_08B9BB28, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75760 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D75760)) != 0u) {
            g_08D7585C = 0u;
            g_08D75858 = 0u;
            g_08D75854 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75760));
        }
    }
    return &g_08D75854;
}

GT_FUNCTION(0x08B9BB8Cu, func_08B9BB8C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75758 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D75758)) != 0u) {
            g_08D75868 = 0u;
            g_08D75864 = 0u;
            g_08D75860 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75758));
        }
    }
    return &g_08D75860;
}

GT_FUNCTION(0x08B9BBF0u, func_08B9BBF0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757B8 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D757B8)) != 0u) {
            g_08D75874 = 0u;
            g_08D75870 = 0u;
            g_08D7586C = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757B8));
        }
    }
    return &g_08D7586C;
}

GT_FUNCTION(0x08B9BC54u, func_08B9BC54, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75290 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D75290)) != 0u) {
            g_08D75880 = 0u;
            g_08D7587C = 0u;
            g_08D75878 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75290));
        }
    }
    return &g_08D75878;
}

GT_FUNCTION(0x08B9BD68u, func_08B9BD68, Word, (Game &game)) {
    return static_cast<u32>(get_global_list_record(game));
}

GT_FUNCTION(0x08B9BDC4u, func_08B9BDC4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_global_list_record(game);
}

// func_XXXXXXXX (static linked object): see static_object_linked (guard, object, the pointer stored at +4).
GT_FUNCTION(0x08B9BDE0u, func_08B9BDE0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_c == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_c)) != 0u) {
            g_record_type_descriptor_b = data_record_type_descriptor;
            g_08D758C0 = 0u;
            g_global_list_entry_b = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_global_list_entry_b));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_c));
        }
    }
    return &g_global_list_entry_b;
}

GT_FUNCTION(0x08B9BE58u, func_08B9BE58, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_d == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_d)) != 0u) {
            g_08D758C8 = data_record_type_descriptor;
            g_08D758CC = 0u;
            g_08D758C4 = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D758C4));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_d));
        }
    }
    return &g_08D758C4;
}

GT_FUNCTION(0x08B9BED0u, func_08B9BED0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_e == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_e)) != 0u) {
            g_08D758D4 = data_record_type_descriptor;
            g_08D758D8 = 0u;
            g_08D758D0 = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D758D0));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_e));
        }
    }
    return &g_08D758D0;
}

GT_FUNCTION(0x08B9BF48u, func_08B9BF48, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_g == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_g)) != 0u) {
            g_08D758E0 = data_record_type_descriptor;
            g_08D758E4 = 0u;
            g_08D758DC = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D758DC));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_g));
        }
    }
    return &g_08D758DC;
}

GT_FUNCTION(0x08B9BFC0u, func_08B9BFC0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_static_guard_flag_h == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_guard_flag_h)) != 0u) {
            g_08D758EC = data_record_type_descriptor;
            g_08D758F0 = 0u;
            g_08D758E8 = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D758E8));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_guard_flag_h));
        }
    }
    return &g_08D758E8;
}

} // namespace gt::game
