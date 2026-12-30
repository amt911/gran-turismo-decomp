// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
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
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The words that hold the pointers to the names "coursedata" and "runway", and the shared empty string representation.
constexpr u32 kCoursedata = &g_08CE128C;
constexpr u32 kRunway = &g_08CE1288;
constexpr u32 kEmptyString = data_08D75298;

// release_block where the original still holds a looked-up word in the second argument register, so the virtual functions get it too.
void release_carrying(Game &game, u32 block, u32 carried) {
    if (block == 0u || !count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block, carried});
    if (count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

// *field = value for a counted pointer: retain the new one, release the old one (read again after the retain), store.
void assign_counted(Game &game, u32 field, u32 value, u32 carried = 0u) {
    if (word(game, field) == value) return;
    retain_block(game, value);
    release_carrying(game, word(game, field), carried);
    put(game, field, value);
}

// Drops one share of a string's body; the shared empty one is left alone.
void release_string(Game &game, u32 data) {
    if (data - 0xCu == kEmptyString) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, data - 0xCu);
}

// Hands the gathered run over to the object at +0x38 (its +0x18..+0x2C fields and +0x528).
void commit_run(Game &game, u32 self) {
    const u32 runner = word(game, self + 0x88u);
    const u32 scene = word(game, self + 0x38u);
    const u32 value = word(game, self + 0x94u);
    if (value != 0u) {
        put(game, scene + 0x24u, value);
        put(game, scene + 0x20u, 0u);
    } else {
        put(game, scene + 0x24u, 0u);
        put(game, scene + 0x20u, word(game, word(game, runner + 0x48u) + 0x74u));
    }
    build_from_source_table(game, scene + 0x34u, self + 0x88u);
    const u32 runner_now = word(game, self + 0x88u);
    func_08910C7C(game, scene + 0x528u, word(game, word(game, runner_now + 0x48u) + 0x4Cu), scene + 0x20u);
    put(game, scene + 0x18u, word(game, self + 0x88u));
    assign_counted(game, scene + 0x1Cu, word(game, self + 0x8Cu));
    put(game, scene + 0x28u, word(game, self + 0x94u));
    assign_counted(game, scene + 0x2Cu, word(game, self + 0x98u));
}

// Moves the pair at +0x80/+0x84 into +0x88/+0x8C, holding a temporary reference around the assignment.
void move_pair_to_88(Game &game, u32 self) {
    const u32 holder = word(game, self + 0x84u);
    retain_block(game, holder);
    const u32 carried = word(game, self + 0x80u);
    put(game, self + 0x88u, word(game, self + 0x80u));
    assign_counted(game, self + 0x8Cu, holder, carried);
    release_carrying(game, holder, carried);
}

// Copies the pair at +0x80/+0x84 into +0x94/+0x98 and hands the run over.
void commit_value_pair(Game &game, u32 self) {
    const u32 holder = word(game, self + 0x84u);
    retain_block(game, holder);
    const u32 carried = word(game, self + 0x80u);
    put(game, self + 0x94u, word(game, self + 0x80u));
    assign_counted(game, self + 0x98u, holder, carried);
    release_carrying(game, holder, carried);
    commit_run(game, self);
}

// Looks up the value of the name held at `name` and stores its flag and counted pair at +0x7C/+0x80/+0x84. Gives the value.
u32 read_value(Game &game, Frame &frame, u32 self, u32 name, u32 name_offset, u32 scratch_offset, u32 result_offset) {
    const u32 lookup = func_089624EC(game, word(game, self + 0x38u) + 8u);
    String_construct_characters(game, frame.at(name_offset), word(game, name), frame.at(scratch_offset));
    find_or_create_shared_entry(game, frame.at(result_offset), lookup, frame.at(name_offset));
    const u32 flag = u8_at(game, frame.at(result_offset));
    const u32 value = word(game, frame.at(result_offset + 4u));
    const u32 holder = word(game, frame.at(result_offset + 8u));
    put8(game, self + 0x7Cu, flag);
    put(game, self + 0x80u, value);
    assign_counted(game, self + 0x84u, holder, value);
    return value;
}

// Enters `state` and registers this function for the event of the name "coursedata".
void register_for_course(Game &game, Frame &frame, u32 self, u32 state, u32 name_offset, u32 scratch_offset, u32 member_offset) {
    call_virtual(game, self, 0xCu, {self, frame.at(0x74u)});
    put(game, self + 4u, state);
    const u32 registry = func_089624EC(game, word(game, self + 0x38u) + 8u);
    String_construct_characters(game, frame.at(name_offset), word(game, kCoursedata), frame.at(scratch_offset));
    put(game, frame.at(member_offset), 0x08BC7ED8u);
    put(game, frame.at(member_offset + 4u), 0u);
    call_or_queue_handler(game, registry, frame.at(name_offset), frame.at(member_offset), self);
    release_string(game, word(game, frame.at(name_offset)));
}

