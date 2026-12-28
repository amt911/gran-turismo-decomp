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

u32 word_unaligned(Runtime &rt, u32 address) {
    return static_cast<u32>(u8_at(rt, address)) | static_cast<u32>(u8_at(rt, address + 1u)) << 8 |
           static_cast<u32>(u8_at(rt, address + 2u)) << 16 | static_cast<u32>(u8_at(rt, address + 3u)) << 24;
}

void own_put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (unsigned i = 0u; i < 4u; ++i) put8(rt, address + i, static_cast<u8>(value >> (8u * i)));
}

u32 load_word(Runtime &rt, u32 address) {
    return (address & 3u) != 0u ? (static_cast<u32>(u8_at(rt, address)) | static_cast<u32>(u8_at(rt, address + 1u)) << 8 |
           static_cast<u32>(u8_at(rt, address + 2u)) << 16 | static_cast<u32>(u8_at(rt, address + 3u)) << 24) : word(rt, address);
}

void store_word(Runtime &rt, u32 address, u32 value) {
    if ((address & 3u) != 0u) own_put_unaligned(rt, address, value); else put(rt, address, value);
}

void copy_blocks(Runtime &rt, u32 dest, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 16u) {
        const u32 w0 = load_word(rt, source + offset);
        const u32 w1 = load_word(rt, source + offset + 4u);
        const u32 w2 = load_word(rt, source + offset + 8u);
        const u32 w3 = load_word(rt, source + offset + 12u);
        store_word(rt, dest + offset, w0);
        store_word(rt, dest + offset + 4u, w1);
        store_word(rt, dest + offset + 8u, w2);
        store_word(rt, dest + offset + 12u, w3);
    }
}

void copy_bytes(Runtime &rt, u32 dest, u32 source, u32 bytes) {
    for (u32 i = 0u; i != bytes; ++i) put8(rt, dest + i, u8_at(rt, source + i));
}

void increment_counter(Runtime &rt, u32 address) {
    put(rt, address, word(rt, address) + 1u);
}

void copy16(Runtime &rt, u32 dest, u32 source) {
    const u32 w0 = word(rt, source);
    const u32 w1 = word(rt, source + 4u);
    const u32 w2 = word(rt, source + 8u);
    const u32 w3 = word(rt, source + 0xCu);
    put(rt, dest, w0);
    put(rt, dest + 4u, w1);
    put(rt, dest + 8u, w2);
    put(rt, dest + 0xCu, w3);
}

struct GrowRow {
    u32 copy_block;
    u32 fill_block;
    u32 destroy_range;
    u32 message;
    u32 limit;
    unsigned shift;
    bool plain;
    u32 align = 0u;  // non-zero: the block comes from func_08B35840(align, bytes) (no zero check) and is freed like the plain one
};

