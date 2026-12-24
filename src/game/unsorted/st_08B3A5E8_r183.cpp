// Structured rewrites of functions from 08B3A5E8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Manager dispatch for self with a1..a3, flags t0/t1 and the excluded id t2:t3: virtual +0xA4 and +0xA0 decide between
// stopping, 0x08B429D0, or a walk of the entry list at self + 0x8DC that counts 0x08B40950's answers. Returns 0 or 1.
void func_08B42A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 command = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    const u32 forward_word = argument(ctx, 4);
    const u32 forward = forward_word & 0xFFu;
    const u32 option = argument(ctx, 5) & 0xFFu;
    const u32 id_low = argument(ctx, 6);
    const u32 id_high = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0xCu), option);
    if (call_virtual(rt, ctx, self, 0xA4u, {self, command, data, extra, forward_word, option}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 data_byte = u8_at(rt, data);
    const u32 handled = call_virtual(rt, ctx, self, 0xA0u, {self});
    if (handled != 0u) {
        put8(rt, data, 0u);
    } else if (data_byte != 0u) {
        if (forward != 0u) {
            const u32 holder = word(rt, self + 0xB0u);
            call_virtual(rt, ctx, holder, 0x98u, {holder, command, data, extra});
        }
        call(rt, ctx, 0x08B429D0u, {self, command, data, extra, 1u});
        return;
    }
    const u32 done_count = frame.at(0u);
    const u32 refused_count = frame.at(4u);
    put(rt, frame.at(8u), self + 0x12Cu);
    put(rt, refused_count, 0u);
    put(rt, done_count, 0u);
    const u32 wanted_type = call_virtual(rt, ctx, self, 0x90u, {self});
    call(rt, ctx, guest::heap_lock, {word(rt, frame.at(8u))});
    u32 node = call(rt, ctx, 0x08B3F360u, {self + 0x8DCu});
    if (node != 0u) {
        put(rt, done_count, 0u);
        put(rt, refused_count, 0u);
    }
    for (; node != 0u; node = word(rt, node + 8u)) {
        const u32 entry = word(rt, node);
        if (word(rt, entry + 0x38u) == id_low && word(rt, entry + 0x3Cu) == id_high) continue;
        if (wanted_type == u16_at(rt, entry)) {
            if (forward != 0u) {
                const u32 holder = word(rt, self + 0xB0u);
                put(rt, done_count, word(rt, done_count) + 1u);
                call_virtual(rt, ctx, holder, 0x98u, {holder, command, data, extra});
            }
            continue;
        }
        if (word(rt, self + 0x944u) == 0u && word(rt, entry + 0x28u) != 4u) continue;
        if (u8_at(rt, entry + 5u) == 0u &&
            (command == 0x4E27u || command == 6u || command == 0x4E28u || command == 0x4E29u || command == 7u ||
             command == 0x2715u || command == 0x4E2Au)) {
            continue;
        }
        if (call(rt, ctx, 0x08B40950u, {self, entry, command, data, extra, word(rt, frame.at(0xCu))}) != 0u) {
            put(rt, done_count, word(rt, done_count) + 1u);
        } else {
            put(rt, refused_count, word(rt, refused_count) + 1u);
        }
    }
    call(rt, ctx, guest::heap_unlock, {word(rt, frame.at(8u))});
    if (word(rt, refused_count) != 0u) {
        give(ctx, 0u);
    } else if (s32_at(rt, done_count) > 0) {
        give(ctx, 1u);
    } else {
        give(ctx, (id_low | id_high) == 0u ? 0u : 1u);
    }
}

// Creates a voice for this = a0: a1, a2, a3, t2 are init words, t0, t1 init bytes, t3 a flag. Initialises the voice, registers it
// and puts a 0xC-byte node {voice, previous, next} for its id into the table at this + 0x454. Returns the id, or -1.
void func_08B43014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 third = argument(ctx, 3);
    const u32 byte_t0 = argument(ctx, 4) & 0xFFu;
    const u32 byte_t1 = argument(ctx, 5) & 0xFFu;
    u32 flag = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x14u), argument(ctx, 1));
    put(rt, frame.at(0x18u), argument(ctx, 2));
    put(rt, frame.at(0x1Cu), argument(ctx, 6));
    if (signed_of(call_virtual(rt, ctx, self, 0x90u, {self})) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (flag != 0u) flag = u8_at(rt, self + 0x936u) != 0u ? 1u : 0u;
    put(rt, frame.at(0x10u), self + 0x12Cu);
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
        const u32 first = word(rt, frame.at(0x14u));
        const u32 second = word(rt, frame.at(0x18u));
        const u32 value_t2 = word(rt, frame.at(0x1Cu));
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
    const u32 value = word(rt, frame.at(0x1Cu));
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08B42E74u, {self, voice_id, voice_group, short_current, 0u, 0u, value, flag});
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

