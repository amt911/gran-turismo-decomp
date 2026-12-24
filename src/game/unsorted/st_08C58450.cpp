// Structured rewrites of functions from 08C58450 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C58450 {

using namespace gt::game::structured;

namespace {

// Calls the virtual +0x24 method of the object (a0) on a copy of the record (word + tag byte) at a1; the sign-extended
// byte a3, a4, a5 and a6 go on and t1 holds the object's table. Returns the method's v0 and, in v1, the byte it left.
static void call_record_method_r470(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), argument(ctx, 6), table});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

} // namespace

// Reads a signed 16-bit value from the stream in argument 0 into the halfword at argument 1, through the virtual at +0xC of
// the base's member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
void func_08C58450(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 stream_table = word(rt, stream);
    put(rt, frame.at(4u), 0u);
    const u32 base_offset = word(rt, stream_table - 0xCu);
    const u32 base = stream + base_offset;
    const u32 parser = word(rt, base + 0x84u);
    u32 errors = 0u;
    if (parser == 0u) {
        // No parser: 0x08B5A9FC raises; what follows is the catch handler, which sets the badbit.
        give(ctx, base_offset);
        call(rt, ctx, 0x08B5A9FCu, {0u});
        call(rt, ctx, 0x08B62198u);
        const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 bad = word(rt, ios + 0x14u) | 1u;
        const bool rethrow = (word(rt, ios + 0x10u) & 1u) != 0u;
        put(rt, ios + 0x14u, bad);
        if (rethrow) {
            call(rt, ctx, 0x08B6250Cu);
            const u32 exception = argument(ctx, 0);
            call(rt, ctx, 0x08B62260u);
            call(rt, ctx, 0x08B75710u, {exception});
            // Should the rethrow come back, the code runs on into the next function.
            give(ctx, stream);
            tail_call(ctx, 0x08C585C4u, {stream, destination});
            return;
        }
        call(rt, ctx, 0x08B62260u);
        errors = word(rt, frame.at(4u));
    } else {
        const u32 buffer = word(rt, base + 0x78u);
        const u32 parser_table = word(rt, parser);
        put(rt, frame.at(0x1Cu), buffer);
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        const u32 method = word(rt, parser_table + 0xCu);
        give(ctx, method);  // left in v0, returned untouched if the method does not write it
        const GuestResult parsed = call_full(rt, ctx, method,
                                             {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
        errors = word(rt, frame.at(4u));
        put(rt, frame.at(0xCu), parsed.v0);
        put(rt, frame.at(0x10u), parsed.v1);
        put(rt, frame.at(0x30u), parsed.v0);
        put(rt, frame.at(0x34u), parsed.v1);
        bool failed = (errors & 4u) != 0u;
        if (!failed) {
            const s32 value = s32_at(rt, frame.at(8u));
            failed = value < -0x8000 || value > 0x7FFF;
            if (!failed) put16(rt, destination, static_cast<u32>(value));
        }
        if (failed) {
            errors |= 4u;
            put(rt, frame.at(4u), errors);
        }
    }
    if (errors != 0u) {
        const u32 state_base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | errors, errors});
    }
    give(ctx, stream);
}

// Calls virtual +0x24 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59DE0(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r470(rt, ctx, 0x24u);
}

} // namespace st_08C58450
} // namespace gt::game

GT_DECOMP(0x08C58450u, gt::game::st_08C58450::func_08C58450, gt::ReturnKind::Word);
GT_DECOMP(0x08C59DE0u, gt::game::st_08C58450::func_08C59DE0, gt::ReturnKind::DoubleWord);
