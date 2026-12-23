// Structured rewrites of functions from 08C5518C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5518C {

using namespace gt::game::structured;

namespace {

// Calls the virtual at `slot` of the object in the first argument with a stack copy of the 5-byte record in the second one.
// Returns the callee's v0 and, as v1, the frame word at +4 after the low byte of the callee's v1 was stored there.
static void call_with_record_209(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 count, u32 extra, u32 flags) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 head = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), head);
    give_pair(ctx, method, tag);
    call_pointer(rt, ctx, method, {object, frame.at(8u), count, extra, flags});
    put8(rt, frame.at(4u), given_high(ctx));
    give_pair(ctx, given(ctx), word(rt, frame.at(4u)));
}

} // namespace

// Constructor with virtual bases: copies the pointers of the source record (argument 1) into the object (argument 0) through the
// offsets at -0xC of its tables, then finishes with 0x08C54A7C on a base, passing argument 2.
void func_08C5518C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 option = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    // Every source word is read before the first store through an offset (the objects may overlap).
    const u32 second_table = word(rt, source + 4u);
    const u32 first_table = word(rt, source);
    const u32 third_table = word(rt, source + 0xCu);
    const u32 second_offset = word(rt, second_table - 0xCu);
    put(rt, self + 4u, 0u);
    const u32 third_offset = word(rt, third_table - 0xCu);
    const u32 first_offset = word(rt, first_table - 0xCu);
    const u32 second_value = word(rt, source + 8u);
    const u32 third_value = word(rt, source + 0x10u);
    const u32 first_value = word(rt, source + 0x14u);
    put(rt, self + second_offset, second_value);
    put(rt, self + 8u + third_offset, third_value);
    put(rt, self, first_table);
    put(rt, self + first_offset, first_value);

    const u32 table = word(rt, self);
    const u32 last_value = word(rt, source + 0x18u);
    const u32 base_offset = word(rt, table - 0xCu);
    put(rt, self + 8u, last_value);

    give(ctx, source);
    call(rt, ctx, 0x08C54A7Cu,
         {self + base_offset, option, last_value, self + first_offset, third_value, first_value, first_table});
}

// Constructor of the object in argument 0: fills it from the table of tables at 0x08CDB0E0, builds the member at +0xC with
// 0x08B6543C and goes on in 0x08B64654.
void func_08C55490(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        const u32 layout = 0x08CDB0E0u;
        const u32 member_table = word(rt, layout + 0xCu);
        const u32 main_table = word(rt, layout + 4u);
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 member_offset = word(rt, member_table - 0xCu);
        const u32 main_offset = word(rt, main_table - 0xCu);
        const u32 main_value = word(rt, layout + 8u);
        const u32 member_value = word(rt, layout + 0x10u);
        const u32 member_base = self + member_offset;
        const u32 main_base = self + main_offset;
        put(rt, self + 8u, member_table);
        put(rt, member_base + 8u, member_value);
        put(rt, self + 4u, 0u);
        put(rt, self, main_table);
        put(rt, main_base, main_value);
        put(rt, self + 0xCu, 0x08CDB088u);
        give(ctx, 0x08CDB088u);
        call(rt, ctx, 0x08B6543Cu, {self + 0xCu, main_base, member_table, member_value, main_table, main_value});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Guarded call on the object in argument 0: the method at +0x18 of its base's member at +0x78. Returns 0 when it answers
// something other than -1; -1 otherwise, setting bit 0 of the base's state when the method itself answered -1.
void func_08C565F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 base = object + word(rt, word(rt, object) - 0xCu);
    const u32 member = word(rt, base + 0x78u);
    if (member == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (call_virtual(rt, ctx, member, 0x18u, {member, 0xFFFFFFFFu}) != 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 state_base = object + word(rt, word(rt, object) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | 1u});
    give(ctx, 0xFFFFFFFFu);
}

// Passes argument 1 to 0x08B6065C on the member at +0x78 of the base of the object in argument 0, when its guard allows it.
// On failure (no argument 1, or the call answers 0) sets bit 2 of the base's state. Returns the object.
void func_08C575B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 0u});
    bool failed = source == 0u;
    if (u8_at(rt, frame.at(0u)) != 0u && source != 0u) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        failed = call(rt, ctx, 0x08B6065Cu, {word(rt, base + 0x78u), source}) == 0u;
    }
    if (failed) {
        const u32 state_base = word(rt, word(rt, object) - 0xCu) + object;
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | 4u});
    }
    give(ctx, object);
}

