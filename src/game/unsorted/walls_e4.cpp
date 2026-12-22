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

// ---- 0x089377C4 ----
void func_089377C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 text = self + 0xCu;
    u32 previous = 0u;
    const auto add = [&](u32 part) {
        previous = word(rt, self + 4u);
        put(rt, self + 4u, part + previous);
        ctx.gpr[2] = part + previous;
    };
    call(rt, ctx, 0x08B7B9ACu, {text, name != 0u ? name : 0x08CA21A8u});
    call(rt, ctx, 0x08B7B9ACu, {text, 0x08CA221Cu});
    put(rt, self + 4u, 0u);
    for (u32 index = 0u; index != 0x2Cu; ++index) add(call(rt, ctx, 0x0893769Cu, {self, index}));
    u32 cursor = 0x08CDDEF0u;
    s32 byte = static_cast<std::int8_t>(rt.memory().load8(cursor));
    while (byte != ',') {
        add(call(rt, ctx, 0x08937574u, {self, static_cast<u32>(byte)}));
        byte = static_cast<std::int8_t>(rt.memory().load8(++cursor));
    }
    add(call(rt, ctx, 0x08937460u, {self}));
    add(call(rt, ctx, 0x08937098u, {self}));
    add(call(rt, ctx, 0x089371B0u, {self}));
    ctx.gpr[3] = previous;
}

// ---- 0x0892FDA0 ----
void func_0892FDA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    const GuestResult pair = call_full(rt, ctx, 0x0892F95Cu, {source, kind, third});
    const u32 low = pair.v0;
    const u32 high = pair.v1;
    ctx.gpr[3] = 0xFFFFFFFFu;
    if ((low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) || kind >= 0x20u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = 0x08C8B1DCu;
    // Fills the record at sp + 0; false leaves v0 = -1.
    const auto fill = [&]() {
        const u32 manager = call(rt, ctx, 0x089363FCu, {});
        if (call(rt, ctx, 0x08936584u, {manager, 0u, low, high, frame.at(0u)}) != 0u) return true;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return false;
    };
    const auto half = [&](u32 offset) {
        if (fill()) ctx.gpr[2] = rt.memory().load16(frame.at(offset));
    };
    switch (kind) {
    case 3u:
    case 10u:
        half(0xCu);
        break;
    case 11u:
        half(0x20u);
        break;
    case 13u:
    case 14u:
        if (fill()) ctx.gpr[2] = word(rt, frame.at(0u));
        break;
    case 1u:
    case 2u:
    case 4u:
    case 5u:
    case 21u:
    case 22u:
    case 23u:
    case 24u:
        half(0u);
        break;
    case 25u:
        half(0x38u);
        break;
    case 8u:
    case 27u:
        half(2u);
        break;
    case 15u:
    case 16u:
    case 17u:
    case 18u:
    case 19u:
    case 20u:
    case 28u:
        half(4u);
        break;
    case 31u:
        ctx.gpr[2] = 0x7530u;
        break;
    default:
        ctx.gpr[2] = 0xFFFFFFFFu;
        break;
    }
}

// ---- 0x08990D6C ----
s32 trunc_w_s(float value) {  // Allegrex trunc.w.s: toward zero, NaN/out of range -> 0x7FFFFFFF
    if (std::isnan(value) || value >= 2147483648.0f || value < -2147483648.0f) return INT32_MAX;
    return static_cast<s32>(value);
}

