// Structured rewrites of functions from 08AC12AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC12AC {

using namespace gt::game::structured;

// Calls 0x08AC1060(a0, a1, a2, request, flag byte) with a 16-byte request: the two words at source (a3), then two zeroes.
void func_08AC12AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 3);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, source), high = word(rt, source + 4u);
    put(rt, frame.at(4u), high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    give(ctx, low);
    call(rt, ctx, 0x08AC1060u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), frame.at(0u), flags});
}

// Calls 0x08AC0F08(a0, a1, a2, zeroes, value, flag byte): value is a copy of the two words at a3, the other stack blocks are zero.
void func_08AC12E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 3);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 low = word(rt, source), high = word(rt, source + 4u);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    give(ctx, low);
    call(rt, ctx, 0x08AC0F08u,
         {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), frame.at(0u), frame.at(8u), flags});
}

// Makes a 0x44-byte object from a1 and a control block for it (counts 1, vtable 0x08CD65D8), stores both as the pair at a0
// and returns a0.
void func_08AC2168(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x44u});
    call(rt, ctx, 0x08AC1EACu, {object, source});
    put(rt, out, object);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, block, 0x08CD65D8u);
    put(rt, block + 8u, 1u);
    put(rt, out + 4u, block);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object, 1u});
    give(ctx, out);
}

// Static teardown: runs the callback record at 0x08CFFCA8, then either finishes with 0x08AC2BAC on the object at 0x08CFFCA4
// or with virtual +0x58 of the object at 0x08CFFCA0.
void func_08AC2BD8(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = word(rt, 0x08CFFCA8u);
        give(ctx, record);
        if (record != 0u) {
            const u32 callback = word(rt, record);
            if (callback != 0u) call(rt, ctx, callback, {word(rt, record + 4u)});
        }
    }
    give(ctx, 0x08D00000u);  // the upper half of the globals' address
    const u32 second = word(rt, 0x08CFFCA4u);
    if (second != 0u) {
        tail_call(ctx, 0x08AC2BACu, {second});
        return;
    }
    const u32 third = word(rt, 0x08CFFCA0u);
    give(ctx, third);
    if (third == 0u) return;
    const u32 table = word(rt, third);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x58u), {third});
}

// When the holder (a0) has a second word, marks it (byte +8) and tail calls virtual +0x30 of its object with that word and 1.
void func_08AC2F5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 field_4 = word(rt, holder + 4u);
    give(ctx, field_4);
    if (field_4 == 0u) return;
    const u32 object = word(rt, holder);
    put8(rt, holder + 8u, 1u);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x30u), {object, field_4, 1u});
}

// When the holder (a0) has a second word, tail calls virtual +0x3C of its object with that word.
void func_08AC2FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 field_4 = word(rt, holder + 4u);
    give(ctx, field_4);
    if (field_4 == 0u) return;
    const u32 object = word(rt, holder);
    const u32 table = word(rt, object);
    give(ctx, object);
    tail_call(ctx, word(rt, table + 0x3Cu), {object, field_4});
}

// Clears the record (a1), brings the source (a0) to position a2 and reads into the record with 0x08C7A858. Returns 1 and
// advances the position at source+8 when something was read, else 0.
void func_08AC35F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const s32 wanted = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    put(rt, record, 0u);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    put8(rt, record + 0x58u, 0u);
    if (s32_at(rt, source) < 0 && call(rt, ctx, 0x08AC2D10u, {source}) == 0u) {
        give(ctx, 0u);
        return;
    }
    s32 position = s32_at(rt, source + 8u);
    if (wanted < position) {
        if (call(rt, ctx, 0x08AC2D10u, {source}) == 0u) {
            give(ctx, 0u);
            return;
        }
        position = s32_at(rt, source + 8u);
    }
    if (position < wanted &&
        call(rt, ctx, 0x08AC3570u, {source, static_cast<u32>(wanted) - static_cast<u32>(position)}) == 0u) {
        call(rt, ctx, 0x08AC2CDCu, {source});
        give(ctx, 0u);
        return;
    }
    const s32 status = signed_of(call(rt, ctx, 0x08C7A858u, {word(rt, source), record}));
    if (status < 0) {
        call(rt, ctx, 0x08AC2CDCu, {source});
        give(ctx, 0u);
        return;
    }
    if (status == 0) {
        give(ctx, 0u);
        return;
    }
    put(rt, source + 8u, word(rt, source + 8u) + 1u);
    give(ctx, 1u);
}

// Under the object's mutex (+0x18C): when the flag at +0x1B4 is set, runs 0x08AC381C and returns what 0x08AC2DEC answers;
// otherwise returns -1.
void func_08AC38AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mutex = object + 0x18Cu;
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0xFFFFFFFFu;
    call(rt, ctx, guest::heap_lock, {mutex});
    if (u8_at(rt, object + 0x1B4u) != 0u) {
        call(rt, ctx, 0x08AC381Cu, {object});
        result = call(rt, ctx, 0x08AC2DECu, {object});
    }
    call(rt, ctx, guest::heap_unlock, {mutex});
    give(ctx, result);
}

