// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_count_up(Game &game, u32 control) {
    put(game, control + 4u, word(game, control + 4u) + 1u);
}

void release_control(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return;
    call_virtual(game, control, 8u, {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return;
    call_virtual(game, control, 0xCu, {control});
}

void assign_control(Game &game, u32 slot, u32 control) {
    if (control == word(game, slot)) return;
    if (control != 0u) own_count_up(game, control);
    release_control(game, word(game, slot));
    put(game, slot, control);
}

} // namespace

// step_resource_load(request): a request's receiving step (state +4: 0 starts it with start_voice and becomes 0x6A; 0x6A
// waits until the transfer (+8)->+0xA8 is done). Its size (+0xB8) goes to +0x6C; read_into_buffer reads the 0xC4-byte header
// to +0x78, the body size (+0xE4, or the whole size) to +0x70 and the rest to +0x74. A body buffer of +0x70 bytes from
// the pool (allocate_aligned_block_3 on the store func_089624EC(+0x44) gives, under its lock +0x6C) becomes a shared object (a
// 0x18-byte control block, vtable 0x08CC2F90, holding the buffer and the store; free_block_under_lock frees the buffer when
// that fails, ignore_variadic_arguments links it) kept at +0x13C / +0x140; the rest gets one from make_shared_from_source(.., store
// func_089624F4(+0x44), size, 0x80) at +0x144 / +0x148. The header is copied to the body, both parts are read
// (read_into_buffer), clear_child_and_word runs, and the request is handed on: is_two_buffer_crc_valid(+0x68, ...) when set (refusal ends
// here), then assign_and_set_up_resources(+0x40, &body, &rest). The frame's own shared pair from lock_request_shared_pointer is released last.
GT_FUNCTION(0x08BD7974u, step_resource_load, Void, (Game &game, Ptr<Object_088AFBA4> self)) {
    GT_FRAME(0x50u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    lock_request_shared_pointer(game, sp(0x10u), self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const auto done = [&]() { release_control(game, word(game, sp(0x14u))); };
    const u32 state = self->state;
    if (state == 0u) {
        self->state = 0x6Au;
        start_voice(game, self, 0u, self->block_id, 1u, self->voice_data.fC, sp(0x10u));
        { done(); return; }
    }
    if (state != 0x6Au) { done(); return; }
    const Ptr<Object_08B15CB8_from> transfer = self->child + 0xA8u;
    if (transfer->f0[0u].f0 != 0u) { done(); return; }
    self->voice_data.f14 = transfer->f10;
    const Ptr<u32> header = address_of(self->voice_data.f20);
    if (read_into_buffer(game, self, header, 0xC4u, 0u) == 0u) { done(); return; }
    const u32 body_size = self->body_size;
    self->voice_data.f18 = body_size;
    if (body_size == 0u) self->voice_data.f18 = self->voice_data.f14;
    self->voice_data.f1C = self->voice_data.f14 - self->voice_data.f18;
    const u32 stores = self + 0x44u;
    const Ptr<Object_08BD7974_store> store = func_089624EC(game, stores);
    const Ptr<Object_08BBD3B4> pool = store->pool;
    const Ptr<Object_08909FC8_1> body = address_of(self->body);
    if (pool == 0u) {
        put(game, sp(8u), 0u);
        put(game, sp(0xCu), 0u);
    } else {
        RecursiveLock_acquire(game, address_of(pool->lock));
        const u32 buffer = allocate_aligned_block_3(game, address_of(pool->allocator), self->voice_data.f18, 0x80u);
        RecursiveLock_release(game, address_of(pool->lock));
        const Ptr<Object_088AFBA4_owner_v2> owner_control = store->owner_control;
        const Ptr<Object_08BBD3B4> owner = store->pool;
        if (owner_control != 0u) {  // a local copy and two for the control block's arguments
            own_count_up(game, owner_control);
            own_count_up(game, owner_control);
            own_count_up(game, owner_control);
        }
        put(game, sp(8u), buffer);
        const Ptr<Object_08BAEEBC> control = static_cast<u32>(operator_new(game, 0x18u));
        control->f4 = 1u;
        control->method_table = methods_08CC2F90;
        control->f8 = 1u;
        control->fC = buffer;
        control->f10 = owner;
        control->f14 = owner_control;
        if (owner_control != 0u) own_count_up(game, owner_control);
        put(game, sp(0xCu), control);
        release_control(game, owner_control);
        if (word(game, sp(0xCu)) == 0u) (void)free_block_under_lock(game, owner, buffer);
        release_control(game, owner_control);
        ignore_variadic_arguments(game, sp(0xCu), buffer, buffer);
        release_control(game, owner_control);
    }
    // body = the new pair (a counted copy, assigned, then the copy and the original released)
    const Ptr<Object_08909FC8> made = word(game, sp(0xCu));
    if (made != 0u) own_count_up(game, made);
    body->f0 = word(game, sp(8u));
    assign_control(game, body + 4u, made);
    release_control(game, made);
    release_control(game, word(game, sp(0xCu)));
    if (self->voice_data.f1C != 0u) {
        const Ptr<Object_08BD75B4_1> source = func_089624F4(game, stores);
        make_shared_from_source(game, sp(0u), source, self->voice_data.f1C, 0x80u);
        self->f144.f0 = word(game, sp(0u));
        assign_control(game, self + 0x148u, word(game, sp(4u)));
        release_control(game, word(game, sp(4u)));
    }
    const Ptr<Object_08BD7974_target> target = pointer_cast<Object_08BD7974_target>(self->body.f0);
    for (u32 at = 0u; at < 0xC4u; at += 4u) put(game, target + at, word(game, header + at));
    if (read_into_buffer(game, self, self->body.f0 + 0xC4u, self->voice_data.f18 - 0xC4u, 0u) == 0u) { done(); return; }
    if (self->voice_data.f1C != 0u &&
        read_into_buffer(game, self, pointer_cast<u32>(self->f144.f0), self->voice_data.f1C, 1u) == 0u)
        { done(); return; }
    clear_child_and_word(game, self);
    const Ptr<Object_08AC04B4_4> handler = self->voice_data.f10;
    if (handler != 0u && is_two_buffer_crc_valid(game, pointer_cast<Object_0890AE00>(handler), pointer_cast<u8>(self->body.f0), self->voice_data.f18, pointer_cast<u8>(self->f144.f0), self->voice_data.f1C) == 0u)
        { done(); return; }
    assign_and_set_up_resources(game, self->program, body, address_of(self->f144));
    done();
}

} // namespace gt::game
