// Structured rewrites of functions from 089424EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089424EC {

using namespace gt::game::structured;

} // namespace st_089424EC
} // namespace gt::game

namespace gt::game {

using namespace structured;

// For channel a1 (1..6) of the table object a0: when 0x089445D8 answers > 0, adds rate * a2 to the channel's signed level and
// stores the old limit if it is below that sum, else the larger of the sum and the channel's other limit.
GT_FUNCTION(0x0894499Cu, func_0894499C, Void, (Game &game, Ptr<Car> table, s32 channel, u32 weight)) {
    Frame frame(game, 0x20u);
    const Ptr<CarState> levels = table->state;
    if (channel <= 0 || channel >= 7) return;
    if (signed_of(func_089445D8(game, table, static_cast<u32>(channel))) <= 0) return;
    const u32 index = static_cast<u32>(channel) - 1u;
    const Ptr<Object_0894499C_cell> cell = levels + index;
    const u32 level = static_cast<u32>(cell->f540);
    const u32 rate = static_cast<u32>(s8_at(game, 0x08CF2AE0u + index));
    const s32 sum = signed_of(level + rate * weight);
    s32 limit, floor;
    if (index == 1u) {
        const Ptr<Object_0893EB08> record = address_of(table->record->f270);
        limit = signed_of(record->f17);
        floor = signed_of(record->f16);
    } else {
        limit = s8_at(game, 0x08CF2AE8u + index);
        floor = s8_at(game, 0x08CF2AF0u + index);
    }
    const s32 larger = sum > floor ? sum : floor;
    cell->f540 = static_cast<u32>(limit < sum ? limit : larger);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089424EC;

// Looks something up with 0x08944A70(a0..a3), configures the result and a1 by a3, then continues in 0x089426C4 with a0, a1,
// the result and a2.
GT_FUNCTION(0x08944100u, func_08944100, Void, (Game &game, Ptr<CarRecord> a0, Ptr<Object_0893C2C0> a1, u32 a2, u32 a3)) {
    const Ptr<CarRecord> first = a0;
    const Ptr<Object_0893C2C0> second = a1;
    const u32 third = a2;
    const u32 kind = a3;
    u32 found;
    {
        Frame frame(game, 0x20u);
        found = func_08944A70(game);
        func_089466A0(game, found, kind, (kind + 1u) != 0u ? 1u : 0u);
        func_08957478(game, second, 0x7Fu, kind);
    }
    func_089426C4(game, first, second, 0u, 0u, 0x7Fu, found, third);
}

// For the four records of object a0: takes the length of the pair at +0x2C / +0x30, stores a 0..1 intensity at +0x70 and,
// when it is not zero, the result of 0x08B4A430(-first, second) at +0x28 (else 0).
GT_FUNCTION(0x08946C70u, func_08946C70, Void, (Game &game, Ptr<Car> object)) {
    Frame frame(game, 0x30u);
    const float slope = float_of(0x3ECCCCCDu);  // 0.4
    const float high = float_of(0x4031C71Du);   // 2.7778
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_08946C70_record> record = func_08955300(game, object, index);
        const float along = record->f30;
        const float across = record->f2C;
        const float length = func_08B49D7C(game, across * across + along * along);
        float intensity = 1.0f;
        if (!(high <= length)) {
            const float low = float_of(0x3E8E38E4u);  // 0.2778
            intensity = length <= low ? 0.0f : (length - low) * slope;
        }
        record->f70 = intensity;
        float angle = 0.0f;
        if (!(intensity == 0.0f)) angle = func_08B4A430(game, -across, along);
        record->f28 = angle;
    }
}

// Adds the magnitudes of the float at +0x34 of records 0 and 1 of a0, stores a level derived from their mean at a1 and
// returns a quarter of the float at +0x5F4 of the car (word at a0 + 8).
GT_FUNCTION(0x08947918u, func_08947918, Float, (Game &game, Ptr<Car> object, Ptr<float> out)) {
    Frame frame(game, 0x30u);
    const Ptr<CarState> car = object->state;
    float total = 0.0f;
    for (u32 index = 0u; index != 2u; ++index) {
        const Ptr<Object_08947918_record> record = func_08955300(game, object, index);
        float value = record->f34;
        if (value < 0.0f) value = -value;
        total = total + value;
    }
    *out = total * 0.5f * float_of(0x3C449BA5u) + float_of(0x3ECCCCCDu);
    return car->f5F4 * 0.25f;
}

// Adds f12, scaled by the global factor at 0x08CF2EC0, to the signed byte at +0x77D of the object at a0 + 8, clamped to
// -100..100.
GT_FUNCTION(0x08947B50u, func_08947B50, Void, (Game &game, Ptr<Car> a0, float f0)) {
    const float factor = float_at(game, 0x08CF2EC0u);
    const Ptr<Object_0893F010_base> block = address_of(a0->state->f778);
    const u32 current = static_cast<u32>(s8_at(game, block + 5u));
    const u32 delta = static_cast<u32>(gt::trunc_word(psp_mul(factor, f0)));
    const s32 sum = signed_of(current + delta);
    s32 clamped = 100;
    if (sum < 101) clamped = sum < -100 ? -100 : static_cast<s8>(sum);
    put8(game, block + 5u, static_cast<u32>(clamped));
}

// Unless 0x0895E3F4(a0) answers -1, updates the state bytes +0x5F9 / +0x74F of the car at a0 + 8 from that answer and
// continues in 0x0895DCAC(a0, answer).
GT_FUNCTION(0x08949F44u, func_08949F44, Void, (Game &game, Ptr<Car> object)) {
    u32 wanted;
    {
        Frame frame(game, 0x20u);
        const Ptr<CarState> car = object->state;
        wanted = func_0895E3F4(game, object);
        if (wanted == 0xFFFFFFFFu) return;
        const u32 state = car->f5F9;
        if (state != 0u) {
            if (wanted == 0u || car->f5F8 == 0u) {
                car->f5F9 = 2u;
            } else {
                const u32 answer = func_0895BBB4(game, address_of(object->record->f270));
                if (answer == 0u) car->f5F9 = 3u;
                const s32 current = signed_of(car->f5F8);
                if (current < signed_of(wanted)) {
                    car->f74F = 1u;
                } else {
                    const bool lower = signed_of(wanted) < current;
                    if (lower) car->f74F = 0xFFu;
                }
            }
        }
    }
    func_0895DCAC(game, object, wanted);
}

// Builds the array of a1 elements (0x2100 bytes each, count stored before the first) for the container a0: constructs each
// element, stores the array at +4 and the count at +8, then clears words +4 and +8 of every element.
GT_FUNCTION(0x0894CD28u, func_0894CD28, Void, (Game &game, Ptr<World> container, u32 count)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_0894CD28_block> block = static_cast<u32>(func_08B6461C(game, count * 0x2100u + 8u));
    const Ptr<Object_08BDFFB0> elements = address_of(block->f8);
    block->f4 = count;
    if (count != 0u) {
        for (u32 index = 0u; index != count; ++index) {
            const Ptr<Object_08BDFFB0> element = elements + index * 0x2100u;
            element->f0 = 0x08CC6828u;
            element->f8 = 0u;
            func_08958324(game, element + 0x19B0u);
            for (u32 part = 0u; part != 4u; ++part) func_089545BC(game, address_of(element->f1E70[part]));
            func_08949AEC(game, address_of(element->f2000));
        }
    }
    container->f4 = elements;
    container->f8 = count;
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 offset = index * 0x2100u;
        put(game, container->f4 + offset + 4u, 0u);
        const Ptr<Object_0894CD28_element> element = container->f4 + offset;
        element->f8 = 0u;
    }
}

