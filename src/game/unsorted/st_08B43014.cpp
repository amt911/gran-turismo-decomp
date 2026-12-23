// Structured rewrites of functions from 08B43014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B43014 {

using namespace gt::game::structured;

// Creates a voice for this = a0: a1, a2, a3, t2 are init words, t0, t1 init bytes, t3 a flag. Initialises the voice, registers it
// and puts a 0xC-byte node {voice, previous, next} for its id into the table at this + 0x454. Returns the id, or -1.
void func_08B43014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 byte_t0 = argument(ctx, 4) & 0xFFu;
    const u32 byte_t1 = argument(ctx, 5) & 0xFFu;
    const u32 value_t2 = argument(ctx, 6);
    u32 flag = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    if (signed_of(call_virtual(rt, ctx, self, 0x90u, {self})) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (flag != 0u) flag = u8_at(rt, self + 0x936u) != 0u ? 1u : 0u;
    const u32 lock = self + 0x12Cu;
    put(rt, frame.at(0x10u), lock);
    const u32 kind = call_virtual(rt, ctx, self, 0x90u, {self}) & 0xFFFFu;
    call(rt, ctx, guest::heap_lock, {word(rt, frame.at(0x10u))});
    const u32 id = call(rt, ctx, 0x08B42204u, {self});
    if (signed_of(id) < 0) {
        call(rt, ctx, guest::heap_unlock, {word(rt, frame.at(0x10u))});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 pool = self + 0xCCu;
    const u32 voice = call(rt, ctx, 0x08B2CB18u, {pool, 0x60u, 0x10u});
    if (voice != 0u) {
        const u32 short_id = static_cast<u32>(static_cast<s32>(static_cast<s16>(id)));
        put(rt, frame.at(0u), kind);
        put(rt, frame.at(8u), 0xFFFFFFFFu);
        put(rt, frame.at(4u), flag);
        put(rt, frame.at(0xCu), pool);
        call(rt, ctx, 0x08B3E45Cu, {voice, short_id, first, value_t2, second, third, byte_t0, byte_t1});
    }
    const u32 voice_id = static_cast<u32>(s16_at(rt, voice));
    const u32 voice_group = static_cast<u32>(s16_at(rt, voice + 0x28u));
    const u32 current = call_virtual(rt, ctx, self, 0x90u, {self});
    const u32 short_current = static_cast<u32>(static_cast<s32>(static_cast<s16>(current)));
    const u32 table = self + 0x454u;
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08B42E74u, {self, voice_id, voice_group, short_current, 0u, 0u, value_t2, flag});
    const u32 node = call(rt, ctx, 0x08B2CB18u, {pool, 0xCu, 0x10u});
    if (node != 0u) {
        put(rt, node, voice);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
    }

    s32 slot = -1;
    const u32 capacity = word(rt, table + 0x480u);
    if (capacity != 0u) {
        // An id that already has a node is left as it is.
        for (u32 index = 0u; index != capacity; ++index) {
            if (u8_at(rt, table + 0x400u + index) == 0u || word(rt, table + 0x200u + index * 4u) != id) continue;
            if (signed_of(index) >= 0 && word(rt, table + index * 4u) != 0u) {
                call(rt, ctx, guest::heap_unlock, {word(rt, frame.at(0x10u))});
                give(ctx, id);
                return;
            }
            break;
        }
        // Take the first free slot.
        for (u32 index = 0u; index != capacity; ++index) {
            if (u8_at(rt, table + 0x400u + index) == 0u) {
                slot = signed_of(index);
                put8(rt, table + 0x400u + index, 1u);
                break;
            }
        }
    }

    const u32 offset = static_cast<u32>(slot) * 4u;
    const u32 used = word(rt, table + 0x484u);
    put(rt, table + offset + 0x200u, id);
    put(rt, table + 0x484u, used + 1u);
    put(rt, table + offset, node);
    put(rt, node + 4u, 0u);

    // Link with the nearest node below the slot.
    if (slot > 0) {
        const s32 count = s32_at(rt, table + 0x480u);
        for (s32 index = slot - 1; index >= 0; --index) {
            if (index >= count || u8_at(rt, table + 0x400u + static_cast<u32>(index)) == 0u) continue;
            const u32 entry = word(rt, table + static_cast<u32>(index) * 4u);
            if (entry != 0u) {
                put(rt, entry + 8u, node);
                put(rt, node + 4u, entry);
                break;
            }
        }
    }

    // Link with the nearest node above the slot.
    s32 index = slot + 1;
    put(rt, node + 8u, 0u);
    if (static_cast<u32>(index) < 0x80u) {
        const s32 count = s32_at(rt, table + 0x480u);
        for (; index != 0x80; ++index) {
            if (index >= count || index < 0 || u8_at(rt, table + 0x400u + static_cast<u32>(index)) == 0u) continue;
            const u32 entry = word(rt, table + static_cast<u32>(index) * 4u);
            if (entry != 0u) {
                put(rt, entry + 4u, node);
                put(rt, node + 8u, entry);
                break;
            }
        }
    }
    call(rt, ctx, guest::heap_unlock, {word(rt, frame.at(0x10u))});
    give(ctx, id);
}

