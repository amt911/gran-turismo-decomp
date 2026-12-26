// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08B42D80 (a0 = the object, a1 = the key): 0x08B344E0 on the object's +0x12C, then the key is looked up in the table at +0x454 (flags at
// +0x400, keys at +0x200, entries at +0x000 of the table's word list, +0x480 the count); a found entry whose key matches a record gets 0x08B42D10
// after its slot 0x90 agrees, and 0x08B3457C releases the +0x12C. Returns 1 when the record was handled, else 0.
GT_FUNCTION(0x08B42D80u, func_08B42D80, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x12Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    u32 handled = 0u;
    if (count != 0u) {
        u32 index = 0u;
        bool found = false;
        while (!found) {
            if (u8_at(game, table + 0x400u + index) != 0u && key == word(game, table + 0x200u + index * 4u)) {
                found = static_cast<s32>(index) >= 0;
                break;
            }
            ++index;
            if (count == index) break;
        }
        const u32 entry = found ? word(game, (index << 2) + table) : 0u;
        const u32 record = entry != 0u ? word(game, entry) : 0u;
        if (record != 0u) {
            const u32 vtable = word(game, self);
            const u32 wanted = sext(u16_at(game, record + 0x16u), 16);
            const u32 method = word(game, vtable + 0x90u);
            if (wanted == call_pointer(game, method, {self}).v0) {
                func_08B42D10(game, self, sext(u16_at(game, record), 16));
                handled = 1u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return handled;
}

// 0x08BA637C (a0 = the object, a1 = the id): 0x08B569A0 and 0x08B566BC on the object's +8, then the +0x9A count: when it is positive
// 0x08B543B4 must answer nonzero (else the function ends). The slot 0x48 of the owner is called (or the word at +0x40's halfword +0x10 is
// taken); 0x08884B1C gives a value stored at +0xC of the owner's +4, and each of the count entries at +0 is released with 0x08884D6C,
// 0x08884BD8 and 0x08AFA170 when it reports nonzero. Ends with a tail call to 0x08B56940.
GT_FUNCTION(0x08BA637Cu, func_08BA637C, Word, (Game &game, u32 owner, u32 id)) {
    {
        Frame frame(game, 0x20u);
        const u32 slot = owner + 8u;
        func_08B569A0(game);
        func_08B566BC(game, word(game, slot));
        u32 list = word(game, slot);
        const u32 pending = sext(u16_at(game, list + 0x9Au), 16);
        bool ready = true;
        if (static_cast<s32>(pending) > 0) {
            ready = func_08B543B4(game, pending, list + 0x9Cu) != 0u;
            if (ready) list = word(game, slot);
        }
        if (ready) {
            const u32 source = word(game, list + 0x48u);
            u32 count = 0u;
            if (source != 0u) {
                const u32 vtable = word(game, source);
                const u32 method = word(game, vtable + 0x48u);
                count = call_pointer(game, method, {source}).v0;
            } else {
                const u32 info = word(game, list + 0x40u);
                if (info != 0u) count = u16_at(game, info + 0x10u);
            }
            const u32 value = func_08884B1C(game, id);
            const u32 context = slot + 4u;
            put(game, context + 0xCu, value);
            if (count != 0u) {
                u32 index = 0u;
                do {
                    if (func_08884D6C(game, word(game, slot), index) != 0u) {
                        func_08884BD8(game, word(game, context), index);
                        func_08AFA170(game, word(game, context + 4u), index, word(game, context + 8u), word(game, context + 0xCu));
                    }
                    ++index;
                } while (count != index);
            }
        }
    }
    return func_08B56940(game);
}

} // namespace gt::game
