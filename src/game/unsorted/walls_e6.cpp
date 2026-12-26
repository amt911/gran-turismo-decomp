// Nine functions behind blocking imports or long call chains. Hand-written from `tools.disasm`, line by line; drafted only,
// not yet verified by any gate. 0x0890E900 starts from the draft of commit b4496cda, fixed against the asm.
//
//   0x0881B40C  loads a record set into the object (block copies of possibly unaligned data) and 30 more entries.
//   0x088223A4  builds eight named widgets and hands them to the parent at sp+0x78.
//   0x0883976C  collects up to 60 id pairs into a string vector.
//   0x088B0C18  a two-state loader over a ref-counted source.
//   0x0890E900  the three-slice drawing routine of a scene object.
//   0x08961EF0  posts a ref-counted job to a queue.
//   0x089645C4  registers the classes of a script module, then its ~75 lazily built type objects.
//   0x08A1D07C  copies a request record into its object and runs it to completion.
//   0x08A63C5C  a state machine that dispatches through a table of its own code addresses.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e6 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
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
u32 call_v0(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, address, arguments).v0;
}
// A guest `jal` with float arguments in f12..f19.
void call_floats(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float argument : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the virtual call. a0.. are `arguments`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, target, arguments);
}

// `ll / addiu / sc` on a word: returns the old value.
u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}
// Releases one use of a shared-pointer control block (use count +4, weak count +8, vtable slots +8 dispose, +0xC destroy).
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    ctx.gpr[3] = block + 4u;
    const u32 uses = atomic_add(rt, block + 4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    (void)call_virtual(rt, ctx, block, 8u, {block});
    ctx.gpr[3] = block + 8u;
    const u32 weak = atomic_add(rt, block + 8u, 0xFFFFFFFFu);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    (void)call_virtual(rt, ctx, block, 0xCu, {block});
}

// ---- 0x0881B40C ----
u32 load_any(Runtime &rt, u32 address) {
    if ((address & 3u) == 0u) return word(rt, address);
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
void store_any(Runtime &rt, u32 address, u32 value) {
    if ((address & 3u) == 0u) {
        put(rt, address, value);
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
// The compiler's structure copy: four words read, then four written, per 16 bytes.
void copy_blocks(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 0x10u) {
        u32 group[4];
        for (u32 i = 0u; i < 4u; ++i) group[i] = load_any(rt, source + offset + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) store_any(rt, destination + offset + 4u * i, group[i]);
    }
}

// ---- 0x088223A4 ----
struct WidgetSpec {
    u32 name_slot, name_text, temp_slot, temp_text, pointer_slot, handle_slot, size, vtable;
    u32 a3, t0;
};
constexpr u32 kReport = 0x08A5BB7Cu;
constexpr u32 kStringMake = 0x08A69B3Cu;
constexpr u32 kStringFree = 0x08A69D68u;
constexpr u32 kNew = 0x08A5BC20u;
constexpr u32 kHolderMake = 0x08A52AB0u;
constexpr u32 kHolderFree = 0x08A5B9ECu;

// ---- 0x0883976C ----
// ---- 0x088B0C18 ----
// Clears one (word, control block) pair of the current entry, releasing the block it held.
void clear_entry_block(Runtime &rt, AllegrexContext &ctx, u32 self, u32 flag_offset, u32 block_offset) {
    const u32 entry = word(rt, self + 0x48u);
    const u32 block = word(rt, entry + block_offset);
    put(rt, entry + flag_offset, 0u);
    if (block != 0u) {
        release_block(rt, ctx, block);
        put(rt, entry + block_offset, 0u);
    }
}

// ---- 0x0890E900 ----
s32 halve(s32 value) {
    return static_cast<s32>(static_cast<u32>(value) + (static_cast<u32>(value) >> 31u)) >> 1;
}
// `(value < 0 ? value + bias : value) >> shift` (addiu / movz / sra).
s32 div_rounded(s32 value, s32 bias, unsigned shift) { return (value < 0 ? value + bias : value) >> shift; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
float as_float(u32 value) { return static_cast<float>(static_cast<s32>(value)); }

constexpr u32 kViewRecord = 0x08CDD7F4u;
constexpr u32 kSliceTable = 0x08C8A5E4u;
constexpr u32 kSetColourMode = 0x08B58874u;
constexpr u32 kSetScale = 0x08B5A838u;

// ---- 0x08961EF0 ----

// ---- 0x089645C4 ----
constexpr u32 kNoObject = 0x08CA2350u;
constexpr u32 kTypeTable = 0x08CF3908u;
constexpr u32 kGuardFlag = 0x08CF3900u;

// `lw s0, 0(handle)` and the report when it is null.
u32 checked_object(Runtime &rt, AllegrexContext &ctx, u32 handle) {
    const u32 object = word(rt, handle);
    if (object == 0u) (void)call_full(rt, ctx, kReport, {kNoObject});
    return object;
}

// ---- 0x08A1D07C ----

// ---- 0x08A63C5C ----
constexpr u32 kStateTable = 0x08CFF278u;
constexpr u32 kEntryCheck = 0x08A63CE8u;
constexpr u32 kEntryPop = 0x08A63D90u;
constexpr u32 kEntryDrain = 0x08A63DE4u;
constexpr u32 kEntryDone = 0x08A63EF4u;
constexpr u32 kSetState = 0x08A615D4u;

enum class Phase { Check, Dispatch, Pop, Drain, Done };

}  // namespace
}  // namespace walls_e6
}  // namespace gt::game

