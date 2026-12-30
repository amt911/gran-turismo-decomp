// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a scope for `source` with `make_scope` and copies the pair of floats +0x130 / +0x134 of its object to +0x1AC / +0x1B0.
// Gives what the scope's destructor gives.
u32 copy_scoped_float_pair(Game &game, void (*make_scope)(Game &, u32, u32), u32 source) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    make_scope(game, address_of(local_0), source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = object + 0xF0u;
    const u32 first = word(game, member + 0x40u);
    const u32 second = word(game, member + 0x44u);
    put(game, member + 0xBCu, first);
    put(game, member + 0xC0u, second);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Resets the camera `camera`: near 3, far 25, smoothing 0.08, vectors and the three filters (+0x2C, +0x58, +0x84) cleared,
// +0xD4 identity-like, +0x28 = 1. Gives camera + 0xB0.
GT_FUNCTION(0x0891AA34u, Class_08CC5CA0_reset_camera, Word, (Game &game, Ptr<Object_0891A698> camera)) {
    GT_FRAME(0x20u);
    camera->f14 = 3.0f;
    camera->f18 = 25.0f;
    camera->fC0 = float_of(0x3DA3D70Au);
    for (const u32 offset : {0xCu, 0x10u, 0x1Cu, 0x20u, 0x24u, 0xC4u}) put(game, camera + offset, 0u);
    camera->f29 = 0u;
    for (const u32 offset : {0xD0u, 0xC8u, 0xCCu, 0xD4u, 0xD8u, 0xDCu}) put(game, camera + offset, 0u);
    camera->fE0 = 1.0f;
    for (const u32 offset : {0xE4u, 0xECu, 0xE8u}) put(game, camera + offset, 0u);
    for (const u32 filter : {0x2Cu, 0x58u, 0x84u}) func_08926384(game, camera + filter, 0.0f);
    for (const u32 offset : {0xB0u, 0xBCu, 0xB4u, 0xB8u}) put(game, camera + offset, 0u);
    camera->f28 = 1u;
    return camera + 0xB0u;
}

// Applies preset `selector` (0-4) to `object`: 0 calls 0x089665BC with 0; 1-3 call it with 1 and then go to 0x08966204 with
// 0.5, 0.0 or 1.0; 4 goes to 0x089663BC. Any other selector does nothing and gives 0.
GT_FUNCTION(0x08966610u, apply_horizontal_scale_preset, Word, (Game &game, Ptr<Object_08808D54> object, u32 selector)) {
    if (selector >= 5u) return 0u;
    float amount = 0.0f;
    if (selector >= 1u && selector <= 3u) {
        GT_FRAME(0x10u);
        Class_08C8B5E0_set_guarded_bit_six(game, object, 1u);
        if (selector == 1u) amount = 0.5f;
        if (selector == 3u) amount = 1.0f;
    }
    switch (selector) {
    case 0u:
        return Class_08C8B5E0_set_guarded_bit_six(game, object, 0u);
    case 4u:
        return Class_08C8B5E0_set_guarded_bit_pair(game, object, 1u);
    default:
        return Class_08C8B5E0_set_scale_x(game, object, amount);
    }
}

// Copies the object's pair of floats +0x130 / +0x134 to +0x1AC / +0x1B0, through the scope 0x0897E844 builds from `source`.
GT_FUNCTION(0x0897E884u, MToolTipFace_resetScale, Word, (Game &game, u32, u32 source)) {
    return copy_scoped_float_pair(game, mToolTipFace_holder_from, source);
}

// Copies the object's pair of floats +0x130 / +0x134 to +0x1AC / +0x1B0, through the scope 0x089896CC builds from `source`.
GT_FUNCTION(0x0898970Cu, MTextFace_resetScale, Word, (Game &game, u32, u32 source)) {
    return copy_scoped_float_pair(game, mTextFace_holder_from, source);
}

// Walks the list of `map` (sentinel at +0x98) comparing each node's string (+8) with the key's over the shorter length.
// Stops at a node that compares equal and has the key's length. Gives the node reached (the sentinel when none).
GT_FUNCTION(0x08BD5D54u, find_node_by_string_key, Word, (Game &game, Ptr<Object_08BBD3B4> map, Ptr<Object_08BD5D54_1> key_holder)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BBEA18> sentinel = map + 0x98u;
    Ptr<Object_08BBEA18> node = map->f6C.f2C.f0;
    if (node != sentinel) {
        const Ptr<Object_08838DA8_1> key = key_holder->f0;
        do {
            const u32 value_length = word(game, node->f8 - 0xCu);
            put(game, frame.at(0u), value_length);
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(4u), key_length);
            const u32 shortest = word(game, frame.at(key_length < value_length ? 4u : 0u));
            const u32 compared = gt_libc_memcmp(game, node->f8, key, shortest);
            if (compared == 0u && value_length == key_length) break;
            node = node->f0;
        } while (node != sentinel);
    }
    return node;
}

} // namespace gt::game
