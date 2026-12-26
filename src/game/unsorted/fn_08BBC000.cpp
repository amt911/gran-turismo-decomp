// Functions from 08BBC000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BBC004u, func_08BBC004, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC4358u);
    return 0x08CC4358u;
}

GT_FUNCTION(0x08BBC014u, func_08BBC014, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC4358u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BBC024u, func_08BBC024, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC4338u);
    return 0x08CC4338u;
}

GT_FUNCTION(0x08BBC034u, func_08BBC034, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC4338u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BBC05Cu, func_08BBC05C, Void, (Game &game, u32)) {
    func_088FBADC(game);
}

GT_FUNCTION(0x08BBC064u, func_08BBC064, Void, (Game &game, u32 a0, u32 a1)) {
    func_088FBBB0(game, a0 + 0xFFFFFFF4u, a1);
}

GT_FUNCTION(0x08BBC06Cu, func_08BBC06C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC4320u);
    return 0x08CC4320u;
}

GT_FUNCTION(0x08BBC07Cu, func_08BBC07C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC4320u);
    func_08B64654(game, self);
}

// func_08BBC08C(pair = a0): v0 = pair[0], v1 = pair[1].
GT_FUNCTION(0x08BBC08Cu, func_08BBC08C, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0), word(game, a0 + 4u));
}

// ---- 0x08BBC0A0: frees every node of the ring this->0 until it comes back to this (0x08B35254 each). ----
GT_FUNCTION(0x08BBC0A0u, func_08BBC0A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, self);
    while (node != self) {
        const u32 next = word(game, node);
        gt_libc_free(game, node);
        if (self == next) break;
        node = next;
    }
}

GT_FUNCTION(0x08BBC0E4u, func_08BBC0E4, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x8u) + 1u;
    put(game, object + 0x8u, count);
    return count;
}

// Copies the pair of words at a2 to a1.
GT_FUNCTION(0x08BBC11Cu, func_08BBC11C, DoubleWord, (Game &game, u32, u32 target, u32 source)) {
    const u32 low = word(game, source);
    const u32 high = word(game, source + 0x4u);
    put(game, target, low);
    put(game, target + 0x4u, high);
    return pair(low, high);
}

GT_FUNCTION(0x08BBC130u, func_08BBC130, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x8u) + 1u;
    put(game, object + 0x8u, count);
    return count;
}

// func_08BBC11C with other constants:
GT_FUNCTION(0x08BBC168u, func_08BBC168, DoubleWord, (Game &game, u32, u32 target, u32 source)) {
    const u32 low = word(game, source);
    const u32 high = word(game, source + 0x4u);
    put(game, target, low);
    put(game, target + 0x4u, high);
    return pair(low, high);
}

GT_FUNCTION(0x08BBC17Cu, func_08BBC17C, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC1B4u, func_08BBC1B4, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = word(game, a2);
    put(game, a1, value);
    return value;
}

GT_FUNCTION(0x08BBC1C0u, func_08BBC1C0, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

// Copies a halfword from the third argument to the second.
GT_FUNCTION(0x08BBC1F8u, func_08BBC1F8, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = u16_at(game, a2);
    put16(game, a1, static_cast<u16>(value));
    return value;
}

GT_FUNCTION(0x08BBC204u, func_08BBC204, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

// func_08BBC1F8 with other constants:
GT_FUNCTION(0x08BBC23Cu, func_08BBC23C, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = u16_at(game, a2);
    put16(game, a1, static_cast<u16>(value));
    return value;
}

GT_FUNCTION(0x08BBC248u, func_08BBC248, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

// func_08B9B64C with other constants:
GT_FUNCTION(0x08BBC280u, func_08BBC280, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = u8_at(game, a2);
    put8(game, a1, static_cast<u8>(value));
    return value;
}

GT_FUNCTION(0x08BBC28Cu, func_08BBC28C, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC2C4u, func_08BBC2C4, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = u8_at(game, a2);
    put8(game, a1, static_cast<u8>(value));
    return value;
}

GT_FUNCTION(0x08BBC2D0u, func_08BBC2D0, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC308u, func_08BBC308, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 value = u8_at(game, a2);
    put8(game, a1, static_cast<u8>(value));
    return value;
}

GT_FUNCTION(0x08BBC314u, func_08BBC314, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC324u, func_08BBC324, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC334u, func_08BBC334, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BBC354u, func_08BBC354, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BBC374u, func_08BBC374, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4ACu) + 1u;
    put(game, object + 0x4ACu, count);
    return count;
}

GT_FUNCTION(0x08BBC3ACu, func_08BBC3AC, Word, (Game &game, u32, u32 destination, u32 source)) {
    const u32 end = source + 0x4A0u;
    for (; source != end; source += 0x10u, destination += 0x10u) {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        put(game, destination, first);
        put(game, destination + 4u, second);
        put(game, destination + 8u, third);
        put(game, destination + 0xCu, fourth);
    }
    const u32 last = word(game, source + 8u);
    const u32 head = word(game, source);
    const u32 next = word(game, source + 4u);
    put(game, destination + 8u, last);
    put(game, destination, head);
    put(game, destination + 4u, next);
    return last;
}

GT_FUNCTION(0x08BBC3FCu, func_08BBC3FC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC404u, func_08BBC404, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC40Cu, func_08BBC40C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC414u, func_08BBC414, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC41Cu, func_08BBC41C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC424u, func_08BBC424, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC42Cu, func_08BBC42C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC434u, func_08BBC434, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC43Cu, func_08BBC43C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC444u, func_08BBC444, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC44Cu, func_08BBC44C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC454u, func_08BBC454, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC45Cu, func_08BBC45C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC464u, func_08BBC464, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC46Cu, func_08BBC46C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC474u, func_08BBC474, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC47Cu, func_08BBC47C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC484u, func_08BBC484, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC48Cu, func_08BBC48C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC494u, func_08BBC494, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC49Cu, func_08BBC49C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4A4u, func_08BBC4A4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4ACu, func_08BBC4AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4B4u, func_08BBC4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4BCu, func_08BBC4BC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4C4u, func_08BBC4C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4CCu, func_08BBC4CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4D4u, func_08BBC4D4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4DCu, func_08BBC4DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4E4u, func_08BBC4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4ECu, func_08BBC4EC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4F4u, func_08BBC4F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4FCu, func_08BBC4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC504u, func_08BBC504, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC50Cu, func_08BBC50C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC514u, func_08BBC514, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC51Cu, func_08BBC51C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC524u, func_08BBC524, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC52Cu, func_08BBC52C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC534u, func_08BBC534, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC53Cu, func_08BBC53C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC544u, func_08BBC544, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC54Cu, func_08BBC54C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC554u, func_08BBC554, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC55Cu, func_08BBC55C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC564u, func_08BBC564, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) + 1u;
    put(game, object + 0x4u, count);
    return count;
}

GT_FUNCTION(0x08BBC574u, func_08BBC574, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x10u) + 1u;
    put(game, object + 0x10u, count);
    return count;
}

