// Functions from 08984000 on, in address order.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Stores f12 at index a1 of the float vector when it is inside.
GT_FUNCTION(0x08984178u, set_float_element, Void, (Game &game, Ptr<Object_08984178> self, u32 index, float value)) {
    const Ptr<float> begin = self->fCC;
    const u32 end = self->end;
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) begin[index] = value;
}

// set_float_element with other constants:
GT_FUNCTION(0x089841A4u, set_second_float_element, Void, (Game &game, Ptr<Object_089841A4> self, u32 index, float value)) {
    const Ptr<float> begin = self->begin;
    const u32 end = self->end;
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) begin[index] = value;
}

GT_FUNCTION(0x089841D0u, parse_block_with_handler, Void, (Game &game, Ptr<Object_089841D0> self, Ptr<Object_08970758_1> source)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kEndOfInput = 0xFFFFFFFFu;
    constexpr u32 kCloseBrace = 0x7Du;
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    put(game, text, kEmptyStringRep + 0xCu);
    read_and_store_token(game, source, text);
    u32 token = read_and_store_token(game, source, text);
    while (token != kEndOfInput && token != kCloseBrace) {
        const Ptr<Object_089841D0_handler> handler = self->handler;
        const u32 handled = call_pointer(game, handler->method_table->f8, {handler, source, text}).v0;
        if (handled == 0u) (void)skip_brace_block(game, source, 0u);
        token = read_and_store_token(game, source, text);
    }
    const u32 chars = word(game, text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const s32 before = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
        if (before <= 0) (void)String_free_block(game, rep);
    }
}

GT_FUNCTION(0x089842C4u, func_089842C4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76AF4;
    StringTree_erase_subtree(game, &g_empty_string_tree_list, argument_value);
}

GT_FUNCTION(0x08984314u, func_08984314, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_string_tree_list(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0898447Cu, func_0898447C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_string_tree_list(game);
    }
    func_08984358(game, object);
}

// assign_style(this, const style *source) -> this: style assignment — three blocks (+0x10, +0x50, +0x80;
// Vector4_assign and their +0x10), the name +0x30, colours, sizes and flags, the two lists +0xCC / +0xE4
// (assign_float_vector).
GT_FUNCTION(0x0898449Cu, assign_style, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_0898449C_1> source)) {
    GT_FRAME(0x20u);
    const auto block = [&](u32 at) {
        if (self + at == source + at) return;
        (void)Vector4_assign(game, self + at, source + at);
        put(game, self + at + 16u, word(game, source + at + 16u));
    };
    block(16u);
    (void)String_assign(game, address_of(self->style), address_of(source->style));
    for (u32 at = 52u; at <= 57u; ++at) put8(game, self + at, source->f0[at]);
    for (const u32 at : {60u, 188u, 192u, 64u, 68u, 72u}) put(game, self + at, word(game, source + at));
    block(80u);
    bits(self->outline_value) = source->f70[0u];
    block(128u);
    bits(self->nextline_offset) = bits(source->nextline_offset);
    bits(self->type_spacing) = bits(source->type_spacing);
    self->fA8 = u8_at(game, source + 168u);
    self->fC8 = source->fC8;
    if (self + 204u != source + 204u) (void)assign_float_vector(game, address_of(self->left_vector), address_of(source->fCC));
    self->fE0 = source->fE0;
    if (self + 228u != source + 228u) (void)assign_float_vector(game, address_of(self->right_vector), address_of(source->right_vector));
    self->fA9 = u8_at(game, source + 169u);
}

