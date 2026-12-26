// Structured rewrites of functions from 08B3A5E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3A5E8_r183 {

using namespace gt::game::structured;

// Printf-style report: a0 is unused, a1..t3 are the values. Hands their stack copy to 0x08B3DF80 with the message at
// 0x08CB563C, then to the hook at 0x08D694F0 if one is installed.
void func_08B3A5E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    for (u32 n = 1u; n < 8u; ++n) put(rt, frame.at(0x20u + n * 4u), argument(ctx, n));
    const u32 values = frame.at(0x24u);
    put(rt, frame.at(0u), values);
    call(rt, ctx, 0x08B3DF80u, {0x08CB563Cu, values, 2u, 0u});
    const u32 hook = word(rt, 0x08D694F0u);
    if (hook != 0u) {
        call_pointer(rt, ctx, hook, {0x08CB563Cu, word(rt, frame.at(0u)), 0u});
    } else {
        give(ctx, hook);
    }
}

} // namespace st_08B3A5E8_r183
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3A5E8_r183;

// Manager dispatch for self with a1..a3, flags t0/t1 and the excluded id t2:t3: virtual +0xA4 and +0xA0 decide between
// stopping, 0x08B429D0, or a walk of the entry list at self + 0x8DC that counts 0x08B40950's answers. Returns 0 or 1.
GT_FUNCTION(0x08B42A90u, func_08B42A90, Word,
            (Game &game, u32 self, u32 command, u32 data, u32 extra, u32 forward_word, u32 a5, u32 id_low, u32 id_high)) {
    const u32 forward = forward_word & 0xFFu;
    const u32 option = a5 & 0xFFu;
    Frame frame(game, 0x40u);
    put(game, frame.at(0xCu), option);
    if (call_virtual(game, self, 0xA4u, {self, command, data, extra, forward_word, option}).v0 == 0u) {
        return 0u;
    }
    const u32 data_byte = u8_at(game, data);
    const u32 handled = call_virtual(game, self, 0xA0u, {self}).v0;
    if (handled != 0u) {
        put8(game, data, 0u);
    } else if (data_byte != 0u) {
        if (forward != 0u) {
            const u32 holder = word(game, self + 0xB0u);
            call_virtual(game, holder, 0x98u, {holder, command, data, extra});
        }
        return func_08B429D0(game, self, command, data, extra, 1u);
    }
    const u32 done_count = frame.at(0u);
    const u32 refused_count = frame.at(4u);
    put(game, frame.at(8u), self + 0x12Cu);
    put(game, refused_count, 0u);
    put(game, done_count, 0u);
    const u32 wanted_type = call_virtual(game, self, 0x90u, {self}).v0;
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(8u)));
    u32 node = func_08B3F360(game, self + 0x8DCu);
    if (node != 0u) {
        put(game, done_count, 0u);
        put(game, refused_count, 0u);
    }
    for (; node != 0u; node = word(game, node + 8u)) {
        const u32 entry = word(game, node);
        if (word(game, entry + 0x38u) == id_low && word(game, entry + 0x3Cu) == id_high) continue;
        if (wanted_type == u16_at(game, entry)) {
            if (forward != 0u) {
                const u32 holder = word(game, self + 0xB0u);
                put(game, done_count, word(game, done_count) + 1u);
                call_virtual(game, holder, 0x98u, {holder, command, data, extra});
            }
            continue;
        }
        if (word(game, self + 0x944u) == 0u && word(game, entry + 0x28u) != 4u) continue;
        if (u8_at(game, entry + 5u) == 0u &&
            (command == 0x4E27u || command == 6u || command == 0x4E28u || command == 0x4E29u || command == 7u ||
             command == 0x2715u || command == 0x4E2Au)) {
            continue;
        }
        if (func_08B40950(game, self, entry, command, data, extra, word(game, frame.at(0xCu))) != 0u) {
            put(game, done_count, word(game, done_count) + 1u);
        } else {
            put(game, refused_count, word(game, refused_count) + 1u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(8u)));
    if (word(game, refused_count) != 0u) {
        return 0u;
    } else if (s32_at(game, done_count) > 0) {
        return 1u;
    } else {
        return (id_low | id_high) == 0u ? 0u : 1u;
    }
}