GT_FUNCTION(0x08BBC5E8u, func_08BBC5E8, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08BBC5F0u, func_08BBC5F0, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08BBC5F8u, func_08BBC5F8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC600u, func_08BBC600, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x10u) + 1u;
    put(game, object + 0x10u, count);
    return count;
}

GT_FUNCTION(0x08BBC638u, func_08BBC638, Word, (Game &game, u32, u32 destination, u32 source)) {
    const u32 fourth = word(game, source + 0xCu);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 0x4u);
    const u32 third = word(game, source + 0x8u);
    put(game, destination + 0xCu, fourth);
    put(game, destination, first);
    put(game, destination + 0x4u, second);
    put(game, destination + 0x8u, third);
    return fourth;
}

GT_FUNCTION(0x08BBC65Cu, func_08BBC65C, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08BBC664u, func_08BBC664, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08BBC66Cu, func_08BBC66C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC674u, func_08BBC674, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x14u) + 1u;
    put(game, object + 0x14u, count);
    return count;
}

// Copies the five words at a2 to a1.
GT_FUNCTION(0x08BBC6ACu, func_08BBC6AC, Word, (Game &game, u32, u32 to, u32 from)) {
    const u32 last = word(game, from + 0x10u);
    const u32 first = word(game, from);
    const u32 second = word(game, from + 0x4u);
    const u32 third = word(game, from + 0x8u);
    const u32 fourth = word(game, from + 0xCu);
    put(game, to + 0x10u, last);
    put(game, to, first);
    put(game, to + 0x4u, second);
    put(game, to + 0x8u, third);
    put(game, to + 0xCu, fourth);
    return last;
}

GT_FUNCTION(0x08BBC6D8u, func_08BBC6D8, Word, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x28u) + 1u;
    put(game, object + 0x28u, count);
    return count;
}

// Copies a 0x28-byte structure from a2 to a1.
GT_FUNCTION(0x08BBC710u, func_08BBC710, Void, (Game &game, u32, u32 to, u32 from)) {
    const u32 end = from + 0x20u;
    do {
        const u32 a = word(game, from + 0x0u);
        const u32 b = word(game, from + 0x4u);
        const u32 c = word(game, from + 0x8u);
        const u32 d = word(game, from + 0xCu);
        put(game, to + 0x0u, a);
        put(game, to + 0x4u, b);
        put(game, to + 0x8u, c);
        put(game, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 high = word(game, from + 0x4u);
    const u32 low = word(game, from + 0x0u);
    put(game, to + 0x4u, high);
    put(game, to + 0x0u, low);
}

// func_08BAEC44 with other constants:
GT_FUNCTION(0x08BBC758u, func_08BBC758, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BC0090u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BBFF84u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BBFF84u;
}

GT_FUNCTION(0x08BBC788u, func_08BBC788, Word, (Game &)) {
    return 0x08BC0F50u;
}

// Function-local static: cleared on first use.
GT_FUNCTION(0x08BBC7A0u, func_08BBC7A0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, 0x08D762D8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D762D8u)) != 0u) {
        put(game, 0x08D76388u + 0x8u, 0u);
        put(game, 0x08D76388u + 0x4u, 0u);
        put(game, 0x08D76388u, 0u);
        func_08B64494(game, 0x08D762D8u);
    }
    return 0x08D76388u;
}

// 0x08BBC804 (a0 unused, a1 = a pointer to the holder pointer, a2 = the source): func_08B62344(0x4B0) allocates
// the object, its vtable 0x08CC43E8 is stored and 0x4AC bytes (0x4A0 in 0x10-byte steps, then three words) are
// copied from the source; the holder takes the new object and a previous one, when non-null, is released through
// its virtual +4 as the tail call. With no previous object v0 = the last word copied (the original loads it and
// never overwrites it).
GT_FUNCTION(0x08BBC804u, func_08BBC804, Word, (Game &game, u32, u32 holder_address, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x4B0u));
    put(game, object, 0x08CC43E8u);
    u32 at = object + 4u;
    const u32 end = source + 0x4A0u;
    for (u32 from = source; from != end; from += 0x10u, at += 0x10u) {
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, at + offset, word(game, from + offset));
    }
    put(game, at, word(game, end));
    put(game, at + 4u, word(game, end + 4u));
    put(game, at + 8u, word(game, end + 8u));
    const u32 previous = word(game, holder_address);
    put(game, holder_address, object);
    if (previous == 0u) {
        low_word_before(game, word(game, end + 8u)); return word(game, end + 8u);
    }
    frame.close();
    return call_address(game, word(game, word(game, previous) + 4u), {previous}).v0;
}

GT_FUNCTION(0x08BBC8BCu, func_08BBC8BC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8C4u, func_08BBC8C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8CCu, func_08BBC8CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC8D4u, func_08BBC8D4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8DCu, func_08BBC8DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8E4u, func_08BBC8E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC8ECu, func_08BBC8EC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8F4u, func_08BBC8F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8FCu, func_08BBC8FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC904u, func_08BBC904, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC90Cu, func_08BBC90C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC914u, func_08BBC914, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC91Cu, func_08BBC91C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC924u, func_08BBC924, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC92Cu, func_08BBC92C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC934u, func_08BBC934, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC93Cu, func_08BBC93C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC944u, func_08BBC944, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC94Cu, func_08BBC94C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC954u, func_08BBC954, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC95Cu, func_08BBC95C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC964u, func_08BBC964, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC96Cu, func_08BBC96C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC974u, func_08BBC974, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC97Cu, func_08BBC97C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC984u, func_08BBC984, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC98Cu, func_08BBC98C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC994u, func_08BBC994, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC99Cu, func_08BBC99C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC9A4u, func_08BBC9A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC9ACu, func_08BBC9AC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC9B4u, func_08BBC9B4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC9BCu, func_08BBC9BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC9C4u, func_08BBC9C4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76380u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76380u)) != 0u) {
            put(game, 0x08D76394u + 8u, 0u);
            put(game, 0x08D76394u + 4u, 0u);
            put(game, 0x08D76394u, 0u);
            func_08B64494(game, 0x08D76380u);
        }
    }
    return 0x08D76394u;
}

GT_FUNCTION(0x08BBCA28u, func_08BBCA28, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76378u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76378u)) != 0u) {
            put(game, 0x08D763A0u + 8u, 0u);
            put(game, 0x08D763A0u + 4u, 0u);
            put(game, 0x08D763A0u, 0u);
            func_08B64494(game, 0x08D76378u);
        }
    }
    return 0x08D763A0u;
}

GT_FUNCTION(0x08BBCA8Cu, func_08BBCA8C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76370u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76370u)) != 0u) {
            put(game, 0x08D763ACu + 8u, 0u);
            put(game, 0x08D763ACu + 4u, 0u);
            put(game, 0x08D763ACu, 0u);
            func_08B64494(game, 0x08D76370u);
        }
    }
    return 0x08D763ACu;
}

