// Structured rewrites of functions from 08AC7A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC7A98 {

using namespace gt::game::structured;

namespace {

// Reads the word at self + offset under the lock at self + 0x60 and gives it back.
static void read_locked_word_107(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x60u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {lock});
    const u32 value = word(rt, self + offset);
    call(rt, ctx, 0x08B34B24u, {lock});
    give(ctx, value);
}

} // namespace

// Decoder loop of an audio stream (a0 = the player) while its running byte +0x567 is set: it takes samples from the ring at
// +0x5BC (or clears a requested count) and copies them into 0x400-frame output blocks, ending each full or cut-short block.
void func_08AC7A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ring = self + 0x5BCu;
    const u32 samples = self + 0x20680u;
    const u32 lock = self + 0x8u;
    const u32 state = self + 0x578u;
    GuestFrame frame(ctx, 0x40u);
    const u32 remaining_slot = frame.at(0x4u);
    const u32 channels = word(rt, ring + 0x30u);
    u32 out = 0u;
    u32 filled = 0u;
    while (u8_at(rt, self + 0x567u) != 0u) {
        const s32 request = s32_at(rt, self + 0x5A4u);
        put(rt, remaining_slot, 0u);
        if (request > 0) {
            const u32 chunk = request < 0x801 ? static_cast<u32>(request) : 0x800u;
            put(rt, self + 0x5A4u, static_cast<u32>(request) - chunk);
            put(rt, remaining_slot, chunk);
            call(rt, ctx, guest::memset, {samples, 0u, chunk * 4u});
        } else {
            const u32 status = call(rt, ctx, 0x08AC7548u, {ring, samples, remaining_slot});
            if (status != 0u) {
                if (status == 2u) return;
                call(rt, ctx, 0x08B2E2B8u, {0x2710u});
                if (call(rt, ctx, 0x08AC7508u, {ring}) != 0u) return;
                continue;
            }
        }
        u32 total = 0u;
        while (word(rt, remaining_slot) != 0u) {
            if (out == 0u) {
                for (;;) {
                    call(rt, ctx, 0x08B34888u, {lock});
                    if (word(rt, state + 0x18u) == word(rt, state + 0xCu)) {
                        put8(rt, self + 0x594u, 1u);
                        call(rt, ctx, 0x08B34B2Cu, {lock});
                    }
                    out = word(rt, state + 0x10u) + word(rt, state + 0x4u) * word(rt, state + 0x14u);
                    call(rt, ctx, 0x08B34B24u, {lock});
                    if (u8_at(rt, self + 0x567u) == 0u || out != 0u) break;
                }
                if (u8_at(rt, self + 0x567u) == 0u) break;
            }
            const u32 remaining = word(rt, remaining_slot);
            const u32 room = 0x400u - filled;
            const u32 count = room < remaining ? room : remaining;
            call(rt, ctx, guest::memcpy, {out + filled * channels * 2u, samples + channels * total * 2u, channels * count * 2u});
            const u32 left = word(rt, remaining_slot) - count;
            filled += count;
            total += count;
            put(rt, remaining_slot, left);
            if (filled < 0x400u) {
                if (call(rt, ctx, 0x08AC7508u, {ring}) == 0u) continue;
                call(rt, ctx, guest::memset, {out + channels * filled * 2u, 0u, channels * (0x400u - filled) * 2u});
            }
            call(rt, ctx, 0x08B34888u, {lock});
            call(rt, ctx, 0x08B24A8Cu, {state, 1u});
            call(rt, ctx, 0x08B34B24u, {lock});
            out = 0u;
            filled = 0u;
        }
        if (call(rt, ctx, 0x08AC7508u, {ring}) != 0u) return;
    }
    give(ctx, 0u);  // the running byte
}

