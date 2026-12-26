// Structured rewrites of functions from 0884100C on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x0884100Cu, MSpecDB_getMakerCarCodeList, Void, (Game &game, u32 output, s32 count, u32 source)) {
    Frame frame(game, 0xA0u);
    put(game, frame.at(0x60u), output);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u), filler = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
    const u32 list = frame.at(0x10u), value = frame.at(0x14u), key = frame.at(0x18u);
    const u32 provider = word(game, source);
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
                const u32 low = static_cast<u32>(id), high = static_cast<u32>(id >> 32);
                adhoc_new_long_object(game, value, 0u, low, high);
                const u32 label = func_0883B820(game, 1u, value);
                const u32 difference = gt_libc_strcmp(game, word(game, name), label);
                const u32 table = word(game, list);
                if (difference == 0u) {
                    if (table == 0u) gt_core_null_object_check(game);
                    adhoc_new_long_object(game, item, 0u, low, high);
                    const u32 slot = word(game, table + 0x14u) + collected * 4u;
                    ++collected;
                    if (slot != item) gt_core_holder_reset(game, slot, word(game, item));
                    gt_core_holder_destroy(game, item);
                }
                gt_core_holder_destroy(game, value);
            }
        } while (labels != index);
    }
    const u32 table = word(game, list);
    if (table == 0u) gt_core_null_object_check(game);
    func_08A76AA0(game, filler);
    const u32 elements = table + 0x14u;
    const u32 end = word(game, elements + 4u);
    const u32 begin = word(game, table + 0x14u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (collected < size) {
        func_08B85798(game, elements, begin + collected * 4u, word(game, table + 0x18u));
    } else {
        func_08B85F30(game, elements, word(game, table + 0x18u), collected - size, filler);
    }
    gt_core_holder_destroy(game, filler);
    const u32 holder = word(game, frame.at(0x60u));
    if (holder != list) gt_core_holder_reset(game, holder, word(game, list));
    gt_core_holder_destroy(game, list);
    release_string_r147(game.rt, game.ctx, word(game, name), scratch);
}

// Calls 0x0885D950 with the 0x188-byte record a1 of the array at word(word(a0)), passing a2 and a3 on.
GT_FUNCTION(0x0885C250u, func_0885C250, Word, (Game &game, u32 owner, u32 index, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, owner);
    const u32 record = word(game, table) + index * 0x188u;
    return func_0885D950(game, record, second, third);
}

// Looks up the object at a0->[0x5AC] through 0x088DA588; when one is found it asks 0x088DB6E4 (object, a1) and
// tail-calls the vtable +0x34 method of the found object with that result; otherwise it returns 0.
GT_FUNCTION(0x0885F66Cu, func_0885F66C, Void, (Game &game, u32 self, u32 key)) {
    u32 found = 0u;
    u32 extra = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, word(game, self) + 0x5ACu);
        found = func_088DA588(game, object, key);
        if (found == 0u) return;
        extra = func_088DB6E4(game, object, key);
        target = word(game, word(game, found) + 0x34u);
    }
    call_address(game, target, {found, extra});
}

