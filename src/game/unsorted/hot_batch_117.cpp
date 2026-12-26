// Hot batch 117: functions of 240-300 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_117 {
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
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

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


// The signed divide by 10 the compiler writes as a multiply by 0x66666667 (high word), a shift of 2 and the sign.
inline std::int32_t divide10(std::int32_t value) {
    const std::int32_t high = static_cast<std::int32_t>((static_cast<std::int64_t>(value) * 0x66666667LL) >> 32);
    return (high >> 2) - (value >> 31);
}

// The bit just before the end iterator {word pointer, bit offset} of a bit vector (the compiler's expansion of the
// iterator step back by one: a word pointer one word lower when the offset was 0).
inline bool bit_before_end(psprecomp::Runtime &rt, std::uint32_t end_ptr, std::uint32_t end_offset) {
    const std::int32_t previous = signed_of(end_offset) - 1;
    const std::uint32_t sign = static_cast<std::uint32_t>(previous >> 31) >> 27;
    std::int32_t words = previous < 0 ? signed_of(end_offset) + 0x1E : previous;
    words >>= 5;
    const std::int32_t offset = signed_of(((static_cast<std::uint32_t>(previous) + sign) & 0x1Fu) - sign);
    std::uint32_t address = (static_cast<std::uint32_t>(words) << 2) + end_ptr;
    std::uint32_t bit = static_cast<std::uint32_t>(offset);
    if (offset < 0) {
        bit += 0x20u;
        address -= 4u;
    }
    return ((1u << (bit & 31u)) & word(rt, address)) != 0u;
}

inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A float constant from its bit pattern (the `lui / ori / mtc1` triple).
inline float bits_to_float(std::uint32_t bits) { return std::bit_cast<float>(bits); }

// Copies `bytes` (a multiple of 16) from `source` to `destination`, 16 bytes at a time: four words loaded, then four stored.
inline void copy_words16(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t bytes) {
    for (std::uint32_t offset = 0u; offset != bytes; offset += 16u) {
        const std::uint32_t a = word(rt, source + offset);
        const std::uint32_t b = word(rt, source + offset + 4u);
        const std::uint32_t c = word(rt, source + offset + 8u);
        const std::uint32_t d = word(rt, source + offset + 12u);
        put(rt, destination + offset, a);
        put(rt, destination + offset + 4u, b);
        put(rt, destination + offset + 8u, c);
        put(rt, destination + offset + 12u, d);
    }
}

// A word read at any alignment (the original's lwl/lwr pair), little-endian.
inline std::uint32_t word_unaligned(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | (byte_u(rt, address + 1u) << 8) | (byte_u(rt, address + 2u) << 16) | (byte_u(rt, address + 3u) << 24);
}
// A word stored at any alignment (the original's swl/swr pair), little-endian.
inline void put_unaligned(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (std::uint32_t index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}

// The pool's free step (the allocator of func_08BB6964, state 0x08D75F5C): block `bp` (size in units at +4) is put back
// into the address-ordered ring starting at the head (+0x14), merged with the next / previous block when they touch, the
// in-use counter (+0x20) lowered and the head moved to the block it was inserted after. Leaves the last v0 of the code.
inline void pool_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t bp) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    std::uint32_t at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const std::uint32_t next = word(rt, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, bp + 4u));
    const std::uint32_t size = word(rt, bp + 4u);
    const std::uint32_t after = word(rt, at);
    std::uint32_t v0 = bp + (size << 3);
    if (v0 != after) {
        put(rt, bp, after);
    } else {
        v0 = size + word(rt, after + 4u);
        put(rt, bp + 4u, v0);
        put(rt, bp, word(rt, after));
    }
    const std::uint32_t at_size = word(rt, at + 4u);
    v0 = (at_size << 3) + at;
    if (bp != v0) {
        put(rt, at, bp);
    } else {
        v0 = at_size + word(rt, bp + 4u);
        put(rt, at + 4u, v0);
        put(rt, at, word(rt, bp));
    }
    put(rt, state + 0x14u, at);
    ctx.gpr[2] = v0;
}

// The pool's first-use set-up behind the guard byte 0x08D75F50 (as in func_08BB6964).
inline void pool_setup(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    constexpr std::uint32_t guard = 0x08D75F50u;
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state, 0u);
    put(rt, state + 4u, 0u);
    put(rt, state + 8u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state + 0xCu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    call_set(rt, ctx, 0x08B64494u, {guard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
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

// func_08834670(registry): builds the table of six entries and hands it to the registry. A 0x5C-byte object is built from
// the string at frame +0x28 (literal 0x08C9B490; func_08A54F3C(object, string, 8)) and wrapped (func_08A52AB0) in the
// handle at frame +0x58. Then, for each of five names (literals 0x08C9B49C / 0x08C9B4B0 / 0x08C9B4BC / 0x08C9B4CC /
// 0x08C9B4E8, with the handle's word checked against 0x08C9B1D4), a 0x38-byte object is built (func_08A5BC20; from the
// literal 0x08C9B4A8 or 0x08C9B4E0 by func_08A52660; first word vtable 0x08CB7840 for the first three, 0x08CB7F98 for the
// last two), wrapped, and entered with func_08A535A4(handle word, name, wrapper, -1, index) for the indices 1, 2, 3, 4, 6.
// The temporaries are destroyed (func_08A5B9EC / func_08A69D68) after each. At the end func_08A7CE50(registry->+0's
// object, handle) runs and the handle's word is stored at 0x08CE2B90.
void func_08834670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t registry = ctx.gpr[4];
    GuestFrame frame(ctx, 0x90u);
    constexpr std::uint32_t kStringFrom = 0x08A69B3Cu;
    constexpr std::uint32_t kStringDestroy = 0x08A69D68u;
    constexpr std::uint32_t kMessage = 0x08C9B1D4u;
    const std::uint32_t handle = frame.at(0x58u);
    call_set(rt, ctx, kStringFrom, {frame.at(0x28u), 0x08C9B490u});
    const std::uint32_t big = call_set(rt, ctx, 0x08A5BC20u, {0x5Cu, 4u});
    call_set(rt, ctx, 0x08A54F3Cu, {big, frame.at(0x28u), 8u});
    put(rt, frame.at(0x2Cu), big);
    call_set(rt, ctx, 0x08A52AB0u, {handle, frame.at(0x2Cu)});
    call_set(rt, ctx, kStringDestroy, {frame.at(0x28u)});
    // One entry: the name string `name`, a 0x38-byte object from the string `temp` and wrapped at `wrapper`.
    const auto entry = [&](std::uint32_t name, std::uint32_t name_literal, std::uint32_t temp, std::uint32_t temp_literal,
                           std::uint32_t vtable, std::uint32_t wrapper, std::uint32_t slot, std::uint32_t index) {
        const std::uint32_t holder = checked(rt, ctx, word(rt, handle), kMessage);
        call_set(rt, ctx, kStringFrom, {name, name_literal});
        const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
        call_set(rt, ctx, kStringFrom, {temp, temp_literal});
        call_set(rt, ctx, 0x08A52660u, {object, temp});
        call_set(rt, ctx, kStringDestroy, {temp});
        put(rt, object, vtable);
        put(rt, slot, object);
        call_set(rt, ctx, 0x08A52AB0u, {wrapper, slot});
        call_set(rt, ctx, 0x08A535A4u, {holder, name, wrapper, 0xFFFFFFFFu, index});
        call_set(rt, ctx, kDestroy, {wrapper});
        call_set(rt, ctx, kStringDestroy, {name});
    };
    entry(frame.at(0x54u), 0x08C9B49Cu, frame.at(0x20u), 0x08C9B4A8u, 0x08CB7840u, frame.at(0x50u), frame.at(0x24u), 1u);
    entry(frame.at(0x4Cu), 0x08C9B4B0u, frame.at(0x18u), 0x08C9B4A8u, 0x08CB7840u, frame.at(0x48u), frame.at(0x1Cu), 2u);
    entry(frame.at(0x44u), 0x08C9B4BCu, frame.at(0x10u), 0x08C9B4A8u, 0x08CB7840u, frame.at(0x40u), frame.at(0x14u), 3u);
    entry(frame.at(0x3Cu), 0x08C9B4CCu, frame.at(8u), 0x08C9B4E0u, 0x08CB7F98u, frame.at(0x38u), frame.at(0xCu), 4u);
    entry(frame.at(0x34u), 0x08C9B4E8u, frame.at(0u), 0x08C9B4E0u, 0x08CB7F98u, frame.at(0x30u), frame.at(4u), 6u);
    const std::uint32_t owner = checked(rt, ctx, word(rt, registry), 0x08C9B4F8u);
    call_set(rt, ctx, 0x08A7CE50u, {owner, handle});
    put(rt, 0x08CE2B90u, word(rt, handle));
    call_set(rt, ctx, kDestroy, {handle});
}

// func_088541F0(registry): seven registrations of the same shape. Each builds a string from a literal (func_08A69B3C) at a
// frame slot, a 0x5C-byte object (func_08A5BC20(0x5C, 4); func_08A54F3C(object, string, size)) wrapped by
// func_08A52AB0 into the handle at frame +0x38, destroys the string (func_08A69D68), names the handle
// (func_08854000(handle, literal)), enters it with func_08A7CE50(registry->+0's object, handle) and keeps the handle's word
// in a global (0x08CE2D08 down to 0x08CE2CF0 in steps of 4) before destroying the handle (func_08A5B9EC). The sizes are
// 0x38, 0x1B0, 0x60, 0x10, 0x38, 0x70 and 0x18.
void func_088541F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t registry = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t handle = frame.at(0x38u);
    const auto registration = [&](std::uint32_t name, std::uint32_t literal, std::uint32_t size, std::uint32_t name_literal,
                                  std::uint32_t global) {
        call_set(rt, ctx, 0x08A69B3Cu, {frame.at(name), literal});
        const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x5Cu, 4u});
        call_set(rt, ctx, 0x08A54F3Cu, {object, frame.at(name), size});
        put(rt, frame.at(name + 4u), object);
        call_set(rt, ctx, 0x08A52AB0u, {handle, frame.at(name + 4u)});
        call_set(rt, ctx, 0x08A69D68u, {frame.at(name)});
        call_set(rt, ctx, 0x08854000u, {handle, name_literal});
        const std::uint32_t owner = checked(rt, ctx, word(rt, registry), 0x08C9E0C8u);
        call_set(rt, ctx, 0x08A7CE50u, {owner, handle});
        put(rt, global, word(rt, handle));
        call_set(rt, ctx, kDestroy, {handle});
    };
    registration(0x30u, 0x08C9E0B0u, 0x38u, 0x08C88ED4u, 0x08CE2D08u);
    registration(0x28u, 0x08C9E0D0u, 0x1B0u, 0x08C889B8u, 0x08CE2D04u);
    registration(0x20u, 0x08C9E0E8u, 0x60u, 0x08C8888Cu, 0x08CE2D00u);
    registration(0x18u, 0x08C9E100u, 0x10u, 0x08C88850u, 0x08CE2CFCu);
    registration(0x10u, 0x08C9E114u, 0x38u, 0x08C8879Cu, 0x08CE2CF8u);
    registration(0x08u, 0x08C9E12Cu, 0x70u, 0x08C88640u, 0x08CE2CF4u);
    registration(0x00u, 0x08C9E13Cu, 0x18u, 0x08C885F8u, 0x08CE2CF0u);
}