u32 fill_insert_grow(Game &game, const Frame &frame, u32 vector, u32 position, u32 count, u32 value, const GrowRow &g) {
    u32 result = 0u;
    const u32 end = word(game, vector + 4u);
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> g.shift);
    put(game, frame.at(0xCu), size);
    if (g.limit - size < count) (void)func_08B5ADDC(game, g.message);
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
        block = func_08A5BC20(game, bytes, 4u);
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
    const u32 capacity = word(game, vector + 8u);
    if (!g.plain && g.align == 0u) {
        if (old_begin != 0u) (void)func_08A5BC54(game, old_begin);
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

// func_0881B0D8(self, dest): the packed copy of a record with a table: 0x30 bytes of self, then func_08B79A88(dest + 0x30, self[0x30], n * 34) with n = self[0], then 0x190 bytes from self + 0x34 and 0x190 from self + 0x1C4 right behind the table (dest + 0x30 + n * 34), and for the 30 eight-byte entries from self + 0x354
// func_088A6F74(entry, cursor) with the cursor starting behind the second block and each call's answer the next cursor. v0 = the last answer.
GT_FUNCTION(0x0881B0D8u, func_0881B0D8, Void, (Game &game, Ptr<Object_0881AA44> self, Ptr<Object_0881B0D8_1> dest)) {
    GT_FRAME(0x10u);
    copy_blocks(game, dest, self, 0x30u);
    const u32 count = self->f0;
    gt_libc_memcpy(game, address_of(dest->f30), self->f30, (count << 1) + (count << 5));
    u32 cursor = dest + 0x30u;
    const u32 after_table = self->f0;
    cursor += (after_table << 1) + (after_table << 5);
    copy_blocks(game, cursor, self + 0x34u, 0x190u);
    cursor += 0x190u;
    copy_blocks(game, cursor, self + 0x1C4u, 0x190u);
    Ptr<Object_088A6DEC_1> next = cursor + 0x190u;
    for (u32 i = 0u, entry = self + 0x354u; i != 0x1Eu; ++i, entry += 8u) next = func_088A6F74(game, entry, next);
}

// func_0886CE44(self): a constructor that builds its object on the heap. self[0] = D_08CBF748 (0x08CBF748); s1 = func_08B62344(0x338) is initialised by func_08B93A70(s1); s1[0xC], [0x28], [0x2C], [0x30] (byte), [0x34], [0x44] = 0 around func_0887D080(s1 + 0x38) and func_0890B2F4(s1 + 0x60); the fields 0x68-0x84 are zeroed and func_0887DE44(s1 + 0x88, self) runs; s1[0xF8] takes D_08CC6838 and then D_08CC6850 (0x08CC6838 / 0x08CC6850)
// around the zeroed fields 0xEC-0x108 and func_08B28DCC(s1 + 0x110); the float block at 0x138-0x17C (1.0f at 0x148, 0x160, 0x164, the pair copied to 0x16C-0x178 and the low three bits of s1[0x17C] cleared) and sixteen zero words from 0x184; the two lists at 0x1C4 / 0x1DC / 0x1F4 (self-pointing heads); memset(s1 + 0x20C, 0, 0x100) and memset(s1 + 0x30C, 0, 0x20) with 14 bytes from D_08C9F754 (0x08C9F754) copied to s1 + 0x30C;
// zero words at 0x10-0x18 and 0x1C-0x24, two entries of (0x48, 0x50 = 0, 0x58 = s1 + 0x60), three halfwords at 0x330-0x334 and self[4] = s1. v0 = s1 + 0x330, v1 = 2, f0 = 1.0f.
GT_FUNCTION(0x0886CE44u, func_0886CE44, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CBF748;
    const Ptr<Object_08B93A2C> s1 = static_cast<u32>(func_08B62344(game, 0x338u));
    func_08B93A70(game, s1);
    const Ptr<Object_0890AFC0> s3 = address_of(s1->f60);
    s1->fC = 0u;
    s1->f28 = 0u;
    s1->f2C = 0u;
    s1->f30 = 0u;
    s1->f34 = 0u;  // the delay slot of the jal
    func_0887D080(game, address_of(s1->f38));
    s1->f44 = 0u;  // the delay slot of the jal
    func_0890B2F4(game, s3);
    s1->f68 = 0u;
    s1->f6C = 0u;
    s1->f70 = 0u;
    s1->f74 = 0u;
    s1->f78 = 0u;
    s1->f7C = 0u;
    s1->f80 = 0u;
    s1->f84 = 0u;  // the delay slot of the jal
    func_0887DE44(game, address_of(s1->f88), self);
    s1->fF8.f0 = methods_08CC6838;
    s1->fEC = 0u;
    s1->fF0 = 0u;
    s1->fF4 = 0u;
    put(game, s1 + 0xFCu, 0u);
    s1->fF8.f8 = 0u;
    put(game, s1 + 0x104u, 0u);
    s1->fF8.f10 = 0u;  // the delay slot of the jal
    func_08B28DCC(game, s1 + 0x110u);
    const u32 one = 0x3F800000u;
    put(game, s1 + 0x150u, 0u);
    const Ptr<Object_0886CE44_v1> v1 = address_of(s1->f15C);
    s1->fF8.f0 = methods_08CC6850;
    put(game, s1 + 0x138u, 0u);
    s1->fF8.f44 = 0u;
    put(game, s1 + 0x144u, 0u);
    put(game, s1 + 0x148u, one);
    put8(game, s1 + 0x14Cu, 0u);
    put(game, s1 + 0x154u, 0u);
    put(game, s1 + 0x158u, 0u);
    put(game, s1 + 0x15Cu, 0u);
    u32 cleared = v1->f20 & ~7u;
    v1->f8 = one;
    v1->fC = 0u;
    const u32 pair_a = v1->f8;
    const u32 pair_b = v1->fC;
    v1->f20 = cleared;
    v1->f10 = pair_a;
    v1->f14 = pair_b;
    v1->f4 = one;
    v1->f18 = pair_a;
    v1->f1C = pair_b;
    put(game, s1 + 0x180u, 0u);
    for (u32 i = 0u, a2 = s1 + 0x184u; i != 0x10u; ++i, a2 += 4u) put(game, a2, 0u);
    const Ptr<Object_0886CE44_list_a> list_a = address_of(s1->f1DC);
    const Ptr<Object_0886CE44_list_c> list_c = address_of(s1->f1F4);
    const Ptr<Object_0886CE44_list_b> list_b = address_of(s1->f1C4);
    const u32 t0 = s1 + 0x1C8u;
    const u32 t1 = s1 + 0x1E0u;
    const u32 t2 = s1 + 0x1F8u;
    list_b->f14 = 0u;
    const Ptr<u8> s0 = address_of(s1->f30C);
    list_b->f10 = t0;
    list_b->fC = t0;
    list_a->f10 = t1;
    list_a->fC = t1;
    list_b->f4 = 0u;
    list_b->f8 = 0u;
    list_a->f4 = 0u;
    list_a->f14 = 0u;
    list_a->f8 = 0u;
    list_c->f10 = t2;
    list_c->f4 = 0u;
    list_c->f14 = 0u;
    list_c->f8 = 0u;
    list_c->fC = t2;
    s1->f32C = 0u;  // the delay slot of the jal
    gt_libc_memset(game, s1 + 0x20Cu, 0u, 0x100u);
    gt_libc_memset(game, s0, 0u, 0x20u);
    const Ptr<Object_0886CE44_text> text = pointer_cast<Object_0886CE44_text>(table_08C9F754);
    const u32 w0 = (static_cast<u32>(text->f0) | static_cast<u32>(text->f1) << 8 |
           static_cast<u32>(text->f2) << 16 | static_cast<u32>(text->f3) << 24);
    const u32 w1 = word_unaligned(game, text + 4u);
    const u32 w2 = word_unaligned(game, text + 8u);
    own_put_unaligned(game, s0, w0);
    own_put_unaligned(game, s0 + 4u, w1);
    own_put_unaligned(game, s0 + 8u, w2);
    s0[12u] = text->fC;
    s0[13u] = text->fD;
    for (u32 a3 = s1, i = 0u; i != 3u; ++i, a3 += 4u) {
        put(game, a3 + 0x10u, 0u);
        put(game, a3 + 0x1Cu, 0u);
    }
    for (u32 v0 = s1, i = 0u; i != 2u; ++i, v0 += 4u) {
        put(game, v0 + 0x48u, 0u);
        put(game, v0 + 0x50u, 0u);
        put(game, v0 + 0x58u, s3);
    }
    const Ptr<Object_0886DB78_result> tail = address_of(s1->f330);
    s1->f330.f0 = 0u;
    tail->f4 = 0u;
    tail->f2 = 0u;
    self->f4 = pointer_cast<Object_0886AF24_inner>(s1);
}

// func_088D2320(source, dest): the packed copy of a record: dest[0] = source byte 0, then the words source[4] and source[8] at dest + 1 and dest + 5, 0xC0 bytes from source + 0xC, 0x40 from source + 0xCC (the 0x40 from source + 0x10C are skipped), 0xC0 from source + 0x14C, three words from source + 0x20C, one from source + 0x218, three from source + 0x220 and four from source + 0x304, each run packed right behind the previous one
// (the destination offsets 9, 0xC9, 0x109, 0x1C9, 0x1D5, 0x1D9, 0x1E5 are the asm's t1, a3, t3, v1, a3, a1, a0). The copies are word-wise when both addresses are aligned and lwl/lwr/swl/swr otherwise (the same bytes). v0 = t3 + 0xEC (the end of what was written), v1 = source[0x304].
GT_FUNCTION(0x088D2320u, func_088D2320, Void, (Game &game, Ptr<Object_088D2320> t4, Ptr<Object_088D2320_1> a1)) {
    a1->f0 = t4->f0;
    const u32 v0a = a1 + 1u;
    const Ptr<Object_088D2320_t1> t1 = a1 + 9u;
    const u32 t0 = t4 + 0xCu;
    const u32 v1a = a1 + 5u;
    store_word(game, v0a, t4->f4);
    store_word(game, v1a, t4->f8);
    copy_blocks(game, t1, t0, 0xC0u);
    const Ptr<Object_088D2320_a3> a3 = address_of(t1->fC0);
    copy_blocks(game, a3, t4 + 0xCCu, 0x40u);
    const u32 t3 = a3 + 0x40u;
    copy_blocks(game, t3, t4 + 0x14Cu, 0xC0u);
    const Ptr<Object_088D2320_t0b> t0b = address_of(t4->f20C);
    const u32 v0 = t4->f20C.f0;
    const u32 a2 = t0b->f4;
    const u32 t1b = t0b->f8;
    const u32 v1 = t3 + 0xC0u;
    store_word(game, v1, v0);
    store_word(game, v1 + 4u, a2);
    store_word(game, v1 + 8u, t1b);
    const u32 a3b = t3 + 0xCCu;
    const Ptr<Object_088D2320_t2> t2 = address_of(t4->f220);
    const u32 a1b = t3 + 0xD0u;
    store_word(game, a3b, t4->f218);
    const u32 v1c = t4->f220.f0;
    const u32 a3c = t2->f8;
    const u32 a2c = t2->f4;
    store_word(game, a1b, v1c);
    store_word(game, a1b + 4u, a2c);
    store_word(game, a1b + 8u, a3c);
    const Ptr<Object_088D2320_t0c> t0c = address_of(t4->f304);
    const u32 a0 = t3 + 0xDCu;
    const u32 v1d = t4->f304.f0;
    const u32 a1d = t0c->f4;
    const u32 a3d = t0c->fC;
    const u32 a2d = t0c->f8;
    store_word(game, a0, v1d);
    store_word(game, a0 + 4u, a1d);
    store_word(game, a0 + 8u, a2d);
    store_word(game, a0 + 0xCu, a3d);
}

// func_088D671C(self, source): a constructor. self[0] = a new block func_08B62344(0x118) (func_088EF524(block + 0x82) follows it); self[4] = the shared object at D_08D75FE0, whose first word is set to D_08CC36F8 (0x08CC36F8) the first time (guard byte at D_08D75FD8: func_08B6441C acquires, func_08B64494 releases); then the 0x116 bytes of *source (its first word is a pointer)
// are copied into the block in three runs (0x60 bytes, 0x22 from +0x60, 0x94 from +0x82), word-wise or halfword-wise like the asm (a2 | a3 aligned or not). v0 / v1 are the last loads of the copy: the two halfwords at +0x114 / +0x112, or (both addresses +0x82 aligned) the word at +0x112 and the word at +0x106.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (static_cast<s32>(sext8(byte_u(rt, guard))) == 0) {`; `if (call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {`; `if (((a2 | a3) & 3u) != 0u) {`; `for (; a2 != t0; a2 += 8u, a3 += 8u) {`; `for (; a2 != t0b; a2 += 0x10u, a3 += 0x10u) {`
GT_FUNCTION(0x088D671Cu, func_088D671C, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_08861CB0_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D5AA8_result> block = static_cast<u32>(func_08B62344(game, 0x118u));
    func_088EF524(game, address_of(block->f82));
    self->f0 = block;
    const Ptr<u8> guard = pointer_cast<u8>(&g_08D75FD8);
    const Ptr<Object_08BB8500> shared = pointer_cast<Object_08BB8500>(&g_08D75FE0);
    if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard)))) == 0) {
        if (static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(guard))) != 0u) {
            shared->f0 = methods_08CC36F8;
            func_08B64494(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    u32 a2 = source->f0;
    u32 a3 = self->f0;
    self->f4 = shared;
    copy_blocks(game, a3, a2, 0x60u);
    const Ptr<Object_088D5AA8_result> a0 = source->f0;
    const Ptr<Object_088D5AA8_result> v1 = self->f0;
    a2 = a0 + 0x60u;
    a3 = v1 + 0x60u;
    const u32 t0 = a0 + 0x80u;
    if (((a2 | a3) & 3u) != 0u) {
        for (; a2 != t0; a2 += 8u, a3 += 8u) {
            const u32 h0 = u16_at(game, a2);
            const u32 h1 = u16_at(game, a2 + 2u);
            const u32 h2 = u16_at(game, a2 + 4u);
            const u32 h3 = u16_at(game, a2 + 6u);
            put16(game, a3, h0);
            put16(game, a3 + 2u, h1);
            put16(game, a3 + 4u, h2);
            put16(game, a3 + 6u, h3);
        }
    } else {
        for (; a2 != t0; a2 += 0x10u, a3 += 0x10u) {
            const u32 w0 = word(game, a2);
            const u32 w1 = word(game, a2 + 4u);
            const u32 w2 = word(game, a2 + 8u);
            const u32 w3 = word(game, a2 + 0xCu);
            put(game, a3, w0);
            put(game, a3 + 4u, w1);
            put(game, a3 + 8u, w2);
            put(game, a3 + 0xCu, w3);
        }
    }
    put16(game, a3, u16_at(game, a2));
    const Ptr<Object_088D5AA8_result> a1 = source->f0;
    const Ptr<Object_088D5AA8_result> v1b = self->f0;
    a2 = a1 + 0x82u;
    a3 = v1b + 0x82u;
    const u32 t0b = a1 + 0x112u;
    if (((a2 | a3) & 3u) != 0u) {
        for (; a2 != t0b; a2 += 8u, a3 += 8u) {
            const u32 h0 = u16_at(game, a2);
            const u32 h1 = u16_at(game, a2 + 2u);
            const u32 h2 = u16_at(game, a2 + 4u);
            const u32 h3 = u16_at(game, a2 + 6u);
            put16(game, a3, h0);
            put16(game, a3 + 2u, h1);
            put16(game, a3 + 4u, h2);
            put16(game, a3 + 6u, h3);
        }
        const u32 v0 = u16_at(game, a2 + 2u);
        const u32 v1c = u16_at(game, a2);
        put16(game, a3 + 2u, v0);
        put16(game, a3, v1c);
    } else {
        for (; a2 != t0b; a2 += 0x10u, a3 += 0x10u) {
            const u32 w0 = word(game, a2);
            const u32 w1 = word(game, a2 + 4u);
            const u32 w2 = word(game, a2 + 8u);
            const u32 w3 = word(game, a2 + 0xCu);
            put(game, a3, w0);
            put(game, a3 + 4u, w1);
            put(game, a3 + 8u, w2);
            put(game, a3 + 0xCu, w3);
        }
        const u32 v0 = word(game, a2);
        put(game, a3, v0);
    }
}

// func_0897B108(self, owner): a constructor. func_08A76ACC(self); self[0] = D_08CBB740 (0x08CBB740), self[0x14] = owner and the list head self[0x18] / self[0x1C] point at self + 0x18; func_08B28DCC(self + 0x20), func_08B28D34(self + 0x48); the fields at 0x74-0x90 are zeroed; 0x58 bytes from D_08C8BEAC go to self + 0x94 and 0x58 from D_08C8BE54 to self + 0xEC; words and halfwords from D_08C8BE40-D_08C8BE50 fill 0x14A-0x158;
// the defaults 10 (0x168), 300 (0x16C), 1.0f (0x170), 20 (halfword 0x174), 6 (halfword 0x176), 0x00FFFFFF (0x17C); two more list heads at self + 0x184 and self + 0x18C; four func_08A76AA0 members at self + 0x19C..0x1A8; the floats 1.0f at 0x1BC, 0x1C4, 0x1D0 and 0x1D4, self[0x1F0] = -1 and the other fields up to 0x204 zero. The offsets follow the asm's base registers (v1 = self + 0x74, 0x15C, 0x1E0; a2 = self + 0x94 + 0x50, t2 = self + 0xEC + 0x50, a3 = self + 0x184, t0 = self + 0x18C). v0 = -1, v1 = self + 0x1E0, f0 = 1.0f.
GT_FUNCTION(0x0897B108u, func_0897B108, Void, (Game &game, Ptr<Object_08977674> s1, u32 owner)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(s1));
    const u32 one = 0x3F800000u;
    const Ptr<Object_08BEDD64> v1_18 = address_of(s1->f18);
    s1->f0 = pointer_cast<Object_08977674_0>(methods_08CBB740);
    s1->f18.f0 = pointer_cast<Object_08BEDD64_next>(v1_18);
    s1->f14 = owner;
    v1_18->f4 = v1_18;  // the delay slot of the jal
    func_08B28DCC(game, address_of(s1->f20));
    func_08B28D34(game, address_of(s1->f20.f28));
    const Ptr<Object_08978950_bits> v1_74 = s1 + 0x74u;
    v1_74->f4 = 0u;
    s1->f20.f28.f2C.f0 = 0u;
    s1->f20.f28.f2C.f8.f0 = 0u;
    s1->f20.f28.f2C.f8.f4 = 0u;
    v1_74->f10 = 0u;
    put8(game, s1 + 0x88u, 0u);
    put(game, s1 + 0x8Cu, 0u);
    put(game, s1 + 0x90u, 0u);
    u32 a3 = &g_08C8BEAC;
    copy_blocks(game, s1 + 0x94u, a3, 0x50u);
    a3 += 0x50u;
    const Ptr<Object_0897B108_a2> a2 = s1 + 0x94u + 0x50u;
    const u32 tail_4 = Ptr<Object_0897B108_a3>(a3)->f4;
    const u32 tail_0 = Ptr<Object_0897B108_a3>(a3)->f0;
    a2->f4 = tail_4;
    a2->f0 = tail_0;
    a3 = &g_08C8BE54;
    copy_blocks(game, s1 + 0xECu, a3, 0x50u);
    a3 += 0x50u;
    const Ptr<Object_0897B108_t2> t2 = address_of(s1->f13C);
    const u32 t1 = g_08C8BE4C;
    const u32 a0_50 = Ptr<Object_0897B108_a3_v2>(a3)->f4;
    const u32 a1_50 = Ptr<Object_0897B108_a3_v2>(a3)->f0;
    const u32 a2_48 = g_08C8BE48;
    const u32 v1_50 = g_08C8BE50;
    t2->f4 = a0_50;
    t2->f0 = a1_50;
    put16(game, s1 + 0x14Au, v1_50);
    put16(game, s1 + 0x154u, g_08C8BE44);
    put(game, s1 + 0x14Cu, a2_48);
    put(game, s1 + 0x168u, 10u);
    put(game, s1 + 0x158u, g_08C8BE40);
    s1->f174 = 0x14u;
    put(game, s1 + 0x16Cu, 0x12Cu);
    put(game, s1 + 0x150u, t1);
    bits(s1->f170) = one;
    s1->f176 = 6u;
    s1->f17C = 0x00FFFFFFu;
    put(game, s1 + 0x144u, 0u);
    put8(game, s1 + 0x148u, 0u);
    put8(game, s1 + 0x149u, 0u);
    put16(game, s1 + 0x156u, 0u);
    put(game, s1 + 0x15Cu, 0u);
    put8(game, s1 + 0x160u, 0u);
    put(game, s1 + 0x164u, 0u);
    s1->f178 = 0u;
    s1->f180 = 0u;
    const Ptr<Object_08BEDDC4> a3_184 = address_of(s1->f184);
    const Ptr<Object_08BEDDC4> t0_18c = address_of(s1->f18C);
    s1->f184.f0 = pointer_cast<Object_08BEDDC4_next>(a3_184);
    a3_184->f4 = a3_184;
    s1->f18C.f0 = pointer_cast<Object_08BEDDC4_next>(t0_18c);
    t0_18c->f4 = t0_18c;
    s1->f194 = 0u;
    s1->f198 = 0u;
    for (u32 s0 = s1 + 0x19Cu, s2 = 4u; s2 != 0u; --s2, s0 += 4u) (void)func_08A76AA0(game, s0);
    const Ptr<Object_0897B108_v1_1e0> v1_1e0 = address_of(s1->f1E0);
    put(game, s1 + 0x1D4u, one);
    s1->f1AC = 0u;
    s1->f1B0 = 0u;
    put8(game, s1 + 0x1B4u, 0u);
    put8(game, s1 + 0x1B5u, 0u);
    put(game, s1 + 0x1B8u, 0u);
    put(game, s1 + 0x1BCu, one);
    put(game, s1 + 0x1C0u, 0u);
    put(game, s1 + 0x1C4u, one);
    put(game, s1 + 0x1C8u, 0u);
    put(game, s1 + 0x1CCu, 0u);
    put(game, s1 + 0x1D0u, one);
    s1->f1E0.f0 = 0u;
    v1_1e0->f10 = 0xFFFFFFFFu;
    v1_1e0->f4 = 0u;
    v1_1e0->f8 = 0u;
    v1_1e0->fC = 0u;
    s1->f204 = 0u;
    s1->f200 = 0u;
    s1->f201 = 0u;
    s1->f202 = 0u;
    s1->f203 = 0u;
}