// 0x08984608 (a0 = object): the vtable, then the sub-objects at +0x10, +0x30, +0x50, +0x80 and the pointers at +0xCC / +0xE4.
// v0 on exit = the second allocation + 0x20 (stored at +0xE8 as well).
GT_FUNCTION(0x08984608u, Class_08CCE158_construct, Word, (Game &game, Ptr<Object_0897D5D0> self)) {
    GT_FRAME(0x80u);
    const u32 sp = frame.at(0u);
    self->method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCE158);
    func_08964224(game, sp + 0x30u, 0xFFD4D4D4u);
    copy_vec4_over_default_2(game, self + 0x10u, sp + 0x30u);
    put(game, self + 0x20u, 0xFFFFFFFFu);
    String_from_text(game, self + 0x30u, text_08CA38CC, sp + 2u);
    put(game, self + 0x3Cu, 4u);
    put8(game, self + 0x34u, 1u);
    put8(game, self + 0x35u, 1u);
    put8(game, self + 0x38u, 1u);
    self->width = 1.0f;
    self->height = 1.0f;
    put8(game, self + 0x36u, 0u);
    put8(game, self + 0x37u, 0u);
    put8(game, self + 0x39u, 0u);
    self->shadow_value = 0.0f;
    func_08964224(game, sp + 0x20u, 0xFF000000u);
    copy_vec4_over_default_2(game, self + 0x50u, sp + 0x20u);
    self->f50.f10 = 0xFFFFFFFFu;
    self->outline_value = 0.0f;
    func_08964224(game, sp + 0x10u, 0xFF000000u);
    copy_vec4_over_default_2(game, self + 0x80u, sp + 0x10u);
    self->outline_color.f10 = 0xFFFFFFFFu;
    self->fA9 = 1u;
    self->scale_y = 1.0f;
    self->fA8 = 1u;
    self->scale_x = 1.0f;
    self->fC8 = 0xFFFFFFFFu;
    self->nextline_offset = 0.0f;
    self->type_spacing = 0.0f;
    self->fAC = 0u;
    self->fB0 = 0u;
    self->fB4 = 0.0f;
    self->fB8 = 0.0f;
    self->is_multiline = 0u;
    self->left_vector.begin = 0u;
    self->left_vector.end = 0u;
    self->left_vector.storage_end = 0.0f;
    put(game, sp + 8u, 0u);  // delay slot of the call below
    const Ptr<Object_08984608_first> first = allocate_memory(game, 0x20u, 4u);
    bits(self->left_vector.storage_end) = first + 0x20u;
    self->left_vector.begin = pointer_cast<Object_08984824_answer>(first);
    self->left_vector.end = pointer_cast<Object_08984824_answer>(first);  // delay slot of the call below
    fill_zero_word_blocks(game, address_of(first->f0), 8u, sp + 8u);
    self->right_vector.begin = 0u;
    self->left_vector.end = self->left_vector.begin + 0x20u;
    self->fDC = 0u;
    self->fE0 = 0xFFFFFFFFu;
    self->fD8 = 0u;
    self->right_vector.end = 0u;
    self->right_vector.storage_end = 0.0f;
    put(game, sp + 4u, 0u);  // delay slot of the call below
    const Ptr<Object_08984608_result> second = allocate_memory(game, 0x20u, 4u);
    self->right_vector.begin = pointer_cast<Object_08984824_answer>(second);
    self->right_vector.end = pointer_cast<Object_08984824_answer>(second);
    bits(self->right_vector.storage_end) = second + 0x20u;  // delay slot of the call below
    fill_zero_word_blocks(game, address_of(second->f0), 8u, sp + 4u);
    const Ptr<Object_08984608_result> result = self->right_vector.begin + 0x20u;
    self->right_vector.end = pointer_cast<Object_08984824_answer>(result);
    return result;
}

