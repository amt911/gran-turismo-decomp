// Structured rewrites of functions from 08850080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850080 {

using namespace gt::game::structured;

namespace {

// Takes the temporary holder that 0x088547C4 builds from `source` in the slot `handle`, asks 0x08854678 about its object and
// destroys the holder.
static u32 member_of_source_306(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 source) {
    call(rt, ctx, 0x088547C4u, {handle, source});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {text_08C9D3BC});
    const u32 member = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    return member;
}

// The two 0x30-byte records from `records` on, each handed to 0x08897B8C.
static void visit_record_pair_306(Runtime &rt, AllegrexContext &ctx, u32 records) {
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08897B8Cu, {records + i * 0x30u});
}

} // namespace

} // namespace st_08850080
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08850080;

// Copies the 0x60-byte text at +0x1E8 of the object found from a1, converts the copy into a string held in `text` (a0),
// and increments the counter at 0x08CE2CEC, which it returns.
GT_FUNCTION(0x08850080u, adhoc_init_04B808_getSettingInfoRacingModify, Word, (Game &game, u32 text, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_088A5D0C> member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
    const Ptr<Object_08850080_object> object = func_088A5D0C(game, member);
    const Ptr<Object_08850080_buffer> buffer = allocate_with_retry(game, 0x60u);
    Ptr<Object_08850080_from> from = address_of(object->racing_modify_settings);
    Ptr<Object_08850080_buffer> to = buffer;
    const u32 end = object + 0x248u;
    do {
        const u32 first = from->f0;
        const u32 second = from->f4;
        const u32 third = from->f8;
        const u32 fourth = from->fC;
        to->f0 = first;
        to->f4 = second;
        to->f8 = third;
        to->fC = fourth;
        ++from;
        ++to;
    } while (from != end);
    make_record_object(game, &local_0, g_setting_info_racing_modify_class, pointer_cast<u8>(buffer), 0xFFFFFFFFu, 0x0884F734u, 0u);
    const u32 line = local_0;
    if (text != address_of(local_0)) gt_core_holder_reset(game, text, line);
    gt_core_holder_destroy(game, &local_0);
    const u32 counter = g_setting_info_count + 1u;
    g_setting_info_count = counter;
    return counter;
}

// Accessor of the halfword at +0x118 of a block: with count > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
GT_FUNCTION(0x088536DCu, mCarParameter_Gear8th, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_088536DC_3> holder)) {
    u32 result = 0u;
    const bool write = signed_of(count) > 0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (write) {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(8u), source);
        const Ptr<Object_088536DC_storage> storage = CarParameter_selected_block_address(game, member);
        const u32 subject = holder->gear_8th;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0; result = value;
        storage->f118 = value;
    } else {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
        const Ptr<Object_088536DC_storage_v2> storage = get_selected_parameter_block(game, member);
        adhoc_new_integer_object(game, address_of(local_0), storage->f118);
        const u32 built = local_0;
        if (text != address_of(local_0)) gt_core_holder_reset(game, text, built);
        return gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// Accessor of the halfword at +0x11C of a block: with count > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
GT_FUNCTION(0x088538E4u, mCarParameter_Gear10th, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_088538E4_3> holder)) {
    u32 result = 0u;
    const bool write = signed_of(count) > 0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (write) {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(8u), source);
        const Ptr<Object_088538E4_storage> storage = CarParameter_selected_block_address(game, member);
        const u32 subject = holder->gear_10th;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0; result = value;
        storage->f11C = value;
    } else {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
        const Ptr<Object_088538E4_storage_v2> storage = get_selected_parameter_block(game, member);
        adhoc_new_integer_object(game, address_of(local_0), storage->f11C);
        const u32 built = local_0;
        if (text != address_of(local_0)) gt_core_holder_reset(game, text, built);
        return gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// Puts into the holder a0 a new float object with the weight over power of the car parameter found from a1.
GT_FUNCTION(0x08856E5Cu, MCarParameter_getPWR, Word, (Game &game, u32 target, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mCarParameter_holder_from(game, &local_4, source);
    const Ptr<Object_0881B068> owner = local_4;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5A90> object = func_08854678(game, owner);
    const float power = CarParameter_pwr(game, object);
    gt_core_holder_destroy(game, &local_4);
    adhoc_new_float_object(game, address_of(local_0), power);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Constructor of the object a0: vtable 0x08CBD238, an 8-byte member at +0x14 built from a1 and the byte mode_word, and at +0x18
// the address of the static 0x08D751E8, which is initialised the first time.
GT_FUNCTION(0x08857E1Cu, mCarParameter_construct_3, Void, (Game &game, Ptr<Object_0881B068> self, Ptr<Object_08857B24_1> count, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->interface_objects[0u].begin = methods_of_mCarParameter;
    const Ptr<Object_0881AFA0_1> member = static_cast<u32>(operator_new(game, 8u));
    copy_mcar_parameter_object(game, member, count, mode);
    self->interface_objects[1u].begin = pointer_cast<u32>(member);
    const s32 initialised = g_08D751E0;
    if (initialised != 0) {
    } else if (static_cast<u32>(cxa_guard_acquire(game, &g_08D751E0)) != 0u) {
        g_car_parameter_methods = methods_08CBF2D8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D751E0));
    }
    self->interface_objects[1u].end = pointer_cast<Object_08B859C4_1>(&g_car_parameter_methods);
}

// Destructor of the object a0 (vtable 0x08CBD128): releases the member at +0x18 through its first virtual function, runs
// the base destructor and frees the block through 0x08A5BC54.
GT_FUNCTION(0x08858A54u, mCarObject_destroy_and_free, Void, (Game &game, Ptr<mCarObject> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mCarObject;
        const u32 member = self->member.f4;
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, self->member.f0});
            self->member.f4 = 0u;
            self->member.f0 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Stores the point at +0x18 of record `index` (0x188 bytes each) of the table held by the holder.
GT_FUNCTION(0x0885C0E8u, RaceOperator_set_account_point, Void, (Game &game, Ptr<Object_0885C0E8> holder, u32 index, u32 point)) {
    const Ptr<Object_0885C0E8_table> table = holder->account_point_table;
    const Ptr<Object_0885C0E8_record> record = table->records + index * 0x188u;
    record->account_point = point;
}

// Returns the word at +0x18 of record index (0x188 bytes each) of the table held by self.
GT_FUNCTION(0x0885C110u, RaceOperator_get_account_point, Word, (Game &game, Ptr<Object_0885C110> self, u32 index)) {
    const Ptr<Object_0885C110_table> table = self->account_point_table;
    const Ptr<Object_0885C110_record> record = table->records + index * 0x188u;
    return record->account_point;
}

// Dispatches record a1 of the table held by a0, with a2: to 0x0885DD1C when its word +0x1C is -1 or its byte +0x15 is set,
// otherwise to 0x0885EC8C (0x0885E4D0 answers 4 or 5) or 0x0885EC80.
GT_FUNCTION(0x0885C978u, set_slot_car_parameter, Void, (Game &game, Ptr<Object_0885C2C0> holder, u32 index, Ptr<Object_0881AFA0_1> value)) {
    Ptr<Object_0885DD1C> record = 0u;
    u32 key = 0u;
    bool direct = true;
    bool special = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0885C978_table> table = holder->table;
        record = table->records + index * 0x188u;
        key = record->key;
        if (key == 0xFFFFFFFFu) {
        } else {
            const u32 busy = record->busy;
            if (busy == 0u) {
                direct = false;
                special = func_0885E4D0(game, holder->f4, key) - 4u < 2u;
            }
        }
    }
    if (direct) {
        set_car_parameter(game, record, value);
    } else if (special) {
        func_0885EC8C(game, holder->f4, key, value);
    } else {
        func_0885EC80(game, holder->f4, key, value);
    }
}

// Walks the 0x188-byte records of the table held by a0 and finishes the pending ones, then waits (0x08B2E2B8) and hands the
// table's word +0x10 to 0x0885E6E0; returns what 0x088622CC answered.
GT_FUNCTION(0x0885CF00u, submit_pending_drivers, Word, (Game &game, Ptr<Object_0885BF5C> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    if (self->table->record_count > 0) {
        u32 index = 0u;
        do {
            const Ptr<Object_0885D480> record = self->table->records + index * 0x188u;
            if (record->f16 != 0u && record->f17 == 0u) {
                if (s8(record->text) == 0) {
                    gt_libc_sprintf(game, address_of(local_0), text_08C9F57C, index);
                    set_string_or_clear(game, record, &local_0);
                }
                if (submit_driver_request(game, self->f4, index) == 0u) initialize_record(game, pointer_cast<Object_0885D5E0>(record));
            }
            ++index;
        } while (signed_of(index) < self->table->record_count);
    }
    sleep_microseconds(game, 0x000493E0u);
    const u32 answer = wait_until_cars_ready(game, self->f4);
    const Ptr<Object_0885CF00_table> table = self->table;
    func_0885E6E0(game, self->f4, 0u, table->f10);
    return answer;
}

// Resets the block a0: clears +0x4C, resets the two members at +0x50 and +0x120 and visits their record pairs, then goes on
// to 0x0885D5E0.
GT_FUNCTION(0x0885D720u, reset_record_pair_entries, Void, (Game &game, Ptr<Object_0885D720> self)) {
    {
        GT_FRAME(0x10u);
        self->f4C = 0u;
        create_car_parameter(game, address_of(self->first_car_parameter), 0u);
        visit_record_pair_306(game.rt, game.ctx, self + 0x58u);
        visit_record_pair_306(game.rt, game.ctx, self + 0xB8u);
        create_car_parameter(game, address_of(self->second_car_parameter), 0u);
        visit_record_pair_306(game.rt, game.ctx, self + 0x128u);
    }
    initialize_record(game, pointer_cast<Object_0885D5E0>(self));
}

} // namespace gt::game