// func_08B22694(self): the push of one value into a ring buffer, under the LwMutex at self + 4 (func_08B344E0 locks, func_08B3457C unlocks). With the buffer q = self + 0x40: a full queue (q[0x18] == q[0xC]) is grown first (func_08B24A60(q, 1)); the slot s3 = q[0x10] + q[4] * q[0x14] (the mtlo / madd pair: lo = q[0x10], lo += q[4] * q[0x14]) receives the value: with self[0x2C] non-zero its virtual slot 8
// (a0 = a 0xED-byte buffer at sp + 0xF0, a1 = self[0x2C]) builds it and the 0xED bytes are copied to s3 (through sp: dead stack); otherwise func_08B215B8(s3, 0, 0, 0, 0) builds the default value. Then func_08B21C74(s3), func_08B24A8C(q, 1), and when self[0x64] is zero: self[0x5C] = s3 when self[0x60] is D_08D68B7C (0x08D68B7C), else the old self[0x60]; self[0x60] = s3 and self[0x68] = 1. v0 = the unlock call's answer.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (source != 0u) {`; `if (word(rt, s2 + 0x64u) == 0u) {`
GT_FUNCTION(0x08B22694u, func_08B22694, Word, (Game &game, Ptr<Object_0892B974> s2)) {
    GT_FRAME(0x200u);
    const u32 s4 = s2 + 4u;
    const Ptr<Object_08B242AC> s1 = address_of(s2->f40);
    gt_libc_page_heap_heap_lock(game, s4);
    if (s1->f18 == s1->fC) (void)func_08B24A60(game, s1, 1u);
    const u32 lo = s1->f10;
    const Ptr<Object_08B21C74> s3 = lo + s1->f4 * s1->f14;  // mtlo / madd / mflo: the low word
    const u32 source = s2->f2C;
    if (source != 0u) {
        const u32 buffer = frame.at(0xF0u);
        call_slot(game, source, 8u, {buffer, source});
        copy_bytes(game, s3, buffer, 0xEDu);
    } else {
        func_08B215B8(game, pointer_cast<Object_08B215B8>(s3), 0u, 0u, 0u, 0u);
    }
    func_08B21C74(game, s3);
    func_08B24A8C(game, s1, 1u);
    if (s2->f40.f24 == 0u) {
        Ptr<Object_08B21C74> v0 = s2->f40.f20;
        const u32 v1 = v0 ^ &g_08D68B7C;
        if (v1 == 0u) v0 = s3;  // movz v0, s3, v1
        s2->f40.f28 = 1u;
        s2->f40.f1C = v0;
        s2->f40.f20 = s3;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, s4));
}

