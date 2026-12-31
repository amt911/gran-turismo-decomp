// Structured rewrites of functions from 08C5518C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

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

} // namespace st_08C5518C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C5518C;

// Constructor with virtual bases: copies the pointers of the source record (argument 1) into the object (argument 0) through the
// offsets at -0xC of its tables, then finishes with 0x08C54A7C on a base, passing argument 2.
GT_FUNCTION(0x08C5518Cu, construct_from_source_record, Word, (Game &game, Ptr<Object_08C5518C> self, Ptr<Object_08C5518C_1> source, u32 option)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    // Every source word is read before the first store through an offset (the objects may overlap).
    const u32 second_table = source->second_table;
    const u32 first_table = source->first_table;
    const u32 third_table = source->third_table;
    const u32 second_offset = word(game, second_table - 0xCu);
    self->f4 = 0u;
    const u32 third_offset = word(game, third_table - 0xCu);
    const u32 first_offset = word(game, first_table - 0xCu);
    const u32 second_value = source->f8;
    const u32 third_value = source->f10;
    const u32 first_value = source->f14;
    put(game, self + second_offset, second_value);
    put(game, self + 8u + third_offset, third_value);
    self->first_table = first_table;
    put(game, self + first_offset, first_value);

    const u32 table = self->first_table;
    const u32 last_value = source->f18;
    const u32 base_offset = word(game, table - 0xCu);
    self->f8 = last_value;

    return Ios_init(game, self + base_offset, option);
}

// Constructor of the object in argument 0: fills it from the table of tables at 0x08CDB0E0, builds the member at +0xC with
// 0x08B6543C and goes on in 0x08B64654.
GT_FUNCTION(0x08C55490u, destroy_and_delete, Void, (Game &game, Ptr<Object_08C550E4> self)) {
    {
        const Ptr<Object_08C55490_layout> layout = pointer_cast<Object_08C55490_layout>(&g_stream_object_layout);
        const u32 member_table = layout->member_table;
        const u32 main_table = layout->main_table;
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 member_offset = word(game, member_table - 0xCu);
        const u32 main_offset = word(game, main_table - 0xCu);
        const u32 main_value = layout->main_value;
        const u32 member_value = layout->f10;
        const Ptr<Object_08C55490_member_base> member_base = self + member_offset;
        const Ptr<Object_08C55490_main_base> main_base = self + main_offset;
        self->member_method_table = member_table;
        member_base->member_value = member_value;
        self->f4 = 0u;
        self->main_method_table = main_table;
        main_base->f0 = main_value;
        self->part.method_table = methods_08CDB088;
        destroy_callback_list_and_reference(game, address_of(self->part));
    }
    operator_delete(game, self);
}

// Guarded call on the object in argument 0: the method at +0x18 of its base's member at +0x78. Returns 0 when it answers
// something other than -1; -1 otherwise, setting bit 0 of the base's state when the method itself answered -1.
GT_FUNCTION(0x08C565F4u, flush_stream_buffer, Word, (Game &game, Ptr<u32> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    if (local_0 == 0u) {
        return 0xFFFFFFFFu;
    }
    return catching(game, [&]() -> u32 {
        const Ptr<Object_08C565F4_base> base = object + word(game, *object - 0xCu);
        const u32 member = base->f78;
        if (member == 0u) {
            return 0xFFFFFFFFu;
        }
        if (call_virtual(game, member, 0x18u, {member, 0xFFFFFFFFu}).v0 != 0xFFFFFFFFu) {
            return 0u;
        }
        const Ptr<Object_08C565F4_state_base> state_base = object + word(game, *object - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(state_base), state_base->flags | 1u);
        return 0xFFFFFFFFu;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return 0xFFFFFFFFu;
    });
}

// Passes argument 1 to 0x08B6065C on the member at +0x78 of the base of the object in argument 0, when its guard allows it.
// On failure (no argument 1, or the call answers 0) sets bit 2 of the base's state. Returns the object.
GT_FUNCTION(0x08C575B8u, write_stream_buffer, Word, (Game &game, Ptr<u32> object, Ptr<Object_08B6065C_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 0u);
    return catching(game, [&]() -> u32 {
        bool failed = source == 0u;
        if (local_0 != 0u && source != 0u) {
            const Ptr<Object_08C575B8_base> base = object + word(game, *object - 0xCu);
            failed = copy_stream_buffer(game, base->f78, source) == 0u;
        }
        if (failed) {
            const Ptr<Object_08C575B8_state_base> state_base = word(game, *object - 0xCu) + object;
            Ios_clear(game, pointer_cast<Object_08C54CFC>(state_base), state_base->f14 | 4u);
        }
        return object;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception, 4u);
        return object;
    });
}

// Calls the virtual at +0xC of the object in argument 0 with stack copies of the word pairs at arguments 1 and 2 and the low
// byte of argument 3. Returns what it returns.
GT_FUNCTION(0x08C59278u, func_08C59278, Word, (Game &game, Ptr<Object_08C59278> object, Ptr<Object_08C59278_1> first_pair, Ptr<Object_08C59278_2> second_pair, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    const Ptr<Object_08C59278_table> table = object->method_table;
    const u32 second_low = second_pair->f0;
    const u32 first_high = first_pair->high_part;
    const u32 first_low = first_pair->low_part;
    const u32 second_high = second_pair->high_part;
    const u32 method = table->method;
    put(game, frame.at(0x14u), first_high);
    put(game, frame.at(0x10u), first_low);
    local_8[1] = second_high;
    local_8[0] = second_low;
    return call_pointer(game, method, {object, frame.at(0x10u), address_of(local_8[0]), mode}).v0;
}

} // namespace gt::game

