// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AE41C {

using namespace gt::game::structured;

// Looks the key a2 up in the map of the container a1 (under its lock) and copies the entry's {value, counted pointer} into the
// pair a0, adding a use; a missing or dead entry gives {0, 0}. Returns a0.
void func_088B0638(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 0);
    const u32 container = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = container + 0x20u;
    const u32 key_slot = frame.at(0x4u);
    call(rt, ctx, 0x08B34888u, {lock});
    call(rt, ctx, 0x08B93CD8u, {key_slot, key, frame.at(0x1u)});
    const u32 node = call(rt, ctx, 0x08BAED18u, {container + 8u, key_slot});

    u32 counted = 0u;
    bool alive = false;
    if (container + 0xCu != node) {
        counted = word(rt, node + 0x18u);
        alive = counted != 0u && word(rt, counted + 4u) != 0u;
    }
    if (alive) {
        put(rt, pair + 4u, counted);
        // read again: the store above may overlap the count
        if (word(rt, counted + 4u) != 0u) count_up(rt, ctx, counted + 4u);
        put(rt, pair, word(rt, node + 0x14u));
    } else {
        put(rt, pair, 0u);
        put(rt, pair + 4u, 0u);
    }

    const u32 data = word(rt, key_slot);
    const u32 holder = data - 0xCu;
    if (holder != 0x08D75298u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(references) <= 0) call(rt, ctx, 0x08B93554u, {holder, frame.at(0x0u)});
    }
    call(rt, ctx, 0x08B34B24u, {lock});
    give(ctx, pair);
}

// For an active object (a0: +8 set, byte +0x328 set), runs element number 0x088B16A4(a1) of the table at +0x2CC with the count a2
// and the scale f12; returns that result times 3.6 as an integer, or 0 when there is nothing to run.
void func_088B17A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);
    if (word(rt, object + 8u) == 0u || u8_at(rt, object + 0x328u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 matrix = object + 0x10u;
    const u32 index = call(rt, ctx, 0x088B16A4u, {source});
    const u32 element = word(rt, object + index * 4u + 0x2CCu);
    if (element == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 request = frame.at(0x0u);
    const u32 result = frame.at(0x10u);
    put(rt, request + 0xCu, 0xFFFFFFFFu);
    put(rt, request, count);
    put(rt, request + 0x4u, 0u);
    put(rt, request + 0x8u, 0u);
    call(rt, ctx, 0x088BB44Cu, {result, element, request, matrix, index});
    const float speed = call_float(rt, ctx, 0x088BDA50u, {word(rt, object + 8u), result, matrix, request}, {scale});
    give(ctx, static_cast<u32>(gt::trunc_word(psp_mul(speed, float_of(0x40666666u)))));
}

// Loads two settings of the object a0 from the source a1: the bytes at +0x329 and +0x32A, the 64-bit word at +0x308 and the
// block at +0x310.
void func_088B1A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 reader = frame.at(0x0u);
    const u32 value = frame.at(0x8u);
    put(rt, reader, source);
    call(rt, ctx, 0x08BB0EA4u, {reader, object + 0x329u});
    call(rt, ctx, 0x08BB0ED0u, {reader, value});
    const u32 low = word(rt, value);
    const u32 high = word(rt, value + 4u);
    put(rt, object + 0x308u, low);
    put(rt, object + 0x30Cu, high);
    give(ctx, low);
    call(rt, ctx, 0x088B4178u, {object + 0x310u, reader});
    call(rt, ctx, 0x08BB0EFCu, {reader, object + 0x32Au});
}

// Saves the settings of the object a0 into the buffer a1: clears it, then writes the byte +0x329, the 64-bit word +0x308, the
// block +0x310 and the byte +0x32A.
void func_088B1C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 size = call(rt, ctx, 0x088B1888u, {word(rt, object + 0x2E0u)});
    call(rt, ctx, guest::memset, {buffer, 0u, size});
    const u32 writer = frame.at(0x0u);
    const u32 value = frame.at(0x8u);
    put(rt, writer, buffer);
    call(rt, ctx, 0x08BB0E20u, {writer, object + 0x329u});
    const u32 high = word(rt, object + 0x30Cu);
    const u32 low = word(rt, object + 0x308u);
    put(rt, value + 4u, high);
    put(rt, value, low);
    give(ctx, low);
    call(rt, ctx, 0x08BB0E4Cu, {writer, value});
    call(rt, ctx, 0x088B3D38u, {object + 0x310u, writer});
    call(rt, ctx, 0x08BB0E78u, {writer, object + 0x32Au});
}

