// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of the reference-counted string whose text pointer is at `holder`; the shared empty string is left alone.
void release_string(Game &game, u32 holder) {
    const u32 text = word(game, holder);
    const u32 block = text - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

} // namespace

// Writes to `out` the colour name: looks up the holder for `source`, converts its object to text and assigns that to `out`.
GT_FUNCTION(0x08855B74u, MCarParameter_getColorName, Void, (Game &game, u32 out, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local, 0xCu);
    GT_LOCAL(Object_08B85EB8, record, 4u);
    GT_LOCAL(u32, text_local, 8u);
    mCarParameter_holder_from(game, &local, source);
    const Ptr<Object_0881B068> holder = local;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, holder);
    gt_core_holder_destroy(game, &local);
    const u32 value = get_selected_color_name_2(game, converted);
    String_from_text(game, &record, value, frame.at(1u));
    StringObject_make(game, &text_local, pointer_cast<u32>(&record));
    if (out != address_of(text_local)) gt_core_holder_reset(game, out, text_local);
    gt_core_holder_destroy(game, &text_local);
    release_string(game, address_of(record));
}

// Builds temporary holders and strings on the stack, formats a message with the current entry's name and number and the
// string at `source`, hands it to the entry, and passes the result to 0x08B88F44(object, ...).
GT_FUNCTION(0x08A5CD48u, format_message_with_trace, Void, (Game &game, u32 object, u32, u32, u32, u32, Ptr<u32> source)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_08B85EB8, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A76764, local_10, 0x10u);
    GT_LOCAL(u32, local_18, 0x18u);
    String_from_text(game, &local_4, table_08C8EA6C, frame.at(0x1u));
    hStringStream_new_object_for(game, address_of(local_8), address_of(local_4));
    release_string(game, address_of(local_4));
    hTextWriter_new_object_for_2(game, address_of(local_C), address_of(local_8));
    func_08A76764(game, &local_10, address_of(local_C));
    const Ptr<Object_08A62908> entry = Ptr<Object_08A5CD48_given>(get_current_thread_object(game))->f0;
    u32 number = 0u;
    if (entry != 0u) {
        const u32 label = entry->label;
        libc_strncpy(game, frame.at(0x1Cu), label != 0u ? label : text_08CAFFC4.address, 0x80u);
        put8(game, frame.at(0x9Bu), 0u);
        number = entry->number;
    }
    print_indented_format(game, pointer_cast<Object_08A62908_1>(&local_10), text_08CAFFD0, u32(*source), frame.at(0x1Cu), number, source);
    if (entry != 0u) print_entries_in_reverse(game, entry, pointer_cast<Object_08A62908_1>(&local_10));
    String_copy(game, object, local_8 + 0x1Cu);
    gt_core_holder_destroy(game, &local_18);
    gt_core_holder_destroy(game, &local_C);
    gt_core_holder_destroy(game, &local_8);
}

} // namespace gt::game