// Event handler (a0 = id, a1 = value), acting on value 0xFFFF only: id 1 registers four handlers and ends in
// 0x08AD454C; id 0 ends in 0x08B28DC4.
void func_08AC899C(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (id == 1u) {
        give(ctx, 0xFFFFu);
        if (value != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B28DCCu, {0x08CFFF6Cu, value});
            call(rt, ctx, 0x08B2EE10u, {0x08CFFF58u, 2u, 0x300u});
            call(rt, ctx, 0x08B2EE10u, {0x08CFFF44u, 2u, 0x301u});
            call(rt, ctx, 0x08B2EE10u, {0x08CFFF30u, 2u, 0x302u});
        }
        tail_call(ctx, 0x08AD454Cu, {0x08CFFE40u});
    } else if (id != 0u) {
        give(ctx, 1u);
    } else {
        give(ctx, 0xFFFFu);
        if (value == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CFFF6Cu, value});
    }
}

// For each of `count` (a3) entries of the pointer list a2: when 0x08ADC4E0 finds the entry in the source a1, adds it to
// the destination a0 as item base (t1) + i, with flags built from the three words found and the top byte t0.
void func_08AC963C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 list = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 top = argument(ctx, 4) << 24;
    const u32 base = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    for (u32 i = 0u; i != count; ++i) {
        const u32 entry = word(rt, list + i * 4u);
        if (call(rt, ctx, 0x08ADC4E0u, {source, entry, frame.at(0x0u), frame.at(0x4u), frame.at(0x8u)}) == 0u) continue;
        const u32 kind = word(rt, frame.at(0x0u));
        const u32 shifted = word(rt, frame.at(0x4u)) << 8;
        const u32 extra = word(rt, frame.at(0x8u));
        const u32 mode = kind == 0u ? 0x00020000u : kind == 2u ? 0x00010000u : 0u;
        give(ctx, shifted);
        call(rt, ctx, 0x08AD372Cu, {destination, entry, base + i, top | mode | shifted | extra});
    }
}

// Finds the record of the 64-bit key at a1 (sign extended), or creates and loads it, and links it to the owner a0.
// Gives record + 0x28, or 0 when loading fails.
void func_08AC9B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x830u);
    const u32 low = word(rt, key);
    const u32 existing = call(rt, ctx, 0x08AC99A4u, {low, static_cast<u32>(signed_of(low) >> 31)});
    if (existing != 0u) {
        give(ctx, existing + 0x28u);
        return;
    }
    const u32 new_low = word(rt, key);
    const u32 record = call(rt, ctx, 0x08AC99F4u, {new_low, static_cast<u32>(signed_of(new_low) >> 31)});
    const u32 block = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08AD5590u, {block});
    if (call(rt, ctx, 0x08AD5524u, {block, key}) == 0u) {
        if (block != 0u) call_virtual(rt, ctx, block, 4u, {block});
        call(rt, ctx, 0x08AC9240u, {record});
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08AD542Cu, {block});
    const u32 payload = word(rt, block + 0x10u);
    const u32 local = frame.at(0x4u);
    const u32 entry = call(rt, ctx, 0x08ADC988u, {payload, local});
    call(rt, ctx, 0x08AD36ACu, {record, entry});
    put(rt, frame.at(0x0u), block);
    const u32 list = record + 0x30u;
    const u32 end = word(rt, list + 4u);
    if (end == word(rt, list + 8u)) {
        call(rt, ctx, 0x08C3D12Cu, {list, end, frame.at(0x0u)});
    } else if (end == 0u) {
        put(rt, list + 4u, 4u);
    } else {
        put(rt, end, block);
        put(rt, list + 4u, word(rt, list + 4u) + 4u);
    }
    call(rt, ctx, 0x08AC963Cu, {record, payload, local, entry, 0u, 0u});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, record + 0x28u);
    put(rt, record + 0x28u, self);
    put(rt, record + 0x2Cu, record);
}

