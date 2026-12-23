// Structured rewrites of functions from 08AA0528 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0528 {

using namespace gt::game::structured;

// Formats `argument` into the text at frame+8, parses it with a temporary stream, runs the lookup pipeline and stores
// the resulting value at `out`. Returns 1 when a value was stored, 0 otherwise.
void func_08AA0528(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text_arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x8u), text_arg, frame.at(0x1u)});
    const u32 handle = call(rt, ctx, 0x08A69530u, {frame.at(0x8u)});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    u32 flag = 0u;
    if (handle != 0u) {
        call(rt, ctx, 0x08A9DD14u, {frame.at(0xCu)});
        call(rt, ctx, 0x08A85C88u, {frame.at(0x10u)});
        const u32 key = word(rt, frame.at(0xCu));
        if (key == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
        const u32 entry_slot = call(rt, ctx, 0x08A9BD30u, {key});
        const u32 entry = word(rt, entry_slot);
        if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
        call(rt, ctx, 0x08A69B3Cu, {frame.at(0x4u), text_arg});
        call(rt, ctx, 0x08A7BFD0u, {entry, frame.at(0x10u), frame.at(0x4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0x4u)});
        const u32 pending = word(rt, frame.at(0x10u));
        if (pending != 0u) {
            flag = 1u;
            const u32 stored = call(rt, ctx, 0x08A855E8u, {pending});
            put(rt, out, stored);
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    give(ctx, flag);
}

// Builds a float object at frame+0, parses first..third into it, and if that succeeds and an object exists, stores its float
// at `out`. Returns 1 when stored, 0 otherwise; the slot is released either way.
void func_08AA08B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call_full(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {0.0f});
    call(rt, ctx, 0x08AA0690u, {frame.at(0u), first, second, third});
    const bool found = given(ctx) != 0u;
    const u32 object = word(rt, frame.at(0u));
    u32 answer = 0u;
    if (found && object != 0u) {
        const float value = call_float(rt, ctx, 0x08A87824u, {object});
        put_float(rt, out, value);
        answer = 1u;
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, answer);
}

// Fills a scratch record, parses first..third into it, and if that succeeds with a value, converts it and stores the result at
// `out`. Returns 1 when stored, 0 otherwise; the scratch is released either way.
void func_08AA0984(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A85C88u, {frame.at(0u)});
    call(rt, ctx, 0x08AA0690u, {frame.at(0u), first, second, third});
    u32 ok = 0u;
    if (given(ctx) != 0u) {
        const u32 value = word(rt, frame.at(0u));
        if (value != 0u) {
            ok = 1u;
            const u32 stored = call(rt, ctx, 0x08A855E8u, {value});
            put(rt, out, stored);
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, ok);
}

// Dispatches on first: 0 calls 0x08B77D5C(0); 1 calls the object at *second's vtable slot 0x3C and passes its result to 0x08B77D5C.
// v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    if (mode == 0u) {
        call(rt, ctx, 0x08B77D5Cu, {0u});
    }
    give(ctx, 1u);
    if (mode == 1u) {
        const u32 object = word(rt, argument(ctx, 2));
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        call(rt, ctx, 0x08B77D5Cu, {result});
    }
}

// Depending on the flag at *second, creates an integer object (value 1 or 0) in a local holder, resets `self` to it when
// self is not the holder, and releases the holder.
void func_08AA0D0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = flag == 0u ? frame.at(4u) : frame.at(0u);
    const u32 value = flag == 0u ? 1u : 0u;
    call(rt, ctx, 0x08A85B1Cu, {holder, value});
    if (self != holder) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, holder)});
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// Calls the object's virtual slot 0x110 with (object, &byte, 1) and stores at first whether the byte came back non-zero.
void func_08AA191C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call_virtual(rt, ctx, object, 0x110u, {object, frame.at(0u), 1u});
    put8(rt, out, s8_at(rt, frame.at(0u)) != 0 ? 1u : 0u);
}

