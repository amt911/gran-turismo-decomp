// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void drop_string_reference(Game &game, Frame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) call_address(game, destroy, {representation, frame.at(0u)});
}

// 0x089714C0 / 0x08971584 / 0x08971648 / 0x0897170C: reads a byte from the stream a1 (its virtual +8 gets a descriptor tagged
// 0x08CCD9C0 and a temporary string that points at the byte), drops the string, and when the byte is non-zero calls
// `target(self, argument)`.
u32 forward_stream_flag(Game &game, u32 self, u32 stream, u32 target, u32 argument) {
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    Frame frame(game, 0x30u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(8u), kEmptyStreamText + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), frame.at(1u));
    put(game, frame.at(4u), methods_08CCD9C0);
    call_pointer(game, word(game, vtable + 8u), {stream, frame.at(4u), vtable});
    const u32 data = word(game, frame.at(8u));
    put(game, frame.at(4u), methods_08CCD990);
    drop_string_reference(game, frame, data, kEmptyStreamText, 0x08B8542Cu);
    const u32 flag = u8_at(game, frame.at(1u));
    low_word_before(game, flag);
    if (flag != 0u) return call_address(game, target, {self, argument}).v0;
    return flag;
}

// 0x08C1C790 and six copies: allocates a 0x24-byte node (0x08A5BC20, 4-aligned), initialises it from a1 (0x08A80214), sets its
// table to `vtable` and two (pointer, count) pairs read through a2 / a3 at +0x14/+0x18 and +0x1C/+0x20, links it into a frame
// slot (0x08A5D414), and registers that with the owner a0 (0x08A7C5C8) before releasing the slot (0x08A5B9EC).
u32 construct_node_u32(Game &game, u32 owner, u32 name, u32 first, u32 second, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 second_value = word(game, second);
    const u32 first_value = word(game, first);
    const u32 second_extra = word(game, second + 4u);
    const u32 first_extra = word(game, first + 4u);
    const u32 node = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, node, name);
    put(game, node, vtable);
    put(game, node + 0x18u, first_extra);
    put(game, node + 0x14u, first_value);
    put(game, node + 0x20u, second_extra);
    put(game, node + 0x1Cu, second_value);
    local_0 = node;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

// 0x08C1C790 and six copies: allocates a 0x24-byte node (0x08A5BC20, 4-aligned), initialises it from a1 (0x08A80214), sets its
// table to `vtable` and two (pointer, count) pairs read through a2 / a3 at +0x14/+0x18 and +0x1C/+0x20, links it into a frame
// slot (0x08A5D414), and registers that with the owner a0 (0x08A7C5C8) before releasing the slot (0x08A5B9EC).
void construct_node_void(Game &game, u32 owner, u32 name, u32 first, u32 second, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 second_value = word(game, second);
    const u32 first_value = word(game, first);
    const u32 second_extra = word(game, second + 4u);
    const u32 first_extra = word(game, first + 4u);
    const u32 node = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, node, name);
    put(game, node, vtable);
    put(game, node + 0x18u, first_extra);
    put(game, node + 0x14u, first_value);
    put(game, node + 0x20u, second_extra);
    put(game, node + 0x1Cu, second_value);
    local_0 = node;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace

// 0x088771CC: reads a value pair into a frame slot (0x08AB85F0, 0x08AB856C, 0x08B77BF4, 0x08B71EC8) and, when the pair's
// second word is positive, hands the float it came with to the object 0x088757B0 finds for 0x08CA0074 (0x08AF4470); the string
// it read is dropped.
GT_FUNCTION(0x088771CCu, apply_float_from_value_pair, Void, (Game &game, Ptr<Object_088756F0> self, u32 source)) {
    constexpr u32 kEmptyNotifierText = data_shared_empty_cell;
    {
        Frame frame(game, 0x40u);
        const u32 text = frame.at(4u);
        Tokenizer_start(game, text, source);
        const Ptr<u8> answer = Tokenizer_next_word(game, text);
        const u64 both = func_08B77BF4(game, answer);
        const u32 low = static_cast<u32>(both);
        const float answer_2 = double_to_float(game, low, static_cast<u32>(both >> 32));
        const float scale = answer_2;
        if (static_cast<s32>(word(game, frame.at(0xCu))) > 0) {
            const Ptr<Object_088771CC_found> found = find_named_child_two(game, self, text_08CA0074);
            if (found != 0u) func_08AF4470(game, address_of(found->fC), scale);
        }
        drop_string_reference(game, frame, word(game, frame.at(4u)), kEmptyNotifierText, 0x08B93554u);
    }
}

