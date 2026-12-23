// Structured rewrites of functions from 08B108C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B108C8 {

using namespace gt::game::structured;

// Hands the object at owner+0x54 (owner = a1) on to 0x08B0C3DC, or, when there is none, sets the owner's state at +0xA8 to 2.
void func_08B108C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 object = word(rt, owner + 0x54u);
    give(ctx, object);
    if (object != 0u) {
        tail_call(ctx, 0x08B0C3DCu, {object, owner});
        return;
    }
    put(rt, owner + 0xA8u, 2u);
    give(ctx, 2u);
}

// Calls 0x08B1171C with (0, 0xFFFF).
void func_08B1179C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1171Cu, {0u, 0xFFFFu});
}

// Calls 0x08B1171C with (1, 0xFFFF).
void func_08B117A8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1171Cu, {1u, 0xFFFFu});
}

// Turns an error code (a0) into a result number: 3 for 0x80A00032, 0 for no error, 2 for anything else.
void func_08B120BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 error = argument(ctx, 0);
    if (error == 0x80A00032u) {
        give(ctx, 3u);
    } else {
        give(ctx, error == 0u ? 0u : 2u);
    }
}

// Calls 0x08B12490 with (0, 0xFFFF).
void func_08B12564(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B12490u, {0u, 0xFFFFu});
}

// Calls 0x08B12490 with (1, 0xFFFF).
void func_08B12570(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B12490u, {1u, 0xFFFFu});
}

// Puts value + 1 (value = a0) in a local that 0x08B12268 gets by address, and returns that local plus the call's result.
void func_08B1257C(Runtime &rt, AllegrexContext &ctx) {
    const u32 next = argument(ctx, 0) + 1u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), next);
    give(ctx, next);
    const u32 result = call(rt, ctx, 0x08B12268u, {frame.at(0u)});
    give(ctx, word(rt, frame.at(0u)) + result);
}

// For count (a2) > 0 refills the record at source+0x10 (source = a1) through 0x08B11F8C of self (a0). A negative count,
// or a negative result of that call, goes on to 0x08B1297C(self, source).
void func_08B129F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x20u);
        if (signed_of(count) > 0) {
            const u32 record = word(rt, source + 0x10u);
            const u32 block = word(rt, record);
            if (signed_of(block) >= 0) call(rt, ctx, 0x08B33A24u, {block});
            const s32 flags = s32_at(rt, record + 0x10u);
            u32 length = word(rt, record + 4u);
            give(ctx, static_cast<u32>(flags));
            if (flags < 0) {
                const u32 cut = word(rt, self + 0x254u);
                give(ctx, cut);
                length -= cut;
                put(rt, record + 4u, length);
            }
            const u32 extra = word(rt, record + 8u);
            put(rt, record + 0x10u, count);
            const u32 result = call(rt, ctx, 0x08B11F8Cu, {self, self + 0x12Cu, length + extra});
            put(rt, record, result);
            if (signed_of(result) >= 0) return;
        } else if (count == 0u) {
            return;
        }
    }
    tail_call(ctx, 0x08B1297Cu, {self, source});
}

// Gives object (a2, or a new one from 0x08B17B84) its owner self (a0) at +0x38, attaches to it a buffer named from
// name (a1), and registers it with self. Returns the object, or 0 when none could be made.
void func_08B13278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (object == 0u) {
        object = call(rt, ctx, 0x08B17B84u, {object});
        if (object == 0u) {
            give(ctx, object);
            return;
        }
    } else {
        call(rt, ctx, 0x08B17A20u, {object});
    }
    put(rt, object + 0x38u, self);
    const u32 size = call(rt, ctx, guest::strlen, {name}) + 2u;
    const u32 buffer = call(rt, ctx, 0x08B17A88u, {size});
    call(rt, ctx, 0x08B17AE4u, {object, buffer});
    const u32 text = call(rt, ctx, 0x08B17A98u, {buffer});
    put(rt, frame.at(0u), text);
    put(rt, frame.at(4u), size);
    put(rt, frame.at(8u), 0u);
    put8(rt, text, 0u);
    const u32 found = call(rt, ctx, 0x08B237D8u, {word(rt, self + 0x1ACu), name});
    call(rt, ctx, 0x08B23928u, {frame.at(0u), found});
    call(rt, ctx, 0x08B17AA8u, {buffer});
    call(rt, ctx, 0x08B10BB4u, {self, object});
    give(ctx, object);
}

