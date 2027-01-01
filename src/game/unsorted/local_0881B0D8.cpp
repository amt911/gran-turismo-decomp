// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 word_unaligned(Game &game, u32 address) {
    return static_cast<u32>(u8_at(game, address)) | static_cast<u32>(u8_at(game, address + 1u)) << 8 |
           static_cast<u32>(u8_at(game, address + 2u)) << 16 | static_cast<u32>(u8_at(game, address + 3u)) << 24;
}

void own_put_unaligned(Game &game, u32 address, u32 value) {
    for (unsigned i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

u32 load_word(Game &game, u32 address) {
    return (address & 3u) != 0u ? (static_cast<u32>(u8_at(game, address)) | static_cast<u32>(u8_at(game, address + 1u)) << 8 |
           static_cast<u32>(u8_at(game, address + 2u)) << 16 | static_cast<u32>(u8_at(game, address + 3u)) << 24) : word(game, address);
}

void store_word(Game &game, u32 address, u32 value) {
    if ((address & 3u) != 0u) own_put_unaligned(game, address, value); else put(game, address, value);
}

void copy_blocks(Game &game, u32 dest, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 16u) {
        const u32 w0 = load_word(game, source + offset);
        const u32 w1 = load_word(game, source + offset + 4u);
        const u32 w2 = load_word(game, source + offset + 8u);
        const u32 w3 = load_word(game, source + offset + 12u);
        store_word(game, dest + offset, w0);
        store_word(game, dest + offset + 4u, w1);
        store_word(game, dest + offset + 8u, w2);
        store_word(game, dest + offset + 12u, w3);
    }
}

void copy_bytes(Game &game, u32 dest, u32 source, u32 bytes) {
    for (u32 i = 0u; i != bytes; ++i) put8(game, dest + i, u8_at(game, source + i));
}

void increment_counter(Game &game, u32 address) {
    put(game, address, word(game, address) + 1u);
}

void copy16(Game &game, u32 dest, u32 source) {
    const u32 w0 = word(game, source);
    const u32 w1 = word(game, source + 4u);
    const u32 w2 = word(game, source + 8u);
    const u32 w3 = word(game, source + 0xCu);
    put(game, dest, w0);
    put(game, dest + 4u, w1);
    put(game, dest + 8u, w2);
    put(game, dest + 0xCu, w3);
}

struct GrowRow {
    u32 copy_block;
    u32 fill_block;
    u32 destroy_range;
    u32 message;
    u32 limit;
    unsigned shift;
    bool plain;
    u32 align = 0u;  // non-zero: the block comes from gt_libc_memalign(align, bytes) (no zero check) and is freed like the plain one
};

u32 fill_insert_grow(Game &game, const Frame &frame, u32 vector, u32 position, u32 count, u32 value, const GrowRow &g) {
    u32 result = 0u;
    const u32 end = word(game, vector + 4u);
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> g.shift);
    put(game, frame.at(0xCu), size);
    if (g.limit - size < count) (void)throw_length_error(game, g.message);
    const u32 larger = size < count ? count : size;
    const u32 sum = size + larger;
    const bool overflow = sum < size;
    u32 bytes = 0u - (1u << g.shift);
    u32 block = 0u;
    if (g.align != 0u) {
        if (!overflow) bytes = sum << g.shift;
        block = static_cast<u32>(gt_libc_memalign(game, g.align, bytes));
        begin = word(game, vector);
    } else if (!g.plain) {
        if (!overflow) bytes = sum << g.shift;
        block = allocate_memory(game, bytes, 4u);
    } else {
        bool allocate = true;
        if (!overflow) {
            bytes = 0u;
            if (sum == 0u) {
                allocate = false;
            } else {
                bytes = sum << g.shift;
            }
        }
        if (allocate) {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
            begin = word(game, vector);
        }
    }
    const u32 first = call_address(game, g.copy_block, {begin, position, block, frame.at(3u)}).v0;
    call_address(game, g.fill_block, {first, count, value, frame.at(2u)});
    const u32 last = call_address(game, g.copy_block, {position, word(game, vector + 4u), (count << g.shift) + first, frame.at(1u)}).v0;
    call_address(game, g.destroy_range, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(game, vector);
    if (!g.plain && g.align == 0u) {
        if (old_begin != 0u) (void)free_memory(game, old_begin);
    } else {
          // the delay slot of the beqz
        if (old_begin != 0u) (void)gt_libc_free(game, old_begin);
    }
    result = block + bytes;
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
    return result;
}

} // namespace

// serialize_record(self, dest): the packed copy of a record with a table: 0x30 bytes of self, then gt_libc_memcpy(dest + 0x30, self[0x30], n * 34) with n = self[0], then 0x190 bytes from self + 0x34 and 0x190 from self + 0x1C4 right behind the table (dest + 0x30 + n * 34), and for the 30 eight-byte entries from self + 0x354
// func_088A6F74(entry, cursor) with the cursor starting behind the second block and each call's answer the next cursor. v0 = the last answer.
GT_FUNCTION(0x0881B0D8u, serialize_record, Void, (Game &game, Ptr<Object_0881AA44> self, Ptr<Object_0881B0D8_1> dest)) {
    GT_FRAME(0x10u);
    copy_blocks(game, dest, self, 0x30u);
    const u32 count = self->count;
    gt_libc_memcpy(game, address_of(dest->entries), self->entries, (count << 1) + (count << 5));
    u32 cursor = dest + 0x30u;
    const u32 after_table = self->count;
    cursor += (after_table << 1) + (after_table << 5);
    copy_blocks(game, cursor, self + 0x34u, 0x190u);
    cursor += 0x190u;
    copy_blocks(game, cursor, self + 0x1C4u, 0x190u);
    Ptr<Object_088A6DEC_1> next = cursor + 0x190u;
    for (u32 i = 0u, entry = self + 0x354u; i != 0x1Eu; ++i, entry += 8u) next = func_088A6F74(game, entry, next);
}

