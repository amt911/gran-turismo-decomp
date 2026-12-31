// Structured rewrites of functions from 0882D758 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds an 8-byte holder for the byte `kind` (named) and makes it the one of `self` (a0) at +0x14: the old helper at +0x18
// releases the previous holder and is replaced by the static one at 0x08D751E8, set up once.
GT_FUNCTION(0x08857FC4u, reset_car_parameter, Void, (Game &game, Ptr<Object_08857FC4> self, u32 named)) {
    const u32 kind = named & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_0881AFA0_1> holder = static_cast<u32>(operator_new(game, 8u));
    create_car_parameter(game, holder, kind);
    const Ptr<Object_0881AFA0_1> current = self->current;
    if (holder == current) return;
    const Ptr<Object_08B859C4_1> helper = self->helper;
    if (helper != 0u) {
        call_virtual(game, helper, 0u, {helper, current});
        self->helper = 0u;
        self->current = 0u;
    }
    self->current = holder;
    const Ptr<s8> guard = &g_08D751E0;
    const Ptr<Object_08B859C4_1> static_helper = pointer_cast<Object_08B859C4_1>(&g_car_parameter_methods);
    const s32 initialised = *guard;
    if (initialised == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        static_helper->method_table = methods_08CBF2D8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->helper = static_helper;
}

// For the record a1 of the table behind a0 (unless its id is -1): offers its two entries to 0x08860FF8, and when fewer than
// two were there, offers the two spare ones and stores those accepted.
GT_FUNCTION(0x0885CA48u, store_account_driver_parameters, Void, (Game &game, Ptr<Object_0885CA48> self, u32 record_index)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885CA48_table> table = self->account_driver_parameter_table;
    const Ptr<Object_0885D4CC> record = table->records + record_index * 392u;
    const u32 id = record->id;
    if (id == 0xFFFFFFFFu) {
        return;
    }
    s32 count = 0;
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const Ptr<Object_0885C1D0_3> entry = get_account_driver_parameter_2(game, record, slot);
        if (entry != 0u) {
            set_entry_driver_parameter_2(game, self->f4, id, static_cast<u32>(count), entry);
            ++count;
        }
    }
    if (count >= 2) {
        return;
    }
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const Ptr<Object_0885C1D0_3> entry = get_spare_driver_parameter(game, record, slot);
        if (entry != 0u) {
            set_entry_driver_parameter_2(game, self->f4, id, static_cast<u32>(count), entry);
            apply_column_to_row(game, record, static_cast<u32>(count), slot);
            ++count;
        }
    }
}

} // namespace gt::game