// Writes the save of self (a0): copies the file named at self+0xAC to storage in 0x20000-byte chunks, then the 0x40-byte
// key block. The outcome is left at self+0x278; returns 1 when it is 0 after the key block, else 0.
void func_08B14188(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 save = call(rt, ctx, 0x08B1D7F0u, {0x08CB4BA0u, 0u});
    call(rt, ctx, 0x08C7B218u, {save});
    const u32 busy = call(rt, ctx, 0x08C7B210u, {save});
    if (busy != 0u) {
        put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {busy}));
        give(ctx, 0u);
        return;
    }
    u64 remaining = call_wide(rt, ctx, 0x08B1212Cu, {self});
    const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x40u, 0x20000u});
    const u32 sector_bytes = call(rt, ctx, 0x08B3412Cu);
    const u32 file = call(rt, ctx, 0x08B33C0Cu, {self + 0xACu, 0x4001u, 0u});
    if (signed_of(file) < 0) {
        put(rt, self + 0x278u, 2u);
    } else {
        const u64 position = call_wide(rt, ctx, 0x08B33B30u, {file, 0u, word(rt, self + 0x254u), 0u, 0u});
        if (word(rt, self + 0x254u) != static_cast<u32>(position) || static_cast<u32>(position >> 32) != 0u) {
            put(rt, self + 0x278u, 2u);
            call(rt, ctx, 0x08C7B228u);
        } else {
            u64 done = 0u;
            for (;;) {
                if (u8_at(rt, self + 0x27Cu) != 0u) {
                    put(rt, self + 0x278u, 1u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                if (call(rt, ctx, 0x08B3412Cu) != sector_bytes) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u64 chunk = remaining <= 0x20000u ? remaining : 0x20000u;
                const u32 size = static_cast<u32>(chunk);
                const u32 read = call(rt, ctx, 0x08B33D3Cu, {file, buffer, size});
                if (read != size) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 written = call(rt, ctx, 0x08C7B238u,
                                         {0x08CB4BD4u, 0u, static_cast<u32>(done), static_cast<u32>(done >> 32), buffer, size});
                remaining -= chunk;
                done += chunk;
                if (written != read) {
                    put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 copied = word(rt, self + 0x274u) + size;
                put(rt, self + 0x274u, copied);
                if (remaining == 0u) {
                    give(ctx, copied);
                    const u32 error = call(rt, ctx, 0x08C7B208u);
                    if (error != 0u) put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {error}));
                    break;
                }
            }
        }
        call(rt, ctx, 0x08B33A24u, {file});
    }
    call(rt, ctx, guest::free, {buffer});
    if (word(rt, self + 0x278u) != 0u) {
        give(ctx, 0u);
        return;
    }

    call_virtual(rt, ctx, self, 0x24u, {self});
    const u32 id_low = given(ctx), id_high = given_high(ctx);
    const u32 key_block = 0x08D47500u;
    if (call(rt, ctx, 0x08B136A8u, {key_block, 0u, id_low, id_high}) == 0u) {
        put(rt, self + 0x278u, 2u);
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B13DC8u, {0u, key_block, 0x40u});
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 byte = u8_at(rt, key_block + i);
        put8(rt, key_block + i, byte ^ key);
        key = byte;
    }
    u32 error = call(rt, ctx, 0x08C7B210u, {save, key});
    if (error == 0u) {
        const u32 written = call(rt, ctx, 0x08C7B230u, {0x08CB4BE4u, key_block, 0x40u});
        if (written != 0x40u) {
            put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
            call(rt, ctx, 0x08C7B228u);
            give(ctx, word(rt, self + 0x278u) == 0u ? 1u : 0u);
            return;
        }
        error = call(rt, ctx, 0x08C7B208u);
        if (error == 0u) {
            give(ctx, word(rt, self + 0x278u) == 0u ? 1u : 0u);
            return;
        }
    }
    const u32 outcome = call(rt, ctx, 0x08B120BCu, {error});
    put(rt, self + 0x278u, outcome);
    give(ctx, outcome == 0u ? 1u : 0u);
}