// A constructor that builds its object on the heap. self[0] = 0x08CBF748; the new object of operator_new(0x338) is initialised by
// Class_08CBF758_construct; its [0xC], [0x28], [0x2C], [0x30] (byte), [0x34], [0x44] = 0 around func_0887D080(+0x38) and create_default_settings_2(+0x60); the
// fields 0x68-0x84 are zeroed and func_0887DE44(+0x88, self) runs; [0xF8] takes 0x08CC6838 and then 0x08CC6850 around the zeroed fields
// 0xEC-0x108 and LightMutex_create(+0x110); the float block at 0x138-0x17C (1.0f at 0x148, 0x160, 0x164, the pair copied to 0x16C-0x178 and the
// low three bits of [0x17C] cleared) and sixteen zero words from 0x184; the three lists at 0x1C4 / 0x1DC / 0x1F4 (self-pointing heads);
// memset(+0x20C, 0, 0x100) and memset(+0x30C, 0, 0x20) with 14 bytes from 0x08C9F754 copied to +0x30C; zero words at 0x10-0x18 and
// 0x1C-0x24, two entries of (0x48, 0x50 = 0, 0x58 = the object + 0x60), three halfwords at 0x330-0x334 and self[4] = the object.
GT_FUNCTION(0x0886CE44u, func_0886CE44, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CBF748;
    const Ptr<Object_08B93A2C> object = static_cast<u32>(operator_new(game, 0x338u));
    Class_08CBF758_construct(game, object);
    const Ptr<Object_0890AFC0> part_60 = address_of(object->f60);
    object->fC = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f30 = 0u;
    object->f34 = 0u;
    func_0887D080(game, address_of(object->f38));
    object->f44 = 0u;
    create_default_settings_2(game, part_60);
    object->f68 = 0u;
    object->f6C = 0u;
    object->f70 = 0u;
    object->f74 = 0u;
    object->f78 = 0u;
    object->f7C = 0u;
    object->f80 = 0u;
    object->f84 = 0u;
    func_0887DE44(game, address_of(object->f88), self);
    object->fF8.method_table = methods_08CC6838;
    object->fEC = 0u;
    object->fF0 = 0u;
    object->fF4 = 0u;
    put(game, object + 0xFCu, 0u);
    object->fF8.third_block = 0u;
    put(game, object + 0x104u, 0u);
    object->fF8.second_block = 0u;
    LightMutex_create(game, object + 0x110u);
    const u32 one = 0x3F800000u;
    put(game, object + 0x150u, 0u);
    const Ptr<Object_0886CE44_v1> block_15C = address_of(object->f15C);
    object->fF8.method_table = methods_08CC6850;
    put(game, object + 0x138u, 0u);
    object->fF8.f44 = 0u;
    put(game, object + 0x144u, 0u);
    put(game, object + 0x148u, one);
    put8(game, object + 0x14Cu, 0u);
    put(game, object + 0x154u, 0u);
    put(game, object + 0x158u, 0u);
    put(game, object + 0x15Cu, 0u);
    u32 cleared = block_15C->flags & ~7u;
    block_15C->f8 = one;
    block_15C->fC = 0u;
    const u32 pair_first = block_15C->f8;
    const u32 pair_second = block_15C->fC;
    block_15C->flags = cleared;
    block_15C->pair_first = pair_first;
    block_15C->pair_second = pair_second;
    block_15C->f4 = one;
    block_15C->second_pair_first = pair_first;
    block_15C->second_pair_second = pair_second;
    put(game, object + 0x180u, 0u);
    for (u32 i = 0u, zero_at = object + 0x184u; i != 0x10u; ++i, zero_at += 4u) put(game, zero_at, 0u);
    const Ptr<Object_0886CE44_list_a> list_a = address_of(object->list_a);
    const Ptr<Object_0886CE44_list_c> list_c = address_of(object->list_c);
    const Ptr<Object_0886CE44_list_b> list_b = address_of(object->list_b);
    const u32 head_b = object + 0x1C8u;
    const u32 head_a = object + 0x1E0u;
    const u32 head_c = object + 0x1F8u;
    list_b->f14 = 0u;
    const Ptr<u8> text_copy = address_of(object->text);
    list_b->tail = head_b;
    list_b->head = head_b;
    list_a->tail = head_a;
    list_a->head = head_a;
    list_b->f4 = 0u;
    list_b->f8 = 0u;
    list_a->f4 = 0u;
    list_a->f14 = 0u;
    list_a->f8 = 0u;
    list_c->tail = head_c;
    list_c->f4 = 0u;
    list_c->f14 = 0u;
    list_c->f8 = 0u;
    list_c->head = head_c;
    object->f32C = 0u;
    gt_libc_memset(game, object + 0x20Cu, 0u, 0x100u);
    gt_libc_memset(game, text_copy, 0u, 0x20u);
    const Ptr<Object_0886CE44_text> text = pointer_cast<Object_0886CE44_text>(table_08C9F754);
    const u32 text_word_0 = (static_cast<u32>(text->first_text_byte) | static_cast<u32>(text->second_text_byte) << 8 |
           static_cast<u32>(text->third_text_byte) << 16 | static_cast<u32>(text->fourth_text_byte) << 24);
    const u32 text_word_1 = word_unaligned(game, text + 4u);
    const u32 text_word_2 = word_unaligned(game, text + 8u);
    own_put_unaligned(game, text_copy, text_word_0);
    own_put_unaligned(game, text_copy + 4u, text_word_1);
    own_put_unaligned(game, text_copy + 8u, text_word_2);
    text_copy[12u] = text->thirteenth_text_byte;
    text_copy[13u] = text->fourteenth_text_byte;
    for (u32 triple_at = object, i = 0u; i != 3u; ++i, triple_at += 4u) {
        put(game, triple_at + 0x10u, 0u);
        put(game, triple_at + 0x1Cu, 0u);
    }
    for (u32 entry_at = object, i = 0u; i != 2u; ++i, entry_at += 4u) {
        put(game, entry_at + 0x48u, 0u);
        put(game, entry_at + 0x50u, 0u);
        put(game, entry_at + 0x58u, part_60);
    }
    const Ptr<Object_0886DB78_result> tail = address_of(object->f330);
    object->f330.f0 = 0u;
    tail->f4 = 0u;
    tail->f2 = 0u;
    self->inner = pointer_cast<Object_0886AF24_inner>(object);
}