// Init of the object a0 with the parent a1 from the source record a2: its owner, table of four elements, 64-bit seed, block +0x310
// (filled through three iterators over the 0x400-byte records at +0x2DC) and the flag bytes +0x328..+0x32A.
void func_088B1F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 parent = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xC0u);

    const u32 entry = word(rt, source);
    put(rt, object + 8u, entry);
    const bool accepted = entry != 0u && call_virtual(rt, ctx, entry, 8u, {entry}) != 0u;
    put8(rt, object + 0x328u, accepted ? 1u : 0u);
    put8(rt, object + 0x329u, 2u);

    put(rt, object + 0xCu, word(rt, source + 4u));
    give(ctx, 2u);
    const u32 made = call(rt, ctx, 0x088BA61Cu);
    call(rt, ctx, 0x088BADB4u, {object + 0x10u, made, 1u});
    for (u32 i = 0u; i != 4u; ++i) put(rt, object + 0x2CCu + i * 4u, word(rt, source + 0x14u + i * 4u));

    const u32 first_value = word(rt, source + 0xCu);
    const u32 old_low = word(rt, object + 0x300u);
    const u32 old_high = word(rt, object + 0x304u);
    put(rt, object + 0x2F8u, first_value);
    const u32 packed = word(rt, source + 0x10u);
    u32 seed_low = (packed << 16) | 0x330Eu;
    u32 seed_high = packed >> 16;
    put(rt, object + 0x2FCu, packed);
    if ((old_low | old_high) != 0u) {
        const u64 joined = call_wide(rt, ctx, 0x08B708C4u, {seed_low, seed_high, old_low, old_high});
        seed_low = static_cast<u32>(joined);
        seed_high = static_cast<u32>(joined >> 32);
    }
    put(rt, object + 0x308u, seed_low);
    put(rt, object + 0x30Cu, seed_high);

    // Each iterator is {table, 0, owner, three result words}.
    u32 count = word(rt, object + 0x2E0u);
    u32 begin = word(rt, object + 0x2DCu);
    put(rt, frame.at(0x30u), 0x088B448Cu);
    put(rt, frame.at(0x38u), parent);
    put(rt, frame.at(0x68u), parent);
    put(rt, frame.at(0x60u), 0x088B448Cu);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x34u), 0u);
    call(rt, ctx, 0x08BB0F28u, {frame.at(0x70u), begin, begin + (count << 10), frame.at(0x30u)});

    count = word(rt, object + 0x2E0u);
    begin = word(rt, object + 0x2DCu);
    const u32 element = word(rt, object + 8u);
    for (u32 i = 0u; i != 3u; ++i) put(rt, frame.at(0x3Cu) + i * 4u, word(rt, frame.at(0x70u) + i * 4u));
    put(rt, frame.at(0x18u), 0x088B4494u);
    put(rt, frame.at(0x20u), element);
    put(rt, frame.at(0x5Cu), element);
    put(rt, frame.at(0x54u), 0x088B4494u);
    put(rt, frame.at(0x58u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    call(rt, ctx, 0x08BB0FF0u,
         {frame.at(0x80u), begin, begin + (count << 10), frame.at(0x18u), 0x088B4494u, element});

    count = word(rt, object + 0x2E0u);
    begin = word(rt, object + 0x2DCu);
    const u32 owner = word(rt, object + 0xCu);
    for (u32 i = 0u; i != 3u; ++i) put(rt, frame.at(0x24u) + i * 4u, word(rt, frame.at(0x80u) + i * 4u));
    put(rt, frame.at(0x0u), 0x088B449Cu);
    put(rt, frame.at(0x8u), owner);
    put(rt, frame.at(0x50u), owner);
    put(rt, frame.at(0x48u), 0x088B449Cu);
    put(rt, frame.at(0x4Cu), 0u);
    put(rt, frame.at(0x4u), 0u);
    call(rt, ctx, 0x08BB10B8u, {frame.at(0x90u), begin, begin + (count << 10), frame.at(0x0u), 0x088B449Cu, owner});

    for (u32 i = 0u; i != 3u; ++i) put(rt, frame.at(0xCu) + i * 4u, word(rt, frame.at(0x90u) + i * 4u));
    give(ctx, word(rt, frame.at(0x98u)));
    call(rt, ctx, 0x088B4100u, {object + 0x310u});
    put8(rt, object + 0x32Au, 0u);
    const u32 source_value = word(rt, source + 8u);
    put8(rt, object + 0x32Au, call(rt, ctx, 0x088B1C94u, {word(rt, object + 8u), source_value}));
}

// Redraws the text object a0: retires every plain ASCII character record, links each character with every later equal one, then
// draws the plain ASCII records again. Returns 0.
void func_088B243C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = object + 0x310u;
    call(rt, ctx, 0x088B3DE8u, {text, object});
    u32 length = u16_at(rt, text + 0x10u);
    u32 records = word(rt, object + 0x2DCu);

    u32 record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (s8_at(rt, word(rt, text) + i) >= 0) {
            call(rt, ctx, 0x088B4740u, {record, length});
            length = u16_at(rt, text + 0x10u);
        }
    }

    const u32 total = length;
    records = word(rt, object + 0x2DCu);
    if (total != 0u && total - 1u != 0u) {
        const u32 last = total - 1u;
        for (u32 i = 0u; i < last; ++i) {
            if (s8_at(rt, word(rt, text) + i) < 0) continue;
            const u32 start = records + i * 0x400u;
            for (u32 j = i + 1u; j != total; ++j) {
                const u32 characters = word(rt, text);
                const s32 wanted = s8_at(rt, characters + i);
                const s32 found = s8_at(rt, characters + j);
                if (wanted == found) {
                    call(rt, ctx, 0x088B476Cu,
                         {start, records + j * 0x400u, static_cast<u32>(found), static_cast<u32>(wanted)});
                }
            }
        }
        records = word(rt, object + 0x2DCu);
        length = u16_at(rt, text + 0x10u);
    }

    record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (s8_at(rt, word(rt, text) + i) >= 0) {
            call(rt, ctx, 0x088B45BCu, {record, length});
            length = u16_at(rt, text + 0x10u);
        }
    }
    give(ctx, 0u);
}