GT_FUNCTION(0x08BBCAF0u, func_08BBCAF0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76368u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76368u)) != 0u) {
            put(game, 0x08D763B8u + 8u, 0u);
            put(game, 0x08D763B8u + 4u, 0u);
            put(game, 0x08D763B8u, 0u);
            func_08B64494(game, 0x08D76368u);
        }
    }
    return 0x08D763B8u;
}

GT_FUNCTION(0x08BBCB54u, func_08BBCB54, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76360u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76360u)) != 0u) {
            put(game, 0x08D763C4u + 8u, 0u);
            put(game, 0x08D763C4u + 4u, 0u);
            put(game, 0x08D763C4u, 0u);
            func_08B64494(game, 0x08D76360u);
        }
    }
    return 0x08D763C4u;
}

GT_FUNCTION(0x08BBCBB8u, func_08BBCBB8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76358u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76358u)) != 0u) {
            put(game, 0x08D763D0u + 8u, 0u);
            put(game, 0x08D763D0u + 4u, 0u);
            put(game, 0x08D763D0u, 0u);
            func_08B64494(game, 0x08D76358u);
        }
    }
    return 0x08D763D0u;
}

GT_FUNCTION(0x08BBCC1Cu, func_08BBCC1C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76350u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76350u)) != 0u) {
            put(game, 0x08D763DCu + 8u, 0u);
            put(game, 0x08D763DCu + 4u, 0u);
            put(game, 0x08D763DCu, 0u);
            func_08B64494(game, 0x08D76350u);
        }
    }
    return 0x08D763DCu;
}

GT_FUNCTION(0x08BBCC80u, func_08BBCC80, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76348u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76348u)) != 0u) {
            put(game, 0x08D763E8u + 8u, 0u);
            put(game, 0x08D763E8u + 4u, 0u);
            put(game, 0x08D763E8u, 0u);
            func_08B64494(game, 0x08D76348u);
        }
    }
    return 0x08D763E8u;
}

GT_FUNCTION(0x08BBCCE4u, func_08BBCCE4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76340u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76340u)) != 0u) {
            put(game, 0x08D763F4u + 8u, 0u);
            put(game, 0x08D763F4u + 4u, 0u);
            put(game, 0x08D763F4u, 0u);
            func_08B64494(game, 0x08D76340u);
        }
    }
    return 0x08D763F4u;
}

GT_FUNCTION(0x08BBCD48u, func_08BBCD48, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76338u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76338u)) != 0u) {
            put(game, 0x08D76400u + 8u, 0u);
            put(game, 0x08D76400u + 4u, 0u);
            put(game, 0x08D76400u, 0u);
            func_08B64494(game, 0x08D76338u);
        }
    }
    return 0x08D76400u;
}

GT_FUNCTION(0x08BBCDACu, func_08BBCDAC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762D0u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D762D0u)) != 0u) {
            put(game, 0x08D7640Cu + 8u, 0u);
            put(game, 0x08D7640Cu + 4u, 0u);
            put(game, 0x08D7640Cu, 0u);
            func_08B64494(game, 0x08D762D0u);
        }
    }
    return 0x08D7640Cu;
}

GT_FUNCTION(0x08BBCE10u, func_08BBCE10, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C8u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D762C8u)) != 0u) {
            put(game, 0x08D76418u + 8u, 0u);
            put(game, 0x08D76418u + 4u, 0u);
            put(game, 0x08D76418u, 0u);
            func_08B64494(game, 0x08D762C8u);
        }
    }
    return 0x08D76418u;
}

GT_FUNCTION(0x08BBCE74u, func_08BBCE74, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B8u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D762B8u)) != 0u) {
            put(game, 0x08D76424u + 8u, 0u);
            put(game, 0x08D76424u + 4u, 0u);
            put(game, 0x08D76424u, 0u);
            func_08B64494(game, 0x08D762B8u);
        }
    }
    return 0x08D76424u;
}

GT_FUNCTION(0x08BBCED8u, func_08BBCED8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B0u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D762B0u)) != 0u) {
            put(game, 0x08D76430u + 8u, 0u);
            put(game, 0x08D76430u + 4u, 0u);
            put(game, 0x08D76430u, 0u);
            func_08B64494(game, 0x08D762B0u);
        }
    }
    return 0x08D76430u;
}

GT_FUNCTION(0x08BBCF3Cu, func_08BBCF3C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C0u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D762C0u)) != 0u) {
            put(game, 0x08D7643Cu + 8u, 0u);
            put(game, 0x08D7643Cu + 4u, 0u);
            put(game, 0x08D7643Cu, 0u);
            func_08B64494(game, 0x08D762C0u);
        }
    }
    return 0x08D7643Cu;
}

// func_08BBCFA0(this): func_08B34B24(this[0] + 108) (tail call) when this[0] is set; v0 = this[0] meanwhile.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[0] == 0 (returns 0).
GT_FUNCTION(0x08BBCFA0u, func_08BBCFA0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    if (object == 0u) return object;
    return static_cast<u32>(func_08B34B24(game, object + 108u));
}

GT_FUNCTION(0x08BBD138u, func_08BBD138, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BBD034(game);
}

// Calls through a pointer to member function: this-adjustment in +0x10 (bit 0 = virtual), target or vtable offset in +0xC.
GT_FUNCTION(0x08BBD154u, func_08BBD154, Word, (Game &game, u32 self)) {
    const u32 packed = word(game, self + 0x10u);
    const u32 base = word(game, self + 0x4u);
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = word(game, self + 0xCu);
        const u32 entry = word(game, object) + offset;
        low_word_before(game, entry); low_word_before(game, entry);
        target = word(game, entry);
    } else {
        target = word(game, self + 0xCu);
        low_word_before(game, half); low_word_before(game, half);
    }
    return call_address(game, target, {object, object}).v0;
}

GT_FUNCTION(0x08BBD194u, func_08BBD194, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// func_08BBD154 with other constants:
GT_FUNCTION(0x08BBD210u, func_08BBD210, Word, (Game &game, u32 self)) {
    const u32 packed = word(game, self + 0x10u);
    const u32 base = word(game, self + 0x4u);
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = word(game, self + 0xCu);
        const u32 entry = word(game, object) + offset;
        low_word_before(game, entry); low_word_before(game, entry);
        target = word(game, entry);
    } else {
        target = word(game, self + 0xCu);
        low_word_before(game, half); low_word_before(game, half);
    }
    return call_address(game, target, {object, object}).v0;
}

GT_FUNCTION(0x08BBD250u, func_08BBD250, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BBD0E4(game, self, a1, 0u);
}

// func_08BAEF34 with other constants:
GT_FUNCTION(0x08BBD288u, func_08BBD288, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BC0190u);
        put(game, target + 0x74u, 0x08BBFF84u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BBFF84u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BBFF84u;
}

GT_FUNCTION(0x08BBD42Cu, func_08BBD42C, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76268u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76268u)) != 0u) {
            put(game, 0x08D76480u + 4u, 0x08C8A47Cu);
            put(game, 0x08D76480u + 8u, 0u);
            put(game, 0x08D76480u, 0u);
            (void)func_08B18E40(game, 0x08D76480u);
            (void)func_08B64494(game, 0x08D76268u);
        }
    }
    return 0x08D76480u;
}

