// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kStateMethod = 0x08BD0C84u;  // registered as its own continuation
constexpr u32 kNameA = &g_08CE1294;        // global strings used as lookup keys
constexpr u32 kNameB = &g_08CE1290;

// Frees the copy-on-write string whose characters pointer is at `slot`.
void free_string(Game &game, u32 slot, u32 allocator) {
    const u32 chars = word(game, slot);
    if (chars - 0xCu == data_shared_empty_cell) return;  // the shared empty rep
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, 0x08B93554u, {chars - 0xCu, allocator});
}

// The holder pair {object, counted block} of the key in the record at +0x38.
u32 key_pair(Game &game, u32 self) { return func_089624EC(game, word(game, self + 0x38u) + 0x10u); }

// The object's virtual "step".
void step(Game &game, u32 self, u32 event) { call_virtual(game, self, 0xCu, {self, event}); }

// Looks a name up and keeps {found, object, block} at +0x7C, +0x80, +0x84.
void lookup_name(Game &game, const Frame &frame, u32 self, u32 name_address, u32 text, u32 allocator, u32 result) {
    const u32 pair = key_pair(game, self);
    String_construct_characters(game, frame.at(text), word(game, name_address), frame.at(allocator));
    find_or_create_shared_entry(game, frame.at(result), pair, frame.at(text));
    put8(game, self + 0x7Cu, u8_at(game, frame.at(result)));
    const u32 object = word(game, frame.at(result) + 4u);
    u32 block = word(game, frame.at(result) + 8u);
    const u32 old_block = word(game, self + 0x84u);
    put(game, self + 0x80u, object);
    if (block != old_block) {
        retain_block(game, block);
        release_block(game, word(game, self + 0x84u));
        put(game, self + 0x84u, block);
        block = word(game, frame.at(result) + 8u);
    }
    release_block(game, block);
}

