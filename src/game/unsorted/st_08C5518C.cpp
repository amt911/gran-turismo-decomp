// Structured rewrites of functions from 08C5518C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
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

namespace gt::game {

using namespace structured;
using namespace st_08C5518C;

// Constructor with virtual bases: copies the pointers of the source record (argument 1) into the object (argument 0) through the
// offsets at -0xC of its tables, then finishes with 0x08C54A7C on a base, passing argument 2.
GT_FUNCTION(0x08C5518Cu, func_08C5518C, Word, (Game &game, u32 self, u32 source, u32 option)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    // Every source word is read before the first store through an offset (the objects may overlap).
    const u32 second_table = word(game, source + 4u);
    const u32 first_table = word(game, source);
    const u32 third_table = word(game, source + 0xCu);
    const u32 second_offset = word(game, second_table - 0xCu);
    put(game, self + 4u, 0u);
    const u32 third_offset = word(game, third_table - 0xCu);
    const u32 first_offset = word(game, first_table - 0xCu);
    const u32 second_value = word(game, source + 8u);
    const u32 third_value = word(game, source + 0x10u);
    const u32 first_value = word(game, source + 0x14u);
    put(game, self + second_offset, second_value);
    put(game, self + 8u + third_offset, third_value);
    put(game, self, first_table);
    put(game, self + first_offset, first_value);

    const u32 table = word(game, self);
    const u32 last_value = word(game, source + 0x18u);
    const u32 base_offset = word(game, table - 0xCu);
    put(game, self + 8u, last_value);

    return func_08C54A7C(game, self + base_offset, option);
}

// Constructor of the object in argument 0: fills it from the table of tables at 0x08CDB0E0, builds the member at +0xC with
// 0x08B6543C and goes on in 0x08B64654.
GT_FUNCTION(0x08C55490u, func_08C55490, Void, (Game &game, u32 self)) {
    {
        const u32 layout = 0x08CDB0E0u;
        const u32 member_table = word(game, layout + 0xCu);
        const u32 main_table = word(game, layout + 4u);
        Frame frame(game, 0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 member_offset = word(game, member_table - 0xCu);
        const u32 main_offset = word(game, main_table - 0xCu);
        const u32 main_value = word(game, layout + 8u);
        const u32 member_value = word(game, layout + 0x10u);
        const u32 member_base = self + member_offset;
        const u32 main_base = self + main_offset;
        put(game, self + 8u, member_table);
        put(game, member_base + 8u, member_value);
        put(game, self + 4u, 0u);
        put(game, self, main_table);
        put(game, main_base, main_value);
        put(game, self + 0xCu, 0x08CDB088u);
        func_08B6543C(game, self + 0xCu);
    }
    func_08B64654(game, self);
}

// Guarded call on the object in argument 0: the method at +0x18 of its base's member at +0x78. Returns 0 when it answers
// something other than -1; -1 otherwise, setting bit 0 of the base's state when the method itself answered -1.
GT_FUNCTION(0x08C565F4u, func_08C565F4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    func_08C55FDC(game, frame.at(0u), object, 1u);
    if (u8_at(game, frame.at(0u)) == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 base = object + word(game, word(game, object) - 0xCu);
    const u32 member = word(game, base + 0x78u);
    if (member == 0u) {
        return 0xFFFFFFFFu;
    }
    if (call_virtual(game, member, 0x18u, {member, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) {
        return 0u;
    }
    const u32 state_base = object + word(game, word(game, object) - 0xCu);
    func_08C54CFC(game, state_base, word(game, state_base + 0x14u) | 1u);
    return 0xFFFFFFFFu;
}

// Passes argument 1 to 0x08B6065C on the member at +0x78 of the base of the object in argument 0, when its guard allows it.
// On failure (no argument 1, or the call answers 0) sets bit 2 of the base's state. Returns the object.
GT_FUNCTION(0x08C575B8u, func_08C575B8, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    func_08C55FDC(game, frame.at(0u), object, 0u);
    bool failed = source == 0u;
    if (u8_at(game, frame.at(0u)) != 0u && source != 0u) {
        const u32 base = object + word(game, word(game, object) - 0xCu);
        failed = func_08B6065C(game, word(game, base + 0x78u), source) == 0u;
    }
    if (failed) {
        const u32 state_base = word(game, word(game, object) - 0xCu) + object;
        func_08C54CFC(game, state_base, word(game, state_base + 0x14u) | 4u);
    }
    return object;
}

// Calls the virtual at +0xC of the object in argument 0 with stack copies of the word pairs at arguments 1 and 2 and the low
// byte of argument 3. Returns what it returns.
GT_FUNCTION(0x08C59278u, func_08C59278, Word, (Game &game, u32 object, u32 first_pair, u32 second_pair, u32 a3)) {
    const u32 mode = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 table = word(game, object);
    const u32 second_low = word(game, second_pair);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 first_low = word(game, first_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 method = word(game, table + 0xCu);
    put(game, frame.at(0x14u), first_high);
    put(game, frame.at(0x10u), first_low);
    put(game, frame.at(0xCu), second_high);
    put(game, frame.at(8u), second_low);
    return call_pointer(game, method, {object, frame.at(0x10u), frame.at(8u), mode}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08C59328u, gt::game::st_08C5518C::func_08C59328, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59380u, gt::game::st_08C5518C::func_08C59380, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59B90u, gt::game::st_08C5518C::func_08C59B90, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59C3Cu, gt::game::st_08C5518C::func_08C59C3C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59C90u, gt::game::st_08C5518C::func_08C59C90, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59CE4u, gt::game::st_08C5518C::func_08C59CE4, gt::ReturnKind::DoubleWord);
