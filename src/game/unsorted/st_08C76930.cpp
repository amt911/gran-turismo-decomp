// Structured rewrites of functions from 08C76930 on, in address order (each was a register-style body before; same address, same behaviour).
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

// (result, pointer to string data, position, count): a position past the string's length throws out-of-range,
// else 0x08C768C8 does the work and the result object is returned.
void func_08C76930(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 data = word(rt, slot);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    give(ctx, data);
    if (word(rt, data - 0xCu) < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5968u});  // does not return
        return;
    }
    call(rt, ctx, 0x08C768C8u, {result, slot, position, argument(ctx, 3), 0u});
    give(ctx, result);
}

// (output word, three arguments for 0x08C76750): stores what 0x08C76750 answers in the output word.
void func_08C76A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C76750u, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)}));
}

// (stream): when 0x08B61534(stream + 0x24) is set, reloads the stream and resets its cursor and positions.
// Returns the stream if 0x08C76B7C and 0x08B61674 both answered non-zero, else 0.
void func_08C78130(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B61534u, {stream + 0x24u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const bool failed = call(rt, ctx, 0x08C76B7Cu, {stream}) == 0u;
    put(rt, stream + 0x2Cu, 0u);
    put8(rt, stream + 0x8Cu, 0u);
    call(rt, ctx, 0x08C76AFCu, {stream});
    const u32 data = word(rt, stream + 0x78u);
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = word(rt, stream + 0x30u + i * 4u);
    put(rt, stream + 0xCu, data);
    for (u32 i = 0u; i < 6u; ++i) put(rt, stream + 0x60u + i * 4u, state[i]);
    put8(rt, stream + 0x81u, 0u);
    put8(rt, stream + 0x82u, 0u);
    put(rt, stream + 4u, data);
    put(rt, stream + 8u, data);
    put(rt, stream + 0x14u, 0u);
    put(rt, stream + 0x10u, 0u);
    put(rt, stream + 0x18u, 0u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, stream + 0x48u + i * 4u, state[i]);
    give(ctx, data);
    const bool ready = call(rt, ctx, 0x08B61674u, {stream + 0x24u}) != 0u;
    give(ctx, ready && !failed ? stream : 0u);
}

// (result, stream, 64-bit index low/high, mode): the byte position is index * record size (the stream's source, virtual +0x14),
// advanced by what is buffered when mode is 1; 0x08C77B74 seeks there and its 32-byte answer is the result (-1, -1, 0... on failure).
void func_08C789F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    const u32 index_low = argument(ctx, 2);
    const u32 index_high = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    s32 record_size = 0;
    const u32 source = word(rt, stream + 0x90u);
    if (source != 0u) {
        record_size = signed_of(call_virtual(rt, ctx, source, 0x14u, {source}));
        if (record_size < 0) record_size = 0;
    }
    put(rt, result + 4u, 0xFFFFFFFFu);
    put(rt, result, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(rt, result + offset, 0u);
    const bool no_records = record_size < 1 && (index_low | index_high) != 0u;
    if (call(rt, ctx, 0x08B61534u, {stream + 0x24u}) == 0u || no_records) {
        give(ctx, result);
        return;
    }
    if (u8_at(rt, stream + 0x8Cu) != 0u) rotate_cursor_453(rt, stream);
    const u64 index = static_cast<u64>(index_high) << 32 | index_low;
    u64 position = index * static_cast<u64>(static_cast<s64>(record_size));
    u32 state[6];
    for (u32 i = 0u; i < 6u; ++i) state[i] = word(rt, stream + 0x30u + i * 4u);
    const u32 buffered = u8_at(rt, stream + 0x81u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(i * 4u), state[i]);
    if (buffered != 0u && mode == 1u) {
        const u32 current_source = word(rt, stream + 0x90u);
        if (call_virtual(rt, ctx, current_source, 0x18u, {current_source}) != 0u) {
            const s32 delta = signed_of(word(rt, stream + 8u) - word(rt, stream + 0xCu));
            position += static_cast<u64>(static_cast<s64>(delta));
        } else {
            const u32 reader = word(rt, stream + 0x90u);
            const u32 end = word(rt, stream + 8u);
            const u32 begin = word(rt, stream + 4u);
            const u32 field_94 = word(rt, stream + 0x94u);
            const u32 field_9C = word(rt, stream + 0x9Cu);
            const u32 read = call_virtual(rt, ctx, reader, 0x1Cu, {reader, stream + 0x60u, field_94, field_9C, end - begin});
            const s32 delta = signed_of(word(rt, stream + 0x94u) + read - word(rt, stream + 0xA0u));
            position += static_cast<u64>(static_cast<s64>(delta));
            for (u32 i = 0u; i < 6u; ++i) state[i] = word(rt, stream + 0x60u + i * 4u);
            for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(i * 4u), state[i]);
        }
    }
    call(rt, ctx, 0x08C77B74u,
         {frame.at(0x20u), stream, static_cast<u32>(position), static_cast<u32>(position >> 32), mode, frame.at(0u)});
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(rt, frame.at(0x20u + i * 4u));
    put(rt, result + 4u, answer[1]);
    put(rt, result, answer[0]);
    for (u32 i = 2u; i < 8u; ++i) put(rt, result + i * 4u, answer[i]);
    give(ctx, result);
}