// The packed copy of a record: dest[0] = source byte 0, then the words source[4] and source[8] at dest + 1 and dest + 5, 0xC0 bytes from
// source + 0xC, 0x40 from source + 0xCC (the 0x40 from source + 0x10C are skipped), 0xC0 from source + 0x14C, three words from
// source + 0x20C, one from source + 0x218, three from source + 0x220 and four from source + 0x304, each run packed right behind the previous
// one. The copies are word-wise when both addresses are aligned and byte-wise otherwise (the same bytes).
GT_FUNCTION(0x088D2320u, pack_record, Void, (Game &game, Ptr<Object_088D2320> source, Ptr<Object_088D2320_1> dest)) {
    dest->f0 = source->f0;
    const u32 dest_1 = dest + 1u;
    const Ptr<Object_088D2320_t1> dest_9 = dest + 9u;
    const u32 source_C = source + 0xCu;
    const u32 dest_5 = dest + 5u;
    store_word(game, dest_1, source->f4);
    store_word(game, dest_5, source->f8);
    copy_blocks(game, dest_9, source_C, 0xC0u);
    const Ptr<Object_088D2320_a3> dest_C9 = address_of(dest_9->fC0);
    copy_blocks(game, dest_C9, source + 0xCCu, 0x40u);
    const u32 dest_109 = dest_C9 + 0x40u;
    copy_blocks(game, dest_109, source + 0x14Cu, 0xC0u);
    const Ptr<Object_088D2320_t0b> words_20C = address_of(source->f20C);
    const u32 word_20C = source->f20C.f0;
    const u32 word_210 = words_20C->f4;
    const u32 word_214 = words_20C->f8;
    const u32 dest_1C9 = dest_109 + 0xC0u;
    store_word(game, dest_1C9, word_20C);
    store_word(game, dest_1C9 + 4u, word_210);
    store_word(game, dest_1C9 + 8u, word_214);
    const u32 dest_1D5 = dest_109 + 0xCCu;
    const Ptr<Object_088D2320_t2> words_220 = address_of(source->f220);
    const u32 dest_1D9 = dest_109 + 0xD0u;
    store_word(game, dest_1D5, source->f218);
    const u32 word_220 = source->f220.f0;
    const u32 word_228 = words_220->f8;
    const u32 word_224 = words_220->f4;
    store_word(game, dest_1D9, word_220);
    store_word(game, dest_1D9 + 4u, word_224);
    store_word(game, dest_1D9 + 8u, word_228);
    const Ptr<Object_088D2320_t0c> words_304 = address_of(source->f304);
    const u32 dest_1E5 = dest_109 + 0xDCu;
    const u32 word_304 = source->f304.f0;
    const u32 word_308 = words_304->f4;
    const u32 word_310 = words_304->fC;
    const u32 word_30C = words_304->f8;
    store_word(game, dest_1E5, word_304);
    store_word(game, dest_1E5 + 4u, word_308);
    store_word(game, dest_1E5 + 8u, word_30C);
    store_word(game, dest_1E5 + 0xCu, word_310);
}

// copy_race_parameter_block(self, source): a constructor. self[0] = a new block operator_new(0x118) (func_088EF524(block + 0x82) follows it); self[4] = the shared
// object at D_08D75FE0, whose first word is set to D_08CC36F8 (0x08CC36F8) the first time (guard byte at D_08D75FD8: cxa_guard_acquire acquires,
// cxa_guard_release releases); then the 0x116 bytes of *source (its first word is a pointer) are copied into the block in three runs (0x60 bytes, 0x22 from
// +0x60, 0x94 from +0x82), word-wise or halfword-wise like the asm (both addresses word aligned or not). The last loads of the copy are the two
// halfwords at +0x114 / +0x112, or (both addresses +0x82 aligned) the word at +0x112 and the word at +0x106.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included):
// `if (static_cast<s32>(sext8(byte_u(rt, guard))) == 0) {`; `if (call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {`; `if (((from | to) & 3u) != 0u) {`;
// `for (; from != end; from += 8u, to += 8u) {`; `for (; from != end; from += 0x10u, to += 0x10u) {`
GT_FUNCTION(0x088D671Cu, copy_race_parameter_block, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_08861CB0_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D5AA8_result> block = static_cast<u32>(operator_new(game, 0x118u));
    func_088EF524(game, address_of(block->f82));
    self->inner = block;
    const Ptr<u8> guard = pointer_cast<u8>(&g_race_parameter_block_is_ready);
    const Ptr<Object_08BB8500> shared = pointer_cast<Object_08BB8500>(&g_race_parameter_block);
    if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard)))) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
            shared->method_table = methods_08CC36F8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    const u32 first_from = source->inner;
    const u32 first_to = self->inner;
    self->owner = shared;
    copy_blocks(game, first_to, first_from, 0x60u);
    const Ptr<Object_088D5AA8_result> second_source = source->inner;
    const Ptr<Object_088D5AA8_result> second_block = self->inner;
    u32 from = second_source + 0x60u;
    u32 to = second_block + 0x60u;
    const u32 second_end = second_source + 0x80u;
    if (((from | to) & 3u) != 0u) {
        for (; from != second_end; from += 8u, to += 8u) {
            const u32 half0 = u16_at(game, from);
            const u32 half1 = u16_at(game, from + 2u);
            const u32 half2 = u16_at(game, from + 4u);
            const u32 half3 = u16_at(game, from + 6u);
            put16(game, to, half0);
            put16(game, to + 2u, half1);
            put16(game, to + 4u, half2);
            put16(game, to + 6u, half3);
        }
    } else {
        for (; from != second_end; from += 0x10u, to += 0x10u) {
            const u32 word0 = word(game, from);
            const u32 word1 = word(game, from + 4u);
            const u32 word2 = word(game, from + 8u);
            const u32 word3 = word(game, from + 0xCu);
            put(game, to, word0);
            put(game, to + 4u, word1);
            put(game, to + 8u, word2);
            put(game, to + 0xCu, word3);
        }
    }
    put16(game, to, u16_at(game, from));
    const Ptr<Object_088D5AA8_result> third_source = source->inner;
    const Ptr<Object_088D5AA8_result> third_block = self->inner;
    from = third_source + 0x82u;
    to = third_block + 0x82u;
    const u32 third_end = third_source + 0x112u;
    if (((from | to) & 3u) != 0u) {
        for (; from != third_end; from += 8u, to += 8u) {
            const u32 half0 = u16_at(game, from);
            const u32 half1 = u16_at(game, from + 2u);
            const u32 half2 = u16_at(game, from + 4u);
            const u32 half3 = u16_at(game, from + 6u);
            put16(game, to, half0);
            put16(game, to + 2u, half1);
            put16(game, to + 4u, half2);
            put16(game, to + 6u, half3);
        }
        const u32 last_second = u16_at(game, from + 2u);
        const u32 last_first = u16_at(game, from);
        put16(game, to + 2u, last_second);
        put16(game, to, last_first);
    } else {
        for (; from != third_end; from += 0x10u, to += 0x10u) {
            const u32 word0 = word(game, from);
            const u32 word1 = word(game, from + 4u);
            const u32 word2 = word(game, from + 8u);
            const u32 word3 = word(game, from + 0xCu);
            put(game, to, word0);
            put(game, to + 4u, word1);
            put(game, to + 8u, word2);
            put(game, to + 0xCu, word3);
        }
        const u32 last_word = word(game, from);
        put(game, to, last_word);
    }
}

