// Main-session batch 64 (draft, unverified): large (720-800 byte) functions, structured C from `tools.disasm`.
// Each one keeps the callee-saved registers untouched (the original saves and restores them), calls guest code through call()
// / call_indirect(), and ends with the v0 the asm ends with. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_64 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// `lw v0, slot(vtable); jalr v0` on `object`.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 function = word(rt, word(rt, object) + slot);
    return call_indirect(rt, ctx, function, {object});
}

// The ll/sc pair that decrements a counter word; returns the value it had.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// A shared-pointer style release of a non-null control block: the word at +4 counts users (the last one calls virtual +8), the word at
// +8 counts weak users (the last one calls virtual +0xC).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (decrement(rt, block + 4u) != 1u) return;
    virtual_call(rt, ctx, block, 8u);
    if (decrement(rt, block + 8u) != 1u) return;
    virtual_call(rt, ctx, block, 0xCu);
}

// 0x0886D5A0 and 0x0886D88C (identical code; a0 = this): a destructor. Stores the vtable, runs 0x0886BF44(this, 0) and four times
// 0x0886B600, and (when the object at +4 exists) tears the sub-object down: three virtual +0x2C releases of the slots at +0x1C..+0x24,
// three list clears, releases of the shared blocks at +0x13C, +0x108, +0x100 and +0xF4, then member destructors and a tail call to 0x08B64654.
u32 destroy_body(Runtime &rt, AllegrexContext &ctx, u32 self, bool delete_inner) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBF748u);
    call(rt, ctx, 0x0886BF44u, {self, 0u});
    for (u32 round = 0u; round != 4u; ++round) call(rt, ctx, 0x0886B600u);
    const u32 inner = word(rt, self + 4u);
    if (inner == 0u) return 0u;
    for (u32 slot = 0u; slot != 3u; ++slot) {
        const u32 member = word(rt, inner + 0x1Cu + 4u * slot);
        if (member == 0u) continue;
        virtual_call(rt, ctx, member, 0x2Cu);
        put(rt, inner + 0x1Cu + 4u * slot, 0u);
    }
    const u32 part = inner + 0xF8u;
    call(rt, ctx, 0x08B95120u, {inner + 0x1F4u, word(rt, inner + 0x1F4u + 8u)});
    call(rt, ctx, 0x08B93D3Cu, {inner + 0x1DCu, word(rt, inner + 0x1DCu + 8u)});
    call(rt, ctx, 0x08B95080u, {inner + 0x1C4u, word(rt, inner + 0x1C4u + 8u)});
    const u32 first_block = word(rt, inner + 0x13Cu);
    put(rt, inner + 0xF8u, 0x08CC6850u);
    if (first_block != 0u) release_shared(rt, ctx, first_block);
    put(rt, part, 0x08CC6838u);
    call(rt, ctx, 0x08B28DC4u, {part + 0x18u});
    const u32 second_block = word(rt, part + 0x10u);
    if (second_block != 0u) release_shared(rt, ctx, second_block);
    const u32 third_block = word(rt, part + 8u);
    if (third_block != 0u) release_shared(rt, ctx, third_block);
    const u32 fourth_block = word(rt, inner + 0xF4u);
    if (fourth_block != 0u) release_shared(rt, ctx, fourth_block);
    call(rt, ctx, 0x0887D4ECu, {inner + 0x88u});
    call(rt, ctx, 0x0890AFC0u, {inner + 0x60u});
    put(rt, inner + 0x38u, 0x08CBFF08u);
    call(rt, ctx, 0x0887C8E8u, {inner + 0x3Cu});
    put(rt, inner + 0x38u, 0x08CD7118u);
    put(rt, inner, 0x08CBF758u);
    call(rt, ctx, 0x08B1FD74u, {inner});
    if (delete_inner) call(rt, ctx, 0x08B64654u, {inner});
    return inner;
}
// A release of a non-null block that only holds the weak count at +8: the last one calls virtual +0xC.
void release_weak(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (decrement(rt, block + 8u) != 1u) return;
    virtual_call(rt, ctx, block, 0xCu);
}