// Class_08CCE158_construct_2(this): a constructor. this[0] = D_08CCE158; three color sub-objects at this + 0x10, 0x50 and 0x80 are built from temporaries (func_08964224(t, color) then copy_vec4_over_default_2(sub, t) with the colors 0xFFD4D4D4, 0xFF000000 and 0xFF000000; sub[0x10] = -1 after each copy); String_from_text(this + 0x30, D_08CA38CC, sp + 2) makes a string; the fields this[0x34..0x39],
// this[0x3C], this[0x40], this[0x44], this[0x48], this[0x70], this[0xA0..0xC8] and this[0xCC..0xE0] take the constants the code stores (1.0f at 0x40, 0x44, 0xBC and 0xC0, 4 at 0x3C, -1 at 0xC8 and 0xE0); two blocks of 0x20 bytes (allocate_memory(0x20, 4)) are filled with fill_zero_word_blocks(block, 8, &0, sp + 1 / sp) and become {block, block + 0x20, block + 0x20} at this + 0xCC / 0xE4.
// $f20 is restored. v0 = this[0xE4] + 0x20.
GT_FUNCTION(0x08984824u, Class_08CCE158_construct_2, Void, (Game &game, Ptr<Object_0897D5D0> self)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const float one = std::bit_cast<float>(0x3F800000u);
    const Ptr<Object_08984824_first_sub> first_sub = self + 0x10u;
    const Ptr<Object_08984824_second_sub> second_sub = address_of(self->f50);
    const Ptr<Object_08984824_third_sub> third_sub = address_of(self->outline_color);
    const Ptr<Object_089ACCA0_1> left = address_of(self->left_vector);
    const Ptr<Object_089ACCA0_1> right = address_of(self->right_vector);
    self->method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCE158);
    func_08964224(game, frame.at(0x30u), 0xFFD4D4D4u);
    copy_vec4_over_default_2(game, first_sub, frame.at(0x30u));
    first_sub->f10 = 0xFFFFFFFFu;
    String_from_text(game, self + 0x30u, text_08CA38CC, frame.at(2u));
    put(game, self + 0x3Cu, 4u);
    put8(game, self + 0x34u, 1u);
    put8(game, self + 0x35u, 1u);
    put8(game, self + 0x38u, 1u);
    self->width = one;
    self->height = one;
    put8(game, self + 0x36u, 0u);
    put8(game, self + 0x37u, 0u);
    put8(game, self + 0x39u, 0u);
    self->shadow_value = 0.0f;  // the delay slot of the jal
    func_08964224(game, frame.at(0x20u), 0xFF000000u);
    copy_vec4_over_default_2(game, second_sub, frame.at(0x20u));
    second_sub->f10 = 0xFFFFFFFFu;
    self->outline_value = 0.0f;  // the delay slot of the jal
    func_08964224(game, frame.at(0x10u), 0xFF000000u);
    copy_vec4_over_default_2(game, third_sub, frame.at(0x10u));
    third_sub->f10 = 0xFFFFFFFFu;
    self->fA9 = 1u;
    self->scale_y = one;
    self->fA8 = 1u;
    self->scale_x = one;
    self->fC8 = 0xFFFFFFFFu;
    for (const u32 offset : {0xA0u, 0xA4u, 0xACu, 0xB0u, 0xB4u, 0xB8u}) put(game, self + offset, 0u);
    self->is_multiline = 0u;
    left->begin = 0u;
    left->end = 0u;
    left->storage_end = 0.0f;
    local_8 = 0u;  // the delay slot of the jal
    const Ptr<Object_08984824_answer> block = allocate_memory(game, 0x20u, 4u);
    bits(left->storage_end) = block + 0x20u;
    left->begin = block;
    left->end = block;  // the delay slot of the next jal
    fill_zero_word_blocks(game, pointer_cast<u32>(block), 8u, &local_8);
    right->begin = 0u;
    left->end = left->begin + 0x20u;
    self->fDC = 0u;
    self->fE0 = 0xFFFFFFFFu;
    self->fD8 = 0u;
    right->end = 0u;
    right->storage_end = 0.0f;
    local_4 = 0u;  // the delay slot of the jal
    const Ptr<Object_08984824_answer> second = allocate_memory(game, 0x20u, 4u);
    right->begin = second;
    right->end = second;
    bits(right->storage_end) = second + 0x20u;  // the delay slot of the next jal
    fill_zero_word_blocks(game, pointer_cast<u32>(second), 8u, &local_4);
    const Ptr<Object_08984824_answer> answer = right->begin + 0x20u;
    right->end = answer;
}

