// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A71844 {

using namespace gt::game::structured;

namespace {

// Shared helpers for the 08A71844..08A77BE4 batch.

// Releases the copy-on-write string whose characters are at `characters` (header 0xC bytes before, count at characters - 4)
// and frees it after the last use. The shared empty string 0x08D74FD0 is left alone.
static void release_string_374(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

} // namespace st_08A71844
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A71844;

// (source, holder, -, object): reads the s16 at source + 0x14, multiplies it by the object's virtual +0x38 result and
// puts the integer product into `holder` through a scratch (0x08A85B1C + holder_reset), then destroys the scratch.
GT_FUNCTION(0x08A736A8u, multiply_signed_half_by_boxed, Word, (Game &game, Ptr<Object_08A736A8> source, u32 holder, u32, Ptr<Object_08A736A8_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 list = object->list;
    const s32 field = source->f14;
    if (list == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, list, 0x38u, {list}).v0;
    const u32 product = static_cast<u32>(static_cast<s64>(field) * signed_of(value));
    adhoc_new_integer_object(game, address_of(local_0), product);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// (result, object): builds the description text of `object` (0x08AAB5DC builder, name, member at +0x14 via virtual +0xC
// or "none", suffix 0x08CB0C5C), stores it through 0x08B88F44 into `result` and releases the temporaries. Returns result.
GT_FUNCTION(0x08A7481Cu, Class_08CD3A18_build_description_text, Word, (Game &game, Ptr<Object_08A74418> result, Ptr<Object_08A7481C_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, builder, 8u);
    GT_LOCAL(u32, holder, 4u);
    func_08AAB5DC(game, &builder);
    append_c_string_3(game, address_of(builder), text_08CB0C40);
    const u32 label = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 stream = append_c_string_3(game, address_of(builder), label);
    append_c_string_3(game, stream, table_build_description_stream_text);
    const u32 member = object->member;
    if (member == 0u) {
        append_c_string_3(game, address_of(builder), text_08CB0C54);
    } else {
        call_virtual(game, member, 0xCu, {address_of(holder), member});
        append_text_3(game, address_of(builder), address_of(holder));
        release_string_374(game.rt, game.ctx, holder, frame.at(1u));
    }
    append_c_string_3(game, address_of(builder), table_build_description_builder_text);
    const Ptr<u32> text = func_08AAB540(game, &builder);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    release_string_374(game.rt, game.ctx, builder, frame.at(0u));
    return result;
}

// (self, holder, name, arg): runs 0x08A98220(self, holder, name, arg), sets the vtable to 0x08CD3AE8, builds
// the name string (0x08A7F8E8), copies it and appends the object at word(holder) + 4 (with its strlen) into a third
// string that 0x08A69654 stores at self + 0x14, releases the three strings and calls 0x08A76ABC(self + 0x18, arg).
GT_FUNCTION(0x08A75738u, Class_08CD3AE8_construct_2, Void, (Game &game, Ptr<Object_08A7531C> self, Ptr<Object_08A75738_1> holder, Ptr<Object_08808D54> name, Ptr<u32> arg)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    Class_08CD4730_construct(game, address_of(self->method_table), holder);
    self->method_table = methods_08CD3AE8;
    build_qualified_path(game, &local_4, name, 0u, text_08CB0D94);
    String_copy(game, pointer_cast<Object_08B88F44>(&local_8), &local_4);
    String_append_text(game, pointer_cast<Object_08BEED1C>(&local_8), text_08CB0D94, 2u);
    const Ptr<u8> object = holder->f0->f4;
    String_copy(game, pointer_cast<Object_08B88F44>(&local_C), &local_8);
    const u32 size = gt_libc_strlen(game, object);
    String_append_text(game, pointer_cast<Object_08BEED1C>(&local_C), object, size);
    set_interned_name(game, self + 0x14u, address_of(local_C));
    release_string_374(game.rt, game.ctx, local_C, frame.at(2u));
    release_string_374(game.rt, game.ctx, local_8, frame.at(1u));
    release_string_374(game.rt, game.ctx, local_4, frame.at(0u));
    Holder_copy_3(game, self + 0x18u, arg);
}

// (self, arg): zeroes the three words of self, allocates 4 bytes (0x08A5BC20), stores the block at +0, +4 and
// block + 4 at +8, runs the initialisers on frame + 4 and the block (0x08C251D0(block, 1, frame+4, frame)), stores
// word(self) + 4 at +4 and calls 0x08A6A23C(block, arg). Returns that call's result.
GT_FUNCTION(0x08A75B38u, construct_single_element_vector, Word, (Game &game, Ptr<Object_08A75B38> self, Ptr<Object_08A6A23C_1> arg)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    const Ptr<u32> block = allocate_memory(game, 4u, 4u);
    self->f8 = block + 4u;
    self->f0 = block;
    self->f4 = block;
    get_global_reference(game, &local_4);
    fill_construct_symbols_2(game, block, 1u, &local_4);
    Symbol_release(game, &local_4);
    const Ptr<u32> current = self->f0;
    self->f4 = current + 4u;
    return assign_reference_2(game, current, arg);
}

// (first, second): calls 0x08C252FC when they differ, then returns `first`.
GT_FUNCTION(0x08A75D88u, assign_symbol_vector, Void, (Game &game, Ptr<u32> first, Ptr<Object_08A75D88_1> second)) {
    GT_FRAME(0x10u);
    if (first != second) copy_assign_symbol_vector(game, first, second);
}

// (self, a1, a2, a3): dispatches virtual +0x24(self, a1), then tail-calls virtual +0x11C of the result with
// (result, a1, a2, a3).
GT_FUNCTION(0x08A76E94u, hObject_dispatch_to_class_method, Word, (Game &game, Ptr<Object_08808D54> self, u32 arg1, Ptr<Object_089BA6E8_2> arg2, Ptr<Object_08A76E94_3> arg3)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A76E94_result_v2> result = call_virtual(game, self, 0x24u, {self}).v0;
    const u32 next = result->f0->f11C;
    frame.close();
    low_word_before(game, result);
    return call_address(game, next, {result, arg1, arg2, arg3}).v0;
}

// (self, -, a2, arg): returns 1. When a2 == 1, 0x08A76ABC(frame) yields the object at frame + 0 (checked through
// 0x08A5BB7C with 0x08CB0E38 when null), calls its virtual +0xE8(object, arg) and destroys the holder at frame.
GT_FUNCTION(0x08A77BE4u, forward_single_argument, Word, (Game &game, u32, Ptr<u32> source, u32 mode, u32 arg)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 1u) return 1u;
    Holder_copy_3(game, address_of(local_0), source);
    const u32 owner = local_0;
    if (owner == 0u) gt_core_null_object_check(game);
    call_virtual(game, owner, 0xE8u, {owner, arg});
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game

