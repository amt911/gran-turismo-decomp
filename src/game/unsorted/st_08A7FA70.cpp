// Structured rewrites of functions from 08A7FA70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7FA70 {

using namespace gt::game::structured;

namespace {

// Drops one use of the shared text at `text` (header 0xC bytes before it); the static empty text is never freed.
static void release_text_099(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyText = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyText);
    if (header == kEmptyText) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Common start of the class setups: virtual +0x108 of `object` runs on the text `name`, then +0x38 takes a new weak reference
// to what 0x08A76A94 returns. `stack` is the caller's frame: +0 and +1 are scratch bytes, +4 holds the text.
static void replace_field_38_099(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name, u32 stack) {
    const u32 text = stack + 4u;
    const u32 table = word(rt, object);
    give(ctx, table);
    const u32 method = word(rt, table + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, name, stack + 1u});
    call(rt, ctx, method, {object, text});
    release_text_099(rt, ctx, word(rt, text), stack);
    const u32 found = call(rt, ctx, 0x08A76A94u);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, found);
}

} // namespace

} // namespace st_08A7FA70
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A7FA70;

// Builds a value from the record 0x08A9DD14 finds and the argument a1, and hands the resulting text to 0x08B88F44 on the
// object a0. Returns the object.
GT_FUNCTION(0x08A7FA70u, hModule_build_qualified_name_string, Word, (Game &game, u32 object, Ptr<Object_08808D54> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, record_holder, 8u);
    GT_LOCAL(u32, builder, 0xCu);
    GT_LOCAL(u32, value_holder, 0x10u);

    func_08AAB5DC(game, &builder);
    acquire_initialized_instance(game, address_of(record_holder));
    const u32 record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 value = get_first_member_after_lock_2(game, record);
    func_08A7C0F0(game, &value_holder, value);
    gt_core_holder_destroy(game, &record_holder);

    const u32 stream = append_c_string_3(game, address_of(builder), text_08CB14A8);
    build_qualified_path(game, &text, source, value_holder, text_08CB14B4);
    const u32 appended = append_text_3(game, stream, address_of(text));
    append_c_string_3(game, appended, table_qualified_name_text);
    release_text_099(game.rt, game.ctx, text, frame.at(0x1u));

    const Ptr<u32> result = func_08AAB540(game, &builder);
    String_copy(game, object, result);
    gt_core_holder_destroy(game, &value_holder);
    release_text_099(game.rt, game.ctx, builder, frame.at(0x0u));
    return object;
}

// Script method on the holder a0 with a2 arguments: with none, copies the object's +0x14 holder into a0; with one (a3),
// calls the object's virtual +0xE8 on it. Any other count answers 1.
GT_FUNCTION(0x08A80BECu, hMethodObject_self, Word, (Game &game, u32 self, u32 source, u32 count, u32 value)) {
    GT_FRAME(0x20u);
    if (count == 0u) {
        GT_LOCAL(u32, holder, 4u);
        hMethodObject_holder_from_2(game, &holder, source);
        const Ptr<Object_08A80BEC_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        if (object + 0x14u != self) gt_core_holder_reset(game, self, object->f14);
        return gt_core_holder_destroy(game, &holder);
    }
    if (count != 1u) return 1u;
    GT_LOCAL(u32, holder, 0u);
    hMethodObject_holder_from_2(game, &holder, source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xE8u, {object, value});
    return gt_core_holder_destroy(game, &holder);
}

// Creates a function node (vtable 0x08CD4658, code 0x08A80F14), wraps it in a second object and registers it on a0 under
// the name at 0x08CB15EC. Returns a0.
GT_FUNCTION(0x08A812D4u, register_native_function, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, name, 0u);
    const u32 holder = frame.at(0x4u);
    Symbol_from_text(game, &name, text_08CB15EC);
    const Ptr<Object_089382B0_1> node = allocate_memory(game, 0x18u, 4u);
    Class_08CD42B8_construct(game, address_of(node->method_table), address_of(name));
    node->method_table = methods_08CD4658;
    node->callback = 0x08A80F14u;
    const Ptr<hFunctionObject> wrapper = allocate_memory(game, 0x18u, 4u);
    hFunctionObject_construct(game, wrapper, node);
    put(game, holder, wrapper);
    Holder_copy(game, self, holder);
    Symbol_release(game, &name.symbol);
}