// mUpdateContext_construct(self, owner): a constructor. SlotObject_construct(self); self[0] = D_08CBB740 (0x08CBB740), self[0x14] = owner and the list head self[0x18] /
// self[0x1C] point at self + 0x18; LightMutex_create(self + 0x20), RecursiveLock_reset(self + 0x48); the fields at 0x74-0x90 are zeroed; 0x58 bytes from
// D_08C8BEAC go to self + 0x94 and 0x58 from D_08C8BE54 to self + 0xEC; words and halfwords from D_08C8BE40-D_08C8BE50 fill 0x14A-0x158; the defaults 10
// (0x168), 300 (0x16C), 1.0f (0x170), 20 (halfword 0x174), 6 (halfword 0x176), 0x00FFFFFF (0x17C); two more list heads at self + 0x184 and self + 0x18C;
// four Holder_make_empty members at self + 0x19C..0x1A8; the floats 1.0f at 0x1BC, 0x1C4, 0x1D0 and 0x1D4, self[0x1F0] = -1 and the other fields up to 0x204
// zero.
GT_FUNCTION(0x0897B108u, mUpdateContext_construct, Void, (Game &game, Ptr<mUpdateContext> self, u32 owner)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    const u32 one = 0x3F800000u;
    const Ptr<Object_08BEDD64> list = address_of(self->list);
    self->method_table = pointer_cast<Object_08977674_0>(methods_of_mUpdateContext);
    self->list.next = pointer_cast<Object_08BEDD64_next>(list);
    self->owner = owner;
    list->f4 = list;
    LightMutex_create(game, address_of(self->mutex));
    RecursiveLock_reset(game, address_of(self->mutex.channel));
    const Ptr<Object_08978950_bits> zeroed = self + 0x74u;
    zeroed->used_bits = 0u;
    self->mutex.channel.node.f0 = 0u;
    self->mutex.channel.node.f8.count = 0u;
    self->mutex.channel.node.f8.interrupt_state = 0u;
    zeroed->buffer_end = 0u;
    put8(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    u32 table = &g_update_context_table_b;
    copy_blocks(game, self + 0x94u, table, 0x50u);
    table += 0x50u;
    const Ptr<Object_0897B108_a2> first_tail = self + 0x94u + 0x50u;
    const u32 first_tail_second = Ptr<Object_0897B108_a3>(table)->f4;
    const u32 first_tail_first = Ptr<Object_0897B108_a3>(table)->f0;
    first_tail->f4 = first_tail_second;
    first_tail->f0 = first_tail_first;
    table = &g_08C8BE54;
    copy_blocks(game, self + 0xECu, table, 0x50u);
    table += 0x50u;
    const Ptr<Object_0897B108_t2> second_tail = address_of(self->second_tail);
    const u32 word_150 = g_08C8BE4C;
    const u32 second_tail_second = Ptr<Object_0897B108_a3_v2>(table)->f4;
    const u32 second_tail_first = Ptr<Object_0897B108_a3_v2>(table)->f0;
    const u32 word_14C = g_08C8BE48;
    const u32 half_14A = g_08C8BE50;
    second_tail->f4 = second_tail_second;
    second_tail->f0 = second_tail_first;
    put16(game, self + 0x14Au, half_14A);
    put16(game, self + 0x154u, g_08C8BE44);
    put(game, self + 0x14Cu, word_14C);
    put(game, self + 0x168u, 10u);
    put(game, self + 0x158u, g_08C8BE40);
    self->f174 = 0x14u;
    put(game, self + 0x16Cu, 0x12Cu);
    put(game, self + 0x150u, word_150);
    bits(self->f170) = one;
    self->f176 = 6u;
    self->f17C = 0x00FFFFFFu;
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x148u, 0u);
    put8(game, self + 0x149u, 0u);
    put16(game, self + 0x156u, 0u);
    put(game, self + 0x15Cu, 0u);
    put8(game, self + 0x160u, 0u);
    put(game, self + 0x164u, 0u);
    self->f178 = 0u;
    self->handle = 0u;
    const Ptr<Object_08BEDDC4> second_list = address_of(self->second_list);
    const Ptr<Object_08BEDDC4> third_list = address_of(self->third_list);
    self->second_list.next = pointer_cast<Object_08BEDDC4_next>(second_list);
    second_list->prev = second_list;
    self->third_list.next = pointer_cast<Object_08BEDDC4_next>(third_list);
    third_list->prev = third_list;
    self->f194 = 0u;
    self->f198 = 0u;
    for (u32 member = self + 0x19Cu, remaining = 4u; remaining != 0u; --remaining, member += 4u) (void)Holder_make_empty(game, member);
    const Ptr<Object_0897B108_v1_1e0> tail_fields = address_of(self->tail_fields);
    put(game, self + 0x1D4u, one);
    self->f1AC = 0u;
    self->f1B0 = 0u;
    put8(game, self + 0x1B4u, 0u);
    put8(game, self + 0x1B5u, 0u);
    put(game, self + 0x1B8u, 0u);
    put(game, self + 0x1BCu, one);
    put(game, self + 0x1C0u, 0u);
    put(game, self + 0x1C4u, one);
    put(game, self + 0x1C8u, 0u);
    put(game, self + 0x1CCu, 0u);
    put(game, self + 0x1D0u, one);
    self->tail_fields.f0 = 0u;
    tail_fields->f10 = 0xFFFFFFFFu;
    tail_fields->f4 = 0u;
    tail_fields->f8 = 0u;
    tail_fields->fC = 0u;
    self->is_4x3 = 0u;
    self->f200 = 0u;
    self->f201 = 0u;
    self->zoom_for_SD = 0u;
    self->is_SD = 0u;
}

