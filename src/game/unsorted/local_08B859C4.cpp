// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// fill_handles(dest, n, handle *source): n 8-byte slots from dest get *source (a pointer and its counted block), each copy
// taking a reference (the block's +4 count, the asm's ll / sc); a null dest slot is skipped. v0, v1, a0 and a3 end as
// the original leaves them.
void fill_handles(Game &game, u32 dest, u32 n, u32 source) {
    u32 done = 0u;
    if (n != 0u) {
        do {
            if (dest != 0u) {
                put(game, dest, word(game, source));
                const u32 block = word(game, source + 4u);
                put(game, dest + 4u, block);
                if (block != 0u) {
                    put(game, block + 4u, word(game, block + 4u) + 1u);
                      // the sc's success
                }
            }
            ++done;
            dest += 8u;
        } while (n != done);
    }
}

// copy_range(first, last, dest) with the member's stride and constructor: construct(dest, p) for p from first to last
// (a null dest is skipped, as placement new is), dest advancing with p. Returns the dest after the last.
u32 copy_range_u32(Game &game, u32 at, u32 last, u32 dest, u32 stride, u32 construct) {
    if (at != last) {
        GT_FRAME(0x10u);
        do {
            const u32 source = at;
            at += stride;
            if (dest != 0u) call_address(game, construct, {dest, source});
            dest += stride;
        } while (last != at);
    }
    return dest;
}

} // namespace

GT_FUNCTION(0x08B859C4u, copy_construct_u32_holders, Word, (Game &game, u32 at, Ptr<Object_08B859C4_1> last, Ptr<u32> dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08A76ABCu);
}

GT_FUNCTION(0x08B96910u, copy_four_byte_string_range, Word, (Game &game, Ptr<Object_088B0AA0> at, Ptr<Object_088B0AA0> last, Ptr<Object_088B0AA0> dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08B9432Cu);
}

GT_FUNCTION(0x08BA7E94u, func_08BA7E94, Void, (Game &game, Ptr<Object_08BA76B8_1> dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA7F34u, func_08BA7F34, Void, (Game &game, Ptr<Object_08BA76B8> dest, u32 n, Ptr<Object_08BA7F34_2> source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA8024u, func_08BA8024, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA80C4u, func_08BA80C4, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA9068u, func_08BA9068, Void, (Game &game, Ptr<Object_08BA8D90_1> dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA9108u, func_08BA9108, Void, (Game &game, Ptr<Object_08BA8D90> dest, u32 n, Ptr<Object_08BA9108_2> source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA91F8u, func_08BA91F8, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BA9298u, func_08BA9298, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BDC030u, fill_handles_2, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08BDC188u, fill_handles_3, Void, (Game &game, u32 dest, u32 n, u32 source)) {
    fill_handles(game, dest, n, source);
}

GT_FUNCTION(0x08C06790u, copy_vector4_range, Word, (Game &game, u32 at, u32 last, u32 dest)) {
    return copy_range_u32(game, at, last, dest, 16u, 0x0896418Cu);
}

GT_FUNCTION(0x08C1238Cu, copy_16_byte_element_range, Word, (Game &game, u32 at, u32 last, u32 dest)) {
    return copy_range_u32(game, at, last, dest, 16u, 0x089FA280u);
}

GT_FUNCTION(0x08C1AB7Cu, copy_4_byte_holder_range, Word, (Game &game, u32 at, u32 last, Ptr<u32> dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08A40C24u);
}

GT_FUNCTION(0x08C2B234u, copy_element_range, Word, (Game &game, u32 at, u32 last, u32 dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08AAE3A8u);
}

GT_FUNCTION(0x08C35428u, copy_holder_range, Word, (Game &game, u32 at, u32 last, u32 dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08AAE214u);
}

GT_FUNCTION(0x08C3BB54u, copy_u32_range_for_holder_vector, Word, (Game &game, u32 at, Ptr<Object_08B859C4_1> last, Ptr<u32> dest)) {
    return copy_range_u32(game, at, last, dest, 4u, 0x08AB6F6Cu);
}

} // namespace gt::game
