// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Clears four 0x28-byte name records at 0x08CDD6E4, then initialises four 0x84-byte records at 0x08CE9C88: each is zeroed, bytes of
// the table at 0x08CDD700 become scaled floats, and the name is attached.
GT_FUNCTION(0x088F574Cu, init_suspension_records, Word, (Game &game)) {
    GT_FRAME(0x30u);
    const float scale = float_of(0x451F6000u);
    for (u32 index = 0u; index != 4u; ++index) reset_and_cap_bytes(game, &g_suspension_records + index * 0x28u, 0u);
    Ptr<Object_0893A854_1> name = &g_suspension_records;
    Ptr<Object_0893A854> record = &g_suspension_record;
    Ptr<Object_088F574C_table> table = &g_suspension_table;
    u32 attached = 0u;
    for (u32 step = 0u; step != 4u; ++step) {
        gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x84u);
        const float first = static_cast<float>(table->f0) / scale;
        build_curve_from_bytes(game, record, name, 0u, float_of(0x3CC6F2D5u), first);
        const float second = static_cast<float>(table->f1) / scale;
        const float third = static_cast<float>(table->f2) / scale;
        build_two_sided_curve(game, record, name, 0u, float_of(0x3C5BE3F9u), second, third);
        attached = compute_suspension_terms(game, record, name);
        ++record;
        ++name;
        ++table;
    }
    return attached;
}

// Opens the file named from self+0xC plus a suffix and, for the record picked in self+0x1F4, reads it into a new buffer and stores the
// record's +8 word in *slot. `mode`, `second` and `third` are passed through. Gives the buffer, or 0.
GT_FUNCTION(0x08937918u, read_record_data_from_file, Word, (Game &game, Ptr<Object_08937918> self, u32 mode, u32 second, u32 third, Ptr<Object_08937918_4> slot)) {
    GT_FRAME(0x240u);
    const Ptr<Object_08938E50> records = address_of(self->records);
    // Called by address: the a1 it leaves behind is the next call's second argument.
    const GuestResult busy = call_address(game, 0x0893656Cu, {self, mode, second, third});
    const u32 prepared = func_08936578(game, self, busy.a1, second, third);
    if (busy.v0 != 0u) return 0u;
    const u32 choice = find_entry_index_by_key_2(game, records, prepared);
    if (choice == 0xFFFFFFFFu) return 0u;
    const Ptr<Object_08937918_record> record = func_08938EF0(game, records, choice);
    const u32 file = frame.at(0x108u);
    GT_LOCAL(u8, path, 8u);
    Class_08CD7B80_construct(game, file);
    libc_strcpy(game, address_of(path), self + 0xCu);
    append_c_string_at_end(game, &path, text_08CA2220);
    Ptr<Object_0880D054_2> buffer = 0u;
    if (signed_of(func_08B0C99C(game, file, address_of(path), 0u, 0u)) >= 0) {
        seek_file(game, file, 0u, record->offset, 0u);
        buffer = func_08937AF4(game, record->f8);
        GT_LOCAL(u32[2], request, 0u);  // {buffer, size}
        request[1] = record->f8;
        request[0] = buffer;
        forward_value_with_flag(game, file, address_of(request[0]));
        close_and_release_file(game, file);
        slot->f0 = record->f8;
    }
    Class_08CD7B80_destroy(game, file);
    return buffer;
}

// Destroys a panel object without freeing it: resets its two tables of functions, destroys the member at +0x10C and the elements of
// the three vectors at +0x100, +0xF4 and +0xE8, frees their storage and ends with the base destructor. `self` is the panel.
GT_FUNCTION(0x08A08B2Cu, mColorFace_destroy_2, Word, (Game &game, Ptr<Object_089E1F4C> self)) {
    self->method_table = methods_of_mColorFace;
    self->second_method_table = methods_08CBC4C0;
    GT_FRAME(0x20u);
    destroy_range_and_free(game, address_of(self->face_color));
    destroy_element_range_2(game, self->f100.f0, self->f100.f4);
    if (const u32 data = self->f100.f0; data != 0u) gt_libc_free(game, data);
    for (const u32 vector : {244u, 232u}) {
        func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
        if (const u32 data = word(game, self + vector); data != 0u) free_memory(game, data);
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

} // namespace gt::game
