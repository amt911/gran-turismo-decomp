// Structured rewrites of functions from 089F7BD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F7BD4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the counted string whose characters are at `text` (count at text-4, header at text-0xC); the shared empty
// header 0x08D74FD0 is not counted. v0 is that address, or what the last call left.
static void release_text_354(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sink) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, sink});
}

} // namespace

// Calls 0x089FB570(element + 0x20, value) for each 64-byte element of the array at object+0xA8; the count comes from virtual +0x1C8.
void func_089F7BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (s32 index = 0; index < signed_of(call_virtual(rt, ctx, object, 0x1C8u, {object, value})); ++index) {
        call(rt, ctx, 0x089FB570u, {word(rt, object + 0xA8u) + static_cast<u32>(index) * 64u + 0x20u, value});
    }
    give(ctx, 0u);
}

// Calls 0x089FB570(element + 0x30, value) for each 64-byte element of the array at object+0xA8; the count comes from virtual +0x1C8.
void func_089F7C44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (s32 index = 0; index < signed_of(call_virtual(rt, ctx, object, 0x1C8u, {object, value})); ++index) {
        call(rt, ctx, 0x089FB570u, {word(rt, object + 0xA8u) + static_cast<u32>(index) * 64u + 0x30u, value});
    }
    give(ctx, 0u);
}

// One-time setup, guarded by the byte at 0x08CF5B18, of the three-word block at 0x08CF5B20; returns that block.
void func_089F9BFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 guard = 0x08CF5B18u;
    const u32 block = 0x08CF5B20u;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, block + 8u, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block, 0u);
        call(rt, ctx, 0x08B64494u, {guard});
        call(rt, ctx, 0x08B77B1Cu, {0x089F9D1Cu});
    }
    give(ctx, block);
}

// Returns the address of the 12-byte element `index` of the table that 0x089F9BFC hands out.
void func_089F9CA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = call(rt, ctx, 0x089F9BFCu);
    give(ctx, word(rt, table) + index * 12u);
}

// Builds the object with a 0x20-byte buffer (begin, next, end, -1 at +0xC), fills it through 0x08BE6028 with four 1.0 floats,
// then, unless the buffer is `source`, copies `source` into it with 0x089641C4 and the word at +0x10.
void func_089F9D80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    const u32 buffer = call(rt, ctx, guest::memalign, {0x10u, 0x20u});
    put(rt, object, buffer);
    put(rt, object + 4u, buffer);
    put(rt, object + 8u, buffer + 0x20u);
    put_float(rt, frame.at(0x10u), 1.0f);
    put_float(rt, frame.at(0x1Cu), 1.0f);
    put_float(rt, frame.at(0x18u), 1.0f);
    put_float(rt, frame.at(0x14u), 1.0f);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08BE6028u, {buffer, 1u, frame.at(0x10u), frame.at(0u)});
    const u32 begin = word(rt, object);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    put(rt, object + 4u, begin + 0x20u);
    give(ctx, begin + 0x20u);
    if (begin != source) {
        call(rt, ctx, 0x089641C4u, {begin, source});
        put(rt, begin + 0x10u, word(rt, source + 0x10u));
    }
}

// One-time setup, guarded by the byte at 0x08CF5B10, of the record at 0x08CF5B2C; returns that record.
void func_089F9E54(Runtime &rt, AllegrexContext &ctx) {
    const u32 guard = 0x08CF5B10u;
    const u32 record = 0x08CF5B2Cu;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, record + 0x10u, 0x08CF5B30u);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        put(rt, record + 0xCu, 0x08CF5B30u);
        call(rt, ctx, 0x08B64494u, {guard});
        call(rt, ctx, 0x08B77B1Cu, {0x089F9E44u});
    }
    give(ctx, record);
}

// Compares two objects: if 0x089FAEC0 is negative for both, 0x08A0B1A4 compares what 0x089F9B24 gives for each; otherwise
// returns whether the first's 0x089FAEC0 value equals the second's.
void func_089FAEEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 left_value = call(rt, ctx, 0x089FAEC0u, {left});
    if (signed_of(left_value) < 0 && signed_of(call(rt, ctx, 0x089FAEC0u, {right})) < 0) {
        const u32 left_key = call(rt, ctx, 0x089F9B24u, {left});
        const u32 right_key = call(rt, ctx, 0x089F9B24u, {right});
        call(rt, ctx, 0x08A0B1A4u, {left_key, right_key});
        return;
    }
    const u32 right_value = call(rt, ctx, 0x089FAEC0u, {right});
    give(ctx, left_value == right_value ? 1u : 0u);
}