// 0x08BE1AD4 (a0 = this): a destructor. Stores the vtable 0x08CC68D0, releases the shared block at +0x68, drops one use of the counted string
// at +0x50 (0x08B60804 on the word before it, the representation freed through 0x08B93554 when the count is not positive, unless it is
// the shared empty one 0x08D75298), releases the blocks at +0x4C, +0x44, +0x3C and +0x2C, stores 0x08CC68F0, drops the weak count of
// the block at +0x24 and stores the final vtable; v0 = that vtable 0x08CC3000.
void destroy_members_08BE(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self) {
    put(rt, self, 0x08CC68D0u);
    const u32 first = word(rt, self + 0x68u);
    if (first != 0u) release_shared(rt, ctx, first);
    const u32 text = word(rt, self + 0x50u);
    if (text - 0xCu != 0x08D75298u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {text - 0xCu, frame.at(0)});
    }
    const u32 offsets[4] = {0x4Cu, 0x44u, 0x3Cu, 0x2Cu};
    for (const u32 offset : offsets) {
        if (offset == 0x2Cu) put(rt, self, 0x08CC68F0u);
        const u32 block = word(rt, self + offset);
        if (block != 0u) release_shared(rt, ctx, block);
    }
    const u32 weak = word(rt, self + 0x24u);
    if (weak != 0u) release_weak(rt, ctx, weak);
    put(rt, self, 0x08CC3000u);
    ctx.gpr[2] = 0x08CC3000u;
}
// A double-precision value as the soft-float library passes it: low word in the even register, high word in the odd one.
struct Pair {
    u32 lo;
    u32 hi;
};
Pair constant_at(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
// A call into the soft-float library with two pair arguments; the result pair is v0:v1.
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, Pair first, Pair second) {
    const GuestResult result = call_guest(rt, ctx, target, {first.lo, first.hi, second.lo, second.hi}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}

// 0x08884788 (a0 = this, a2 = stream): reads a four-character tag (0x08AC2690) and, for 'LPRB' (0x4C505242), 'REND' (0x52454E44) or 'DISP'
// (0x44495350), the tag's fields: 'LPRB' passes one value (0x08AC2900) to 0x08884758(this, value); 'DISP' puts one field in bit 3 of this[4]'s
// word +0x10; 'REND' reads nine fields into bits 0..2 of the word +0x10 and builds the flag word at +0xC from the others. v0 = 0 always.

} // namespace

