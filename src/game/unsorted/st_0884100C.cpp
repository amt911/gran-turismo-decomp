// Structured rewrites of functions from 0884100C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) {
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
    Frame frame(game, 0xA0u);
    put(game, frame.at(0x60u), output);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 filler = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 name = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    const u32 value = frame.at(0x14u);
    const u32 key = frame.at(0x18u);
    const u32 provider = source->f0;
    if (provider == 0u) gt_core_null_object_check(game);
    call_virtual(game, provider, 0xCu, {name, provider});
    const u32 labels = SpecDB_get_car_label_count(game);
    func_08A98C1C(game, list, labels);
    u32 collected = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(func_0893119C(game, index, key, 0x40u));
            ++index;
            if (found >= 0) {
                const u64 id = func_08930170(game, key);
                const u32 low = static_cast<u32>(id);
                const u32 high = static_cast<u32>(id >> 32);
                adhoc_new_long_object(game, value, 0u, low, high);
                const Ptr<u8> label = func_0883B820(game, 1u, value);
                const u32 difference = gt_libc_strcmp(game, word(game, name), label);
                const Ptr<Object_0884100C_table> table = word(game, list);
                if (difference == 0u) {
                    if (table == 0u) gt_core_null_object_check(game);
                    adhoc_new_long_object(game, item, 0u, low, high);
                    const u32 slot = table->f14 + collected * 4u;
                    ++collected;
                    if (slot != item) gt_core_holder_reset(game, slot, word(game, item));
                    gt_core_holder_destroy(game, item);
                }
                gt_core_holder_destroy(game, value);
            }
        } while (labels != index);
    }
    const Ptr<Object_0884100C_table_v2> table = word(game, list);
    if (table == 0u) gt_core_null_object_check(game);
    func_08A76AA0(game, filler);
    const Ptr<Object_0884100C_elements> elements = address_of(table->f14);
    const u32 end = elements->f4;
    const u32 begin = word(game, table + 0x14u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (collected < size) {
        func_08B85798(game, pointer_cast<Object_089E8408_current>(elements), begin + collected * 4u, table->f14.f4);
    } else {
        func_08B85F30(game, pointer_cast<Object_089E8408_current>(elements), table->f14.f4, collected - size, filler);
    }
    gt_core_holder_destroy(game, filler);
    const u32 holder = word(game, frame.at(0x60u));
    if (holder != list) gt_core_holder_reset(game, holder, word(game, list));
    gt_core_holder_destroy(game, list);
    release_string_r147(game.rt, game.ctx, word(game, name), scratch);
}

// Calls 0x0885D950 with the 0x188-byte record a1 of the array at word(word(a0)), passing a2 and a3 on.
GT_FUNCTION(0x0885C250u, func_0885C250, Word, (Game &game, Ptr<Object_0885C250> owner, u32 index, u32 second, Ptr<Object_0885C1D0_3> third)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0885C250_table> table = owner->f0;
    const Ptr<Object_0885D950> record = table->f0 + index * 0x188u;
    return func_0885D950(game, record, second, third);
}

// Looks up the object at a0->[0x5AC] through 0x088DA588; when one is found it asks 0x088DB6E4 (object, a1) and
// tail-calls the vtable +0x34 method of the found object with that result; otherwise it returns 0.
GT_FUNCTION(0x0885F66Cu, func_0885F66C, Void, (Game &game, Ptr<Object_0885F66C> self, u32 key)) {
    Ptr<Object_0885F66C_found> found = 0u;
    u32 extra = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08865F04_2> object = self->f0->f5AC;
        found = func_088DA588(game, object, key);
        if (found == 0u) return;
        extra = func_088DB6E4(game, object, key);
        target = found->f0->f34;
    }
    call_address(game, target, {found, extra});
}