void func_08990D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const float saved_f20 = ctx.fpr[20];
    call(rt, ctx, 0x08990A1Cu, {self, other});
    const u32 count = call(rt, ctx, 0x089AD4B8u, {other});
    call(rt, ctx, 0x08983F74u, {self + 0x130u, other});
    u32 cursor = word(rt, self + 0x220u);
    u32 total = 0u;
    put(rt, frame.at(0u), cursor);
    if (cursor != word(rt, self + 0x224u)) {
        do {
            total += static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(cursor + self + 0x428u)));
            call(rt, ctx, 0x0898D9E8u, {self, frame.at(0u), 0x80u, 1u});
            cursor = word(rt, frame.at(0u));
        } while (cursor != word(rt, self + 0x224u));
    }
    put(rt, self + 0x4A8u, total);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    u32 global = word(rt, kGameGlobal);
    ctx.fpr[20] = 14.0f;
    const float divisor = psp_mul(float_at(rt, global + 0x68u) + 14.0f, float_at(rt, global + 0x24u));
    const s32 whole = trunc_w_s(float_at(rt, frame.at(0u)) / divisor);
    put(rt, self + 0x4ACu, static_cast<u32>(whole));
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    global = word(rt, kGameGlobal);
    const float steps = static_cast<float>(static_cast<s32>(word(rt, self + 0x4ACu)));
    const u32 mode = word(rt, self + 0x4B4u);
    const float factor = psp_mul(float_at(rt, global + 0x68u) + 14.0f, float_at(rt, global + 0x24u));
    put_float(rt, self + 0x4B0u, float_at(rt, frame.at(0u)) - psp_mul(steps, factor));
    if (mode == 0u) {
        call(rt, ctx, 0x0898DDB8u, {self});
    } else if (mode == 1u) {
        const u32 flag = rt.memory().load8(self + 0x4C0u);
        put_float(rt, self + 0x4B8u, float_at(rt, self + 0x4B8u) + static_cast<float>(static_cast<s32>(count)));
        if (flag != 0u) put(rt, self + 0x4BCu, count + word(rt, self + 0x4BCu));
        call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
        const float value = float_at(rt, frame.at(0u));
        ctx.fpr[12] = value;
        const GuestResult result = call_guest(rt, ctx, 0x0898DC1Cu, {self}, {value});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    call(rt, ctx, 0x08983440u, {self + 0x130u});
    call(rt, ctx, 0x089A8EB0u, {other});
    ctx.fpr[20] = saved_f20;
}

// ---- 0x089ABDCC ----
void func_089ABDCC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHeldLock = 0x08CF4ACCu;
    constexpr u32 kNullMessage = 0x08CA50ACu;
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 previous = frame.at(4u);
    const u32 slot = self + 0x68u;
    call(rt, ctx, 0x089A6A7Cu, {previous, holder});
    call(rt, ctx, kLock, {kHeldLock});
    if (previous != slot) call(rt, ctx, 0x08A5BAD8u, {previous, word(rt, self + 0x68u)});
    const u32 held = word(rt, frame.at(4u));
    if (held != 0u) rt.memory().store8(self + 0x6Cu, static_cast<std::uint8_t>(call(rt, ctx, 0x089A7120u, {held})));
    call(rt, ctx, 0x089A7644u, {frame.at(0u), 0u});
    if (slot != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, kUnlock, {kHeldLock});
    call(rt, ctx, 0x08B1C47Cu, {});
    u32 old = word(rt, frame.at(4u));
    if (old != 0u) {
        call(rt, ctx, 0x089A81C4u, {old, self});
        old = word(rt, frame.at(4u));
    }
    u32 next = word(rt, holder);
    if (next != 0u) {
        if (old == 0u) {
            call(rt, ctx, kAssert, {kNullMessage});
            next = word(rt, holder);
        }
        if (next == 0u) call(rt, ctx, kAssert, {kNullMessage});
        const u32 value = call(rt, ctx, 0x089A70D4u, {next});
        call(rt, ctx, 0x089A6C20u, {old, value});
    } else {
        if (old == 0u) call(rt, ctx, kAssert, {kNullMessage});
        call(rt, ctx, 0x089A6C20u, {old, 0u});
    }
    const u32 current = word(rt, frame.at(4u));
    if (current != 0u) call(rt, ctx, 0x089A71C8u, {current, self});
    call(rt, ctx, kLock, {kHeldLock});
    if (slot != previous) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(4u))});
    call(rt, ctx, kUnlock, {kHeldLock});
    call(rt, ctx, 0x08A5B9ECu, {previous});
}