// push_record_to_queue(self): the push of one value into a ring buffer, under the LwMutex at self + 4 (gt_libc_page_heap_heap_lock locks, gt_libc_page_heap_heap_unlock unlocks). With the buffer
// q = self + 0x40: a full queue (q[0x18] == q[0xC]) is grown first (advance_read_position(q, 1)); the slot q[0x10] + q[4] * q[0x14] receives the value: with self[0x2C]
// non-zero its virtual slot 8 (given a 0xED-byte buffer at sp + 0xF0 and self[0x2C]) builds it and the 0xED bytes are copied to the slot (through sp: dead
// stack); otherwise build_packet(slot, 0, 0, 0, 0) builds the default value. Then cache_data_pointers(slot), advance_write_position(q, 1), and when self[0x64] is zero:
// self[0x5C] = the slot when self[0x60] is D_08D68B7C (0x08D68B7C), else the old self[0x60]; self[0x60] = the slot and self[0x68] = 1. The result is the unlock
// call's answer.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included):
// `if (source != 0u) {`; `if (word(rt, self + 0x64u) == 0u) {`
GT_FUNCTION(0x08B22694u, push_record_to_queue, Word, (Game &game, Ptr<Object_0892B974> self)) {
    GT_FRAME(0x200u);
    const u32 mutex = self + 4u;
    const Ptr<Object_08B242AC> queue = address_of(self->queue);
    gt_libc_page_heap_heap_lock(game, mutex);
    if (queue->capacity == queue->count) (void)advance_read_position(game, queue, 1u);
    const u32 base = queue->f10;
    const Ptr<Object_08B21C74> slot = base + queue->write_index * queue->stride;
    const u32 source = self->source;
    if (source != 0u) {
        const u32 buffer = frame.at(0xF0u);
        call_slot(game, source, 8u, {buffer, source});
        copy_bytes(game, slot, buffer, 0xEDu);
    } else {
        build_packet(game, pointer_cast<Object_08B215B8>(slot), 0u, 0u, 0u, 0u);
    }
    cache_data_pointers(game, slot);
    advance_write_position(game, queue, 1u);
    if (self->queue.f24 == 0u) {
        Ptr<Object_08B21C74> previous = self->queue.f20;
        const u32 difference = previous ^ &g_default_packet;
        if (difference == 0u) previous = slot;
        self->queue.f28 = 1u;
        self->queue.f1C = previous;
        self->queue.f20 = slot;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Class_08CDA820_get_packet_with_toggled_kind(dest, object): the answer of a virtual call is returned by value. With object[4] == 0, build_packet(dest, 0, 0, 0, 0) builds the default value. Otherwise o = object[4]: the virtual slot 8 of o (a0 = a 0xED-byte buffer at sp + 0x1E0, a1 = o) fills the buffer, the 0xED bytes are copied to sp + 0xEE (halfword-wise: the address is 2 mod 4), build_remapped_packet(sp + 0x2D0, sp + 0xEE, object[8]) converts them
// into a second buffer and its 0xED bytes become *dest (the copy through sp is dead stack). On both paths the halfword at dest + 2 becomes 0x48 when it was zero and 0 otherwise (movn). v0 = dest.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (inner == 0u) {`; `put16(rt, dest + 2u, half_u(rt, dest + 2u) != 0u ? 0u : 0x48u);`
GT_FUNCTION(0x08B32B5Cu, Class_08CDA820_get_packet_with_toggled_kind, Word, (Game &game, Ptr<Object_08B32A98> dest, Ptr<Object_08B32B5C_1> object)) {
    GT_FRAME(0x3D0u);
    GT_LOCAL(Object_08B218A4, local_EE, 0xEEu);
    const Ptr<Object_08B32B5C_inner> inner = object->f4;
    if (inner == 0u) {
        build_packet(game, pointer_cast<Object_08B215B8>(dest), 0u, 0u, 0u, 0u);
    } else {
        const u32 buffer = frame.at(0x1E0u);
        call_pointer(game, inner->method_table->f8, {buffer, inner});
        copy_bytes(game, address_of(local_EE), buffer, 0xEDu);
        build_remapped_packet(game, frame.at(0x2D0u), &local_EE, object->f8);
        copy_bytes(game, dest, frame.at(0x2D0u), 0xEDu);
    }
    put16(game, dest + 2u, u16_at(game, dest + 2u) != 0u ? 0u : 0x48u);
    return dest;
}

// construct_object_from_counted_blocks(self, first, second): a constructor from two counted pointers {object, counter holder, word, counter holder}. self[0] / self[4] = first[0] /
// first[4] (a non-zero first[4] gets its counter at +4 incremented), self[8] = first[8], self[0xC] = first[0xC] (counted the same way), self[0x10..0x1C] the
// same from `second`; self[0x20] / self[0x24] = 0; func_08BACAD4 initialises self + 0x28, self + 0x38 and self + 0x48 and self + 0x60 (self[0x58] /
// self[0x5C] = 0 first); self[0x70] and self[0x74] = 0 and four 0xD4-byte records from self + 0x78 get -1 at +0xCC and zero bytes at +0xD0..0xD2;
// self[0x3C8] / self[0x3CC] = 0, self[0x8E0..0x8E8] = 0, self[0xAFC] = 0x3C888889 (a float), self[0xB00..0xB09] = 0; func_0889B088(self + 0xB0C, self),
// func_0889966C(self + 0xB14, self), self[0xB20] = D_08CC2318 (0x08CC2318) with the record at self + 0xB20 (+4 = self, +8 = 0, +0xC = 1) and
// func_08BACB08(self + 0xB30, self) (+0xC of that record = 2); self[0xB30] = D_08CC22F8 (0x08CC22F8), func_08BACB08(self + 0xB40, self);
// the vtable words 0x08CC2338 (0xB40), 0x08CC2358 (0xB4C), 0x08CC2318 (0xB58), 0x08CC2378 (0xB68), 0x08CC2398 (0xB74) with the back pointer self at +4 and a
// zero byte at +8 of each record (0xB58 also +0xC = 0), self[0xB80..0xB88] = 0. Ends with a tail jump to func_08B4E648(self + 0x8A0, ...) (it stores an
// identity matrix); v0 = 0x08CC2378 and v1 = 0x08CC2398 stay as the original leaves them.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots
// included): `if (counted_a != 0u) increment_counter(Game{rt, ctx}, counted_a + 4u);`; `if (counted_d != 0u) increment_counter(Game{rt, ctx}, counted_d + 4u);`
GT_FUNCTION(0x08BACF7Cu, construct_object_from_counted_blocks, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0889C2C0_2> first, Ptr<Object_0889C2C0_2> second)) {
    GT_FRAME(0x20u);
    self->held_object = first->f0;
    const Ptr<Object_08873ADC_node> counted_a = first->first_counted;
    self->counted_node = counted_a;
    if (counted_a != 0u) increment_counter(game, counted_a + 4u);
    self->f8 = first->f8;
    const Ptr<Object_08873ADC_node> counted_b = first->second_counted;
    self->first_record.holder = pointer_cast<Object_08874820_new_holder>(counted_b);
    if (counted_b != 0u) increment_counter(game, counted_b + 4u);
    const Ptr<Object_08BACF7C_a0> second_half = self + 0x10u;
    self->first_record.block = pointer_cast<Object_08874820_new_block>(second->f0);
    const Ptr<Object_08873ADC_node> counted_c = second->first_counted;
    self->second_record.holder = pointer_cast<Object_08874820_new_holder>(counted_c);
    if (counted_c != 0u) increment_counter(game, counted_c + 4u);
    second_half->f8 = second->f8;
    const Ptr<Object_08873ADC_node> counted_d = second->second_counted;
    second_half->fC = counted_d;
    if (counted_d != 0u) increment_counter(game, counted_d + 4u);
    self->nested_owner = 0u;
    self->f24 = 0u;
    func_08BACAD4(game, address_of(self->f28));
    Ptr<Object_08909D98> part = address_of(self->container);
    for (u32 more = 1u; more != 0xFFFFFFFFu; --more, ++part) (void)func_08BACAD4(game, part);
    put(game, self + 0x58u, 0u);
    put(game, self + 0x5Cu, 0u);
    func_08BACAD4(game, address_of(self->second_node));
    put8(game, self + 0x70u, 0u);
    put(game, self + 0x74u, 0u);
    for (u32 record = self + 0x78u, left = 4u; left != 0u; --left, record += 0xD4u) {
        Ptr<Object_08BACF7C_record>(record)->fD2 = 0u;
        Ptr<Object_08BACF7C_record>(record)->fCC = 0xFFFFFFFFu;
        Ptr<Object_08BACF7C_record>(record)->fD0 = 0u;
        Ptr<Object_08BACF7C_record>(record)->fD1 = 0u;
    }
    const Ptr<Object_0889A5BC_list> list_8e0 = address_of(self->list);
    self->f3C8 = 0u;
    self->f3CC = 0u;
    list_8e0->f8 = 0u;
    list_8e0->end = 0u;
    self->list.begin = 0u;
    self->seconds = float_of(0x3C888889u);
    self->f8EC = 0u;
    self->clock = 0u;
    self->painter = 0u;
    self->fB08 = 0u;
    self->fB09 = 0u;
    func_0889B088(game, address_of(self->fB0C), self);
    func_0889966C(game, address_of(self->fB14), self);
    const Ptr<Object_08BACF7C_v1_b20> record_b20 = address_of(self->fB20);
    const Ptr<Object_08BACB08> record_b30 = address_of(self->fB30);
    record_b20->fC = 1u;
    record_b20->f4 = self;
    record_b20->f8 = 0u;
    self->fB20.f0 = methods_08CC2318;
    func_08BACB08(game, record_b30, self);
    record_b30->fC = 2u;
    self->fB30.method_table = methods_08CC22F8;
    func_08BACB08(game, address_of(self->fB40), self);
    const Ptr<Object_08BACF7C_a2> record_b4c = self + 0xB4Cu;
    const Ptr<Object_08BACF7C_a1> record_b58 = address_of(self->fB58);
    const Ptr<Object_08BACF7C_a3> record_b68 = address_of(self->fB68);
    const Ptr<Object_08BACF7C_t0> record_b74 = address_of(self->fB74);
    self->fB40.method_table = methods_08CC2338;
    self->fB40.fC = methods_08CC2358;
    record_b4c->f8 = 0u;
    record_b4c->f4 = self;
    record_b58->f8 = 0u;
    record_b58->fC = 0u;
    record_b58->f4 = self;
    record_b68->f8 = 0u;
    record_b68->f4 = self;
    record_b74->f8 = 0u;
    record_b74->f4 = self;
    self->fB58.f0 = methods_08CC2318;
    self->fB68.f0 = methods_08CC2378;
    self->fB74.f0 = methods_08CC2398;
    self->fB80 = 0u;
    self->fB84 = 0u;
    self->source = 0u;
    func_08B4E648(game, self + 0x8A0u);
}

// Class_08CC5488_construct(self, source): a constructor from a counted pointer. self[0] = D_08CC5488 (0x08CC5488); self[4] / self[8] = source[0] / source[4] (a non-zero source[4] gets its counter at +4 incremented), self[0xC] / self[0x10] = source[8] / source[0xC] (counted the same way), self[0x14] / self[0x18] = 0; then the sub-objects of self are built from five-word values made by func_089099F4(&v, 0)
// (each value copied through a second five-word temporary): Class_08CC54E0_construct(self + 0x1C, 0, -1, sp + 7, &copy, 0), Class_08CC54A8_construct(self + 0x48 / 0x64 / 0x80, 0, -1, sp + 6 / 5 / 4, -1, 0), Class_08CC54E0_construct(self + 0x9C, ..., sp + 3, ...), Class_08CC54A8_construct(self + 0xC8, ..., sp + 2), Class_08CC54E0_construct(self + 0xE4, ..., sp + 1, ...) and Class_08CC54E0_construct(self + 0x110, ..., sp, ...);
// self[0x158] (byte) and the seven words self[0x13C..0x154] = 0. v0 = the last call's answer.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (counted_a != 0u) increment_counter(Game{rt, ctx}, counted_a + 4u);`; `if (counted_b != 0u) increment_counter(Game{rt, ctx}, counted_b + 4u);`
GT_FUNCTION(0x08BD5870u, Class_08CC5488_construct, Void, (Game &game, Ptr<Object_08BD2D60> self, Ptr<Object_08BD5870_1> source)) {
    GT_FRAME(0xD0u);
    self->method_table = methods_08CC5488;
    self->f4 = source->f0;
    const Ptr<Object_08BD5600_shared> counted_a = source->f4;
    self->shared_a = counted_a;
    if (counted_a != 0u) increment_counter(game, counted_a + 4u);
    self->fC = source->f8;
    const Ptr<Object_08BD5600_shared> counted_b = source->counted_b;
    self->shared_b = counted_b;
    if (counted_b != 0u) increment_counter(game, counted_b + 4u);
    self->f14 = 0u;
    self->shared_c = 0u;  // the delay slot of the jal
    // One of the six five-word values: the callee fills `value`, the original copies it word by word to `copy` and passes both a3 (a dead-stack address) and the copy.
    const auto build = [&](u32 value, u32 copy, Ptr<Object_08BD343C> target, u32 tag) {
        func_089099F4(game, frame.at(value), 0u);
        const u32 w0 = word(game, frame.at(value));
        const u32 w1 = word(game, frame.at(value + 4u));
        const u32 w2 = word(game, frame.at(value + 8u));
        const u32 w3 = word(game, frame.at(value + 0xCu));
        const u32 w4 = word(game, frame.at(value + 0x10u));
        put(game, frame.at(copy), w0);
        put(game, frame.at(copy + 4u), w1);
        put(game, frame.at(copy + 8u), w2);
        put(game, frame.at(copy + 0xCu), w3);
        put(game, frame.at(copy + 0x10u), w4);
        Class_08CC54E0_construct(game, target, 0u, 0xFFFFFFFFu, frame.at(tag), frame.at(copy), 0u);
    };
    build(0x94u, 0x44u, address_of(self->f1C), 7u);
    Class_08CC54A8_construct(game, address_of(self->f48), 0u, 0xFFFFFFFFu, frame.at(6u), 0xFFFFFFFFu, 0u);
    Class_08CC54A8_construct(game, address_of(self->f64), 0u, 0xFFFFFFFFu, frame.at(5u), 0xFFFFFFFFu, 0u);
    Class_08CC54A8_construct(game, address_of(self->f80), 0u, 0xFFFFFFFFu, frame.at(4u), 0xFFFFFFFFu, 0u);
    build(0x80u, 0x30u, address_of(self->f9C), 3u);
    Class_08CC54A8_construct(game, address_of(self->fC8), 0u, 0xFFFFFFFFu, frame.at(2u), 0xFFFFFFFFu, 0u);
    build(0x6Cu, 0x1Cu, address_of(self->fE4), 1u);
    build(0x58u, 8u, address_of(self->f110), 0u);
    self->f158 = 0u;
    for (u32 offset = 0x13Cu; offset != 0x158u; offset += 4u) put(game, self + offset, 0u);
}

// fill_insert_float_pairs(vector, position, count, value): insert_four_byte_copies for 8-byte elements (two floats copied with lwc1 / swc1, the temporary at sp + 0xC, the count at sp + 0x20): move_tail move_tail_float_pairs, fill_uninit fill_n_float_pairs, copy_uninit copy_uninit_float_pairs, fill fill_float_pairs, the element move loop copies two words per element.
// Without room fill_insert_grow runs with the aligned allocator gt_libc_memalign(0x10, bytes), limit 0x1FFFFFFF, message D_08CA43C8, copy copy_float_pairs_for_insertion, fill fill_n_float_pairs_2 and destroy func_08BF0BF0.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count) {`; `const u32 temp = frame.at(0xCu);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i, source -= 8u, dest -= 8u) {`
GT_FUNCTION(0x08BF1768u, fill_insert_float_pairs, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BF0DA0> position, u32 count, Ptr<Object_08BF1768_3> value)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x20u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->capacity[0u] - end) >> 3);
    if (room < count) {
        const GrowRow grow{0x08BF114Cu, 0x08BF111Cu, 0x08BF0BF0u, text_08CA43C8, 0x1FFFFFFFu, 3u, false, 0x10u};
        fill_insert_grow(game, frame, vector, position, count, value, grow);
        return;
    }
    const u32 temp = frame.at(0xCu);
    const u32 value_high = value->f4;
    const u32 value_low = value->f0;
    put(game, temp, value_low);
    put(game, temp + 4u, value_high);  // the delay slot of the beqz
    const u32 tail = static_cast<u32>(signed_of(end - position) >> 3);
    if (count < tail) {
        const u32 step = count << 3;
        move_tail_float_pairs(game, end - step, end, pointer_cast<Object_08BF0C9C_2>(end));
        const u32 source_end = end - step;
        const u32 moves = static_cast<u32>(signed_of(source_end - position) >> 3);
        vector->f0[1u] += step;  // the delay slot of the blez
        if (signed_of(moves) > 0) {
            u32 source = source_end - 8u;
            u32 dest = end - 8u;
            for (u32 i = 0u; i != moves; ++i, source -= 8u, dest -= 8u) {
                const u32 low = Ptr<Object_08BF1768_source>(source)->f0;
                Ptr<Object_08BF1768_dest>(dest)->f0 = low;
                const u32 high = Ptr<Object_08BF1768_source>(source)->f4;
                Ptr<Object_08BF1768_dest>(dest)->f4 = high;
            }
        }
        fill_float_pairs(game, position, position + step, temp);
    } else {
        fill_n_float_pairs(game, pointer_cast<Object_08BF0E04>(end), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 3);
        vector->f0[1u] = grown;
        copy_uninit_float_pairs(game, position, end, pointer_cast<Object_08BF0DCC_2>(grown));
        vector->f0[1u] += (tail << 3);
        fill_float_pairs(game, position, end, temp);
    }
}

