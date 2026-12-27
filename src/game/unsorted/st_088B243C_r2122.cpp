// Structured rewrites of functions from 088B243C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Redraws the text object a0: retires every plain ASCII character record, links each character with every later equal one,
// then draws the plain ASCII records again. Returns 0, or the left-over low half of the text length when the text is empty.
GT_FUNCTION(0x088B243Cu, func_088B243C, Void, (Game &game, Ptr<Object_088B16E0> object)) {
    Frame frame(game, 0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const Ptr<Object_088B3D38> text = address_of(object->f310);
    func_088B3DE8(game, text, object);
    u32 length = text->f10;
    const u32 records_at = frame.at(0x4u);
    const u32 last_at = frame.at(0x0u);
    u32 records = object->f2DC.f0;
    put(game, records_at, object + 0x2DCu);
    if (length == 0u) {
        return;
    }

    u32 record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (text->f0[i] >= 0) {
            func_088B4740(game, record);
            length = text->f10;
        }
    }

    records = word(game, word(game, records_at));
    const u32 total = length;
    if (total == 0u) {
        return;
    }
    const u32 last = total - 1u;
    put(game, last_at, last);
    if (last != 0u) {
        for (u32 i = 0u; i < last; ++i) {
            if (text->f0[i] < 0) continue;
            const Ptr<Object_088B45BC> start = records + i * 0x400u;
            for (u32 j = i + 1u; j != total; ++j) {
                const Ptr<s8> characters = text->f0;
                const s32 wanted = characters[i];
                const s32 found = characters[j];
                if (wanted == found) {
                    func_088B476C(game, start, records + j * 0x400u);
                }
            }
        }
        records = word(game, word(game, records_at));
        length = text->f10;
    }

    record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (text->f0[i] >= 0) {
            func_088B45BC(game, record);
            length = text->f10;
        }
    }
}

