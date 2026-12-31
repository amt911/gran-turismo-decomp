// Structured rewrites of functions from 0887B768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887B768_r2119 {

using namespace gt::game::structured;

namespace {

// The epilogue of 08891F04: s0-s6, fp and ra come back from their frame slots, whatever the callees left in them.
static void restore_saved_r2119(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + i * 4u));
    ctx.gpr[30] = word(rt, frame.at(0x2Cu));
    ctx.gpr[31] = word(rt, frame.at(0x30u));
}

} // namespace

} // namespace st_0887B768_r2119
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887B768_r2119;

// Reserves the first free slot (below the pool's count at +0xC) of the pool at a0 for the argument a1, builds its handle
// through 0x088A26E0, marks the bit, bumps the pool's +0x24 counter and notifies the pool's virtuals (0x24, 0x30) and 0x088A1854.
// Returns the slot index, or -1 when the pool is full or the handle failed.
GT_FUNCTION(0x0887B768u, add_car_to_free_slot, Word, (Game &game, Ptr<Object_0887AA74> pool, Ptr<Object_08838DA8_1> source)) {
    Frame frame(game, 0x40u);
    const s32 count = s32_at(game, pool + 0xCu);
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<u32> bitmap = address_of(pool->bitmap[0u]);
    u32 slot = 0u;
    for (;;) {
        if (slot == 0x18u) break;
        if ((bitmap[slot >> 5] & (1u << (slot & 31u))) == 0u) break;
        slot += 1u;
        if (slot == static_cast<u32>(count)) {
            return 0xFFFFFFFFu;
        }
    }
    const u32 scratch = frame.at(0xCu);
    create_car_parameter(game, scratch, 0u);
    set_car_code_2(game, scratch, source);
    put(game, frame.at(0u), 0u);
    put8(game, frame.at(8u), 0u);
    put8(game, frame.at(9u), 1u);
    put(game, frame.at(4u), scratch);
    const Ptr<Object_088A3710> handle = create_car_in_free_slot(game, word(game, pool), slot, frame.at(0u));
    const u32 record = pool + slot * 0x38u;
    pool->slot_objects[slot].f0 = handle;
    release_info_and_object(game, scratch);
    if (pool->slot_objects[slot].f0 == 0u) {
        return 0xFFFFFFFFu;
    }
    if (slot < 0x18u) {
        const Ptr<u32> cell = address_of(bitmap[slot >> 5]);
        *cell |= (1u << (slot & 31u));
    }
    const u32 counter = word(game, pool + 0x24u);
    put(game, pool + 0x24u, with_bit_field(counter, (counter << 2 >> 2) + 1u, 0u, 30u));
    rebuild_two_position_entries(game, record + 0x2Cu, 0u, 0u);
    put(game, frame.at(0u), g_08C89830);
    put(game, frame.at(4u), g_08C89834);
    put(game, frame.at(8u), g_08C89838);
    put(game, frame.at(0xCu), g_08C89824);
    put(game, frame.at(0x10u), g_08C89828);
    put(game, frame.at(0x14u), g_08C8982C);
    const Ptr<Object_08891080_2> owner = word(game, pool);
    call_virtual(game, owner, 0x24u, {owner, slot, word(game, frame.at(0u)), owner, word(game, frame.at(4u)), word(game, frame.at(8u)), word(game, frame.at(0x14u))});
    const Ptr<Object_08891080_2> reloaded = word(game, pool);
    call_virtual(game, reloaded, 0x30u, {reloaded, slot, frame.at(0u), scratch, 0u, 0u, 0u, word(game, pool + 8u)});
    place_active_element_car(game, word(game, pool), slot, frame.at(0u), float_at(game, frame.at(0x10u)));
    return slot;
}

