// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

namespace vfpu {
using namespace gt::vfpu;
}

} // namespace

// Builds a stack buffer of ((self->field_4->field_18 + 0x1E) & ~0xF) bytes and runs read_bit_fields_3(self, source, buffer)
// then decode_packed_record(self, buffer, destination) over it.
GT_FUNCTION(0x08939828u, read_and_decode_record, Void, (Game &game, Ptr<Object_089382B0> self, Ptr<u8> source, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {30u, 0x1Cu}, {31u, 0x20u}});
    VariableFrame locals(game, 0u);
    const u32 count = word(game, self->f4 + 0x18u);
    const Ptr<u8> buffer = locals.alloca_bytes(count, 0x1Eu, 4);
    read_bit_fields_3(game, self, source, buffer);
    decode_packed_record(game, self, buffer, destination);
}

// Builds a stack array of (word at 0x08D4069C) words rounded up to 16 bytes, fills it with collect_unflagged_nodes(buffer, 0), which
// returns the count, and hands buffer, count and self to set_flag_on_all_nodes.
GT_FUNCTION(0x08ADFFF4u, set_flag_on_unflagged, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {30u, 0x18u}, {31u, 0x1Cu}});
    VariableFrame locals(game, 0u);
    call_enter_hook(game);
    const Ptr<u32> buffer = locals.alloca_bytes(g_entry_capacity * 4u, 0xFu, 4);
    const u32 count = collect_unflagged_nodes(game, buffer, 0u);
    call_leave_hook(game);
    set_flag_on_all_nodes(game, buffer, static_cast<s32>(count), self);
}

// Gets an object from get_object_if_flagged(self, mode ^ 2) and returns its virtual +0xF0(object, mode == 2 ? value : -1, extra),
// or 0 when there is no object; the result is also left in v1.
GT_FUNCTION(0x08B0A6E0u, call_flagged_object_handler, Word, (Game &game, Ptr<Object_08B0A5F0> self, u32 mode, u32 value, u32 extra)) {
    GT_FRAME(0x10u);
    const u32 kind = mode ^ 2u;
    const u32 middle = kind == 0u ? value : 0xFFFFFFFFu;
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    VisibleRegisters visible(game);
    visible.set(0u, middle);
    visible.set(1u, extra);
    const Ptr<Object_08B0A5F0_result> object = get_object_if_flagged(game, self);
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(game, object, 0xF0u, {object, middle, extra}).v0;
    high_word_before(game, answer);
    return answer;
}

// Looks up `value` (index LocaleId_index_of(value)) in the table at *(state + 4), bounded by the count at state + 8, and ends in
// install_facet(out, value, entry). A zero or out-of-range entry is reported (throw_runtime_error); if that returns, the original
// runs on into install_listed_facets with its frame still open.
GT_FUNCTION(0x08B5D6B0u, install_facet_by_id, Void, (Game &game, Ptr<Object_08B5D3DC> out, Ptr<Object_08B5D6B0_1> state, u32 value)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 index = LocaleId_index_of(game, value);
    const u32 last = state->count - 1u;
    u32 entry = 0u;
    if (index <= last) entry = state->entries[index];
    if (entry == 0u) {
        throw_runtime_error(game, text_08CB57AC);
        const Ptr<Object_08B5D3DC> first = later_argument(game, 0u);
        const Ptr<Object_08B5D6B0_1> second = later_argument(game, 1u);
        const Ptr<Object_08B5D72C_2> third = later_argument(game, 2u);
        install_listed_facets(game, first, second, third);
        return;
    }
    frame.close();
    install_facet(game, out, value, entry);
}

// A variadic-style wrapper (spills a2..t3 into its own dead frame): returns func_08C46D6C(object).
GT_FUNCTION(0x08C46D74u, forward_variadic_call, Word, (Game &game, Ptr<Object_08AFD524> object, u32)) {
    GT_SHARED_FRAME(0x30u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    for (u32 number = 2u; number < 8u; ++number) put(game, frame.at(0x10u + 4u * number), later_argument(game, number));
    return func_08C46D6C(game, object);
}

} // namespace gt::game
