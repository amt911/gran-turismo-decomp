// Functions that share the helpers of this file.
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"


namespace gt::game {

using namespace structured;

// Destructor step: sets the table of `self`, releases it, then hands the word at +4 to 0x08937B04.
GT_FUNCTION(0x08931C6Cu, destroy_release_held_member, Void, (Game &game, Ptr<Object_08838DA8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67A8;
    release_held_member(game, self);
    const Ptr<Object_08931BB8_block> member = self->block;
    frame.close();
    func_08937B04(game, member);
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x089E4C98.
GT_FUNCTION(0x08A12834u, destroy_holder_and_continue_base, Word, (Game &game, Ptr<Object_08A1256C> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08A1256C_0>(methods_08CD03E0);
    release_holder_object_and_free(game, self);
    frame.close();
    return func_089E4C98(game, pointer_cast<Object_089E4AEC>(self));
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08A780B0.
GT_FUNCTION(0x08A20FA8u, mStreamPlayer_destroy_2, Word, (Game &game, Ptr<mStreamPlayer> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mStreamPlayer;
    detach_and_stop_playback(game, self);
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08A780B0.
GT_FUNCTION(0x08A450DCu, mBlob_destroy_2, Word, (Game &game, Ptr<mBlob> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    free_owned_buffer(game, self);
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08AD7DF8.
GT_FUNCTION(0x08AD590Cu, release_records_before_destroy, Word, (Game &game, Ptr<Object_08AD5834> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    self->entries[0u].f0 = methods_08CD6EA0;
    release_all_held_records(game, self);
    frame.close();
    return func_08AD7DF8(game, pointer_cast<Object_08AD7CC0>(self));
}

// Walks the voices of `object` (list at +0x18); each one whose owner (+8) matches the request's (+4) gets the message {8, request's value
// at +8} and is marked at +0x55. Returns whether the node that ended the walk has a negative word at +8.
GT_FUNCTION(0x08AE39C4u, send_command_8_to_owner_voices, Word, (Game &game, Ptr<Object_08AE3158> object, Ptr<Object_08AE39C4_1> request)) {
    GT_FRAME(0x60u);
    const Ptr<Object_08AE34A8> head = pointer_cast<Object_08AE34A8>(object->owner_list.next);
    const u32 value = request->f8;
    bool ended = signed_of(head->f8) < 0;
    Ptr<Object_08AE34A8> voice = ended ? nullptr : head;
    const u32 owner = request->f4;
    while (voice != 0u) {
        if (voice->f8 == owner) {
            put(game, frame.at(0u), 8u);
            put(game, frame.at(4u), value);
            dispatch_record_message(game, static_cast<u32>(voice->record_id), frame.at(0u));
            voice->busy_flag = 1u;
        }
        const Ptr<Object_08AE34A8> next = voice->link;
        ended = signed_of(next->f8) < 0;
        voice = ended ? nullptr : next;
    }
    return ended ? 1u : 0u;
}

// Numbers the tree in the 16-byte nodes at `base`: stores `count` (the depth) at +0xE of node `index`, visits the children (+8, +0xA;
// negative: none) and returns the largest depth reached.
GT_FUNCTION(0x08B26E14u, assign_node_depths, Word, (Game &game, Ptr<Object_08B26C84> base, u32 index, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B26C84> node = base + (index << 4);
    const s32 first = node->first_child;
    node->code_length = count;
    u32 result = count;
    if (first >= 0) result = assign_node_depths(game, base, static_cast<u32>(first), count + 1u);
    const s32 second = node->second_child;
    u32 other = count;
    if (second >= 0) other = assign_node_depths(game, base, static_cast<u32>(second), count + 1u);
    return result < other ? other : result;
}

// Seeks the file `fd` with sceIoLseek (offset low / high, whence). A seek with no retry pending while 0x08B2DE00 is non-zero answers
// 0x80020321:0; a negative high word with a retry pending starts another round; else the 64-bit answer.
GT_FUNCTION(0x08B33B30u, seek_file_with_retry, DoubleWord, (Game &game, u32 fd, u32 unused, u32 offset_low, u32 offset_high, u32 whence)) {
    GT_FRAME(0x20u);
    for (;;) {
        wait_until_not_busy(game);
        run_if_handle_in_table(game, fd);
        const s64 place = platform::lseek(game, fd, pair(offset_low, offset_high), whence);
        const bool retry = is_handle_in_table(game, fd) != 0u;
        if (!retry && func_08B2DE00(game) != 0u) return pair(0x80020321u, 0u);
        if (place >= 0 || !retry) return static_cast<u64>(place);
    }
}

} // namespace gt::game