// func_08B32B5C(dest, object): the answer of a virtual call is returned by value. With object[4] == 0, func_08B215B8(dest, 0, 0, 0, 0) builds the default value. Otherwise o = object[4]: the virtual slot 8 of o (a0 = a 0xED-byte buffer at sp + 0x1E0, a1 = o) fills the buffer, the 0xED bytes are copied to sp + 0xEE (halfword-wise: the address is 2 mod 4), func_08B22E94(sp + 0x2D0, sp + 0xEE, object[8]) converts them
// into a second buffer and its 0xED bytes become *dest (the copy through sp is dead stack). On both paths the halfword at dest + 2 becomes 0x48 when it was zero and 0 otherwise (movn). v0 = dest.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (inner == 0u) {`; `put16(rt, dest + 2u, half_u(rt, dest + 2u) != 0u ? 0u : 0x48u);`
GT_FUNCTION(0x08B32B5Cu, func_08B32B5C, Word, (Game &game, Ptr<Object_08B32A98> dest, Ptr<Object_08B32B5C_1> object)) {
    GT_FRAME(0x3D0u);
    GT_LOCAL(Object_08B218A4, local_EE, 0xEEu);
    const Ptr<Object_08B32B5C_inner> inner = object->f4;
    if (inner == 0u) {
        func_08B215B8(game, pointer_cast<Object_08B215B8>(dest), 0u, 0u, 0u, 0u);
    } else {
        const u32 buffer = frame.at(0x1E0u);
        call_pointer(game, inner->f0->f8, {buffer, inner});
        copy_bytes(game, address_of(local_EE), buffer, 0xEDu);
        func_08B22E94(game, frame.at(0x2D0u), &local_EE, object->f8);
        copy_bytes(game, dest, frame.at(0x2D0u), 0xEDu);
    }
    put16(game, dest + 2u, u16_at(game, dest + 2u) != 0u ? 0u : 0x48u);
    return dest;
}

