// Structured rewrites of functions from 0884100C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884100C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (header 0xC below); the empty string is left alone.
static void release_string_r147(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) {
        give(ctx, header);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_0884100C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0884100C;

// With `count` above 0, gathers the ids of the car labels that equal the name the object in `*source` gives, resizes a new
// list to the ids kept and assigns it to the holder `output`.
GT_FUNCTION(0x0884100Cu, MSpecDB_getMakerCarCodeList, Void, (Game &game, u32 output, s32 count, Ptr<Object_0884100C_2> source)) {
    GT_FRAME(0xA0u);
    put(game, frame.at(0x60u), output);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32, filler, 4u);
    GT_LOCAL(u32, item, 8u);
    GT_LOCAL(u32, name, 0xCu);
    GT_LOCAL(u32, list, 0x10u);
    GT_LOCAL(u32, value, 0x14u);
    const u32 key = frame.at(0x18u);
    const u32 provider = source->provider;
    if (provider == 0u) gt_core_null_object_check(game);
    call_virtual(game, provider, 0xCu, {address_of(name), provider});
    const u32 labels = SpecDB_get_car_label_count(game);
    ArrayObject_make(game, &list, labels);
    u32 collected = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(func_0893119C(game, index, key, 0x40u));
            ++index;
            if (found >= 0) {
                const u64 id = find_value_with_fallback(game, key);
                const u32 low = static_cast<u32>(id);
                const u32 high = static_cast<u32>(id >> 32);
                adhoc_new_long_object(game, &value, 0u, low, high);
                const Ptr<u8> label = get_maker_for_slot(game, 1u, address_of(value));
                const u32 difference = gt_libc_strcmp(game, name, label);
                const Ptr<Object_0884100C_table> table = list;
                if (difference == 0u) {
                    if (table == 0u) gt_core_null_object_check(game);
                    adhoc_new_long_object(game, &item, 0u, low, high);
                    const u32 slot = table->f14 + collected * 4u;
                    ++collected;
                    if (slot != address_of(item)) gt_core_holder_reset(game, slot, item);
                    gt_core_holder_destroy(game, &item);
                }
                gt_core_holder_destroy(game, &value);
            }
        } while (labels != index);
    }
    const Ptr<Object_0884100C_table_v2> table = list;
    if (table == 0u) gt_core_null_object_check(game);
    Holder_make_empty(game, address_of(filler));
    const Ptr<Object_0884100C_elements> elements = address_of(table->f14);
    const u32 end = elements->end;
    const u32 begin = word(game, table + 0x14u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (collected < size) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(elements), begin + collected * 4u, table->f14.end);
    } else {
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(elements), table->f14.end, collected - size, &filler);
    }
    gt_core_holder_destroy(game, &filler);
    const u32 holder = word(game, frame.at(0x60u));
    if (holder != address_of(list)) gt_core_holder_reset(game, holder, list);
    gt_core_holder_destroy(game, &list);
    release_string_r147(game.rt, game.ctx, name, scratch);
}

// Calls 0x0885D950 with the 0x188-byte record a1 of the array at word(word(a0)), passing a2 and a3 on.
GT_FUNCTION(0x0885C250u, set_other_slot_driver_parameter, Word, (Game &game, Ptr<Object_0885C250> owner, u32 index, u32 second, Ptr<Object_0885C1D0_3> third)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885C250_table> table = owner->driver_parameter_table;
    const Ptr<Object_0885D950> record = table->records + index * 0x188u;
    return assign_keyed_slot(game, record, second, third);
}

// Looks up the object at a0->[0x5AC] through 0x088DA588; when one is found it asks 0x088DB6E4 (object, a1) and
// tail-calls the vtable +0x34 method of the found object with that result; otherwise it returns 0.
GT_FUNCTION(0x0885F66Cu, invoke_selected_object_method, Void, (Game &game, Ptr<Object_0885F66C> self, u32 key)) {
    Ptr<Object_0885F66C_found> found = 0u;
    u32 extra = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08865F04_2> object = self->f0->handle;
        found = get_slot_selected_object(game, object, key);
        if (found == 0u) return;
        extra = query_slot_by_index(game, object, key);
        target = found->f0->f34;
    }
    call_address(game, target, {found, extra});
}

