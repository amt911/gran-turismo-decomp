// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08AC.hpp"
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
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyRep = data_shared_empty_cell;

// A shared object's release with the caller's a1 value passed explicitly to the first virtual call (the asm leaves
// a1 as the pre_ref assignment set it until a callee overwrites it).
void release_block_with_a1(Game &game, u32 block, u32 previous_a1) {
    if (block == 0u || !count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block, previous_a1});
    if (count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

// The inlined shared_ptr copy assignment: the object word is stored unconditionally, the control word only when it
// changes. `pre_ref` reproduces the assignment whose first use-count increment sits before the self-assignment test.
void assign_shared(Game &game, u32 object_address, u32 control_address, u32 new_object, u32 new_control, bool pre_ref) {
    if (pre_ref && new_control != 0u) count_up(game, new_control + 4u);
    const u32 old_control = word(game, control_address);
    put(game, object_address, new_object);
    if (new_control == old_control) return;
    if (new_control != 0u) count_up(game, new_control + 4u);
    const u32 current_control = word(game, control_address);
    if (current_control != 0u) release_block_with_a1(game, current_control, pre_ref ? object_address : 0u);
    put(game, control_address, new_control);
}

// The release of a COW string cell: nothing for the shared empty rep, otherwise its reference count at data - 4 goes
// down and, when it is no longer positive, the rep is destroyed by free_memory_3(data - 0xC).
void release_string(Game &game, u32 data) {
    if (data - 0xCu == kEmptyRep) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) free_memory_3(game, data - 0xCu);
}

// The shared_ptr the object at +0x40 reports: *(this->0x40) = this->0x140 with the standard assignment copy step.
void store_output_shared(Game &game, u32 self, u32 previous_a1) {
    const u32 holder = word(game, self + 0x40u);
    const u32 new_object = word(game, self + 0x140u);
    const u32 new_control = word(game, self + 0x144u);
    const u32 old_control = word(game, holder + 4u);
    put(game, holder, new_object);
    if (new_control == old_control) return;
    if (new_control != 0u) count_up(game, new_control + 4u);
    const u32 current_control = word(game, holder + 4u);
    if (current_control != 0u) release_block_with_a1(game, current_control, previous_a1);
    put(game, holder + 4u, new_control);
}

} // namespace

