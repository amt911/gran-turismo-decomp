// Structured rewrites of functions from 08ACD404 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACD404 {

using namespace gt::game::structured;

} // namespace st_08ACD404
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ACD404;

// Releases the reference the object (a1) holds at +0xE4: takes and clears it, resets the +0x84 queue under its lock,
// flushes the +0xAC list when empty, and tail-calls 0x08B1B99C with the reference. v0 is untouched on the empty path.
GT_FUNCTION(0x08ACD404u, func_08ACD404, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD404_1> self)) {
    const u32 lock = self + 0x84u;
    const u32 reference = self->fE4;
    self->fE4 = 0u;
    if (reference == 0u) return;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->fE8 = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        func_08B34888(game, self);
        const Ptr<Object_08B242AC> list = self->fAC;
        const u32 current = list->fC;
        const u32 end = list->f18;
        if (end == current) func_08B34C1C(game, self);
        func_08B34B24(game, self);
    }
    func_08B1B99C(game, reference);
}

// Drains the object's (a1) queue: each pass reads the +0xEC/+0xED flags under the +0x80 lock, and while the first is set
// advances 0x08B2450C, runs 0x08AF0A74 / 0x08AF0B78 and decays +0xD8 by +0xDC (never below zero).
GT_FUNCTION(0x08ACE5CCu, func_08ACE5CC, Word, (Game &game, u32, Ptr<Object_08ACE5CC_1> self)) {
    u32 result = 0u;
    const u32 lock = self + 0x80u;
    Frame frame(game, 0x2030u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 active = self->f28.fC5;
        const u32 armed = u8_at(game, self + 0xECu);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        if (active == 0u) return result;
        if (armed != 0u) func_08B28C44(game, address_of(self->f28));
        const u32 advance = func_08B2450C(game, word(game, self + 0xA8u));
        if (advance == 0xFFFFFFFFu) return advance;
        func_08B2432C(game, word(game, self + 0xA8u), frame.at(0u), 1u);
        const float remaining = float_at(game, self + 0xD8u);
        func_08AF0A74(game, 0u, remaining, remaining);
        func_08AF0B78(game, 0u, frame.at(0u), word(game, frame.at(0x2000u)), 1u);
        gt_libc_page_heap_heap_lock(game, lock);
        const float decayed = float_at(game, self + 0xD8u) - float_at(game, self + 0xDCu);
        put(game, self + 0xE0u, word(game, frame.at(0x2004u)));
        put_float(game, self + 0xD8u, decayed);
        if (decayed < 0.0f) put_float(game, self + 0xDCu, 0.0f);
        gt_libc_page_heap_heap_unlock(game, lock);
    }
}

// Drops the object (a0) held at +0x300: clears it, and when it was set sets the +0x305/+0x306 flags under the +0x164
// lock and tail-calls 0x08B1B99C with it.
GT_FUNCTION(0x08ACE6E0u, func_08ACE6E0, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    const Ptr<Object_08ACD7F4_1> lock = self + 0x164u;
    const u32 held = self->f300;
    self->f300 = 0u;
    if (held == 0u) return;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        self->f305 = 0u;
        self->f306 = 1u;
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    func_08B1B99C(game, held);
}

// Constructor of the object (a0): runs the base constructor, installs the vtable 0x08CD6B38, clears two 5-word groups
// at +0x8C/+0xA4, initialises the +0xB8, +0xFC areas and the two +0x528/+0x5F8 blocks, and sets +0xC/+0xF0/+0xF4/+0xF8.
GT_FUNCTION(0x08ACFA08u, func_08ACFA08, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    Frame frame(game, 0x20u);
    func_08ABCEB4(game, pointer_cast<Object_08ABCEB4>(self));
    self->f0 = 0x08CD6B38u;
    for (u32 group = 0u; group < 2u; ++group) {
        const Ptr<u32> base = self + 0x8Cu + group * 0x18u;
        for (u32 offset = 0u; offset < 5u; ++offset) base[offset] = 0u;
    }
    const Ptr<Object_08AF4E9C> area = self + 0xFCu;
    func_08B1AFB8(game, address_of(self->fB8));
    for (u32 i = 0u; i < 2u; ++i) func_08AFB4B4(game, address_of(area->f0[i]));
    for (u32 i = 0u; i < 2u; ++i) func_08AFB4B4(game, address_of(area->f0[i + 2u]));
    func_08AFB4B4(game, address_of(area->f0[4u]));
    func_08B1BC98(game, address_of(self->f528));
    func_08B1BC98(game, self + 0x5F8u);
    self->fC = 0x8000u;
    self->fB8.f28.f10 = 0x3E80u;
    self->fB8.f28.f14 = 0u;
    self->fB8.f28.f18 = 0u;
    return 0x3E80u;
}

// Walks the count (+4) entries of the 0x20-byte records at word(a0) asking guest::strcmp(key, entry +0x10); on the
// first match calls 0x08AB93B4(entry), clears the entry's +0x10 byte and returns 1, else 0.
GT_FUNCTION(0x08AD343Cu, func_08AD343C, Word, (Game &game, Ptr<Object_08AD343C> table, Ptr<u8> key)) {
    const s32 count = signed_of(table->f4);
    u32 found = 0u;
    if (count > 0) {
        Frame frame(game, 0x20u);
        Ptr<Object_08AB93B4> entry = table->f0;
        for (s32 index = 0; index < count; ++index, ++entry) {
            if (gt_libc_strcmp(game, address_of(entry->f10), key) == 0u) {
                func_08AB93B4(game, entry);
                table->f0[index].f10 = 0u;
                found = 1u;
                break;
            }
        }
    }
    return found;
}

// Runs 0x08AD5834(self) and 0x08AD8334(self, a1, a2, a3), then for each of the +0x28 records (16 bytes, key at +0xC):
// the byte self[0x64 + i] is the index of the first earlier record with the same key, or a new number stored in the
// next word of the array at self + 0x84 with a fresh 0x08ADB508(key, 0) object. Returns 1 while more remain, else 0.
GT_FUNCTION(0x08AD5CE8u, func_08AD5CE8, Word, (Game &game, Ptr<Object_08AD5834> self, Ptr<Object_08AD5CE8_1> a1, u32 a2, u32 a3, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_08AD5834(game, self);
    result = func_08AD8334(game, pointer_cast<Object_08AD7CC0>(self), a1, a2, a3);
    s32 total = signed_of(self->f28);
    if (total <= 0) return result;
    Ptr<u32> output = address_of(self->f84[0u]);
    u32 created = 0u;
    for (s32 i = 0; i < total; ++i) {
        const Ptr<Object_08AD5CE8_records> records = self->f24;
        const Ptr<Object_08ADB33C> key = records[i].fC;
        s32 found = -1;
        for (s32 j = 0; j < i; ++j) {
            if (records[j].fC == key) {
                found = j;
                break;
            }
        }
        u32 index_byte;
        if (found >= 0) {
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(found)));
        } else {
            const u32 made = func_08ADB508(game, key);
            total = signed_of(self->f28);
            *output = made;
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(created)));
            ++output;
            ++created;
        }
        self->f64[i] = index_byte;
        result = (i + 1 < total) ? 1u : 0u;
    }
    return result;
}

} // namespace gt::game