// ---- 0x089B14F0 ----
void func_089B14F0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kOuterLock = 0x08CF4A04u;
    constexpr u32 kCopyLock = 0x08CF4AA4u;
    constexpr u32 kVisitorTable = 0x08CCEA78u;
    constexpr u32 kBaseVisitorTable = 0x08CCFD88u;
    constexpr u32 kHandlerTable = 0x08CCEA88u;
    constexpr u32 kHandlerCallback = 0x08BF8A7Cu;
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x80u);
    const u32 vector = frame.at(0x10u);
    const u32 visitor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    const u32 key_at = frame.at(4u);

    call(rt, ctx, kLock, {kOuterLock});
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    call(rt, ctx, kLock, {kCopyLock});
    if (vector != source) call(rt, ctx, 0x08BFBB38u, {vector, source});
    call(rt, ctx, kUnlock, {kCopyLock});

    const u32 last = word(rt, frame.at(0x14u));
    for (u32 cursor = word(rt, vector); cursor != last; cursor += 4u) {
        call(rt, ctx, 0x08A5BA28u, {word(rt, cursor)});
        const u32 entry = word(rt, cursor);
        put(rt, entry + 0x138u, word(rt, entry + 0x138u) | 0x200u);
    }

    put(rt, frame.at(0x40u), call(rt, ctx, 0x089AA910u, {self}));
    call(rt, ctx, 0x089AF5E8u, {self, 0u});
    call(rt, ctx, 0x089AFA10u, {self, source, third});

    u32 cursor = word(rt, frame.at(0x14u));
    const u32 first = word(rt, vector);
    while (cursor != first) {
        const u32 item = word(rt, cursor - 4u);
        const u32 position = cursor - 4u;
        put(rt, visitor, kBaseVisitorTable);
        put(rt, frame.at(0x34u), 0u);
        put(rt, header, 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), header);
        put(rt, frame.at(0x30u), header);
        put(rt, key_at, call(rt, ctx, 0x089B9E60u, {}));
        u32 node = call(rt, ctx, 0x08BF9104u, {map, key_at});
        if (node == header || word(rt, key_at) < word(rt, node + 0x10u)) {
            put(rt, frame.at(8u), word(rt, key_at));
            put(rt, frame.at(0xCu), 0u);
            node = call(rt, ctx, 0x08BF99BCu, {map, node, frame.at(8u)});
        }
        const u32 handler = call(rt, ctx, kAllocate, {0xCu});
        put(rt, handler + 4u, kHandlerCallback);
        put(rt, handler, kHandlerTable);
        put(rt, handler + 8u, 0u);
        put(rt, node + 0x14u, handler);
        put(rt, frame.at(0x38u), item);
        put(rt, visitor, kVisitorTable);
        call(rt, ctx, 0x089A931Cu, {self, visitor, kHandlerCallback});
        const u32 object = word(rt, position);
        call_method(rt, ctx, object, 0x164u, {object, self});
        call(rt, ctx, 0x089A9314u, {self, visitor});
        call(rt, ctx, 0x08A5B970u, {word(rt, position)});
        put(rt, visitor, kVisitorTable);
        call(rt, ctx, 0x089FD82Cu, {visitor});
        cursor = position;
    }

    call(rt, ctx, 0x08A5BC6Cu, {});
    call(rt, ctx, 0x08A4D2F8u, {word(rt, kGameGlobal)});
    u32 child = word(rt, self + 0xBCu);
    put(rt, self + 0x108u, 0u);
    put(rt, self + 0x10Cu, 0u);
    if (child != 0u) {
        call_method(rt, ctx, child, 0x164u, {child, self});
        child = word(rt, self + 0xBCu);
        call_method(rt, ctx, child, 0x160u, {child, self});
    }
    call(rt, ctx, 0x089AF5E8u, {self, word(rt, frame.at(0x40u))});
    call(rt, ctx, 0x08BF8B48u, {word(rt, vector), word(rt, frame.at(0x14u)), frame.at(0u)});
    const u32 storage = word(rt, vector);
    const s32 capacity = static_cast<s32>(word(rt, frame.at(0x18u)) - storage) >> 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, static_cast<u32>(capacity) << 2, 4u});
    call(rt, ctx, kUnlock, {kOuterLock});
}

