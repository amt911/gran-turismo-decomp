// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_put_unaligned(Game &game, u32 address, u32 value) {
    for (unsigned i = 0u; i < 4u; ++i)
        put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

void copy_3c(Game &game, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x3Cu; offset += 4u) put(game, destination + offset, word(game, source + offset));
}

} // namespace

// 0x088941A0 (self = a holder of the source, a1 = the destination): 0x24 bytes copied (sixteen-byte turns and the last
// word; swl / swr when either side is misaligned, the same bytes either way), then v0 = destination + 0x08894020's
// answer with (self, a1) the last block's third and fourth words and (a2) the end of the destination.
GT_FUNCTION(0x088941A0u, write_block_to_buffer, Word, (Game &game, Ptr<Object_088941A0> self, u32 destination)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088941A0_from> source = self->source;
    const u32 end = source + 0x20u;
    u32 from = source;
    u32 to = destination;
    while (from != end) {
        const u32 part0 = word(game, from);
        const u32 part1 = word(game, from + 4u);
        const u32 part2 = word(game, from + 8u);
        const u32 part3 = word(game, from + 0xCu);
        own_put_unaligned(game, to, part0);
        own_put_unaligned(game, to + 4u, part1);
        own_put_unaligned(game, to + 8u, part2);
        own_put_unaligned(game, to + 0xCu, part3);
        from += 0x10u;
        to += 0x10u;
    }
    own_put_unaligned(game, to, word(game, from));
    return destination + func_08894020(game);
}

// 0x088FE08C (a0 = out, a1 = source, pair_member / wanted = a pair): 0x08B0CE58(sp+0x80) and 0x088FDF98(out); with pair_member the pair fills
// sp+0xC0 through 0x08B10170 and its 0x3C bytes reach sp+0x80 through sp+0x40, else 0x08B10204 fills sp+0x100 and its
// bytes reach sp+0x80 through sp plus out+4 = sp+0xA0. Out then takes sp+0xA0 (or 0 when sp+0x90 / +0x94 are both
// zero) and, when non-zero, goes to 0x088FDFE0; v0 = what out holds.
GT_FUNCTION(0x088FE08Cu, load_and_relocate_file, Void, (Game &game, Ptr<Object_088FE08C> out, u32 source, u32 pair_member, u32 wanted)) {
    GT_FRAME(0x160u);
    const u32 sp = frame.at(0u);
    reset_fields_and_records(game, sp + 0x80u);
    free_held_block(game, pointer_cast<Object_088FDF98>(out));
    if (pair_member != 0u) {
        build_file_record_with_empty_ranges(game, sp + 0xC0u, source, pair_member, wanted, 1u);
        copy_3c(game, sp + 0x40u, sp + 0xC0u);
        copy_3c(game, sp + 0x80u, sp + 0x40u);
    } else {
        request_file_with_zero_pair_2(game, sp + 0x100u, source, 1u);
        copy_3c(game, sp, sp + 0x100u);
        copy_3c(game, sp + 0x80u, sp);
        out->f4 = word(game, sp + 0xA0u);
    }
    if ((word(game, sp + 0x90u) | word(game, sp + 0x94u)) == 0u) out->f0 = 0u;
    else out->f0 = word(game, sp + 0xA0u);
    if (out->f0 != 0u) relocate_node_pointers(game, out->f0);
}

// 0x08AD5460 (a0 = the object, a1 = the source): 0x08AD5394(a0, a1), the temporary at sp+0x40 filled by 0x08B10204,
// its 0x3C bytes copied to sp; when the first word is zero the object takes +0xC = 1, +8 = sp+0x10 and +4 = sp+0x20
// and v0 = 1, else v0 = 0.
GT_FUNCTION(0x08AD5460u, load_from_file, Word, (Game &game, Ptr<Object_08AD5358> self, Ptr<u8> source)) {
    GT_FRAME(0x90u);
    const u32 temporary = frame.at(0x40u);
    release_record_and_free_buffer(game, self);
    request_file_with_zero_pair_2(game, temporary, source, 1u);
    copy_3c(game, frame.at(0u), temporary);
    if (word(game, frame.at(0u)) != 0u) {
        return 0u;
    }
    self->is_owned = 1u;
    self->length = word(game, frame.at(0x10u));
    self->buffer = word(game, frame.at(0x20u));
    return 1u;
}

// 0x08B0EC60 (a0 = the object to build, a1 = a target buffer): 0x08B0CE58 constructs in a0, the temporary is filled
// for a1 and 0x08B0EA48 takes the block; its 0x3C-byte payload (+0xA8) goes into a0 (the register the original copies
// into), then the block and the temporary are released; v0 = a0.
GT_FUNCTION(0x08B0EC60u, get_file_status, Void, (Game &game, u32 self, u32 target)) {
    GT_FRAME(0x110u);
    reset_fields_and_records(game, self);
    Class_08CD7C38_construct_2(game, frame.at(0u));
    const Ptr<Object_08AC0248_1> block = func_08B0EA48(game, frame.at(0u), target);
    if (block != 0u) {
        put(game, block + 0x7Cu, 4u);
        call_slots_8_and_10(game, block);
        copy_3c(game, self, block + 0xA8u);
        func_08B0EA58(game, block);
    }
    Class_08CD7C38_destroy(game, frame.at(0u));
}

} // namespace gt::game