// Looks up (a1, a2) and, when the result is held and found in the map at a1+0x14, copies the entry's two holders into the
// object of the holder a0. Returns a0.
GT_FUNCTION(0x08A8207Cu, find_entry_as_pair, Void, (Game &game, Ptr<u32> object, Ptr<Object_08A80F84> list, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, created, 0u);
    GT_LOCAL(u32, found, 4u);
    func_08A983D8(game, object, &g_empty_holder);
    assign_converted_value(game, address_of(found), list, key);
    if (found != 0u) {
        const Ptr<Object_08A8207C_entry> entry = find_predicate_map_node(game, address_of(list->root), address_of(found));
        if (list + 0x18u != entry) {
            ArrayObject_make(game, &created, 2u);
            if (object != address_of(created)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(object), created);
            gt_core_holder_destroy(game, &created);
            Ptr<Object_08A8207C_target> target = word(game, *object + 0x14u);
            if (target != entry + 0x10u) {
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), entry->key);
                target = word(game, *object + 0x14u);
            }
            if (target + 4u != entry + 0x14u) {
                gt_core_holder_reset(game, target + 4u, entry->f14);
            }
        }
    }
    gt_core_holder_destroy(game, &found);
}

// Class setup of the object a0: refreshes its +0x38 and registers its properties and methods by name.
GT_FUNCTION(0x08A823E4u, hMap_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    replace_field_38_099(game.rt, game.ctx, object, text_08CB1628, frame.at(0x0u));
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A81508u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A81548u);
    static constexpr u32 kMethods[][2] = {
        {text_08CB162C, 0x08A81838u}, {text_08CB1634, 0x08A81F34u}, {text_08CB163C, 0x08A815B8u},
        {text_08CB1644, 0x08A82014u}, {text_08CB164C, 0x08A82170u}, {text_08CB1654, 0x08A81E4Cu},
    };
    for (const auto &method : kMethods) {
        register_native_method(game, object, method[0], method[1]);
    }
    return register_attribute_with_one_handler(game, object, text_08CB165C, 0x08A8163Cu, 0u);
}

// Class setup of the object a0: refreshes its +0x38 and registers two members, each described by a pair of words.
GT_FUNCTION(0x08A87558u, hFunctionObject_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C2A53C_2, local_8, 8u);
    GT_LOCAL(Object_08C2A53C_2, local_10, 0x10u);
    const u32 text = frame.at(0x4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 method = table->registration_method;
    String_from_text(game, text, text_08CB194C, frame.at(0x1u));
    call_address(game, method, {object, text});
    release_text_099(game.rt, game.ctx, word(game, text), frame.at(0x0u));
    const Ptr<Object_08808D54> found = hObject_the_class(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);

    const u32 first_low = method_08C8F4F4[0u];
    const u32 first_high = g_08C8F4F8;
    put(game, object + 0x38u, found);
    local_10.f0 = first_low;
    local_10.f4 = first_high;
    register_function_object_member_pair(game, object, table_08CF6FC0, &local_10);

    const u32 second_high = g_08C8F4F0;
    const u32 second_low = method_08C8F4EC[0u];
    local_8.f0 = second_low;
    local_8.f4 = second_high;
    return register_function_object_member_pair(game, object, table_08CF6F9C, &local_8);
}

