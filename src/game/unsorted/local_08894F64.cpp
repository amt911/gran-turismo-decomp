// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// While object+0x18 is clear and 0x21 bytes or more are free (object+4 - object+0xC), appends the 32 unaligned bytes at source to the
// buffer (object+0) and advances the count and the write pointer; flushes through 08894EC4 when under 0x20 bytes remain. 1 if copied.
GT_FUNCTION(0x08894F64u, func_08894F64, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, object + 0x18u) != 0u) return 0u;
    u32 copied = 0u;
    const u32 record = word(game, object + 0xCu);
    u32 room = word(game, object + 4u) - record;
    if (static_cast<s32>(room) >= 0x21) {
        u32 values[8];
        for (u32 i = 0u; i < 8u; ++i) values[i] = unaligned_word(game, source + 4u * i);
        const u32 base = record + word(game, object);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, base + 4u * i, values[i]);
        copied = 1u;
        const u32 next = word(game, object + 0xCu) + 0x20u;
        const u32 count = word(game, object + 8u);
        room = word(game, object + 4u) - next;
        put(game, object + 8u, count + 1u);
        put(game, object + 0xCu, next);
    }
    if (static_cast<s32>(room) < 0x20) {
        put(game, object + 0x10u, word(game, object + 8u));
        func_08894EC4(game, object);
    }
    return copied;
}

// Asks the object in holder[0] for a count (virtual 0x7C), passes it to 08C31A00(sink, count), then for each index fills a temporary
// on the stack (virtual 0x84), hands it to 08C34248(sink, temporary) and destroys it. v0 is the last call's.
GT_FUNCTION(0x08C34270u, func_08C34270, Word, (Game &game, u32, u32 sink, u32 holder)) {
    Frame frame(game, 0x30u);
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    u32 result = func_08C31A00(game, sink, count);
    for (u32 index = 0u; index != count; ++index) {
        object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 function = word(game, table + 0x84u);
        low_word_before(game, table);
        high_word_before(game, function);
        call_address(game, function, {frame.at(0u), object, index});
        func_08C34248(game, sink, frame.at(0u));
        result = gt_core_holder_destroy(game, frame.at(0u));
    }
    return result;
}

} // namespace gt::game