GT_FUNCTION(0x08985D14u, parse_signed_byte, Word, (Game &game, Ptr<s8> text)) {
    GT_FRAME(0x10u);
    const u32 raw = parse_signed_current_thread(game, text, 0u, 0xAu);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08985D38u, parse_unsigned_byte, Word, (Game &game, Ptr<s8> entry)) {
    GT_FRAME(0x10u);
    const u32 raw = parse_unsigned_current_thread(game, entry, 0u, 0xAu);
    return raw & 0xFFu;
}

GT_FUNCTION(0x08985D5Cu, parse_signed_halfword, Word, (Game &game, Ptr<s8> text)) {
    GT_FRAME(0x10u);
    const u32 raw = parse_signed_current_thread(game, text, 0u, 0xAu);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08985D80u, parse_unsigned_halfword, Word, (Game &game, Ptr<s8> entry)) {
    GT_FRAME(0x10u);
    const u32 raw = parse_unsigned_current_thread(game, entry, 0u, 0xAu);
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08985DA4u, func_08985DA4, Word, (Game &game, Ptr<s8> text)) {
    return parse_signed_current_thread(game, text, 0u, 0xAu);
}

GT_FUNCTION(0x08985DB0u, func_08985DB0, Word, (Game &game, Ptr<s8> text)) {
    return parse_unsigned_current_thread(game, text, 0u, 0xAu);
}

GT_FUNCTION(0x08985DBCu, func_08985DBC, DoubleWord, (Game &game, Ptr<s8> self)) {
    return parse_int64(game, self, 0u, 0xAu);
}

GT_FUNCTION(0x08985DC8u, func_08985DC8, DoubleWord, (Game &game, Ptr<s8> text)) {
    return parse_uint64(game, text, 0u, 0xAu);
}

// Formats the object's 64-bit value.
GT_FUNCTION(0x08985DE4u, print_float_value, Word, (Game &game, Ptr<Object_08985DD4> object, float value)) {
    u64 both = 0u;
    u32 low = 0u;
    u32 high = 0u;
    {
        GT_FRAME(0x10u);
        low = static_cast<u32>(both = float_to_double(game, value));
        high = static_cast<u32>(both >> 32);
    }
    return print_indented(game, object, text_08CA38E4, low, high);
}

// write_quoted_string (204 bytes): quoted-string writer. Emits '"', then each byte of the string object
// at *value (length at -0xC) with '"' and '\' escaped, then '"'. Tail-calls the last emit.
GT_FUNCTION(0x08985E1Cu, write_quoted_string, Word, (Game &game, Ptr<Object_08985E1C> sink, Ptr<Object_08985E1C_1> value)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08985E1C_1> holder = value;
        write_byte_and_count(game, sink, 0x22u);
        Ptr<s8> data = holder->f0;
        const s32 count = static_cast<s32>(word(game, data - 0xCu));
        if (count > 0) {
            s32 i = 0;
            for (;;) {
                if (data[i] == 0x22) {
                    write_byte_and_count(game, sink, 0x5Cu);
                    data = holder->f0;
                }
                if (data[i] == 0x5C) {
                    write_byte_and_count(game, sink, 0x5Cu);
                    data = holder->f0;
                }
                const u32 out = static_cast<u32>(data[i]);
                ++i;
                write_byte_and_count(game, sink, out);
                if (count == i) break;
                data = holder->f0;
            }
        }
    }
    // The epilogue pops the frame, then the closing quote is a tail call (`j`, with the sp restore in its delay slot).
    return write_byte_and_count(game, sink, 0x22u);
}

// Class_08CCE1A8_construct_2(this, holder): constructor — base Class_08CCFA30_construct, vtable 0x08CCE1A8, an empty string +0x30,
// +0x34 cleared.
GT_FUNCTION(0x08985F2Cu, Class_08CCE1A8_construct_2, Void, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_08985EE8_1> holder)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    {
        GT_FRAME(0x10u);
        (void)Class_08CCFA30_construct(game, pointer_cast<Object_089EC798>(self), holder);
    }
    self->method_table = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    self->name = kEmptyString;
    self->token = 0u;
}