// The "runway" read: starts the run at once, or fills its pairs from the looked-up value, or waits in state 0xE7.
void read_runway(Game &game, Frame &frame, u32 self) {
    if (word(game, word(game, word(game, self + 0x88u) + 0x48u) + 0x74u) != 0u) {
        commit_run(game, self);
        return;
    }
    const u32 carried = read_value(game, frame, self, kRunway, 0x20u, 0xBu, 0x90u);
    release_carrying(game, word(game, frame.at(0x98u)), carried);
    release_string(game, word(game, frame.at(0x20u)));

    if (u8_at(game, self + 0x7Cu) != 0u) {
        const u32 handle = func_089624EC(game, word(game, self + 0x38u) + 8u);
        make_shared_pointer(game, frame.at(0x4Cu), handle, kRunway);
        const u32 run_value = word(game, frame.at(0x4Cu));
        const u32 run_holder = word(game, frame.at(0x50u));
        put(game, self + 0x9Cu, run_value);
        assign_counted(game, self + 0xA0u, run_holder);
        release_shared_reference_2(game, frame.at(0x50u));
        start_keyed_request(game, self, 0u, self + 0x5Cu, 1u, 0u);
        put(game, self + 4u, 0xBCu);
        call_virtual(game, self, 0xCu, {self, frame.at(0x74u)});
        const u32 target = word(game, self + 8u);
        call_virtual(game, target, 8u, {target});
        return;
    }
    if (word(game, self + 0x80u) != 0u) {
        commit_value_pair(game, self);
        return;
    }
    register_for_course(game, frame, self, 0xE7u, 0x18u, 9u, 0x3Cu);
}

// A record whose table kind is 1: the value node is pushed on the runner's vector at +0x118.
void start_from_value(Game &game, Frame &frame, u32 self, u32 record) {
    const u32 found = func_089624F4(game, word(game, self + 0x38u) + 8u);
    const u32 data = word(game, record + 0x14u);
    if (word(game, found) != 0u) {
        const u32 value = get_block_word(game, word(game, found), word(game, data + 0xCu), word(game, data + 4u));
        const u32 holder = word(game, found + 4u);
        const u32 object = word(game, found);
        retain_block(game, holder);
        put(game, frame.at(0x7Cu), value);
        retain_block(game, holder);
        retain_block(game, holder);
        const u32 node = static_cast<u32>(operator_new(game, 0x18u));
        put(game, node + 4u, 1u);
        put(game, node, methods_08CC2FA8);
        put(game, node + 8u, 1u);
        put(game, node + 0xCu, value);
        put(game, node + 0x10u, object);
        put(game, node + 0x14u, holder);
        retain_block(game, holder);
        put(game, frame.at(0x80u), node);
        release_block(game, holder);
        if (word(game, frame.at(0x80u)) == 0u) free_block_4(game, object, value);
        release_block(game, holder);
        ignore_variadic_arguments(game, frame.at(0x80u), value, value);
        release_block(game, holder);
    } else {
        put(game, frame.at(0x7Cu), 0u);
        put(game, frame.at(0x80u), 0u);
    }
    put(game, word(game, record + 0x14u) + 8u, word(game, frame.at(0x7Cu)));
    const u32 container = word(game, self + 0x88u) + 0x118u;
    u32 end = word(game, container + 4u);
    if (end == word(game, container + 8u)) {
        insert_shared_pair(game, container, end, frame.at(0x7Cu));
    } else {
        if (end != 0u) {
            put(game, end, word(game, frame.at(0x7Cu)));
            const u32 held = word(game, frame.at(0x80u));
            put(game, end + 4u, held);
            retain_block(game, held);
            end = word(game, container + 4u);
        }
        put(game, container + 4u, end + 8u);
    }
    read_member_sized_data(game, self, word(game, word(game, record + 0x14u) + 8u), 1u);
    release_shared_reference_2(game, frame.at(0x80u));
    call_virtual(game, self, 0xCu, {self, frame.at(0x74u)});
}