// func_08BACF7C(self, first, second): a constructor from two counted pointers {object, counter holder, word, counter holder}. self[0] / self[4] = first[0] / first[4] (a non-zero first[4] gets its counter at +4 incremented), self[8] = first[8], self[0xC] = first[0xC] (counted the same way), self[0x10..0x1C] the same from `second` (the asm's a0 = self + 0x10); self[0x20] / self[0x24] = 0; func_08BACAD4 initialises self + 0x28, self + 0x38 and self + 0x48 (s0 += 0x10) and self + 0x60 (self[0x58] / self[0x5C] = 0 first); self[0x70] and self[0x74] = 0 and four 0xD4-byte records from self + 0x78 get -1 at +0xCC and zero bytes at +0xD0..0xD2;
// self[0x3C8] / self[0x3CC] = 0, self[0x8E0..0x8E8] = 0 (v0 = self + 0x8E0), self[0xAFC] = 0x3C888889 (a float), self[0xB00..0xB09] = 0; func_0889B088(self + 0xB0C, self), func_0889966C(self + 0xB14, self), self[0xB20] = D_08CC2318 (0x08CC2318) with the record at v1 = self + 0xB20 (+4 = self, +8 = 0, +0xC = 1) and func_08BACB08(self + 0xB30, self) (s1 + 0xC = 2); self[0xB30] = D_08CC22F8 (0x08CC22F8), func_08BACB08(self + 0xB40, self);
// the vtable words 0x08CC2338 (0xB40), 0x08CC2358 (0xB4C), 0x08CC2318 (0xB58), 0x08CC2378 (0xB68), 0x08CC2398 (0xB74) with the back pointer self at +4 and a zero byte at +8 of each record (a2 = self + 0xB4C, a1 = 0xB58 (+0xC = 0), a3 = 0xB68, t0 = 0xB74), self[0xB80..0xB88] = 0. Ends with a tail jump to func_08B4E648(self + 0x8A0, ...) (it stores an identity matrix); v0 = 0x08CC2378 and v1 = 0x08CC2398 stay as the original leaves them.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (counted_a != 0u) increment_counter(rt, counted_a + 4u);`; `if (counted_d != 0u) increment_counter(rt, counted_d + 4u);`
GT_FUNCTION(0x08BACF7Cu, func_08BACF7C, Void, (Game &game, Ptr<Object_088737EC> s2, Ptr<Object_0889C2C0_2> first, Ptr<Object_0889C2C0_2> second)) {
    GT_FRAME(0x20u);
    s2->f0 = first->f0;
    const Ptr<Object_08873ADC_node> counted_a = first->f4;
    s2->f4 = counted_a;
    if (counted_a != 0u) increment_counter(game, counted_a + 4u);
    s2->f8 = first->f8;
    const Ptr<Object_08873ADC_node> counted_b = first->fC;
    s2->fC.f0 = pointer_cast<Object_08874820_new_holder>(counted_b);
    if (counted_b != 0u) increment_counter(game, counted_b + 4u);
    const Ptr<Object_08BACF7C_a0> a0 = s2 + 0x10u;
    s2->fC.f4 = pointer_cast<Object_08874820_new_block>(second->f0);
    const Ptr<Object_08873ADC_node> counted_c = second->f4;
    s2->f14.f0 = pointer_cast<Object_08874820_new_holder>(counted_c);
    if (counted_c != 0u) increment_counter(game, counted_c + 4u);
    a0->f8 = second->f8;
    const Ptr<Object_08873ADC_node> counted_d = second->fC;
    a0->fC = counted_d;
    if (counted_d != 0u) increment_counter(game, counted_d + 4u);
    s2->f20 = 0u;
    s2->f24 = 0u;  // the delay slot of the jal
    func_08BACAD4(game, address_of(s2->f28));
    Ptr<Object_08909D98> s0 = address_of(s2->f38);
    for (u32 s1 = 1u; s1 != 0xFFFFFFFFu; --s1, ++s0) (void)func_08BACAD4(game, s0);
    put(game, s2 + 0x58u, 0u);
    put(game, s2 + 0x5Cu, 0u);  // the delay slot of the jal
    func_08BACAD4(game, address_of(s2->f60));
    put8(game, s2 + 0x70u, 0u);
    put(game, s2 + 0x74u, 0u);
    for (u32 record = s2 + 0x78u, left = 4u; left != 0u; --left, record += 0xD4u) {
        Ptr<Object_08BACF7C_record>(record)->fD2 = 0u;
        Ptr<Object_08BACF7C_record>(record)->fCC = 0xFFFFFFFFu;
        Ptr<Object_08BACF7C_record>(record)->fD0 = 0u;
        Ptr<Object_08BACF7C_record>(record)->fD1 = 0u;
    }
    const Ptr<Object_0889A5BC_list> v0_8e0 = address_of(s2->f8E0);
    s2->f3C8 = 0u;
    s2->f3CC = 0u;
    v0_8e0->f8 = 0u;
    v0_8e0->f4 = 0u;
    s2->f8E0.f0 = 0u;
    s2->fAFC = float_of(0x3C888889u);
    s2->f8EC = 0u;
    s2->fB00 = 0u;
    s2->fB04 = 0u;
    s2->fB08 = 0u;
    s2->fB09 = 0u;  // the delay slot of the jal
    func_0889B088(game, address_of(s2->fB0C), s2);
    func_0889966C(game, address_of(s2->fB14), s2);
    const Ptr<Object_08BACF7C_v1_b20> v1_b20 = address_of(s2->fB20);
    const Ptr<Object_08BACB08> s1_b30 = address_of(s2->fB30);
    v1_b20->fC = 1u;
    v1_b20->f4 = s2;
    v1_b20->f8 = 0u;
    s2->fB20.f0 = methods_08CC2318;  // the delay slot of the jal
    func_08BACB08(game, s1_b30, s2);
    s1_b30->fC = 2u;
    s2->fB30.f0 = methods_08CC22F8;  // the delay slot of the jal
    func_08BACB08(game, address_of(s2->fB40), s2);
    const Ptr<Object_08BACF7C_a2> a2 = s2 + 0xB4Cu;
    const Ptr<Object_08BACF7C_a1> a1 = address_of(s2->fB58);
    const Ptr<Object_08BACF7C_a3> a3 = address_of(s2->fB68);
    const Ptr<Object_08BACF7C_t0> t0 = address_of(s2->fB74);
    s2->fB40.f0 = methods_08CC2338;
    s2->fB40.fC = methods_08CC2358;
    a2->f8 = 0u;
    a2->f4 = s2;
    a1->f8 = 0u;
    a1->fC = 0u;
    a1->f4 = s2;
    a3->f8 = 0u;
    a3->f4 = s2;
    t0->f8 = 0u;
    t0->f4 = s2;
    s2->fB58.f0 = methods_08CC2318;
    s2->fB68.f0 = methods_08CC2378;
    s2->fB74.f0 = methods_08CC2398;
    s2->fB80 = 0u;
    s2->fB84 = 0u;
    s2->fB88 = 0u;
    func_08B4E648(game, s2 + 0x8A0u);
}

