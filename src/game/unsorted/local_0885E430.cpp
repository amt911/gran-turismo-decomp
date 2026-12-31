// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Pushes `node` on the list at `head` (the node points to itself at +4), then stores the two values at +0xC and +0x8.
// Returns the former first node.
u32 push_list_node(Game &game, u32 node, u32 head, u32 first_value, u32 second_value) {
    const u32 old = word(game, head);
    put(game, node + 4u, node);
    put(game, node, old);
    put(game, head, node);
    put(game, node + 0xCu, second_value);
    put(game, node + 0x8u, first_value);
    return old;
}

} // namespace

// Chains 0x08916474, 0x08916194, 0x088C7F64 and 0x088C78B4, sets word(self)[0x5AC] to 1 (0x088D7214) and back to 0
// (0x088DAFBC), then jumps to 0x088D4D24 with word(self)[0x3F50]->+0x7C.
GT_FUNCTION(0x0885E430u, reset_race_services, Void, (Game &game, Ptr<Object_0885E430> self)) {
    GT_FRAME(0x10u);
    get_static_zero_flag_instance(game);
    func_08916194(game);
    func_088C7F64(game);
    func_088C78B4(game);
    shut_down_service(game, self->owner->session, 1u);
    set_and_attach_listener(game, self->owner->session, 0u);
    const Ptr<Object_08861CB0_1> holder = self->owner->request_table->f7C;
    frame.close();
    clear_delay_start_seconds(game, holder);
}

// 0x08893C78(self); then, when there is an object at self+4, its first virtual function releases word +0, and both are cleared.
GT_FUNCTION(0x08893E90u, release_data, Word, (Game &game, Ptr<Object_08893E90> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08893C78_result> left = free_object_payload(game, pointer_cast<Object_08893C78>(self));
    const Ptr<Object_08893E90_object> object = self->f4;
    if (object == 0u) return left;
    const Ptr<Object_08893E90_table> table = object->f0;
    high_word_before(game, table);
    const u32 target = table->f0;
    const u32 member = self->f0;
    const u32 result = call_pointer(game, target, {object, member}).v0;
    self->f0 = 0u;
    self->f4 = 0u;
    return result;
}

// With the byte at object+0xA68 set meanwhile: stores at object+0xA6C the distances between neighbouring 8-byte points from
// object+0x268 (point_count - 1 of them).
GT_FUNCTION(0x089EDEDCu, compute_segment_lengths, Void, (Game &game, Ptr<Object_089EDEDC> object, u32 point_count)) {
    const s32 pairs = signed_of(point_count) - 1;
    object->fA68 = 1u;
    Ptr<Object_089EDEDC_next> point = address_of(object->points);
    Ptr<float> out = address_of(object->segment_lengths);
    for (s32 index = 0; index < pairs; ++index) {
        const Ptr<Object_089EDEDC_next> next = point + 8u;
        const float x = point->f0;
        const float y = point->f4;
        const float dx = next->f0 - x;
        const float dy = next->f4 - y;
        const float dx_squared = dx * dx;
        const float dy_squared = dy * dy;
        *out = __builtin_sqrtf(dx_squared + dy_squared);
        point = next;
        ++out;
    }
    object->fA68 = 0u;
}

// Runs 0x08C24F04 over the object's range (words +0, +4), then hands the buffer at +0 to 0x08A5BC54 when there is one.
GT_FUNCTION(0x08A75AE0u, destroy_symbol_range_pair, Void, (Game &game, Ptr<Object_08A75AE0> object)) {
    GT_FRAME(0x20u);
    release_symbol_range(game, object->f0, object->f4);
    const u32 begin = object->f0;
    if (begin != 0u) free_memory(game, begin);
}

// For each of the `count` words at `list`: 0x08ADF670(word, flag, value), with the same float for every call.
GT_FUNCTION(0x08ADF794u, stop_listed_entries, Void, (Game &game, Ptr<u32> list, u32 count, u32 flag, float value)) {
    GT_FRAME(0x20u);
    for (s32 index = 0; index < signed_of(count); ++index) stop_with_optional_fade(game, list[index], flag, value);
}

// Pushes `node` on the list at 0x08D773DC, with +0x8 = first_value and +0xC = second_value.
GT_FUNCTION(0x08B1A8E4u, push_node_with_values, Word, (Game &game, Ptr<Object_08B1A8E4> node, u32 first_value, u32 second_value)) {
    return push_list_node(game, node, &g_shutdown_callbacks, first_value, second_value);
}

// As push_node_with_values, on the list at 0x08D773F8.
GT_FUNCTION(0x08B2DC78u, register_power_listener, Word, (Game &game, Ptr<Object_08B1A8E4> node, u32 first_value, u32 second_value)) {
    return push_list_node(game, node, &g_power_listeners, first_value, second_value);
}

// Copies twelve words from the object's data (word +8, at +0x64) to `out`.
GT_FUNCTION(0x08C59FCCu, copy_twelve_source_words, Void, (Game &game, Ptr<Object_08C59FCC> object, u32 out)) {
    const u32 source = object->f8;
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, out + offset, word(game, source + 0x64u + offset));
}

} // namespace gt::game
