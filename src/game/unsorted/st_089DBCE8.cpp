// Structured rewrites of functions from 089DBCE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/089E.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBCE8 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_352(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Checks that `object` is not null (0x08CA752C is the class name) and then runs its virtual +0x50 with the table in v1.
static void call_checked_352(Runtime &rt, AllegrexContext &ctx, u32 object, std::initializer_list<u32> arguments) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA752C});
    const u32 table = word(rt, object);
    call_pointer(rt, ctx, word(rt, table + 0x50u), arguments);
}

} // namespace

} // namespace st_089DBCE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DBCE8;

// When count > 0: 0x089E1104 fills the frame slot from source, the object at word(a3) gets its virtual +0x54 run (result f0), then
// 0x089E0550 runs on the object in the slot with (3, 0 and f0) and (2, 1.0 and f0); 0x08A5B9EC releases the slot.
GT_FUNCTION(0x089E126Cu, set_second_corner_pair_coords, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_089E126C_3> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_089E0550_2, local_4, 4u);
    GT_LOCAL(Object_089E0550_2, local_C, 0xCu);
    GT_LOCAL(u32, slot, 0u);
    if (signed_of(count) <= 0) return;
    mImageFace_holder_from(game, address_of(slot), source);
    const Ptr<Object_089E126C_object> object = out->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float first = call_pointer(game, object->method_table->f54, {object}).f0;
    const Ptr<mImageFace> node = slot;
    local_C.first_coordinate = 1.0f;
    local_C.second_coordinate = first;
    bits(local_4.first_coordinate) = 0u;
    local_4.second_coordinate = first;
    if (node == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, node, 3u, &local_4);
    const Ptr<mImageFace> second = slot;
    if (second == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, second, 2u, &local_C);
    gt_core_holder_destroy(game, &slot);
}

// Builds the name 0x08C8D41C with bit 9 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
GT_FUNCTION(0x089E1674u, mImageFace_get_tex_func_name, Word, (Game &game, u32 self, Ptr<Object_089E1674_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, scratch, 4u);
    set_entries_and_count_2(game, &scratch, data_tex_func_names);
    const u32 value = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&scratch), bit_field(record->tex_func_index, 9u, 1u));
    String_from_text(game, self, value, frame.at(0u));
    return self;
}

// Builds the name 0x08C8D42C with bit 8 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
GT_FUNCTION(0x089E16E0u, mImageFace_get_tex_wrap_name_y, Word, (Game &game, u32 self, Ptr<Object_089E16E0_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, scratch, 4u);
    set_entries_and_count_2(game, &scratch, data_tex_wrap_names);
    const u32 value = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&scratch), bit_field(record->tex_wrap_y_index, 8u, 1u));
    String_from_text(game, self, value, frame.at(0u));
    return self;
}

// Builds the name 0x08C8D42C with bit 7 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
GT_FUNCTION(0x089E174Cu, mImageFace_get_tex_wrap_name_x, Word, (Game &game, u32 self, Ptr<Object_089E174C_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, scratch, 4u);
    set_entries_and_count_2(game, &scratch, data_tex_wrap_names);
    const u32 value = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&scratch), bit_field(record->tex_wrap_x_index, 7u, 1u));
    String_from_text(game, self, value, frame.at(0u));
    return self;
}

// With a positive count (count): the source at word(a3) (virtual +0xC) formats a string into the frame, 0x089E1104 builds a
// value from a1 into the frame, 0x089E1C08(value, text, word(text - 0xC)) uses them, the value is destroyed and the
// string released. Returns the last callee's v0.
GT_FUNCTION(0x089E2788u, load_image_from_source, Void, (Game &game, u32, u32 destination, u32 count, Ptr<Object_089E2788_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(count) <= 0) return;
    const u32 source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {frame.at(8u), source});
    mImageFace_holder_from(game, address_of(local_4), destination);
    const Ptr<Object_089E1C08> made = local_4;
    if (made == 0u) gt_core_null_object_check(game);
    const u32 text = word(game, frame.at(8u));
    load_image_from_data_block(game, made, text, word(game, text - 0xCu));
    gt_core_holder_destroy(game, &local_4);
    release_string_352(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
}

// Formats into the frame through the virtual +8 of the object (a1) with the descriptor at frame +0xC, 0x089ECF44 builds
// a string from the result into frame +4, 0x08B855E0 stores it at self + 0x1AC and the three temporaries are released.
GT_FUNCTION(0x089E3AC0u, mImageFace_load_MImageFace_shadow_path, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E3AC0_1> object)) {
    const Ptr<u32> target = address_of(self->shadow_path);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    const u32 empty_header = &g_empty_string_table;
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_header);
    second = empty_header;
    put(game, frame.at(0xCu), methods_08CCD9D8);
    put(game, frame.at(0x18u), address_of(second));
    const Ptr<Object_089E3AC0_table> table = object->method_table;
    call_pointer(game, table->f8, {object, frame.at(0xCu), table});
    put(game, frame.at(0xCu), methods_08CCD990);
    release_string_352(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(2u));
    copy_string_2(game, address_of(first), object, &second);
    String_assign(game, target, &first);
    release_string_352(game.rt, game.ctx, first, frame.at(1u));
    const u32 last = second;
    release_string_352(game.rt, game.ctx, last, frame.at(0u));
}

// The same as 0x089E3AC0 with the object's +0x1A8 as the target of the formatted text.
GT_FUNCTION(0x089E3C0Cu, mImageFace_load_MImageFace_emission_path, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E3C0C_1> object)) {
    const Ptr<u32> target = address_of(self->emission_path);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    const u32 empty_header = &g_empty_string_table;
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_header);
    second = empty_header;
    put(game, frame.at(0xCu), methods_08CCD9D8);
    put(game, frame.at(0x18u), address_of(second));
    const Ptr<Object_089E3C0C_table> table = object->method_table;
    call_pointer(game, table->load_method, {object, frame.at(0xCu), table});
    put(game, frame.at(0xCu), methods_08CCD990);
    release_string_352(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(2u));
    copy_string_2(game, address_of(first), object, &second);
    String_assign(game, target, &first);
    release_string_352(game.rt, game.ctx, first, frame.at(1u));
    const u32 last = second;
    release_string_352(game.rt, game.ctx, last, frame.at(0u));
}

// Locks the heap, and for an index (a1) >= 0 below the object's count returns the record 0x089E5A1C(self, index)'s signed
// halfword at +0x20 (else 0), then unlocks and returns it.
GT_FUNCTION(0x089E716Cu, get_item_short_value, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_icon_box_items_mutex);
    s32 result = 0;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(get_item_count(game, self))) {
        const Ptr<Object_089E716C_record> record = get_current_array_element_2(game, self, index);
        result = record->short_value;
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_icon_box_items_mutex);
    return static_cast<u32>(result);
}

} // namespace gt::game