// Native method: asks the object *a3 twice for its virtual +0x54, combines the second answer with the float at a0+0x14
// through 0x08B6728C and stores the result as a new float object in the holder a1.
GT_FUNCTION(0x08A882A0u, compute_float_remainder_3, Word, (Game &game, Ptr<Object_08A882A0> descriptor, u32 destination, u32, Ptr<Object_08A882A0_3> object_holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, result, 0u);

    Ptr<Object_08A882A0_object> object = object_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A882A0_table> table = object->method_table;
    u32 method = table->method;
    low_word_before(game, table);
    call_address(game, method, {object});

    object = object_holder->f0;
    const float base = descriptor->base_value;
    if (object == 0u) gt_core_null_object_check(game);
    table = object->method_table;
    method = table->method;
    low_word_before(game, method);
    const float asked = call_pointer(game, method, {object}).f0;
    const float combined = compute_float_remainder_checked(game, base, asked);

    adhoc_new_float_object(game, address_of(result), combined);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &result);
}

// Native method: stores in the holder a1 a new bool, "float at a0+0x14 <= what the object *a3 returns from virtual +0x54".
GT_FUNCTION(0x08A886C8u, compare_float_virtual_less_equal, Word, (Game &game, Ptr<Object_08A886C8> self, u32 destination, u32, Ptr<Object_08A886C8_3> object_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, result, 0u);

    const Ptr<Object_08A886C8_object> object = object_holder->f0;
    const float limit = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A886C8_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    const float asked = call_pointer(game, method, {object}).f0;

    adhoc_new_bool_object(game, address_of(result), limit <= asked ? 1u : 0u);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &result);
}

// Class setup of the object a0: refreshes its +0x38, registers accessors, then registers each 0xC-byte entry (name and two
// words) of a stack copy of the table at 0x08C8F518 until the name starts with the end word at 0x08CF6FDC.
GT_FUNCTION(0x08A889E4u, hFloat_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x120u);
    replace_field_38_099(game.rt, game.ctx, object, text_08CB19CC, frame.at(0x0u));
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A889A0u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A87DC4u);
    register_attribute(game, object, text_08CB19D4, 0x08A8781Cu, 0x08A8781Cu);

    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) {
        put(game, frame.at(0x8u + offset), word(game, data_hfloat_member_entries + offset));
    }
    u32 entry = frame.at(0x8u);
    Ptr<Object_08C2A6F4_1> name = word(game, entry);
    u32 end_word = g_empty_symbol;
    u32 first_word = name->f0;
    while (first_word != end_word) {
        register_object_with_method_pair(game, object, name, entry + 4u);
        entry += 0xCu;
        name = word(game, entry);
        end_word = g_empty_symbol;
        first_word = name->f0;
    }
    return first_word;
}

// Destructor of the object a0: stops the handle at +0x138 (flag +0x144), destroys the member at +0x20, releases the text at
// +0x1C and runs the base destructor 0x08A72308.
GT_FUNCTION(0x08A89308u, hFileStream_destroy, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08A88C48_table>(methods_of_hFileStream);
    close_file_stream_state(game, self);
    const u32 owns_handle = u8_at(game, self + 0x144u);
    if (owns_handle != 0u) {
        const Ptr<u8> handle = self->buffer.archive_data.file_request.method_table;
        if (handle != 0u) operator_delete_array(game, handle);
    }
    Class_08CD7B80_destroy(game, address_of(self->buffer));
    release_text_099(game.rt, game.ctx, self->text, frame.at(0x0u));
    return func_08A72308(game, pointer_cast<hStream>(self));
}

// Allocates a 0x148-byte object, constructs it with a1 and hands it to 0x08A71E10 for the holder a0.
GT_FUNCTION(0x08A8956Cu, hFileStream_new_object_for_2, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    const u32 holder = frame.at(0x0u);
    const Ptr<Object_08A88C48> block = allocate_memory(game, 0x148u, 4u);
    hFileStream_construct(game, block, source);
    put(game, holder, block);
    return func_08A71E10(game, self, holder);
}

// Class setup of the object a0: refreshes its +0x38 and registers its properties and accessors.
GT_FUNCTION(0x08A89B78u, hException_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    replace_field_38_099(game.rt, game.ctx, object, text_08CB1B08, frame.at(0x0u));
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A89E08u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A8A034u);
    return register_attribute(game, object, text_08CB1B14, 0x08A89C9Cu, 0x08A89F5Cu);
}

} // namespace gt::game