// Reads a signed 16-bit value from the stream in argument 0 into the halfword at argument 1, through the virtual at +0xC of
// the base's member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
void func_08C58450(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {31u, 0x48u}});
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
    if (parser == 0u) {
        give(ctx, base_offset);
        call(rt, ctx, 0x08B5A9FCu, {0u});  // does not come back
        return;
    }
    const u32 buffer = word(rt, base + 0x78u);
    const u32 parser_table = word(rt, parser);
    put(rt, frame.at(0x1Cu), buffer);
    put(rt, frame.at(0x18u), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0u);
    call_pointer(rt, ctx, word(rt, parser_table + 0xCu),
                 {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
    u32 errors = word(rt, frame.at(4u));
    if ((errors & 4u) != 0u) {
        errors |= 4u;
    } else {
        const s32 value = s32_at(rt, frame.at(8u));
        if (value < -0x8000 || value > 0x7FFF) {
            errors |= 4u;
        } else {
            put16(rt, destination, static_cast<u32>(value));
        }
    }
    if (errors != 0u) {
        const u32 state_base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | errors, errors});
    }
    give(ctx, stream);
}

// Calls the virtual at +0xC of the object in argument 0 with stack copies of the word pairs at arguments 1 and 2 and the low
// byte of argument 3. Returns what it returns.
void func_08C59278(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first_pair = argument(ctx, 1);
    const u32 second_pair = argument(ctx, 2);
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, object);
    const u32 second_low = word(rt, second_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 first_low = word(rt, first_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    const u32 method = word(rt, table + 0xCu);
    put(rt, frame.at(0x14u), first_high);
    put(rt, frame.at(0x10u), first_low);
    put(rt, frame.at(0xCu), second_high);
    put(rt, frame.at(8u), second_low);
    call_pointer(rt, ctx, method, {object, frame.at(0x10u), frame.at(8u), mode});
}

// Virtual +8 of the object with a copy of the record, the low byte of argument 2 and the flags (argument 4) sign-extended.
void func_08C59328(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    call_with_record_209(rt, ctx, 8u, argument(ctx, 2) & 0xFFu, argument(ctx, 3), flags);
}

// Virtual +0xC of the object with a copy of the record, the low byte of argument 2 and the flags (argument 4) sign-extended.
void func_08C59380(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    call_with_record_209(rt, ctx, 0xCu, argument(ctx, 2) & 0xFFu, argument(ctx, 3), flags);
}

// Virtual +8 of the object with a copy of the record, argument 3 sign-extended from a byte and the low byte of argument 4.
void func_08C59B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 slots = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    call_with_record_209(rt, ctx, 8u, argument(ctx, 2), slots, argument(ctx, 4) & 0xFFu);
}

// Virtual +0x10 of the object with a copy of the record; argument 3 is sign-extended from a byte.
void func_08C59C3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    call_with_record_209(rt, ctx, 0x10u, argument(ctx, 2), value, argument(ctx, 4));
}

// Virtual +0x14 of the object with a copy of the record; argument 3 is sign-extended from a byte.
void func_08C59C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    call_with_record_209(rt, ctx, 0x14u, argument(ctx, 2), value, argument(ctx, 4));
}

// Virtual +0x18 of the object with a copy of the record; argument 3 is sign-extended from a byte.
void func_08C59CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    call_with_record_209(rt, ctx, 0x18u, argument(ctx, 2), value, argument(ctx, 4));
}

} // namespace st_08C5518C
} // namespace gt::game

GT_DECOMP(0x08C5518Cu, gt::game::st_08C5518C::func_08C5518C, gt::ReturnKind::Word);
GT_DECOMP(0x08C55490u, gt::game::st_08C5518C::func_08C55490, gt::ReturnKind::Word);
GT_DECOMP(0x08C565F4u, gt::game::st_08C5518C::func_08C565F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C575B8u, gt::game::st_08C5518C::func_08C575B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C58450u, gt::game::st_08C5518C::func_08C58450, gt::ReturnKind::Word);
GT_DECOMP(0x08C59278u, gt::game::st_08C5518C::func_08C59278, gt::ReturnKind::Word);
GT_DECOMP(0x08C59328u, gt::game::st_08C5518C::func_08C59328, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59380u, gt::game::st_08C5518C::func_08C59380, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59B90u, gt::game::st_08C5518C::func_08C59B90, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59C3Cu, gt::game::st_08C5518C::func_08C59C3C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59C90u, gt::game::st_08C5518C::func_08C59C90, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59CE4u, gt::game::st_08C5518C::func_08C59CE4, gt::ReturnKind::DoubleWord);
