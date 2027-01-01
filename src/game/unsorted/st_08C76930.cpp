// Structured rewrites of functions from 08C76930 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDC.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C76930 {

using namespace gt::game::structured;

namespace {

// Takes the pending refill of a stream: the cursor moves to the next block and the flag at +0x8C is cleared.
static void rotate_cursor_453(Game &game, u32 stream) {
    const u32 moved = word(game, stream + 8u) != word(game, stream + 4u) ? 1u : 0u;
    const u32 count = moved + word(game, stream + 0x84u);
    const u32 data = word(game, stream + 0x78u);
    const u32 field_88 = word(game, stream + 0x88u);
    put(game, stream + 4u, data);
    put(game, stream + 8u, count);
    put(game, stream + 0xCu, field_88);
    put(game, stream + 0x84u, count);
    put8(game, stream + 0x8Cu, 0u);
}

} // namespace

} // namespace st_08C76930
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C76930;

// (output word, three arguments for 0x08C76750): stores what 0x08C76750 answers in the output word.
GT_FUNCTION(0x08C76A38u, func_08C76A38, Word, (Game &game, Ptr<u32> out, Ptr<u8> begin, u32 end, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = func_08C76750(game, begin, end));
    return result;
}

// (stream): when 0x08B61534(stream + 0x24) is set, reloads the stream and resets its cursor and positions.
// Returns the stream if 0x08C76B7C and 0x08B61674 both answered non-zero, else 0.
GT_FUNCTION(0x08C78130u, close_file_stream, Word, (Game &game, Ptr<Object_08C76AFC> stream)) {
    GT_FRAME(0x10u);
    if (func_08B61534(game, stream + 0x24u) == 0u) {
        return 0u;
    }
    const bool failed = catching(game, [&]() -> bool {
        const bool failed = terminate_output(game, stream) == 0u;
        return failed;
    }, [&](u32 exception) -> bool {
        begin_catch(game, exception);
        end_catch(game);
        return true;
    });
    stream->f2C = 0u;
    stream->needs_cursor_rotation = 0u;
    free_buffers_2(game, stream);
    const u32 data = stream->f78;
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = stream->f30[i];
    stream->fC = data;
    for (u32 i = 0u; i < 6u; ++i) stream->f60[i] = state[i];
    stream->is_buffered = 0u;
    stream->f82 = 0u;
    stream->f4 = data;
    stream->f8 = data;
    stream->f14 = 0u;
    stream->f10 = 0u;
    stream->f18 = 0u;
    for (u32 i = 0u; i < 6u; ++i) stream->f48[i] = state[i];
    const bool ready = close_stream_slot(game, address_of(stream->stream)) != 0u;
    return ready && !failed ? stream.address : 0u;
}

// (result, stream, 64-bit index low/high, mode): the byte position is index * record size (the stream's source, virtual +0x14),
// advanced by what is buffered when mode is 1; 0x08C77B74 seeks there and its 32-byte answer is the result (-1, -1, 0... on failure).
GT_FUNCTION(0x08C789F4u, Filebuf_seekoff, Word, (Game &game, Ptr<u32> result, Ptr<Object_08C76AFC> stream, u32 index_low, u32 index_high, u32 mode)) {
    GT_FRAME(0x60u);
    s32 record_size = 0;
    const Ptr<Object_08C76B7C_current> source = stream->host;
    if (source != 0u) {
        record_size = signed_of(call_virtual(game, source, 0x14u, {source}).v0);
        if (record_size < 0) record_size = 0;
    }
    result[1u] = 0xFFFFFFFFu;
    *result = 0xFFFFFFFFu;
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, result + offset, 0u);
    const bool no_records = record_size < 1 && (index_low | index_high) != 0u;
    if (func_08B61534(game, stream + 0x24u) == 0u || no_records) {
        return result;
    }
    if (stream->needs_cursor_rotation != 0u) rotate_cursor_453(game, stream);
    const u64 index = static_cast<u64>(index_high) << 32 | index_low;
    u64 position = index * static_cast<u64>(static_cast<s64>(record_size));
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = stream->f30[i];
    const u32 buffered = stream->is_buffered;
    for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), state[i]);
    if (buffered != 0u && mode == 1u) {
        const Ptr<Object_08C76B7C_current> current_source = stream->host;
        if (call_virtual(game, current_source, 0x18u, {current_source}).v0 != 0u) {
            const s32 delta = signed_of(stream->f8 - stream->fC);
            position += static_cast<u64>(static_cast<s64>(delta));
        } else {
            const Ptr<Object_08C76B7C_current> reader = stream->host;
            const u32 end = stream->f8;
            const u32 begin = stream->f4;
            const Ptr<u8> field_94 = stream->f94;
            const Ptr<u8> field_9C = stream->f9C;
            const u32 read = call_virtual(game, reader, 0x1Cu, {reader, stream + 0x60u, field_94, field_9C, end - begin}).v0;
            const s32 delta = signed_of(stream->f94 + read - stream->fA0);
            position += static_cast<u64>(static_cast<s64>(delta));
            for (u32 i = 0u; i < 6u; ++i) state[i] = stream->f60[i];
            for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), state[i]);
        }
    }
    seek_to_position(game, frame.at(0x20u), stream, static_cast<u32>(position), static_cast<u32>(position >> 32), mode, frame.at(0u));
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(game, frame.at(0x20u + i * 4u));
    result[1u] = answer[1];
    *result = answer[0];
    for (u32 i = 2u; i < 8u; ++i) result[i] = answer[i];
    return result;
}

