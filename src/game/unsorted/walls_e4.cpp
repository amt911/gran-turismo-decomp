// Functions behind imports that block or have side effects (walls-e4, draft). Hand-written from `tools.disasm`.
//
// 0x08906A44 / 0x0890703C (a0 = a {object, control block} pair, a1 = a name, a3 = pointer to a lock-holding owner): two
// identical bodies. An object of 0x15C bytes and its control block are made, then a task object of 0x88 bytes, a counted
// block holding the task and the owner, three lock / count / unlock rounds, the owner's count dropped three times, and the
// task started (0x08BD4A8C) before 0x0890A78C is called with the object's +0x144.
//
// 0x089377C4 (a0 = a builder, a1 = a name or 0): the name (or a default) and a suffix are appended to the text at +0xC, then
// the size word +4 is summed over 0x2C indexed parts, one part per byte of the text at 0x08CDDEF0 up to its first ',' and
// three more parts.
//
// 0x0892FDA0 (a0, a1 = kind 0..31, a2): 0x0892F95C answers a pair of words; each kind reads one field of the record that
// 0x08936584 fills.
//
// 0x08990D6C (a0 = self, a1 = other): sums the signed bytes between two cursors and splits a float into a whole step count
// and a remainder.
//
// 0x089ABDCC (a0 = object, a1 = pointer to a holder word): moves a held pointer under a lock and releases the old one.
//
// 0x089B14F0 (a0 = object, a1 = vector, a2): copies a vector under a lock and walks it backwards, building one handler per
// entry in a local map.
//
// 0x089C3E4C (a0 = object, a1 = stream): compares the object's name with a literal and, when equal, reads a 3x3 matrix.
//
// 0x089C9F24 (a0 = self, a1 = holder, a2 = name, a3 = flag byte): builds a path, opens it and runs the holder's virtuals.
//
// 0x089B7574 (a0 = object, a1 = text): a per-frame update of a scrolling control.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/game/structured.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {

using namespace structured;

namespace {

// Drops one count of the owner; the last one destroys it, an intermediate one may hand over its pending pair.
void release_owner(Game &game, u32 owner) {
    RecursiveLock_acquire(game, owner);
    if (word(game, owner + 0x2Cu) == 0u) {
        RecursiveLock_release(game, owner);
        const u32 pending = owner + 0x34u;
        const u32 target = word(game, pending + 4u);
        if (target != 0u) {
            call_virtual(game, target, 0u, {target, word(game, owner + 0x34u)});
            put(game, pending + 4u, 0u);
            put(game, owner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, owner);
        return;
    }
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
    u32 first = 0u;
    u32 second = 0u;
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 held = word(game, owner + 0x34u);
        if (held != 0u) {
            second = word(game, owner + 0x38u);
            first = held;
            put(game, owner + 0x34u, 0u);
            put(game, owner + 0x38u, 0u);
        }
        if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, owner);
    }
    RecursiveLock_release(game, owner);
    if (first != 0u) call_virtual(game, first, 8u, {first});
    if (second != 0u) call_virtual(game, second, 0u, {second, first});
}

// The release of a control block: use count at +4 (dispose, +8), then the weak count at +8 (destroy, +0xC).
void drop_counted_block(Game &game, u32 block) {
    if (block == 0u) return;
    const u32 uses = word(game, block + 4u);
    put(game, block + 4u, uses - 1u);
    if (uses != 1u) return;
    call_virtual(game, block, 8u, {block});
    const u32 weak = word(game, block + 8u);
    put(game, block + 8u, weak - 1u);
    if (weak != 1u) return;
    call_virtual(game, block, 0xCu, {block});
}

void add_owner_count(Game &game, u32 owner) {
    RecursiveLock_acquire(game, owner);
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) + 1u);
    RecursiveLock_release(game, owner);
}

}  // namespace

// ---- 0x08906A44 / 0x0890703C ----

GT_FUNCTION(0x08906A44u, func_08906A44, Void, (Game &game, u32 self, u32 name, u32 a2, u32 owner_pointer)) {
    Frame frame(game, 0x30u);
    // The original keeps its arguments and objects in saved registers; callees spill them to stacks that stay visible.
    VisibleRegisters registers(game);
    registers.set(4, self);
    registers.set(5, name);
    registers.set(6, owner_pointer);

    const u32 object = operator_new(game, 0x15Cu);
    registers.set(0, object);
    Class_08CC5488_construct(game, object, name);
    put(game, self, object);
    const u32 block = operator_new(game, 0x10u);
    put(game, block + 4u, 1u);
    put(game, block, methods_08CC5518);
    put(game, block + 8u, 1u);
    put(game, block + 0xCu, object);
    put(game, self + 4u, block);
    if (block == 0u && object != 0u) call_virtual(game, object, 4u, {object, object});
    ignore_variadic_arguments(game, self + 4u, object, object);

    const u32 first_object = word(game, self);
    registers.set(0, first_object);
    const u32 task = operator_new(game, 0x88u);
    registers.set(2, task);
    Class_08CC3000_construct_2(game, task);
    put(game, task + 0x30u, 0x08BD4A8Cu);
    put(game, task + 0x38u, first_object);
    put(game, task, methods_08CC5530);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(game, task + offset, 0u);
    constexpr u32 kTaskName = text_08CA16CC;
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, task + 0x3Cu + offset, word(game, kTaskName + offset));
    put8(game, task + 0x48u, u8_at(game, kTaskName + 0xCu));

    const u32 owner = word(game, owner_pointer);
    registers.set(1, owner);
    add_owner_count(game, owner);
    put(game, frame.at(8u), task);
    add_owner_count(game, owner);
    add_owner_count(game, owner);
    const u32 counted = operator_new(game, 0x14u);
    put(game, counted + 4u, 1u);
    put(game, counted + 8u, 1u);
    put(game, counted, methods_08CC5570);
    put(game, counted + 0xCu, task);
    put(game, counted + 0x10u, owner);
    registers.set(0, counted);
    add_owner_count(game, owner);
    put(game, frame.at(0xCu), counted);
    release_owner(game, owner);
    if (word(game, frame.at(0xCu)) == 0u) call_virtual(game, task, 4u, {task});
    release_owner(game, owner);
    assign_counted_reference_2(game, frame.at(0xCu), task + 0x20u, task);
    step_track_load_task(game, word(game, frame.at(8u)));
    drop_counted_block(game, word(game, frame.at(0xCu)));
    release_owner(game, owner);

    const u32 made = word(game, self);
    const u32 made_block = word(game, self + 4u);
    put(game, frame.at(4u), made_block);
    put(game, frame.at(0u), made);
    if (made_block != 0u) put(game, made_block + 4u, word(game, made_block + 4u) + 1u);
    start_resource_load(game, made + 0x144u, name, text_08CA16DC, 0u, owner_pointer, frame.at(0u));
    drop_counted_block(game, word(game, frame.at(4u)));
}

}  // namespace gt::game