// When the object a0 is pending (byte +0x328): starts a timing with 0x08BB0C98, redraws the text with the scale its element's
// virtual +0x14 answers, and times again. Returns the last 0x08BB0C98 result, or 0.
void func_088B260C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (u8_at(rt, object + 0x328u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 first_x = word(rt, object + 0x2E4u);
    const u32 first_y = word(rt, object + 0x2ECu);
    put(rt, frame.at(0x10u), 0x088B46A8u);
    put(rt, frame.at(0x14u), 0u);
    const u64 before = call_wide(rt, ctx, 0x08BB0C98u, {first_x, first_y, frame.at(0x10u)});
    put(rt, frame.at(0x18u), static_cast<u32>(before));
    put(rt, frame.at(0x1Cu), static_cast<u32>(before >> 32));
    put(rt, frame.at(0x20u), static_cast<u32>(before));
    put(rt, frame.at(0x24u), static_cast<u32>(before >> 32));

    const u32 element = word(rt, object + 8u);
    const u32 method = word(rt, word(rt, element) + 0x14u);
    const float scale = call_float(rt, ctx, method, {element, element});
    call(rt, ctx, 0x088B243Cu, {object}, {scale});

    const u32 second_y = word(rt, object + 0x2ECu);
    const u32 second_x = word(rt, object + 0x2E4u);
    put(rt, frame.at(0x0u), 0x088B4640u);
    put(rt, frame.at(0x4u), 0u);
    const u64 after = call_wide(rt, ctx, 0x08BB0C98u, {second_x, second_y, frame.at(0x0u)});
    put(rt, frame.at(0x8u), static_cast<u32>(after));
    put(rt, frame.at(0xCu), static_cast<u32>(after >> 32));
    put(rt, frame.at(0x20u), static_cast<u32>(after));
    put(rt, frame.at(0x24u), static_cast<u32>(after >> 32));
}

// Destructor of the object a0: frees its four buffers, destroys the array of 0x400-byte elements at +0x2DC from the last to the
// first (element count in the word before it), destroys the base at +4 and leaves the base vtable.
void func_088B32FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 buffer = word(rt, object + 0x318u);
    put(rt, object, 0x08CC30A0u);
    put(rt, object + 4u, 0x08CC30B8u);
    if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
    put(rt, object + 0x31Cu, 0u);

    buffer = word(rt, object + 0x310u);
    put(rt, object + 0x318u, 0u);
    if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
    put(rt, object + 0x314u, 0u);

    buffer = word(rt, object + 0x2F0u);
    put(rt, object + 0x310u, 0u);
    if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
    put(rt, object + 0x2F4u, 0u);

    buffer = word(rt, object + 0x2E4u);
    put(rt, object + 0x2F0u, 0u);
    if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
    put(rt, object + 0x2E8u, 0u);

    const u32 array = word(rt, object + 0x2DCu);
    put(rt, object + 0x2E4u, 0u);
    if (array != 0u) {
        u32 element = array + (word(rt, array - 4u) << 10);
        if (array != element) {
            do {
                element -= 0x400u;
                call_virtual(rt, ctx, element, 0u, {element});
            } while (word(rt, object + 0x2DCu) != element);
        }
        call(rt, ctx, 0x08B61FC0u, {element - 4u});
    }
    put(rt, object + 0x2E0u, 0u);
    put(rt, object + 0x2DCu, 0u);
    call(rt, ctx, 0x08AF20E8u, {object + 4u});
    put(rt, object, 0x08CC31A0u);
    give(ctx, 0x08CC31A0u);
}

} // namespace st_088AE41C
} // namespace gt::game

GT_DECOMP(0x088B0638u, gt::game::st_088AE41C::func_088B0638, gt::ReturnKind::Word);
GT_DECOMP(0x088B17A8u, gt::game::st_088AE41C::func_088B17A8, gt::ReturnKind::Word);
GT_DECOMP(0x088B1A24u, gt::game::st_088AE41C::func_088B1A24, gt::ReturnKind::Word);
GT_DECOMP(0x088B1C04u, gt::game::st_088AE41C::func_088B1C04, gt::ReturnKind::Word);
GT_DECOMP(0x088B1F60u, gt::game::st_088AE41C::func_088B1F60, gt::ReturnKind::Word);
GT_DECOMP(0x088B243Cu, gt::game::st_088AE41C::func_088B243C, gt::ReturnKind::Word);
GT_DECOMP(0x088B260Cu, gt::game::st_088AE41C::func_088B260C, gt::ReturnKind::Word);
GT_DECOMP(0x088B32FCu, gt::game::st_088AE41C::func_088B32FC, gt::ReturnKind::Word);