// fill_insert_elements_2(vector, position, count, value): insert_four_byte_copies for 32-byte elements: the temporary at sp + 0x10 is built by copy_vec4_over_default_2(&temp, value) and takes the word value[0x10] at sp + 0x20; the count is at sp + 0x30; move_tail move_20_byte_record_tail, fill_uninit fill_32byte_vec4_records, copy_uninit copy_uninitialized_20_byte_records, fill fill_vector4_records; the element move is Vector4_assign(dest, source) (unless they are the same address) plus the word at +0x10.
// Without room fill_insert_grow runs with the aligned allocator gt_libc_memalign(0x10, bytes), limit 0x07FFFFFF, message D_08CA8644, copy copy_20_byte_records_on_grow, fill construct_items_from_source and destroy func_08BE5888.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (room < count) {`; `const u32 temp = frame.at(0x10u);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i, word_source -= 0x20u, word_dest -= 0x20u) {`; `if (dest != source) {`
GT_FUNCTION(0x08C0E3B8u, fill_insert_elements_2, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BE6028> position, u32 count, Ptr<Object_08C0E3B8_3> value)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->capacity[0u] - end) >> 5);
    if (room < count) {
        const GrowRow grow{0x08C0D880u, 0x08C0D8F8u, 0x08BE5888u, text_08CA8644, 0x07FFFFFFu, 5u, false, 0x10u};
        fill_insert_grow(game, frame, vector, position, count, value, grow);
        return;
    }
    const u32 temp = frame.at(0x10u);
    copy_vec4_over_default_2(game, temp, value);
    const Ptr<Object_08BF0C9C_1> current_end = vector->f0[1u];
    put(game, frame.at(0x20u), value->f10);
    const u32 tail = static_cast<u32>(signed_of(current_end - position) >> 5);
    if (count < tail) {
        const u32 step = count << 5;
        move_20_byte_record_tail(game, current_end - step, current_end, pointer_cast<Object_08C0D9E0_2>(current_end));
        const u32 source_end = current_end - step;
        const u32 moves = static_cast<u32>(signed_of(source_end - position) >> 5);
        vector->f0[1u] += step;  // the delay slot of the blez
        if (signed_of(moves) > 0) {
            u32 word_dest = current_end - 0x10u;
            u32 word_source = source_end - 0x10u;
            u32 dest = current_end;
            u32 source = source_end;
            for (u32 i = 0u; i != moves; ++i, word_source -= 0x20u, word_dest -= 0x20u) {
                dest -= 0x20u;
                source -= 0x20u;
                if (dest != source) {
                    Vector4_assign(game, dest, source);
                    Ptr<Object_08C0E3B8_word_dest>(word_dest)->f0 = Ptr<Object_08C0E3B8_word_source>(word_source)->f0;
                }
            }
        }
        fill_vector4_records(game, position, position + step, temp);
    } else {
        fill_32byte_vec4_records(game, pointer_cast<Object_08BE6028>(current_end), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 5);
        vector->f0[1u] = grown;
        copy_uninitialized_20_byte_records(game, position, current_end, pointer_cast<Object_08C0D968_2>(grown));
        vector->f0[1u] += (tail << 5);
        fill_vector4_records(game, position, current_end, temp);
         // the sll v0, s1, 5 before the last jal, which leaves v0 alone
    }
}