// For an id string (a1) shorter than 0x80: builds a name from it at object+0xCAC and returns 1 when 0x08AC3DDC accepts it.
void func_08AC3FD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 name = object + 0xCACu;
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 0u;
    if (call(rt, ctx, guest::strlen, {id}) < 0x80u) {
        call(rt, ctx, 0x08AC3030u, {object + 0xC94u});
        call(rt, ctx, 0x08B7BB6Cu, {name, id});
        accepted = call(rt, ctx, 0x08AC3DDCu, {object + 0x9DCu, name}) != 0u ? 1u : 0u;
    }
    give(ctx, accepted);
}

// Creates the 8-byte singleton at 0x08CFFCB0 the first time and tail calls 0x08AC3308 on it; returns it when it is there.
void func_08AC4398(Runtime &rt, AllegrexContext &ctx) {
    u32 singleton;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 existing = word(rt, 0x08CFFCB0u);
        give(ctx, existing);
        if (existing != 0u) return;
        singleton = call(rt, ctx, 0x08B62344u, {8u});
        call(rt, ctx, 0x08AC42FCu, {singleton});
        put(rt, 0x08CFFCB0u, singleton);
    }
    tail_call(ctx, 0x08AC3308u, {singleton});
}

// Gets a buffer of count * 0x9A00 bytes (count from 0x08C1A1B8), hands it to 0x08B2B760 and finishes with 0x08C7ACD0.
void func_08AC45F4(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = call(rt, ctx, 0x08C1A1B8u, {0x08CFFD10u});
        const u32 size = count * 0x9A00u;
        const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x80u, size});
        call(rt, ctx, 0x08B2B760u, {0x08CFFCF4u, buffer, size, 0x9A00u});
        call(rt, ctx, 0x08B2EEB8u, {0x08CFFCB8u});
    }
    tail_call(ctx, 0x08C7ACD0u, {});
}

// Reads the next range of file (a0) from stream (a1), requiring it to lie in [a2, a2 + a3] and the position inside the
// stream. Sets the byte at t0 (optional) on a short read. Returns the bytes read, 0 for nothing to read, -1 on failure.
void func_08AC4CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 file = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    const u32 lower = argument(ctx, 2);
    const u32 span = argument(ctx, 3);
    const u32 short_flag = argument(ctx, 4);
    constexpr u32 failed = 0xFFFFFFFFu;
    GuestFrame frame(ctx, 0x30u);
    if (short_flag != 0u) put8(rt, short_flag, 0u);
    const u32 offset_slot = frame.at(0u), length_slot = frame.at(4u), position_slot = frame.at(8u);
    put(rt, offset_slot, 0u);
    put(rt, length_slot, 0u);
    put(rt, position_slot, 0u);
    if (signed_of(call(rt, ctx, 0x08C7AD00u, {file, offset_slot, length_slot, position_slot})) < 0) {
        give(ctx, failed);
        return;
    }
    const u32 offset = word(rt, offset_slot);
    if (offset == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 length = word(rt, length_slot);
    if (length == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 upper = span + lower;
    const u32 end = offset + length;
    if (offset < lower || offset >= upper || end < lower || upper < end) {
        give(ctx, failed);
        return;
    }
    const u32 info = call_virtual(rt, ctx, stream, 0x1Cu, {stream, 0u, 0u, upper});
    const s32 position = s32_at(rt, position_slot);
    const u32 size_low = word(rt, info + 0xB8u), size_high = word(rt, info + 0xBCu);
    if (position < 0 || (size_high == 0u && static_cast<u32>(position) >= size_low)) {
        give(ctx, failed);
        return;
    }
    if (s32_at(rt, length_slot) <= 0) {
        give(ctx, 0u);
        return;
    }
    call_virtual(rt, ctx, stream, 0x14u, {stream, 0u, static_cast<u32>(position), 0u});
    if (signed_of(given_high(ctx)) < 0) {
        give(ctx, failed);
        return;
    }
    const s32 count =
        signed_of(call_virtual(rt, ctx, stream, 0x10u, {stream, word(rt, offset_slot), word(rt, length_slot)}));
    if (count < 0) {
        give(ctx, failed);
        return;
    }
    if (short_flag != 0u && count < s32_at(rt, length_slot)) put8(rt, short_flag, 1u);
    if (count > 0 && signed_of(call(rt, ctx, 0x08C7ACC8u, {file, static_cast<u32>(count)})) < 0) {
        give(ctx, failed);
        return;
    }
    give(ctx, static_cast<u32>(count));
}

} // namespace st_08AC12AC
} // namespace gt::game

GT_DECOMP(0x08AC12ACu, gt::game::st_08AC12AC::func_08AC12AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC12E4u, gt::game::st_08AC12AC::func_08AC12E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2168u, gt::game::st_08AC12AC::func_08AC2168, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2BD8u, gt::game::st_08AC12AC::func_08AC2BD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2F5Cu, gt::game::st_08AC12AC::func_08AC2F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2FB8u, gt::game::st_08AC12AC::func_08AC2FB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC35F0u, gt::game::st_08AC12AC::func_08AC35F0, gt::ReturnKind::Word);
GT_DECOMP(0x08AC38ACu, gt::game::st_08AC12AC::func_08AC38AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC3FD4u, gt::game::st_08AC12AC::func_08AC3FD4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4398u, gt::game::st_08AC12AC::func_08AC4398, gt::ReturnKind::Word);
GT_DECOMP(0x08AC45F4u, gt::game::st_08AC12AC::func_08AC45F4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4CB8u, gt::game::st_08AC12AC::func_08AC4CB8, gt::ReturnKind::Word);
