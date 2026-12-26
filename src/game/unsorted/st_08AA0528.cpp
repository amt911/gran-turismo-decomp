// Structured rewrites of functions from 08AA0528 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0528 {

using namespace gt::game::structured;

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

} // namespace st_08AA0528
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA0528;

// Formats `argument` into the text at frame+8, parses it with a temporary stream, runs the lookup pipeline and stores
// the resulting value at `out`. Returns 1 when a value was stored, 0 otherwise.
GT_FUNCTION(0x08AA0528u, func_08AA0528, Void, (Game &game, u32 out, u32 text_arg)) {
    Frame frame(game, 0x40u);
    func_08B85EB8(game, frame.at(0x8u), text_arg, frame.at(0x1u));
    const u32 handle = func_08A69530(game, frame.at(0x8u));
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, header);
    }
    if (handle != 0u) {
        func_08A9DD14(game, frame.at(0xCu));
        func_08A85C88(game, frame.at(0x10u));
        const u32 key = word(game, frame.at(0xCu));
        if (key == 0u) gt_core_null_object_check(game);
        const u32 entry_slot = func_08A9BD30(game, key);
        const u32 entry = word(game, entry_slot);
        if (entry == 0u) gt_core_null_object_check(game);
        func_08A69B3C(game, frame.at(0x4u), text_arg);
        func_08A7BFD0(game, entry, frame.at(0x10u), frame.at(0x4u));
        func_08A69D68(game, frame.at(0x4u));
        const u32 pending = word(game, frame.at(0x10u));
        if (pending != 0u) {
            const u32 stored = func_08A855E8(game, pending);
            put(game, out, stored);
        }
        gt_core_holder_destroy(game, frame.at(0x10u));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
}

// Fills a scratch record, parses first..third into it, and if that succeeds with a value, converts it and stores the result at
// `out`. Returns 1 when stored, 0 otherwise; the scratch is released either way.
GT_FUNCTION(0x08AA0984u, func_08AA0984, Void, (Game &game, u32 out, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    func_08A85C88(game, frame.at(0u));
    const u32 answer = func_08AA0690(game, frame.at(0u), first, second, third);
    if (answer != 0u) {
        const u32 value = word(game, frame.at(0u));
        if (value != 0u) {
            const u32 stored = func_08A855E8(game, value);
            put(game, out, stored);
        }
    }
    gt_core_holder_destroy(game, frame.at(0u));
}

// Depending on the flag at *second, creates an integer object (value 1 or 0) in a local holder, resets `self` to it when
// self is not the holder, and releases the holder.
GT_FUNCTION(0x08AA0D0Cu, adhoc_init_29CDAC_nilp, Word, (Game &game, u32 self, u32, u32 a2)) {
    const u32 flag = word(game, a2);
    Frame frame(game, 0x20u);
    const u32 holder = flag == 0u ? frame.at(4u) : frame.at(0u);
    const u32 value = flag == 0u ? 1u : 0u;
    adhoc_new_integer_object(game, holder, value);
    if (self != holder) gt_core_holder_reset(game, self, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

// Calls the object's virtual slot 0x110 with (object, &byte, 1) and stores at first whether the byte came back non-zero.
GT_FUNCTION(0x08AA191Cu, func_08AA191C, Void, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0u), 1u});
    put8(game, out, s8_at(game, frame.at(0u)) != 0 ? 1u : 0u);
}

// Stores the 16-bit `value` big-endian in a frame buffer and passes it to the object's virtual slot 0x10C with length 2.
GT_FUNCTION(0x08AA19DCu, func_08AA19DC, Void, (Game &game, u32 self, u32 a1)) {
    const s32 value = static_cast<s16>(a1);
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 2u; ++i) put8(game, frame.at(i), static_cast<u32>(value >> (8 - 8 * static_cast<s32>(i))));
    call_virtual(game, self, 0x10Cu, {self, frame.at(0u), 2u});
}

// Reads 4 bytes through the stream's virtual slot 0x110 into a frame buffer, assembles them big-endian into a word and
// stores that word at `out`; v0 is the word.
GT_FUNCTION(0x08AA1C2Cu, func_08AA1C2C, Void, (Game &game, u32 a0, u32 out)) {
    Frame frame(game, 0x20u);
    call_virtual(game, a0, 0x110u, {a0, frame.at(0u), 4u});
    put(game, out, 0u);
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value = (value << 8u) | u8_at(game, frame.at(i));
    put(game, out, value);
}

// Reads a big-endian float word with 0x08AA1C2C into a frame slot and stores it as a float at first.
GT_FUNCTION(0x08AA1E74u, func_08AA1E74, Void, (Game &game, u32 a0, u32 out)) {
    Frame frame(game, 0x20u);
    func_08AA1C2C(game, a0, frame.at(0u));
    const float value = float_at(game, frame.at(0u));
    put(game, out, bits_of(value));
}

// Calls the object at *a0's virtual slot 0x44 (reporting 0x08CB2B50 when it is null).
GT_FUNCTION(0x08AA29A8u, func_08AA29A8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, a0);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x44u, {object}).v0;
}

// Initialises the object's string member at self+4 from a local one and releases the local's representation unless it is
// the empty one.
GT_FUNCTION(0x08AA4330u, func_08AA4330, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 empty_rep = 0x08D74FD0u;
    put(game, self + 4u, empty_rep + 0xCu);
    put(game, self, 0u);
    func_08B864EC(game, self + 4u, 0x80u);
    func_08AA45F8(game, frame.at(4u));
    func_08B855E0(game, self + 4u, frame.at(4u));
    const u32 data = word(game, frame.at(4u));
    const u32 rep = data - 0xCu;
    if (rep != empty_rep) {
        const u32 remaining = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, rep);
    }
}

// Builds a descriptor at `out`: creates a 0x38-byte record, installs it, and registers six callback pairs on the object
// at *out. Returns `out`.
GT_FUNCTION(0x08AA4468u, func_08AA4468, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    func_08A69B3C(game, frame.at(0u), 0x08CB2CDCu);
    const u32 record = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, record, frame.at(0u));
    put(game, frame.at(4u), record);
    func_08A76AB4(game, out, frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    const auto register_callback = [&game, out](u32 name, u32 function) {
        const u32 object = word(game, out);
        if (object == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, object, name, function);
    };
    register_callback(0x08CB2CECu, 0x08AA575Cu);
    register_callback(0x08CB2CF8u, 0x08AA53C4u);
    register_callback(0x08CB2D04u, 0x08AA4B5Cu);
    register_callback(0x08CB2D10u, 0x08AA4A54u);
    register_callback(0x08CB2D1Cu, 0x08AA49B8u);
    register_callback(0x08CB2D2Cu, 0x08AA48E0u);
}

} // namespace gt::game

GT_DECOMP(0x08AA08B8u, gt::game::st_08AA0528::func_08AA08B8, gt::ReturnKind::Word);