// Sets up the car and screen of entry index (a1) of race self (a0): kind (a2) goes to the info builder,
// hidden (a3, byte) skips the on-screen updates and quiet (t0, byte) skips the last view notification.
GT_FUNCTION(0x088DD144u, func_088DD144, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088921E0_3> index, u32 kind, u32 a3, u32 a4)) {
    Frame frame(game, 0xA0u);
    const Ptr<Object_088E7E94> car = address_of(self->fC0->f0[index]);
    const u32 is_one_at = frame.at(0x50u);
    const u32 entry_at = frame.at(0x54u);
    const u32 hidden_at = frame.at(0x58u);
    const u32 quiet_at = frame.at(0x5Cu);
    put(game, hidden_at, a3 & 0xFFu);
    put(game, quiet_at, a4 & 0xFFu);
    func_088E7F1C(game, car);
    if (func_088E8920(game, car, word(game, hidden_at)) == 0u) return;

    const Ptr<Object_08861CB0_1> race = address_of(self->f4[0u]);
    u32 mode = RaceParameter_start_type(game, race);
    put(game, entry_at, func_088F8D58(game, word(game, self + 0x14Cu), index));
    put(game, is_one_at, car->f1C == 1u ? 1u : 0u);
    u32 full = 1u;
    if (RaceParameter_race_type(game, race) != 0u) {
        full = u8_at(game, word(game, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
    if (word(game, is_one_at) != 0u) {
        const Ptr<Object_088DE24C_2> source = self->f5E8.f28.f2C.f4;
        if (source != 0u && func_088E4860(game, source, index) != 0u) full = 1u;
    }
    const u32 info = frame.at(0x24u);
    const u32 info_2 = frame.at(0x30u);
    func_088D2F9C(game, info);
    s32 laps = 0;
    if (word(game, is_one_at) == 0u || full != 0u) {
        mode = RaceParameter_start_type(game, race);
        if (mode == 2u && RaceParameter_race_type(game, race) == 1u) {
            mode = func_088DB2C8(game, self, index) == 0u ? 1u : 2u;
        }
        if (mode == 0u || mode == 10u || mode == 13u || mode == 14u) {
            func_088E8A44(game, car, 1u);
        } else if (mode == 2u) {
            func_088E8A44(game, car, 3u);
            kind = func_088E7F14(game, car);
        } else {
            func_088E8A44(game, car, 7u);
        }
        func_088D414C(game, frame.at(0u), pointer_cast<Object_088D2A74>(self->f5E8.f28.f10), kind, mode);
        func_088D2FC8(game, info, frame.at(0u));
        laps = s32_at(game, frame.at(0x40u));
        func_088E7FA4(game, car, info, info_2);
    } else {
        func_088E7FEC(game, car, info, info_2);
    }
    func_088E8CC0(game, car);
    self->f598[index].f0 = 1u;
    if (word(game, hidden_at) == 0u) {
        const Ptr<Object_08891080_2> view = word(game, self + 0x148u);
        call_virtual(game, view, 0x24u, {view, index});
    }

    const Ptr<Object_088DC180> screen = word(game, self + 0x130u);
    const Ptr<Object_088D9B9C_table> cars = self->fC0;
    const Ptr<Object_08891080_2> view = word(game, self + 0x148u);
    const s32 other = s8_at(game, index + screen + 0x54u);
    const Ptr<Object_0887B1F4_table_v2> view_table = view->f0;
    const u32 other_state = cars->f0[other].f1C;
    const u32 pick = func_088DD0E4(game, self, index);
    const u32 other_is_one = other_state == 1u ? 1u : 0u;
    call_address(game, view_table->f30, {view, index, info, info_2, other_is_one, pick, word(game, entry_at), self->f5D0});

    if (mode != 12u && laps > 0) {
        const Ptr<Object_08865F04_2> board = word(game, self + 0x14Cu);
        const float shown_speed = float_at(game, frame.at(0x3Cu));
        const s32 limit = signed_of(call_virtual(game, board, 0x34u, {board, index}, {shown_speed}).v0);
        if (limit > 0) laps = limit < laps ? limit : laps;
        const float speed = static_cast<float>(laps) * float_of(0x3E8E38E4u);
        const Ptr<Object_08891080_2> target = word(game, self + 0x148u);
        call_virtual(game, target, 0x44u, {target, index}, {speed});
    }
    const Ptr<Object_088DD144_found> found = func_088F8D58(game, word(game, self + 0x14Cu), index);
    if (found != 0u) found->f10 = 0u;
    const Ptr<Object_088A3710> sound = car->fC;
    func_088DA704(game, self, index);
    func_088DA74C(game, self, index);
    if (signed_of(car->f1FC) < -1) {
        call_virtual(game, sound, 0x60u, {sound});
        func_088DA964(game, self, index);
    }
    const Ptr<Object_088CEF14_4> clock_source = word(game, self + 0x14u);
    const Ptr<Object_088D1858_2> timer = pointer_cast<Object_088D1858_2>(self->f5E8.f28.f8);
    const Ptr<Object_08898918_1> clock = func_088FE518(game, pointer_cast<Object_088FE518>(clock_source));
    const float level = float_at(game, frame.at(0x3Cu));
    u32 running = 1u;
    if (RaceParameter_race_type(game, race) != 1u) {
        running = RaceParameter_race_type(game, race) == 2u ? 1u : 0u;
    }
    func_088E9054(game, car, timer, clock, running, level);

    if (word(game, hidden_at) == 0u) {
        const Ptr<Object_08865F04_2> board = word(game, self + 0x14Cu);
        call_virtual(game, board, 8u, {board, index});
        const Ptr<Object_088DB5CC_1> overlay = self->f5CC;
        if (overlay != 0u) call_virtual(game, overlay, 0x14u, {overlay, index});
    }
    if (self->f5CC != 0u) {
        u32 penalty = RaceParameter_penalty_level(game, race);
        const u32 target = func_088DA588(game, self, index);
        if (word(game, is_one_at) != 0u || target == 0u || call_virtual(game, target, 0x58u, {target}).v0 == 0u) penalty = 0u;
        const Ptr<Object_088DB5CC_1> overlay = self->f5CC;
        call_virtual(game, overlay, 0x28u, {overlay, index, penalty});
        const Ptr<Object_088DB5CC_1> again = self->f5CC;
        call_virtual(game, again, 0x20u, {again, index});
    }
    func_088DAA84(game, self);
    func_088E8C88(game, car);
    if (func_088D5D34(game, race) != 0xFFFFFFFFu) {
        const u64 time = func_088D9C70(game, self);
        func_088E84B8(game, pointer_cast<Object_088E84B8>(car), 0u, static_cast<u32>(time), static_cast<u32>(time >> 32));
    }
    const Ptr<Object_0888B208> marker = word(game, self + 0x134u);
    if (marker != 0u && word(game, hidden_at) == 0u) {
        const Ptr<Object_088DB0AC_table> table = marker->f0;
        const Ptr<Object_088A3710> field_C = car->fC;
        const u32 function = table->f10;
        low_word_before(game, table);
        call_address(game, function, {marker, index, word(game, is_one_at), field_C, word(game, entry_at)});
    }
    const u32 driver = func_088DA588(game, self, index);
    if (driver != 0u && func_088DC858(game, self, index) == 0u &&
        call_virtual(game, driver, 0x58u, {driver}).v0 != 0u) {
        func_088CBFD4(game);
        func_088CB3A4(game);
    }
    if (func_088DA0BC(game, self) == 0u || word(game, quiet_at) != 0u) return;
    const Ptr<Object_08891080_2> view_now = word(game, self + 0x148u);
    const u32 state = car->f1C;
    const Ptr<Object_0887B1F4_table_v2> table = view_now->f0;
    const u32 state_is_one = state == 1u ? 1u : 0u;
    const u32 function = table->f3C;
    low_word_before(game, table);
    call_address(game, function, {view_now, index, state_is_one, driver});
}

} // namespace gt::game
