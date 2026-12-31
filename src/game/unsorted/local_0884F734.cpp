// Functions that share the helpers of this file.
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Frees the block, then takes one from the counter at 0x08CE2CEC and returns the new count.
GT_FUNCTION(0x0884F734u, free_block_and_decrement_count, Word, (Game &game, u32 block)) {
    {
        GT_FRAME(0x10u);
        gt_libc_free(game, block);
    }
    const u32 count = g_setting_info_count - 1u;
    g_setting_info_count = count;
    return count;
}

// value - step; unless the flag's low byte is set, wrapped by the float at object+0x14: above half of it drops by it,
// below the negated half grows by it.
GT_FUNCTION(0x089010A0u, subtract_and_wrap, Float, (Game &game, Ptr<Object_08900DE8> object, u32 flag, float value, float step)) {
    const float moved = value - step;
    if ((flag & 0xFFu) != 0u) return moved;
    const float limit = object->wrap_period;
    const float half = psp_mul(limit, 0.5f);
    if (half < moved) return moved - limit;
    if (moved < float_of(bits_of(half) ^ 0x80000000u)) return moved + limit;
    return moved;
}

// Clamps a byte value: value and other are taken modulo 256; when other < value it becomes other, when value < low it becomes
// low's byte. Returns (value - (value - low) % step) & 0xFF.
GT_FUNCTION(0x08944388u, clamp_byte_to_step, Word, (Game &game, u32 value, u32 low, u32 other, u32 step)) {
    const u32 masked = value & 0xFFu;
    u32 clamped = masked;
    if (signed_of(other) < signed_of(masked)) clamped = other & 0xFFu;
    if (signed_of(masked) < signed_of(low)) clamped = low & 0xFFu;
    const s32 excess = remainder(signed_of(clamped - low), signed_of(step));
    return (clamped - static_cast<u32>(excess)) & 0xFFu;
}

// Calls the function of every node of the list with its argument; a node is {function, argument, next}.
GT_FUNCTION(0x08ABD144u, call_listed_functions, Void, (Game &game, Ptr<Object_08ABD144> list)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABD144> node = list; node != 0u; node = node->next) {
        const u32 function = node->function;
        call_pointer(game, function, {node->f4});
    }
}

// Walks the list at the global 0x08D74F44 (an empty list answers 0x08D70000). Each node's +4 is an object whose function at
// +8 runs with the registers as they stand, v0 holding the object, so a callee that leaves v0 alone answers the object.
GT_FUNCTION(0x08B20C00u, call_listed_object_methods, Word, (Game &game)) {
    Ptr<Object_08B20C00_node> node = g_08D74F44;
    if (node == 0u) return 0x08D70000u;
    GT_FRAME(0x10u);
    u32 answer = 0u;
    while (node != 0u) {
        const Ptr<Object_08B20C00_body> body = node->body;
        const u32 entry = body->entry;
        low_word_before(game, body);
        high_word_before(game, entry);
        answer = call_address(game, entry, {}).v0;
        node = node->next;
    }
    return answer;
}

// zlib's crc32(crc, buffer, length): IEEE table at 0x08CDA288, ~crc in and out.
GT_FUNCTION(0x08B29E88u, gt_game_crc32, Word, (Game &game, u32 initial, Ptr<u8> buffer, u32 length)) {
    u32 crc = ~initial;
    u32 cursor = buffer;
    const u32 end = buffer + length;
    if (length != 0u) {
        do {
            const u32 byte = *Ptr<u8>{cursor};
            ++cursor;
            crc = word(game, data_crc32_byte_table + ((byte ^ crc) & 0xFFu) * 4u) ^ (crc >> 8);
        } while (end != cursor);
    }
    return ~crc;
}

// The word behind the pointer that 0x08B62100's result holds, or 0 when that pointer is null.
GT_FUNCTION(0x08B65C84u, get_current_exception_type, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B65C84_object> object = Ptr<Object_08B65C84_given>(get_exception_globals(game))->f0;
    if (object == 0u) return 0u;
    return object->exception_type;
}

// Copies a 3x3 float matrix to destination transposed (element row*3+col goes to col*3+row).
GT_FUNCTION(0x08C464BCu, transpose_matrix3, Void, (Game &game, Ptr<float> destination, Ptr<float> source)) {
    for (u32 index = 0u; index < 9u; ++index) {
        const float value = source[index];
        destination[(index % 3u) * 3u + index / 3u] = value;
    }
}

} // namespace gt::game