// Rebuilds the request/part records for entry `index` of engine a0 from `source` (a2) under `mode` (a3): fills the
// request with 0x08866510, merges the source, copies or resolves the entry, rebuilds/registers it, stores the entry
// through 0x088A26E0 and reports to the 0x0888A9B8 informer when allowed. Returns the stored value (0 if none).
GT_FUNCTION(0x08860C80u, build_entry_car, Word, (Game &game, Ptr<Object_0885DDD8> engine, u32 index, Ptr<Object_0881AFA0_1> source, u32 mode)) {
    GT_FRAME(0xE0u);
    const Ptr<Object_0885F938_entry> record = address_of(engine->entries[index]);
    const u32 request = frame.at(0u);
    const u32 pair = frame.at(0x18u);
    const u32 parts = frame.at(0x50u);

    create_car_parameter(game, request, 0u);
    for (Ptr<Object_08866510_4> part = parts; part != parts + 0x60u; ++part) Class_08CC1FF0_construct(game, part);

    put(game, request + 8u, 0u);
    put(game, request + 0xCu, 0u);
    put8(game, request + 0x10u, 0u);
    put8(game, request + 0x11u, 0u);
    load_parameters_from_record_2(game, record->parameters, record->f48, pair, request, parts);
    if (source != 0u) CarParameter_deep_copy(game, request, source);

    if (record->f18 != 0u) {
        record->limit = static_cast<u32>(s8_at(game, request + 0x23u));
        for (u32 k = 0u; k < 2u; ++k) record->f4[k] = u8_at(game, request + 0x38u + k);
    } else {
        const Ptr<Object_0885DD1C> entry = word(game, engine->slot_tables[7u].f10) + static_cast<u32>(record->number) * 0x188u;
        put8(game, request + 0x23u, record->limit & 0xFFu);
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 value = entry->f44[k].f0;
            put8(game, pair + 0x20u + k, value);
            record->f4[k] = value;
        }
        set_car_parameter(game, entry, request);
        entry->busy = 0u;
    }
    put8(game, request + 0x20u, 1u);
    put(game, request + 0x1Cu, 0u);

    if (mode == 0xFFFFFFFFu) {
        build_driver_parameters_from_record(game, address_of(record->parameters->driver_parameters), record->f48, pair, request, static_cast<u32>(s8_at(game, request + 0x22u)), parts);
        const u32 usable = is_entry_or_child_unused(game, engine, index);
        record->is_usable = usable;
        const u32 ok = CarParameter_target(game, request);
        u32 gate = 0u;
        if (ok != 0u) {
            const u32 flags = word(game, engine->race_parameters + 0x638u);
            if ((flags & 1u) == 0u) gate = 1u;
        }
        record->is_usable = usable & gate;
    } else {
        record->is_usable = 0u;
    }

    const u32 usable_byte = record->is_usable;
    put(game, request + 8u, record->extra);
    CarParameter_set_quality_flag(game, request, usable_byte == 0u ? 0u : 2u);
    func_088A5990(game, request, record->f18);

    u32 result = 0u;
    put(game, request + 0xCu, request);
    const Ptr<Object_088A3710> found = create_car_in_free_slot(game, engine->car_pool, index, request + 8u);
    if (found != 0u) {
        const Ptr<Object_08865F04_2> manager = engine->race_parameters;
        const u32 request_ok = CarParameter_target(game, request);
        const u32 handed = start_entry_slot(game, manager, index, found, request_ok);
        if (handed == 0u) {
            release_mapped_record(game, engine->car_pool, index);
        } else {
            if (CarParameter_target(game, request) != 0u) {
                const u32 refused = get_entry_control_type(game, engine->race_parameters, index);
                if (refused == 0u && mode == 0xFFFFFFFFu) record->f1C = 1u;
            }
            const u64 both = CarParameter_car_code(game, request);
            record->key_low = static_cast<u32>(both);
            record->key_high = static_cast<u32>(both >> 32);
            record->f1A = 1u;
            if (func_088DA0BC(game, engine->race_parameters) != 0u) {
                const Ptr<Object_0888A9B8> table = engine->bank * 0x1C38u + engine + 0x608u;
                initialize_entry(game, table, index, address_of(record->name), 0u, record->key_low, record->key_high, 0u);
            }
            set_up_entry_from_record(game, engine, index, mode);
            result = handed;
        }
    }

    for (Ptr<Object_08866510_4> part = parts + 0x60u - 0x30u;; --part) {
        release_held_object_2(game, part);
        if (part == parts) break;
    }
    release_info_and_object(game, request);
    return result;
}

} // namespace gt::game