// 0x08985F70: the release_inner_block shape with link 0x30, vtable 0x08CCE1A8, finish 0x089ECC78.
GT_FUNCTION(0x08985F70u, release_inner_string_block, Void, (Game &game, Ptr<Object_08970758_1> self)) {
    GT_FRAME(0x20u);
    const u32 inner = self->name;
    const u32 block = inner - 0xCu;
    self->method_table = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    if (block != &g_empty_string_sentinel) {
        const s32 status = static_cast<s32>(exchange_and_add(game, inner - 4u, 0xFFFFFFFFu));
        if (status <= 0) String_free_block(game, block);
    }
    destroy_text_reader(game, pointer_cast<Object_089EC798>(self));
}

// skip_brace_block(this, n): a token counter over skip_comments_and_directives(this): for n == 0 it first reads up to the token 123, then (n = 1) both paths count
// 123 up and 125 down until the counter is no longer positive.
GT_FUNCTION(0x0898682Cu, skip_brace_block, Void, (Game &game, Ptr<Object_08970758_1> self, s32 depth)) {
    GT_FRAME(0x10u);
    if (depth == 0) {
        while (skip_comments_and_directives(game, self) != 123u) {
        }
        depth = 1;
    } else if (depth <= 0) {
        return;
    }
    do {
        const u32 token = skip_comments_and_directives(game, self);
        if (token == 123u)
            ++depth;
        else
            depth -= token == 125u ? 1 : 0;
    } while (depth > 0);
}

// read_and_store_token(this) -> this->+0x34 = read_next_token(this), returned too: v0 is left holding it, and
// Class_08CCE1A8_parse_named_or_counted_node reads it as the token (registered Void before; nested verification caught the lost v0).
GT_FUNCTION(0x08987A74u, read_and_store_token, Word, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_089868A8_1> text)) {
    GT_FRAME(0x10u);
    const u32 state = read_next_token(game, self, text);
    self->token = state;
    return state;
}

// The two list walkers: a node-removal loop over the sentinel at 0x08D74FD0.
GT_FUNCTION(0x08987BE0u, read_integer_token, Word, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_08987BE0_1> out)) {
    const u32 head = &g_empty_string_sentinel;
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    u32 result = 0u;
    put(game, sp + 4u, head + 0xCu);
    const u32 code = read_and_store_token(game, self, sp + 4u);
    if (code == 0x101u) {
        result = 1u;
        const u32 made = func_08B77BFC(game, word(game, sp + 4u));
        out->f0 = made;
    }
    const u32 cur = word(game, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(exchange_and_add(game, cur - 4u, 0xFFFFFFFFu));
        if (left <= 0) {
            String_free_block(game, node);
        }
    }
    return result;
}

GT_FUNCTION(0x08987C7Cu, read_float_token, Word, (Game &game, Ptr<Object_08970758_1> stream, Ptr<u32> out)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kNumberToken = 0x101u;
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    put(game, text, kEmptyStringRep + 0xCu);
    const u32 token = read_and_store_token(game, stream, text);
    u32 is_number = 0u;
    if (token == kNumberToken) {
        is_number = 1u;
        const u64 number = func_08B77BF4(game, word(game, text));
        const float narrowed = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
        *out = std::bit_cast<u32>(narrowed);
    }
    const u32 chars = word(game, text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const s32 old = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
        if (old <= 0) String_free_block(game, rep);
    }
    return is_number;
}

GT_FUNCTION(0x08987D24u, read_string_token, Word, (Game &game, Ptr<Object_08970758_1> self, Ptr<u32> arg)) {
    const u32 head = &g_empty_string_sentinel;
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    put(game, sp + 4u, head + 0xCu);
    const u32 code = read_and_store_token(game, self, sp + 4u);
    u32 result = 0u;
    if (code == 0x102u) {
        result = 1u;
        String_assign(game, arg, sp + 4u);
    }
    const u32 cur = word(game, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(exchange_and_add(game, cur - 4u, 0xFFFFFFFFu));
        if (left <= 0) {
            String_free_block(game, node);
        }
    }
    return result;
}

} // namespace gt::game