GT_FUNCTION(0x08BBD4A4u, func_08BBD4A4, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76270u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76270u)) != 0u) {
            put(game, 0x08D7648Cu + 4u, 0x08C8A47Cu);
            put(game, 0x08D7648Cu + 8u, 0u);
            put(game, 0x08D7648Cu, 0u);
            (void)func_08B18E40(game, 0x08D7648Cu);
            (void)func_08B64494(game, 0x08D76270u);
        }
    }
    return 0x08D7648Cu;
}

GT_FUNCTION(0x08BBD51Cu, func_08BBD51C, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BBD540u, func_08BBD540, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BBD564u, func_08BBD564, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) return object;
    low_word_before(game, word(game, object)); answer = word(game, object);
    kept_r25 = word(game, answer + 0x4u);
    return call_address(game, kept_r25, {object}).v0;
}

// Thunk (this - 0xC): sets the three vtable pointers.
GT_FUNCTION(0x08BBD588u, func_08BBD588, Word, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    put(game, self, 0x08CBF518u);
    put(game, self + 0xCu, 0x08CBF560u);
    put(game, self + 0x8u, 0x08CBF548u);
    return 0x08CBF548u;
}

// Thunk (this - 0xC): sets the three vtable pointers, then the base destructor.
GT_FUNCTION(0x08BBD5C0u, func_08BBD5C0, Void, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    put(game, self, 0x08CBF518u);
    put(game, self + 0xCu, 0x08CBF560u);
    put(game, self + 0x8u, 0x08CBF548u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BBD6E4u, func_08BBD6E4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2578u);
    return 0x08CC2578u;
}

GT_FUNCTION(0x08BBD6F4u, func_08BBD6F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2578u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BBD77Cu, func_08BBD77C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2578u);
    return 0x08CC2578u;
}

GT_FUNCTION(0x08BBD78Cu, func_08BBD78C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2578u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BBD9CCu, func_08BBD9CC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088FC214(game, a0 + 0xFFFFFFF4u, a1);
}

// Function-local static: cleared on first use.
GT_FUNCTION(0x08BBD9D4u, func_08BBD9D4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, 0x08D76380u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D76380u)) != 0u) {
        put(game, 0x08D76394u + 0x8u, 0u);
        put(game, 0x08D76394u + 0x4u, 0u);
        put(game, 0x08D76394u, 0u);
        func_08B64494(game, 0x08D76380u);
    }
    return 0x08D76394u;
}

GT_FUNCTION(0x08BBDA38u, func_08BBDA38, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76380u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76380u)) != 0u) {
        put(game, 0x08D76394u + 8u, 0u);
        put(game, 0x08D76394u + 4u, 0u);
        put(game, 0x08D76394u, 0u);
        (void)func_08B64494(game, 0x08D76380u);
    }
    return 0x08D76394u;
}

GT_FUNCTION(0x08BBDA9Cu, func_08BBDA9C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76358u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76358u)) != 0u) {
        put(game, 0x08D763D0u + 8u, 0u);
        put(game, 0x08D763D0u + 4u, 0u);
        put(game, 0x08D763D0u, 0u);
        (void)func_08B64494(game, 0x08D76358u);
    }
    return 0x08D763D0u;
}

GT_FUNCTION(0x08BBDB00u, func_08BBDB00, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76358u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76358u)) != 0u) {
        put(game, 0x08D763D0u + 8u, 0u);
        put(game, 0x08D763D0u + 4u, 0u);
        put(game, 0x08D763D0u, 0u);
        (void)func_08B64494(game, 0x08D76358u);
    }
    return 0x08D763D0u;
}

GT_FUNCTION(0x08BBDB64u, func_08BBDB64, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76348u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76348u)) != 0u) {
        put(game, 0x08D763E8u + 8u, 0u);
        put(game, 0x08D763E8u + 4u, 0u);
        put(game, 0x08D763E8u, 0u);
        (void)func_08B64494(game, 0x08D76348u);
    }
    return 0x08D763E8u;
}

GT_FUNCTION(0x08BBDBC8u, func_08BBDBC8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76348u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76348u)) != 0u) {
        put(game, 0x08D763E8u + 8u, 0u);
        put(game, 0x08D763E8u + 4u, 0u);
        put(game, 0x08D763E8u, 0u);
        (void)func_08B64494(game, 0x08D76348u);
    }
    return 0x08D763E8u;
}

GT_FUNCTION(0x08BBDC2Cu, func_08BBDC2C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76338u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76338u)) != 0u) {
        put(game, 0x08D76400u + 8u, 0u);
        put(game, 0x08D76400u + 4u, 0u);
        put(game, 0x08D76400u, 0u);
        (void)func_08B64494(game, 0x08D76338u);
    }
    return 0x08D76400u;
}

GT_FUNCTION(0x08BBDC90u, func_08BBDC90, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76338u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76338u)) != 0u) {
        put(game, 0x08D76400u + 8u, 0u);
        put(game, 0x08D76400u + 4u, 0u);
        put(game, 0x08D76400u, 0u);
        (void)func_08B64494(game, 0x08D76338u);
    }
    return 0x08D76400u;
}

GT_FUNCTION(0x08BBDCF4u, func_08BBDCF4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76350u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76350u)) != 0u) {
        put(game, 0x08D763DCu + 8u, 0u);
        put(game, 0x08D763DCu + 4u, 0u);
        put(game, 0x08D763DCu, 0u);
        (void)func_08B64494(game, 0x08D76350u);
    }
    return 0x08D763DCu;
}

GT_FUNCTION(0x08BBDD58u, func_08BBDD58, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76350u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76350u)) != 0u) {
        put(game, 0x08D763DCu + 8u, 0u);
        put(game, 0x08D763DCu + 4u, 0u);
        put(game, 0x08D763DCu, 0u);
        (void)func_08B64494(game, 0x08D76350u);
    }
    return 0x08D763DCu;
}

GT_FUNCTION(0x08BBDDBCu, func_08BBDDBC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762B8u)) != 0u) {
        put(game, 0x08D76424u + 8u, 0u);
        put(game, 0x08D76424u + 4u, 0u);
        put(game, 0x08D76424u, 0u);
        (void)func_08B64494(game, 0x08D762B8u);
    }
    return 0x08D76424u;
}

GT_FUNCTION(0x08BBDE20u, func_08BBDE20, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762B8u)) != 0u) {
        put(game, 0x08D76424u + 8u, 0u);
        put(game, 0x08D76424u + 4u, 0u);
        put(game, 0x08D76424u, 0u);
        (void)func_08B64494(game, 0x08D762B8u);
    }
    return 0x08D76424u;
}

GT_FUNCTION(0x08BBDE84u, func_08BBDE84, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76370u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76370u)) != 0u) {
        put(game, 0x08D763ACu + 8u, 0u);
        put(game, 0x08D763ACu + 4u, 0u);
        put(game, 0x08D763ACu, 0u);
        (void)func_08B64494(game, 0x08D76370u);
    }
    return 0x08D763ACu;
}

