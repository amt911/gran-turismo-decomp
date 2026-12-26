// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// Looks up the entry of the table at +0x454 whose flag byte is set and whose id (+0x200) matches the sign-extended a1. A hit
// with a non-null slot and object runs the object's vtable slot 0x90 and, when it agrees, 08B43554 with the object's halfword
// cleared. 08B3457C closes it; the result is 1 for a hit, else 0.
GT_FUNCTION(0x08B435E0u, func_08B435E0, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x12Cu;
    const u32 id = sext(key, 16);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    u32 object = 0u;
    if (count != 0u) {
        u32 index = 0u;
        do {
            if (u8_at(game, table + 0x400u + index) != 0u && word(game, table + 4u * index + 0x200u) == id) {
                const u32 slot = static_cast<s32>(index) >= 0 ? word(game, table + 4u * index) : 0u;
                if (slot != 0u) object = word(game, slot);
                break;
            }
            ++index;
        } while (count != index);
    }
    if (object != 0u) {
        const u32 vtable = word(game, self);
        const u32 wanted = sext(u16_at(game, object + 0x16u), 16);
        const u32 method = word(game, vtable + 0x90u);
        if (wanted == call_pointer(game, method, {self}).v0) {
            const u32 value = sext(u16_at(game, object), 16);
            put16(game, object + 0x16u, 0u);
            func_08B43554(game, self, value, 0u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return object != 0u ? 1u : 0u;
}

} // namespace gt::game
