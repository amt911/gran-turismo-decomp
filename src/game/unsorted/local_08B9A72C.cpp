// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct StaticChain {
    u32 outer_guard;
    u32 chain_slot;
    u32 inner_guard;
    u32 record;
    u32 vtable;
    u32 tail;
};
struct StaticForward {
    u32 object;
    u32 value;
    u32 record;
};
template <typename Initialise>
void run_once(Game &game, u32 guard, Initialise initialise) {
    if (s8_at(game, guard) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    initialise();
    cxa_guard_release(game, guard);
}
bool initialise_statics_and_forward(Game &game, const StaticChain &chain, u32 object, StaticForward &forward) {
    GT_FRAME(0x20u);
    if (object == 0u) return false;
    const u32 value = call_virtual(game, object, 8u, {object}).v0;
    run_once(game, chain.outer_guard, [&] {
        run_once(game, &g_static_type_info_is_ready, [&] {
            g_static_type_info_record->f0 = 0u;
            g_08D752AC = data_shared_type_name;
            g_08D752B0 = data_static_type_info_table;
        });
        put(game, chain.chain_slot, &g_static_type_info_record);
    });
    run_once(game, chain.inner_guard, [&] {
        put(game, chain.record, 0u);
        put(game, chain.record + 4u, chain.chain_slot);
        put(game, chain.record + 8u, chain.vtable);
    });
    forward.object = object;
    forward.value = value;
    forward.record = chain.record;
    frame.close();
    return true;
}

} // namespace

// Initialises three guarded statics, then forwards the object and its virtual result to find_in_tree_2; returns 0 for a null object.
GT_FUNCTION(0x08B9A72Cu, cast_to_static_type_3, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{&g_08D75098, &g_static_chain_node, &g_08D75090, &g_static_chain_zero_node, data_static_chain_family, 0x08B9A4C4u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return find_in_tree_2(game, forward.object, forward.value, forward.record, 0u);
}

// Initialises three guarded statics, then forwards the object and its virtual result to find_in_tree_3; returns 0 for a null object.
GT_FUNCTION(0x08BA415Cu, find_object_in_tree, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{data_08D750D8, table_family_chain, data_08D750D0, data_08D75DD4, data_08CC0FD8, 0x08BA3AD4u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return find_in_tree_3(game, forward.object, forward.value, forward.record, 0u);
}

// Initialises three guarded statics, then forwards the object and its virtual result to find_tree_node_recursively; returns 0 for a null object.
GT_FUNCTION(0x08BA4A78u, find_object_in_tree_2, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{&g_08D75088, &g_static_list_node_b, &g_08D75080, &g_08D75324, data_08CBF930, 0x08BA4830u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return find_tree_node_recursively(game, forward.object, forward.value, forward.record, 0u);
}

} // namespace gt::game