// 0x08BD8780 (a0 = the state object): one dispatch step of a 0x16C-byte state machine. It copies the object's
// {+0x20, +0x24} shared_ptr into a local, calls the object's virtual slot 3 with the local, then dispatches on the
// state word at +4: 0 runs the next step (a flag at +0x158 and a string/shared pair decide whether it schedules a
// callback or reports a shared object), 0xF5 advances a prepared frame through the graphics library, 0x144 retries a
// callback, anything else returns. Every exit releases the local copy's control block.
GT_FUNCTION(0x08BD8780u, step_cached_resource_load, Void, (Game &game, Ptr<Object_088AFBA4> self)) {
    GT_FRAME(0xA0u);
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const u32 member = self + 0x44u;

    // lock_state_machine_shared_pointer(dst, src): dst = a shared_ptr copy of the object's {+0x20, +0x24}.
    lock_state_machine_shared_pointer(game, slot(0x44u), self);
    call_virtual(game, self, 0xCu, {self, 0u});

    const auto step = [&]() {
        const u32 state = self->state;

        if (state == 0x144u) {
            const Ptr<Object_08BBCFA0> key = func_089624EC(game, member);
            String_construct_characters(game, slot(0x0Cu), pointer_cast<u8>(self->voice_data.f0), slot(0x4u));
            find_or_create_shared_entry(game, slot(0x4Cu), key, slot(0x0Cu));
            const u32 byte = u8_at(game, slot(0x4Cu));
            const u32 object = word(game, slot(0x50u));
            const u32 control = word(game, slot(0x54u));
            put8(game, self + 0x158u, byte);
            assign_shared(game, self + 0x15Cu, self + 0x160u, object, control, false);
            release_block(game, word(game, slot(0x54u)));
            release_string(game, word(game, slot(0x0Cu)));
            if (u8_at(game, self + 0x158u) != 0u) return;
            if (self->f15C.f0 == 0u) return;
            const u32 kept = self->f15C.f4;   // s0: the register the release reads after the calls
            assign_shared(game, self + 0x140u, self + 0x144u, self->f15C.f0, kept, true);
            release_block_with_a1(game, kept, self + 0x140u);
            store_output_shared(game, self, self + 0x140u);
            return;
        }

        if (state == 0xF5u) {
            const Ptr<Object_08AC0248_1> owner = self->child;
            if (word(game, owner + 0xA8u) != 0u) return;
            self->voice_data.f18 = word(game, owner + 0xA8u + 0x10u);
            const Ptr<Object_08BD8780_from> source = address_of(self->source);
            if (read_into_buffer(game, self, address_of(source->f0), 0xC4u, 0u) == 0u) return;
            // `lw v0, 0xE8(s2)` goes to +0x74 in a delay slot whatever it is; only a zero one is replaced by +0x70.
            const u32 reserve = self->reserve;
            self->voice_data.f1C = reserve;
            const u32 base = self->voice_data.f18;
            if (reserve == 0u) self->voice_data.f1C = base;
            self->voice_data.f20 = base - self->voice_data.f1C;

            // s3 = the answer; its word 0 is the object, word 4 the control.
            const Ptr<Object_08BD8780_box> box = func_089624EC(game, self + 0x44u);
            const Ptr<Object_08BBD3B4> object0 = box->f0;
            const u32 length = self->voice_data.f1C;   // s4, loaded in the delay slot before the calls
            u32 control;
            if (object0 == 0u) {
                put(game, slot(0x2Cu), 0u);
                put(game, slot(0x30u), 0u);
                control = 0u;
            } else {
                RecursiveLock_acquire(game, address_of(object0->lock));
                const u32 found = allocate_aligned_block_3(game, address_of(object0->allocator), length, 0x80u);
                (void)RecursiveLock_release(game, address_of(object0->lock));
                control = box->control;
                if (control != 0u) count_up(game, control + 4u);
                put(game, slot(0x2Cu), found);
                if (control != 0u) {
                    count_up(game, control + 4u);
                    count_up(game, control + 4u);
                }
                const Ptr<Object_08BAEEBC> holder = static_cast<u32>(operator_new(game, 0x18u));
                holder->method_table = methods_08CC2F90;
                holder->f4 = 1u;
                holder->f8 = 1u;
                holder->fC = found;
                holder->f10 = object0;
                holder->f14 = control;
                if (control != 0u) count_up(game, control + 4u);
                put(game, slot(0x30u), holder);
                if (control != 0u) release_block(game, control);
                if (holder == 0u) (void)free_block_under_lock(game, object0, found);
                if (control != 0u) release_block(game, control);
                ignore_variadic_arguments(game, slot(0x30u), found, found);
                if (control != 0u) release_block(game, control);
                control = word(game, slot(0x30u));
            }
            assign_shared(game, self + 0x148u, self + 0x148u + 4u, word(game, slot(0x2Cu)), control, true);
            release_block_with_a1(game, control, self + 0x148u);
            release_block_with_a1(game, word(game, slot(0x30u)), self + 0x148u);

            if (self->voice_data.f20 != 0u) {
                const Ptr<Object_08BD75B4_1> offset = func_089624F4(game, member);
                make_shared_from_source(game, slot(0x24u), offset, self->voice_data.f20, 0x80u);
                const u32 object = word(game, slot(0x24u));
                const u32 control2 = word(game, slot(0x28u));
                assign_shared(game, self + 0x150u, self + 0x154u, object, control2, false);
                release_block(game, word(game, slot(0x28u)));
            }

            // The prepared frame (0xC4 bytes from +0x7C) is copied onto the shared object at +0x148.
            Ptr<Object_08BD8780_from> from = address_of(self->source);
            u32 to = self->f144.f4;
            const Ptr<Object_08909FC8_1> end = address_of(self->body);
            for (; from != end; ++from, to += 0x10u) {
                put(game, to + 0x0u, from->f0);
                put(game, to + 0x4u, from->f4);
                put(game, to + 0x8u, from->f8);
                put(game, to + 0xCu, from->fC);
            }
            put(game, to, from->f0);

            if (read_into_buffer(game, self, self->f144.f4 + 0xC4u, self->voice_data.f1C - 0xC4u, 0u) == 0u)
                return;
            if (self->voice_data.f20 != 0u) {
                if (read_into_buffer(game, self, pointer_cast<u32>(self->f14C.f4), self->voice_data.f20, 1u) == 0u)
                    return;
            }
            clear_child_and_word(game, self);
            if (self->voice_data.f14 != 0u) {
                if (is_two_buffer_crc_valid(game, self->voice_data.f14, pointer_cast<u8>(self->f144.f4), self->voice_data.f1C, pointer_cast<u8>(self->f14C.f4), self->voice_data.f20) == 0u)
                    return;
            }
            assign_and_set_up_resources(game, pointer_cast<Object_08909FC8>(self->body.f4), self + 0x148u, self + 0x150u);
            const u32 stale = self->f168.f0;
            put(game, self + 0x164u, 0u);
            self->f168.f0 = 0u;
            release_block(game, stale);
            store_output_shared(game, self, 0u);
            return;
        }

        if (state != 0u) return;

        // state 0: build a {flag, shared_ptr} from the object's +0x58 string, keep it at +0x158/+0x15C.
        const Ptr<Object_08BBCFA0> key = func_089624EC(game, member);
        String_construct_characters(game, slot(0x18u), pointer_cast<u8>(self->voice_data.f0), slot(0x8u));
        find_or_create_shared_entry(game, slot(0x58u), key, slot(0x18u));
        const u32 byte = u8_at(game, slot(0x58u));
        const u32 object = word(game, slot(0x5Cu));
        const u32 control = word(game, slot(0x60u));
        put8(game, self + 0x158u, byte);
        assign_shared(game, self + 0x15Cu, self + 0x160u, object, control, false);
        release_block(game, word(game, slot(0x60u)));
        release_string(game, word(game, slot(0x18u)));

        if (u8_at(game, self + 0x158u) == 0u) {
            // Nothing to report: the object's +0x15C shared object decides between scheduling a callback (state 0x144)
            // and reporting the already-built shared object.
            if (self->f15C.f0 != 0u) {
                const u32 kept = self->f15C.f4;   // s0: the register the release reads after the calls
                assign_shared(game, self + 0x140u, self + 0x144u, self->f15C.f0, kept, true);
                release_block_with_a1(game, kept, self + 0x140u);
                store_output_shared(game, self, self + 0x140u);
                return;
            }
            call_virtual(game, self, 0xCu, {self, slot(0x44u)});
            const u32 string_address = slot(0x10u);
            self->state = 0x144u;
            const Ptr<Object_08BBCFA0> owner = func_089624EC(game, member);   // s0 took this answer in the next jal's delay slot
            String_construct_characters(game, string_address, pointer_cast<u8>(self->voice_data.f0), slot(0x5u));
            put(game, slot(0x1Cu), 0x08BD8780u);
            put(game, slot(0x20u), 0u);
            call_or_queue_callback(game, owner, string_address, slot(0x1Cu), self);
            release_string(game, word(game, slot(0x10u)));
            return;
        }

        // A value was produced: build the frame at +0x140 and advance the state to 0xF5.
        const Ptr<Object_08BBCFA0> value = func_089624EC(game, member);
        make_shared_pointer(game, slot(0x3Cu), value, address_of(self->voice_data));
        put(game, self + 0x164u, word(game, slot(0x3Cu)));
        assign_shared_pointer_retain_release(game, address_of(self->f168), slot(0x40u));
        release_block(game, word(game, slot(0x40u)));

        const Ptr<Object_08BBCFA0> source = func_089624EC(game, member);
        String_construct_characters(game, slot(0x14u), pointer_cast<u8>(self->voice_data.f0), slot(0x7u));
        replace_keyed_entry_object(game, slot(0x34u), source, slot(0x14u), slot(0x6u), 0x10u);
        const u32 frame_object = word(game, slot(0x34u));
        const u32 frame_control = word(game, slot(0x38u));
        assign_shared(game, self + 0x140u, self + 0x144u, frame_object, frame_control, false);
        release_block(game, word(game, slot(0x38u)));
        release_string(game, word(game, slot(0x14u)));
        self->state = 0xF5u;
        (void)start_voice(game, self, 0u, self->block_id, 1u, self->voice_data.f10, slot(0x44u));
    };
    step();

    release_block(game, word(game, slot(0x48u)));
}

} // namespace gt::game