// func_0890F1C0(out, owner, key) -> 0 or 1: func_08B0EC60(frame +0x60) fills a 0x3C-byte record that is copied to frame
// +0x18; a non-zero first word returns 0. func_089624EC(key) gives a pair {object +0, shared-pointer control block +4}
// (an empty one leaves both frame words +0x10 / +0x14 zero). Otherwise, under the lock at object +0x6C (func_08B34888 /
// func_08B34B24), func_08B2CB18(object + 8, record word +0x10, 0x80) gives a handle h; a 0x18-byte control block {vtable
// 0x08CC2F90, counts 1 / 1, h, object, shared block} is allocated (func_08B62344) and the shared block's use count goes up
// (net +1 after the temporaries are released) and func_08B8E380(frame +0x14, h, h) links it; frame +0x10 = h. out is
// assigned {frame +0x10, frame +0x14} like a shared pointer. When out's pointer is non-zero a closure {0x0890EF6C, out,
// pointer, record word +0x10} is registered with func_08AC0C38(owner, closure pointer, closure, 1) and func_08AC0B50() runs.
void func_0890F1C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t owner = ctx.gpr[5];
    const std::uint32_t key = ctx.gpr[6];
    GuestFrame frame(ctx, 0xD0u);
    call_set(rt, ctx, 0x08B0EC60u, {frame.at(0x60u)});
    copy_words16(rt, frame.at(0x18u), frame.at(0x60u), 0x30u);
    const std::uint32_t tail_second = word(rt, frame.at(0x98u));
    const std::uint32_t tail_first = word(rt, frame.at(0x90u));
    const std::uint32_t tail_third = word(rt, frame.at(0x94u));
    put(rt, frame.at(0x48u) + 8u, tail_second);
    put(rt, frame.at(0x48u), tail_first);
    put(rt, frame.at(0x48u) + 4u, tail_third);
    const std::uint32_t handle_word = word(rt, frame.at(0x28u));
    if (word(rt, frame.at(0x18u)) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t pair = call_set(rt, ctx, 0x089624ECu, {key});
    const std::uint32_t shared = word(rt, pair);
    std::uint32_t result_pointer;
    if (shared == 0u) {
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
        result_pointer = 0u;
    } else {
        const std::uint32_t lock = shared + 0x6Cu;
        call_set(rt, ctx, 0x08B34888u, {lock});
        const std::uint32_t handle = call_set(rt, ctx, 0x08B2CB18u, {shared + 8u, handle_word, 0x80u});
        call_set(rt, ctx, 0x08B34B24u, {lock});
        const std::uint32_t block = word(rt, pair + 4u);
        const std::uint32_t object = word(rt, pair);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(0x10u), handle);
        if (block != 0u) {
            count_up(rt, ctx, block + 4u);
            count_up(rt, ctx, block + 4u);
        }
        const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, control + 4u, 1u);
        put(rt, control, 0x08CC2F90u);
        put(rt, control + 8u, 1u);
        put(rt, control + 0xCu, handle);
        put(rt, control + 0x10u, object);
        put(rt, control + 0x14u, block);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(0x14u), control);
        if (block != 0u) release_shared(rt, ctx, block);
        if (word(rt, frame.at(0x14u)) == 0u) {
            const std::uint32_t inner_lock = object + 0x6Cu;
            call_set(rt, ctx, 0x08B34888u, {inner_lock});
            call_set(rt, ctx, 0x08B2CE7Cu, {object + 8u, handle});
            const std::uint32_t count = call_set(rt, ctx, 0x08B2D1A8u, {object + 8u});
            if (count == word(rt, object + 0x68u)) call_set(rt, ctx, 0x08B34CA0u, {inner_lock});
            call_set(rt, ctx, 0x08B34B24u, {inner_lock});
        }
        if (block != 0u) release_shared(rt, ctx, block);
        call_set(rt, ctx, 0x08B8E380u, {frame.at(0x14u), handle, handle});
        if (block != 0u) release_shared(rt, ctx, block);
        result_pointer = word(rt, frame.at(0x10u));
    }
    ctx.gpr[2] = result_pointer;
    std::uint32_t block = word(rt, frame.at(0x14u));
    const std::uint32_t old_block = word(rt, out + 4u);
    put(rt, out, ctx.gpr[2]);
    if (block != old_block) {
        if (block != 0u) count_up(rt, ctx, block + 4u);
        const std::uint32_t previous = word(rt, out + 4u);
        if (previous != 0u) release_shared(rt, ctx, previous);
        put(rt, out + 4u, block);
        block = word(rt, frame.at(0x14u));
    }
    if (block != 0u) release_shared(rt, ctx, block);
    ctx.gpr[2] = word(rt, out);
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(8u), ctx.gpr[2]);
    put(rt, frame.at(0u), 0x0890EF6Cu);
    put(rt, frame.at(0xCu), handle_word);
    put(rt, frame.at(4u), out);
    call_set(rt, ctx, 0x08AC0C38u, {owner, frame.at(8u), frame.at(0u), 1u});
    call_set(rt, ctx, 0x08AC0B50u, {});
    ctx.gpr[2] = 1u;
}