GT_FUNCTION(0x088F6F04u, append_ring_record, Void, (Game &game, Ptr<Object_088F6F04> object, u32 source, u32 flags_word, float tick)) {
    const u32 flags = flags_word & 0xFFu;
    const u32 kind = object->count;
    const float scaled = tick * 4096.0f;
    if (kind >= 6u) {
        return;
    }
    // Index = (kind + the byte at +0xFC) mod 6 by the multiply-high trick of the original (`mult` by 0x2AAAAAAB, then x - 6 * hi).
    const u32 base_index = kind + object->ring_index;
    const s32 quotient = static_cast<s32>((static_cast<s64>(static_cast<s32>(base_index)) * 0x2AAAAAABLL) >> 32);
    const u32 index = base_index - 6u * static_cast<u32>(quotient);
    const Ptr<Object_088F6F04_record> record = address_of(object->ring_records[index]);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        const u32 last_word = word(game, source + offset);
        put(game, record + offset, last_word);
    }
    // The float to unsigned conversion: at or above 2^31 it converts (value - 2^31) and sets bit 31.
    const u32 truncated = (2147483648.0f <= scaled)
        ? (static_cast<u32>(trunc_w_s(scaled - 2147483648.0f)) | 0x80000000u)
        : static_cast<u32>(trunc_w_s(scaled));
    record->flags = flags;
    record->f10 = truncated;
    const u32 count = object->count + 1u;
    object->count = count;
}

GT_FUNCTION(0x089714C0u, mWidget_load_y_fill, Word, (Game &game, u32 self, u32 stream)) {
    return forward_stream_flag(game, self, stream, 0x089664D4u, 4u);
}

GT_FUNCTION(0x08971584u, mWidget_load_y_expand, Word, (Game &game, u32 self, u32 stream)) {
    return forward_stream_flag(game, self, stream, 0x089664D4u, 1u);
}

GT_FUNCTION(0x08971648u, mWidget_load_x_fill, Word, (Game &game, u32 self, u32 stream)) {
    return forward_stream_flag(game, self, stream, 0x08966610u, 4u);
}

GT_FUNCTION(0x0897170Cu, mWidget_load_x_expand, Word, (Game &game, u32 self, u32 stream)) {
    return forward_stream_flag(game, self, stream, 0x08966610u, 1u);
}

// Class_08CD1EB0_forward_member_call with other constants:
GT_FUNCTION(0x08C1C790u, construct_u32_node, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    return construct_node_u32(game, owner, name, first, second, methods_08CD1EB0);
}

// 0x08C1F1D4: allocates a 0x24-byte node initialised from a1 with the table 0x08CD25B8 (see construct_node above).
GT_FUNCTION(0x08C1F1D4u, func_08C1F1D4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD25B8);
}

// 0x08C1F404: allocates a 0x24-byte node initialised from a1 with the table 0x08CD2600 (see construct_node above).
GT_FUNCTION(0x08C1F404u, func_08C1F404, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD2600);
}

GT_FUNCTION(0x08C24DA8u, construct_node, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD39D0);
}

// 0x08C29A14: allocates a 0x24-byte node initialised from a1 with the table 0x08CD41E0 (see construct_node above).
GT_FUNCTION(0x08C29A14u, func_08C29A14, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD41E0);
}

// 0x08C2A1D0: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4270 (see construct_node above).
GT_FUNCTION(0x08C2A1D0u, func_08C2A1D0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD4270);
}

// 0x08C2A924: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4390 (see construct_node above).
GT_FUNCTION(0x08C2A924u, func_08C2A924, Void, (Game &game, Ptr<Object_08808D54> owner, Ptr<u32> name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD4390);
}

GT_FUNCTION(0x08C2D124u, create_method_node, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    return construct_node_u32(game, owner, name, first, second, methods_08CD44F0);
}

// 0x08C2F54C: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4800 (see construct_node above).
GT_FUNCTION(0x08C2F54Cu, create_method_node_2, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 first, u32 second)) {
    construct_node_void(game, owner, name, first, second, methods_08CD4800);
}

// create_filled_string_2(count = a0, character = fill_byte & 0xFF): a counted string of `count` copies of the byte `character`, at the end
// of a block from func_08C74398(count, 0): block[0] = count, block[8] = 0, a single character is stored inline (the jal's
// delay slot) instead of letting gt_libc_memset(chars, character, count) fill it, and the byte at 0x08CDBE28 terminates it.
// count == 0 returns the shared empty string at 0x08D77498 + 0xC and allocates nothing. v0 = the characters.
GT_FUNCTION(0x08C746F0u, create_filled_string_2, Word, (Game &game, u32 count, u32 fill_byte)) {
    const u32 empty_text = table_shared_empty_string;
    const u32 character = sext(fill_byte, 8);
    GT_FRAME(0x20u);
    if (count == 0u) {
        return empty_text;
    }
    const Ptr<Object_08C746F0_block> block = func_08C74398(game, count, 0u);
    const Ptr<u8> chars = address_of(block->chars);
    if (count == 1u) *chars = character;
    else (void)gt_libc_memset(game, chars, character, count);
    block->count = count;
    block->f8 = 0u;
    chars[count] = g_text_terminator;
    return chars;
}

} // namespace gt::game