// Creates a voice for this = a0: a1, a2, a3, t2 are init words, t0, t1 init bytes, t3 a flag. Initialises the voice, registers it
// and puts a 0xC-byte node {voice, previous, next} for its id into the table at this + 0x454. Returns the id, or -1.
GT_FUNCTION(0x08B43014u, func_08B43014, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 third, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 byte_t0 = a4 & 0xFFu;
    const u32 byte_t1 = a5 & 0xFFu;
    u32 flag = a7 & 0xFFu;
    Frame frame(game, 0x50u);
    put(game, frame.at(0x14u), a1);
    put(game, frame.at(0x18u), a2);
    put(game, frame.at(0x1Cu), a6);
    if (signed_of(call_virtual(game, self, 0x90u, {self}).v0) < 0) {
        return 0xFFFFFFFFu;
    }
    if (flag != 0u) flag = u8_at(game, self + 0x936u) != 0u ? 1u : 0u;
    put(game, frame.at(0x10u), self + 0x12Cu);
    const u32 kind = call_virtual(game, self, 0x90u, {self}).v0 & 0xFFFFu;
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x10u)));
    const u32 id = func_08B42204(game, self);
    if (signed_of(id) < 0) {
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
        return 0xFFFFFFFFu;
    }
    const u32 pool = self + 0xCCu;
    const u32 voice = func_08B2CB18(game, pool, 0x60u, 0x10u);
    if (voice != 0u) {
        const u32 short_id = static_cast<u32>(static_cast<s32>(static_cast<s16>(id)));
        const u32 first = word(game, frame.at(0x14u));
        const u32 second = word(game, frame.at(0x18u));
        const u32 value_t2 = word(game, frame.at(0x1Cu));
        put(game, frame.at(0u), kind);
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(4u), flag);
        put(game, frame.at(0xCu), pool);
        func_08B3E45C(game, voice, short_id, first, value_t2, second, third, byte_t0, byte_t1);
    }
    const u32 voice_id = static_cast<u32>(s16_at(game, voice));
    const u32 voice_group = static_cast<u32>(s16_at(game, voice + 0x28u));
    const u32 current = call_virtual(game, self, 0x90u, {self}).v0;
    const u32 short_current = static_cast<u32>(static_cast<s32>(static_cast<s16>(current)));
    const u32 table = self + 0x454u;
    const u32 value = word(game, frame.at(0x1Cu));
    put(game, frame.at(0u), 0xFFFFFFFFu);
    func_08B42E74(game, self, voice_id, voice_group, short_current, 0u, 0u, value, flag);
    const u32 node = func_08B2CB18(game, pool, 0xCu, 0x10u);
    if (node != 0u) {
        put(game, node, voice);
        put(game, node + 4u, 0u);
        put(game, node + 8u, 0u);
    }

    s32 slot = -1;
    const u32 capacity = word(game, table + 0x480u);
    if (capacity != 0u) {
        // An id that already has a node is left as it is.
        for (u32 index = 0u; index != capacity; ++index) {
            if (u8_at(game, table + 0x400u + index) == 0u || word(game, table + 0x200u + index * 4u) != id) continue;
            if (signed_of(index) >= 0 && word(game, table + index * 4u) != 0u) {
                gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
                return id;
            }
            break;
        }
        // Take the first free slot.
        for (u32 index = 0u; index != capacity; ++index) {
            if (u8_at(game, table + 0x400u + index) == 0u) {
                slot = signed_of(index);
                put8(game, table + 0x400u + index, 1u);
                break;
            }
        }
    }

    const u32 offset = static_cast<u32>(slot) * 4u;
    const u32 used = word(game, table + 0x484u);
    put(game, table + offset + 0x200u, id);
    put(game, table + 0x484u, used + 1u);
    put(game, table + offset, node);
    put(game, node + 4u, 0u);

    // Link with the nearest node below the slot.
    if (slot > 0) {
        const s32 count = s32_at(game, table + 0x480u);
        for (s32 index = slot - 1; index >= 0; --index) {
            if (index >= count || u8_at(game, table + 0x400u + static_cast<u32>(index)) == 0u) continue;
            const u32 entry = word(game, table + static_cast<u32>(index) * 4u);
            if (entry != 0u) {
                put(game, entry + 8u, node);
                put(game, node + 4u, entry);
                break;
            }
        }
    }

    // Link with the nearest node above the slot.
    s32 index = slot + 1;
    put(game, node + 8u, 0u);
    if (static_cast<u32>(index) < 0x80u) {
        const s32 count = s32_at(game, table + 0x480u);
        for (; index != 0x80; ++index) {
            if (index >= count || index < 0 || u8_at(game, table + 0x400u + static_cast<u32>(index)) == 0u) continue;
            const u32 entry = word(game, table + static_cast<u32>(index) * 4u);
            if (entry != 0u) {
                put(game, entry + 4u, node);
                put(game, node + 8u, entry);
                break;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
    return id;
}

// Under the lock self + 0x12C, finds the used slot of the table self + 0x454 with the id a1 (short) and its record. A record
// whose half +0x16 is zero and differs from virtual +0x90 is updated or reported. Returns that half sign-extended, or -1.
GT_FUNCTION(0x08B44528u, func_08B44528, Word, (Game &game, u32 self, u32 a1)) {
    const u32 id = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    Frame frame(game, 0x30u);
    const u32 lock = self + 0x12Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 table = self + 0x454u;
    const u32 count = word(game, table + 0x480u);
    u32 slot = 0u;
    bool found = false;
    for (u32 index = 0u; index != count; ++index) {
        if (u8_at(game, table + 0x400u + index) != 0u && word(game, table + 0x200u + index * 4u) == id) {
            slot = index;
            found = signed_of(index) >= 0;
            break;
        }
    }
    const u32 entry = found ? word(game, table + slot * 4u) : 0u;
    const u32 record = entry != 0u ? word(game, entry) : 0u;
    if (record == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0xFFFFFFFFu;
    }
    const s32 stored = s16_at(game, record + 0x16u);
    const u32 current = call_virtual(game, self, 0x90u, {self, slot, count, table}).v0;
    if (stored != signed_of(current) && u16_at(game, record + 0x16u) == 0u) {
        if (call_virtual(game, self, 0xA0u, {self}).v0 == 0u) {
            put(game, frame.at(8u), 0u);
            put(game, frame.at(0u), 0u);
            put16(game, frame.at(8u), id);
            put(game, frame.at(4u), 0u);
            func_08B429D0(game, self, 7u, frame.at(0u), 0xCu, 1u);
        } else {
            const u32 answer = call_virtual(game, self, 0x90u, {self}).v0;
            const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(answer)));
            put16(game, record + 0x16u, value);
            func_08B43554(game, self, id, value);
        }
    }
    const u32 result = static_cast<u32>(s16_at(game, record + 0x16u));
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// a0 = self, a1 = id (low halfword): when self + 0x38 is empty, 0x08B3FA98(buffer), virtual +0x54(self, id, buffer, 1)
// and, if that answer is not negative, virtual +0x80(self, answer) stored at +0x38. Returns 1 when a handle was stored, else 0.
GT_FUNCTION(0x08B48308u, func_08B48308, Word, (Game &game, u32 self, u32 a1)) {
    const u32 id = a1 & 0xFFFFu;
    Frame frame(game, 0x30u);
    if (word(game, self + 0x38u) == 0u) {
        func_08B3FA98(game, frame.at(0u));
        const u32 status = call_virtual(game, self, 0x54u, {self, id, frame.at(0u), 1u}).v0;
        if (signed_of(status) >= 0) {
            const u32 handle = call_virtual(game, self, 0x80u, {self, status}).v0;
            if (handle != 0u) {
                put(game, self + 0x38u, handle);
                return 1u;
            }
        }
    }
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08B3A5E8u, gt::game::st_08B3A5E8_r183::func_08B3A5E8, gt::ReturnKind::Word);
