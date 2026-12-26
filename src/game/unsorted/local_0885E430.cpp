// Functions that share the helpers of this file.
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
GT_FUNCTION(0x0885E430u, func_0885E430, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08916474(game);
    func_08916194(game);
    func_088C7F64(game);
    func_088C78B4(game);
    func_088D7214(game, word(game, word(game, self) + 0x5ACu), 1u);
    func_088DAFBC(game, word(game, word(game, self) + 0x5ACu), 0u);
    const u32 holder = word(game, word(game, word(game, self) + 0x3F50u) + 0x7Cu);
    frame.close();
    func_088D4D24(game, holder);
}

// 0x08893C78(self); then, when there is an object at self+4, its first virtual function releases word +0, and both are cleared.
GT_FUNCTION(0x08893E90u, func_08893E90, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 left = func_08893C78(game, self);
    const u32 object = word(game, self + 4u);
    if (object == 0u) return left;
    const u32 table = word(game, object);
    high_word_before(game, table);
    const u32 target = word(game, table);
    const u32 member = word(game, self);
    const u32 result = call_pointer(game, target, {object, member}).v0;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    return result;
}

// With the byte at object+0xA68 set meanwhile: stores at object+0xA6C the distances between neighbouring 8-byte points from
// object+0x268 (point_count - 1 of them).
GT_FUNCTION(0x089EDEDCu, func_089EDEDC, Void, (Game &game, u32 object, u32 point_count)) {
    const s32 pairs = signed_of(point_count) - 1;
    put8(game, object + 0xA68u, 1u);
    u32 point = object + 0x268u;
    u32 out = object + 0xA6Cu;
    for (s32 index = 0; index < pairs; ++index) {
        const u32 next = point + 8u;
        const float x = float_at(game, point);
        const float y = float_at(game, point + 4u);
        const float dx = float_at(game, next) - x;
        const float dy = float_at(game, next + 4u) - y;
        const float dx_squared = dx * dx;
        const float dy_squared = dy * dy;
        put_float(game, out, __builtin_sqrtf(dx_squared + dy_squared));
        point = next;
        out += 4u;
    }
    put8(game, object + 0xA68u, 0u);
}

// Runs 0x08C24F04 over the object's range (words +0, +4), then hands the buffer at +0 to 0x08A5BC54 when there is one.
GT_FUNCTION(0x08A75AE0u, func_08A75AE0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_08C24F04(game, word(game, object), word(game, object + 4u));
    const u32 begin = word(game, object);
    if (begin != 0u) func_08A5BC54(game, begin);
}

// For each of the `count` words at `list`: 0x08ADF670(word, flag, value), with the same float for every call.
GT_FUNCTION(0x08ADF794u, func_08ADF794, Void, (Game &game, u32 list, u32 count, u32 flag, float value)) {
    Frame frame(game, 0x20u);
    for (s32 index = 0; index < signed_of(count); ++index) func_08ADF670(game, word(game, list + static_cast<u32>(index) * 4u), flag, value);
}

// Pushes `node` on the list at 0x08D773DC, with +0x8 = first_value and +0xC = second_value.
GT_FUNCTION(0x08B1A8E4u, func_08B1A8E4, Word, (Game &game, u32 node, u32 first_value, u32 second_value)) {
    return push_list_node(game, node, 0x08D773DCu, first_value, second_value);
}

// As func_08B1A8E4, on the list at 0x08D773F8.
GT_FUNCTION(0x08B2DC78u, func_08B2DC78, Word, (Game &game, u32 node, u32 first_value, u32 second_value)) {
    return push_list_node(game, node, 0x08D773F8u, first_value, second_value);
}

// Copies twelve words from the object's data (word +8, at +0x64) to `out`.
GT_FUNCTION(0x08C59FCCu, func_08C59FCC, Void, (Game &game, u32 object, u32 out)) {
    const u32 source = word(game, object + 0x8u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, out + offset, word(game, source + 0x64u + offset));
}

} // namespace gt::game