// insert_element_into_vector(self, position, value): the insertion of one 16-byte element (four floats) before `position` in a vector {begin, end, capacity}. With room (end != capacity): a non-null end gets a copy of the last element, the end grows by 0x10, `value` is copied to sp + 4, the elements from `position` up to the old last one are moved up one place from the back
// (v elements, copy_backward) and position takes the copy (unless position is the temporary itself). v0 = sp + 4. Without room: size = (end - begin) >> 4 (0x0FFFFFFF calls throw_length_error(D_08CA9B68)), bytes = 0x10 for an empty vector, size * 0x20 otherwise (0xFFFFFFF0 when the doubling overflowed), block = allocate_memory(bytes, 4),
// e = copy_block_range_2(begin, position, block, sp + 2), a non-null e gets the value, last = copy_block_range_2(position, end, e + 0x10, sp + 1), func_08C16074(begin, end, sp) destroys the old elements, a non-null old block is freed with free_memory(begin, ((capacity - begin) >> 4) << 4, 4) and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (end == word(rt, self + 8u)) {`; `if (size == 0x0FFFFFFFu) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CA9B68u});`; `bytes = doubled < size ? 0xFFFFFFF0u : doubled << 4;`; `if (e != 0u) copy16(Game{rt, ctx}, e, value);`; `if (end != 0u) copy16(Game{rt, ctx}, end, end - 0x10u);`; `if (signed_of(moved) > 0) {`; `for (u32 done = 0u; done != moved; ++done, source -= 0x10u, dest -= 0x10u) copy16(Game{rt, ctx}, dest`; `if (position != temp) copy16(Game{rt, ctx}, position, temp);`
GT_FUNCTION(0x08C16984u, insert_element_into_vector, Void, (Game &game, Ptr<Object_08C16984> self, Ptr<Object_08C15F9C> position, Ptr<Vector4> value)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C15F9C> end = self->end;
    if (end == self->f8) {
        const Ptr<Object_08C15F9C> begin = self->begin;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        if (size == 0x0FFFFFFFu) (void)throw_length_error(game, text_08CA9B68);
        u32 bytes = 0x10u;
        if (size != 0u) {
            const u32 doubled = size << 1;
            bytes = doubled < size ? 0xFFFFFFF0u : doubled << 4;
        }
        const Ptr<Object_08C15F9C> block = allocate_memory(game, bytes, 4u);
        const Ptr<Object_08C16984_e> e = copy_block_range_2(game, self->begin, position, block);
        if (e != 0u) copy16(game, e, value);
        const Ptr<Object_08C15F9C> last = copy_block_range_2(game, position, self->end, address_of(e->block));
        func_08C16074(game, self->begin, self->end);
        const Ptr<Object_08C15F9C> old_begin = self->begin;
        if (old_begin != 0u) (void)free_memory(game, old_begin);
        self->f8 = block + bytes;
        self->end = last;
        self->begin = block;
        return;
    }
    if (end != 0u) copy16(game, end, end - 0x10u);
    const Ptr<Object_08C15F9C> top = self->end;
    self->end = top + 0x10u;
    const u32 last_old = top - 0x10u;
    const u32 temp = frame.at(4u);
    copy16(game, temp, value);
    const u32 moved = static_cast<u32>(signed_of(last_old - position) >> 4);
    if (signed_of(moved) > 0) {
        // copy_backward: the guard `a1 != a2` of the original compares two addresses 0x10 apart, never equal.
        u32 source = top - 0x20u;
        u32 dest = last_old;
        for (u32 done = 0u; done != moved; ++done, source -= 0x10u, dest -= 0x10u) copy16(game, dest, source);
    }
    if (position != temp) copy16(game, position, temp);
}