// As release_block, with the address of the pair being assigned still in the second argument of the dispose call, as the original has it.
void release_assigned(Game &game, u32 block, u32 assigned) {
    if (block == 0u || !count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block, assigned});
    if (count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

// {+0x88, +0x8C} = {object, the block at +0x84}.
void assign_current(Game &game, u32 self, u32 object) {
    const u32 block = word(game, self + 0x84u);
    retain_block(game, block);
    const u32 old_block = word(game, self + 0x8Cu);
    put(game, self + 0x88u, object);
    if (block != old_block) {
        retain_block(game, block);
        release_assigned(game, word(game, self + 0x8Cu), self + 0x88u);
        put(game, self + 0x8Cu, block);
    }
    release_assigned(game, block, self + 0x88u);
}

// Publishes the two shared pointers into the holder's record.
void publish(Game &game, u32 self) {
    const u32 current = word(game, self + 0x88u);
    const u32 pending = word(game, self + 0x94u);
    const u32 table = word(game, current + 0x48u);
    const u32 record = word(game, self + 0x38u);
    if (pending != 0u) {
        put(game, record + 4u, pending);
        put(game, record, 0u);
    } else {
        const u32 default_value = word(game, table + 0x74u);
        put(game, record + 4u, 0u);
        put(game, record, default_value);
    }
    put(game, record + 8u, word(game, self + 0x94u));
    assign_shared_pointer_retain_release(game, record + 0xCu, self + 0x98u);
    put(game, record + 0x20u, word(game, self + 0x88u));
    assign_shared_pointer_retain_release(game, record + 0x24u, self + 0x8Cu);
}

// {+0x94, +0x98} = {object, the block at +0x84}, then publishes.
void adopt_pending(Game &game, const Frame &frame, u32 self, u32 object) {
    const u32 block = word(game, self + 0x84u);
    put(game, frame.at(0x34u), object);
    put(game, frame.at(0x38u), block);
    retain_block(game, block);
    put(game, self + 0x94u, word(game, frame.at(0x34u)));
    assign_shared_pointer_retain_release(game, self + 0x98u, frame.at(0x38u));
    release_block(game, word(game, frame.at(0x38u)));
    publish(game, self);
}

// Queues this method on the lookup of name A and sets the state to wait in.
void wait_for_name(Game &game, const Frame &frame, u32 self, u32 state, u32 text, u32 allocator, u32 request, u32 allocator_end) {
    step(game, self, frame.at(0x7Cu));
    put(game, self + 4u, state);
    const u32 pair = key_pair(game, self);
    String_construct_characters(game, frame.at(text), word(game, kNameA), frame.at(allocator));
    put(game, frame.at(request), kStateMethod);
    put(game, frame.at(request + 4u), 0u);
    add_listener_or_call(game, pair, frame.at(text), frame.at(request), self);
    free_string(game, frame.at(text), frame.at(allocator_end));
}

// Looks name B up; used when the current object's table has no default.
void look_up_second(Game &game, const Frame &frame, u32 self) {
    lookup_name(game, frame, self, kNameB, 0x20u, 0xBu, 0x98u);
    free_string(game, frame.at(0x20u), frame.at(3u));
    if (u8_at(game, self + 0x7Cu) == 0u) {
        const u32 object = word(game, self + 0x80u);
        if (object != 0u) {
            adopt_pending(game, frame, self, object);
        } else {
            wait_for_name(game, frame, self, 0xE7u, 0x18u, 9u, 0x3Cu, 1u);
        }
        return;
    }
    const u32 pair = func_089624EC(game, word(game, self + 0x38u) + 0x10u);
    make_shared_pointer(game, frame.at(0x54u), pair, kNameB);
    put(game, self + 0x9Cu, word(game, frame.at(0x54u)));
    assign_shared_pointer_retain_release(game, self + 0xA0u, frame.at(0x58u));
    release_block(game, word(game, frame.at(0x58u)));
    start_keyed_request(game, self, 0u, self + 0x5Cu, 1u, 0u);
    put(game, self + 4u, 0xBCu);
    step(game, self, frame.at(0x7Cu));
    const u32 owner = word(game, self + 8u);
    call_virtual(game, owner, 8u, {owner});
}

// After {+0x88, +0x8C} changed: publishes if the object's table has a default, else looks name B up.
void after_assign(Game &game, const Frame &frame, u32 self) {
    const u32 object = word(game, self + 0x88u);
    if (word(game, word(game, object + 0x48u) + 0x74u) != 0u) {
        publish(game, self);
        return;
    }
    look_up_second(game, frame, self);
}

// State 0, name A found: builds the shared object and goes to state 0x69.
void start_request(Game &game, const Frame &frame, u32 self) {
    const u32 pair = func_089624EC(game, word(game, self + 0x38u) + 0x10u);
    make_shared_pointer(game, frame.at(0x74u), pair, kNameA);
    put(game, self + 0x9Cu, word(game, frame.at(0x74u)));
    assign_shared_pointer_retain_release(game, self + 0xA0u, frame.at(0x78u));
    release_block(game, word(game, frame.at(0x78u)));
    const u32 second_pair = key_pair(game, self);
    String_construct_characters(game, frame.at(0x2Cu), word(game, kNameA), frame.at(0xFu));
    replace_named_entry_object(game, frame.at(0x6Cu), second_pair, frame.at(0x2Cu), frame.at(0xEu), 0x10u);
    put(game, self + 0x88u, word(game, frame.at(0x6Cu)));
    assign_shared_pointer_retain_release(game, self + 0x8Cu, frame.at(0x70u));
    release_block(game, word(game, frame.at(0x70u)));
    free_string(game, frame.at(0x2Cu), frame.at(6u));
    create_record_and_notify(game, self, self + 0x3Cu, word(game, self + 0x88u), 0x110u);
    put(game, self + 4u, 0x69u);
    call_address(game, 0x08AC0388u, {self, frame.at(0x7Cu)});
}

// Builds the counted block {table, 1, 1, made, holder, block} at frame `slot`, then hands it on.
void wrap_made(Game &game, const Frame &frame, u32 slot, u32 table, u32 made, u32 holder, u32 block, u32 on_null) {
    const u32 counted = static_cast<u32>(operator_new(game, 0x18u));
    put(game, counted + 4u, 1u);
    put(game, counted, table);
    put(game, counted + 8u, 1u);
    put(game, counted + 0xCu, made);
    put(game, counted + 0x10u, holder);
    put(game, counted + 0x14u, block);
    retain_block(game, block);
    put(game, frame.at(slot), counted);
    release_block(game, block);
    if (word(game, frame.at(slot)) == 0u) call_address(game, on_null, {holder, made});
    release_block(game, block);
    ignore_variadic_arguments(game, frame.at(slot), made, made);
    release_block(game, block);
}

// State 0x69, a request with one argument.
void serve_single(Game &game, const Frame &frame, u32 self, u32 request) {
    const u32 pair = func_089624F4(game, word(game, self + 0x38u) + 0x10u);
    const u32 object = word(game, pair);
    const u32 spec = word(game, request + 0x14u);
    const u32 size = word(game, spec + 4u);
    const u32 kind = word(game, spec + 0xCu);
    if (object == 0u) {
        put(game, frame.at(0x84u), 0u);
        put(game, frame.at(0x88u), 0u);
    } else {
        const u32 made = get_block_word(game, object, kind, size);
        const u32 block = word(game, pair + 4u);
        const u32 holder = word(game, pair);
        retain_block(game, block);
        put(game, frame.at(0x84u), made);
        retain_block(game, block);
        retain_block(game, block);
        wrap_made(game, frame, 0x88u, methods_08CC2FA8, made, holder, block, 0x0896264Cu);
    }
    put(game, word(game, request + 0x14u) + 8u, word(game, frame.at(0x84u)));
    const u32 current = word(game, self + 0x88u);
    const u32 vector = current + 0x118u;
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_shared_pair(game, vector, word(game, current + 0x11Cu), frame.at(0x84u));
    } else {
        u32 cursor = end;
        if (cursor != 0u) {
            const u32 value = word(game, frame.at(0x84u));
            const u32 value_block = word(game, frame.at(0x88u));
            put(game, cursor, value);
            put(game, cursor + 4u, value_block);
            retain_block(game, value_block);
            cursor = word(game, vector + 4u);
        }
        put(game, vector + 4u, cursor + 8u);
    }
    read_member_sized_data(game, self, word(game, word(game, request + 0x14u) + 8u), 1u);
    release_block(game, word(game, frame.at(0x88u)));
    step(game, self, frame.at(0x7Cu));
}