// (result, stream, 8-word request: 64-bit position, then 6 words of state): 0x08C77B74 seeks the stream to the position and
// its 32-byte answer is the result (-1, -1, 0... when 0x08B61534(stream + 0x24) is not set). Returns the result.
GT_FUNCTION(0x08C78CC0u, Filebuf_seekpos, Word, (Game &game, Ptr<u32> result, Ptr<Object_08C76AFC> stream, Ptr<u32> request)) {
    GT_FRAME(0x80u);
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = request[i];
    put(game, frame.at(0x18u), words[0]);
    put(game, frame.at(0x1Cu), words[1]);
    *result = 0xFFFFFFFFu;
    result[1u] = 0xFFFFFFFFu;
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, result + offset, 0u);
    for (u32 i = 2u; i < 8u; ++i) put(game, frame.at(0x18u + i * 4u), words[i]);
    if (func_08B61534(game, stream + 0x24u) == 0u) {
        return result;
    }
    if (stream->needs_cursor_rotation != 0u) rotate_cursor_453(game, stream);
    for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), word(game, frame.at(0x20u + i * 4u)));
    seek_to_position(game, frame.at(0x40u), stream, words[0], words[1], 0u, frame.at(0u));
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(game, frame.at(0x40u + i * 4u));
    result[1u] = answer[1];
    *result = answer[0];
    for (u32 i = 2u; i < 8u; ++i) result[i] = answer[i];
    return result;
}

// Constructor of the object: builds the member at +0xA8 (0x08B65660), installs the vtables, clears the member's fields,
// then runs 0x08C771D4 on the base at +4 and 0x08C54A7C to attach it to the member.
GT_FUNCTION(0x08C79A90u, construct_stream_with_cleared_member, Word, (Game &game, Ptr<Object_08C79A90> object)) {
    const Ptr<Object_08B6534C> member = address_of(object->fA8);
    const Ptr<Object_08C7863C> base = address_of(object->filebuf);
    const Ptr<Object_08C79A90_table> table = &g_ofstream_table;
    GT_FRAME(0x20u);
    IosBase_construct(game, member);
    const u32 base_vtable = table->f4;
    member->f74 = 0u;
    const u32 field_offset = word(game, base_vtable - 0xCu);
    const u32 field_value = table->f8;
    member->f70 = 0u;
    put(game, object + field_offset, field_value);
    object->method_table = methods_08CDC374;
    object->fA8.method_table = methods_08CDC388;
    member->f75 = 0u;
    member->child = 0u;
    member->f7C = 0u;
    member->f80 = 0u;
    member->f84 = 0u;
    construct_with_lookup_3(game, pointer_cast<Object_08C53F94>(base));
    return Ios_init(game, pointer_cast<Object_08B658FC>(member), base);
}

} // namespace gt::game
