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
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, address, arguments).v0;
}

// The virtual at `slot` of the object's table.
u32 call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    return call_indirect(rt, ctx, word(rt, table + slot), arguments);
}

constexpr u32 kAllocate = 0x08B62344u;
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kOwnerLock = 0x08B34888u;
constexpr u32 kOwnerUnlock = 0x08B34B24u;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kGameGlobal = 0x08CF68E8u;

// A reference-counted string's release: `data` points at the characters, the count sits at data - 4.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    if (data - 0xCu == kEmptyStringRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, allocator});
    }
}

// ---- 0x08906A44 / 0x0890703C ----

// The original keeps its arguments and objects in saved registers; callees spill them to stacks that stay visible.
struct LiveRegisters {
    explicit LiveRegisters(AllegrexContext &context) : ctx(context) {
        for (unsigned k = 0; k < 7u; ++k) saved[k] = ctx.gpr[16u + k];
    }
    LiveRegisters(const LiveRegisters &) = delete;
    LiveRegisters &operator=(const LiveRegisters &) = delete;
    ~LiveRegisters() {
        for (unsigned k = 0; k < 7u; ++k) ctx.gpr[16u + k] = saved[k];
    }
    AllegrexContext &ctx;
    u32 saved[7];
};

// Drops one count of the owner; the last one destroys it, an intermediate one may hand over its pending pair.
void release_owner(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, kOwnerLock, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, kOwnerUnlock, {owner});
        const u32 pending = owner + 0x34u;
        const u32 target = word(rt, pending + 4u);
        if (target != 0u) {
            call_method(rt, ctx, target, 0u, {target, word(rt, owner + 0x34u)});
            put(rt, pending + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    u32 first = 0u;
    u32 second = 0u;
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 held = word(rt, owner + 0x34u);
        if (held != 0u) {
            second = word(rt, owner + 0x38u);
            first = held;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (rt.memory().load8(owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, kOwnerUnlock, {owner});
    if (first != 0u) call_method(rt, ctx, first, 8u, {first});
    if (second != 0u) call_method(rt, ctx, second, 0u, {second, first});
}

// The release of a control block: use count at +4 (dispose, +8), then the weak count at +8 (destroy, +0xC).
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    ctx.gpr[3] = block + 4u;
    if (block == 0u) return;
    const u32 uses = word(rt, block + 4u);
    put(rt, block + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    call_method(rt, ctx, block, 8u, {block});
    ctx.gpr[3] = block + 8u;
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    call_method(rt, ctx, block, 0xCu, {block});
}

void add_owner_count(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, kOwnerLock, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, kOwnerUnlock, {owner});
}

void start_task(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 owner_pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    LiveRegisters live(ctx);
    ctx.gpr[20] = self;
    ctx.gpr[21] = name;
    ctx.gpr[22] = owner_pointer;

    const u32 object = call(rt, ctx, kAllocate, {0x15Cu});
    ctx.gpr[16] = object;
    call(rt, ctx, 0x08BD5870u, {object, name});
    put(rt, self, object);
    const u32 block = call(rt, ctx, kAllocate, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block, 0x08CC5518u);
    put(rt, block + 8u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, self + 4u, block);
    if (block == 0u && object != 0u) call_method(rt, ctx, object, 4u, {object, object});
    call(rt, ctx, 0x08B8E380u, {self + 4u, object, object});

    const u32 first_object = word(rt, self);
    ctx.gpr[16] = first_object;
    const u32 task = call(rt, ctx, kAllocate, {0x88u});
    ctx.gpr[18] = task;
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD4A8Cu);
    put(rt, task + 0x38u, first_object);
    put(rt, task, 0x08CC5530u);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(rt, task + offset, 0u);
    constexpr u32 kTaskName = 0x08CA16CCu;
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, task + 0x3Cu + offset, word(rt, kTaskName + offset));
    rt.memory().store8(task + 0x48u, rt.memory().load8(kTaskName + 0xCu));

    const u32 owner = word(rt, owner_pointer);
    ctx.gpr[17] = owner;
    add_owner_count(rt, ctx, owner);
    put(rt, frame.at(8u), task);
    add_owner_count(rt, ctx, owner);
    add_owner_count(rt, ctx, owner);
    const u32 counted = call(rt, ctx, kAllocate, {0x14u});
    put(rt, counted + 4u, 1u);
    put(rt, counted + 8u, 1u);
    put(rt, counted, 0x08CC5570u);
    put(rt, counted + 0xCu, task);
    put(rt, counted + 0x10u, owner);
    ctx.gpr[16] = counted;
    add_owner_count(rt, ctx, owner);
    put(rt, frame.at(0xCu), counted);
    release_owner(rt, ctx, owner);
    if (word(rt, frame.at(0xCu)) == 0u) call_method(rt, ctx, task, 4u, {task});
    release_owner(rt, ctx, owner);
    call(rt, ctx, 0x08BD368Cu, {frame.at(0xCu), task + 0x20u, task});
    call(rt, ctx, 0x08BD4A8Cu, {word(rt, frame.at(8u))});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    release_owner(rt, ctx, owner);

    const u32 made = word(rt, self);
    const u32 made_block = word(rt, self + 4u);
    put(rt, frame.at(4u), made_block);
    put(rt, frame.at(0u), made);
    if (made_block != 0u) put(rt, made_block + 4u, word(rt, made_block + 4u) + 1u);
    call(rt, ctx, 0x0890A78Cu, {made + 0x144u, name, 0x08CA16DCu, 0u, owner_pointer, frame.at(0u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// ---- 0x0892FDA0 ----
// ---- 0x08990D6C ----
s32 trunc_w_s(float value) {  // Allegrex trunc.w.s: toward zero, clamped; NaN -> 0x7FFFFFFF
    if (value < -2147483648.0f) return INT32_MIN;
    if (!(value < 2147483648.0f)) return INT32_MAX;
    return static_cast<s32>(value);
}

}  // namespace
}  // namespace walls_e4
}  // namespace gt::game

GT_DECOMP(0x08906A44u, gt::game::walls_e4::start_task, gt::ReturnKind::Word);