// func_0894106C(self, a1, w0, w1, mode, f12 = x, f13 = y, f14 = z, f15 = angle) -> 0: the object's frame setup. With
// s = self->+8 and b = self->+0xC, func_089545BC() runs; for mode 2 / 1 the offset f20 = b->+0 / -b->+0x70 is rotated by
// func_08B498AC(angle) into x and y. The vector {x, z, -y} with the words w0 / w1 is passed to the virtual slot 8 of the
// object at (self->+0)->+0x14 (when set); s +0x10 / +0x14 / +0x18 / +0x690 / +0x694 and the out cells +0x6FC.. are set and
// func_0893C3E4 / func_08954870 run. For the four records func_08955300(self, i): a position from the vector's
// transform (func_0893C780), the record's bytes +0xE9..+0xED / floats +0xBC / +0xD0 from the transform's fields
// (func_08954618 / func_08954670 / func_08954688); counts go to s +0x69D / +0x69E and bit 4 of s +0xC is cleared. A second pass
// sets each record's floats +0x54 / +0x58 / +0xCC / +0x10 / +0x14 / +0x18 / +0x1C / +0xC from b via func_0894E9B4 /
// func_0894E714 / func_0893D0F4 / func_0893D064. Then func_08945F6C(self, 1), the angle func_08B4A430 added to s +0x6FC,
// func_0893C3E4 again, s +0x18, func_08954870 and the copies into s +0x764.. / +0x770; unless the byte s +3 is 4,
// func_0895A004(*self, byte s +0).
void func_0894106C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t first_word = ctx.gpr[6];
    const std::uint32_t second_word = ctx.gpr[7];
    const std::uint32_t mode = ctx.gpr[8];
    float f21 = ctx.fpr[12];
    float f22 = ctx.fpr[13];
    const float f23 = ctx.fpr[14];
    const float f24 = ctx.fpr[15];
    GuestFrame frame(ctx, 0xB0u);
    const std::uint32_t entry = word(rt, self);
    const std::uint32_t s2 = word(rt, self + 8u);
    const std::uint32_t s3 = word(rt, self + 0xCu);
    call_setf(rt, ctx, 0x089545BCu, {frame.at(8u), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8]}, {f21, f22, f23, f24});
    float f20 = 0.0f;
    float negated = -f22;
    if (mode == 2u || mode == 1u) {
        f20 = mode == 2u ? float_at(rt, s3) : -float_at(rt, s3 + 0x70u);
        call_setf(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {f24});
        float f1 = float_at(rt, frame.at(0u));
        float f0 = float_at(rt, frame.at(4u));
        f1 = psp_mul(f20, f1);
        f0 = psp_mul(f20, f0);
        f21 = f21 + f1;
        f22 = f22 - f0;
        negated = -f22;
    }
    put_float(rt, frame.at(0xCu), f23);
    put_float(rt, frame.at(0x10u), negated);
    put(rt, frame.at(0x38u), first_word);
    put(rt, frame.at(0x3Cu), second_word);
    put_float(rt, frame.at(8u), f21);
    const std::uint32_t listener = word(rt, entry + 0x14u);
    if (listener != 0u) call_virtual_at(rt, ctx, listener, 8u, {listener, frame.at(8u)});
    const std::uint32_t low = word(rt, frame.at(0x38u));
    const std::uint32_t high = word(rt, frame.at(0x3Cu));
    f20 = float_at(rt, frame.at(0x14u));
    put_float(rt, s2 + 0x10u, f21);
    std::uint32_t kept_a = 0u;
    std::uint32_t kept_b = 0u;
    put(rt, frame.at(0x40u), s2 + 0x6FCu);
    put(rt, frame.at(0x54u), s2 + 0x1Cu);
    put(rt, s2 + 0x690u, low);
    put(rt, s2 + 0x694u, high);
    put(rt, frame.at(0x50u), s2 + 0x28u);
    put(rt, frame.at(0x4Cu), s2 + 0x34u);
    put_float(rt, s2 + 0x14u, f22);
    put(rt, frame.at(0x48u), s2 + 0x700u);
    put(rt, frame.at(0x44u), s2 + 0x704u);
    float f0 = float_at(rt, s3 + 0x5Cu);
    put_float(rt, s2 + 0x704u, f24);
    f0 = f20 + f0;
    put(rt, s2 + 0x6FCu, 0u);
    put_float(rt, s2 + 0x18u, f0);
    put(rt, s2 + 0x700u, 0u);
    call_set(rt, ctx, 0x0893C3E4u, {word(rt, frame.at(0x54u)), word(rt, frame.at(0x50u)), word(rt, frame.at(0x4Cu)),
                                    word(rt, frame.at(0x40u)), word(rt, frame.at(0x48u)), word(rt, frame.at(0x44u))});
    call_set(rt, ctx, 0x08954870u, {self});
    for (std::uint32_t index = 0u; index < 4u; ++index) {
        const std::uint32_t record = call_set(rt, ctx, 0x08955300u, {self, index});
        const std::uint32_t transform = call_set(rt, ctx, 0x0893C780u, {self, index});
        float f3 = float_at(rt, record + 4u);
        float f1 = float_at(rt, s2 + 0x14u);
        float f2 = float_at(rt, s2 + 0x18u);
        const float f4 = float_at(rt, record + 8u);
        f1 = f1 + f3;
        f0 = float_at(rt, s2 + 0x10u);
        f3 = float_at(rt, record);
        f2 = f2 + f4;
        f1 = -f1;
        f0 = f0 + f3;
        put_float(rt, transform + 4u, f2);
        put_float(rt, transform, f0);
        put_float(rt, transform + 8u, f1);
        put(rt, transform + 0x30u, word(rt, s2 + 0x690u));
        put(rt, transform + 0x34u, word(rt, s2 + 0x694u));
        const std::uint32_t object = word(rt, entry + 0x14u);
        if (object != 0u) call_virtual_at(rt, ctx, object, 8u, {object, transform});
        put_float(rt, record + 0xD0u, bits_to_float(0x3F800000u));
        if (byte_u(rt, transform + 0x2Cu) != 0u) {
            f0 = float_at(rt, record + 8u);
            put8(rt, record + 0xEDu, 0u);
            f0 = f20 + f0;
            put8(rt, record + 0xE9u, 0u);
            put_float(rt, record + 0xBCu, f0);
            put8(rt, record + 0xEAu, 0u);
            put8(rt, record + 0xEBu, 0u);
            put8(rt, record + 0xECu, 0u);
        } else {
            f0 = float_at(rt, transform + 0xCu);
            put_float(rt, record + 0xBCu, f0);
            const std::uint32_t kind = call_set(rt, ctx, 0x08954618u, {transform});
            put8(rt, record + 0xE9u, kind);
            put8(rt, record + 0xEAu, byte_u(rt, transform + 0x2Eu));
            put8(rt, record + 0xEBu, byte_u(rt, transform + 0x2Fu));
            const std::uint32_t bit = byte_u(rt, transform + 0x2Fu) & 1u;
            kept_b += bit;
            const std::uint32_t flagged = call_set(rt, ctx, 0x08954670u, {transform});
            if (flagged == 0u) {
                put8(rt, record + 0xEDu, 0u);
            } else {
                ++kept_a;
                put8(rt, record + 0xEDu, 1u);
            }
            const std::uint32_t reached = call_set(rt, ctx, 0x08954688u, {transform, byte_u(rt, record + 0xE9u)});
            put8(rt, record + 0xECu, reached != 0u ? 0u : 1u);
        }
    }
    const std::uint32_t flags = byte_u(rt, s2 + 0xCu);
    put8(rt, s2 + 0x69Du, kept_a);
    put8(rt, s2 + 0xCu, flags & ~0x10u);
    put8(rt, s2 + 0x69Eu, kept_b);
    const float half = bits_to_float(0x3F000000u);
    for (std::uint32_t index = 0u; index < 4u; ++index) {
        const std::uint32_t record = call_set(rt, ctx, 0x08955300u, {self, index});
        const std::uint32_t pair = index >> 1;
        const std::uint32_t inner = s3 + pair * 116u;
        float f1 = float_at(rt, s3 + pair * 4u + 0x13D0u);
        f1 = psp_mul(f1, half);
        f0 = float_at(rt, inner + 0x3A4u);
        put8(rt, record + 0x10Cu, 0u);
        f1 = f1 + f0;
        put_float(rt, record + 0x58u, f1);
        put_float(rt, record + 0x54u, f1);
        f0 = float_at(rt, inner + 0x370u);
        put_float(rt, record + 0xCCu, f0);
        f0 = call_setf(rt, ctx, 0x0894E9B4u, {s3, index}, {0.0f, 0.0f}).f0;
        put_float(rt, record + 0x10u, f0);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        const std::uint32_t shape = call_set(rt, ctx, 0x0894E714u, {});
        if (shape == 2u) {
            f0 = float_at(rt, record + 0x10u);
            put_float(rt, record + 0x18u, 0.0f);
            put_float(rt, record + 0x14u, f0);
        }
        f0 = call_setf(rt, ctx, 0x0893D0F4u, {s3, index}, {0.0f, 0.0f}).f0;
        put_float(rt, record + 0x1Cu, f0);
        f0 = call_setf(rt, ctx, 0x0893D064u, {s3, index}, {0.0f, 0.0f}).f0;
        put_float(rt, record + 0xCu, f0);
    }
    call_set(rt, ctx, 0x08945F6Cu, {self, 1u});
    f20 = float_at(rt, s2 + 0x708u);
    f0 = float_at(rt, s2 + 0x70Cu);
    put_float(rt, s2 + 0x6FCu, f20);
    put_float(rt, s2 + 0x700u, f0);
    const float f1 = float_at(rt, s3 + 0x60u);
    float f12 = float_at(rt, s3 + 0x64u);
    const float f13 = float_at(rt, s3 + 0x18u);
    f12 = f1 - f12;
    f0 = call_setf(rt, ctx, 0x08B4A430u, {}, {f12, f13}).f0;
    f20 = f20 + f0;
    put_float(rt, s2 + 0x6FCu, f20);
    call_set(rt, ctx, 0x0893C3E4u, {word(rt, frame.at(0x54u)), word(rt, frame.at(0x50u)), word(rt, frame.at(0x4Cu)),
                                    word(rt, frame.at(0x40u)), word(rt, frame.at(0x48u)), word(rt, frame.at(0x44u))});
    float g1 = float_at(rt, s3 + 0x5Cu);
    const float g2 = float_at(rt, s2 + 0x3Cu);
    f0 = float_at(rt, s2 + 0x48u);
    g1 = g1 / g2;
    f0 = f0 + g1;
    put_float(rt, s2 + 0x18u, f0);
    call_set(rt, ctx, 0x08954870u, {self});
    const std::uint32_t v0 = word(rt, s2 + 0x690u);
    const std::uint32_t v1 = word(rt, s2 + 0x694u);
    const std::uint32_t c0 = word(rt, s2 + 0x40u);
    const std::uint32_t c1 = word(rt, s2 + 0x44u);
    const std::uint32_t c2 = word(rt, s2 + 0x48u);
    const std::uint32_t kind = sext8(byte_u(rt, s2 + 3u));
    put(rt, s2 + 0x770u, v0);
    put(rt, s2 + 0x774u, v1);
    put(rt, s2 + 0x764u, c0);
    put(rt, s2 + 0x768u, c1);
    put(rt, s2 + 0x76Cu, c2);
    if (kind != 4u) call_set(rt, ctx, 0x0895A004u, {word(rt, self), byte_u(rt, s2)});
    ctx.gpr[2] = 0u;
    (void)kept_a;
}

