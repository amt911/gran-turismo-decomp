// Structured rewrites of functions from 08B0DE3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self): calls the virtual method at slot +8 of `self`'s vtable, then tail-calls its slot +0x10 with a0 = self.
GT_FUNCTION(0x08B0DE3Cu, call_slots_8_and_10, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    u32 target;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 8u, {self});
        target = self->method_table->f10;
    }
    call_address(game, target, {self});
}

// (self): calls 0x08B34888 on the member at self + 4, clears the byte at self + 0xE8 and tail-calls 0x08B34B24 on the member.
GT_FUNCTION(0x08B0E31Cu, clear_flag_locked, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    const Ptr<Object_08ACD404_1> member = address_of(self->lock);
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        RecursiveLock_acquire(game, member);
        put8(game, self + 0xE8u, 0u);
    }
    RecursiveLock_release(game, member);
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
GT_FUNCTION(0x08B0E8DCu, destroy_08cd6500_base, Void, (Game &game, Ptr<Object_08B0E85C> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        self->method_table = methods_08CD7C68;
        self->fF8.method_table = methods_08CD7C98;
        func_08B1FD74(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, address_of(self->method_table));
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
GT_FUNCTION(0x08B0E920u, Class_08CD7C68_destroy, Void, (Game &game, Ptr<Object_08B0E85C> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        self->method_table = methods_08CD7C68;
        self->fF8.method_table = methods_08CD7C98;
        func_08B1FD74(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, address_of(self->method_table));
}

// (record, source, pair): prepares the frame through 0x08B0CE58 / 0x08B0DC34, asks 0x08B0EA48 for an object built from `source`
// and the frame; when there is one, copies `pair` into the frame, sets the object's fields (+0x7C = 1, +0x94 = 9), runs 0x08B0DE3C
// on it, copies 12 words from object + 0xA8 and 3 words from object + 0xD8 into `record`, and passes it to 0x08B0EA58. 0x08B0DCA8
// closes the frame; returns `record`.
GT_FUNCTION(0x08B0EE34u, run_file_request_kind_nine, Void, (Game &game, Ptr<Object_08B0EE34> record, u32 source, Ptr<Object_08B0EE34_2> pair)) {
    GT_FRAME(0x140u);
    GT_LOCAL(Object_08B0DC34, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(record));
    Class_08CD7C08_construct_2(game, &local_0);
    const Ptr<Object_08AC0248_1> object = func_08B0EA48(game, address_of(local_0), source);
    if (object != 0u) {
        local_0.file_request.f28 = pair->f0;
        local_0.file_request.f2C = pair->f4;
        local_0.file_request.f30 = 0u;
        put(game, object + 0x7Cu, 1u);
        put(game, object + 0x94u, 9u);
        call_slots_8_and_10(game, object);
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, record + offset, word(game, object + 0xA8u + offset));
        const u32 tail_middle = word(game, object + 0xDCu);
        const u32 tail_end = word(game, object + 0xE0u);
        record->f30 = word(game, object + 0xD8u);
        record->tail_middle = tail_middle;
        record->f38 = tail_end;
        func_08B0EA58(game, object);
    }
    Class_08CD7C08_destroy(game, pointer_cast<Object_08B0DBF8>(&local_0));
}

// (record, source, pair): as 0x08B0EE34 with the value 5 stored at object + 0x94.
GT_FUNCTION(0x08B0F608u, run_file_request_kind_five, Void, (Game &game, Ptr<Object_08B0F608> record, u32 source, Ptr<Object_08B0F608_2> pair)) {
    GT_FRAME(0x140u);
    GT_LOCAL(Object_08B0DC34, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(record));
    Class_08CD7C08_construct_2(game, &local_0);
    const Ptr<Object_08AC0248_1> object = func_08B0EA48(game, address_of(local_0), source);
    if (object != 0u) {
        local_0.file_request.f28 = pair->f0;
        local_0.file_request.f2C = pair->f4;
        local_0.file_request.f30 = 0u;
        put(game, object + 0x7Cu, 1u);
        put(game, object + 0x94u, 5u);
        call_slots_8_and_10(game, object);
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, record + offset, word(game, object + 0xA8u + offset));
        const u32 tail_middle = word(game, object + 0xDCu);
        const u32 tail_end = word(game, object + 0xE0u);
        record->f30 = word(game, object + 0xD8u);
        record->tail_middle = tail_middle;
        record->tail_end = tail_end;
        func_08B0EA58(game, object);
    }
    Class_08CD7C08_destroy(game, pointer_cast<Object_08B0DBF8>(&local_0));
}

// 0x08B0EA48 builds the record; when it is set, the object at record + 0x54 gets its vtable slot +8 called, and the returned item takes
// the mode byte at +0x14, the value at +0x28/+0x2C and a zero at +0x30. Clears record + 0x7C, copies the first range (when non-zero) to
// record + 0x6C/+0x70 and the second to +0x74/+0x78. Returns the record.
GT_FUNCTION(0x08B0F840u, create_and_setup_record, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B0F840_2> value, Ptr<Object_08B0F840_3> ranges, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, first, second);
    if (record != 0u) {
        const Ptr<Object_08C3C65C> owner = word(game, record + 0x54u);
        const Ptr<Object_08B0F840_item> item = call_virtual(game, owner, 8u, {owner}).v0;
        item->f30 = 0u;
        item->mode = mode;
        item->f28 = value->f0;
        item->f2C = value->f4;
        put(game, record + 0x7Cu, 0u);
        if (ranges->first_low != 0u) {
            put(game, record + 0x6Cu, ranges->first_low);
            put(game, record + 0x70u, ranges->first_high);
        }
        if (ranges->second_low != 0u) {
            put(game, record + 0x74u, ranges->second_low);
            put(game, record + 0x78u, ranges->second_high);
        }
    }
    return record;
}

} // namespace gt::game