// Rebuilds the request/part records for entry `index` of engine a0 from `source` (a2) under `mode` (a3): fills the
// request with 0x08866510, merges the source, copies or resolves the entry, rebuilds/registers it, stores the entry
// through 0x088A26E0 and reports to the 0x0888A9B8 informer when allowed. Returns the stored value (0 if none).
GT_FUNCTION(0x08860C80u, func_08860C80, Word, (Game &game, u32 engine, u32 index, u32 source, u32 mode)) {
    Frame frame(game, 0xE0u);
    const u32 record = engine + index * 0x50u + 0x4120u;
    const u32 request = frame.at(0u);
    const u32 pair = frame.at(0x18u);
    const u32 parts = frame.at(0x50u);

    func_088A79AC(game, request, 0u);
    for (u32 part = parts; part != parts + 0x60u; part += 0x30u) func_08897B8C(game, part);

    put(game, request + 8u, 0u);
    put(game, request + 0xCu, 0u);
    put8(game, request + 0x10u, 0u);
    put8(game, request + 0x11u, 0u);
    func_08866510(game, word(game, record + 0x44u), word(game, record + 0x48u), pair, request, parts);
    if (source != 0u) CarParameter_deep_copy(game, request, source);

    if (u8_at(game, record + 0x18u) != 0u) {
        put(game, record + 0x24u, static_cast<u32>(s8_at(game, request + 0x23u)));
        for (u32 k = 0u; k < 2u; ++k) put8(game, record + 4u + k, u8_at(game, request + 0x38u + k));
    } else {
        const u32 entry = word(game, word(game, engine + 0x3F50u)) + static_cast<u32>(s16_at(game, record + 0x1Eu)) * 0x188u;
        put8(game, request + 0x23u, word(game, record + 0x24u) & 0xFFu);
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 value = u8_at(game, entry + 0x44u + k * 4u);
            put8(game, pair + 0x20u + k, value);
            put8(game, record + 4u + k, value);
        }
        func_0885DD1C(game, entry, request);
        put8(game, entry + 0x15u, 0u);
    }
    put8(game, request + 0x20u, 1u);
    put(game, request + 0x1Cu, 0u);

    if (mode == 0xFFFFFFFFu) {
        func_088661B8(game, word(game, record + 0x44u), word(game, record + 0x48u), pair, request, static_cast<u32>(s8_at(game, request + 0x22u)), parts);
        const u32 usable = func_0885F77C(game, engine, index);
        put8(game, record + 0x1Bu, usable);
        const u32 ok = CarParameter_target(game, request);
        u32 gate = 0u;
        if (ok != 0u) {
            const u32 flags = word(game, word(game, engine + 0x5ACu) + 0x638u);
            if ((flags & 1u) == 0u) gate = 1u;
        }
        put8(game, record + 0x1Bu, usable & gate);
    } else {
        put8(game, record + 0x1Bu, 0u);
    }

    const u32 usable_byte = u8_at(game, record + 0x1Bu);
    put(game, request + 8u, word(game, record + 0x28u));
    CarParameter_set_quality_flag(game, request, usable_byte == 0u ? 0u : 2u);
    func_088A5990(game, request, u8_at(game, record + 0x18u));

    u32 result = 0u;
    put(game, request + 0xCu, request);
    const u32 found = func_088A26E0(game, word(game, engine + 0x5B0u), index, request + 8u);
    if (found != 0u) {
        const u32 manager = word(game, engine + 0x5ACu);
        const u32 request_ok = CarParameter_target(game, request);
        const u32 handed = func_088D7B04(game, manager, index, found, request_ok);
        if (handed == 0u) {
            func_088A23EC(game, word(game, engine + 0x5B0u), index);
        } else {
            if (CarParameter_target(game, request) != 0u) {
                const u32 refused = func_088DC858(game, word(game, engine + 0x5ACu), index);
                if (refused == 0u && mode == 0xFFFFFFFFu) put8(game, record + 0x1Cu, 1u);
            }
            const u64 both = CarParameter_car_code(game, request);
            put(game, record + 0x30u, static_cast<u32>(both));
            put(game, record + 0x34u, static_cast<u32>(both >> 32));
            put8(game, record + 0x1Au, 1u);
            if (func_088DA0BC(game, word(game, engine + 0x5ACu)) != 0u) {
                const u32 table = word(game, engine + 0x3E78u) * 0x1C38u + engine + 0x608u;
                func_0888A9B8(game, table, index, record + 6u, 0u, word(game, record + 0x30u), word(game, record + 0x34u), 0u);
            }
            func_0885FAA4(game, engine, index, mode);
            result = handed;
        }
    }

    for (u32 part = parts + 0x60u - 0x30u;; part -= 0x30u) {
        func_088978B4(game, part);
        if (part == parts) break;
    }
    func_088A7548(game, request);
    return result;
}

} // namespace gt::game