// Any other record: the object found by the record's key goes into the runner's pair at +0x110/+0x114.
void start_from_name(Game &game, Frame &frame, u32 self, u32 record) {
    const u32 slot = word(game, self + 0x88u) + 0x110u;
    const u32 found = func_089624EC(game, word(game, self + 0x38u) + 8u);
    const u32 object = word(game, found);
    const u32 data = word(game, record + 0x14u);
    const u32 key = word(game, data + 0xCu);
    if (object != 0u) {
        RecursiveLock_acquire(game, object + 0x6Cu);
        const u32 value = allocate_aligned_block_3(game, object + 8u, key, 0x80u);
        RecursiveLock_release(game, object + 0x6Cu);
        const u32 holder = word(game, found + 4u);
        const u32 source = word(game, found);
        retain_block(game, holder);
        put(game, frame.at(0x5Cu), value);
        retain_block(game, holder);
        retain_block(game, holder);
        const u32 node = static_cast<u32>(operator_new(game, 0x18u));
        put(game, node + 4u, 1u);
        put(game, node, methods_08CC2F90);
        put(game, node + 8u, 1u);
        put(game, node + 0xCu, value);
        put(game, node + 0x10u, source);
        put(game, node + 0x14u, holder);
        retain_block(game, holder);
        put(game, frame.at(0x60u), node);
        release_block(game, holder);
        if (word(game, frame.at(0x60u)) == 0u) Class_08C8A120_free_block_under_lock(game, source, value);
        release_block(game, holder);
        ignore_variadic_arguments(game, frame.at(0x60u), value, value);
        release_block(game, holder);
    } else {
        put(game, frame.at(0x5Cu), 0u);
        put(game, frame.at(0x60u), 0u);
    }
    const u32 value_now = word(game, frame.at(0x5Cu));
    const u32 node_now = word(game, frame.at(0x60u));
    put(game, slot, value_now);
    assign_counted(game, slot + 4u, node_now);
    release_shared_reference_2(game, frame.at(0x60u));
    put(game, word(game, record + 0x14u) + 8u, word(game, word(game, self + 0x88u) + 0x110u));
    read_member_sized_data(game, self, word(game, word(game, record + 0x14u) + 8u), 0u);
    call_virtual(game, self, 0xCu, {self, frame.at(0x74u)});
}