// func_08948D04(self, input) -> float: a float formula over self's fields. t = input->+0 + func_08947A30(self + 0x270)
// (func_08949A08() runs first); a = ((self->+0x1400 - 0.4) * 0.4 + 0.4), b = (self->+0x1404 + +0x1408) * 0.5 - a,
// c = (self->+0x1350 + +0x1354) * 0.5, scaled by (d^2 / 36000 + 0.85, at least 1) when d = halfword +0x13E0 - 1050 is
// negative, and by (+0x141C / +0x13CC + 1) when byte +0x140F is 7. Two records p / q come from func_0894268C(self, 0 / 2, 0);
// func_08946C58(self, 0 / 2, f12 = x / y) and func_089467AC(p / q + 0x224, f12) give factors; a square-root-style
// func_08B49D7C is applied four times and the result is a product / quotient of those with sqrt(self->+0x68),
// sqrt(input->+4) and constants, three square roots, / 2.5 and * 0.8.
void func_08948D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t input = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    float f20 = float_at(rt, input);
    call_set(rt, ctx, 0x08949A08u, {});
    call_set(rt, ctx, 0x08947A30u, {self + 0x270u});
    const float f25 = f20 + ctx.fpr[0];
    const float point_four = bits_to_float(0x3ECCCCCDu);
    const float half = bits_to_float(0x3F000000u);
    const float one = bits_to_float(0x3F800000u);
    float f2 = float_at(rt, self + 0x1400u);
    float f1 = float_at(rt, self + 0x1408u);
    f2 = f2 - point_four;
    float f3 = float_at(rt, self + 0x1404u);
    const std::uint32_t lifted = sext16(half_u(rt, self + 0x13E0u)) - 0x41Au;
    f3 = f3 + f1;
    f2 = psp_mul(f2, point_four);
    f3 = psp_mul(f3, half);
    f2 = f2 + point_four;
    const float f7 = static_cast<float>(signed_of(lifted));
    float f5 = float_at(rt, self + 0x1354u);
    float f4 = float_at(rt, self + 0x1350u);
    f3 = f3 - f2;
    f4 = f4 + f5;
    float f28 = psp_mul(f4, half);
    const float f30 = f3 + one;
    if (f7 < 0.0f) {
        float f0 = psp_mul(f7, f7);
        f0 = f0 / bits_to_float(0x480D0400u);
        f0 = f0 + bits_to_float(0x3F59999Au);
        if (f0 < one) f0 = one;
        f28 = psp_mul(f28, f0);
    }
    if (byte_u(rt, self + 0x140Fu) == 7u) {
        float f0 = float_at(rt, self + 0x141Cu);
        f1 = float_at(rt, self + 0x13CCu);
        f0 = f0 / f1;
        f0 = f0 + one;
        f28 = psp_mul(f28, f0);
    }
    call_set(rt, ctx, 0x0894268Cu, {self, 0u, 0u});
    const std::uint32_t first = ctx.gpr[2];
    const std::uint32_t second = call_set(rt, ctx, 0x0894268Cu, {self, 2u, 0u});
    float f0 = float_at(rt, self + 0x1404u);
    const float scale = bits_to_float(0x451C4002u);
    float f22 = float_at(rt, self + 0x13D0u);
    f0 = psp_mul(f0, scale);
    f1 = float_at(rt, self + 0x1408u);
    float f21 = float_at(rt, self + 0x13D4u);
    f1 = psp_mul(f1, scale);
    f22 = f22 + f0;
    f3 = float_at(rt, first + 8u);
    f4 = float_at(rt, second + 8u);
    f21 = f21 + f1;
    f22 = psp_mul(f22, half);
    f1 = float_at(rt, self + 0x3A4u);
    f2 = float_at(rt, self + 0x24u);
    f0 = float_at(rt, self + 0x20u);
    f22 = f22 + f1;
    f2 = psp_mul(f3, f2);
    f0 = psp_mul(f4, f0);
    f21 = psp_mul(f21, half);
    f1 = float_at(rt, self + 0x418u);
    f2 = f2 + f0;
    f21 = f21 + f1;
    f0 = float_at(rt, self + 0x1350u);
    f1 = float_at(rt, self + 0x1354u);
    const float f26 = psp_mul(f3, f0);
    const float factor = bits_to_float(0x3F308D3Du);
    const float f27 = psp_mul(f4, f1);
    const float f29 = psp_mul(f2, factor);
    f20 = call_setf(rt, ctx, 0x08946C58u, {self, 0u}, {f22}).f0;
    float f23 = call_setf(rt, ctx, 0x08946C58u, {self, 2u}, {f21}).f0;
    f20 = call_setf(rt, ctx, 0x089467ACu, {first + 0x224u}, {f20}).f0;
    f0 = call_setf(rt, ctx, 0x089467ACu, {second + 0x224u}, {f23}).f0;
    f0 = psp_mul(f27, f0);
    f20 = psp_mul(f26, f20);
    const std::uint32_t mode = byte_u(rt, self + 0x270u);
    f21 = psp_mul(f21, f0);
    f22 = psp_mul(f22, f20);
    f21 = f21 + f21;
    f22 = f22 + f22;
    const float c = bits_to_float(0x40FAE148u);
    float g1;
    float g3;
    if (mode == 0u) {
        g1 = psp_mul(f25, c);
        g3 = 0.0f;
    } else if (mode == 1u) {
        g3 = psp_mul(f25, c);
        g1 = 0.0f;
    } else {
        g1 = psp_mul(f25, half);
        g1 = psp_mul(g1, c);
        g3 = g1;
    }
    g3 = psp_mul(g3, g3);
    f2 = psp_mul(f22, f22);
    const float zero = 0.0f;
    g1 = psp_mul(g1, g1);
    f0 = psp_mul(f21, f21);
    float f12 = f2 - g3;
    f23 = f0 - g1;
    if (f12 < zero) f12 = zero;
    if (f23 < zero) f23 = zero;
    f20 = call_setf(rt, ctx, 0x08B49D7Cu, {}, {f12}).f0;
    f0 = call_setf(rt, ctx, 0x08B49D7Cu, {}, {f23}).f0;
    f2 = f20 / f22;
    const float tenth = bits_to_float(0x3DCCCCCDu);
    f1 = tenth;
    f0 = f0 / f21;
    if (f2 < f1) f2 = f1;
    if (f0 < f1) f0 = f1;
    f1 = psp_mul(f0, f27);
    f20 = psp_mul(f2, f26);
    f20 = f20 + f1;
    f20 = psp_mul(f20, half);
    f0 = call_setf(rt, ctx, 0x08B49D7Cu, {}, {bits_to_float(0x3F866666u)}).f0;
    f12 = psp_mul(f0, bits_to_float(0x3F8D1EB7u));
    f0 = call_setf(rt, ctx, 0x08B49D7Cu, {}, {f12}).f0;
    f0 = call_setf(rt, ctx, 0x08B49D7Cu, {}, {f0}).f0;
    f2 = one;
    f0 = f0 - f2;
    f3 = float_at(rt, self + 0x68u);
    f4 = float_at(rt, input + 4u);
    f1 = bits_to_float(0x41E80000u);
    f0 = psp_mul(f0, f1);
    const float f5b = f29 - f2;
    f4 = std::sqrt(f4);
    f1 = std::sqrt(f3);
    f0 = psp_mul(f0, f5b);
    f0 = f0 + f2;
    f20 = psp_mul(f20, f0);
    f0 = bits_to_float(0x40200000u);
    f20 = psp_mul(f20, f20);
    f20 = psp_mul(f25, f20);
    f20 = psp_mul(f25, f20);
    f20 = psp_mul(f20, f4);
    f3 = psp_mul(f3, f1);
    f20 = f20 / f3;
    f20 = psp_mul(f30, f20);
    f20 = psp_mul(f28, f20);
    f20 = std::sqrt(f20);
    f20 = std::sqrt(f20);
    f20 = std::sqrt(f20);
    f20 = f20 / f0;
    f0 = bits_to_float(0x3F4CCCCDu);
    ctx.fpr[0] = psp_mul(f20, f0);
}