// Stores the 16-bit `value` big-endian in a frame buffer and passes it to the object's virtual slot 0x10C with length 2.
void func_08AA19DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 value = static_cast<s16>(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 2u; ++i) put8(rt, frame.at(i), static_cast<u32>(value >> (8 - 8 * static_cast<s32>(i))));
    call_virtual(rt, ctx, self, 0x10Cu, {self, frame.at(0u), 2u});
}

// Reads 4 bytes through the stream's virtual slot 0x110 into a frame buffer, assembles them big-endian into a word and
// stores that word at `out`; v0 is the word.
void func_08AA1C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call_virtual(rt, ctx, argument(ctx, 0), 0x110u, {argument(ctx, 0), frame.at(0u), 4u});
    put(rt, out, 0u);
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value = (value << 8u) | u8_at(rt, frame.at(i));
    put(rt, out, value);
    give(ctx, value);
}

// Reads a big-endian float word with 0x08AA1C2C into a frame slot and stores it as a float at first.
void func_08AA1E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AA1C2Cu, {argument(ctx, 0), frame.at(0u)});
    const float value = float_at(rt, frame.at(0u));
    give_float(ctx, value);
    put(rt, out, bits_of(value));
}

// Calls the object at *a0's virtual slot 0x44 (reporting 0x08CB2B50 when it is null).
void func_08AA29A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, argument(ctx, 0));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    call_virtual(rt, ctx, object, 0x44u, {object});
}

// Initialises the object's string member at self+4 from a local one and releases the local's representation unless it is
// the empty one.
void func_08AA4330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 empty_rep = 0x08D74FD0u;
    put(rt, self + 4u, empty_rep + 0xCu);
    put(rt, self, 0u);
    call(rt, ctx, 0x08B864ECu, {self + 4u, 0x80u});
    call(rt, ctx, 0x08AA45F8u, {frame.at(4u)});
    call(rt, ctx, 0x08B855E0u, {self + 4u, frame.at(4u)});
    const u32 data = word(rt, frame.at(4u));
    const u32 rep = data - 0xCu;
    if (rep != empty_rep) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
}

// Builds a descriptor at `out`: creates a 0x38-byte record, installs it, and registers six callback pairs on the object
// at *out. Returns `out`.
void func_08AA4468(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CB2CDCu});
    const u32 record = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {record, frame.at(0u)});
    put(rt, frame.at(4u), record);
    call(rt, ctx, 0x08A76AB4u, {out, frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    const auto register_callback = [&rt, &ctx, out](u32 name, u32 function) {
        const u32 object = word(rt, out);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2CE4u});
        call(rt, ctx, 0x08B86FB0u, {object, name, function});
    };
    register_callback(0x08CB2CECu, 0x08AA575Cu);
    register_callback(0x08CB2CF8u, 0x08AA53C4u);
    register_callback(0x08CB2D04u, 0x08AA4B5Cu);
    register_callback(0x08CB2D10u, 0x08AA4A54u);
    register_callback(0x08CB2D1Cu, 0x08AA49B8u);
    register_callback(0x08CB2D2Cu, 0x08AA48E0u);
    give(ctx, out);
}

} // namespace st_08AA0528
} // namespace gt::game

GT_DECOMP(0x08AA0528u, gt::game::st_08AA0528::func_08AA0528, gt::ReturnKind::Word);
GT_DECOMP(0x08AA08B8u, gt::game::st_08AA0528::func_08AA08B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0984u, gt::game::st_08AA0528::func_08AA0984, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0528::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0D0Cu, gt::game::st_08AA0528::func_08AA0D0C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA191Cu, gt::game::st_08AA0528::func_08AA191C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA19DCu, gt::game::st_08AA0528::func_08AA19DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1C2Cu, gt::game::st_08AA0528::func_08AA1C2C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1E74u, gt::game::st_08AA0528::func_08AA1E74, gt::ReturnKind::Word);
GT_DECOMP(0x08AA29A8u, gt::game::st_08AA0528::func_08AA29A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA4330u, gt::game::st_08AA0528::func_08AA4330, gt::ReturnKind::Word);
GT_DECOMP(0x08AA4468u, gt::game::st_08AA0528::func_08AA4468, gt::ReturnKind::Word);