// func_08BD5870(self, source): a constructor from a counted pointer. self[0] = D_08CC5488 (0x08CC5488); self[4] / self[8] = source[0] / source[4] (a non-zero source[4] gets its counter at +4 incremented), self[0xC] / self[0x10] = source[8] / source[0xC] (counted the same way), self[0x14] / self[0x18] = 0; then the sub-objects of self are built from five-word values made by func_089099F4(&v, 0)
// (each value copied through a second five-word temporary): func_08BD3F30(self + 0x1C, 0, -1, sp + 7, &copy, 0), func_08BD3650(self + 0x48 / 0x64 / 0x80, 0, -1, sp + 6 / 5 / 4, -1, 0), func_08BD3F30(self + 0x9C, ..., sp + 3, ...), func_08BD3650(self + 0xC8, ..., sp + 2), func_08BD3F30(self + 0xE4, ..., sp + 1, ...) and func_08BD3F30(self + 0x110, ..., sp, ...);
// self[0x158] (byte) and the seven words self[0x13C..0x154] = 0. v0 = the last call's answer.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (counted_a != 0u) increment_counter(rt, counted_a + 4u);`; `if (counted_b != 0u) increment_counter(rt, counted_b + 4u);`
GT_FUNCTION(0x08BD5870u, func_08BD5870, Void, (Game &game, Ptr<Object_08BD2D60> self, Ptr<Object_08BD5870_1> source)) {
    GT_FRAME(0xD0u);
    self->f0 = methods_08CC5488;
    self->f4 = source->f0;
    const Ptr<Object_08BD5600_shared> counted_a = source->f4;
    self->f8 = counted_a;
    if (counted_a != 0u) increment_counter(game, counted_a + 4u);
    self->fC = source->f8;
    const Ptr<Object_08BD5600_shared> counted_b = source->fC;
    self->f10 = counted_b;
    if (counted_b != 0u) increment_counter(game, counted_b + 4u);
    self->f14 = 0u;
    self->f18 = 0u;  // the delay slot of the jal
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
        func_08BD3F30(game, target, 0u, 0xFFFFFFFFu, frame.at(tag), frame.at(copy), 0u);
    };
    build(0x94u, 0x44u, address_of(self->f1C), 7u);
    func_08BD3650(game, address_of(self->f48), 0u, 0xFFFFFFFFu, frame.at(6u), 0xFFFFFFFFu, 0u);
    func_08BD3650(game, address_of(self->f64), 0u, 0xFFFFFFFFu, frame.at(5u), 0xFFFFFFFFu, 0u);
    func_08BD3650(game, address_of(self->f80), 0u, 0xFFFFFFFFu, frame.at(4u), 0xFFFFFFFFu, 0u);
    build(0x80u, 0x30u, address_of(self->f9C), 3u);
    func_08BD3650(game, address_of(self->fC8), 0u, 0xFFFFFFFFu, frame.at(2u), 0xFFFFFFFFu, 0u);
    build(0x6Cu, 0x1Cu, address_of(self->fE4), 1u);
    build(0x58u, 8u, address_of(self->f110), 0u);
    self->f158 = 0u;
    for (u32 offset = 0x13Cu; offset != 0x158u; offset += 4u) put(game, self + offset, 0u);
}