// ---- 0x089C3E4C ----
void func_089C3E4C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kDefaults = 0x08C8CBDCu;
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x70u);
    const u32 name_at = frame.at(8u);
    const u32 literal_at = frame.at(4u);
    call(rt, ctx, 0x08B88F44u, {name_at, self + 4u});
    call(rt, ctx, 0x08B85EB8u, {literal_at, 0x08CA62FCu, frame.at(3u)});
    u32 name = word(rt, name_at);
    const u32 literal = word(rt, literal_at);
    const u32 name_length = word(rt, name - 0xCu);
    put(rt, frame.at(0xCu), name_length);
    const u32 literal_length = word(rt, literal - 0xCu);
    put(rt, frame.at(0x10u), literal_length);
    const u32 shortest = word(rt, literal_length < name_length ? frame.at(0x10u) : frame.at(0xCu));
    u32 difference = name_length - literal_length;
    const u32 order = call(rt, ctx, 0x08B36170u, {name, literal, shortest});
    if (order != 0u) difference = order;
    release_string(rt, ctx, literal, frame.at(2u));
    name = word(rt, name_at);
    release_string(rt, ctx, name, frame.at(1u));
    if (difference != 0u) return;

    const u32 token_at = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    put(rt, token_at, kEmptyStringRep + 0xCu);
    call(rt, ctx, 0x08987A74u, {stream, token_at});
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(rt, values + offset, word(rt, kDefaults + offset));
    u32 cursor = values;
    for (;;) {
        const u32 token = call(rt, ctx, 0x08987A74u, {stream, token_at});
        if (token == 0xFFFFFFFFu) {
            call(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
        if (token == '}') break;
        const GuestResult parsed = call_full(rt, ctx, 0x08B77BF4u, {word(rt, token_at)});
        call(rt, ctx, 0x08B71EC8u, {parsed.v0, parsed.v1});
        put(rt, cursor, std::bit_cast<u32>(ctx.fpr[0]));
        cursor += 4u;
        if (cursor == frame.at(0x3Cu)) {
            call(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
    }
    // The nine values go transposed into the matrix the object points at (+0xC).
    u32 destination = 0u;
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            destination = word(rt, self + 0xCu) + row * 4u + column * 0xCu;
            put(rt, destination, word(rt, values + (row * 3u + column) * 4u));
        }
    }
    ctx.gpr[2] = destination;
    ctx.gpr[3] = frame.at(0x3Cu);
    release_string(rt, ctx, word(rt, token_at), frame.at(0u));
}

// ---- 0x089C9F24 ----
void func_089C9F24(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNoOwner = 0x08CA6384u;
    constexpr u32 kNoTarget = 0x08CA6378u;
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    // The holder's word, asserting when it is null.
    const auto target = [&]() {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, kAssert, {kNoTarget});
        return object;
    };
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA6680u, frame.at(2u)});
    call(rt, ctx, 0x089C8818u, {frame.at(8u), source, frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
    call(rt, ctx, 0x08B2E05Cu, {});
    u32 result = 0u;
    call(rt, ctx, 0x089C843Cu, {self});
    if (call(rt, ctx, 0x089C9CE4u, {frame.at(8u), holder}) != 0u) {
        const u32 owner = word(rt, self + 0x3Cu);
        if (owner == 0u) call(rt, ctx, kAssert, {kNoOwner});
        call(rt, ctx, 0x08A7CE50u, {owner, holder});
        call(rt, ctx, 0x089B47ECu, {target(), frame.at(8u)});
        u32 object = target();
        call_method(rt, ctx, object, 0x12Cu, {object});
        object = target();
        result = 1u;
        call_method(rt, ctx, object, 0x130u, {object});
        if (flag != 0u) {
            object = target();
            call_method(rt, ctx, object, 0x150u, {object, self});
        }
    }
    call(rt, ctx, 0x089C83A4u, {self});
    call(rt, ctx, 0x08B2E05Cu, {});
    release_string(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    ctx.gpr[2] = result;
}

// ---- 0x089B7574 ----
void func_089B7574(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    const float saved_f20 = ctx.fpr[20];
    const u32 token_at = frame.at(8u);
    const u32 pair_x = frame.at(0x14u);
    const u32 pair_y = frame.at(0x18u);
    const u32 shift = frame.at(0x38u);

    call(rt, ctx, 0x08A36C3Cu, {token_at, text});
    const u32 token = word(rt, token_at);
    if (token == 0u) call(rt, ctx, kAssert, {0x08CA5910u});
    call(rt, ctx, 0x08A34DA8u, {token, 0x08CA5918u});
    call(rt, ctx, 0x08A5B9ECu, {token_at});

    if ((word(rt, self + 0x60u) & 4u) != 0u && word(rt, self + 0x12Cu) != 0u) {
        const u32 first = frame.at(0xCu);
        const u32 second = frame.at(0x10u);
        const u32 copy = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {first});
        call(rt, ctx, 0x08A76AA0u, {second});
        put(rt, frame.at(0u), text);
        call(rt, ctx, 0x08A76AACu, {copy, frame.at(0u)});
        if (second != copy) call(rt, ctx, 0x08A5BAD8u, {second, word(rt, copy)});
        call(rt, ctx, 0x08A5B9ECu, {copy});
        const u32 holder = word(rt, self + 0x12Cu);
        if (holder == 0u) call(rt, ctx, kAssert, {0x08CA5908u});
        call_method(rt, ctx, holder, 0xCCu, {holder, first, 1u, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x08A5B9ECu, {first});
    }

    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, pair_y, 0u});
    const float position = float_at(rt, pair_y);
    ctx.fpr[20] = position;
    call(rt, ctx, 0x089B7378u, {self});
    const float limit = ctx.fpr[0];
    const u32 lower = word(rt, self + 0x124u);
    put_float(rt, self + 0x154u, limit);
    put_float(rt, pair_y, limit);
    put_float(rt, pair_x, position);
    call(rt, ctx, 0x0896A9C4u, {lower, 0u, 0u, pair_x, pair_y});
    call(rt, ctx, 0x0896A4E0u, {word(rt, self + 0x124u)});
    put_float(rt, pair_x, position);
    call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0x120u), 0u, 0u, pair_x, 0u});

    const u32 row = call(rt, ctx, 0x089B5E10u, {self});
    if (row != 0u) {
        const u32 control = call(rt, ctx, 0x089BD4DCu, {self});
        call(rt, ctx, 0x08969B98u, {control, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu), frame.at(0x30u)});
        const float height = float_at(rt, frame.at(0x30u));
        const float top = float_at(rt, frame.at(0x28u));
        ctx.fpr[20] = 20.0f;
        put_float(rt, self + 0x164u, (top + height) + height / -20.0f);
        put_float(rt, self + 0x160u, height / 20.0f + top);
        call(rt, ctx, 0x0896A35Cu, {row, 0u, shift, 0u, 0u});
        put_float(rt, shift, -float_at(rt, shift));
        call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0x120u), 0u, shift, 0u, 0u});
        call(rt, ctx, 0x08969B98u,
             {word(rt, self + 0x120u), pair_x, pair_y, frame.at(0x1Cu), frame.at(0x20u)});
        const float span = float_at(rt, frame.at(0x30u));
        const float maximum = float_at(rt, self + 0x154u);
        const float margin = psp_mul(span / 20.0f, -2.0f);
        const float visible = span + margin;
        ctx.fpr[20] = margin;
        if (visible < maximum) {
            const float value = float_at(rt, pair_y);
            const u32 latch = self + 0x168u;
            put(rt, latch + 4u, 0u);
            put_float(rt, latch + 8u, value);
            put_float(rt, self + 0x174u, value);
            rt.memory().store8(self + 0x159u, 1u);
            put(rt, latch, 0u);
        } else {
            float current = float_at(rt, pair_y);
            const float minimum = float_at(rt, self + 0x160u);
            const float end = maximum + current;
            if (current < minimum) {
                current = minimum;
                put_float(rt, pair_y, current);
            } else {
                const float ceiling = float_at(rt, self + 0x164u);
                if (ceiling < end) {
                    current = current - (end - ceiling);
                    put_float(rt, pair_y, current);
                }
            }
            put_float(rt, frame.at(0x34u), float_at(rt, pair_x));
            put_float(rt, shift, current);
            call(rt, ctx, 0x08969D2Cu, {word(rt, self + 0x120u), frame.at(0x34u), shift, 0u, 0u});
        }
        if (word(rt, self + 0x128u) != 0u) {
            call(rt, ctx, 0x0896A35Cu,
                 {word(rt, self + 0x124u), pair_x, pair_y, frame.at(0x1Cu), frame.at(0x20u)});
            const float ratio = float_at(rt, frame.at(0x1Cu));
            const u32 marker = word(rt, self + 0x128u);
            ctx.fpr[12] = ratio;
            const GuestResult wide = call_guest(rt, ctx, 0x08B70F28u, {}, {ratio});
            ctx.gpr[2] = wide.v0;
            ctx.gpr[3] = wide.v1;
            const GuestResult scaled = call_full(rt, ctx, 0x08B71328u, {wide.v0, wide.v1, 0u, 0x40200000u});
            const GuestResult moved = call_full(rt, ctx, 0x08B712B0u, {scaled.v0, scaled.v1, 0u, 0x403C0000u});
            call(rt, ctx, 0x08B71EC8u, {moved.v0, moved.v1});
            const float marker_x = float_at(rt, frame.at(0x20u)) + 8.0f;
            put(rt, shift, std::bit_cast<u32>(ctx.fpr[0]));
            put_float(rt, frame.at(0x34u), marker_x);
            put(rt, frame.at(0x40u), 0u);
            put(rt, frame.at(0x3Cu), 0u);
            call(rt, ctx, 0x0896A9C4u, {marker, frame.at(0x40u), frame.at(0x3Cu), shift, frame.at(0x34u)});
        }
    }

    const u32 previous = word(rt, self + 0x138u);
    const u32 scroll = word(rt, self + 0x120u);
    rt.memory().store8(self + 0x158u, 1u);
    put(rt, self + 0x15Cu, previous);
    ctx.fpr[12] = 0.0f;
    const GuestResult stopped = call_guest(rt, ctx, 0x08967538u, {scroll}, {0.0f});
    ctx.gpr[2] = stopped.v0;
    ctx.gpr[3] = stopped.v1;
    call(rt, ctx, 0x089AB114u, {text, word(rt, self + 0x120u)});
    call(rt, ctx, 0x089C4558u, {1u});
    call(rt, ctx, 0x089B601Cu, {self, text});
    ctx.fpr[20] = saved_f20;
}

}  // namespace
}  // namespace walls_e4
}  // namespace gt::game

GT_DECOMP(0x08906A44u, gt::game::walls_e4::start_task, gt::ReturnKind::Word);
GT_DECOMP(0x0890703Cu, gt::game::walls_e4::start_task, gt::ReturnKind::Word);
GT_DECOMP(0x089377C4u, gt::game::walls_e4::func_089377C4, gt::ReturnKind::Word);
GT_DECOMP(0x0892FDA0u, gt::game::walls_e4::func_0892FDA0, gt::ReturnKind::Word);
GT_DECOMP(0x08990D6Cu, gt::game::walls_e4::func_08990D6C, gt::ReturnKind::Word);
GT_DECOMP(0x089ABDCCu, gt::game::walls_e4::func_089ABDCC, gt::ReturnKind::Word);
GT_DECOMP(0x089B14F0u, gt::game::walls_e4::func_089B14F0, gt::ReturnKind::Word);
GT_DECOMP(0x089C3E4Cu, gt::game::walls_e4::func_089C3E4C, gt::ReturnKind::Word);
GT_DECOMP(0x089C9F24u, gt::game::walls_e4::func_089C9F24, gt::ReturnKind::Word);
GT_DECOMP(0x089B7574u, gt::game::walls_e4::func_089B7574, gt::ReturnKind::Word);
