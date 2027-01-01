// Functions that share the helpers of this file.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool decrement_reaches_zero(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

// Copy-construct a vector of words (0x08B2A9D0 / 0x08B2AEC4, a0 = out, a1 = source {allocator, begin, end}):
// length check, 0x08B62344(bytes), 0x08C503D4(block, count, &0, &byte), then the words copied while dest <= end - 4.
// v0 = 1: the loop's final `sltu`, whose `beql` delay does not run once the branch is not taken.
u32 copy_vector(Game &game, u32 out, u32 source) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C503AC_2, local_4, 4u);
    put(game, out, word(game, source));
    const u32 begin = word(game, source + 4u);
    const u32 end = word(game, source + 8u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0xCu, 0u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (0x3FFFFFFFu < count) {
        throw_bad_alloc(game);
    }
    const u32 bytes = count << 2;
    const u32 block = static_cast<u32>(operator_new(game, bytes));
    put(game, out + 0xCu, block + bytes);
    put(game, out + 4u, block);
    put(game, out + 8u, block);
    local_4.f0 = 0u;
    func_08C503D4(game, block, count, &local_4);
    u32 dest = word(game, out + 4u);
    u32 src = word(game, source + 4u);
    put(game, out + 8u, dest + bytes);
    const u32 last = dest + bytes - 4u;
    for (;;) {
        if (last < dest) break;
        const u32 next = word(game, src);
        src += 4u;
        put(game, dest, next);
        dest += 4u;
    }
    return 1u;
}

} // namespace

// (the end of the copy comes from the begin that the vector holds after the fill, read before the end is stored; written without copy_vector)
GT_FUNCTION(0x08B2A9D0u, copy_bit_set, Word, (Game &game, Ptr<Object_08B2A9D0> out, Ptr<Object_08B2A9D0_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C503AC_2, local_4, 4u);
    out->f0 = source->f0;
    const Ptr<u32> begin = source->f4;
    const u32 end = source->end;
    out->f4 = 0u;
    out->f8 = 0u;
    out->fC = 0u;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (0x3FFFFFFFu < count) {
        throw_bad_alloc(game);
    }
    const u32 bytes = count << 2;
    const Ptr<u32> block = static_cast<u32>(operator_new(game, bytes));
    out->fC = block + bytes;
    out->f4 = block;
    out->f8 = block;
    local_4.f0 = 0u;
    func_08C503D4(game, block, count, &local_4);
    Ptr<u32> dest = out->f4;
    Ptr<u32> src = source->f4;
    out->f8 = dest + bytes;
    const u32 last = dest + bytes - 4u;
    for (;;) {
        if (last < dest) break;
        const u32 next = *src;
        ++src;
        *dest = next;
        ++dest;
    }
    return 1u;
}

GT_FUNCTION(0x08B2AEC4u, copy_vector_2, Word, (Game &game, Ptr<Object_08B2AEC4> out, Ptr<Object_08B2AEC4_1> source)) {
    return copy_vector(game, out, source);
}

// 0x08BE0DD8 (a0 = self): vtable 0x08CC6888; the holder at +0x2C released when its ll/sc counters at +4 / +8 hit 1
// (its slots 8 / 0xC), the other object at +0x24 likewise (slot 0xC); vtable 0x08CC3000 stored at +0 and returned.
GT_FUNCTION(0x08BE0DD8u, release_holder_and_other_members, Word, (Game &game, Ptr<Object_08BAEC24> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC6888;
    const Ptr<Object_08873ADC_node> holder = self->f2C;
    if (holder != 0u) {
        if (decrement_reaches_zero(game, holder + 4u)) {
            call_pointer(game, holder->record->f8, {holder});
            if (decrement_reaches_zero(game, holder + 8u)) {
                call_pointer(game, holder->record->fC, {holder});
            }
        }
    }
    const Ptr<Object_08BD7388_member> other = self->f24;
    if (other != 0u && decrement_reaches_zero(game, other + 8u)) {
        call_pointer(game, other->f0->fC, {other});
    }
    self->method_table = methods_08CC3000;
    return methods_08CC3000;
}

} // namespace gt::game