// Under the lock self + 0x12C, finds the used slot of the table self + 0x454 with the id a1 (short) and its record. A record
// whose half +0x16 is zero and differs from virtual +0x90 is updated or reported. Returns that half sign-extended, or -1.
void func_08B44528(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 id = static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = self + 0x12Cu;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 table = self + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    u32 slot = 0u;
    bool found = false;
    for (u32 index = 0u; index != count; ++index) {
        if (u8_at(rt, table + 0x400u + index) != 0u && word(rt, table + 0x200u + index * 4u) == id) {
            slot = index;
            found = signed_of(index) >= 0;
            break;
        }
    }
    const u32 entry = found ? word(rt, table + slot * 4u) : 0u;
    const u32 record = entry != 0u ? word(rt, entry) : 0u;
    if (record == 0u) {
        call(rt, ctx, guest::heap_unlock, {lock});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const s32 stored = s16_at(rt, record + 0x16u);
    const u32 current = call_virtual(rt, ctx, self, 0x90u, {self, slot, count, table});
    if (stored != signed_of(current) && u16_at(rt, record + 0x16u) == 0u) {
        if (call_virtual(rt, ctx, self, 0xA0u, {self}) == 0u) {
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0u), 0u);
            put16(rt, frame.at(8u), id);
            put(rt, frame.at(4u), 0u);
            call(rt, ctx, 0x08B429D0u, {self, 7u, frame.at(0u), 0xCu, 1u});
        } else {
            const u32 answer = call_virtual(rt, ctx, self, 0x90u, {self});
            const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(answer)));
            put16(rt, record + 0x16u, value);
            call(rt, ctx, 0x08B43554u, {self, id, value});
        }
    }
    const u32 result = static_cast<u32>(s16_at(rt, record + 0x16u));
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// a0 = self, a1 = id (low halfword): when self + 0x38 is empty, 0x08B3FA98(buffer), virtual +0x54(self, id, buffer, 1)
// and, if that answer is not negative, virtual +0x80(self, answer) stored at +0x38. Returns 1 when a handle was stored, else 0.
void func_08B48308(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 id = argument(ctx, 1) & 0xFFFFu;
    GuestFrame frame(ctx, 0x30u);
    if (word(rt, self + 0x38u) == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08B3FA98u, {frame.at(0u)});
        const u32 status = call_virtual(rt, ctx, self, 0x54u, {self, id, frame.at(0u), 1u});
        if (signed_of(status) >= 0) {
            const u32 handle = call_virtual(rt, ctx, self, 0x80u, {self, status});
            if (handle != 0u) {
                put(rt, self + 0x38u, handle);
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

} // namespace st_08B3A5E8_r183
} // namespace gt::game

GT_DECOMP(0x08B3A5E8u, gt::game::st_08B3A5E8_r183::func_08B3A5E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B42A90u, gt::game::st_08B3A5E8_r183::func_08B42A90, gt::ReturnKind::Word);
GT_DECOMP(0x08B43014u, gt::game::st_08B3A5E8_r183::func_08B43014, gt::ReturnKind::Word);
GT_DECOMP(0x08B44528u, gt::game::st_08B3A5E8_r183::func_08B44528, gt::ReturnKind::Word);
GT_DECOMP(0x08B48308u, gt::game::st_08B3A5E8_r183::func_08B48308, gt::ReturnKind::Word);