// Rebuilds the request/part records for entry `index` of engine a0 from `source` (a2) under `mode` (a3): fills the
// request with 0x08866510, merges the source, copies or resolves the entry, rebuilds/registers it, stores the entry
// through 0x088A26E0 and reports to the 0x0888A9B8 informer when allowed. Returns the stored value (0 if none).
GT_FUNCTION(0x08860C80u, func_08860C80, Word, (Game &game, Ptr<Object_0885DDD8> engine, u32 index, Ptr<Object_0881AFA0_1> source, u32 mode)) {
    Frame frame(game, 0xE0u);
    const Ptr<Object_0885F938_entry> record = address_of(engine->f4120[index]);
    const u32 request = frame.at(0u);
    const u32 pair = frame.at(0x18u);
    const u32 parts = frame.at(0x50u);

    func_088A79AC(game, request, 0u);
    for (Ptr<Object_08866510_4> part = parts; part != parts + 0x60u; ++part) func_08897B8C(game, part);

    put(game, request + 8u, 0u);
    put(game, request + 0xCu, 0u);
    put8(game, request + 0x10u, 0u);
    put8(game, request + 0x11u, 0u);
    func_08866510(game, record->f44, record->f48, pair, request, parts);
    if (source != 0u) CarParameter_deep_copy(game, request, source);

    if (record->f18 != 0u) {
        record->f24 = static_cast<u32>(s8_at(game, request + 0x23u));
        for (u32 k = 0u; k < 2u; ++k) record->f4[k] = u8_at(game, request + 0x38u + k);
    } else {
        const Ptr<Object_0885DD1C> entry = word(game, engine->f3E98[7u].f10) + static_cast<u32>(record->f1E) * 0x188u;
        put8(game, request + 0x23u, record->f24 & 0xFFu);
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 value = entry->f44[k].f0;
            put8(game, pair + 0x20u + k, value);
            record->f4[k] = value;
        }
        func_0885DD1C(game, entry, request);
        entry->f15 = 0u;
    }
    put8(game, request + 0x20u, 1u);
    put(game, request + 0x1Cu, 0u);

    if (mode == 0xFFFFFFFFu) {
        func_088661B8(game, address_of(record->f44->f0), record->f48, pair, request, static_cast<u32>(s8_at(game, request + 0x22u)), parts);
        const u32 usable = func_0885F77C(game, engine, index);
        record->f1B = usable;
        const u32 ok = CarParameter_target(game, request);
        u32 gate = 0u;
        if (ok != 0u) {
            const u32 flags = word(game, engine->f5AC + 0x638u);
            if ((flags & 1u) == 0u) gate = 1u;
        }
        record->f1B = usable & gate;
    } else {
        record->f1B = 0u;
    }

    const u32 usable_byte = record->f1B;
    put(game, request + 8u, record->f28);
    CarParameter_set_quality_flag(game, request, usable_byte == 0u ? 0u : 2u);
    func_088A5990(game, request, record->f18);

    u32 result = 0u;
    put(game, request + 0xCu, request);
    const Ptr<Object_088A3710> found = func_088A26E0(game, engine->f5B0, index, request + 8u);
    if (found != 0u) {
        const Ptr<Object_08865F04_2> manager = engine->f5AC;
        const u32 request_ok = CarParameter_target(game, request);
        const u32 handed = func_088D7B04(game, manager, index, found, request_ok);
        if (handed == 0u) {
            func_088A23EC(game, engine->f5B0, index);
        } else {
            if (CarParameter_target(game, request) != 0u) {
                const u32 refused = func_088DC858(game, engine->f5AC, index);
                if (refused == 0u && mode == 0xFFFFFFFFu) record->f1C = 1u;
            }
            const u64 both = CarParameter_car_code(game, request);
            record->f30 = static_cast<u32>(both);
            record->f34 = static_cast<u32>(both >> 32);
            record->f1A = 1u;
            if (func_088DA0BC(game, engine->f5AC) != 0u) {
                const Ptr<Object_0888A9B8> table = engine->f3E78 * 0x1C38u + engine + 0x608u;
                func_0888A9B8(game, table, index, address_of(record->f6), 0u, record->f30, record->f34, 0u);
            }
            func_0885FAA4(game, engine, index, mode);
            result = handed;
        }
    }

    for (Ptr<Object_08866510_4> part = parts + 0x60u - 0x30u;; --part) {
        func_088978B4(game, part);
        if (part == parts) break;
    }
    func_088A7548(game, request);
    return result;
}

} // namespace gt::game