// func_08963418(self, source): builds two {pointer, shared-pointer control block} pairs at self +0/+4 and +8/+0xC from the
// two words source->+0 / source->+4 (both pairs start as 0). A non-null source->+0: func_08B2B4D8(0x80, it) is wrapped by
// func_08BE43E4 (deleter func_08B35254) into a frame pair, a 0xA0-byte object is allocated (func_08B62344) and built
// (func_08BE45C4), a 0x10-byte control block {vtable 0x08CC6928, counts 1 / 1, object} is allocated and func_08B8E380 links
// it; the frame pair's block is released, self->+0 takes the object and self->+4 the control block (use count up, old block
// released). A non-null source->+4 does the same with func_08B59AC8 / func_08BE43E4 (0x08B59ADC) / func_08BE449C into
// self +8 / +0xC. The temporaries' blocks are released at the end.
void func_08963418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t first = word(rt, source);
    const std::uint32_t second = word(rt, source + 4u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    // The shared-pointer assignment of `block` to the slot at `slot`: nothing when it is the same block.
    const auto assign_block = [&](std::uint32_t slot, std::uint32_t block) {
        if (block != 0u) count_up(rt, ctx, block + 4u);
        const std::uint32_t previous = word(rt, slot);
        if (previous != 0u) release_shared(rt, ctx, previous);
        put(rt, slot, block);
    };
    if (first != 0u) {
        const std::uint32_t wrapped = call_set(rt, ctx, 0x08B2B4D8u, {0x80u, first});
        call_set(rt, ctx, 0x08BE43E4u, {frame.at(0u), wrapped, 0x08B35254u});
        const std::uint32_t object = call_set(rt, ctx, 0x08B62344u, {0xA0u});
        call_set(rt, ctx, 0x08BE45C4u, {object, frame.at(0u), first, 0u});
        put(rt, frame.at(0x18u), object);
        const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, control + 4u, 1u);
        put(rt, control + 0xCu, object);
        put(rt, control, 0x08CC6928u);
        put(rt, control + 8u, 1u);
        put(rt, frame.at(0x1Cu), control);
        call_set(rt, ctx, 0x08B8E380u, {frame.at(0x1Cu), object, object, 1u});
        const std::uint32_t temporary = word(rt, frame.at(4u));
        if (temporary != 0u) release_shared(rt, ctx, temporary);
        ctx.gpr[2] = word(rt, frame.at(0x18u));
        std::uint32_t block = word(rt, frame.at(0x1Cu));
        const std::uint32_t old_block = word(rt, self + 4u);
        put(rt, self, ctx.gpr[2]);
        if (block != old_block) {
            assign_block(self + 4u, block);
            block = word(rt, frame.at(0x1Cu));
        }
        if (block != 0u) release_shared(rt, ctx, block);
    }
    if (second == 0u) return;
    const std::uint32_t length = call_set(rt, ctx, 0x08B59AC8u, {second});
    call_set(rt, ctx, 0x08BE43E4u, {frame.at(8u), length, 0x08B59ADCu});
    call_set(rt, ctx, 0x08BE449Cu, {frame.at(0x10u), frame.at(8u), second, 0u});
    ctx.gpr[2] = word(rt, frame.at(0x10u));
    const std::uint32_t old_block = word(rt, self + 0xCu);
    std::uint32_t block = word(rt, frame.at(0x14u));
    put(rt, self + 8u, ctx.gpr[2]);
    if (block != old_block) {
        assign_block(self + 0xCu, block);
        block = word(rt, frame.at(0x14u));
    }
    if (block != 0u) release_shared(rt, ctx, block);
    block = word(rt, frame.at(0xCu));
    if (block != 0u) release_shared(rt, ctx, block);
}

