// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCE.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54_r2185 {

using namespace gt::game::structured;

} // namespace st_08BCCA54_r2185
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54_r2185;

// Constructor: allocates a 0x4B0-byte object, initialises all its members with their defaults and stores it in the holder
// at a0 (object at +0, zero at +4, flag byte at +8). Returns the holder,
// which lives in the frame (sp+4) and is read again from there at every use, as is the address object+0x458 (sp+0).
GT_FUNCTION(0x08BCCA54u, Class_08CC43B8_construct, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(4u), holder);
    Saved(game.rt, game.ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u},
                           {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const Ptr<Object_08BCCA54_object> object = static_cast<u32>(operator_new(game, 0x4B0u));
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    object->f4 = 1.0f;
    func_08BA22D4(game);
    object->f8 = 0.9f;
    func_08BA21E4(game);
    object->fC = 1000.0f;
    func_08BA20F4(game);
    object->f10 = 1.0f;
    func_08BA2004(game);
    object->f14 = 0u;
    func_08BA1F14(game);
    object->f18 = 200.0f;
    func_08BA1E24(game);
    object->f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    object->f30 = 100.0f;
    func_08BA1588(game);
    object->f34 = 1000.0f;
    func_08BA1498(game);
    object->f38 = 0u;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, object + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    init_static_sized_once_2(game);
    object->f3EC = 1.0f;
    object->f3F0 = 1.0f;
    object->f3F4 = 1.0f;
    object->f3F8 = 0.5f;
    put(game, frame.at(0u), object + 0x458u);
    init_1004_byte_static_object(game);
    init_static_plain_once_2(game);
    init_4_byte_static_object(game);
    init_8_byte_static_object(game);
    init_12_byte_static_object(game);
    init_16_byte_static_object(game);
    init_20byte_static_object(game);
    init_24byte_static_object(game);
    init_28byte_static_object(game);
    init_32byte_static_object(game);
    init_36byte_static_object(game);
    object->f420 = 0.1f;
    object->f408 = 0.1f;
    object->f410 = 0.1f;
    object->f418 = 0.1f;
    object->f41C = 0.5f;
    object->f3FC = 1.0f;
    object->f400 = 0.5f;
    object->f404 = 0.5f;
    object->f40C = 0.5f;
    object->f414 = 0.5f;
    init_1020_byte_static_object(game);
    init_static_sized_once(game);
    init_static_object_once_2(game);
    object->f424 = 0u;
    object->f430 = 1.0f;
    object->f428 = 0u;
    object->f42C = 0u;
    object->f434 = 1.0f;
    init_1060_byte_static_object(game);
    init_default_color_values(game);
    init_1080_byte_static_object(game);
    init_default_color_values(game);
    init_1096_byte_static_object(game);
    init_default_color_values(game);
    init_1112_byte_static_object(game);
    init_default_color_values(game);
    init_1128_byte_static_object(game);
    init_default_color_values(game);
    init_1144_byte_static_object(game);
    init_default_color_values(game);
    init_1160_byte_static_object(game);
    func_08BBA1DC(game);
    init_1176_byte_static_object(game);
    init_static_plain_once(game);
    object->f49C = 100.0f;
    init_static_object_four(game);
    object->f4A0 = 1000.0f;
    init_static_object_eight(game);
    object->f4A4 = 0u;
    init_static_object_once(game);
    object->f4A8 = 0u;
    init_1180_byte_static_object(game);
    object->f4AC = 0u;
    const Ptr<Object_08B9BD70> target = word(game, frame.at(4u));
    target->f0 = 0u;
    const Ptr<Object_08BCCA54_fields> fields = word(game, frame.at(4u));
    fields->f4 = 0u;
    fields->f8 = 0u;
    wrap_static_object_record_handle(game, target, object, 0u);
    put8(game, word(game, frame.at(4u)) + 8u, 1u);
    return word(game, frame.at(4u));
}

// Calls 0x089D76A8 on a scratch object in the frame, then takes the record at index of the vector at self+0xA8 (40-byte records).
// Below the record count (the exact division by 40) it goes to 0x08BE5DC0, otherwise index minus the count goes to 0x08BE6DB8. The scratch object
// gets the vtable 0x08CCE6E0 and 0x089D6684 destroys it; that call's result is returned.
GT_FUNCTION(0x08BE7134u, mScalarInterpolator_resize_records, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    const Ptr<Object_08BE5A78> container = address_of(self->records);
    const u32 vtable = methods_08CCE6E0;
    GT_FRAME(0x40u);
    const u32 temporary = frame.at(0u);
    Class_08CCF440_construct_2(game, temporary);
    const Ptr<Object_08BE58C0_result> begin = pointer_cast<Object_08BE58C0_result>(self->records.begin);
    const Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(container->end);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    const u32 limit = count * 0xCCCCCCCDu;  // the low word: exact division by 5
    const Ptr<Object_08BE58C0_result> element = begin + index * 40u;
    put(game, temporary, vtable);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    if (index < limit) {
        erase_40byte_record_range(game, container, pointer_cast<Object_089A0774>(element), pointer_cast<Object_08BE5DC0_2>(end));
    } else {
        fill_insert_elements(game, container, pointer_cast<Object_08BE5DC0_2>(end), index - limit, temporary);
    }
      // v0 holds the vtable when the destroy call starts
    put(game, temporary, vtable);
    return func_089D6684(game, temporary);
}

} // namespace gt::game