// self = manager, key, ids = u16 id list, count, mode, flag: when 0x088D4C50(word(self+4)+4) is zero, activates the listed
// objects (flag picks the second virtual slot); then for each id (stopping after the first report) resolves a code through
// 0x088D6204 and the 0x0889410C limits and posts a 0x0D record through 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888C750u, Class_08CC1B78_report_finished_entries, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key, Ptr<u16> ids, u32 given_count, u32 given_mode_word, u32 flag_word)) {
    const u32 given_mode = given_mode_word & 0xFFu;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0xE0u);
    put(game, frame.at(0xA0u), key);
    put(game, frame.at(0xA4u), given_count);
    put(game, frame.at(0xA8u), given_mode);
    const u32 checked = RaceParameter_endless(game, address_of(self->entry_list->course_codes[0u]));
    const s32 count = s32_at(game, frame.at(0xA4u));
    if (count <= 0) return static_cast<u32>(count);
    if (checked == 0u) {
        Ptr<u16> cursor = ids;
        s32 i = 0;
        do {
            const u32 object = get_slot_selected_object(game, self->entry_list, *cursor);
            if (object != 0u) {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                if (flag != 0u) {
                    call_virtual(game, object, 0x18u, {object, 1u, 0x50u});
                } else {
                    call_virtual(game, object, 0x14u, {object, 1u});
                }
            }
            ++i;
            ++cursor;
        } while (i != s32_at(game, frame.at(0xA4u)));
    }
    Ptr<u16> cursor = ids;
    s32 done = 0;
    for (;;) {
        const u32 id = *cursor;
        const Ptr<Object_0888C750_first_entry> first_entry = get_slot_subobject(game, self->entry_list, id);
        const u32 entry = find_position_of_id(game, self->entry_list, id);
        const u32 resolved = RaceParameter_finish_type(game, word(game, frame.at(0xA0u)));
        u32 code = entry;
        bool report = false;
        u32 report_flag = 0u;
        if (resolved == 0u) {
            if (is_mask_bit_set_2(game, self->entry_list, id) != 0u) {
                report = true;
                code = 0xFFFFFFFFu;
                report_flag = 0u;
                if (word(game, frame.at(0xA8u)) == 0u) {
                    code = find_position_of_id(game, self->entry_list, id);
                    const Ptr<Object_0888C750_limits> limits = func_0889410C(game, self->fC);
                    const u32 kind = limits->kind;
                    report_flag = 1u;
                    if (kind == 1u) {
                        const u32 bound = first_entry->bound;
                        if (!(limits->limit_23 < bound)) code = 0x23u;
                        else if (!(limits->limit_24 < bound)) code = 0x24u;
                        else if (!(limits->limit_25 < bound)) code = 0x25u;
                    } else if (kind == 2u) {
                        const s32 bound = static_cast<s32>(find_position_of_id(game, self->entry_list, id)) + 1;
                        if (!(static_cast<s32>(limits->limit_23) < bound)) code = 0x23u;
                        else if (!(static_cast<s32>(limits->limit_24) < bound)) code = 0x24u;
                        else if (!(static_cast<s32>(limits->limit_25) < bound)) code = 0x25u;
                    } else if (kind == 4u) {
                        s32 bound = 0;
                        const Ptr<Object_088CEA34> source = pointer_cast<Object_088CEA34>(self->entry_list->race_session.channel.owner_thread);
                        if (source != 0u) bound = static_cast<s32>(func_088CEF68(game, source));
                        if (!(bound < static_cast<s32>(limits->limit_23))) code = 0x23u;
                        else if (!(bound < static_cast<s32>(limits->limit_24))) code = 0x24u;
                        else if (!(bound < static_cast<s32>(limits->limit_25))) code = 0x25u;
                    }
                }
            }
        } else if (resolved == 1u) {
            report = true;
            code = 0xFFFFFFFFu;
            report_flag = 0u;
            if (word(game, frame.at(0xA8u)) == 0u) {
                report_flag = 1u;
                code = find_position_of_id(game, self->entry_list, id);
            }
        }
        if (report) {
            func_08917AB0(game, self->race_manager);
            const Ptr<Object_08865F04_2> owner = self->entry_list;
            const u32 value = RaceParameter_time_to_finish(game, word(game, frame.at(0xA0u)));
            schedule_delayed_deadline(game, owner, value, report_flag, code);
        }
        const Ptr<Object_08865F04_2> manager = self->entry_list;
        put(game, frame.at(0u), 0xDu);
        ++done;
        put(game, frame.at(0xCu), code);
        put(game, frame.at(8u), id);
        const u32 mode = word(game, frame.at(0xA8u));
        put8(game, frame.at(0x10u), mode);
        const u32 status = is_mask_bit_set_2(game, manager, id);
        put8(game, frame.at(0x11u), status);
        const u32 result = invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
        if (s32_at(game, frame.at(0xA4u)) == done || report) return result;
        ++cursor;
    }
}

} // namespace gt::game
