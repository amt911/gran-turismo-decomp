// Structured rewrites of functions from 089343A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the 64-bit id at self (a0) of the given kind (a1); returns 1 when it is not (-1,-1), the lookup finds it,
// kind is 20 and the copy's words +0xB8/+0xBC are both -1, else 0.
GT_FUNCTION(0x089343A8u, is_kind_20_record_unset, Word, (Game &game, Ptr<Object_089343A8> self, u32 kind)) {
    GT_FRAME(0x100u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0xF0u}, {31u, 0xF8u}, {17u, 0xF4u}});
    const Ptr<Object_089364AC> manager = SpecDB_instance(game);
    load_record_by_key(game, manager, kind, self->key_low, self->key_high, frame.at(0u));
    if (word(game, frame.at(0u)) == 0xFFFFFFFFu && word(game, frame.at(4u)) == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_089364AC> owner = SpecDB_instance(game);
    if (has_key_for_ids(game, owner, kind, word(game, frame.at(0u)), word(game, frame.at(4u))) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> owner2 = SpecDB_instance(game);
    load_record_by_key(game, owner2, kind, word(game, frame.at(0u)), word(game, frame.at(4u)), frame.at(0x20u));
    if (kind != 20u) {
        return 0u;
    }
    return word(game, frame.at(0xB8u)) == 0xFFFFFFFFu && word(game, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u;
}

// Resolves the record (a0) through 0x089363FC / 0x08936584 / 0x089368DC and compares 48 word pairs with the copy;
// answers 0 when the key is all-ones, the lookup fails, a pair differs, +0xF0 is not -1, the words +0xF4..+0x104 are
// not all equal to +0xF0, or byte +0x15E is set; else 1.
GT_FUNCTION(0x089344D8u, is_changed_from_linked_record, Word, (Game &game, Ptr<Object_089344D8> record)) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_0880D054_2, local_20, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0xF0u}, {31u, 0xF4u}});

    const Ptr<Object_089364AC> reader = SpecDB_instance(game);
    load_record_by_key(game, reader, 0u, record->key_low, record->key_high, frame.at(0u));
    if (word(game, frame.at(0u)) == 0xFFFFFFFFu && word(game, frame.at(4u)) == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_089364AC> lookup_reader = SpecDB_instance(game);
    if (has_key_for_ids(game, lookup_reader, 0u, word(game, frame.at(0u)), word(game, frame.at(4u))) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> copy_reader = SpecDB_instance(game);
    load_record_by_key(game, copy_reader, 0u, word(game, frame.at(0u)), word(game, frame.at(4u)), &local_20);

    static const u32 kPairs[][2] = {
        {0x18u, 0x20u}, {0x1Cu, 0x24u}, {0x20u, 0x28u}, {0x24u, 0x2Cu}, {0x28u, 0x48u}, {0x2Cu, 0x4Cu},
        {0x30u, 0x78u}, {0x34u, 0x7Cu}, {0x38u, 0x68u}, {0x3Cu, 0x6Cu}, {0x40u, 0x70u}, {0x44u, 0x74u},
        {0x48u, 0x30u}, {0x4Cu, 0x34u}, {0x50u, 0xD8u}, {0x54u, 0xDCu}, {0x68u, 0x60u}, {0x6Cu, 0x64u},
        {0x70u, 0x58u}, {0x74u, 0x5Cu}, {0x78u, 0x50u}, {0x7Cu, 0x54u}, {0x80u, 0x90u}, {0x84u, 0x94u},
        {0x88u, 0x98u}, {0x8Cu, 0x9Cu}, {0x90u, 0xA0u}, {0x94u, 0xA4u}, {0x98u, 0xA8u}, {0x9Cu, 0xACu},
        {0xA0u, 0x80u}, {0xA4u, 0x84u}, {0xA8u, 0x88u}, {0xACu, 0x8Cu}, {0xB0u, 0xC8u}, {0xB4u, 0xCCu},
        {0xB8u, 0xC0u}, {0xBCu, 0xC4u}, {0xC0u, 0xD0u}, {0xC4u, 0xD4u}, {0xC8u, 0xB8u}, {0xCCu, 0xBCu},
        {0xD0u, 0xB0u}, {0xD4u, 0xB4u}, {0xD8u, 0x38u}, {0xDCu, 0x3Cu}, {0xE0u, 0x40u}, {0xE4u, 0x44u},
    };
    for (const auto &pair : kPairs) {
        if (word(game, record + pair[0]) != word(game, frame.at(pair[1]))) {
            return 1u;
        }
    }
    const u32 marker = record->marker;
    if (marker != 0xFFFFFFFFu) {
        return 1u;
    }
    for (u32 offset = 0xF4u; offset != 0x108u; offset += 4u) {
        if (word(game, record + offset) != marker) {
            return 1u;
        }
    }
    if (record->f15E != 0u) {
        return 1u;
    }
    return 0u;
}

// Fills a 12-byte transform from 0x0893C780(self, 0): the record's +0x10, +0x18 + 0.5 and -(+0x14) (record = word(self + 8)).
GT_FUNCTION(0x0893E0A4u, set_vector_from_position, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
    const Ptr<CarState> record = self->state;
    const Ptr<Vector3> buffer = func_0893C780(game, self, 0u);
    const float x = record->position[0u];
    const float y = record->position[2u] + 0.5f;
    const float z = -record->position[1u];
    buffer->x = x;
    buffer->z = z;
    buffer->y = y;
}

// Scales the float at +0x4A8 of the 0x268-byte slots of the object (a0): slots 0-2 for mode (a1) 0, 3-5 for mode 1, else all
// six; zero floats are left alone. Byte +0x13E2 then says whether the floats at +0x4B0 and +0xBE8 differ.
GT_FUNCTION(0x08942548u, scale_tyre_values_by_curve, Void, (Game &game, Ptr<CarRecord> object, u32 mode)) {
    GT_FRAME(0x30u);
    s32 first = 0;
    s32 end = 3;
    if (mode == 1u) {
        first = 3;
        end = 6;
    } else if (mode != 0u) {
        end = 6;
    }
    Ptr<Object_08942548_tyre> tyre = object + static_cast<u32>(first) * 0x268u + 0x4A8u;
    u32 index = static_cast<u32>(first);
    for (s32 count = first; count != end; ++count, ++index, ++tyre) {
        const float stored = tyre->f0;
        if (stored == 0.0f) {
            continue;
        }
        const u32 pair = index / 3u;
        const float half = object->axle_track[pair] * 0.5f;
        const float input = half + object->axles[pair].maximum;
        const float mixed = func_08946C58(game, object, pair * 2u, input);
        const float before = tyre->f0;
        const float factor = evaluate_curve_at(game, address_of(tyre->curve), mixed);
        tyre->f0 = before * factor;
    }
    const float left = object->tyres[0u].f8[0u];
    const float right = object->tyres[3u].f8[0u];
    object->halve_flag = 0u;
    if (!(left == right)) {
        object->halve_flag = 1u;
    }
}

} // namespace gt::game