// Checks the 0x40-byte key block of object (a0): reads it back, unfolds it, and compares its CRC and fields with what
// 0x08B136A8 derives from the object's id (virtual +0x24). Returns 1 when all match, else 0.
void func_08B144F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x1D0u);
    call_virtual(rt, ctx, object, 0x24u, {object});
    const u32 id_low = given(ctx), id_high = given_high(ctx);
    if (call(rt, ctx, 0x08B136A8u, {frame.at(8u), 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 path = frame.at(0x120u);
    put(rt, frame.at(0x124u), 0x80u);
    put(rt, frame.at(0x120u), frame.at(0x12Cu));
    put(rt, frame.at(0x128u), 0u);
    put8(rt, frame.at(0x12Cu), 0u);
    const u32 save_path = call(rt, ctx, 0x08B1262Cu, {path});
    call(rt, ctx, 0x08B23A70u, {save_path, 0x08CB4BF4u});
    const u32 status = call(rt, ctx, 0x08C7A848u, {word(rt, frame.at(0x120u)), frame.at(0x48u)});
    put(rt, frame.at(0u), status);
    if (status != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 length_high = word(rt, frame.at(0x54u));
    if (signed_of(length_high) <= 0 && (length_high != 0u || word(rt, frame.at(0x50u)) < 0x40u)) {
        give(ctx, 0u);
        return;
    }
    const u32 key_path = call(rt, ctx, 0x08B1262Cu, {path});
    call(rt, ctx, 0x08B23A70u, {key_path, 0x08CB4BE4u});
    const u32 block = frame.at(0xDFu) & ~63u;
    const u32 read = call(rt, ctx, 0x08B33F44u,
                          {word(rt, frame.at(0x120u)), 0u, 0u, 0u, block, 0x40u, frame.at(0u)});
    if (s32_at(rt, frame.at(0u)) < 0 || read != 0x40u) {
        give(ctx, 0u);
        return;
    }
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        key ^= u8_at(rt, block + i);
        put8(rt, block + i, key);
    }
    call(rt, ctx, 0x08B13DC8u, {0u, block, 0x40u});
    u32 crc = 0u;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 index = u8_at(rt, block + i) ^ (crc >> 24);
        crc = word(rt, 0x08CD7EC8u + index * 4u) ^ (crc << 8);
    }
    if (crc != 0u || call(rt, ctx, guest::memcmp, {frame.at(8u), block, 0x10u}) != 0u ||
        call(rt, ctx, guest::memcmp, {frame.at(0x18u), block + 0x10u, 0x10u}) != 0u ||
        word(rt, frame.at(0x28u)) != word(rt, block + 0x20u) || word(rt, frame.at(0x2Cu)) != word(rt, block + 0x24u)) {
        give(ctx, 0u);
        return;
    }
    const u32 expected_low = word(rt, block + 0x28u);
    const u32 expected_high = word(rt, block + 0x2Cu);
    call_virtual(rt, ctx, object, 0x24u, {object});
    give(ctx, given(ctx) == expected_low && given_high(ctx) == expected_high ? 1u : 0u);
}

// Calls 0x08B154D4 with (1, 0xFFFF).
void func_08B15518(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B154D4u, {1u, 0xFFFFu});
}

} // namespace st_08B108C8
} // namespace gt::game

GT_DECOMP(0x08B108C8u, gt::game::st_08B108C8::func_08B108C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1179Cu, gt::game::st_08B108C8::func_08B1179C, gt::ReturnKind::Word);
GT_DECOMP(0x08B117A8u, gt::game::st_08B108C8::func_08B117A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B120BCu, gt::game::st_08B108C8::func_08B120BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B12564u, gt::game::st_08B108C8::func_08B12564, gt::ReturnKind::Word);
GT_DECOMP(0x08B12570u, gt::game::st_08B108C8::func_08B12570, gt::ReturnKind::Word);
GT_DECOMP(0x08B1257Cu, gt::game::st_08B108C8::func_08B1257C, gt::ReturnKind::Word);
GT_DECOMP(0x08B129F4u, gt::game::st_08B108C8::func_08B129F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B13278u, gt::game::st_08B108C8::func_08B13278, gt::ReturnKind::Word);
GT_DECOMP(0x08B14188u, gt::game::st_08B108C8::func_08B14188, gt::ReturnKind::Word);
GT_DECOMP(0x08B144F0u, gt::game::st_08B108C8::func_08B144F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B15518u, gt::game::st_08B108C8::func_08B15518, gt::ReturnKind::Word);