// func_0897BC08(self): push_back(true) on the bit vector at self + 0x74 {begin word pointer +0, begin offset +4, end word
// pointer +8 (self + 0x7C), end offset +0xC (self + 0x80), capacity word pointer +0x10}, after func_0897BB18(self,
// func_089D5B30()). With room the bit at the end iterator is set and the iterator advances; full, a block of 2 x size + 31
// bits (63 when empty, rounded to words; func_08A5BC20(bytes, 4)) takes the bits copied one by one, the new bit and the
// tail, the old block is freed (func_08A5BC54) and the members updated. Then, while the last bit of the vector is set:
// func_0897B6E4(), func_0897B800(self) and, by byte +0x88, func_08979C60 / func_08977318 and func_0897BB68(self), then
// func_08B1A844(). When it is clear the end iterator steps back, func_0897BB18 runs again and, for an empty vector,
// func_08978574(self) decides on the tail jump to func_0897851C(self).
void func_0897BC08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t vec = self + 0x74u;
    GuestFrame frame(ctx, 0x20u);
    const auto notify = [&] {
        const std::uint32_t value = call_set(rt, ctx, 0x089D5B30u, {});
        call_set(rt, ctx, 0x0897BB18u, {self, value});
    };
    notify();
    const std::uint32_t old_end = word(rt, vec + 8u);
    if (old_end != word(rt, vec + 0x10u)) {
        const std::uint32_t offset = word(rt, self + 0x80u);
        const std::uint32_t pointer = word(rt, self + 0x7Cu);
        put(rt, self + 0x80u, offset + 1u);
        if (offset + 1u == 0x20u) {
            put(rt, self + 0x80u, 0u);
            put(rt, self + 0x7Cu, pointer + 4u);
        }
        const std::uint32_t current = word(rt, pointer);
        put(rt, pointer, (1u << (offset & 31u)) | current);
    } else {
        const std::uint32_t end_pointer = word(rt, self + 0x7Cu);
        const std::uint32_t begin_pointer = word(rt, self + 0x74u);
        const std::uint32_t end_offset = word(rt, self + 0x80u);
        const std::uint32_t begin_offset = word(rt, vec + 4u);
        const std::uint32_t total = end_offset + ((end_pointer - begin_pointer) << 3);
        const std::uint32_t old_offset = word(rt, vec + 0xCu);
        const std::uint32_t wanted = total == begin_offset ? 0x3Fu : ((total - begin_offset) << 1) + 0x1Fu;
        const std::uint32_t bytes = (wanted >> 5) << 2;
        const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const std::uint32_t begin = word(rt, vec);
        const std::uint32_t source_offset0 = word(rt, vec + 4u);
        const std::uint32_t count = old_offset + ((old_end - begin) << 3) - source_offset0;
        std::uint32_t source = begin;
        std::uint32_t source_offset = source_offset0;
        std::uint32_t destination = block;
        std::uint32_t destination_offset = 0u;
        std::uint32_t current = word(rt, block);
        std::uint32_t next_offset = 1u;
        if (signed_of(count) > 0) {
            for (std::uint32_t done = 0u; done != count;) {
                const std::uint32_t source_word = word(rt, source);
                const bool set = ((1u << (source_offset & 31u)) & source_word) != 0u;
                const std::uint32_t mask = 1u << (destination_offset & 31u);
                current = set ? (mask | current) : (current & ~mask);
                put(rt, destination, current);
                ++source_offset;
                ++done;
                std::uint32_t step = destination_offset + 1u;
                next_offset = destination_offset + 2u;
                if (source_offset == 0x20u) {
                    source += 4u;
                    source_offset = 0u;
                }
                if (step == 0x20u) {
                    destination += 4u;
                    current = word(rt, destination);
                    step = 0u;
                    next_offset = 1u;
                }
                destination_offset = step;
            }
        }
        std::uint32_t new_pointer = destination;
        if (next_offset == 0x20u) {
            new_pointer = destination + 4u;
            next_offset = 0u;
        }
        put(rt, destination, (1u << (destination_offset & 31u)) | current);
        std::uint32_t tail_offset = next_offset;
        const std::uint32_t tail = word(rt, vec + 0xCu) + ((word(rt, vec + 8u) - old_end) << 3) - old_offset;
        std::uint32_t tail_pointer = new_pointer;
        if (signed_of(tail) > 0) {
            std::uint32_t read = old_end;
            std::uint32_t read_offset = old_offset;
            for (std::uint32_t done = 0u; done != tail;) {
                const std::uint32_t read_word = word(rt, read);
                const bool set = ((1u << (read_offset & 31u)) & read_word) != 0u;
                const std::uint32_t mask = 1u << (tail_offset & 31u);
                const std::uint32_t target = word(rt, tail_pointer);
                put(rt, tail_pointer, set ? (mask | target) : (target & ~mask));
                ++read_offset;
                ++done;
                ++tail_offset;
                if (read_offset == 0x20u) {
                    read += 4u;
                    read_offset = 0u;
                }
                if (tail_offset == 0x20u) {
                    tail_pointer += 4u;
                    tail_offset = 0u;
                }
            }
        }
        const std::uint32_t old_block = word(rt, vec);
        put(rt, vec + 0xCu, tail_offset);
        put(rt, vec + 8u, tail_pointer);
        if (old_block != 0u) call_set(rt, ctx, 0x08A5BC54u, {old_block, (word(rt, vec + 0x10u) - old_block) & ~3u, 4u});
        put(rt, vec + 0x10u, block + bytes);
        put(rt, vec, block);
        put(rt, vec + 4u, 0u);
    }
    std::uint32_t end_pointer;
    for (;;) {
        const std::uint32_t end_offset = word(rt, vec + 0xCu);
        end_pointer = word(rt, vec + 8u);
        if (!bit_before_end(rt, end_pointer, end_offset)) break;
        call_set(rt, ctx, 0x0897B6E4u, {self});
        call_set(rt, ctx, 0x0897B800u, {self});
        std::uint32_t flag = byte_u(rt, self + 0x88u);
        if (flag == 0u) {
            call_set(rt, ctx, 0x08979C60u, {self});
            call_set(rt, ctx, 0x08977318u, {self});
            flag = byte_u(rt, self + 0x88u);
        }
        if (flag != 0u) call_set(rt, ctx, 0x0897BB68u, {self});
        call_set(rt, ctx, 0x08B1A844u, {});
    }
    const std::uint32_t steps = word(rt, vec + 0xCu) - 1u;
    put(rt, vec + 0xCu, steps);
    if (steps == 0xFFFFFFFFu) {
        put(rt, vec + 0xCu, 0x1Fu);
        put(rt, vec + 8u, end_pointer - 4u);
    }
    notify();
    const std::uint32_t end_now = word(rt, vec + 8u);
    ctx.gpr[2] = word(rt, vec);
    if (ctx.gpr[2] != end_now) return;
    if (word(rt, vec + 4u) != word(rt, vec + 0xCu)) return;
    const std::uint32_t verdict = call_set(rt, ctx, 0x08978574u, {self});
    if (signed_of(verdict) <= 0) return;
    tail_call(ctx, 0x0897851Cu, {self});
}

// func_08A13004(self): under the lock at self + 0x10 (func_08B34888; the unlock func_08B34B24 is the tail call). Nothing
// when byte +0x1F4 is 0, or when byte +0x782 is set and byte +0x1F7 is 0. Two five-word records sit at +0x1CC and +0x1E0
// (the second's first word is the one the comparisons use), a third at +0x78..+0x88 (+0x8C..+0x9C is its previous copy).
// With byte +0x1F7 set and func_08ACCC20(self + 0x240) == 0 the pair +0x1C0 / +0x1C4 is cleared. When both are zero:
// +0x84 / +0x98 = 0, func_08A128EC / func_08A128FC reset the records, func_08ACCFF8(self + 0x240, 0, rec->+0x1E0, 0) finds
// an entry (none: done) that func_08A12B60 and the copy +0x78..+0x88 take (byte +0x1F8 cleared unless byte +0x18D, byte
// +0x781 = old +0x1F7, +0x1F7 = 0). Otherwise the records are saved in the frame, and with byte +0x18D set
// func_08ACD284(self + 0x240, +0x784) minus +0x80 decides: below -6006 the saved records are written back, from 3004 up
// the records are re-synchronised (func_08A129EC / func_08A128FC), in between nothing. The previous copy +0x8C..+0x9C is
// taken, func_08ACCFF8 looks up again and refreshes +0x78..+0x88, and while +0x84 < +0x1E0 the saved records come back
// (byte +0x1FB clear) or the synchronising loop runs. The end sets +0x1C0 = +0x84, +0x1C4 = 0, byte +0x1F5 = 1 and,
// when byte +0x1FA is 0 and func_08ACCE04(self + 0x240) is not 0, the bytes +0x780 / +0x1FB / +0x1FA = 1.
void func_08A13004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t lock = self + 0x10u;
    GuestFrame frame(ctx, 0x50u);
    call_set(rt, ctx, 0x08B34888u, {lock});
    std::uint32_t guard = byte_u(rt, self + 0x782u);
    const std::uint32_t pending = byte_u(rt, self + 0x1F7u);
    const std::uint32_t active = byte_u(rt, self + 0x1F4u);
    ctx.gpr[2] = active;
    const auto unlock = [&] { tail_call(ctx, 0x08B34B24u, {lock}); };
    if (active == 0u) return unlock();
    if (pending != 0u) guard = 0u;
    if (guard != 0u) return unlock();
    const std::uint32_t table = self + 0x240u;
    const std::uint32_t first = self + 0x1CCu;
    const std::uint32_t second = self + 0x1E0u;
    if (pending != 0u) {
        if (call_set(rt, ctx, 0x08ACCC20u, {table}) == 0u) {
            put(rt, self + 0x1C0u, 0u);
            put(rt, self + 0x1C4u, 0u);
        }
    }
    // The end: +0x1C0 = +0x84, +0x1C4 = 0, byte +0x1F5 = 1, and the flags when the table accepts.
    const auto finish = [&] {
        ctx.gpr[2] = word(rt, self + 0x84u);
        const std::uint32_t done = byte_u(rt, self + 0x1FAu);
        put(rt, self + 0x1C0u, ctx.gpr[2]);
        put(rt, self + 0x1C4u, 0u);
        put8(rt, self + 0x1F5u, 1u);
        if (done != 0u) return unlock();
        if (call_set(rt, ctx, 0x08ACCE04u, {table}) == 0u) return unlock();
        put8(rt, self + 0x780u, 1u);
        put8(rt, self + 0x1FBu, 1u);
        put8(rt, self + 0x1FAu, 1u);
        unlock();
    };
    if ((word(rt, self + 0x1C0u) | word(rt, self + 0x1C4u)) == 0u) {
        put(rt, self + 0x84u, 0u);
        put(rt, self + 0x98u, 0u);
        call_set(rt, ctx, 0x08A128ECu, {first});
        call_set(rt, ctx, 0x08A128ECu, {second});
        call_set(rt, ctx, 0x08A128FCu, {second});
        const std::uint32_t entry = call_set(rt, ctx, 0x08ACCFF8u, {table, 0u, word(rt, self + 0x1E0u), 0u});
        if (entry == 0u) return unlock();
        call_set(rt, ctx, 0x08A12B60u, {self});
        const std::uint32_t w4 = word(rt, entry + 0x10u);
        const std::uint32_t w0 = word(rt, entry);
        const std::uint32_t w1 = word(rt, entry + 4u);
        const std::uint32_t w2 = word(rt, entry + 8u);
        const std::uint32_t w3 = word(rt, entry + 0xCu);
        const std::uint32_t kept = byte_u(rt, self + 0x18Du);
        put(rt, self + 0x78u, w0);
        put(rt, self + 0x7Cu, w1);
        put(rt, self + 0x80u, w2);
        put(rt, self + 0x84u, w3);
        put(rt, self + 0x88u, w4);
        if (kept == 0u) put8(rt, self + 0x1F8u, 0u);
        put8(rt, self + 0x781u, pending);
        put8(rt, self + 0x1F7u, 0u);
        return finish();
    }
    // The saved records.
    constexpr std::uint32_t kSaved[10] = {0x1CCu, 0x1D0u, 0x1D4u, 0x1D8u, 0x1DCu, 0x1E0u, 0x1E4u, 0x1E8u, 0x1ECu, 0x1F0u};
    for (std::uint32_t index = 0u; index < 10u; ++index) put(rt, frame.at(index * 4u), word(rt, self + kSaved[index]));
    // Writes the saved records back.
    const auto restore = [&] {
        for (std::uint32_t index = 0u; index < 10u; ++index) put(rt, self + kSaved[index], word(rt, frame.at(index * 4u)));
    };
    // The synchronising loop over the two records.
    const auto synchronise = [&] {
        while (call_set(rt, ctx, 0x08A129ECu, {first, second}) == 0u) call_set(rt, ctx, 0x08A128FCu, {first});
        call_set(rt, ctx, 0x08A128FCu, {second});
    };
    call_set(rt, ctx, 0x08A128FCu, {first});
    if (call_set(rt, ctx, 0x08A129ECu, {first, second}) != 0u) call_set(rt, ctx, 0x08A128FCu, {second});
    if (byte_u(rt, self + 0x18Du) != 0u) {
        const std::uint32_t reading = call_set(rt, ctx, 0x08ACD284u, {table, word(rt, self + 0x784u)});
        const std::int32_t difference = signed_of(reading - word(rt, self + 0x80u));
        if (difference < -0x1776) {
            restore();
        } else if (difference >= 0xBBC) {
            synchronise();
        }
    }
    const std::uint32_t copy_a = word(rt, self + 0x78u);
    const std::uint32_t copy_b = word(rt, self + 0x7Cu);
    const std::uint32_t copy_c = word(rt, self + 0x84u);
    const std::uint32_t copy_d = word(rt, self + 0x88u);
    const std::uint32_t key = word(rt, self + 0x1E0u);
    const std::uint32_t copy_e = word(rt, self + 0x80u);
    put(rt, self + 0x8Cu, copy_a);
    put(rt, self + 0x90u, copy_b);
    put(rt, self + 0x94u, copy_e);
    put(rt, self + 0x98u, copy_c);
    put(rt, self + 0x9Cu, copy_d);
    const std::uint32_t entry = call_set(rt, ctx, 0x08ACCFF8u, {table, 0u, key, 0u});
    if (entry != 0u) {
        const std::uint32_t w2 = word(rt, entry + 0x10u);
        const std::uint32_t w1 = word(rt, entry + 4u);
        const std::uint32_t w3 = word(rt, entry + 8u);
        const std::uint32_t w0 = word(rt, entry);
        const std::uint32_t w4 = word(rt, entry + 0xCu);
        put(rt, self + 0x7Cu, w1);
        put(rt, self + 0x78u, w0);
        put(rt, self + 0x80u, w3);
        put(rt, self + 0x84u, w4);
        put(rt, self + 0x88u, w2);
    }
    const std::uint32_t limit = word(rt, self + 0x84u);
    const std::uint32_t current = word(rt, self + 0x1E0u);
    if (limit < current) {
        bool again;
        if (byte_u(rt, self + 0x1FBu) == 0u) {
            restore();
            again = word(rt, frame.at(0x14u)) < limit;
        } else {
            again = current < limit;
        }
        if (again) {
            do {
                synchronise();
            } while (word(rt, self + 0x1E0u) < word(rt, self + 0x84u));
        }
    }
    call_set(rt, ctx, 0x08B2DBE0u, {});
    finish();
}

