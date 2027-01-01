// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) from `source` to `destination` sixteen bytes at a time, reading the source
// and writing the destination with unaligned word accesses; for aligned source and destination a plain word loop.
static void copy_bytes_r276(Game &game, u32 destination, u32 source, u32 count) {
    const u32 end = source + count;
    if (((source | destination) & 3u) == 0u) {
        while (source != end) {
            const u32 w0 = word(game, source);
            const u32 w1 = word(game, source + 4u);
            const u32 w2 = word(game, source + 8u);
            const u32 w3 = word(game, source + 0xCu);
            put(game, destination, w0);
            put(game, destination + 4u, w1);
            put(game, destination + 8u, w2);
            put(game, destination + 0xCu, w3);
            source += 16u;
            destination += 16u;
        }
        return;
    }
    while (source != end) {
        const u32 w0 = unaligned_word(game, source);
        const u32 w1 = unaligned_word(game, source + 4u);
        const u32 w2 = unaligned_word(game, source + 8u);
        const u32 w3 = unaligned_word(game, source + 0xCu);
        put_unaligned(game, destination, w0);
        put_unaligned(game, destination + 4u, w1);
        put_unaligned(game, destination + 8u, w2);
        put_unaligned(game, destination + 0xCu, w3);
        source += 16u;
        destination += 16u;
    }
}

} // namespace

} // namespace st_088CA2BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CA2BC;

// (self, value): scales the float argument by 1/1000 then by 1/0.0167 and adds the increment at +0x154 into +0xCC
// and, multiplied by the scaled rate, into +0xD4.
GT_FUNCTION(0x088CF2E0u, accumulate_weighted_increment, Void, (Game &game, Ptr<Object_088CEA34> self, float scaled)) {
    scaled = scaled / float_of(0x447A0000u);
    const float increment = self->increment;
    const float first = self->weighted_total;
    const float second = self->increment_value;
    self->weighted_total = first + increment;
    scaled = scaled / float_of(0x3C88AB7Cu);
    self->increment_value = second + increment * scaled;
}

// (self, destination): size = 0x088D4800(self); when size > 0x82 memset(destination, 0, size); copies 0x60 bytes, then
// (after re-reading *(self)) 0x20 bytes and two bytes from *(self) to destination; v0 = destination + size.
GT_FUNCTION(0x088D53FCu, write_front_part_to_buffer, Word, (Game &game, Ptr<Object_088D53FC> self, Ptr<Object_088D53FC_1> destination)) {
    GT_FRAME(0x10u);
    const u32 size = func_088D4800(game);
    if (signed_of(size - 0x82u) > 0) gt_libc_memset(game, address_of(destination->buffer), 0u, size);
    Ptr<Object_088D53FC_source> source = self->source;
    copy_bytes_r276(game, destination, source, 0x60u);
    source = self->source;
    copy_bytes_r276(game, destination + 0x60u, source + 0x60u, 0x20u);
    destination->f80 = source->f80;
    destination->f81 = source->f81;
    return destination + size;
}

} // namespace gt::game