// Looks up the key a1 in the object a0 and reads its items into the list a2 (+0 buffer, +4 capacity, +8 output).
// Gives a negative error: 0x80001000 for bad arguments, 0x80001003 when the list is too small.
void func_08ACAEB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (key == 0u || call(rt, ctx, 0x08ACA4BCu, {key}) == 0u || list == 0u || word(rt, list + 4u) == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    const u32 handle_slot = frame.at(0x0u);
    const u32 count_slot = frame.at(0x4u);
    const u32 found = frame.at(0x8u);
    u32 answer = call(rt, ctx, 0x08ACA674u, {self, key, found, 0x81u});
    if (signed_of(answer) >= 0) {
        answer = call(rt, ctx, 0x08ACADA8u, {self, found, handle_slot});
        if (signed_of(answer) >= 0) {
            const u32 handle = word(rt, handle_slot);
            put(rt, count_slot, 0u);
            answer = call(rt, ctx, 0x08ACAE20u, {self, handle, count_slot});
            if (signed_of(answer) >= 0) {
                const u32 count = word(rt, count_slot);
                if (word(rt, list + 4u) < count) {
                    answer = 0x80001003u;
                } else {
                    answer = call(rt, ctx, 0x08ACA880u,
                                  {self, word(rt, handle_slot), word(rt, list), count, list + 8u});
                }
            }
        }
        const u32 handle = word(rt, handle_slot);
        if (signed_of(handle) >= 0) call(rt, ctx, 0x08C7A840u, {handle});
    }
    give(ctx, answer);
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
void func_08ACB30C(Runtime &rt, AllegrexContext &ctx) {
    read_locked_word_107(rt, ctx, 0x90u);
}

// Under the lock at +0xA8 of the object a0: waits while its byte +0xA4 is set, then runs its virtual method at +0x20.
void func_08ACBC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0xA8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {lock});
        while (u8_at(rt, self + 0xA4u) != 0u) call(rt, ctx, 0x08B34B2Cu, {lock});
        call_virtual(rt, ctx, self, 0x20u, {self});
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// When the mode at 0x08D69170 allows it and the 0x44-byte request of a0 builds, adds the 8 bytes at a1 and the value a2
// to it and submits it; gives 0 otherwise.
void func_08ACBD20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const u32 copy = frame.at(0x0u);
    const u32 request = frame.at(0xCu);
    if (call(rt, ctx, 0x08B31990u, {0x08D69170u}) == 0u && call(rt, ctx, 0x08B327ACu, {0x08D69170u, 2u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08ACB910u, {self, request}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(0x3Cu), 5u);
    put(rt, frame.at(0x8u), 0u);
    put(rt, copy, 0u);
    put(rt, frame.at(0x4u), 0u);
    give(ctx, 5u);
    if (data != 0u) call(rt, ctx, 0x08B7C830u, {copy, data, 8u});
    put(rt, frame.at(0x8u), extra);
    put(rt, frame.at(0x40u), copy);
    call(rt, ctx, 0x08ACBC78u, {self, request});
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
void func_08ACC458(Runtime &rt, AllegrexContext &ctx) {
    read_locked_word_107(rt, ctx, 0x90u);
}

// Under the lock at +0x60 of the object a0, sets up its request block at +0x98 (mode a1, values a2 and a3, and for mode 1
// the 0x200 bytes at t0) and starts it through the virtual method at +0x1C.
void func_08ACC704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    const u32 lock = self + 0x60u;
    const u32 block = self + 0x98u;
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x08B34888u, {lock});
        call(rt, ctx, 0x08ACC640u, {self});
        put(rt, self + 0x94u, 0xFFFFFFFFu);
        put(rt, self + 0x90u, 0u);
        // A 13-way jump table in the original: 0, 1, 1, 2, ... 0xB.
        const u32 setting = word(rt, 0x08D69524u);
        u32 selected = 0u;
        if (setting < 0xDu) selected = setting < 2u ? setting : setting - 1u;
        put(rt, block + 0x4u, selected);
        give(ctx, selected);
        call(rt, ctx, 0x08B2ED74u, {9u, block + 0x8u});
        put(rt, block, 0x2C4u);
        put(rt, block + 0xCu, call(rt, ctx, 0x08B2E314u, {5u, 1u}));
        put(rt, block + 0x10u, call(rt, ctx, 0x08B2E314u, {1u, 2u}));
        put(rt, block + 0x14u, call(rt, ctx, 0x08B2E314u, {1u, 1u}));
        put(rt, block + 0x18u, call(rt, ctx, 0x08B2E314u, {6u, 0u}));
        put(rt, block + 0x23Cu, third);
        put(rt, block + 0x38u, fourth);
        put(rt, block + 0x34u, mode);
        if (mode == 1u) {
            call(rt, ctx, 0x08B7C830u, {block + 0x3Cu, source, 0x200u});
            put8(rt, block + 0x23Bu, 0u);
        }
        put8(rt, block + 0x284u, 0u);
        put(rt, block + 0x240u, 0u);
        put8(rt, block + 0x244u, 0u);
        call_virtual(rt, ctx, self, 0x1Cu, {self});
        put8(rt, self + 0x8Cu, 1u);
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Gives the word at +0x94 of the object a0, read under its lock at +0x60.
void func_08ACC8F0(Runtime &rt, AllegrexContext &ctx) {
    read_locked_word_107(rt, ctx, 0x94u);
}

// Picks an entry in row a1 (236 bytes each) of the object a0: the first whose +0xC is not below a2 (only when a3 is 0),
// else the last one; ages the use counters at +0x10 on the way and calls 0x08B24A60 with the first used index.
void func_08ACCFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 row_index = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 flag = argument(ctx, 3);
    const u32 row = self + 236u * row_index;
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, row + 0x41Du) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 lock = row + 0x334u;
    const u32 list = word(rt, lock + 0xACu);
    call(rt, ctx, 0x08B34888u, {lock});
    const u32 count = word(rt, list + 0xCu);
    u32 found = 0u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 entry = call(rt, ctx, 0x08B24AB8u, {list, i});
            if (flag == 0u && word(rt, entry + 0xCu) >= limit) {
                found = entry;
                put(rt, entry + 0x10u, 1u);
                break;
            }
            const u32 uses = word(rt, entry + 0x10u);
            if (uses != 0u) {
                const u32 aged = uses + 1u;
                put(rt, entry + 0x10u, aged);
                if (signed_of(aged) >= 4) put(rt, entry + 0x10u, 0u);
            }
        }
        if (found == 0u) {
            found = call(rt, ctx, 0x08B24AB8u, {list, count - 1u});
            put(rt, found + 0x10u, 1u);
        }
        u32 first_used = 0u;
        do {
            const u32 entry = call(rt, ctx, 0x08B24AB8u, {list, first_used});
            if (word(rt, entry + 0x10u) != 0u) break;
            ++first_used;
        } while (first_used < count);
        if (first_used != 0u) {
            call(rt, ctx, 0x08B24A60u, {list, first_used});
            call(rt, ctx, 0x08B34C1Cu, {lock});
        }
    }
    call(rt, ctx, 0x08B34B24u, {lock});
    give(ctx, found);
}

} // namespace st_08AC7A98
} // namespace gt::game

GT_DECOMP(0x08AC7A98u, gt::game::st_08AC7A98::func_08AC7A98, gt::ReturnKind::Word);
GT_DECOMP(0x08AC899Cu, gt::game::st_08AC7A98::func_08AC899C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC963Cu, gt::game::st_08AC7A98::func_08AC963C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC9B54u, gt::game::st_08AC7A98::func_08AC9B54, gt::ReturnKind::Word);
GT_DECOMP(0x08ACAEB0u, gt::game::st_08AC7A98::func_08ACAEB0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB30Cu, gt::game::st_08AC7A98::func_08ACB30C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBC10u, gt::game::st_08AC7A98::func_08ACBC10, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBD20u, gt::game::st_08AC7A98::func_08ACBD20, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC458u, gt::game::st_08AC7A98::func_08ACC458, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC704u, gt::game::st_08AC7A98::func_08ACC704, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC8F0u, gt::game::st_08AC7A98::func_08ACC8F0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACCFF8u, gt::game::st_08AC7A98::func_08ACCFF8, gt::ReturnKind::Word);
