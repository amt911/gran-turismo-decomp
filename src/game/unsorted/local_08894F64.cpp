// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// While object+0x18 is clear and 0x21 bytes or more are free (object+4 - object+0xC), appends the 32 unaligned bytes at source to the
// buffer (object+0) and advances the count and the write pointer; flushes through 08894EC4 when under 0x20 bytes remain. 1 if copied.
GT_FUNCTION(0x08894F64u, append_record_to_buffer, Word, (Game &game, Ptr<Object_08894B70> object, u32 source)) {
    GT_FRAME(0x10u);
    if (object->is_done != 0u) return 0u;
    u32 copied = 0u;
    const u32 record = object->buffer_offset;
    u32 room = object->capacity - record;
    if (static_cast<s32>(room) >= 0x21) {
        u32 values[8];
        for (u32 i = 0u; i < 8u; ++i) values[i] = unaligned_word(game, source + 4u * i);
        const u32 base = record + object->header;
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, base + 4u * i, values[i]);
        copied = 1u;
        const u32 next = object->buffer_offset + 0x20u;
        const u32 count = object->record_count;
        room = object->capacity - next;
        object->record_count = count + 1u;
        object->buffer_offset = next;
    }
    if (static_cast<s32>(room) < 0x20) {
        object->f10 = object->record_count;
        write_header_once(game, object);
    }
    return copied;
}

// Asks the object in holder[0] for a count (virtual 0x7C), passes it to 08C31A00(sink, count), then for each index fills a temporary
// on the stack (virtual 0x84), hands it to 08C34248(sink, temporary) and destroys it. v0 is the last call's.
GT_FUNCTION(0x08C34270u, Class_08CD5568_write_indexed_items, Word, (Game &game, Ptr<Object_08C32AFC>, Ptr<Object_08AA8F38> sink, Ptr<Object_08C34270_2> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08C34270_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    Ptr<Object_08AA8F38> result = forward_and_return_self(game, sink, count);
    for (u32 index = 0u; index != count; ++index) {
        object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C34270_table> table = object->table;
        const u32 function = table->function;
        low_word_before(game, table);
        high_word_before(game, function);
        call_address(game, function, {address_of(local_0), object, index});
        dispatch_to_type_handler_2(game, sink, &local_0);
        result = gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

} // namespace gt::game