// State 0x69, any other request.
void serve_other(Game &game, const Frame &frame, u32 self, u32 request) {
    const u32 current = word(game, self + 0x88u);
    const u32 sink = current + 0x110u;
    const u32 pair = func_089624EC(game, word(game, self + 0x38u) + 0x10u);
    u32 holder = word(game, pair);
    const u32 size = word(game, word(game, request + 0x14u) + 0xCu);
    u32 result;
    if (holder != 0u) {
        const u32 lock = holder + 0x6Cu;
        RecursiveLock_acquire(game, lock);
        const u32 made = allocate_aligned_block_3(game, holder + 8u, size, 0x80u);
        RecursiveLock_release(game, lock);
        const u32 block = word(game, pair + 4u);
        holder = word(game, pair);
        retain_block(game, block);
        put(game, frame.at(0x64u), made);
        retain_block(game, block);
        retain_block(game, block);
        wrap_made(game, frame, 0x68u, methods_08CC2F90, made, holder, block, 0x08BBD3B4u);
        result = word(game, frame.at(0x64u));
    } else {
        put(game, frame.at(0x64u), 0u);
        put(game, frame.at(0x68u), 0u);
        result = word(game, frame.at(0x64u));
    }
    put(game, sink, result);
    assign_shared_pointer_retain_release(game, sink + 4u, frame.at(0x68u));
    release_block(game, word(game, frame.at(0x68u)));
    const u32 spec = word(game, request + 0x14u);
    put(game, spec + 8u, word(game, word(game, self + 0x88u) + 0x110u));
    read_member_sized_data(game, self, word(game, word(game, request + 0x14u) + 8u), 0u);
    step(game, self, frame.at(0x7Cu));
}

// State 0: first call, looks name A up.
void state_start(Game &game, const Frame &frame, u32 self) {
    lookup_name(game, frame, self, kNameA, 0x30u, 0x10u, 0xB0u);
    free_string(game, frame.at(0x30u), frame.at(7u));
    if (u8_at(game, self + 0x7Cu) != 0u) {
        start_request(game, frame, self);
        return;
    }
    const u32 object = word(game, self + 0x80u);
    if (object != 0u) {
        assign_current(game, self, object);
        after_assign(game, frame, self);
        return;
    }
    wait_for_name(game, frame, self, 0x9Cu, 0x28u, 0xDu, 0x5Cu, 5u);
}