// func_08BF1768(vector, position, count, value): func_08C4BB10 for 8-byte elements (two floats copied with lwc1 / swc1, the temporary at sp + 0xC, the count at sp + 0x20): move_tail func_08BF0C9C, fill_uninit func_08BF0E04, copy_uninit func_08BF0DCC, fill func_08BF0DA0, the element move loop copies two words per element.
// Without room fill_insert_grow runs with the aligned allocator func_08B35840(0x10, bytes), limit 0x1FFFFFFF, message D_08CA43C8, copy func_08BF114C, fill func_08BF111C and destroy func_08BF0BF0.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count) {`; `const u32 temp = frame.at(0xCu);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i, source -= 8u, dest -= 8u) {`
GT_FUNCTION(0x08BF1768u, func_08BF1768, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BF0DA0> position, u32 count, Ptr<Object_08BF1768_3> value)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x20u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->f8[0u] - end) >> 3);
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
        func_08BF0C9C(game, end - step, end, pointer_cast<Object_08BF0C9C_2>(end));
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
        func_08BF0DA0(game, position, position + step, temp);
    } else {
        func_08BF0E04(game, pointer_cast<Object_08BF0E04>(end), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 3);
        vector->f0[1u] = grown;
        func_08BF0DCC(game, position, end, pointer_cast<Object_08BF0DCC_2>(grown));
        vector->f0[1u] += (tail << 3);
        func_08BF0DA0(game, position, end, temp);
    }
}

// func_08C0E3B8(vector, position, count, value): func_08C4BB10 for 32-byte elements: the temporary at sp + 0x10 is built by func_0896418C(&temp, value) and takes the word value[0x10] at sp + 0x20; the count is at sp + 0x30; move_tail func_08C0D9E0, fill_uninit func_08BE6028, copy_uninit func_08C0D968, fill func_08C0DB4C; the element move is func_089641C4(dest, source) (unless they are the same address) plus the word at +0x10.
// Without room fill_insert_grow runs with the aligned allocator func_08B35840(0x10, bytes), limit 0x07FFFFFF, message D_08CA8644, copy func_08C0D880, fill func_08C0D8F8 and destroy func_08BE5888.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (room < count) {`; `const u32 temp = frame.at(0x10u);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i, word_source -= 0x20u, word_dest -= 0x20u) {`; `if (dest != source) {`
GT_FUNCTION(0x08C0E3B8u, func_08C0E3B8, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BE6028> position, u32 count, Ptr<Object_08C0E3B8_3> value)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->f8[0u] - end) >> 5);
    if (room < count) {
        const GrowRow grow{0x08C0D880u, 0x08C0D8F8u, 0x08BE5888u, text_08CA8644, 0x07FFFFFFu, 5u, false, 0x10u};
        fill_insert_grow(game, frame, vector, position, count, value, grow);
        return;
    }
    const u32 temp = frame.at(0x10u);
    func_0896418C(game, temp, value);
    const Ptr<Object_08BF0C9C_1> s0 = vector->f0[1u];
    put(game, frame.at(0x20u), value->f10);
    const u32 tail = static_cast<u32>(signed_of(s0 - position) >> 5);
    if (count < tail) {
        const u32 step = count << 5;
        func_08C0D9E0(game, s0 - step, s0, pointer_cast<Object_08C0D9E0_2>(s0));
        const u32 source_end = s0 - step;
        const u32 moves = static_cast<u32>(signed_of(source_end - position) >> 5);
        vector->f0[1u] += step;  // the delay slot of the blez
        if (signed_of(moves) > 0) {
            u32 word_dest = s0 - 0x10u;
            u32 word_source = source_end - 0x10u;
            u32 dest = s0;
            u32 source = source_end;
            for (u32 i = 0u; i != moves; ++i, word_source -= 0x20u, word_dest -= 0x20u) {
                dest -= 0x20u;
                source -= 0x20u;
                if (dest != source) {
                    func_089641C4(game, dest, source);
                    Ptr<Object_08C0E3B8_word_dest>(word_dest)->f0 = Ptr<Object_08C0E3B8_word_source>(word_source)->f0;
                }
            }
        }
        func_08C0DB4C(game, position, position + step, temp);
    } else {
        func_08BE6028(game, pointer_cast<Object_08BE6028>(s0), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 5);
        vector->f0[1u] = grown;
        func_08C0D968(game, position, s0, pointer_cast<Object_08C0D968_2>(grown));
        vector->f0[1u] += (tail << 5);
        func_08C0DB4C(game, position, s0, temp);
         // the sll v0, s1, 5 before the last jal, which leaves v0 alone
    }
}