// insert_four_byte_copies(vector, position, count, value): the insertion of `count` copies of the 4-byte element *value (read with lwl / lwr) before `position`, for a vector {begin, end, capacity} of elements that the original moves halfword-wise. Nothing happens for count == 0 (v0 untouched). With room (capacity - end >= count elements) the value is copied to sp + 8 and, with
// tail = (end - position) >> 2: count < tail moves the last `count` elements up with copy_halfword_pairs_for_shift_up(end - 4 * count, end, end, sp + 6), grows the end, copies the elements between `position` and the old end up by `count` places from the back (two halfwords each) and fills [position, position + 4 * count) with fill_halfword_pair_range; otherwise fill_halfword_pairs(end, count - tail, &temp, sp + 5) fills past the end,
// the end grows by (count - tail) * 4, copy_tail_four_byte_elements(position, end, new end, sp + 4) copies the tail, the end grows by tail * 4 and fill_halfword_pair_range(position, end, &temp) fills. v0 = the last call's answer. Without room fill_insert_grow does it (plain allocator gt_libc_malloc, limit 0x3FFFFFFF, message D_08CB4AFC).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count) {`; `const u32 temp = frame.at(8u);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i) {`
GT_FUNCTION(0x08C4BB10u, insert_four_byte_copies, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08C4B014> position, u32 count, Ptr<Object_08C4BB10_3> value)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->capacity[0u] - end) >> 2);
    if (room < count) {
        const GrowRow grow{0x08C4B23Cu, 0x08C4B20Cu, 0x08C498D4u, text_08CB4AFC, 0x3FFFFFFFu, 2u, true};
        fill_insert_grow(game, frame, vector, position, count, value, grow);
        return;
    }
    const u32 temp = frame.at(8u);
    put(game, temp, (static_cast<u32>(value->low_byte) | static_cast<u32>(value->f1) << 8 |
           static_cast<u32>(value->f2) << 16 | static_cast<u32>(value->f3) << 24));  // the delay slot of the beqz
    const u32 tail = static_cast<u32>(signed_of(end - position) >> 2);
    if (count < tail) {
        const u32 step = count << 2;
        copy_halfword_pairs_for_shift_up(game, end - step, end, pointer_cast<Object_08C4AD60_2>(end));
        const Ptr<Object_08C4BB10_source> source_end = end - step;
        const u32 moves = static_cast<u32>(signed_of(source_end - position) >> 2);
        vector->f0[1u] += step;  // the delay slot of the blez
        if (signed_of(moves) > 0) {
            u32 source = source_end;
            u32 dest = end;
            for (u32 i = 0u; i != moves; ++i) {
                source -= 4u;
                const u32 low = Ptr<Object_08C4BB10_source>(source)->f0;
                const u32 high = Ptr<Object_08C4BB10_source>(source)->f2;
                dest -= 4u;
                put16(game, dest, low);
                put16(game, dest + 2u, high);
            }
        }
        fill_halfword_pair_range(game, position, position + step, temp);
    } else {
        fill_halfword_pairs(game, pointer_cast<Object_08C4ADF0>(end), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 2);
        vector->f0[1u] = grown;
        copy_tail_four_byte_elements(game, pointer_cast<Object_08C4B040>(position), end, pointer_cast<Object_08C4B040>(grown));
        vector->f0[1u] += (tail << 2);
          // the lw v1, 4(s1) the original makes last on this path
        fill_halfword_pair_range(game, position, end, temp);
    }
}

} // namespace gt::game
