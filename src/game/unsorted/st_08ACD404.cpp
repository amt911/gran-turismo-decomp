// Structured rewrites of functions from 08ACD404 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACD404 {

using namespace gt::game::structured;

// Releases the reference the object (a1) holds at +0xE4: takes and clears it, resets the +0x84 queue under its lock,
// flushes the +0xAC list when empty, and tail-calls 0x08B1B99C with the reference. v0 is untouched on the empty path.
void func_08ACD404(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const u32 lock = self + 0x84u;
    const u32 reference = word(rt, self + 0xE4u);
    put(rt, self + 0xE4u, 0u);
    if (reference == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        put8(rt, self + 0xE8u, 0u);
        call(rt, ctx, guest::heap_unlock, {lock});
        call(rt, ctx, 0x08B34888u, {self});
        const u32 list = word(rt, self + 0xACu);
        const u32 current = word(rt, list + 0xCu);
        const u32 end = word(rt, list + 0x18u);
        if (end == current) call(rt, ctx, 0x08B34C1Cu, {self});
        call(rt, ctx, 0x08B34B24u, {self});
    }
    tail_call(ctx, 0x08B1B99Cu, {reference});
}

// Drains the object's (a1) queue: each pass reads the +0xEC/+0xED flags under the +0x80 lock, and while the first is set
// advances 0x08B2450C, runs 0x08AF0A74 / 0x08AF0B78 and decays +0xD8 by +0xDC (never below zero).
void func_08ACE5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const u32 lock = self + 0x80u;
    GuestFrame frame(ctx, 0x2030u);
    for (;;) {
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 active = u8_at(rt, self + 0xEDu);
        const u32 armed = u8_at(rt, self + 0xECu);
        call(rt, ctx, guest::heap_unlock, {lock});
        if (active == 0u) return;
        if (armed != 0u) call(rt, ctx, 0x08B28C44u, {self + 0x28u});
        const u32 advance = call(rt, ctx, 0x08B2450Cu, {word(rt, self + 0xA8u)});
        if (advance == 0xFFFFFFFFu) return;
        call(rt, ctx, 0x08B2432Cu, {word(rt, self + 0xA8u), frame.at(0u), 1u});
        const float remaining = float_at(rt, self + 0xD8u);
        call(rt, ctx, 0x08AF0A74u, {0u}, {remaining, remaining});
        call(rt, ctx, 0x08AF0B78u, {0u, frame.at(0u), word(rt, frame.at(0x2000u)), 1u});
        call(rt, ctx, guest::heap_lock, {lock});
        const float decayed = float_at(rt, self + 0xD8u) - float_at(rt, self + 0xDCu);
        put(rt, self + 0xE0u, word(rt, frame.at(0x2004u)));
        put_float(rt, self + 0xD8u, decayed);
        if (decayed < 0.0f) put_float(rt, self + 0xDCu, 0.0f);
        call(rt, ctx, guest::heap_unlock, {lock});
    }
}

// Drops the object (a0) held at +0x300: clears it, and when it was set sets the +0x305/+0x306 flags under the +0x164
// lock and tail-calls 0x08B1B99C with it.
void func_08ACE6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x164u;
    const u32 held = word(rt, self + 0x300u);
    put(rt, self + 0x300u, 0u);
    if (held == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        put8(rt, self + 0x305u, 0u);
        put8(rt, self + 0x306u, 1u);
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    tail_call(ctx, 0x08B1B99Cu, {held});
}

// Constructor of the object (a0): runs the base constructor, installs the vtable 0x08CD6B38, clears two 5-word groups
// at +0x8C/+0xA4, initialises the +0xB8, +0xFC areas and the two +0x528/+0x5F8 blocks, and sets +0xC/+0xF0/+0xF4/+0xF8.
void func_08ACFA08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08ABCEB4u, {self});
    put(rt, self, 0x08CD6B38u);
    for (u32 group = 0u; group < 2u; ++group) {
        const u32 base = self + 0x8Cu + group * 0x18u;
        for (u32 offset = 0u; offset < 5u; ++offset) put(rt, base + offset * 4u, 0u);
    }
    const u32 area = self + 0xFCu;
    call(rt, ctx, 0x08B1AFB8u, {self + 0xB8u});
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08AFB4B4u, {area + i * 0xD4u});
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08AFB4B4u, {area + 0x1A8u + i * 0xD4u});
    call(rt, ctx, 0x08AFB4B4u, {area + 0x350u});
    call(rt, ctx, 0x08B1BC98u, {self + 0x528u});
    call(rt, ctx, 0x08B1BC98u, {self + 0x5F8u});
    put(rt, self + 0xCu, 0x8000u);
    put(rt, self + 0xF0u, 0x3E80u);
    put(rt, self + 0xF4u, 0u);
    put(rt, self + 0xF8u, 0u);
    give(ctx, 0x3E80u);
}