GT_FUNCTION(0x08BBDEE8u, func_08BBDEE8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76370u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76370u)) != 0u) {
        put(game, 0x08D763ACu + 8u, 0u);
        put(game, 0x08D763ACu + 4u, 0u);
        put(game, 0x08D763ACu, 0u);
        (void)func_08B64494(game, 0x08D76370u);
    }
    return 0x08D763ACu;
}

GT_FUNCTION(0x08BBDF4Cu, func_08BBDF4C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76360u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76360u)) != 0u) {
        put(game, 0x08D763C4u + 8u, 0u);
        put(game, 0x08D763C4u + 4u, 0u);
        put(game, 0x08D763C4u, 0u);
        (void)func_08B64494(game, 0x08D76360u);
    }
    return 0x08D763C4u;
}

GT_FUNCTION(0x08BBDFB0u, func_08BBDFB0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76360u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76360u)) != 0u) {
        put(game, 0x08D763C4u + 8u, 0u);
        put(game, 0x08D763C4u + 4u, 0u);
        put(game, 0x08D763C4u, 0u);
        (void)func_08B64494(game, 0x08D76360u);
    }
    return 0x08D763C4u;
}

GT_FUNCTION(0x08BBE014u, func_08BBE014, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76368u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76368u)) != 0u) {
        put(game, 0x08D763B8u + 8u, 0u);
        put(game, 0x08D763B8u + 4u, 0u);
        put(game, 0x08D763B8u, 0u);
        (void)func_08B64494(game, 0x08D76368u);
    }
    return 0x08D763B8u;
}

GT_FUNCTION(0x08BBE078u, func_08BBE078, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76368u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76368u)) != 0u) {
        put(game, 0x08D763B8u + 8u, 0u);
        put(game, 0x08D763B8u + 4u, 0u);
        put(game, 0x08D763B8u, 0u);
        (void)func_08B64494(game, 0x08D76368u);
    }
    return 0x08D763B8u;
}

GT_FUNCTION(0x08BBE0DCu, func_08BBE0DC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76378u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76378u)) != 0u) {
        put(game, 0x08D763A0u + 8u, 0u);
        put(game, 0x08D763A0u + 4u, 0u);
        put(game, 0x08D763A0u, 0u);
        (void)func_08B64494(game, 0x08D76378u);
    }
    return 0x08D763A0u;
}

GT_FUNCTION(0x08BBE140u, func_08BBE140, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76378u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76378u)) != 0u) {
        put(game, 0x08D763A0u + 8u, 0u);
        put(game, 0x08D763A0u + 4u, 0u);
        put(game, 0x08D763A0u, 0u);
        (void)func_08B64494(game, 0x08D76378u);
    }
    return 0x08D763A0u;
}

GT_FUNCTION(0x08BBE1A4u, func_08BBE1A4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762D8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762D8u)) != 0u) {
        put(game, 0x08D76388u + 8u, 0u);
        put(game, 0x08D76388u + 4u, 0u);
        put(game, 0x08D76388u, 0u);
        (void)func_08B64494(game, 0x08D762D8u);
    }
    return 0x08D76388u;
}

GT_FUNCTION(0x08BBE208u, func_08BBE208, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762D8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762D8u)) != 0u) {
        put(game, 0x08D76388u + 8u, 0u);
        put(game, 0x08D76388u + 4u, 0u);
        put(game, 0x08D76388u, 0u);
        (void)func_08B64494(game, 0x08D762D8u);
    }
    return 0x08D76388u;
}

GT_FUNCTION(0x08BBE26Cu, func_08BBE26C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762D0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762D0u)) != 0u) {
        put(game, 0x08D7640Cu + 8u, 0u);
        put(game, 0x08D7640Cu + 4u, 0u);
        put(game, 0x08D7640Cu, 0u);
        (void)func_08B64494(game, 0x08D762D0u);
    }
    return 0x08D7640Cu;
}

GT_FUNCTION(0x08BBE3D0u, func_08BBE3D0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76340u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76340u)) != 0u) {
        put(game, 0x08D763F4u + 8u, 0u);
        put(game, 0x08D763F4u + 4u, 0u);
        put(game, 0x08D763F4u, 0u);
        (void)func_08B64494(game, 0x08D76340u);
    }
    return 0x08D763F4u;
}

GT_FUNCTION(0x08BBE434u, func_08BBE434, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76340u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76340u)) != 0u) {
        put(game, 0x08D763F4u + 8u, 0u);
        put(game, 0x08D763F4u + 4u, 0u);
        put(game, 0x08D763F4u, 0u);
        (void)func_08B64494(game, 0x08D76340u);
    }
    return 0x08D763F4u;
}

GT_FUNCTION(0x08BBE498u, func_08BBE498, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762B0u)) != 0u) {
        put(game, 0x08D76430u + 8u, 0u);
        put(game, 0x08D76430u + 4u, 0u);
        put(game, 0x08D76430u, 0u);
        (void)func_08B64494(game, 0x08D762B0u);
    }
    return 0x08D76430u;
}

GT_FUNCTION(0x08BBE4FCu, func_08BBE4FC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762B0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762B0u)) != 0u) {
        put(game, 0x08D76430u + 8u, 0u);
        put(game, 0x08D76430u + 4u, 0u);
        put(game, 0x08D76430u, 0u);
        (void)func_08B64494(game, 0x08D762B0u);
    }
    return 0x08D76430u;
}

GT_FUNCTION(0x08BBE560u, func_08BBE560, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762C8u)) != 0u) {
        put(game, 0x08D76418u + 8u, 0u);
        put(game, 0x08D76418u + 4u, 0u);
        put(game, 0x08D76418u, 0u);
        (void)func_08B64494(game, 0x08D762C8u);
    }
    return 0x08D76418u;
}

GT_FUNCTION(0x08BBE5C4u, func_08BBE5C4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762C8u)) != 0u) {
        put(game, 0x08D76418u + 8u, 0u);
        put(game, 0x08D76418u + 4u, 0u);
        put(game, 0x08D76418u, 0u);
        (void)func_08B64494(game, 0x08D762C8u);
    }
    return 0x08D76418u;
}

GT_FUNCTION(0x08BBE628u, func_08BBE628, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762C0u)) != 0u) {
        put(game, 0x08D7643Cu + 8u, 0u);
        put(game, 0x08D7643Cu + 4u, 0u);
        put(game, 0x08D7643Cu, 0u);
        (void)func_08B64494(game, 0x08D762C0u);
    }
    return 0x08D7643Cu;
}

GT_FUNCTION(0x08BBE68Cu, func_08BBE68C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D762C0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D762C0u)) != 0u) {
        put(game, 0x08D7643Cu + 8u, 0u);
        put(game, 0x08D7643Cu + 4u, 0u);
        put(game, 0x08D7643Cu, 0u);
        (void)func_08B64494(game, 0x08D762C0u);
    }
    return 0x08D7643Cu;
}

