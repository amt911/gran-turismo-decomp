// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 checked(Game &game, u32 pointer, u32 message) {
    if (pointer == 0u) gt_core_null_object_check(game);
    return pointer;
}

} // namespace

// 0x08A7DF34 (result = a0, source = a1): joins one or more values of `source` into `result`. The word pair at
// source->+0 / +4 is a vector of pointers whose element count (difference >> 2) decides: fewer than 2 (the small
// path) builds a temporary with func_08A5D438(sp + 0x14) and evaluate_symbol_path(sp + 0x18, result, sp + 0x14, source)
// and, when the temporary at sp + 0x14 exists, hands it (func_08A5D444) to remove_registry_entry_by_key with the value at
// sp + 0x18; a count of exactly 1 uses evaluate_path_in_scope_chain into sp + 0x14 with the temporary at sp + 0x18 instead.
// Otherwise get_item_count_minus_one(source) gives the count: a vector of that many pointers is allocated
// (allocate_memory, page 0x08A696E4), filled by fill_construct_symbols_2 and defaulted to 0x08CF6FDC, its elements 1..n-1
// built from source 0..n-2 by copy_symbol_at_index / assign_reference_2; func_08A76744(sp + 0x28) and Holder_make_empty(sp + 0x14)
// wrap it, evaluate_scoped_path_into_output writes `result`, Holder_copy(sp + 0x18, 0x08CF6ED8) and hModule_take_if_class decide whether the
// last value (copy_symbol_at_index(sp + 0xC)) equals the global at 0x08CF6FA0 (clear_entries_and_evict_cache on the value at sp + 0x18) or must
// be built again from source and assigned to the value at sp + 0x18 (remove_registry_entry_by_key), then every temporary and
// the vector are released and v0 is the last call's result (the vector's word count when its begin pointer is null).
GT_FUNCTION(0x08A7DF34u, remove_entry_by_path_2, Void, (Game &game, Ptr<Object_08808D54> result, Ptr<u32> source)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32[3], local_1C, 0x1Cu);

    GT_LOCAL(Object_08A7C28C_1, temporary, 0x14u);
    GT_LOCAL(u32, other, 0x18u);
    const s32 elements = (static_cast<s32>(source[1u]) - static_cast<s32>(*source)) >> 2;
    if (static_cast<u32>(elements) < 2u) {
        func_08A5D438(game, &temporary.core_holder);
        evaluate_symbol_path(game, address_of(other), result, &temporary.core_holder, source);
        u32 first = temporary.core_holder;
        const Ptr<Object_08808D54> second = other;
        if (first != 0u) {
            if (second == 0u) {
                gt_core_null_object_check(game);
                first = temporary.core_holder;
            }
            const u32 value = func_08A5D444(game, checked(game, first, text_08CB1358));
            remove_registry_entry_by_key(game, second, value);
        }
        gt_core_holder_destroy(game, &other);
        gt_core_holder_destroy(game, &temporary.core_holder);
        return;
    }

    const u32 size = get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(source));
    const u32 bytes = size * 4u;
    if (size == 1u) {
        // The one-element shape: the same join with the temporaries in the other order.
        func_08A5D438(game, &other);
        evaluate_path_in_scope_chain(game, &temporary.core_holder, result, &other, source);
        u32 first = other;
        const Ptr<Object_08808D54> second = temporary.core_holder;
        if (first != 0u) {
            if (second == 0u) {
                gt_core_null_object_check(game);
                first = other;
            }
            const u32 value = func_08A5D444(game, checked(game, first, text_08CB1358));
            remove_registry_entry_by_key(game, second, value);
        }
        gt_core_holder_destroy(game, &temporary.core_holder);
        gt_core_holder_destroy(game, &other);
        return;
    }

    GT_LOCAL(u32, scratch, 4u);
    local_1C[0] = 0u;
    local_1C[1] = 0u;
    local_1C[2] = 0u;
    const u32 block = allocate_memory(game, bytes, 4u);
    local_1C[2] = block + bytes;
    local_1C[0] = block;
    local_1C[1] = block;
    get_global_reference(game, &scratch);
    fill_construct_symbols_2(game, block, size, &scratch);
    Symbol_release(game, &scratch);
    const Ptr<u32> begin_built = local_1C[0];
    local_1C[1] = begin_built + bytes;
    assign_reference_2(game, begin_built, pointer_cast<Object_08A6A23C_1>(&g_empty_symbol));

    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(size - 1u); ++index) {
        const Ptr<u32> element = local_1C[0] + (index + 1u) * 4u;
        copy_symbol_at_index(game, &local_10, pointer_cast<Object_08A759E0_1>(source), index);
        assign_reference_2(game, element, pointer_cast<Object_08A6A23C_1>(&local_10));
        Symbol_release(game, &local_10);
    }

    GT_LOCAL(Object_089E8408_current, range, 0x28u);
    func_08A76744(game, &range, address_of(local_1C[0]));
    Holder_make_empty(game, address_of(temporary));
    evaluate_scoped_path_into_output(game, result, address_of(temporary), &range.f0[0]);
    Holder_copy(game, &other, &g_empty_holder);
    if (hModule_take_if_class(game, address_of(other), &temporary) != 0u) {
        copy_symbol_at_index(game, &local_C, pointer_cast<Object_08A759E0_1>(source), size - 1u);
        const u32 shared = g_all_marker_symbol;
        const u32 built = local_C;
        Symbol_release(game, &local_C);
        if (built != shared) {
            const Ptr<Object_08808D54> target = checked(game, other, text_08CB1360);
            copy_symbol_at_index(game, &local_8, pointer_cast<Object_08A759E0_1>(source), size - 1u);
            remove_registry_entry_by_key(game, target, address_of(local_8));
            Symbol_release(game, &local_8);
        } else {
            clear_entries_and_evict_cache(game, checked(game, other, text_08CB1360));
        }
    }

    gt_core_holder_destroy(game, &other);
    gt_core_holder_destroy(game, &temporary.core_holder);
    destroy_symbol_vector(game, &range.f0[0]);
    release_symbol_range(game, local_1C[0], local_1C[1]);

    const u32 begin = local_1C[0];
    if (begin != 0u) free_memory(game, begin);
}

} // namespace gt::game