// func_08C16984(self, position, value): the insertion of one 16-byte element (four floats) before `position` in a vector {begin, end, capacity}. With room (end != capacity): a non-null end gets a copy of the last element, the end grows by 0x10, `value` is copied to sp + 4, the elements from `position` up to the old last one are moved up one place from the back
// (v elements, copy_backward) and position takes the copy (unless position is the temporary itself). v0 = sp + 4. Without room: size = (end - begin) >> 4 (0x0FFFFFFF calls func_08B5ADDC(D_08CA9B68)), bytes = 0x10 for an empty vector, size * 0x20 otherwise (0xFFFFFFF0 when the doubling overflowed), block = func_08A5BC20(bytes, 4),
// e = func_08C16084(begin, position, block, sp + 2), a non-null e gets the value, last = func_08C16084(position, end, e + 0x10, sp + 1), func_08C16074(begin, end, sp) destroys the old elements, a non-null old block is freed with func_08A5BC54(begin, ((capacity - begin) >> 4) << 4, 4) and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (end == word(rt, self + 8u)) {`; `if (size == 0x0FFFFFFFu) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CA9B68u});`; `bytes = doubled < size ? 0xFFFFFFF0u : doubled << 4;`; `if (e != 0u) copy16(rt, e, value);`; `if (end != 0u) copy16(rt, end, end - 0x10u);`; `if (signed_of(moved) > 0) {`; `for (u32 done = 0u; done != moved; ++done, source -= 0x10u, dest -= 0x10u) copy16(rt, dest`; `if (position != temp) copy16(rt, position, temp);`
GT_FUNCTION(0x08C16984u, func_08C16984, Void, (Game &game, Ptr<Object_08C16984> self, Ptr<Object_08C15F9C> position, Ptr<Vector4> value)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C15F9C> end = self->f4;
    if (end == self->f8) {
        const Ptr<Object_08C15F9C> begin = self->f0;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        if (size == 0x0FFFFFFFu) (void)func_08B5ADDC(game, text_08CA9B68);
        u32 bytes = 0x10u;
        if (size != 0u) {
            const u32 doubled = size << 1;
            bytes = doubled < size ? 0xFFFFFFF0u : doubled << 4;
        }
        const Ptr<Object_08C15F9C> block = func_08A5BC20(game, bytes, 4u);
        const Ptr<Object_08C16984_e> e = func_08C16084(game, self->f0, position, block);
        if (e != 0u) copy16(game, e, value);
        const Ptr<Object_08C15F9C> last = func_08C16084(game, position, self->f4, address_of(e->f10));
        func_08C16074(game, self->f0, self->f4);
        const Ptr<Object_08C15F9C> old_begin = self->f0;
        if (old_begin != 0u) (void)func_08A5BC54(game, old_begin);
        self->f8 = block + bytes;
        self->f4 = last;
        self->f0 = block;
        return;
    }
    if (end != 0u) copy16(game, end, end - 0x10u);
    const Ptr<Object_08C15F9C> top = self->f4;
    self->f4 = top + 0x10u;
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

// func_08C4BB10(vector, position, count, value): the insertion of `count` copies of the 4-byte element *value (read with lwl / lwr) before `position`, for a vector {begin, end, capacity} of elements that the original moves halfword-wise. Nothing happens for count == 0 (v0 untouched). With room (capacity - end >= count elements) the value is copied to sp + 8 and, with
// tail = (end - position) >> 2: count < tail moves the last `count` elements up with func_08C4AD60(end - 4 * count, end, end, sp + 6), grows the end, copies the elements between `position` and the old end up by `count` places from the back (two halfwords each) and fills [position, position + 4 * count) with func_08C4B014; otherwise func_08C4ADF0(end, count - tail, &temp, sp + 5) fills past the end,
// the end grows by (count - tail) * 4, func_08C4B040(position, end, new end, sp + 4) copies the tail, the end grows by tail * 4 and func_08C4B014(position, end, &temp) fills. v0 = the last call's answer. Without room fill_insert_grow does it (plain allocator func_08B35DA0, limit 0x3FFFFFFF, message D_08CB4AFC).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count) {`; `const u32 temp = frame.at(8u);`; `if (count < tail) {`; `if (signed_of(moves) > 0) {`; `for (u32 i = 0u; i != moves; ++i) {`
GT_FUNCTION(0x08C4BB10u, func_08C4BB10, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08C4B014> position, u32 count, Ptr<Object_08C4BB10_3> value)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 room = static_cast<u32>(signed_of(vector->f8[0u] - end) >> 2);
    if (room < count) {
        const GrowRow grow{0x08C4B23Cu, 0x08C4B20Cu, 0x08C498D4u, text_08CB4AFC, 0x3FFFFFFFu, 2u, true};
        fill_insert_grow(game, frame, vector, position, count, value, grow);
        return;
    }
    const u32 temp = frame.at(8u);
    put(game, temp, (static_cast<u32>(value->f0) | static_cast<u32>(value->f1) << 8 |
           static_cast<u32>(value->f2) << 16 | static_cast<u32>(value->f3) << 24));  // the delay slot of the beqz
    const u32 tail = static_cast<u32>(signed_of(end - position) >> 2);
    if (count < tail) {
        const u32 step = count << 2;
        func_08C4AD60(game, end - step, end, pointer_cast<Object_08C4AD60_2>(end));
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
        func_08C4B014(game, position, position + step, temp);
    } else {
        func_08C4ADF0(game, pointer_cast<Object_08C4ADF0>(end), count - tail, temp);
        const Ptr<Object_08BF0C9C_1> grown = vector->f0[1u] + ((count - tail) << 2);
        vector->f0[1u] = grown;
        func_08C4B040(game, pointer_cast<Object_08C4B040>(position), end, pointer_cast<Object_08C4B040>(grown));
        vector->f0[1u] += (tail << 2);
          // the lw v1, 4(s1) the original makes last on this path
        func_08C4B014(game, position, end, temp);
    }
}

} // namespace gt::game