// Passes what 0x089F9F7C gives for the second argument on to 0x089FB25C for the object.
void func_089FB344(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x089F9F7Cu, {source});
    }
    tail_call(ctx, 0x089FB25Cu, {object, value});
}

// (index, source, end): erases table element `index` up to `end` (0x08C0E654), then converts the string made from `source`
// with 0x08C0DEF8 and releases that string.
void func_089FB48C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 table = call(rt, ctx, 0x089F9BFCu);
    const u32 element = word(rt, table) + index * 12u;
    if (element != end) call(rt, ctx, 0x08C0E654u, {element, end});
    const u32 object = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), source});
    put(rt, frame.at(0x10u), index);  // fifth argument
    const GuestResult answer = call_full(rt, ctx, 0x08C0DEF8u, {object, frame.at(0xCu)});
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x24u), answer.v1);
    put(rt, frame.at(4u), answer.v0);
    put(rt, frame.at(0x20u), answer.v0);
    put8(rt, frame.at(8u), answer.v1);
    release_text_354(rt, ctx, text, frame.at(0u));
}

// Walks from `key` through 0x08968A38 until 0x08A00448(object, key) accepts one, then hands it to 0x0896726C.
void func_089FBB78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 key = argument(ctx, 1);
    const u32 first_extra = argument(ctx, 2);
    const u32 second_extra = argument(ctx, 3);
    bool found = false;
    {
        GuestFrame frame(ctx, 0x20u);
        while (key != 0u) {
            if (call(rt, ctx, 0x08A00448u, {object, key}) != 0u) {
                found = true;
                break;
            }
            key = call(rt, ctx, 0x08968A38u, {key});
        }
    }
    if (found) tail_call(ctx, 0x0896726Cu, {key, first_extra, second_extra});
}

// Constructor of (object, source): base 0x089BB804, two vtables, members at +0x64 and +0x68, then 0x089FCA70 with a
// temporary string made from `source`, which is released.
void func_089FCD60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089BB804u, {object, source});
    put(rt, object, 0x08CC7808u);
    put(rt, object + 0x38u, 0x08CC79A4u);
    call(rt, ctx, 0x08B85EB8u, {object + 0x64u, source, frame.at(2u)});
    call(rt, ctx, 0x08A5D414u, {object + 0x68u, 0x08CF6ED8u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), source, frame.at(1u)});
    call(rt, ctx, 0x089FCA70u, {object, frame.at(4u)});
    release_text_354(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Only for mode (a2) 1: gets a handle with 0x089FCC58(&handle, a1), asks the source held at a3 for a string (virtual +0xC),
// applies it to the handle with 0x089FCA70, then releases the string and the handle.
void func_089FD0D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089FCC58u, {frame.at(8u), context});
    const u32 handle = word(rt, frame.at(8u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA878Cu});
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8740u});
    call_virtual(rt, ctx, source, 0xCu, {frame.at(4u), source});
    call(rt, ctx, 0x089FCA70u, {handle, frame.at(4u)});
    release_text_354(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
}

} // namespace st_089F7BD4
} // namespace gt::game

GT_DECOMP(0x089F7BD4u, gt::game::st_089F7BD4::func_089F7BD4, gt::ReturnKind::Word);
GT_DECOMP(0x089F7C44u, gt::game::st_089F7BD4::func_089F7C44, gt::ReturnKind::Word);
GT_DECOMP(0x089F9BFCu, gt::game::st_089F7BD4::func_089F9BFC, gt::ReturnKind::Word);
GT_DECOMP(0x089F9CA8u, gt::game::st_089F7BD4::func_089F9CA8, gt::ReturnKind::Word);
GT_DECOMP(0x089F9D80u, gt::game::st_089F7BD4::func_089F9D80, gt::ReturnKind::Word);
GT_DECOMP(0x089F9E54u, gt::game::st_089F7BD4::func_089F9E54, gt::ReturnKind::Word);
GT_DECOMP(0x089FAEECu, gt::game::st_089F7BD4::func_089FAEEC, gt::ReturnKind::Word);
GT_DECOMP(0x089FB344u, gt::game::st_089F7BD4::func_089FB344, gt::ReturnKind::Word);
GT_DECOMP(0x089FB48Cu, gt::game::st_089F7BD4::func_089FB48C, gt::ReturnKind::Word);
GT_DECOMP(0x089FBB78u, gt::game::st_089F7BD4::func_089FBB78, gt::ReturnKind::Word);
GT_DECOMP(0x089FCD60u, gt::game::st_089F7BD4::func_089FCD60, gt::ReturnKind::Word);
GT_DECOMP(0x089FD0D8u, gt::game::st_089F7BD4::func_089FD0D8, gt::ReturnKind::Word);
