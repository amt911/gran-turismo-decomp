// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the virtual method at +0x1B8 of the table of `member`, with v0 holding the table.
void release_member(Game &game, u32 member) {
    const u32 table = word(game, member);
    low_word_before(game, table);
    call_address(game, word(game, table + 0x1B8u), {member});
}

// Builds a short-lived text from `name` at `text`, hands it with the field at `field` to the writer, and destroys it.
void log_field(Game &game, u32 writer, u32 field, u32 name, u32 text) {
    Symbol_from_text(game, text, name);
    lookup_named_value_by_key(game, writer, field, text);
    Symbol_release(game, text);
}

} // namespace

// Gets the writer of `object` and, under the heap lock, logs its fields +0x20..+0x34, releasing the members at +0x20.
GT_FUNCTION(0x089A71C8u, log_and_release_members, Void, (Game &game, Ptr<mRootTransition> object, Ptr<Object_08809BB0_1> context)) {
    GT_FRAME(0x50u);
    const Ptr<Object_089A71C8_writer> writer = mRootTransition_root_window(game, object);
    if (writer == 0u) return;
    const Ptr<Object_089A71C8_table> table = writer->table;
    low_word_before(game, table);
    call_address(game, table->method, {writer, context});
    gt_libc_page_heap_heap_lock(game, data_root_transition_lock);

    log_field(game, writer, object + 0x20u, text_08CA4F9C, frame.at(0x14u));
    const Ptr<Object_089A71C8_first> first = object->first_member;
    if (first != 0u) release_member(game, first);

    log_field(game, writer, object + 0x24u, text_08CA4FAC, frame.at(0x10u));
    if (object->f24 != 0u) {
        const Ptr<Object_089A71C8_first> second = object->first_member;
        if (second == 0u) gt_core_null_object_check(game);
        release_member(game, second);
    }

    log_field(game, writer, object + 0x28u, text_08CA4FB4, frame.at(0x0Cu));
    log_field(game, writer, object + 0x2Cu, text_08CA4FC4, frame.at(0x08u));
    log_field(game, writer, object + 0x30u, text_08CA4FD4, frame.at(0x04u));
    log_field(game, writer, object + 0x34u, text_08CA4FE4, frame.at(0x00u));
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
}

} // namespace gt::game
