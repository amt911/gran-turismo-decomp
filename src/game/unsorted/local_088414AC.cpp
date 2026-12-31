// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_wide_string(Game &game, u32 data, u32 empty_cell, u32 flag_slot, u32 destroy) {
    if (data - 0xCu == empty_cell) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (signed_of(references) > 0) return;
    call_address(game, destroy, {data - 0xCu, flag_slot});
}

} // namespace

// ---------------------------------------------------------------------------------------------------
// 0x088414AC (out = a0, count = a1, holder = a2): append up to `count` entries to the vector at holder's object.
// A non-positive count returns at once. The object at word(holder) (reported through 0x08A5BB7C when null) is copied
// into frame+0x10 by its virtual 0xC; 0x08931090 counts the entries and 0x08A98C1C binds them to the copy's +0x14.
// For each index 0x0893119C fills the 0x40-byte name at frame+0x1C (a negative answer skips it); 0x08930170 turns
// the name into a value pair that 0x08A5DEE8 stores at frame+0x18, 0x0883B7F8 maps it and 0x08B35FD8 looks it up.
// A miss appends: 0x08B85EB8 builds the element at frame+8, 0x08A6D2D4 copies it to frame+0xC and it is moved into
// the vector's slot (0x08A5BAD8) before both temporaries are released; the frame+8 string is released in place
// (0x08B60804 then 0x08B8542C, the empty cell 0x08D74FD0). After the loop the vector is resized to the number
// appended (0x08B85798 / 0x08B85F30 through the spare at frame+4) and the copy at frame+0x14 gets `out` (or is
// released). v0 is the last call's answer.
GT_FUNCTION(0x088414ACu, MSpecDB_getTunerCarLabelList, Void, (Game &game, u32 out, s32 count, Ptr<Object_088414AC_2> holder)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    if (count <= 0) return;
    u32 object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_virtual(game, object, 0x0Cu, {address_of(local_10), object});
    GT_LOCAL(u32, list, 0x14u);
    GT_LOCAL(Object_08838DA8_1, name, 0x1Cu);
    GT_LOCAL(u32, key_string, 0x18u);
    GT_LOCAL(u32, element, 0xCu);
    u32 used = 0u;
    const u32 entries = SpecDB_get_car_label_count(game);
    ArrayObject_make(game, &list, entries);
    if (signed_of(entries) > 0) {
        u32 index = 0u;
        do {
            const u32 status = func_0893119C(game, index, address_of(name), 0x40u);
            if (signed_of(status) < 0) {
                ++index;
                continue;
            }
            const u64 key = find_value_with_fallback(game, &name);
            adhoc_new_long_object(game, &key_string, address_of(name), static_cast<u32>(key), static_cast<u32>(key >> 32));
            const Ptr<u8> mapped = get_tuner_for_slot(game, 1u, address_of(key_string));
            const u32 found = gt_libc_strcmp(game, local_10, mapped);
            object = list;
            if (found == 0u) {
                if (object == 0u) (void)gt_core_null_object_check(game);
                String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), pointer_cast<u8>(&name), frame.at(2u));
                StringObject_make(game, &element, &local_8);
                const u32 destination = Ptr<Object_088414AC_object>(object)->f14 + used * 4u;
                if (destination != address_of(element)) (void)gt_core_holder_reset(game, destination, element);
                gt_core_holder_destroy(game, &element);
                release_wide_string(game, local_8, &g_empty_string_sentinel, frame.at(1u), 0x08B8542Cu);
                ++used;
            }
            gt_core_holder_destroy(game, &key_string);
            ++index;
        } while (entries != index);
    }
    object = list;
    if (object == 0u) (void)gt_core_null_object_check(game);
    GT_LOCAL(u32, spare, 4u);
    const Ptr<Object_088414AC_vector> vector = address_of(Ptr<Object_088414AC_object_v2>(object)->f14);
    Holder_make_empty(game, address_of(spare));
    const u32 size = static_cast<u32>(signed_of(vector->end - Ptr<Object_088414AC_object_v2>(object)->f14.f0) >> 2);
    const u32 first = Ptr<Object_088414AC_object_v2>(object)->f14.f0;
    if (used < size) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(vector), first + (used << 2), Ptr<Object_088414AC_object_v2>(object)->f14.end);
    } else {
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(vector), Ptr<Object_088414AC_object_v2>(object)->f14.end, used - size, &spare);
    }
    gt_core_holder_destroy(game, &spare);
    if (out != address_of(list)) (void)gt_core_holder_reset(game, out, list);
    gt_core_holder_destroy(game, &list);
    release_wide_string(game, local_10, &g_empty_string_sentinel, frame.at(0u), 0x08B8542Cu);
}

} // namespace gt::game
