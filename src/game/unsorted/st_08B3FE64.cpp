// Structured rewrites of functions from 08B3FE64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, argument): resets `self` with 0x08B3F838, stores `argument` with 0x08B3F7B4, then tail-calls 0x08B3F7A8(self, 2).
GT_FUNCTION(0x08B3FE64u, func_08B3FE64, Word, (Game &game, Ptr<u8> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        clear_record_words_and_bytes(game, self);
        func_08B3F7B4(game, pointer_cast<Object_08B3F7B4>(self), value);
    }
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

// (self): through the object at self + 0xB0, calls its virtual slots +0x74 and +0x78 with the callbacks 0x08B41AD0 and
// 0x08B447B0 (each with self as third argument), then tail-calls slot +0x6C with 0x08B45EB8 and self.
GT_FUNCTION(0x08B40080u, register_callbacks, Void, (Game &game, Ptr<Object_08B08450> self)) {
    u32 target;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const Ptr<Object_08B46270> first = self->owner;
        call_virtual(game, first, 0x74u, {first, 0x08B41AD0u, self});
        const Ptr<Object_08B46270> second = self->owner;
        call_virtual(game, second, 0x78u, {second, 0x08B447B0u, self});
        const Ptr<Object_08B46270> object = self->owner;
        target = object->method_table->f6C;
    }
    call_address(game, target, {self->owner, 0x08B45EB8u, self});
}

// (object): calls the object's +0xB0 virtual slot +0x48 with the word at +0xC0; on 1 it calls slot +0x68 with
// (0x4E21, frame block, 0xC, 1, the word at +0xC0) and stores -1 at +0xC0; on a negative answer it stores -1 at +0xC0
// and 1 at +0xB8. v0 is the answer (or -1), v1 is 1 after the 1 path.
GT_FUNCTION(0x08B408B0u, poll_pending_request, Void, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 answer = call_virtual(game, object->owner, 0x48u, {object->owner, object->request_id}).v0;
    if (answer == 1u) {
        const u32 scale = object->scale;
        const Ptr<Object_08B46270> sub = object->owner;
        put(game, frame.at(8u), 0u);
        put16(game, frame.at(8u), scale);
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        call_virtual(game, sub, 0x68u, {sub, 0x4E21u, frame.at(0u), 0xCu, object->request_id, 1u});
        object->request_id = 0xFFFFFFFFu;
    } else if (signed_of(answer) < 0) {
        object->request_id = 0xFFFFFFFFu;
        object->flags[2u] = 1u;
    }
}

// (self, probe, value2, value3, value4, byte5): when virtual slot +0xA4(self) is non-zero and the halfword at probe
// equals slot +0x90(self), calls slot +0x98 of self + 0xB0 with (value2, value3, value4) and answers 1; otherwise when
// the word at probe + 8 is non-negative calls slot +0x68 with (value2, value3, value4, that word, byte5) and answers
// whether it was non-zero. v1 holds the same answer.
GT_FUNCTION(0x08B40950u, send_to_entry, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B40950_1> probe, u32 value2, u32 value3, u32 value4, u32 flag_word)) {
    const u32 byte5 = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (call_virtual(game, self, 0xA4u, {self}).v0 == 0u) {
        return 0u;
    }
    const u32 key = probe->f0;
    const u32 probed = call_virtual(game, self, 0x90u, {self}).v0;
    if (key == probed) {
        call_virtual(game, self->owner, 0x98u, {self->owner, value2, value3, value4});
        return 1u;
    }
    const u32 limit = probe->limit;
    if (signed_of(limit) < 0) {
        return 0u;
    }
    const u32 answer = call_virtual(game, self->owner, 0x68u, {self->owner, value2, value3, value4, limit, byte5}).v0 != 0u ? 1u : 0u;
    return answer;
}

// (self, probe, value2): calls 0x08B40950 with a three-word zero frame block as the out-record and the constants 4, 0xC, 1.
GT_FUNCTION(0x08B40A40u, send_type_four_message, Void, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B40A40_1> probe, u32 value2)) {
    GT_FRAME(0x20u);
    put(game, frame.at(8u), value2);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    send_to_entry(game, self, pointer_cast<Object_08B40950_1>(probe), 4u, frame.at(0u), 0xCu, 1u);
}

// (self, a1, a2, record, kind): when kind is 0x10, reads the word at record + 8 and stores it at self + 0x944 when it is 0
// or 1 (nothing for other values); v0 is 1.
GT_FUNCTION(0x08B40C18u, set_flag_from_record, Void, (Game &game, Ptr<Object_08B40C18> self, u32, u32, Ptr<Object_08B40C18_3> object, u32 kind)) {
    if (kind != 0x10u) return;
    const u32 value = object->f8;
    if (value == 0u) {
        self->f944 = 0u;
        return;
    }
    if (value == 1u) self->f944 = value;
}

// When `kind` is 0xC, tail-calls the virtual method at slot +0x40 of `self` with the same arguments.
GT_FUNCTION(0x08B40D30u, forward_to_virtual_method, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth, u32 kind, u32 sixth, u32 seventh, u32 eighth)) {
    if (kind != 0xCu) return;
    call_slot(game, self, 0x40u, {self, second, third, fourth, kind, sixth, seventh, eighth});
}

// (self, a1, a2, source, kind): when kind is 0x18, calls 0x08B3F098 on self + 0x8DC with a1 and the words at source + 8 and
// + 0xC; a non-null result gets byte + 5 set to 1 and answers 1. Otherwise answers 0x18.
GT_FUNCTION(0x08B41320u, flag_element_by_word_pair, Void, (Game &game, u32 self, u32 second, u32, Ptr<Object_08B41320_3> source, u32 kind)) {
    const u32 owner = self + 0x8DCu;
    GT_FRAME(0x10u);
    if (kind != 0x18u) return;
    const u32 third = source->f8;
    const u32 fourth = source->fC;
    const Ptr<Object_08B42618_1> found = find_element_by_word_pair(game, owner, second, third, fourth);
    if (found == 0u) return;
    found->f5 = 1u;
}

} // namespace gt::game