// Updates the type byte (+3 of the record) of entry a1 of the list a0 to what 0x0894D2C0(a2) says, notifying the list when
// type 4 is left or entered; with a3 != 0 also calls 0x089405AC(entry, a3, t0). Returns 1, or 0 when it cannot.
GT_FUNCTION(0x0894D9D0u, func_0894D9D0, Word, (Game &game, Ptr<World> a0, u32 a1, u32 a2, Ptr<Object_08940218_1> a3, Ptr<Object_088A6068_1> a4)) {
    const Ptr<World> list = a0;
    const u32 index = a1;
    const u32 source = a2;
    const Ptr<Object_08940218_1> extra = a3;
    const Ptr<Object_088A6068_1> extra_option = a4;
    Frame frame(game, 0x20u);
    if (signed_of(index) >= signed_of(list->f8)) {
        return 0u;
    }
    const Ptr<Object_08BDFFB0> system = func_0894CF40(game, a0, a1);
    if (system->f4 == 0u) {
        return 0u;
    }
    const Ptr<Car> entry = func_0894CFF8(game, list, index);
    const Ptr<CarState> record = entry->state;
    const u32 type = func_0894D2C0(game, source);
    const s32 old_type = record->f3;
    if (type != static_cast<u32>(old_type)) {
        if (old_type == 4) {
            func_08958DF8(game, list, index);
        } else if (type == 4u) {
            func_08958E98(game, list, index);
        }
        record->f3 = type;
    }
    if (extra != 0u) {
        func_089405AC(game, entry, extra, extra_option);
        return 1u;
    }
    return 1u;
}

} // namespace gt::game