// 0x08BBE774 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 16-byte elements through 0x08B957D8 (which takes the first word) plus the three words after it,
// appends through 0x08BBE6F0 and shrinks the container's size by the copied byte count with the low four bits cleared.
// v0 = a1, v1 = the new size.
GT_FUNCTION(0x08BBE774u, func_08BBE774, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((word(game, self + 4u) - source)) >> 4));
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            func_08B957D8(game, out, from);
            const u32 first = word(game, from + 4u);
            const u32 second = word(game, from + 8u);
            const u32 third = word(game, from + 0xCu);
            put(game, out + 4u, first);
            put(game, out + 8u, second);
            put(game, out + 0xCu, third);
            from += 0x10u;
            out += 0x10u;
        }
    }
    func_08BBE6F0(game, out, word(game, self + 4u));
    const u32 size = word(game, self + 4u);
    const u32 new_size = size - ((source - destination) & ~15u);
    put(game, self + 4u, new_size);
}

// Allocates a 0x28-byte object through func_08B35DA0 and copies the 0x20-byte record at a2 into it (the shared handle at
// record+8 gets one more reference, word-by-word and the flags at +0x1C / +0xC), then func_08B5C078(object, a1) and returns the object.
GT_FUNCTION(0x08BBE958u, func_08BBE958, Word, (Game &game, u32, u32 out_arg, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 object = static_cast<u32>(gt_libc_malloc(game, 0x28u));
    const u32 slot = object + 8u;
    if (slot != 0u) {
        func_08B9432C(game, slot, source);
        put(game, object + 0xCu, word(game, source + 4u));
        const u32 shared = word(game, source + 8u);
        put(game, object + 0x10u, shared);
        if (shared != 0u) put(game, shared + 8u, word(game, shared + 8u) + 1u);
        put16(game, slot + 0x1Cu, u16_at(game, source + 0x1Cu));
        put8(game, slot + 0xCu, u8_at(game, source + 0xCu));
        put(game, slot + 0x10u, word(game, source + 0x10u));
        put(game, slot + 0x14u, word(game, source + 0x14u));
        put(game, slot + 0x18u, word(game, source + 0x18u));
    }
    func_08B5C078(game, object, out_arg);
    return object;
}

GT_FUNCTION(0x08BBEA18u, func_08BBEA18, Void, (Game &game, u32 sentinel)) {
    constexpr u32 kEmptyText = 0x08D75298u;
    Frame frame(game, 0x50u);

    u32 node = word(game, sentinel);
    if (node == sentinel) return;
    for (;;) {
        const u32 next = word(game, node);
        const bool keep = u8_at(game, node + 0x14u) != 0u ||
                          (word(game, node + 0x10u) != 0u && word(game, word(game, node + 0x10u) + 4u) != 0u);
        if (keep) {
            if (next == sentinel) return;
            node = next;
            continue;
        }
        (void)func_08B5C094(game, node);
        // Destroy the node's elements.
        u32 element = word(game, node + 0x18u);
        u32 previous = 0u;
        while (element != 0u) {
            const u32 following = word(game, element + 4u);
            put(game, frame.at(4u), element);
            put(game, frame.at(8u), previous);
            (void)func_08BBD1B8(game, node + 0x18u, frame.at(4u));
            call_pointer(game, word(game, word(game, element) + 4u), {element});
            previous = element;
            element = following;
        }
        // Drop the owner's use count; the last user makes the owner run its virtual slot 0xC.
        const u32 owner = word(game, node + 0x10u);
        if (owner != 0u) {
            const u32 before = word(game, owner + 8u);
            put(game, owner + 8u, before - 1u);
            // a1 still holds the use count the ll read (1) when the owner's virtual runs.
            if (before == 1u) (void)call_pointer(game, word(game, word(game, owner) + 0xCu), {owner, before});
        }
        const u32 text = word(game, node + 8u);
        const u32 rep = text - 0xCu;
        if (rep != kEmptyText) {
            const s32 count = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) (void)func_08B93554(game, rep);
        }
        (void)gt_libc_free(game, node);
        if (next == sentinel) return;
        node = next;
    }
}

