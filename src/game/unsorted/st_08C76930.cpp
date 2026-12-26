// Structured rewrites of functions from 08C76930 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C76930 {

using namespace gt::game::structured;

namespace {

// Takes the pending refill of a stream: the cursor moves to the next block and the flag at +0x8C is cleared.
static void rotate_cursor_453(Runtime &rt, u32 stream) {
    const u32 moved = word(rt, stream + 8u) != word(rt, stream + 4u) ? 1u : 0u;
    const u32 count = moved + word(rt, stream + 0x84u);
    const u32 data = word(rt, stream + 0x78u);
    const u32 field_88 = word(rt, stream + 0x88u);
    put(rt, stream + 4u, data);
    put(rt, stream + 8u, count);
    put(rt, stream + 0xCu, field_88);
    put(rt, stream + 0x84u, count);
    put8(rt, stream + 0x8Cu, 0u);
}

} // namespace

} // namespace st_08C76930
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C76930;

// (output word, three arguments for 0x08C76750): stores what 0x08C76750 answers in the output word.
GT_FUNCTION(0x08C76A38u, func_08C76A38, Word, (Game &game, u32 out, u32 a1, u32 a2, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, out, (result = func_08C76750(game, a1, a2)));
    return result;
}

// (stream): when 0x08B61534(stream + 0x24) is set, reloads the stream and resets its cursor and positions.
// Returns the stream if 0x08C76B7C and 0x08B61674 both answered non-zero, else 0.
GT_FUNCTION(0x08C78130u, func_08C78130, Word, (Game &game, u32 stream)) {
    Frame frame(game, 0x10u);
    if (func_08B61534(game, stream + 0x24u) == 0u) {
        return 0u;
    }
    const bool failed = func_08C76B7C(game, stream) == 0u;
    put(game, stream + 0x2Cu, 0u);
    put8(game, stream + 0x8Cu, 0u);
    func_08C76AFC(game, stream);
    const u32 data = word(game, stream + 0x78u);
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = word(game, stream + 0x30u + i * 4u);
    put(game, stream + 0xCu, data);
    for (u32 i = 0u; i < 6u; ++i) put(game, stream + 0x60u + i * 4u, state[i]);
    put8(game, stream + 0x81u, 0u);
    put8(game, stream + 0x82u, 0u);
    put(game, stream + 4u, data);
    put(game, stream + 8u, data);
    put(game, stream + 0x14u, 0u);
    put(game, stream + 0x10u, 0u);
    put(game, stream + 0x18u, 0u);
    for (u32 i = 0u; i < 6u; ++i) put(game, stream + 0x48u + i * 4u, state[i]);
    const bool ready = func_08B61674(game, stream + 0x24u) != 0u;
    return ready && !failed ? stream : 0u;
}