// Sizes every named resource (a1, 8 name pointers), loads them (through a temporary area when memory allows) and
// creates one object per loaded name at self (a0) +0x74+4*i. Ends in the unlock tail call.
void func_08AD0C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 names = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(rt, self);
        put(rt, frame.at(0x100u), self + 4u);
        call_pointer(rt, ctx, word(rt, vtable + 0x6Cu), {self, names});
        call(rt, ctx, 0x08B34888u, {word(rt, frame.at(0x100u))});
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(rt, pointers + offset, 0u);
            put(rt, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(rt, names + offset);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), name});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0x80u) + i * 4u));
            if (word(rt, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(rt, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = call(rt, ctx, 0x08B2E0B0u);
            const u32 available = call(rt, ctx, 0x08B35418u);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = call(rt, ctx, guest::malloc, {spare});
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(rt, names + offset);
                if (name == 0u) break;
                if (s8_at(rt, name) == 0) continue;
                const u32 size = word(rt, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = call(rt, ctx, 0x08B15490u, {size, 1u});
                    put(rt, pointers + offset, pointer);
                }
            }
            call(rt, ctx, guest::free, {reserve});
            call(rt, ctx, 0x08B2E0A4u, {saved});
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(rt, names + offset);
            put(rt, object + 0x74u, 0u);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            const u32 size = word(rt, sizes + offset);
            if (size == 0u) continue;
            call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), name, word(rt, pointers + offset), size, 1u});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0xC0u) + i * 4u));
            const u32 created = word(rt, frame.at(0x60u));
            put(rt, object + 0x74u, created);
            if (call(rt, ctx, 0x08AF6CE8u, {created}) == 0u) continue;
            call(rt, ctx, 0x08AF771Cu, {created, 0u});
            call(rt, ctx, 0x08AF7B0Cu, {created, 0xFFFFFFFFu});
        }
        lock = word(rt, frame.at(0x100u));
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Walks the count (+4) entries of the 0x20-byte records at word(a0) asking guest::strcmp(key, entry +0x10); on the
// first match calls 0x08AB93B4(entry), clears the entry's +0x10 byte and returns 1, else 0.
void func_08AD343C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(word(rt, table + 4u));
    u32 found = 0u;
    if (count > 0) {
        GuestFrame frame(ctx, 0x20u);
        u32 entry = word(rt, table);
        for (s32 index = 0; index < count; ++index, entry += 0x20u) {
            if (call(rt, ctx, guest::strcmp, {entry + 0x10u, key}) == 0u) {
                call(rt, ctx, 0x08AB93B4u, {entry});
                put8(rt, word(rt, table) + static_cast<u32>(index) * 0x20u + 0x10u, 0u);
                found = 1u;
                break;
            }
        }
    }
    give(ctx, found);
}

// Asks 0x08AD39E4(a0, a1) for a table; when it is non-null, the index (a2) is non-negative and below the table's
// count (+0x10), tail-calls 0x08AD393C(a0, entry +0x14); otherwise returns 0.
void func_08AD3A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = call(rt, ctx, 0x08AD39E4u, {self, argument(ctx, 1)});
        if (table != 0u && signed_of(index) >= 0 && index < word(rt, table + 0x10u)) {
            tail_call(ctx, 0x08AD393Cu, {self, word(rt, table + index * 4u + 0x14u)});
        }
    }
    give(ctx, 0u);
}

// Runs 0x08AD5834(self) and 0x08AD8334(self, a1, a2, a3), then for each of the +0x28 records (16 bytes, key at +0xC):
// the byte self[0x64 + i] is the index of the first earlier record with the same key, or a new number stored in the
// next word of the array at self + 0x84 with a fresh 0x08ADB508(key, 0) object. Returns 1 while more remain, else 0.
void func_08AD5CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AD5834u, {self});
    call(rt, ctx, 0x08AD8334u, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    s32 total = signed_of(word(rt, self + 0x28u));
    if (total <= 0) return;
    u32 output = self + 0x84u;
    u32 created = 0u;
    for (s32 i = 0; i < total; ++i) {
        const u32 records = word(rt, self + 0x24u);
        const u32 key = word(rt, records + static_cast<u32>(i) * 16u + 0xCu);
        s32 found = -1;
        for (s32 j = 0; j < i; ++j) {
            if (word(rt, records + static_cast<u32>(j) * 16u + 0xCu) == key) {
                found = j;
                break;
            }
        }
        u32 index_byte;
        if (found >= 0) {
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(found)));
        } else {
            const u32 made = call(rt, ctx, 0x08ADB508u, {key, 0u});
            total = signed_of(word(rt, self + 0x28u));
            put(rt, output, made);
            index_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(created)));
            output += 4u;
            ++created;
        }
        put8(rt, self + 0x64u + static_cast<u32>(i), index_byte);
        give(ctx, (i + 1 < total) ? 1u : 0u);
    }
}

} // namespace st_08ACD404
} // namespace gt::game

GT_DECOMP(0x08ACD404u, gt::game::st_08ACD404::func_08ACD404, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE5CCu, gt::game::st_08ACD404::func_08ACE5CC, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE6E0u, gt::game::st_08ACD404::func_08ACE6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACFA08u, gt::game::st_08ACD404::func_08ACFA08, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0C9Cu, gt::game::st_08ACD404::func_08AD0C9C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD343Cu, gt::game::st_08ACD404::func_08AD343C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3A8Cu, gt::game::st_08ACD404::func_08AD3A8C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD5CE8u, gt::game::st_08ACD404::func_08AD5CE8, gt::ReturnKind::Word);