// State 0x69: a request is pending.
void state_request(Game &game, const Frame &frame, u32 self) {
    const u32 request = word(game, self + 0x18u);
    if (request == 0u) {
        const u32 owner = word(game, self + 8u);
        if (word(game, owner + 0xA8u) != 0u) return;
        relocate_resource_and_swap_dxt1(game, word(game, self + 0x88u));
        func_089061D0(game, word(game, self + 0x88u));
        const u32 block = word(game, self + 0xA0u);
        put(game, self + 0x9Cu, 0u);
        put(game, self + 0xA0u, 0u);
        release_block(game, block);
        after_assign(game, frame, self);
        return;
    }
    const u32 spec = word(game, request + 0x14u);
    if (u16_at(game, spec + 2u) == 1u) {
        serve_single(game, frame, self, request);
    } else {
        serve_other(game, frame, self, request);
    }
}

// State 0x9C: waiting for name A.
void state_wait_first(Game &game, const Frame &frame, u32 self) {
    lookup_name(game, frame, self, kNameA, 0x24u, 0xCu, 0xA4u);
    free_string(game, frame.at(0x24u), frame.at(4u));
    if (u8_at(game, self + 0x7Cu) != 0u) return;
    const u32 object = word(game, self + 0x80u);
    if (object == 0u) return;
    assign_current(game, self, object);
    after_assign(game, frame, self);
}

// State 0xE7: waiting for name B.
void state_wait_second(Game &game, const Frame &frame, u32 self) {
    lookup_name(game, frame, self, kNameB, 0x14u, 8u, 0x8Cu);
    free_string(game, frame.at(0x14u), frame.at(0u));
    if (u8_at(game, self + 0x7Cu) != 0u) return;
    const u32 object = word(game, self + 0x80u);
    if (object == 0u) return;
    adopt_pending(game, frame, self, object);
}

// State 0xBC: name B resolved, passes the result on.
void state_resolved(Game &game, const Frame &frame, u32 self) {
    const u32 owner = word(game, self + 8u);
    if (word(game, owner + 0xA8u) != 0u) return;
    put(game, self + 0x90u, word(game, owner + 0xB8u));
    const u32 pair = key_pair(game, self);
    String_construct_characters(game, frame.at(0x1Cu), word(game, kNameB), frame.at(0xAu));
    replace_named_entry_block(game, frame.at(0x44u), pair, frame.at(0x1Cu), word(game, self + 0x90u), 0x80u);
    const u32 block = word(game, frame.at(0x48u));
    const u32 object = word(game, frame.at(0x44u));
    put(game, frame.at(0x50u), block);
    put(game, frame.at(0x4Cu), object);
    retain_block(game, block);
    put(game, self + 0x94u, word(game, frame.at(0x4Cu)));
    assign_shared_pointer_retain_release(game, self + 0x98u, frame.at(0x50u));
    release_block(game, word(game, frame.at(0x50u)));
    release_block(game, word(game, frame.at(0x48u)));
    free_string(game, frame.at(0x1Cu), frame.at(2u));
    put(game, self + 4u, 0xCDu);
    start_request_2(game, self, word(game, self + 0x94u), word(game, self + 0x90u), frame.at(0x7Cu));
}

// State 0xCD: finishes and publishes.
void state_finish(Game &game, u32 self) {
    const u32 owner = word(game, self + 8u);
    if (word(game, owner + 0xA8u) != 0u) return;
    relocate_moved_object(game, word(game, self + 0x94u));
    const u32 block = word(game, self + 0xA0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    release_block(game, block);
    publish(game, self);
}

} // namespace

// One pass of a state machine (state word at +4) that looks names up and passes shared pointers on. self is the object.
GT_FUNCTION(0x08BD0C84u, advance_state_machine, Void, (Game &game, Ptr<Object_08AC032C> self)) {
    Frame frame(game, 0xF0u);
    lock_current_event_shared_pointer(game, frame.at(0x7Cu), self);  // the shared pointer to the current event
    step(game, self, 0u);
    switch (self->state) {
    case 0x00u: state_start(game, frame, self); break;
    case 0x69u: state_request(game, frame, self); break;
    case 0x9Cu: state_wait_first(game, frame, self); break;
    case 0xBCu: state_resolved(game, frame, self); break;
    case 0xCDu: state_finish(game, self); break;
    case 0xE7u: state_wait_second(game, frame, self); break;
    default: break;
    }
    release_block(game, word(game, frame.at(0x80u)));
}

} // namespace gt::game