// (result, stream, 8-word request: 64-bit position, then 6 words of state): 0x08C77B74 seeks the stream to the position and
// its 32-byte answer is the result (-1, -1, 0... when 0x08B61534(stream + 0x24) is not set). Returns the result.
void func_08C78CC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = word(rt, request + i * 4u);
    put(rt, frame.at(0x18u), words[0]);
    put(rt, frame.at(0x1Cu), words[1]);
    put(rt, result, 0xFFFFFFFFu);
    put(rt, result + 4u, 0xFFFFFFFFu);
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(rt, result + offset, 0u);
    for (u32 i = 2u; i < 8u; ++i) put(rt, frame.at(0x18u + i * 4u), words[i]);
    if (call(rt, ctx, 0x08B61534u, {stream + 0x24u}) == 0u) {
        give(ctx, result);
        return;
    }
    if (u8_at(rt, stream + 0x8Cu) != 0u) rotate_cursor_453(rt, stream);
    for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(i * 4u), word(rt, frame.at(0x20u + i * 4u)));
    call(rt, ctx, 0x08C77B74u, {frame.at(0x40u), stream, words[0], words[1], 0u, frame.at(0u)});
    u32 answer[8];
    for (u32 i = 0u; i < 8u; ++i) answer[i] = word(rt, frame.at(0x40u + i * 4u));
    put(rt, result + 4u, answer[1]);
    put(rt, result, answer[0]);
    for (u32 i = 2u; i < 8u; ++i) put(rt, result + i * 4u, answer[i]);
    give(ctx, result);
}

// Constructor of the object: builds the member at +0xA8 (0x08B65660), installs the vtables, clears the member's fields,
// then runs 0x08C771D4 on the base at +4 and 0x08C54A7C to attach it to the member.
void func_08C79A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = object + 0xA8u;
    const u32 base = object + 4u;
    const u32 table = 0x08CDC358u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B65660u, {member});
    const u32 base_vtable = word(rt, table + 4u);
    put8(rt, member + 0x74u, 0u);
    const u32 field_offset = word(rt, base_vtable - 0xCu);
    const u32 field_value = word(rt, table + 8u);
    put(rt, member + 0x70u, 0u);
    put(rt, object + field_offset, field_value);
    put(rt, object, 0x08CDC374u);
    put(rt, object + 0xA8u, 0x08CDC388u);
    put8(rt, member + 0x75u, 0u);
    put(rt, member + 0x78u, 0u);
    put(rt, member + 0x7Cu, 0u);
    put(rt, member + 0x80u, 0u);
    put(rt, member + 0x84u, 0u);
    give(ctx, 0x08CDC388u);
    call(rt, ctx, 0x08C771D4u, {base, table});
    call(rt, ctx, 0x08C54A7Cu, {member, base});
}

} // namespace st_08C76930
} // namespace gt::game

GT_DECOMP(0x08C76930u, gt::game::st_08C76930::func_08C76930, gt::ReturnKind::Word);
GT_DECOMP(0x08C76A38u, gt::game::st_08C76930::func_08C76A38, gt::ReturnKind::Word);
GT_DECOMP(0x08C78130u, gt::game::st_08C76930::func_08C78130, gt::ReturnKind::Word);
GT_DECOMP(0x08C789F4u, gt::game::st_08C76930::func_08C789F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C78CC0u, gt::game::st_08C76930::func_08C78CC0, gt::ReturnKind::Word);
GT_DECOMP(0x08C79A90u, gt::game::st_08C76930::func_08C79A90, gt::ReturnKind::Word);