// func_08A517B4(out, matrix, index) -> out: three rotation angles taken from a 4x4 float matrix. The 24-byte table entry
// `index` at 0x08C8E910 + 24 * index holds three output slots (bytes +0..+2) and seven signed matrix-element selectors
// {sign '-' = 0x2D, row, column} at +3, +6, ..+0x15. The first selector (clamped to [-1, 1], through the soft-float helpers
// func_08B70F28 float->double, func_08B666E8, func_08B71EC8 double->float, func_08B662C4) gives angle f23 and a sine-like
// factor f2; when |f2| is above 1e-6 the angles f22 (func_08B66FBC of two scaled elements) and f20 (the same chain over the
// next selectors, mirrored through pi / reduced by 2 pi with func_08B712B0 / func_08B71A90 when out of range) are computed,
// else f22 is func_08B66FBC of two other selectors and f20 = 0. out = {0, 0, 0, 1.0} with f20 / f23 / f22 stored at the
// slots out[b0] / out[b1] / out[b2].
void func_08A517B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t matrix = ctx.gpr[5];
    const std::uint32_t index = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t entry = (index << 5) - (index << 3) + 0x08C8E910u;
    // The matrix element a selector names, negated when its sign byte is '-'.
    const auto element = [&](std::uint32_t selector) {
        const std::uint32_t sign = sext8(byte_u(rt, selector));
        const std::uint32_t row = byte_u(rt, selector + 1u);
        const std::uint32_t column = byte_u(rt, selector + 2u);
        const float value = float_at(rt, matrix + (((row << 2) + column) << 2));
        return sign == 0x2Du ? -value : value;
    };
    // v0:v1 = the double of `value` clamped to [-1, 1] (exactly 1.0 from 1.0 up, without a conversion).
    const auto clamped_double = [&](float value) {
        if (value < -1.0f) {
            call_setf(rt, ctx, 0x08B70F28u, {}, {-1.0f});
        } else if (value < 1.0f) {
            call_setf(rt, ctx, 0x08B70F28u, {}, {value});
        } else {
            ctx.gpr[2] = 0u;
            ctx.gpr[3] = 0x3FF00000u;
        }
    };
    // f = the float of func_08B666E8(v0:v1).
    const auto angle_of = [&]() {
        call_set(rt, ctx, 0x08B666E8u, {ctx.gpr[2], ctx.gpr[3]});
        return call_setf(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]}, {}).f0;
    };
    clamped_double(element(entry + 3u));
    const float f23 = angle_of();
    float f2 = call_setf(rt, ctx, 0x08B662C4u, {}, {f23}).f0;
    if (f2 < -1.0f) {
        f2 = -1.0f;
    } else if (!(f2 < 1.0f)) {
        f2 = 1.0f;
    }
    float f20;
    float f22;
    if (bits_to_float(0x358637BDu) < std::fabs(f2)) {
        f20 = 1.0f / f2;
        const float first = element(entry + 6u);
        const float f12 = psp_mul(first, f20);
        const float second = element(entry + 9u);
        f22 = call_setf(rt, ctx, 0x08B66FBCu, {}, {f12, psp_mul(second, f20)}).f0;
        const float third = element(entry + 0xCu);
        const float scaled = psp_mul(third, f20);
        const float fourth = element(entry + 0xFu);
        const float f21 = psp_mul(fourth, f20);
        clamped_double(scaled);
        f20 = angle_of();
        if (f21 < 0.0f) {
            call_setf(rt, ctx, 0x08B70F28u, {}, {f20});
            call_set(rt, ctx, 0x08B712B0u, {0x54442D18u, 0x400921FBu, ctx.gpr[2], ctx.gpr[3]});
            f20 = call_setf(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]}, {}).f0;
        }
        call_setf(rt, ctx, 0x08B70F28u, {}, {f20});
        const std::uint32_t low = ctx.gpr[2];
        const std::uint32_t high = ctx.gpr[3];
        const std::uint32_t order = call_set(rt, ctx, 0x08B71A90u, {low, high, 0x54442D18u, 0x400921FBu});
        if (signed_of(order) > 0) {
            call_set(rt, ctx, 0x08B712B0u, {low, high, 0x54442D18u, 0x401921FBu});
            f20 = call_setf(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]}, {}).f0;
        }
    } else {
        const float f12 = element(entry + 0x12u);
        const float f13 = element(entry + 0x15u);
        f22 = call_setf(rt, ctx, 0x08B66FBCu, {}, {f12, f13}).f0;
        f20 = 0.0f;
    }
    put_float(rt, out + 0xCu, bits_to_float(0x3F800000u));
    ctx.gpr[2] = out;
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put_float(rt, out + (byte_u(rt, entry) << 2), f20);
    put_float(rt, out + (byte_u(rt, entry + 1u) << 2), f23);
    put_float(rt, out + (byte_u(rt, entry + 2u) << 2), f22);
}