// 0x08BBECF0: copy assignment of the vector of 16-byte elements at a0 from the one at a1 (itself: nothing to do). When the
// destination has fewer slots than the source (+8 - +0 against the source's +4 - +0) a buffer of exactly the source's size is
// allocated (0x08B35DA0) and the whole source range copy-constructed into it (0x08BBEC68); the old range is then destroyed
// (0x08BBEBE4) and freed (0x08B35254) and +0 / +4 / +8 become the new buffer and its two ends. Otherwise the elements the
// destination already holds are assigned one by one: when it holds fewer than the source the rest is copy-constructed at the old
// end (0x08BBEC68), otherwise the extra ones are destroyed (0x08BBE6F0). Either way end = begin + 16 * source count, and v0 = a0.
GT_FUNCTION(0x08BBECF0u, func_08BBECF0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    if (source == self) {
        return;
    }
    const u32 first = word(game, source + 0x0u), last = word(game, source + 0x4u);
    const u32 count = static_cast<u32>(static_cast<s32>((last - first)) >> 4);
    const u32 begin = word(game, self + 0x0u);
    if (static_cast<u32>(static_cast<s32>((word(game, self + 0x8u) - begin)) >> 4) < count) {
        u32 bytes = 0u, buffer = 0u;
        if (count != 0u) {
            bytes = count << 4;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        func_08BBEC68(game, first, last, buffer);
        func_08BBEBE4(game, word(game, self + 0x0u), word(game, self + 0x4u));
        const u32 previous = word(game, self + 0x0u);
        if (previous != 0u) gt_libc_free(game, previous);
        put(game, self + 0x8u, buffer + bytes);
        put(game, self + 0x0u, buffer);
        put(game, self + 0x4u, buffer + bytes);
    } else {
        const u32 held = static_cast<u32>(static_cast<s32>((word(game, self + 0x4u) - begin)) >> 4);
        u32 destination = begin, from = first;
        if (held < count) {
            for (s32 index = 0; index < static_cast<s32>(held); ++index) {
                {
                    func_08B957D8(game, destination, from);
                    put(game, destination + 0x4u, word(game, from + 0x4u));
                    put(game, destination + 0x8u, word(game, from + 0x8u));
                    put(game, destination + 0xCu, word(game, from + 0xCu));
                }
                destination += 0x10u;
                from += 0x10u;
            }
            const u32 end = word(game, self + 0x4u);
            const u32 offset = (end - word(game, self + 0x0u)) & 0xFFFFFFF0u;
            func_08BBEC68(game, word(game, source + 0x0u) + offset, word(game, source + 0x4u), end);
        } else {
            for (s32 index = 0; index < static_cast<s32>(count); ++index) {
                {
                    func_08B957D8(game, destination, from);
                    put(game, destination + 0x4u, word(game, from + 0x4u));
                    put(game, destination + 0x8u, word(game, from + 0x8u));
                    put(game, destination + 0xCu, word(game, from + 0xCu));
                }
                destination += 0x10u;
                from += 0x10u;
            }
            func_08BBE6F0(game, destination, word(game, self + 0x4u));
        }
        put(game, self + 0x4u, word(game, self + 0x0u) + (count << 4));
    }
}

// func_08BBF0D0(vector, position, count, value): the libstdc++ vector::_M_fill_insert for 16-byte elements {string, word,
// word, word} (vector = {begin, end, capacity}). Inserts count copies of *value at position; in place when there is room,
// otherwise in a new block of size + max(size, count) elements.
GT_FUNCTION(0x08BBF0D0u, func_08BBF0D0, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;
    if (static_cast<u32>(signed_of(word(game, vector + 8u) - word(game, vector + 4u)) >> 4) >= count) {
        const u32 copy = frame.at(0xCu);
        func_08B9432C(game, copy, value);
        const u32 end = word(game, vector + 4u);
        const u32 wanted = word(game, frame.at(0x20u));
        u32 after = static_cast<u32>(signed_of(end - position) >> 4);
        put(game, frame.at(0x10u), word(game, value + 4u));
        put(game, frame.at(0x14u), word(game, value + 8u));
        put(game, frame.at(0x18u), word(game, value + 0xCu));
        if (wanted < after) {
            func_08BBEF50(game, end - wanted * 16u, end, end);
            const u32 added = word(game, frame.at(0x20u));
            u32 source = end - added * 16u;
            after = static_cast<u32>(signed_of(source - position) >> 4);
            put(game, vector + 4u, word(game, vector + 4u) + added * 16u);
            if (signed_of(after) > 0) {
                u32 target = end;
                for (u32 moved = 0u; moved != after; ++moved) {
                    target -= 0x10u;
                    source -= 0x10u;
                    func_08B957D8(game, target, source);
                    const u32 first_word = word(game, source + 4u);
                    const u32 second_word = word(game, source + 8u);
                    const u32 third_word = word(game, source + 0xCu);
                    put(game, target + 4u, first_word);
                    put(game, target + 8u, second_word);
                    put(game, target + 0xCu, third_word);
                }
            }
            const u32 gap = signed_of(after) > 0 ? word(game, frame.at(0x20u)) : added;
            func_08BBD954(game, position, position + gap * 16u, copy);
        } else {
            func_08BBEFC8(game, end, wanted - after, copy);
            const u32 moved_end = word(game, vector + 4u) + (word(game, frame.at(0x20u)) - after) * 16u;
            put(game, vector + 4u, moved_end);
            func_08BBF048(game, position, end, moved_end);
            put(game, vector + 4u, word(game, vector + 4u) + after * 16u);
            func_08BBD954(game, position, end, copy);
        }
        const u32 text = word(game, copy);
        const u32 rep = text - 0xCu;
        if (rep == 0x08D75298u) return;
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
        func_08B93554(game, rep);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(word(game, vector + 4u) - word(game, vector)) >> 4);
    put(game, frame.at(8u), size);
    if (0x0FFFFFFFu - size < count) func_08B5ADDC(game, 0x08CA0DC4u);
    const u32 bigger = word(game, frame.at(size < count ? 0x20u : 8u));
    const u32 grown = size + bigger;
    const bool overflow = grown < size;
    const u32 bytes = overflow ? 0xFFFFFFF0u : grown << 4;
    u32 block = 0u;
    if (overflow || grown != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 middle = func_08BBE8D0(game, word(game, vector), position, block);
    func_08BBE850(game, middle, word(game, frame.at(0x20u)), value);
    const u32 finish = func_08BBE8D0(game, position, word(game, vector + 4u), middle + word(game, frame.at(0x20u)) * 16u);
    func_08BBEBE4(game, word(game, vector), word(game, vector + 4u));
    const u32 begin = word(game, vector);
    if (begin != 0u) gt_libc_free(game, begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, finish);
    put(game, vector, block);
}

// Vector erase of [from, to) for 0x14-byte elements: moves the tail down, destroys the leftovers, shrinks the end.
GT_FUNCTION(0x08BBF46Cu, func_08BBF46C, Void, (Game &game, u32 self, u32 from, u32 to)) {
    Frame frame(game, 0x40u);

    const s32 quarter = static_cast<s32>(word(game, self + 4u) - to) >> 2;
    const u32 count = static_cast<u32>(quarter) * 0xCCCCCCCDu;
    u32 destination = from;
    if (static_cast<s32>(count) > 0) {
        u32 source = to;
        for (u32 index = 0u; index != count; ++index) {
            func_08B957D8(game, destination, source);
            func_08BBECF0(game, destination + 4u, source + 4u);
            const u32 last = word(game, source + 0x10u);
            put(game, destination + 0x10u, last);
            source += 0x14u;
            destination += 0x14u;
        }
    }
    func_08BBF3A8(game, destination, word(game, self + 4u));
    const u32 end = word(game, self + 4u) - ((to - from) & ~3u);
    put(game, self + 4u, end);
}

// 0x08BBF7E8 (a0 = source begin, a1 = source end, a2 = destination): copy-constructs every 0x14-byte element of the
// source range into the destination, cloning the 16-byte sub-vector at +4..+0xF; v0 = the destination end.
GT_FUNCTION(0x08BBF7E8u, func_08BBF7E8, Void, (Game &game, u32 in, u32 end, u32 out)) {
    Frame frame(game, 0x30u);
    while (in != end) {
        const u32 slot = out + 4u;
        if (out != 0u) {
            func_08B9432C(game, out, in);
            const u32 source_begin = word(game, in + 4u);
            const u32 source_end = word(game, in + 8u);
            put(game, out + 4u, 0u);
            u32 allocated = 0u;
            s32 size = static_cast<s32>(source_end - source_begin) >> 4;
            put(game, slot + 4u, 0u);
            put(game, slot + 8u, 0u);
            if (size != 0) {
                allocated = static_cast<u32>(gt_libc_malloc(game, static_cast<u32>(size) << 4));
            }
            put(game, slot + 4u, allocated);
            const u32 capacity_end = allocated + (static_cast<u32>(size) << 4);
            put(game, slot, allocated);
            // The range is read again, and the capacity end is stored before the copy (delay slot 0x08BBF888).
            const u32 from = word(game, in + 4u);
            const u32 to = word(game, in + 8u);
            put(game, slot + 8u, capacity_end);
            const u32 copied = func_08BBEC68(game, from, to, allocated);
            put(game, slot + 4u, copied);
            put(game, out + 0x10u, word(game, in + 0x10u));
        }
        in += 0x14u;
        out += 0x14u;
    }
}

// 0x08BBF9B8 (a0 = first source record, a1 = one past the last, a2 = destination): copies the 0x14-byte records with
// 0x08B9432C; after each, the destination's inner vector (+4: the word at +4 comes from the source's +4) is cleared, given
// (count << 4) bytes from 0x08B35DA0 where the count is the source's (end - begin)/0x10, filled with the source's range by
// 0x08BBEC68 and the record's +0x10 word copied. v0 = the destination past the last copied record.
GT_FUNCTION(0x08BBF9B8u, func_08BBF9B8, Void, (Game &game, u32 begin, u32 end, u32 destination)) {
    Frame frame(game, 0x30u);
    if (begin == end) {
        return;
    }
    u32 source = begin;
    while (source != end) {
        const u32 next_source = source + 0x14u;
        if (destination != 0u) {
            const u32 vector = destination + 4u;
            func_08B9432C(game, destination, source);
            const u32 count = static_cast<u32>(static_cast<s32>((word(game, source + 8u) - word(game, source + 4u))) >> 4);
            put(game, destination + 4u, 0u);
            put(game, vector + 4u, 0u);
            put(game, vector + 8u, 0u);
            u32 buffer = 0u;
            u32 capacity_end = 0u;
            if (count != 0u) {
                buffer = static_cast<u32>(gt_libc_malloc(game, count << 4));
                capacity_end = buffer + (count << 4);
            }
            put(game, vector + 4u, buffer);
            put(game, vector, buffer);
            put(game, vector + 8u, capacity_end);
            const u32 finish =
                func_08BBEC68(game, word(game, source + 4u), word(game, source + 8u), buffer);
            put(game, vector + 4u, finish);
            put(game, destination + 0x10u, word(game, source + 0x10u));
        }
        source = next_source;
        destination += 0x14u;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BBFAAC(vector, position, count, value): the libstdc++ vector<20-byte element>::insert(position, count, value)
// for the element {string pointer +0, inner vector of 16-byte records at +4 (begin, end, capacity), word +0x10}.
// Nothing when count == 0 (v0 is left as it came in).
// With room: the value is copied to the frame element at sp + 0x10 (string by 0x08B9432C, inner vector duplicated
// through 0x08B35DA0 / 0x08BBEC68, word at +0x20), the elements after the position move up by count
// (0x08BBF7E8 for the tail, then string 0x08B957D8 + inner-vector 0x08BBECF0 assignments plus the word, backwards)
// or, when fewer follow, 0x08BBF8CC / 0x08BBF9B8; 0x08BBEED0 fills the gap; the frame element's inner vector is
// destroyed (0x08BBEBE4) and freed (0x08B35254) and its string released (0x08B60804, then 0x08B93554 unless it is
// the empty rep 0x08D75298). v0 = 0x08D75298, or the release's result when the string is not the empty rep.
// Full: size + max(size, count) elements (beyond 0x0CCCCCCC = 0x08B5ADDC(0x08CA0DC4); 0x08B35DA0 allocates),
// 0x08BBF640 / 0x08BBF554 / 0x08BBF640 build the new range, 0x08BBF734 destroys the old one, 0x08B35254 frees it
// (a0 = block) and begin / end / capacity are updated; v0 = the new capacity.
// The /20 and /5 steps are the compiler's multiply: (bytes >> 2) is a multiple of 5, so the low word of
// (n * 0xCCCCCCCD) is n / 5.
GT_FUNCTION(0x08BBFAACu, func_08BBFAAC, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    constexpr u32 kDivideByFive = 0xCCCCCCCDu;
    constexpr u32 kEmptyStringRep = 0x08D75298u;
    Frame frame(game, 0x70u);
    const u32 element = frame.at(0x10u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    const u32 current_end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - current_end) >> 2) * kDivideByFive;
    if (room < count) {
        // No room: reallocate into size + max(size, count) elements and rebuild the three ranges.
        const u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(current_end - begin) >> 2) * kDivideByFive;
        put(game, frame.at(0xCu), size);
        if (0x0CCCCCCCu - size < count) func_08B5ADDC(game, 0x08CA0DC4u);
        const u32 grow = size < count ? count : size;
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF0u;
        u32 block = 0u;
        if (!(total < size)) {
            bytes = total * 20u;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        const u32 front = func_08BBF640(game, begin, position, block);
        func_08BBF554(game, front, count, value);
        const u32 back = func_08BBF640(game, position, current_end, front + count * 20u);
        func_08BBF734(game, word(game, vector), word(game, vector + 4u));
        const u32 old_block = word(game, vector);
        if (old_block != 0u) gt_libc_free(game, old_block);
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, back);
        put(game, vector, block);
        return;
    }
    // Room: build the element to insert in the frame, then move / fill.
    func_08B9432C(game, element, value);
    const u32 inner = value + 4u;
    const u32 source_begin = word(game, inner);
    const u32 source_end = word(game, inner + 4u);
    u32 record_bytes = 0u;
    u32 records_block = 0u;
    put(game, frame.at(0x14u), 0u);
    const u32 records = static_cast<u32>(signed_of(source_end - source_begin) >> 4);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    if (records != 0u) {
        record_bytes = records << 4;
        records_block = static_cast<u32>(gt_libc_malloc(game, record_bytes));
    }
    put(game, frame.at(0x14u), records_block);
    put(game, frame.at(0x18u), records_block);
    put(game, frame.at(0x1Cu), records_block + record_bytes);
    const u32 copied = func_08BBEC68(game, word(game, inner), word(game, inner + 4u), records_block);
    const u32 tail_end = word(game, vector + 4u);
    const u32 quarters = static_cast<u32>(signed_of(tail_end - position) >> 2);  // 5 * the elements before position
    const u32 before = quarters * kDivideByFive;                                   // the elements before position
    put(game, frame.at(0x20u), word(game, value + 0x10u));
    put(game, frame.at(0x18u), copied);
    if (count < before) {
        const u32 shift = count * 20u;
        const u32 moved_end = tail_end - shift;
        func_08BBF7E8(game, moved_end, tail_end, tail_end);
        put(game, vector + 4u, word(game, vector + 4u) + shift);
        const u32 middle = static_cast<u32>(signed_of(moved_end - position) >> 2) * kDivideByFive;
        if (signed_of(middle) > 0) {
            u32 destination = tail_end;
            u32 source = moved_end;
            for (u32 index = 0u; index != middle; ++index) {
                destination -= 0x14u;
                source -= 0x14u;
                func_08B957D8(game, destination, source);
                func_08BBECF0(game, destination + 4u, source + 4u);
                put(game, destination + 0x10u, word(game, source + 0x10u));
            }
        }
        func_08BBEED0(game, position, position + shift, element);
    } else {
        func_08BBF8CC(game, tail_end, count - before, element);
        const u32 new_end = word(game, vector + 4u) + (count - before) * 20u;
        put(game, vector + 4u, new_end);
        func_08BBF9B8(game, position, tail_end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (quarters << 2));
        func_08BBEED0(game, position, tail_end, element);
    }
    func_08BBEBE4(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
    if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
    const u32 text = word(game, element);
    if (text - 0xCu != kEmptyStringRep) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, text - 0xCu);
    }
}

// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
GT_FUNCTION(0x08BBFF7Cu, func_08BBFF7C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08BBFE68(game, a0 + 0x98u, a1);
}

} // namespace gt::game