// State 0x69: start from the record at +0x18; without one, drop the pair at +0x9C/+0xA0 and read the runway.
void start_from_record(Game &game, Frame &frame, u32 self) {
    const u32 record = word(game, self + 0x18u);
    if (record != 0u) {
        const u32 data = word(game, record + 0x14u);
        if (u16_at(game, data + 2u) != 1u) {
            start_from_name(game, frame, self, record);
        } else {
            start_from_value(game, frame, self, record);
        }
        return;
    }
    if (word(game, word(game, self + 8u) + 0xA8u) != 0u) return;
    relocate_resource_and_swap_dxt1(game, word(game, self + 0x88u));
    func_089061D0(game, word(game, self + 0x88u));
    const u32 value = word(game, self + 0x9Cu);
    const u32 holder = word(game, self + 0xA0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    put(game, frame.at(0x34u), value);
    put(game, frame.at(0x38u), holder);
    release_shared_reference_2(game, frame.at(0x38u));
    read_runway(game, frame, self);
}

// State 0: the "coursedata" value, then the run's pairs and state 0x69, or (with no value) the runway read or state 0x9C.
void initialise(Game &game, Frame &frame, u32 self) {
    read_value(game, frame, self, kCoursedata, 0x30u, 0x10u, 0xA8u);
    release_shared_reference_2(game, frame.at(0xB0u));
    release_string(game, word(game, frame.at(0x30u)));

    if (u8_at(game, self + 0x7Cu) == 0u) {
        if (word(game, self + 0x80u) != 0u) {
            move_pair_to_88(game, self);
            read_runway(game, frame, self);
            return;
        }
        register_for_course(game, frame, self, 0x9Cu, 0x28u, 0xDu, 0x54u);
        return;
    }

    const u32 handle = func_089624EC(game, word(game, self + 0x38u) + 8u);
    make_shared_pointer(game, frame.at(0x6Cu), handle, kCoursedata);
    const u32 run_value = word(game, frame.at(0x6Cu));
    const u32 run_holder = word(game, frame.at(0x70u));
    put(game, self + 0x9Cu, run_value);
    assign_counted(game, self + 0xA0u, run_holder);
    release_shared_reference_2(game, frame.at(0x70u));

    const u32 lookup = func_089624EC(game, word(game, self + 0x38u) + 8u);
    String_construct_characters(game, frame.at(0x2Cu), word(game, kCoursedata), frame.at(0xFu));
    replace_named_entry_object(game, frame.at(0x64u), lookup, frame.at(0x2Cu), frame.at(0xEu), 0x10u);
    const u32 value = word(game, frame.at(0x64u));
    const u32 holder = word(game, frame.at(0x68u));
    put(game, self + 0x88u, value);
    assign_counted(game, self + 0x8Cu, holder);
    release_block(game, word(game, frame.at(0x68u)));
    release_string(game, word(game, frame.at(0x2Cu)));

    create_record_and_notify(game, self, self + 0x3Cu, word(game, self + 0x88u), 0x110u);
    put(game, self + 4u, 0x69u);
    func_08AC0388(game, self, frame.at(0x74u));
}

// State 0x9C: the "coursedata" value, then the runway read. Gives what the second argument register still holds.
u32 read_course_value(Game &game, Frame &frame, u32 self) {
    const u32 value = read_value(game, frame, self, kCoursedata, 0x24u, 0xCu, 0x9Cu);
    release_carrying(game, word(game, frame.at(0xA4u)), value);
    release_string(game, word(game, frame.at(0x24u)));
    if (u8_at(game, self + 0x7Cu) != 0u) return value;
    if (word(game, self + 0x80u) == 0u) return 0u;
    move_pair_to_88(game, self);
    read_runway(game, frame, self);
    return 0u;
}

// State 0xE7: the "runway" value, then the pair at +0x94/+0x98.
u32 read_runway_value(Game &game, Frame &frame, u32 self) {
    const u32 value = read_value(game, frame, self, kRunway, 0x14u, 8u, 0x84u);
    release_carrying(game, word(game, frame.at(0x8Cu)), value);
    release_string(game, word(game, frame.at(0x14u)));
    if (u8_at(game, self + 0x7Cu) != 0u) return value;
    if (word(game, self + 0x80u) == 0u) return 0u;
    commit_value_pair(game, self);
    return 0u;
}

// State 0xCD: drops the pair at +0x9C/+0xA0 and commits the run.
void tear_down(Game &game, u32 self) {
    if (word(game, word(game, self + 8u) + 0xA8u) != 0u) return;
    func_0890153C(game, word(game, self + 0x94u));
    const u32 holder = word(game, self + 0xA0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    release_block(game, holder);
    commit_run(game, self);
}

// State 0xBC: the pair at +0x94/+0x98 from the runner's word at +0xB8, then state 0xCD.
void arm_run(Game &game, Frame &frame, u32 self) {
    const u32 handle = word(game, self + 8u);
    if (word(game, handle + 0xA8u) != 0u) return;
    put(game, self + 0x90u, word(game, handle + 0xB8u));
    const u32 lookup = func_089624EC(game, word(game, self + 0x38u) + 8u);
    String_construct_characters(game, frame.at(0x1Cu), word(game, kRunway), frame.at(0xAu));
    replace_named_entry_block(game, frame.at(0x44u), lookup, frame.at(0x1Cu), word(game, self + 0x90u), 0x80u);
    const u32 holder = word(game, frame.at(0x48u));
    retain_block(game, holder);
    const u32 carried = word(game, frame.at(0x44u));
    put(game, self + 0x94u, word(game, frame.at(0x44u)));
    assign_counted(game, self + 0x98u, holder, carried);
    release_carrying(game, holder, carried);
    release_shared_reference_2(game, frame.at(0x48u));
    release_string(game, word(game, frame.at(0x1Cu)));
    put(game, self + 4u, 0xCDu);
    start_request_2(game, self, word(game, self + 0x94u), word(game, self + 0x90u), frame.at(0x74u));
}

} // namespace

// One step of the driver behind the "coursedata" / "runway" events: the word at self+4 selects the step
// (0, 0x69, 0x9C, 0xBC, 0xCD, 0xE7). The counted copy made into the frame at entry is dropped at the end.
GT_FUNCTION(0x08BC7ED8u, Class_08C8A120_step_course_data_events, Void, (Game &game, Ptr<Object_08AC032C> self)) {
    Frame frame(game, 0xF0u);
    copy_shared_reference_2(game, frame.at(0x74u), self);
    call_virtual(game, self, 0xCu, {self, 0u});

    u32 carried = 0u;  // the word still in the second argument register at the last release
    switch (self->f4) {
    case 0u: initialise(game, frame, self); break;
    case 0x69u: start_from_record(game, frame, self); break;
    case 0x9Cu: carried = read_course_value(game, frame, self); break;
    case 0xBCu: arm_run(game, frame, self); break;
    case 0xCDu: tear_down(game, self); break;
    case 0xE7u: carried = read_runway_value(game, frame, self); break;
    default: break;
    }
    release_carrying(game, word(game, frame.at(0x78u)), carried);
}

} // namespace gt::game