// (result, stream, 64-bit index low/high, mode): the byte position is index * record size (the stream's source, virtual +0x14),
// advanced by what is buffered when mode is 1; 0x08C77B74 seeks there and its 32-byte answer is the result (-1, -1, 0... on failure).
GT_FUNCTION(0x08C789F4u, func_08C789F4, Word, (Game &game, u32 result, u32 stream, u32 index_low, u32 index_high, u32 mode)) {
    Frame frame(game, 0x60u);
    s32 record_size = 0;
    const u32 source = word(game, stream + 0x90u);
    if (source != 0u) {
        record_size = signed_of(call_virtual(game, source, 0x14u, {source}).v0);
        if (record_size < 0) record_size = 0;
    }
    put(game, result + 4u, 0xFFFFFFFFu);
    put(game, result, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, result + offset, 0u);
    const bool no_records = record_size < 1 && (index_low | index_high) != 0u;
    if (func_08B61534(game, stream + 0x24u) == 0u || no_records) {
        return result;
    }
    if (u8_at(game, stream + 0x8Cu) != 0u) rotate_cursor_453(game, stream);
    const u64 index = static_cast<u64>(index_high) << 32 | index_low;
    u64 position = index * static_cast<u64>(static_cast<s64>(record_size));
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = word(game, stream + 0x30u + i * 4u);
    const u32 buffered = u8_at(game, stream + 0x81u);
    for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), state[i]);
    if (buffered != 0u && mode == 1u) {
        const u32 current_source = word(game, stream + 0x90u);
        if (call_virtual(game, current_source, 0x18u, {current_source}).v0 != 0u) {
            const s32 delta = signed_of(word(game, stream + 8u) - word(game, stream + 0xCu));
            position += static_cast<u64>(static_cast<s64>(delta));
        } else {
            const u32 reader = word(game, stream + 0x90u);
            const u32 end = word(game, stream + 8u);
            const u32 begin = word(game, stream + 4u);
            const u32 field_94 = word(game, stream + 0x94u);
            const u32 field_9C = word(game, stream + 0x9Cu);
            const u32 read = call_virtual(game, reader, 0x1Cu, {reader, stream + 0x60u, field_94, field_9C, end - begin}).v0;
            const s32 delta = signed_of(word(game, stream + 0x94u) + read - word(game, stream + 0xA0u));
            position += static_cast<u64>(static_cast<s64>(delta));
            for (u32 i = 0u; i < 6u; ++i) state[i] = word(game, stream + 0x60u + i * 4u);
            for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), state[i]);
        }
    }
    func_08C77B74(game, frame.at(0x20u), stream, static_cast<u32>(position), static_cast<u32>(position >> 32), mode, frame.at(0u));
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(game, frame.at(0x20u + i * 4u));
    put(game, result + 4u, answer[1]);
    put(game, result, answer[0]);
    for (u32 i = 2u; i < 8u; ++i) put(game, result + i * 4u, answer[i]);
    return result;
}

// (result, stream, 8-word request: 64-bit position, then 6 words of state): 0x08C77B74 seeks the stream to the position and
// its 32-byte answer is the result (-1, -1, 0... when 0x08B61534(stream + 0x24) is not set). Returns the result.
GT_FUNCTION(0x08C78CC0u, func_08C78CC0, Word, (Game &game, u32 result, u32 stream, u32 request)) {
    Frame frame(game, 0x80u);
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = word(game, request + i * 4u);
    put(game, frame.at(0x18u), words[0]);
    put(game, frame.at(0x1Cu), words[1]);
    put(game, result, 0xFFFFFFFFu);
    put(game, result + 4u, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, result + offset, 0u);
    for (u32 i = 2u; i < 8u; ++i) put(game, frame.at(0x18u + i * 4u), words[i]);
    if (func_08B61534(game, stream + 0x24u) == 0u) {
        return result;
    }
    if (u8_at(game, stream + 0x8Cu) != 0u) rotate_cursor_453(game, stream);
    for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), word(game, frame.at(0x20u + i * 4u)));
    func_08C77B74(game, frame.at(0x40u), stream, words[0], words[1], 0u, frame.at(0u));
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(game, frame.at(0x40u + i * 4u));
    put(game, result + 4u, answer[1]);
    put(game, result, answer[0]);
    for (u32 i = 2u; i < 8u; ++i) put(game, result + i * 4u, answer[i]);
    return result;
}

// Constructor of the object: builds the member at +0xA8 (0x08B65660), installs the vtables, clears the member's fields,
// then runs 0x08C771D4 on the base at +4 and 0x08C54A7C to attach it to the member.
GT_FUNCTION(0x08C79A90u, func_08C79A90, Word, (Game &game, u32 object)) {
    const u32 member = object + 0xA8u;
    const u32 base = object + 4u;
    const u32 table = 0x08CDC358u;
    Frame frame(game, 0x20u);
    func_08B65660(game, member);
    const u32 base_vtable = word(game, table + 4u);
    put8(game, member + 0x74u, 0u);
    const u32 field_offset = word(game, base_vtable - 0xCu);
    const u32 field_value = word(game, table + 8u);
    put(game, member + 0x70u, 0u);
    put(game, object + field_offset, field_value);
    put(game, object, 0x08CDC374u);
    put(game, object + 0xA8u, 0x08CDC388u);
    put8(game, member + 0x75u, 0u);
    put(game, member + 0x78u, 0u);
    put(game, member + 0x7Cu, 0u);
    put(game, member + 0x80u, 0u);
    put(game, member + 0x84u, 0u);
    func_08C771D4(game, base);
    return func_08C54A7C(game, member, base);
}

} // namespace gt::game
