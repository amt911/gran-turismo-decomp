// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/video_memory.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 ref_dec(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

void ref_release(Game &game, u32 block) {
    if (ref_dec(game, block + 4u) != 1u) return;
    {
        const u32 target = word(game, word(game, block) + 8u);
        call_pointer(game, target, {block});
    }
    if (ref_dec(game, block + 8u) != 1u) return;
    {
        const u32 target = word(game, word(game, block) + 0xCu);
        call_pointer(game, target, {block});
    }
}

u32 relocate_word(Runtime &rt, u32 address, u32 delta) {
    const u32 native = delta + __builtin_bswap32(word(rt, address));
    put(rt, address, __builtin_bswap32(native));
    return native;
}

} // namespace

// 0x08890068 (self = a pointer to a header): the header's word +4 is its own address as written by the converter (a big-endian
// word); delta = header - that. A zero delta (already relocated) answers 0. Otherwise every pointer of the file is relocated by
// delta: the words at +0xA0, 0xA4, 0xAC, 0xB4, 0xBC, 0xCC, 0xDC (the records), 0xEC (the words) and 0xF4 (the halfwords), the
// pointers inside each of the (+0xD8) records of 0x20 bytes (+4, +8, +0xC and +0x14, the table of (+0x10) entries of 0x10 bytes
// whose words +0 and +4 are relocated too), the word +8 of each of the (+0xE8) entries of 0x20 bytes at +0xEC and of each of the
// (+0xF0) entries of 0x10 bytes at +0xF4; +4 becomes the header's own address. The counts are compared as signed values. v0 = 1.
GT_FUNCTION(0x08890068u, func_08890068, Word, (Game &game, Ptr<Object_0888F53C> self)) {
    const Ptr<Object_0888F53C_1> header = self->f0;
    const u32 delta = header - __builtin_bswap32(header->f4);
    if (delta == 0u) {
        return 0u;
    }
    const Ptr<Object_08890068_record> records = relocate_word(game, header + 0xDCu, delta);
    relocate_word(game, header + 0xA0u, delta);
    relocate_word(game, header + 0xA4u, delta);
    relocate_word(game, header + 0xACu, delta);
    relocate_word(game, header + 0xB4u, delta);
    relocate_word(game, header + 0xBCu, delta);
    relocate_word(game, header + 0xCCu, delta);
    relocate_word(game, header + 0xECu, delta);
    relocate_word(game, header + 0xF4u, delta);
    header->f4 = __builtin_bswap32(header);
    const s32 record_count = static_cast<s32>(__builtin_bswap32(header->fD8));
    for (s32 index = 0; index < record_count; ++index) {
        const Ptr<Object_08890068_record> record = records + static_cast<u32>(index) * 0x20u;
        const u32 entries = relocate_word(game, record + 0x14u, delta);
        relocate_word(game, record + 4u, delta);
        relocate_word(game, record + 8u, delta);
        relocate_word(game, record + 0xCu, delta);
        for (s32 entry = 0; entry < static_cast<s32>(__builtin_bswap32(record->f10)); ++entry) {
            relocate_word(game, entries + static_cast<u32>(entry) * 0x10u, delta);
            relocate_word(game, entries + static_cast<u32>(entry) * 0x10u + 4u, delta);
        }
    }
    const u32 words = __builtin_bswap32(header->fE8.f4);
    for (s32 index = 0; index < static_cast<s32>(__builtin_bswap32(header->fE8.f0)); ++index) {
        relocate_word(game, words + static_cast<u32>(index) * 0x20u + 8u, delta);
    }
    const u32 halfwords = __builtin_bswap32(header->fF0.f4);
    for (s32 index = 0; index < static_cast<s32>(__builtin_bswap32(header->fF0.f0)); ++index) {
        relocate_word(game, halfwords + static_cast<u32>(index) * 0x10u + 8u, delta);
    }
    return 1u;
}

// 0x08963418 (a0 = out, a1 = source {id, id2}): zeroes the 4-word output, builds a reference-counted object from source[0] (a 0xA0-byte
// allocation and its 16-byte control block, kept in out[0] / out[1]) and, when source[1] is set, a second shared pair in out[2] / out[3].
GT_FUNCTION(0x08963418u, func_08963418, Void, (Game &game, Ptr<Object_08963418> self, Ptr<Object_08963418_1> source)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x40u);
    const u32 first_id = source->f0;
    const u32 second_id = source->f4;
    for (u32 i = 0; i < 4u; ++i) self->f0[i] = 0u;
    if (first_id != 0u) {
        const u32 text = func_08B2B4D8(game, 0x80u, first_id);
        func_08BE43E4(game, frame.at(0u), text, 0x08B35254u);
        const Ptr<Object_08BE45C4> object = static_cast<u32>(func_08B62344(game, 0xA0u));
        func_08BE45C4(game, object, frame.at(0u), first_id);
        put(game, frame.at(0x18u), object);
        const Ptr<Object_08BE41B0> block = static_cast<u32>(func_08B62344(game, 0x10u));
        block->f4 = 1u;
        block->fC = object;
        block->f0 = methods_08CC6928;
        block->f8 = 1u;
        put(game, frame.at(0x1Cu), block);
        func_08B8E380(game, frame.at(0x1Cu), object, object, 1u);
        const Ptr<Object_08963418_local_block> text_block = word(game, frame.at(4u));
        if (text_block != 0u) ref_release(game, text_block);
        answer = word(game, frame.at(0x18u));
        const Ptr<Object_08963418_local_block> new_block = word(game, frame.at(0x1Cu));
        const u32 old_block = self->f4.f0;
        self->f0[0u] = answer;
        if (new_block != old_block) {
                                        Ptr<Object_08963418_slot> slot = address_of(self->f4);
                                        if (new_block != 0u) {
                                                                 Ptr<Object_08963418_address> address = address_of(new_block->f4);
                                                                 address->f0 += 1u;
                                                             }
                                        const Ptr<Object_08963418_local_block> old = slot->f0;
                                        if (old != 0u) ref_release(game, old);
                                        else ;
                                        slot->f0 = new_block;
                                    }
        const Ptr<Object_08963418_local_block> local_block = word(game, frame.at(0x1Cu));
        if (local_block != 0u) ref_release(game, local_block);
    }
    if (second_id != 0u) {
        const u32 name = render::take_video_memory(game, second_id);
        func_08BE43E4(game, frame.at(8u), name, 0x08B59ADCu);
        func_08BE449C(game, frame.at(0x10u), frame.at(8u), second_id, 0u);
        answer_2 = word(game, frame.at(0x10u));
        const u32 old_block = self->fC.f0;
        const Ptr<Object_08963418_local_block> new_block = word(game, frame.at(0x14u));
        self->f8 = answer_2;
        if (new_block != old_block) {
                                        Ptr<Object_08963418_slot_v2> slot = address_of(self->fC);
                                        if (new_block != 0u) {
                                                                 Ptr<Object_08963418_address> address = address_of(new_block->f4);
                                                                 address->f0 += 1u;
                                                             }
                                        const Ptr<Object_08963418_local_block> old = slot->f0;
                                        if (old != 0u) ref_release(game, old);
                                        else ;
                                        slot->f0 = new_block;
                                    }
        const Ptr<Object_08963418_local_block> local_block = word(game, frame.at(0x14u));
        if (local_block != 0u) ref_release(game, local_block);
        const Ptr<Object_08963418_local_block> text_block = word(game, frame.at(0xCu));
        if (text_block != 0u) ref_release(game, text_block);
    }
}

} // namespace gt::game
