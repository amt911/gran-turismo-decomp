// Functions that share the helpers of this file.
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
    func_08A69B3C(game, text, name);
    func_08A7BFD0(game, writer, field, text);
    func_08A69D68(game, text);
}

} // namespace

// Gets the writer of `object` and, under the heap lock, logs its fields +0x20..+0x34, releasing the members at +0x20.
GT_FUNCTION(0x089A71C8u, func_089A71C8, Void, (Game &game, u32 object, u32 context)) {
    Frame frame(game, 0x50u);
    const u32 writer = func_089A717C(game, object);
    if (writer == 0u) return;
    const u32 table = word(game, writer);
    low_word_before(game, table);
    call_address(game, word(game, table + 0x160u), {writer, context});
    gt_libc_page_heap_heap_lock(game, 0x08CF4994u);

    log_field(game, writer, object + 0x20u, 0x08CA4F9Cu, frame.at(0x14u));
    const u32 first = word(game, object + 0x20u);
    if (first != 0u) release_member(game, first);

    log_field(game, writer, object + 0x24u, 0x08CA4FACu, frame.at(0x10u));
    if (word(game, object + 0x24u) != 0u) {
        const u32 second = word(game, object + 0x20u);
        if (second == 0u) gt_core_null_object_check(game);
        release_member(game, second);
    }

    log_field(game, writer, object + 0x28u, 0x08CA4FB4u, frame.at(0x0Cu));
    log_field(game, writer, object + 0x2Cu, 0x08CA4FC4u, frame.at(0x08u));
    log_field(game, writer, object + 0x30u, 0x08CA4FD4u, frame.at(0x04u));
    log_field(game, writer, object + 0x34u, 0x08CA4FE4u, frame.at(0x00u));
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
}

} // namespace gt::game