// ---- helpers and drafts taken from src/game/unsorted/hot_batch_113.cpp (registration was commented out there: no comparable case)
namespace legacy_113 {
namespace {
using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}
// Copies one 32-byte element: the seven words at +0..+0x18 and the byte at +0x1C.
inline void copy_element(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source) {
    for (std::uint32_t offset = 0u; offset < 0x1Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    put8(rt, destination + 0x1Cu, byte_u(rt, source + 0x1Cu));
}

// func_0889E258(self, source): source is a shared pointer {pointer +0, control block +4}. Its use count is raised twice
// (copies for the node and for the slot) and holder = self->+0x24 is locked (func_08B34888 / func_08B34B24). With
// holder->+0x2C zero func_0889DE18(self) runs; else a 16-byte node (func_08B62344(0x10): vtable 0x08CC2530, self, pointer,
// block; one more use count) replaces holder->+0x34 (the old object's virtual slot 0 first, then cleared) and holder->+0x38
// gets the static object at 0x08D75F10 (set up on first use behind the guard byte 0x08D75F08, vtable 0x08CC2560); the
// copy's use count is released. After the unlock the two remaining uses of the block are released, the very last
// weak release being a tail jump to the control block's virtual slot 0xC.

} // namespace legacy_113

// ---- helpers and drafts taken from src/game/unsorted/hot_batch_114.cpp (registration was commented out there: no comparable case)
namespace legacy_114 {
namespace {
using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

} // namespace legacy_114

// ---- helpers and drafts taken from src/game/unsorted/hot_batch_115.cpp (registration was commented out there: no comparable case)
namespace legacy_115 {
namespace {
using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// Copies `count` words from `source` to `destination` (a struct copy the original unrolls into 16-byte groups).
inline void copy_words(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t count) {
    for (std::uint32_t index = 0u; index < count; ++index) put(rt, destination + index * 4u, word(rt, source + index * 4u));
}

// The virtual call as the compiler wrote it with the registers swapped: `lw v0, 0(obj); lw v1, slot(v0); jalr v1`.
inline std::uint32_t call_virtual_v1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}
// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::uint32_t word_unaligned(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | (byte_u(rt, address + 1u) << 8) | (byte_u(rt, address + 2u) << 16) | (byte_u(rt, address + 3u) << 24);
}
inline void put_unaligned(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (std::uint32_t index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
// +0x1C count goes down and the chain head (+0xC) takes the item; v0 = the new count and v1 = the old head then.
inline void return_to_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key, std::uint32_t item, std::uint32_t key_slot) {
    const std::uint32_t context = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, key_slot, key);
    std::uint32_t record = word(rt, context + 0x34u);
    if (record == 0u || word(rt, record + 0x10u) != key) {
        const std::uint32_t found = call_set(rt, ctx, 0x08BB1D0Cu, {word(rt, context + 0x24u), word(rt, context + 0x28u), key_slot, 0x08BB1B40u});
        record = word(rt, found);
        put(rt, context + 0x34u, record);
    }
    if (item != 0u) {
        const std::uint32_t head = word(rt, record + 0xCu);
        const std::uint32_t count = word(rt, record + 0x1Cu) - 1u;
        put(rt, record + 0x1Cu, count);
        put(rt, item, head);
        put(rt, record + 0xCu, item);
        ctx.gpr[2] = count;
        ctx.gpr[3] = head;
    }
    ctx.gpr[4] = record;
}

// func_08AD0C9C(self, list): under the lock at self + 4 (after self's virtual slot 0x6C), for up to 8 entries of `list` (stop
// at a null one, skip empty strings): func_08B0EC60 fills a 60-byte record in the frame; when its first word is 0 the size
// word at +0x10 rounded up to 128 goes to a frame size table and total += size + 128. With a total, memory is claimed
// (func_08B2E0B0, func_08B35418 limit, func_08B35DA0 for half the spare) and each sized entry gets func_08B15490(size, 1).
// A second pass zeroes self->+0x74[i] and, for sized entries, builds a record with func_08B10170, keeps its +0x20 word in
// self->+0x74[i] and, when func_08AF6CE8 accepts it, runs func_08AF771C(obj, 0) and func_08AF7B0C(obj, -1). The unlock is
// a tail jump to func_08B34B24.

// func_08B13388(self): func_08B33790(self + 0xAC); a frame request {self + 0x12C, 0x80, 0} goes through func_08B1262C /
// func_08B23A70(.., 0x08CB4BD4); then func_08C7A848(self + 0xAC, request) is polled (func_08B2E064 between tries) until it
// answers 0 and func_08B33C0C(.., 1, 0) returns >= 0 (self->+0x1B0 / +0x1B4 take frame +0x48 and that result). A 64-byte-aligned
// frame buffer is read by func_08B11F30; unless its first word is 0x71D319F3 or 0x515111D3 that is all (v0 = 0x515111D3).
// Otherwise its fields are normalised (func_08B1222C), its first 40 bytes copied to self->+0x208 and the buffers made
// (func_08B15490) and read in (func_08B11F30) per the format word, ending with func_08B11E3C(self).

} // namespace legacy_115

// ---- helpers and drafts taken from src/game/unsorted/hot_batch_116.cpp (registration was commented out there: no comparable case)
namespace legacy_116 {
namespace {
using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}

// The virtual call as the compiler wrote it with the registers swapped: `lw v0, 0(obj); lw v1, slot(v0); jalr v1`.
inline std::uint32_t call_virtual_v1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}

// A count of 24-byte elements from a byte distance: the compiler's `sra 3` and multiply by the inverse of 3 (0xAAAAAAAB).
inline std::uint32_t elements24(std::uint32_t distance) { return static_cast<std::uint32_t>(signed_of(distance) >> 3) * 0xAAAAAAABu; }
// func_08AAADC8(self, key): func_08AAA2C0(); with owner = self->+4 (every use checked against 0x08CB30B0): func_08A71B00(owner,
// word 0x08CDF808), `mode` = owner's virtual slot 0x118, func_08C312E4(owner, 0), func_08C34248(self, func_08A76ABC(temp, key)),
// `old` = slot 0x118 again. The vector at self + 0x38 (begin +0x38, end +0x3C) is resized to the count at self->+0x34 (the
// shared-string result held in frame +4 is released); the tree nodes of self + 0x20 are walked (func_08B5F100) and each
// handed to func_08B855E0(begin + node->+0x14 * 4, node + 0x10); func_08A71B00(owner, count); for each of the count
// entries func_08B88F44(frame +8, begin + 4i) and func_08C312EC(owner, it) (the string released); then slot 0x114(owner, mode),
// func_08C312E4(owner, old) and func_08AA97D4(self).

} // namespace legacy_116

// ---- helpers and drafts taken from src/game/unsorted/hot_batch_97.cpp (registration was commented out there: no comparable case)
namespace legacy_97 {
namespace {
using namespace gt::game::hot;

// func_08B3177C(self): a state check on a record (self[0xC] < 0 returns that value; the rest tail-calls). self[8] != 0: self[8] = 0 and func_08B3027C(self). Otherwise func_08B344E0(self + 0x8FC); when self[5] == 0 and self[0x12A8] < 0 (signed) and func_08B2E05C() gives a 64-bit time (lo = v0, hi = v1) after the stamp (self[0x12B4]:self[0x12B0]) (compared signed on the high word, unsigned on the low), func_08B3457C(self + 0x8FC), func_08B2F70C(self, 8) and the tail call func_08B3027C(self). Else func_08B3457C(self + 0x8FC) and, when the byte self[0x9648] is 0, the tail call func_08B31600(self); otherwise the time func_08B2E05C() minus the stamp (self[0x9644]:self[0x9640]) as an absolute 64-bit value: above 10,000,000 gives func_08B2F70C(self, 8) and the tail call func_08B3027C(self), else the tail call func_08B31600(self).
// Not registered (see its HOT97 line): every path outside the compared cases was read against the asm by hand and by an independent read-only review, none was run.

} // namespace
} // namespace legacy_97

} // namespace new_batch_main_64
} // namespace gt::game

#define NEW64(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_64::name, gt::ReturnKind::kind)