// func_08B90024(self, other) -> self: the libstdc++ vector::operator= for 16-byte elements {word +0, shared-pointer control
// block +4, word +8, shared-pointer control block +0xC}. Nothing for self == other. When other's size exceeds self's capacity
// a block of that size (func_08B35DA0) takes copies of other's elements (func_08B8FFA8), the old range is destroyed
// (func_08B8FE44) and freed (func_08B35254) and begin / capacity are replaced. Otherwise the elements are assigned in place
// (words, then each block with its use count up and the old one released): over other's whole size, destroying the surplus
// (func_08B8F680) when self was larger; over self's size, with func_08B8FFA8 copy-constructing the rest at the end, when it
// was smaller. The end becomes begin + other's size; returns self.
void func_08B90024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t self_begin = word(rt, self);
    const std::uint32_t other_end = word(rt, other + 4u);
    const std::uint32_t other_begin = word(rt, other);
    const std::uint32_t count = static_cast<std::uint32_t>(signed_of(other_end - other_begin) >> 4);
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - self_begin) >> 4);
    // Assigns the control block `block` to the slot (use count up, old block released), nothing when it is the same one.
    const auto assign_block = [&](std::uint32_t slot, std::uint32_t old_block, std::uint32_t block) {
        if (block == old_block) return;
        if (block != 0u) count_up(rt, ctx, block + 4u);
        const std::uint32_t previous = word(rt, slot);
        if (previous != 0u) release_shared(rt, ctx, previous);
        put(rt, slot, block);
    };
    // Assigns one element in place: word, block, word, block.
    const auto assign_element = [&](std::uint32_t destination, std::uint32_t source) {
        const std::uint32_t first = word(rt, source);
        const std::uint32_t first_old = word(rt, destination + 4u);
        put(rt, destination, first);
        assign_block(destination + 4u, first_old, word(rt, source + 4u));
        const std::uint32_t second = word(rt, source + 8u);
        const std::uint32_t second_old = word(rt, destination + 0xCu);
        put(rt, destination + 8u, second);
        assign_block(destination + 0xCu, second_old, word(rt, source + 0xCu));
    };
    std::uint32_t bytes;
    if (capacity < count) {
        std::uint32_t block_bytes = 0u;
        std::uint32_t block = 0u;
        if (count != 0u) {
            block_bytes = count << 4;
            block = call_set(rt, ctx, 0x08B35DA0u, {block_bytes});
        }
        call_set(rt, ctx, 0x08B8FFA8u, {other_begin, other_end, block, frame.at(0u)});
        call_set(rt, ctx, 0x08B8FE44u, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        ctx.gpr[2] = block + block_bytes;
        if (word(rt, self) != 0u) {
            call_set(rt, ctx, 0x08B35254u, {word(rt, self)});
            ctx.gpr[2] = block + block_bytes;
        }
        put(rt, self + 8u, block + block_bytes);
        put(rt, self, block);
        bytes = block_bytes;
    } else {
        const std::uint32_t self_end = word(rt, self + 4u);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(self_end - self_begin) >> 4);
        bytes = count << 4;
        if (!(size < count)) {
            std::uint32_t destination = self_begin;
            if (signed_of(count) > 0) {
                std::uint32_t source = other_begin;
                for (std::uint32_t index = 0u; index != count; ++index) {
                    assign_element(destination, source);
                    source += 0x10u;
                    destination += 0x10u;
                }
            }
            call_set(rt, ctx, 0x08B8F680u, {destination, word(rt, self + 4u), frame.at(2u)});
        } else {
            std::uint32_t destination = self_begin;
            std::uint32_t source = other_begin;
            std::uint32_t copy_begin = other_begin;
            std::uint32_t copy_end = other_end;
            if (signed_of(size) > 0) {
                for (std::uint32_t index = 0u; index != size; ++index) {
                    assign_element(destination, source);
                    source += 0x10u;
                    destination += 0x10u;
                }
                copy_begin = word(rt, other);
                copy_end = word(rt, other + 4u);
            }
            const std::uint32_t old_bytes = (word(rt, self + 4u) - word(rt, self)) & ~0xFu;
            call_set(rt, ctx, 0x08B8FFA8u, {copy_begin + old_bytes, copy_end, word(rt, self + 4u), frame.at(1u)});
        }
    }
    put(rt, self + 4u, word(rt, self) + bytes);
    ctx.gpr[2] = self;
}

// func_08BE476C(out, pair, arg, word) -> out: pair is {object +0, shared-pointer control block +4}. A non-empty pair: under the
// lock at object +0x6C (func_08B34888 / func_08B34B24) func_08B2CB18(object + 8, arg, word) gives a handle h; a 0x18-byte
// control block {vtable 0x08CC2F90, counts 1 / 1, h, object, shared block} is allocated (func_08B62344), the shared block's
// use count rises by 4 and falls by 3 (releases) and func_08B8E380(frame +0xC, h, h) links it; frame +8 = h. An empty pair
// zeroes frame +8 / +0xC. Then func_08BE43B0(frame +0, frame +8) fills a frame pair, a 0xA0-byte object (func_08B62344;
// func_08BE45C4(object, frame +0, arg, 0)) and a 0x10-byte control block {vtable 0x08CC6928, counts 1 / 1, object} are
// allocated and stored at out +0 / +4 (func_08B8E380(out + 4, object, object)); both frame pairs' blocks (+4 and +0xC) are
// released. Returns out.
void func_08BE476C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t pair = ctx.gpr[5];
    const std::uint32_t argument = ctx.gpr[6];
    const std::uint32_t extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t shared = word(rt, pair);
    if (shared == 0u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
    } else {
        const std::uint32_t lock = shared + 0x6Cu;
        call_set(rt, ctx, 0x08B34888u, {lock});
        const std::uint32_t handle = call_set(rt, ctx, 0x08B2CB18u, {shared + 8u, argument, extra});
        call_set(rt, ctx, 0x08B34B24u, {lock});
        const std::uint32_t block = word(rt, pair + 4u);
        const std::uint32_t object = word(rt, pair);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(8u), handle);
        if (block != 0u) {
            count_up(rt, ctx, block + 4u);
            count_up(rt, ctx, block + 4u);
        }
        const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, control + 4u, 1u);
        put(rt, control, 0x08CC2F90u);
        put(rt, control + 8u, 1u);
        put(rt, control + 0xCu, handle);
        put(rt, control + 0x10u, object);
        put(rt, control + 0x14u, block);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        put(rt, frame.at(0xCu), control);
        if (block != 0u) release_shared(rt, ctx, block);
        if (word(rt, frame.at(0xCu)) == 0u) {
            const std::uint32_t inner_lock = object + 0x6Cu;
            call_set(rt, ctx, 0x08B34888u, {inner_lock});
            call_set(rt, ctx, 0x08B2CE7Cu, {object + 8u, handle});
            const std::uint32_t count = call_set(rt, ctx, 0x08B2D1A8u, {object + 8u});
            if (count == word(rt, object + 0x68u)) call_set(rt, ctx, 0x08B34CA0u, {inner_lock});
            call_set(rt, ctx, 0x08B34B24u, {inner_lock});
        }
        if (block != 0u) release_shared(rt, ctx, block);
        call_set(rt, ctx, 0x08B8E380u, {frame.at(0xCu), handle, handle});
        if (block != 0u) release_shared(rt, ctx, block);
    }
    call_set(rt, ctx, 0x08BE43B0u, {frame.at(0u), frame.at(8u)});
    const std::uint32_t object = call_set(rt, ctx, 0x08B62344u, {0xA0u});
    call_set(rt, ctx, 0x08BE45C4u, {object, frame.at(0u), argument, 0u});
    put(rt, out, object);
    const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC6928u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    if (control == 0u && object != 0u) {
        call_set(rt, ctx, 0x08BE427Cu, {object + 0x98u, object});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x6Cu});
        call_set(rt, ctx, 0x08B2C3BCu, {object + 8u});
        const std::uint32_t block = word(rt, object + 4u);
        if (block != 0u) release_shared(rt, ctx, block);
        call_set(rt, ctx, 0x08B64654u, {object});
    }
    call_set(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    const std::uint32_t first = word(rt, frame.at(4u));
    if (first != 0u) release_shared(rt, ctx, first);
    const std::uint32_t second = word(rt, frame.at(0xCu));
    if (second != 0u) release_shared(rt, ctx, second);
    ctx.gpr[2] = out;
}

} // namespace hot_batch_117
} // namespace gt::game

#define HOT117(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_117::name, gt::ReturnKind::kind)

// HOT117(0x08834670u, func_08834670, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x088541F0u, func_088541F0, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0890F1C0u, func_0890F1C0, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0894106Cu, func_0894106C, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08948D04u, func_08948D04, Float);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08963418u, func_08963418, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x0897BC08u, func_0897BC08, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT117(0x08A13004u, func_08A13004, Word);
// HOT117(0x08A517B4u, func_08A517B4, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08B90024u, func_08B90024, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT117(0x08BE476Cu, func_08BE476C, Word);  // batch 117: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
