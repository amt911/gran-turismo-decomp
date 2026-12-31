// Structured rewrites of functions from 088910C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08890288(a0+8, word at a0, word at a0+4) inside a 0x10-byte frame and returns its result.
GT_FUNCTION(0x088910C0u, attach_replay_buffer_2, Word, (Game &game, Ptr<Object_088910C0> self)) {
    const u32 low = self->low;
    const u32 high = self->high;
    GT_FRAME(0x10u);
    return attach_replay_buffer(game, address_of(self->replay_buffer), low, high);
}

// When 0x08891568 accepts (a0, flag_word), configures the sub-object at (*a0)+0x14: 0x08891D60(sub, 1),
// 0x08891D28(sub, flag_word & 0xFF), then tail-calls 0x08891984(sub) after closing the frame.
GT_FUNCTION(0x08891E08u, prepare_replay_entry_with_flag, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    u32 result = 0u;
    Ptr<Object_08891014> answer = 0u;
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        if ((result = func_08891568(game, self)) == 0u) return result;
        const Ptr<Object_088910E4> object = self->replay;
        flush_pending_replay_stream(game, address_of(object->replay_stream), 1u);
        dispatch_on_mode_flag(game, address_of(self->replay->replay_stream), flag);
        answer = address_of(self->replay->replay_stream);
    }
    return prepare_current_replay_entry(game, answer);
}

// Destructor: stores vtable 0x08CC20A8, releases the objects at +0x38 and +0x30 through their slot +4 and clears both slots,
// calls 0x088F897C(self) and tail-calls 0x08B64654(self).
GT_FUNCTION(0x0889844Cu, Class_08CC20A8_destroy_and_free, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    {
        GT_FRAME(0x10u);
        self->replay = pointer_cast<Object_088910E4>(methods_08CC20A8);
        const Ptr<Object_088C4D5C> first = word(game, self + 0x38u);
        if (first != 0u) call_virtual(game, first, 4u, {first});
        put(game, self + 0x38u, 0u);
        const Ptr<Object_08898FF8> second = word(game, self + 0x30u);
        if (second != 0u) call_virtual(game, second, 4u, {second});
        put(game, self + 0x30u, 0u);
        func_088F897C(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

} // namespace gt::game