// With virtual +0xA4 nonzero: if virtual +0xA0 is zero calls 0x08B4485C(object, 0) and 0x08B42710(object, 0); else walks the list
// from 0x08B3F3C8(object + 0x8DC) (+0 entry, +8 next) for the first entry with byte +4 zero and stamp +0x30 away from the 64-bit
// time a2:a3. That one is started (0x08B40A40) if its time +0x40 is zero, or sends a 0x58-byte block once 0xBB9 have passed.
void func_08B44948(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x80u);
    if (call_virtual(rt, ctx, object, 0xA4u, {object}) == 0u) return;
    if (call_virtual(rt, ctx, object, 0xA0u, {object}) == 0u) {
        call(rt, ctx, 0x08B4485Cu, {object, 0u});
        call(rt, ctx, 0x08B42710u, {object, 0u});
        return;
    }
    for (u32 link = call(rt, ctx, 0x08B3F3C8u, {object + 0x8DCu}); link != 0u; link = word(rt, link + 8u)) {
        const u32 entry = word(rt, link);
        const u32 skipped = u8_at(rt, entry + 4u);
        give(ctx, skipped);
        if (skipped != 0u) continue;
        const u32 since_low = low - word(rt, entry + 0x30u);
        const u32 since_borrow = low < since_low ? 1u : 0u;
        const u32 since_high = high - word(rt, entry + 0x34u) - since_borrow;
        const u32 shifted = since_low + 0x32C7u;
        const u32 shifted_high = (shifted < since_low ? 1u : 0u) + since_high;
        if (shifted_high == 0u && shifted < 0x658Fu) {
            give(ctx, 1u);
            continue;
        }

        const u32 last_low = word(rt, entry + 0x40u);
        const u32 last_high = word(rt, entry + 0x44u);
        if ((last_low | last_high) == 0u) {
            give(ctx, low - last_low);
            call(rt, ctx, 0x08B40A40u, {object, entry, 0u});
            put(rt, entry + 0x40u, low);
            put(rt, entry + 0x44u, high);
            return;
        }
        const u32 delta = low - last_low;
        const u32 borrow = low < delta ? 1u : 0u;
        const u32 delta_high = high - last_high - borrow;
        const u32 sign = static_cast<u32>(signed_of(delta_high) >> 31);
        const u32 folded_low = sign ^ delta;
        const u32 folded_high = sign ^ delta_high;
        const u32 distance_low = folded_low - sign;
        const u32 distance_borrow = folded_low < distance_low ? 1u : 0u;
        const u32 distance_high = folded_high - sign - distance_borrow;
        if (signed_of(distance_high) <= 0) {
            if (distance_high != 0u) {
                give(ctx, folded_low);
                return;
            }
            if (distance_low < 0xBB9u) {
                give(ctx, 1u);
                return;
            }
        }
        const u32 holder = word(rt, object + 0xB0u);
        call_virtual(rt, ctx, holder, 0x50u, {holder, entry + 0x12u});
        call(rt, ctx, 0x08B3F478u, {frame.at(8u)});
        call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x58u});
        call(rt, ctx, 0x08B3E7FCu, {frame.at(8u), entry});
        call(rt, ctx, 0x08B41F70u, {object, u16_at(rt, entry)});
        call(rt, ctx, 0x08B42A90u, {object, 0x4E25u, frame.at(0u), 0x58u, 0u, 1u, 0u, 0u});
        return;
    }
}

} // namespace st_08B43014
} // namespace gt::game

GT_DECOMP(0x08B43014u, gt::game::st_08B43014::func_08B43014, gt::ReturnKind::Word);
GT_DECOMP(0x08B44948u, gt::game::st_08B43014::func_08B44948, gt::ReturnKind::Word);
