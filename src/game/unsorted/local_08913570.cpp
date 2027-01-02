// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool drop_count(Game &game, u32 address) {
    const u32 previous = word(game, address);
    put(game, address, previous - 1u);
    return previous == 1u;
}

void release(Game &game, u32 object) {
    if (object == 0u) return;
    if (!drop_count(game, object + 4u)) return;
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    if (!drop_count(game, object + 8u)) return;
    call_pointer(game, word(game, word(game, object) + 0xCu), {object});
}

} // namespace

GT_FUNCTION(0x08913570u, destroy_class_08cc5810_object, Void, (Game &game, Ptr<Object_08911594_1> self)) {
    GT_FRAME(0x20u);
    release_buffers_under_lock(game, self);
    // Four 0x40-byte elements, each with the four members at +0x34, +0x2C, +0x1C, +0xC.
    const Ptr<Object_08911FAC_low> last = self + 0x800u;
    for (u32 element = self + 0x900u;;) {
        if (element == last) break;
        element -= 0x40u;
        release(game, Ptr<Object_08913570_element>(element)->f34);
        release(game, Ptr<Object_08913570_element>(element)->f2C);
        release(game, Ptr<Object_08913570_element>(element)->f1C);
        release(game, Ptr<Object_08913570_element>(element)->fC);
    }
    release(game, word(game, self + 0x110u));
    release(game, word(game, self + 0x108u));
    release(game, word(game, self + 0x100u));
    release(game, word(game, self + 0xF8u));
    release(game, word(game, self + 0xF0u));
    // The two 8-byte records at self + 0xE4 and self + 0xDC: their pointer at +4.
    release(game, self->mutex.channel.fC0);
    release(game, word(game, self + 0xDCu + 4u));
    release(game, word(game, self + 0xD8u));
    Class_08CD5F28_destroy(game, self + 0xB0u);
    Class_08CD5F28_destroy(game, self + 0x8Cu);
    Class_08CD5F28_destroy(game, self + 0x68u);
    Class_08CD5F28_destroy(game, self + 0x44u);
    release(game, self->mutex.channel.owner_thread);
    release(game, self->mutex.channel.first_node);
    frame.close();
    LightMutex_delete_mutex(game, self);
}

} // namespace gt::game
