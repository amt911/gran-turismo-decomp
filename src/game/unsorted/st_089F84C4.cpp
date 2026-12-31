// Structured rewrites of functions from 089F84C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F84C4 {

using namespace gt::game::structured;

namespace {

// Copies the 8-byte constant at `constant` to `copy` and hands it to `function` with the object, its name and its parent.
static void register_constant_080(Runtime &rt, AllegrexContext &ctx, u32 function, u32 object, u32 name, u32 copy, u32 parent,
                                  u32 constant) {
    const u32 low = word(rt, constant);
    const u32 high = word(rt, constant + 4u);
    put(rt, copy, low);
    put(rt, copy + 4u, high);
    give(ctx, constant);
    call(rt, ctx, function, {object, name, copy, parent, low, high});
}

} // namespace

} // namespace st_089F84C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F84C4;

// (list, object, mode, point): mode 0 resolves the object's handle, builds a holder from it and stores that in the list;
// mode 1 applies the point to the resolved object. Other modes do nothing and return 1.
GT_FUNCTION(0x089F84C4u, mFaceColorInterpolator_end_value, Void, (Game &game, u32 list, u32 object, u32 mode, u32 point)) {
    GT_FRAME(0x50u);
    const auto resolve = [&](Ptr<Object_089F7E5C> handle) {
        mFaceColorInterpolator_holder_from(game, handle, object);
        const u32 target = handle->f0;
        if (target == 0u) gt_core_null_object_check(game);
        return target;
    };
    if (mode == 0u) {
        GT_LOCAL(Object_089F7E5C, handle, 4u);
        GT_LOCAL(u32, holder, 8u);
        GT_LOCAL(Object_089F9B34, built, 0xCu);
        const Ptr<Object_089F7D30> target = resolve(&handle);
        const Ptr<Object_089F9B34> source = mFaceColorInterpolator_getEndValue(game, target, 0u);
        copy_color_array_storage(game, &built, source);
        build_color_array_from_copy(game, address_of(holder), &built);
        const u32 held = holder;
        if (list != address_of(holder)) gt_core_holder_reset(game, list, held);
        gt_core_holder_destroy(game, &holder);
        destroy_range_and_free(game, &built);
        gt_core_holder_destroy(game, &handle.f0);
    } else {
          // the `mode == 1` constant
        if (mode != 1u) return;
        GT_LOCAL(Object_089F7E5C, handle, 0u);
        GT_LOCAL(Object_089F7BD4_1, converted, 0x1Cu);
        construct_from_color(game, pointer_cast<Object_089F9D80>(&converted), point);
        const Ptr<Object_089F7C44> target = resolve(&handle);
        set_all_end_values_2(game, target, &converted);
        gt_core_holder_destroy(game, &handle.f0);
        destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&converted));
    }
}

// (object): constructor. Sets the vtables, makes one block for the three pointers at +0xA8..+0xB0, initialises it from
// temporaries and returns it.
GT_FUNCTION(0x089F967Cu, mFaceColorInterpolator_construct, Void, (Game &game, Ptr<mFaceColorInterpolator> object)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, source, 4u);
    const u32 first = frame.at(0x24u);
    const u32 second = frame.at(0x34u);
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(object));
    object->method_table = pointer_cast<Object_089F78A4_0>(methods_of_mFaceColorInterpolator);
    object->f38 = methods_08CC7E24;
    object->records.begin = 0u;
    object->records.end = 0u;
    object->records.capacity = 0u;
    const Ptr<Object_08BE834C> block = allocate_memory(game, 0u, 4u);
    object->records.begin = pointer_cast<Object_089A0774>(block);
    object->records.end = pointer_cast<Object_08BECEAC_2>(block);
    object->records.capacity = pointer_cast<Object_0897434C>(block);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&source));
    source = pointer_cast<Object_089F9B34>(methods_08CCFC90);
    construct_with_default_record_2(game, first);
    construct_with_default_record_2(game, second);
    construct_record_copies_2(game, block, 0u, pointer_cast<Object_08BE834C_2>(&source));
    source = pointer_cast<Object_089F9B34>(methods_08CCFC90);
    destroy_range_and_free(game, second);
    destroy_range_and_free(game, first);
    func_089D6684(game, &source);
    const Ptr<Object_08BE834C> begin = pointer_cast<Object_08BE834C>(object->records.begin);
    object->records.end = pointer_cast<Object_08BECEAC_2>(begin);
    object->answer = 0u;
}

// (object, key): sets the object's vtable, then walks the registry's tree until the node whose key (+0x14) is `key`,
// which is handled by 0x08B855E0 with the object. Returns the object.
GT_FUNCTION(0x089F9ED4u, construct_name_from_key, Void, (Game &game, Ptr<u32> object, u32 key)) {
    GT_FRAME(0x20u);
    *object = pointer_cast<u32>(&g_empty_string_table);
    Ptr<Object_08B5F174> node = Ptr<Object_0896BF44>(get_static_tree(game))->string_tree.leftmost.leftmost;
    const Ptr<Object_08B5F174> end = address_of(Ptr<Object_0896BF44>(get_static_tree(game))->string_tree);
    while (node != end) {
        if (key == node->entry.key) {
            String_assign(game, object, node + 0x10u);
            break;
        }
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }
}

// (vector, value): stores the value at +0xC. A value >= 0 selects a source vector to copy and, if one 32-byte entry
// results, applies the value to it and resets it to -1 (returns -1, else 1). A negative value resizes to one white entry.
GT_FUNCTION(0x089FB25Cu, set_entry_index, Void, (Game &game, Ptr<Object_089FB25C> vector, u32 value)) {
    GT_FRAME(0x30u);
    vector->entry_index = value;
    if (signed_of(value) >= 0) {
        const u32 found = get_twelve_byte_entry_address(game, value);
        if (vector != found) assign_element_vector(game, pointer_cast<Object_08C0DCF0>(vector), found);
        const Ptr<Object_08A0B050> begin = vector->begin;
        const Ptr<Object_08BE6028> end = vector->end;
        if (signed_of(end - begin) >> 5 != 1) {
            return;
        }
        set_index_and_load_entry(game, begin, vector->entry_index);
        vector->entry_index = 0xFFFFFFFFu;
    } else {
        const Ptr<Object_08BE6028> end = vector->end;
        const Ptr<Object_08A0B050> begin = vector->begin;
        const u32 filler = frame.at(0u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
        put_float(game, filler, 1.0f);
        put(game, filler + 0x10u, 0xFFFFFFFFu);
        put_float(game, filler + 0xCu, 1.0f);
        put_float(game, filler + 8u, 1.0f);
        put_float(game, filler + 4u, 1.0f);
        if (count >= 2u) {
            erase_vector4_element_range_2(game, pointer_cast<Object_08C0DBBC>(vector), address_of(begin->f20), end);
        } else {
            fill_insert_elements_2(game, pointer_cast<Object_089E8408_current>(vector), end, 1u - count, filler);
        }
        set_index_and_load_entry(game, vector->begin, vector->entry_index);
    }
}

} // namespace gt::game

