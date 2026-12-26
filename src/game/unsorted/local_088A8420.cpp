// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Releases the loaded model's buffers, slot and +0x8; returns 0 when nothing is loaded.
GT_FUNCTION(0x088A8420u, func_088A8420, Word, (Game &game, u32 self)) {
    if (word(game, self + 8u) == 0u) return 0u;
    Frame frame(game, 0x20u);
    const u32 first = word(game, self + 20u);
    const u32 second = word(game, self + 24u);
    const u32 third = word(game, self + 28u);
    put(game, self + 20u, 0u);
    put(game, self + 24u, 0u);
    put(game, self + 28u, 0u);
    put(game, frame.at(4u), first);
    put(game, frame.at(12u), third);
    put(game, frame.at(8u), second);
    func_08BAC238(game, first, second);
    if (const u32 block = word(game, frame.at(4u)); block != 0u) gt_libc_free(game, block);
    const s32 slot = s16_at(game, self + 12u);
    if (slot >= 0) {
        func_08B03A04(game, word(game, self + 8u), static_cast<u32>(slot));
        put16(game, self + 12u, 0xFFFFu);
        put(game, self + 8u, 0u);
        return 0xFFFFFFFFu;
    }
    put(game, self + 8u, 0u);
    return static_cast<u32>(slot);
}

// Releases the string at +0x78, sets the vtables +0 and +0x38, then calls func_08A101F8(self).
GT_FUNCTION(0x089D8D30u, func_089D8D30, Word, (Game &game, u32 self)) {
    const u32 text = word(game, self + 120u);
    put(game, self, 0x08CBCDE0u);
    put(game, self + 56u, 0x08CBCFCCu);
    Frame frame(game, 0x20u);
    const u32 rep = text - 12u;
    if (rep != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, rep);
    return func_08A101F8(game, self);
}

// Initializes the header fields of self and constructs two 16-byte entries at +4 and +0x14.
GT_FUNCTION(0x08AD7D5Cu, func_08AD7D5C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CD6FC8u);
    put(game, self + 0x2Cu, 0xC8u);
    put_float(game, self + 0x38u, 1.0f);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x30u, 0u);
    put_float(game, self + 0x34u, 1.0f);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    put8(game, self + 0x44u, 0u);
    u32 result = 0u;
    for (u32 index = 0u; index < 2u; ++index) {
        result = func_08AD7CA0(game, self + 4u + 0x10u * index);
        put(game, self + 0x10u * index + 4u, 0u);
    }
    return result;
}

// Calls func_08B0CDC8(self), then initializes the object's vtable and fields; returns 0x08D4F8A8.
GT_FUNCTION(0x08B15C30u, func_08B15C30, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0CDC8(game, self);
    put(game, self + 0x18u, 0x08B15FC0u);
    put(game, self, 0x08CD9070u);
    put(game, self + 0x34u, 0x08D4F8A8u);
    put(game, self + 0x38u, 0x200u);
    put(game, self + 0x1Cu, 0u);
    return 0x08D4F8A8u;
}

// Moves a reference from *source_slot into *out, releasing the previous reference through its vtable.
GT_FUNCTION(0x08BC1240u, func_08BC1240, Word, (Game &game, u32, u32 out, u32 source_slot)) {
    const u32 source = word(game, source_slot);
    Frame frame(game, 0x10u);
    u32 value = 0u;
    if (source != 0u) value = call_virtual(game, source, 0xCu, {source, 0u}).v0;
    const u32 previous = word(game, out);
    put(game, out, value);
    if (previous != 0u) {
        frame.close();
        return call_virtual(game, previous, 4u, {previous}).v0;
    }
    return previous;
}

} // namespace gt::game
