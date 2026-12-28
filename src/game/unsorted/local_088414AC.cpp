// Functions that share the helpers of this file.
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
    const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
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
    Frame frame(game, 0x90u);
    if (count <= 0) return;
    u32 object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_virtual(game, object, 0x0Cu, {frame.at(0x10u), object});
    const u32 list = frame.at(0x14u);
    const u32 name = frame.at(0x1Cu);
    const u32 key_string = frame.at(0x18u);
    const u32 element = frame.at(0x0Cu);
    u32 used = 0u;
    const u32 entries = SpecDB_get_car_label_count(game);
    func_08A98C1C(game, list, entries);
    if (signed_of(entries) > 0) {
        u32 index = 0u;
        do {
            const u32 status = func_0893119C(game, index, name, 0x40u);
            if (signed_of(status) < 0) {
                ++index;
                continue;
            }
            const u64 key = func_08930170(game, name);
            adhoc_new_long_object(game, key_string, name, static_cast<u32>(key), static_cast<u32>(key >> 32));
            const Ptr<u8> mapped = func_0883B7F8(game, 1u, key_string);
            const u32 found = gt_libc_strcmp(game, word(game, frame.at(0x10u)), mapped);
            object = word(game, frame.at(0x14u));
            if (found == 0u) {
                if (object == 0u) (void)gt_core_null_object_check(game);
                func_08B85EB8(game, frame.at(8u), name, frame.at(2u));
                func_08A6D2D4(game, element, frame.at(8u));
                const u32 destination = Ptr<Object_088414AC_object>(object)->f14 + used * 4u;
                if (destination != element) (void)gt_core_holder_reset(game, destination, word(game, frame.at(0xCu)));
                gt_core_holder_destroy(game, element);
                release_wide_string(game, word(game, frame.at(8u)), 0x08D74FD0u, frame.at(1u), 0x08B8542Cu);
                ++used;
            }
            gt_core_holder_destroy(game, key_string);
            ++index;
        } while (entries != index);
    }
    object = word(game, frame.at(0x14u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 spare = frame.at(4u);
    const Ptr<Object_088414AC_vector> vector = address_of(Ptr<Object_088414AC_object_v2>(object)->f14);
    func_08A76AA0(game, spare);
    const u32 size = static_cast<u32>(signed_of(vector->f4 - Ptr<Object_088414AC_object_v2>(object)->f14.f0) >> 2);
    const u32 first = Ptr<Object_088414AC_object_v2>(object)->f14.f0;
    if (used < size) {
        func_08B85798(game, pointer_cast<Object_089E8408_current>(vector), first + (used << 2), Ptr<Object_088414AC_object_v2>(object)->f14.f4);
    } else {
        func_08B85F30(game, pointer_cast<Object_089E8408_current>(vector), Ptr<Object_088414AC_object_v2>(object)->f14.f4, used - size, spare);
    }
    gt_core_holder_destroy(game, spare);
    if (out != list) (void)gt_core_holder_reset(game, out, word(game, frame.at(0x14u)));
    gt_core_holder_destroy(game, list);
    release_wide_string(game, word(game, frame.at(0x10u)), 0x08D74FD0u, frame.at(0u), 0x08B8542Cu);
}

} // namespace gt::game
