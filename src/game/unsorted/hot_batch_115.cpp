// Hot batch 115: functions of 185-239 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_115 {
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
void func_08AD0C9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t list = ctx.gpr[5];
    GuestFrame frame(ctx, 0x140u);
    const std::uint32_t lock = self + 4u;
    put(rt, frame.at(0x100u), lock);
    call_virtual_at(rt, ctx, self, 0x6Cu, {self, list});
    call_set(rt, ctx, 0x08B34888u, {lock});
    for (std::uint32_t offset = 0u; offset != 0x20u; offset += 4u) {
        put(rt, frame.at(offset), 0u);
        put(rt, frame.at(0x20u + offset), 0u);
    }
    std::uint32_t total = 0u;
    for (std::uint32_t index = 0u; index < 8u; ++index) {
        const std::uint32_t entry = word(rt, list + index * 4u);
        if (entry == 0u) break;
        if (sext8(byte_u(rt, entry)) == 0u) continue;
        call_set(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), entry});
        copy_words(rt, frame.at(0x40u), frame.at(0x80u), 15u);
        if (word(rt, frame.at(0x40u)) != 0u) continue;
        const std::uint32_t size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
        put(rt, frame.at(0x20u + index * 4u), size);
        total += size + 0x80u;
    }
    if (total != 0u) {
        const std::uint32_t saved = call_set(rt, ctx, 0x08B2E0B0u, {});
        const std::uint32_t limit = call_set(rt, ctx, 0x08B35418u, {});
        std::uint32_t block = 0u;
        if (total < limit && ((limit - total) >> 1) != 0u) block = call_set(rt, ctx, 0x08B35DA0u, {(limit - total) >> 1});
        for (std::uint32_t index = 0u; index < 8u; ++index) {
            const std::uint32_t entry = word(rt, list + index * 4u);
            if (entry == 0u) break;
            if (sext8(byte_u(rt, entry)) == 0u) continue;
            const std::uint32_t size = word(rt, frame.at(0x20u + index * 4u));
            if (size == 0u) continue;
            put(rt, frame.at(index * 4u), call_set(rt, ctx, 0x08B15490u, {size, 1u}));
        }
        call_set(rt, ctx, 0x08B35254u, {block});
        call_set(rt, ctx, 0x08B2E0A4u, {saved});
    }
    for (std::uint32_t index = 0u; index < 8u; ++index) {
        const std::uint32_t entry = word(rt, list + index * 4u);
        const std::uint32_t slot = self + 0x74u + index * 4u;
        put(rt, slot, 0u);
        if (entry == 0u) break;
        if (sext8(byte_u(rt, entry)) == 0u) continue;
        const std::uint32_t size = word(rt, frame.at(0x20u + index * 4u));
        if (size == 0u) continue;
        call_set(rt, ctx, 0x08B10170u, {frame.at(0xC0u), entry, word(rt, frame.at(index * 4u)), size, 1u});
        copy_words(rt, frame.at(0x40u), frame.at(0xC0u), 15u);
        const std::uint32_t object = word(rt, frame.at(0x60u));
        put(rt, slot, object);
        if (call_set(rt, ctx, 0x08AF6CE8u, {object}) == 0u) continue;
        call_set(rt, ctx, 0x08AF771Cu, {object, 0u});
        call_set(rt, ctx, 0x08AF7B0Cu, {object, 0xFFFFFFFFu});
    }
    tail_call(ctx, 0x08B34B24u, {word(rt, frame.at(0x100u))});
}
// func_08B13388(self): func_08B33790(self + 0xAC); a frame request {self + 0x12C, 0x80, 0} goes through func_08B1262C /
// func_08B23A70(.., 0x08CB4BD4); then func_08C7A848(self + 0xAC, request) is polled (func_08B2E064 between tries) until it
// answers 0 and func_08B33C0C(.., 1, 0) returns >= 0 (self->+0x1B0 / +0x1B4 take frame +0x48 and that result). A 64-byte-aligned
// frame buffer is read by func_08B11F30; unless its first word is 0x71D319F3 or 0x515111D3 that is all (v0 = 0x515111D3).
// Otherwise its fields are normalised (func_08B1222C), its first 40 bytes copied to self->+0x208 and the buffers made
// (func_08B15490) and read in (func_08B11F30) per the format word, ending with func_08B11E3C(self).
void func_08B13388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xF0u);
    const std::uint32_t object = self + 0xACu;
    const std::uint32_t request = frame.at(8u);
    call_set(rt, ctx, 0x08B33790u, {object});
    put8(rt, self + 0x12Cu, 0u);
    put(rt, request, self + 0x12Cu);
    put(rt, request + 4u, 0x80u);
    put(rt, request + 8u, 0u);
    const std::uint32_t handle = call_set(rt, ctx, 0x08B1262Cu, {request});
    call_set(rt, ctx, 0x08B23A70u, {handle, 0x08CB4BD4u});
    for (;;) {
        if (call_set(rt, ctx, 0x08C7A848u, {object, request}) == 0u) {
            put(rt, self + 0x1B0u, word(rt, frame.at(0x48u)));
            const std::uint32_t result = call_set(rt, ctx, 0x08B33C0Cu, {object, 1u, 0u});
            put(rt, self + 0x1B4u, result);
            if (signed_of(result) >= 0) break;
        }
        call_set(rt, ctx, 0x08B2E064u, {});
    }
    const std::uint32_t buffer = frame.at(0x9Fu) & ~0x3Fu;
    call_set(rt, ctx, 0x08B11F30u, {self, 0u, buffer, 0x40u});
    const std::uint32_t magic = word(rt, buffer);
    if (magic != 0x71D319F3u && magic != 0x515111D3u) {
        ctx.gpr[2] = 0x515111D3u;
        return;
    }
    const std::uint32_t fields[7][2] = {{4u, 4u}, {8u, 8u}, {0x10u, 4u}, {0x14u, 4u}, {0x18u, 4u}, {0x1Cu, 4u}, {0x20u, 4u}};
    for (const auto &field : fields) call_set(rt, ctx, 0x08B1222Cu, {buffer + field[0], buffer + field[0], field[1]});
    copy_words(rt, self + 0x208u, buffer, 10u);
    put(rt, self + 0x230u, 1u);
    put(rt, self + 0x234u, 0x800u);
    put(rt, self + 0x238u, 0xFFFFFFFFu);
    const std::uint32_t format = word(rt, self + 0x208u);
    put(rt, self + 0x23Cu, call_set(rt, ctx, 0x08B15490u, {0x800u, 1u}));
    const std::uint32_t total = word(rt, self + 0x230u) + word(rt, self + 0x218u);
    put(rt, self + 0x244u, total << 11);
    put(rt, self + 0x240u, total);
    std::uint32_t length;
    if (format != 0x515111D3u) {
        length = word(rt, self + 0x220u) * 2u + 2u;
        const std::uint32_t block = call_set(rt, ctx, 0x08B15490u, {length, 1u});
        put(rt, self + 0x248u, block);
        call_set(rt, ctx, 0x08B11F30u, {self, word(rt, self + 0x244u), block, length});
    } else {
        length = word(rt, self + 0x224u);
        const std::uint32_t block = call_set(rt, ctx, 0x08B15490u, {length, 1u});
        put(rt, self + 0x248u, block);
        call_set(rt, ctx, 0x08B11F30u, {self, word(rt, self + 0x244u), block, length});
        put(rt, self + 0x98u, 0x2800u);
        length = word(rt, self + 0x220u) * 4u + 4u;
    }
    const std::uint32_t data = word(rt, self + 0x248u);
    call_set(rt, ctx, 0x08B1222Cu, {data, data, length});
    const std::uint32_t pool = call_set(rt, ctx, 0x08B15490u, {0xC000u, 1u});
    put(rt, self + 0x24Cu, pool);
    put(rt, frame.at(0u), pool);
    put(rt, frame.at(4u), 0xC000u);
    call_set(rt, ctx, 0x08B2B918u, {self + 0x280u, frame.at(0u)});
    const std::uint32_t sum = word(rt, self + 0x240u) + word(rt, self + 0x21Cu);
    const std::uint32_t words = (word(rt, self + 0x228u) + 7u) >> 3;
    put(rt, self + 0x260u, 0xFFFFFFFFu);
    put(rt, self + 0x250u, sum);
    put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    put(rt, self + 0x264u, words);
    put(rt, self + 0x254u, sum << 11);
    put(rt, self + 0x2D0u, 0u);
    put(rt, self + 0x4D4u, 0u);
    put8(rt, self + 0x258u, 0u);
    put(rt, self + 0x268u, call_set(rt, ctx, 0x08B2B5E0u, {words}));
    put(rt, self + 0x26Cu, call_set(rt, ctx, 0x08B2B5E0u, {word(rt, self + 0x264u)}));
    put(rt, self + 0x270u, call_set(rt, ctx, 0x08B15490u, {0x800u, 1u}));
    call_set(rt, ctx, 0x08B11E3Cu, {self});
}
// func_08B1554C(handle, destination, size): under the lock 0x08D47840 reads `size` bytes through func_08B0C650(handle,
// {address, length}) requests: a head of up to 16 - (destination & 15) bytes straight to the destination, then chunks of
// whole 16-byte units (at most 0x8000) into the buffer 0x08D47880 that are copied on to the destination (128 bytes at a
// time, then 16), and a final request for the remaining 1-15 bytes. The first negative answer is returned, else size.
void func_08B1554C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t handle = ctx.gpr[4];
    const std::uint32_t destination = ctx.gpr[5];
    const std::uint32_t size = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    constexpr std::uint32_t kReadLock = 0x08D47840u;
    constexpr std::uint32_t kBuffer = 0x08D47880u;
    put(rt, frame.at(0x58u), handle);
    put(rt, frame.at(0x5Cu), size);
    call_set(rt, ctx, kLock, {kReadLock});
    const auto transfer = [&]() -> std::uint32_t {
        std::uint32_t cursor = destination;
        put(rt, frame.at(0x20u), size);
        const std::uint32_t misalignment = destination & 0xFu;
        if (misalignment != 0u) {
            std::uint32_t head = 0x10u - misalignment;
            if (size < head) head = size;
            put(rt, frame.at(0x10u), destination);
            cursor = destination + head;
            put(rt, frame.at(0x20u), size - head);
            put(rt, frame.at(0x14u), head);
            const std::uint32_t answer = call_set(rt, ctx, 0x08B0C650u, {handle, frame.at(0x10u)});
            if (signed_of(answer) < 0) return answer;
        }
        if (word(rt, frame.at(0x20u)) >= 0x10u) {
            for (;;) {
                const std::uint32_t remaining = word(rt, frame.at(0x20u));
                std::uint32_t chunk = remaining & ~0xFu;
                if (chunk == 0u) break;
                if (chunk > 0x7FFFu) chunk = 0x8000u;
                put(rt, frame.at(8u), kBuffer);
                put(rt, frame.at(0x20u), remaining - chunk);
                put(rt, frame.at(0xCu), chunk);
                const std::uint32_t answer = call_set(rt, ctx, 0x08B0C650u, {handle, frame.at(8u)});
                if (signed_of(answer) < 0) return answer;
                const std::uint32_t blocks = chunk >> 7;
                const std::uint32_t units = chunk >> 4;
                put(rt, frame.at(0x50u), blocks);
                put(rt, frame.at(0x54u), units);
                std::uint32_t from = kBuffer;
                for (std::uint32_t block = 0u; block < blocks; ++block) {
                    copy_words(rt, cursor, from, 32u);
                    from += 0x80u;
                    cursor += 0x80u;
                }
                for (std::uint32_t unit = 0u; unit < (units & 7u); ++unit) {
                    copy_words(rt, cursor, from, 4u);
                    from += 0x10u;
                    cursor += 0x10u;
                }
                if (word(rt, frame.at(0x20u)) < 0x10u) break;
            }
        }
        const std::uint32_t rest = word(rt, frame.at(0x20u));
        if (rest == 0u) return size;
        put(rt, frame.at(0u), cursor);
        put(rt, frame.at(4u), rest);
        const std::uint32_t answer = call_set(rt, ctx, 0x08B0C650u, {handle, frame.at(0u)});
        if (signed_of(answer) < 0) return answer;
        return size;
    };
    const std::uint32_t result = transfer();
    call_set(rt, ctx, kUnlock, {kReadLock});
    ctx.gpr[2] = result;
}
// func_08C4C0A0(vector, position, count, value): the libstdc++ vector<112-byte element>::_M_fill_insert (nothing for
// count 0). With room, the value is copied to a frame temporary; when count is below the elements after `position` the last
// `count` elements are constructed past the end (func_08C4AD04), the middle is copied backwards one element at a time and
// func_08C4B078 fills the gap; else the surplus copies of the value are constructed at the end (func_08C4AE48), the tail
// moved there (func_08C4B0D0) and the old range filled. Full: a block of size + max(size, count) elements (func_08B35DA0;
// func_08B5ADDC(0x08CB4AFC) beyond 0x2492492) receives the prefix (func_08C4B3C0), count copies (func_08C4B35C) and the
// tail, the old range is destroyed (func_08C498B4) and freed (func_08B35254) and begin / end / capacity updated.
void func_08C4C0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t vector = ctx.gpr[4];
    const std::uint32_t position = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t value = ctx.gpr[7];
    GuestFrame frame(ctx, 0xC0u);
    put(rt, frame.at(0x80u), count);
    if (count == 0u) return;
    constexpr std::uint32_t kElement = 0x70u;
    constexpr std::uint32_t kInverseSeven = 0xB6DB6DB7u;
    const std::uint32_t end = word(rt, vector + 4u);
    const std::uint32_t spare = static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - end) >> 4) * kInverseSeven;
    if (!(spare < count)) {
        const std::uint32_t temporary = frame.at(0xCu);
        copy_words(rt, temporary, value, 28u);
        const std::uint32_t after_units = static_cast<std::uint32_t>(signed_of(end - position) >> 4);
        const std::uint32_t after = after_units * kInverseSeven;
        if (count < after) {
            call_set(rt, ctx, 0x08C4AD04u, {end - count * kElement, end, end, frame.at(6u)});
            const std::uint32_t new_end = word(rt, vector + 4u) + count * kElement;
            const std::uint32_t source_end = end - count * kElement;
            const std::uint32_t moved = static_cast<std::uint32_t>(signed_of(source_end - position) >> 4) * kInverseSeven;
            put(rt, vector + 4u, new_end);
            if (signed_of(moved) > 0) {
                std::uint32_t from = source_end;
                std::uint32_t to = end;
                for (std::uint32_t index = 0u; index != moved; ++index) {
                    from -= kElement;
                    to -= kElement;
                    copy_words(rt, to, from, 28u);
                }
            }
            call_set(rt, ctx, 0x08C4B078u, {position, position + count * kElement, temporary});
        } else {
            call_set(rt, ctx, 0x08C4AE48u, {end, count - after, temporary, frame.at(5u)});
            const std::uint32_t new_end = word(rt, vector + 4u) + (count - after) * kElement;
            put(rt, vector + 4u, new_end);
            call_set(rt, ctx, 0x08C4B0D0u, {position, end, new_end, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + (after_units << 4));
            call_set(rt, ctx, 0x08C4B078u, {position, end, temporary});
        }
        return;
    }
    const std::uint32_t begin = word(rt, vector);
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 4) * kInverseSeven;
    put(rt, frame.at(8u), size);
    if (0x2492492u - size < count) call_set(rt, ctx, 0x08B5ADDCu, {0x08CB4AFCu});
    const std::uint32_t grow = size < count ? count : size;
    const std::uint32_t length = size + grow;
    std::uint32_t bytes;
    std::uint32_t block = 0u;
    std::uint32_t front = begin;
    if (length < size) {
        bytes = 0xFFFFFFE0u;
        block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        front = word(rt, vector);
    } else if (length == 0u) {
        bytes = 0u;
    } else {
        bytes = (length << 7) - (length << 4);
        block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        front = word(rt, vector);
    }
    const std::uint32_t prefix_end = call_set(rt, ctx, 0x08C4B3C0u, {front, position, block, frame.at(3u)});
    call_set(rt, ctx, 0x08C4B35Cu, {prefix_end, count, value, frame.at(2u)});
    const std::uint32_t new_end = call_set(rt, ctx, 0x08C4B3C0u, {position, word(rt, vector + 4u), (count << 7) - (count << 4) + prefix_end, frame.at(1u)});
    call_set(rt, ctx, 0x08C498B4u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const std::uint32_t old = word(rt, vector);
    ctx.gpr[2] = block + bytes;
    if (old != 0u) {
        call_set(rt, ctx, 0x08B35254u, {old});
        ctx.gpr[2] = block + bytes;
    }
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
}
// func_08AEE144(owner, count): registers two tables with func_08AD8960(owner, name, 0x08D41FB0 / 0x08D41FB4, 16 / 0x4000), sets
// the state block at 0x08D41AD0 (+0x4E8 = 1, the handle words +0x4EC..+0x4FC / +0x514 / +0x518 = -1, +0x504 = count, the
// rest 0) and allocates func_08AD84B4(count << 5, 1) into +0x500. When that is non-zero it creates four kernel objects
// (func_08C7A998 x3 with counts count + 1 / count / 1, func_08C7AA30), then func_08C7AA18 (+0x4EC) and func_08C7A9D0 starts
// it: success sets +0x4DC = 1 and returns 1. Any failure logs (func_08AD83B8 when the flag word 0x08CDFB3C has bit 0) and
// unwinds: each handle >= 0 is deleted (func_08C7AAA0 / func_08C7A9C8 / func_08C7A9E0 x3) and set to -1, the block freed
// (func_08AD85C8) and +0x500 cleared; returns 0.
void func_08AEE144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t owner = ctx.gpr[4];
    const std::uint32_t count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    constexpr std::uint32_t kTables = 0x08D41FB0u;
    constexpr std::uint32_t kState = 0x08D41AD0u;
    constexpr std::uint32_t kLogFlag = 0x08CDFB3Cu;
    constexpr std::uint32_t kLogger = 0x08CDFB40u;
    call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C92378u, kTables, 0x10u});
    call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C9238Cu, kTables + 4u, 0x4000u});
    const std::uint32_t extra = kTables + 0x34u;
    put(rt, extra + 0x1Cu, 0u);
    put(rt, kState + 0x518u, 0xFFFFFFFFu);
    put(rt, kState + 0x4E8u, 1u);
    for (const std::uint32_t offset : {0x4ECu, 0x4F0u, 0x4F4u, 0x4F8u, 0x4FCu}) put(rt, kState + offset, 0xFFFFFFFFu);
    put(rt, kState + 0x500u, 0u);
    put(rt, kState + 0x504u, count);
    put(rt, kState + 0x508u, 0u);
    put(rt, kState + 0x50Cu, 0u);
    put(rt, kState + 0x510u, 0u);
    for (const std::uint32_t offset : {8u, 0xCu, 0x10u, 0x14u, 0x18u}) put(rt, extra + offset, 0u);
    put(rt, kState + 0x514u, 0xFFFFFFFFu);
    const std::uint32_t block = call_set(rt, ctx, 0x08AD84B4u, {count << 5, 1u});
    put(rt, kState + 0x500u, block);
    const auto log = [&](std::uint32_t line, std::uint32_t message) {
        if ((word(rt, kLogFlag) & 1u) != 0u) call_set(rt, ctx, 0x08AD83B8u, {word(rt, kLogger), 0x08C91F50u, line, message});
    };
    bool success = false;
    if (block == 0u) {
        if ((word(rt, kLogFlag) & 1u) != 0u)
            call_set(rt, ctx, 0x08AD83B8u, {word(rt, kLogger), 0x08C91F50u, 0xB2Cu, 0x08C923A0u, word(rt, kState + 0x504u)});
    } else {
        do {
            const std::uint32_t slots = word(rt, kState + 0x504u);
            std::uint32_t handle = call_set(rt, ctx, 0x08C7A998u, {0x08C923CCu, 0u, 0u, slots + 1u, 0u});
            put(rt, kState + 0x4F0u, handle);
            if (signed_of(handle) < 0) {
                log(0xB37u, 0x08C92490u);
                break;
            }
            const std::uint32_t limit = word(rt, kState + 0x504u);
            handle = call_set(rt, ctx, 0x08C7A998u, {0x08C923E4u, 0u, limit, limit, 0u});
            put(rt, kState + 0x4F4u, handle);
            if (signed_of(handle) < 0) {
                log(0xB37u, 0x08C92490u);
                break;
            }
            handle = call_set(rt, ctx, 0x08C7A998u, {0x08C923FCu, 0u, 1u, 1u, 0u});
            put(rt, kState + 0x4F8u, handle);
            if (signed_of(handle) < 0) {
                log(0xB37u, 0x08C92490u);
                break;
            }
            handle = call_set(rt, ctx, 0x08C7AA30u, {0x08C92414u, 0x200u, 0u, 0u});
            put(rt, kState + 0x4FCu, handle);
            if (signed_of(handle) < 0) {
                log(0xB37u, 0x08C92490u);
                break;
            }
            const std::uint32_t stack_size = word(rt, kState + 0x4E0u);
            const std::uint32_t priority = word(rt, kState + 0x4E4u);
            handle = call_set(rt, ctx, 0x08C7AA18u, {0x08C9242Cu, 0x08AEEB08u, stack_size, priority, 0u, 0u});
            put(rt, kState + 0x4ECu, handle);
            if (signed_of(handle) < 0) {
                log(0xB3Fu, 0x08C92468u);
                break;
            }
            if (signed_of(call_set(rt, ctx, 0x08C7A9D0u, {handle, 0u, 0u})) >= 0) {
                ctx.gpr[2] = 1u;
                put(rt, kState + 0x4DCu, 1u);
                success = true;
                break;
            }
            log(0xB45u, 0x08C92440u);
        } while (false);
    }
    if (success) return;
    const struct {
        std::uint32_t offset;
        std::uint32_t function;
    } handles[5] = {{0x4ECu, 0x08C7AAA0u}, {0x4FCu, 0x08C7A9C8u}, {0x4F8u, 0x08C7A9E0u}, {0x4F4u, 0x08C7A9E0u}, {0x4F0u, 0x08C7A9E0u}};
    for (const auto &entry : handles) {
        const std::uint32_t handle = word(rt, kState + entry.offset);
        if (signed_of(handle) >= 0) {
            call_set(rt, ctx, entry.function, {handle});
            put(rt, kState + entry.offset, 0xFFFFFFFFu);
        }
    }
    const std::uint32_t pool = word(rt, kState + 0x500u);
    if (pool != 0u) {
        call_set(rt, ctx, 0x08AD85C8u, {pool});
        put(rt, kState + 0x500u, 0u);
    }
    ctx.gpr[2] = 0u;
}
// func_08C0E874(vector, position, count, source): the libstdc++ vector<12-byte element>::_M_range_insert for a source range
// object {begin +0, end +4} (nothing for count 0). With room, the range is first copied (func_08B35840 block of
// (end - begin) & ~31 bytes, func_08C0D7F8) into a frame temporary vector; when count is below the elements after
// `position` the last `count` are constructed past the end (func_08C0E054), the middle assigned backwards (func_08C0E654)
// and the gap filled (func_08C0E814 from the temporary); else the surplus is constructed at the end (func_08C0E30C), the
// tail moved (func_08C0E258) and the old range filled. The temporary is destroyed (func_08BE5888) and freed. Full: a
// block of size + max(size, count) elements (func_08A5BC20; func_08B5ADDC(0x08CA8644) beyond 0x15555555) takes the
// prefix (func_08C0E0F8), the source (func_08C0E1AC) and the tail; the old range is destroyed (func_08C0DC90) and freed.
void func_08C0E874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t vector = ctx.gpr[4];
    const std::uint32_t position = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), count);
    if (count == 0u) return;
    constexpr std::uint32_t kElement = 12u;
    constexpr std::uint32_t kInverseThree = 0xAAAAAAABu;
    const std::uint32_t temporary = frame.at(0x10u);
    const std::uint32_t spare = static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - word(rt, vector + 4u)) >> 2) * kInverseThree;
    if (!(spare < count)) {
        const std::uint32_t bytes = (word(rt, source + 4u) - word(rt, source)) & ~0x1Fu;
        put(rt, temporary, 0u);
        put(rt, temporary + 4u, 0u);
        put(rt, temporary + 8u, 0u);
        const std::uint32_t block = call_set(rt, ctx, 0x08B35840u, {0x10u, bytes});
        put(rt, temporary + 8u, block + bytes);
        put(rt, temporary, block);
        put(rt, temporary + 4u, block);
        const std::uint32_t copy_end = call_set(rt, ctx, 0x08C0D7F8u, {word(rt, source), word(rt, source + 4u), block, frame.at(1u)});
        const std::uint32_t end = word(rt, vector + 4u);
        put(rt, temporary + 4u, copy_end);
        const std::uint32_t after_words = static_cast<std::uint32_t>(signed_of(end - position) >> 2);
        const std::uint32_t after = after_words * kInverseThree;
        if (word(rt, frame.at(0x20u)) < after) {
            const std::uint32_t n = word(rt, frame.at(0x20u));
            call_set(rt, ctx, 0x08C0E054u, {end - n * kElement, end, end, frame.at(8u)});
            const std::uint32_t reload = word(rt, frame.at(0x20u));
            const std::uint32_t shift = reload * kElement;
            const std::uint32_t middle_end = end - shift;
            const std::uint32_t moved = static_cast<std::uint32_t>(signed_of(middle_end - position) >> 2) * kInverseThree;
            put(rt, vector + 4u, word(rt, vector + 4u) + shift);
            if (signed_of(moved) > 0) {
                std::uint32_t to = end;
                std::uint32_t from = middle_end;
                for (std::uint32_t index = 0u; index != moved; ++index) {
                    to -= kElement;
                    from -= kElement;
                    if (to != from) call_set(rt, ctx, 0x08C0E654u, {to, from});
                }
            }
            const std::uint32_t fill = word(rt, frame.at(0x20u)) * kElement;
            call_set(rt, ctx, 0x08C0E814u, {position, position + fill, temporary});
        } else {
            const std::uint32_t n = word(rt, frame.at(0x20u));
            call_set(rt, ctx, 0x08C0E30Cu, {end, n - after, temporary, frame.at(7u)});
            const std::uint32_t new_end = word(rt, vector + 4u) + (n - after) * kElement;
            put(rt, vector + 4u, new_end);
            call_set(rt, ctx, 0x08C0E258u, {position, end, new_end, frame.at(6u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + (after_words << 2));
            call_set(rt, ctx, 0x08C0E814u, {position, end, temporary});
        }
        call_set(rt, ctx, 0x08BE5888u, {word(rt, temporary), word(rt, temporary + 4u), frame.at(0u)});
        const std::uint32_t old = word(rt, temporary);
        if (old != 0u) call_set(rt, ctx, 0x08B35254u, {old});
        return;
    }
    const std::uint32_t begin = word(rt, vector);
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(word(rt, vector + 4u) - begin) >> 2) * kInverseThree;
    put(rt, frame.at(0xCu), size);
    if (0x15555555u - size < count) call_set(rt, ctx, 0x08B5ADDCu, {0x08CA8644u});
    const std::uint32_t grow = size < count ? count : size;
    const std::uint32_t length = size + grow;
    const std::uint32_t bytes = length < size ? 0xFFFFFFFCu : (length << 4) - (length << 2);
    const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const std::uint32_t prefix_end = call_set(rt, ctx, 0x08C0E0F8u, {word(rt, vector), position, block, frame.at(5u)});
    call_set(rt, ctx, 0x08C0E1ACu, {prefix_end, word(rt, frame.at(0x20u)), source, frame.at(4u)});
    const std::uint32_t tail_target = ((word(rt, frame.at(0x20u)) << 4) - (word(rt, frame.at(0x20u)) << 2)) + prefix_end;
    const std::uint32_t new_end = call_set(rt, ctx, 0x08C0E0F8u, {position, word(rt, vector + 4u), tail_target, frame.at(3u)});
    call_set(rt, ctx, 0x08C0DC90u, {word(rt, vector), word(rt, vector + 4u), frame.at(2u)});
    const std::uint32_t old = word(rt, vector);
    if (old != 0u) call_set(rt, ctx, 0x08A5BC54u, {old, static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - old) >> 2) << 2, 4u});
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
}
// func_08AD90AC(owner): one-time set-up of the state block at 0x08D405D0 (word +0 = ready). When it is already set the
// flag word 0x08CDFB3C (bit 0) logs through func_08AD83B8 and 0 returns. Else (bit 2 of the flag logs too) the words +4..+0x28
// are cleared, two resources func_08AEB850(0x08C908FC / 0x08C9090C) go to +0x24 / +0x28 and func_08AEB954() to +8
// (+0x20 = 0x2000, +0x14 = -1); two tables are registered (func_08AD8960(owner, name, +0xC / +0x1C, 0 / 32)), a block
// of (+0x1C << 5) + 32 bytes (func_08AD84B4) is split into two 16-byte records at +0x18, and seven set-up functions run on
// owner (the first to return 0 fails). Success sets +0 = 1, logs per flag bit 2 and returns 1. Any failure logs per bit 0,
// runs the teardown (func_08AEA0A4, six no-argument functions, func_08AEB8C8 on +0x28 and +0x24, func_08AD85C8 on +0x18)
// and returns 0.
void func_08AD90AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    constexpr std::uint32_t kState = 0x08D405D0u;
    constexpr std::uint32_t kLogFlag = 0x08CDFB3Cu;
    constexpr std::uint32_t kLogger = 0x08CDFB40u;
    const auto log = [&](std::uint32_t line, std::uint32_t message) {
        if ((word(rt, kLogFlag) & 1u) != 0u) call_set(rt, ctx, 0x08AD83B8u, {word(rt, kLogger), 0x08C9085Cu, line, message});
    };
    if (word(rt, kState) != 0u) {
        log(0x266u, 0x08C908BCu);
        ctx.gpr[2] = 0u;
        return;
    }
    if ((word(rt, kLogFlag) & 4u) != 0u) call_set(rt, ctx, 0x08AD8464u, {0x08C908D8u});
    put(rt, kState + 4u, 0u);
    for (std::uint32_t offset = 8u; offset <= 0x28u; offset += 4u) put(rt, kState + offset, 0u);
    put(rt, kState, 0u);
    bool failed_resources = true;
    const std::uint32_t first = call_set(rt, ctx, 0x08AEB850u, {0x08C908FCu});
    put(rt, kState + 0x24u, first);
    if (first != 0u) {
        const std::uint32_t second = call_set(rt, ctx, 0x08AEB850u, {0x08C9090Cu});
        put(rt, kState + 0x28u, second);
        failed_resources = second == 0u;
    }
    if (failed_resources) log(0x273u, 0x08C9091Cu);
    if (!failed_resources) {
        put(rt, kState + 8u, call_set(rt, ctx, 0x08AEB954u, {}));
        put(rt, kState + 0x20u, 0x2000u);
        put(rt, kState + 0x14u, 0xFFFFFFFFu);
        call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C90934u, kState + 0xCu, 0u});
        call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C90944u, kState + 0x1Cu, 0x20u});
        const std::uint32_t block = call_set(rt, ctx, 0x08AD84B4u, {(word(rt, kState + 0x1Cu) << 5) + 0x20u, 1u});
        if (block == 0u) {
            log(0x284u, 0x08C9098Cu);
        } else {
            put(rt, kState + 0x18u, block);
            std::uint32_t pointer = block + 0x20u;
            for (std::uint32_t index = 0u; index < 2u; ++index) {
                const std::uint32_t record = word(rt, kState + 0x18u) + (index << 4);
                put(rt, record, pointer);
                put(rt, record + 0xCu, 0u);
                pointer += word(rt, kState + 0x1Cu) << 4;
                put(rt, record + 4u, 0u);
                put(rt, record + 8u, 0u);
            }
            bool all_ready = true;
            for (const std::uint32_t function : {0x08AEAD38u, 0x08AD9F10u, 0x08ADB3E8u, 0x08AE6620u, 0x08AE2D38u, 0x08ADDE30u, 0x08AE9F98u}) {
                if (call_set(rt, ctx, function, {owner}) == 0u) {
                    all_ready = false;
                    break;
                }
            }
            if (all_ready) {
                call_set(rt, ctx, 0x08AD97D8u, {1u});
                std::uint32_t flag = word(rt, kLogFlag);
                put(rt, kState, 1u);
                if ((flag & 4u) != 0u) {
                    call_set(rt, ctx, 0x08AD8464u, {0x08C90978u, word(rt, kState + 0x10u)});
                    flag = word(rt, kLogFlag);
                }
                if ((flag & 4u) != 0u) call_set(rt, ctx, 0x08AD8464u, {0x08C90954u});
                ctx.gpr[2] = 1u;
                return;
            }
        }
    }
    call_set(rt, ctx, 0x08AEA0A4u, {});
    for (const std::uint32_t function : {0x08ADDF3Cu, 0x08AE2EB4u, 0x08AE687Cu, 0x08ADB4BCu, 0x08AD9FF0u, 0x08AEB3BCu}) call_set(rt, ctx, function, {});
    const std::uint32_t second_resource = word(rt, kState + 0x28u);
    if (second_resource != 0u) call_set(rt, ctx, 0x08AEB8C8u, {second_resource});
    const std::uint32_t first_resource = word(rt, kState + 0x24u);
    if (first_resource != 0u) call_set(rt, ctx, 0x08AEB8C8u, {first_resource});
    const std::uint32_t pool = word(rt, kState + 0x18u);
    if (pool != 0u) call_set(rt, ctx, 0x08AD85C8u, {pool});
    ctx.gpr[2] = 0u;
}
// func_088175B8(self): the first call builds a table of 17 singletons at 0x08CE2A38 (guard byte 0x08CE2A30; each of
// func_0884D394, func_088586B4, ... func_08817918 in order, its result stored before the next call). Then every table entry up
// to the first zero follows func_08A7CC30(*self, entry) (the object *self checked each time), func_0883A4D8(tmp) /
// func_08A7CE50(*self, tmp) run once, a long list of 42 per-self set-up functions each take self, and two literal-based
// registrations go through func_08A85B1C(tmp, 4 / 2) and func_08B86E98(*self, 0x08C98C80 / 0x08C98C8C, tmp); last
// func_088213BC, func_0881FDEC and func_08820C98 on self.
void func_088175B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    constexpr std::uint32_t kGuard = 0x08CE2A30u;
    constexpr std::uint32_t kTable = 0x08CE2A38u;
    constexpr std::uint32_t kMessage = 0x08C98C78u;
    if (sext8(byte_u(rt, kGuard)) == 0u) {
        if (call_set(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
            static constexpr std::uint32_t kBuilders[17] = {0x0884D394u, 0x088586B4u, 0x08854634u, 0x0884C458u, 0x088292D0u, 0x0882462Cu, 0x088350A0u, 0x08846E0Cu, 0x08845754u, 0x088445F0u, 0x088433C0u, 0x08841738u, 0x08835934u, 0x088373F4u, 0x08838D64u, 0x0881A768u, 0x08817918u, };
            for (std::uint32_t index = 0u; index < 17u; ++index) put(rt, kTable + index * 4u, call_set(rt, ctx, kBuilders[index], {}));
            call_set(rt, ctx, 0x08B64494u, {kGuard});
        }
    }
    if (word(rt, kTable) != 0u) {
        std::uint32_t slot = kTable;
        for (;;) {
            const std::uint32_t object = checked(rt, ctx, word(rt, self), kMessage);
            call_set(rt, ctx, 0x08A7CC30u, {object, word(rt, slot)});
            const std::uint32_t next = word(rt, slot + 4u);
            slot += 4u;
            if (next == 0u) break;
        }
    }
    const std::uint32_t registry = checked(rt, ctx, word(rt, self), kMessage);
    call_set(rt, ctx, 0x0883A4D8u, {frame.at(8u)});
    call_set(rt, ctx, 0x08A7CE50u, {registry, frame.at(8u)});
    call_set(rt, ctx, kDestroy, {frame.at(8u)});
    static constexpr std::uint32_t kSetups[42] = {0x0882222Cu, 0x08822920u, 0x08823BBCu, 0x088541F0u, 0x08828D74u, 0x08834670u, 0x08834A8Cu, 0x0885B4CCu, 0x0885B5F8u, 0x0885B724u, 0x0885B850u, 0x0885B3A0u, 0x088592D0u, 0x088593FCu, 0x088591A4u, 0x0885A7E8u, 0x0885A914u, 0x0885AA40u, 0x0885AB6Cu, 0x0885AC98u, 0x0885ADC4u, 0x0885B01Cu, 0x0885B274u, 0x0885B148u, 0x0885A590u, 0x0885A464u, 0x0885A338u, 0x08859D5Cu, 0x08859E88u, 0x0885A20Cu, 0x08859FB4u, 0x0885A0E0u, 0x08859C30u, 0x088598ACu, 0x088599D8u, 0x08859B04u, 0x08859780u, 0x08859654u, 0x08859528u, 0x08859078u, 0x08858F4Cu, 0x08858E20u, };
    for (const std::uint32_t function : kSetups) call_set(rt, ctx, function, {self});
    const std::uint32_t first = checked(rt, ctx, word(rt, self), kMessage);
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(4u), 4u});
    call_set(rt, ctx, 0x08B86E98u, {first, 0x08C98C80u, frame.at(4u)});
    call_set(rt, ctx, kDestroy, {frame.at(4u)});
    const std::uint32_t second = checked(rt, ctx, word(rt, self), kMessage);
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 2u});
    call_set(rt, ctx, 0x08B86E98u, {second, 0x08C98C8Cu, frame.at(0u)});
    call_set(rt, ctx, kDestroy, {frame.at(0u)});
    call_set(rt, ctx, 0x088213BCu, {self});
    call_set(rt, ctx, 0x0881FDECu, {self});
    call_set(rt, ctx, 0x08820C98u, {self});
}
// func_08AC9CC8(self, name, create): looks the name up (func_08AC99A4 over the pair func_08B1CE38(name) returns); a hit
// returns entry + 0x28. Without `create` (low byte) 0. Else a new entry (func_08AC9A68): for the name 0x08CB4948 an object
// per word of the zero-terminated list func_08C3CEDC(0x08D00120) is made (func_08B62344(20) + func_08AD5590, named by
// func_08B37640 formats, func_08AD5460 / func_08AD542C / func_08ADC988) into the vector at entry + 0x30, func_08AD36AC is told
// the size sum and func_08AC963C(entry, object->+0x10, text, size, index, running sum) records each; for any other name one
// object is made from the name (destroyed through its virtual slot 4 and the entry func_08AC9240 on failure), pushed on that
// vector and recorded. Success sets entry->+0x28 = self, entry->+0x2C = entry and returns entry + 0x28.
void func_08AC9CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t name = ctx.gpr[5];
    const std::uint32_t create = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x1040u);
    constexpr std::uint32_t kDefaultName = 0x08CB4948u;
    constexpr std::uint32_t kFormat = 0x08CB4950u;
    call_set(rt, ctx, 0x08B1CE38u, {name, name});
    const std::uint32_t pair_low = ctx.gpr[2];
    const std::uint32_t pair_high = ctx.gpr[3];
    const std::uint32_t found = call_set(rt, ctx, 0x08AC99A4u, {pair_low, pair_high});
    if (found != 0u) {
        ctx.gpr[2] = found + 0x28u;
        return;
    }
    if (create == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    std::uint32_t entry;
    const std::uint32_t text = frame.at(0x808u);
    if (call_set(rt, ctx, 0x08B35FD8u, {name, kDefaultName}) == 0u) {
        const std::uint32_t owner = call_set(rt, ctx, 0x08AD354Cu, {});
        const std::uint32_t label = call_set(rt, ctx, 0x08C1A0C4u, {0x08D00138u});
        call_set(rt, ctx, 0x08B37640u, {frame.at(8u), kFormat, owner, label});
        const std::uint32_t list = call_set(rt, ctx, 0x08C3CEDCu, {0x08D00120u});
        if (word(rt, list) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        std::uint32_t count = 0u;
        for (std::uint32_t cursor = list;; cursor += 4u) {
            ++count;
            if (word(rt, cursor + 4u) == 0u) break;
        }
        entry = call_set(rt, ctx, 0x08AC9A68u, {kDefaultName});
        const std::uint32_t objects = entry + 0x30u;
        put(rt, frame.at(4u), 0u);
        const std::uint32_t begin = word(rt, objects);
        const std::uint32_t end = word(rt, objects + 4u);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 2);
        if (count < size) call_set(rt, ctx, 0x08C3D0C8u, {objects, begin + count * 4u, end});
        else call_set(rt, ctx, 0x08C3D298u, {objects, end, count - size, frame.at(4u)});
        std::uint32_t total = 0u;
        if (signed_of(count) > 0) {
            std::uint32_t cursor = list;
            for (std::uint32_t index = 0u; index != count; ++index) {
                const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {0x14u});
                call_set(rt, ctx, 0x08AD5590u, {block});
                put(rt, word(rt, objects) + index * 4u, block);
                call_set(rt, ctx, 0x08B37640u, {frame.at(0x408u), kFormat, frame.at(8u), word(rt, cursor)});
                cursor += 4u;
                if (call_set(rt, ctx, 0x08AD5460u, {block, frame.at(0x408u)}) != 0u) {
                    call_set(rt, ctx, 0x08AD542Cu, {block});
                    total += call_set(rt, ctx, 0x08ADC988u, {word(rt, block + 0x10u), 0u});
                }
            }
        }
        call_set(rt, ctx, 0x08AD36ACu, {entry, total});
        if (signed_of(count) > 0) {
            std::uint32_t running = 0u;
            for (std::uint32_t index = 0u; index != count; ++index) {
                const std::uint32_t object = word(rt, word(rt, objects) + index * 4u);
                const std::uint32_t resource = word(rt, object + 0x10u);
                const std::uint32_t resource_size = call_set(rt, ctx, 0x08ADC988u, {resource, text});
                call_set(rt, ctx, 0x08AC963Cu, {entry, resource, text, resource_size, index, running});
                running += resource_size;
            }
        }
    } else {
        entry = call_set(rt, ctx, 0x08AC9A68u, {name});
        const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {0x14u});
        call_set(rt, ctx, 0x08AD5590u, {block});
        if (call_set(rt, ctx, 0x08AD5460u, {block, name}) == 0u) {
            if (block != 0u) call_virtual_at(rt, ctx, block, 4u, {block});
            call_set(rt, ctx, 0x08AC9240u, {entry});
            ctx.gpr[2] = 0u;
            return;
        }
        call_set(rt, ctx, 0x08AD542Cu, {block});
        const std::uint32_t resource = word(rt, block + 0x10u);
        const std::uint32_t resource_size = call_set(rt, ctx, 0x08ADC988u, {resource, text});
        call_set(rt, ctx, 0x08AD36ACu, {entry, resource_size});
        put(rt, frame.at(0u), block);
        const std::uint32_t objects = entry + 0x30u;
        std::uint32_t end = word(rt, objects + 4u);
        if (end == word(rt, objects + 8u)) {
            call_set(rt, ctx, 0x08C3D12Cu, {objects, end, frame.at(0u)});
        } else {
            if (end != 0u) {
                put(rt, end, block);
                end = word(rt, objects + 4u);
            }
            put(rt, objects + 4u, end + 4u);
        }
        call_set(rt, ctx, 0x08AC963Cu, {entry, resource, text, resource_size, 0u, 0u});
    }
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, entry + 0x28u, self);
    put(rt, entry + 0x2Cu, entry);
    ctx.gpr[2] = entry + 0x28u;
}
// func_08A270AC(self): a name value (func_08A69B3C(tmp, 0x08CAB3D8)) and a 56-byte block (func_08A5BC20(0x38, 4)) go through
// func_08A7E914(block, tmp) and func_08A76AB4(self, &block) (the block pointer stored at frame +4 first); the name is destroyed.
// Then 16 handlers are registered on the checked object *self with func_08B86FB0(*self, name, handler): name literals
// 0x08CAB3F0.. paired with the code addresses 0x08A26E98.. in the table below. Returns self.
void func_08A270AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAB3D8u});
    const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call_set(rt, ctx, 0x08A7E914u, {block, frame.at(0u)});
    put(rt, frame.at(4u), block);
    call_set(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    call_set(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    static constexpr std::uint32_t kHandlers[16][2] = {
        {0x08CAB3F0u, 0x08A26E98u}, {0x08CAB3F8u, 0x08A26EA0u}, {0x08CAB3FCu, 0x08A26EA8u}, {0x08CAB404u, 0x08A2741Cu},
        {0x08CAB410u, 0x08A27460u}, {0x08CAB420u, 0x08A27808u}, {0x08CAB42Cu, 0x08A274A8u}, {0x08CAB438u, 0x08A274F0u},
        {0x08CAB444u, 0x08A26EB0u}, {0x08CAB454u, 0x08A26F30u}, {0x08CAB460u, 0x08A27538u}, {0x08CAB470u, 0x08A26EC4u},
        {0x08CAB480u, 0x08A27610u}, {0x08CAB490u, 0x08A26E28u}, {0x08CAB4A0u, 0x08A276E8u}, {0x08CAB4B0u, 0x08A277C0u}};
    for (const auto &handler : kHandlers) {
        const std::uint32_t registry = checked(rt, ctx, word(rt, self), 0x08CAB3E8u);
        call_set(rt, ctx, 0x08B86FB0u, {registry, handler[0], handler[1]});
    }
    ctx.gpr[2] = self;
}
// func_08A54B50(out, source, context): builds a value object into `out` (returned). With source->+0x58 set: an offset
// s1 = context->+0x1C (or checked context->+0x18's +0xC), the owner context->+0x14's virtual slot 0x120 gives a length
// and func_08A950D0(tmp, s1, length, 16) a record whose slots 0xDC / 0xD8 give two numbers; a 24-byte block
// (func_08A5BC20) is set up by func_08A56018, wrapped (func_08A5BAB8, func_08A52AA8) and func_08A57B54(res, wrap, wrap2,
// number) builds the result, taken by func_08A56974 and assigned to out (func_08A76ABC). With the byte clear: for every
// node of source's circular list (from source->+0x44 to the sentinel source + 0x3C, step func_08B5F16C) a 24-byte object
// (func_08A76ACC, vtable 0x08CB6B88, func_08A6972C copying node->+0x10) joins out's value list through func_08A57B54 /
// virtual slots 0xF0 / 0xA0. Temporaries are destroyed on the way out.
void func_08A54B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t context = ctx.gpr[6];
    GuestFrame frame(ctx, 0x70u);
    if (byte_u(rt, source + 0x58u) != 0u) {
        std::uint32_t base = word(rt, context + 0x1Cu);
        if (base == 0u) base = word(rt, checked(rt, ctx, word(rt, context + 0x18u), 0x08CAF540u) + 0xCu);
        const std::uint32_t owner = checked(rt, ctx, word(rt, context + 0x14u), 0x08CAF548u);
        const std::uint32_t length = call_virtual_at(rt, ctx, owner, 0x120u, {owner});
        call_set(rt, ctx, 0x08A950D0u, {frame.at(0x20u), base, length, 0x10u});
        std::uint32_t record = checked(rt, ctx, word(rt, frame.at(0x20u)), 0x08CAF5F8u);
        const std::uint32_t first = call_virtual_at(rt, ctx, record, 0xDCu, {record, 0u});
        record = checked(rt, ctx, word(rt, frame.at(0x20u)), 0x08CAF5F8u);
        const std::uint32_t second = call_virtual_at(rt, ctx, record, 0xD8u, {record});
        const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call_set(rt, ctx, 0x08A56018u, {block, first, second, 0u, 0u});
        put(rt, frame.at(4u), block);
        call_set(rt, ctx, 0x08A5BAB8u, {frame.at(0x1Cu), frame.at(4u)});
        put(rt, frame.at(0x14u), source);
        call_set(rt, ctx, 0x08A52AA8u, {frame.at(0x18u), frame.at(0x14u)});
        call_set(rt, ctx, 0x08A57B54u, {frame.at(0x10u), frame.at(0x18u), frame.at(0x1Cu), first});
        const std::uint32_t built = checked(rt, ctx, word(rt, frame.at(0x10u)), 0x08CAF5E0u);
        call_set(rt, ctx, 0x08A56974u, {built});
        call_set(rt, ctx, kDestroy, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A76ABCu, {out, frame.at(0x20u)});
        call_set(rt, ctx, kDestroy, {frame.at(0x18u)});
        call_set(rt, ctx, kDestroy, {frame.at(0x1Cu)});
        call_set(rt, ctx, kDestroy, {frame.at(0x20u)});
        ctx.gpr[2] = out;
        return;
    }
    call_set(rt, ctx, 0x08A813F4u, {frame.at(0x18u)});
    std::uint32_t node = word(rt, source + 0x44u);
    const std::uint32_t sentinel = source + 0x3Cu;
    put(rt, frame.at(0x30u), sentinel);
    if (sentinel != node) {
        put(rt, frame.at(0x34u), context + 0x18u);
        do {
            const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
            call_set(rt, ctx, 0x08A76ACCu, {block});
            put(rt, block, 0x08CB6B88u);
            call_set(rt, ctx, 0x08A6972Cu, {block + 0x14u, node + 0x10u});
            put(rt, frame.at(0u), block);
            call_set(rt, ctx, 0x08A76AB4u, {frame.at(0xCu), frame.at(0u)});
            call_set(rt, ctx, 0x08A76ABCu, {frame.at(0x1Cu), frame.at(0xCu)});
            call_set(rt, ctx, kDestroy, {frame.at(0xCu)});
            const std::uint32_t slot = node + 0x14u;
            const std::uint32_t delta = word(rt, checked(rt, ctx, word(rt, slot), 0x08CAF594u) + 0x10u);
            std::uint32_t total = word(rt, context + 0x1Cu);
            if (total == 0u) total = word(rt, checked(rt, ctx, word(rt, context + 0x18u), 0x08CAF540u) + 0xCu);
            total += delta;
            const std::uint32_t entry = checked(rt, ctx, word(rt, slot), 0x08CAF594u);
            call_set(rt, ctx, 0x08A57B54u, {frame.at(8u), entry + 0xCu, word(rt, frame.at(0x34u)), total});
            const std::uint32_t built = checked(rt, ctx, word(rt, frame.at(8u)), 0x08CAF5E0u);
            call_virtual_at(rt, ctx, built, 0xF0u, {frame.at(0x20u), built});
            call_set(rt, ctx, kDestroy, {frame.at(8u)});
            const std::uint32_t list = checked(rt, ctx, word(rt, frame.at(0x18u)), 0x08CAF604u);
            call_virtual_at(rt, ctx, list, 0xA0u, {list, frame.at(0x1Cu), frame.at(0x20u)});
            node = call_set(rt, ctx, 0x08B5F16Cu, {node});
            call_set(rt, ctx, kDestroy, {frame.at(0x20u)});
            call_set(rt, ctx, kDestroy, {frame.at(0x1Cu)});
        } while (word(rt, frame.at(0x30u)) != node);
    }
    call_set(rt, ctx, 0x08A76ABCu, {out, frame.at(0x18u)});
    call_set(rt, ctx, kDestroy, {frame.at(0x18u)});
    ctx.gpr[2] = out;
}
// func_08B71394(a_lo, a_hi, b_lo, b_hi): libgcc's soft-float double multiply (_fpmul_parts + pack): both doubles are
// unpacked by func_08B72314 into frame records {class, sign, exponent, fraction}. NaN, infinity and zero operands return
// the corresponding record (sign = signs differ; inf x 0 gives the NaN record 0x08C966B0) through the packer func_08B72030.
// Otherwise the 64 x 64-bit fraction product is built from four 32 x 32 multiplies, the exponents added (+4), the 128-bit
// result is shifted right while its high word exceeds 0x1FFFFFFF (a dropped 1 bit sets the top bit of the low half) or
// left until above 0x0FFFFFFF, the round-to-even fix-up on the low byte 0x80 applied and the result packed (v0:v1 = the double).
void func_08B71394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const std::uint32_t a = frame.at(0x10u);
    const std::uint32_t b = frame.at(0x28u);
    const std::uint32_t result = frame.at(0x40u);
    put(rt, frame.at(0u), ctx.gpr[4]);
    put(rt, frame.at(4u), ctx.gpr[5]);
    put(rt, frame.at(8u), ctx.gpr[6]);
    put(rt, frame.at(0xCu), ctx.gpr[7]);
    call_set(rt, ctx, 0x08B72314u, {frame.at(0u), a});
    call_set(rt, ctx, 0x08B72314u, {frame.at(8u), b});
    const std::uint32_t class_a = word(rt, a);
    const std::uint32_t class_b = word(rt, b);
    // The returned record takes the sign "the signs differ".
    const auto sign_of_product = [&](std::uint32_t record) {
        put(rt, record + 4u, word(rt, a + 4u) != word(rt, b + 4u) ? 1u : 0u);
        call_set(rt, ctx, 0x08B72030u, {record});
    };
    if (class_a < 2u) return sign_of_product(a);
    if (class_b < 2u) return sign_of_product(b);
    if (class_a == 4u) {
        if (class_b == 2u) return void(call_set(rt, ctx, 0x08B72030u, {0x08C966B0u}));
        return sign_of_product(a);
    }
    if (class_b == 4u) {
        if (class_a == 2u) return void(call_set(rt, ctx, 0x08B72030u, {0x08C966B0u}));
        return sign_of_product(b);
    }
    if (class_a == 2u) return sign_of_product(a);
    if (class_b == 2u) return sign_of_product(b);
    const std::uint32_t a_low = word(rt, a + 0x10u);
    const std::uint32_t a_high = word(rt, a + 0x14u);
    const std::uint32_t b_low = word(rt, b + 0x10u);
    const std::uint32_t b_high = word(rt, b + 0x14u);
    const std::uint64_t cross_one = static_cast<std::uint64_t>(b_low) * a_high;
    const std::uint64_t cross_two = static_cast<std::uint64_t>(a_low) * b_high;
    const std::uint64_t top = static_cast<std::uint64_t>(b_high) * a_high;
    const std::uint64_t bottom = static_cast<std::uint64_t>(b_low) * a_low;
    const std::uint32_t one_low = static_cast<std::uint32_t>(cross_one);
    const std::uint32_t one_high = static_cast<std::uint32_t>(cross_one >> 32);
    const std::uint32_t two_low = static_cast<std::uint32_t>(cross_two);
    const std::uint32_t two_high = static_cast<std::uint32_t>(cross_two >> 32);
    const std::uint32_t top_low = static_cast<std::uint32_t>(top);
    const std::uint32_t top_high = static_cast<std::uint32_t>(top >> 32);
    const std::uint32_t bottom_low = static_cast<std::uint32_t>(bottom);
    const std::uint32_t bottom_high = static_cast<std::uint32_t>(bottom >> 32);
    const std::uint32_t middle_low = two_low + one_low;
    const std::uint32_t middle_sum = two_high + one_high;
    const std::uint32_t middle_high = (middle_low < two_low ? 1u : 0u) + middle_sum;
    // Carry out of the 64-bit middle sum (it is worth 2^32 in the high product).
    std::uint32_t carry_count_low = 0u;
    std::uint32_t carry_count_high = 0u;
    if (middle_high < two_high || (middle_high == two_high && middle_low < two_low)) carry_count_high = 1u;
    std::uint32_t low_low = bottom_low;
    std::uint32_t low_high = bottom_high + middle_low;
    if (low_high < bottom_high) {
        const std::uint32_t incremented = carry_count_low + 1u;
        carry_count_high = (incremented < carry_count_low ? 1u : 0u) + carry_count_high;
        carry_count_low = incremented;
    }
    const std::uint32_t partial = top_low + middle_high;
    std::uint32_t high_low = carry_count_low + partial;
    std::uint32_t high_high = carry_count_high + (top_high + (partial < top_low ? 1u : 0u));
    high_high = (high_low < carry_count_low ? 1u : 0u) + high_high;
    std::uint32_t exponent = word(rt, a + 8u) + word(rt, b + 8u) + 4u;
    put(rt, result + 4u, (word(rt, a + 4u) ^ word(rt, b + 4u)) != 0u ? 1u : 0u);
    put(rt, result + 8u, exponent);
    if (0x1FFFFFFFu < high_high) {
        bool again;
        do {
            const std::uint32_t dropped = high_low & 1u;
            const std::uint32_t shifted_low = (high_high << 31) | (high_low >> 1);
            const std::uint32_t shifted_high = high_high >> 1;
            again = 0x1FFFFFFFu < shifted_high;
            const std::uint32_t carried = low_high << 31;
            high_low = shifted_low;
            high_high = shifted_high;
            ++exponent;
            if (dropped != 0u) {
                low_low = carried | (low_low >> 1);
                low_high = 0x80000000u | (low_high >> 1);
            }
        } while (again);
        put(rt, result + 8u, exponent);
    }
    if (!(0x0FFFFFFFu < high_high)) {
        exponent = word(rt, result + 8u);
        bool again;
        do {
            const std::uint32_t from_high_low = high_low >> 31;
            const std::uint32_t from_low_low = low_low >> 31;
            const std::uint32_t new_high = (high_high << 1) | from_high_low;
            const std::uint32_t new_low_high = (low_high << 1) | from_low_low;
            std::uint32_t new_low = high_low << 1;
            const std::uint32_t new_low_low = low_low << 1;
            --exponent;
            if (signed_of(low_high) < 0) new_low |= 1u;
            high_low = new_low;
            high_high = new_high;
            again = !(0x0FFFFFFFu < high_high);
            low_low = new_low_low;
            low_high = new_low_high;
        } while (again);
        put(rt, result + 8u, exponent);
    }
    if ((high_low & 0xFFu) == 0x80u && (high_low & 0x100u) == 0u && (low_low | low_high) != 0u) {
        const std::uint32_t sum = high_low + 0x80u;
        high_high = (sum < high_low ? 1u : 0u) + high_high;
        high_low = sum & ~0xFFu;
    }
    put(rt, result + 0x10u, high_low);
    put(rt, result + 0x14u, high_high);
    put(rt, result, 3u);
    call_set(rt, ctx, 0x08B72030u, {result, 0u});
}
// func_08BBAA74(self, actor): returns 0 when self->+8 (the world object) is null. Else graphics set-up calls
// (func_08B56790, func_08B55140) and, with pos = func_08AF26F0(actor), dir = func_08AF2724(actor), the world's +0x68 value
// goes through func_08AF8904. For each of the n elements of self->+0xC (virtual slot 8 count, slot 0xC fills an index half at
// frame +0x1C and a point pointer at +0x24) the record world->+0xA4[world->+0x30[idx].half(+0x2C)] is tested: the squared
// distance from pos must not exceed (0.0001-scale)^2 x record->+0x20^2 and the dot with dir must not be below -2 x +0x20. A
// passing one builds a transform (func_08B4B114 with the point, a plane height from the plane at frame +0x28,
// func_08AF52E4 distance; when positive func_08B5894C(-0.02 x d), func_08B569A0, func_08AF5394, func_08B566BC x2, func_08B56364
// (-record +0x24 / +0x28 / +0x2C), func_08AF9E88(world, idx * 2 + 1, value, 0), func_08B56940, func_08B5894C(0)) and always
// func_08B569A0, func_08B566BC, func_08B56364 (negated record fields), func_08AF9E88(world, idx * 2, value, func_08AF2954(actor))
// and func_08B56940. Last func_08AF8434(world).
void func_08BBAA74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t actor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x160u);
    if (word(rt, self + 8u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B56790u, {1u, frame.at(0x3Cu), 0u, 0u});
    call_set(rt, ctx, 0x08B55140u, {0x65u, 0xDu, frame.at(0xCu)});
    const float scale = float_at(rt, 0x08CE9ECCu);
    const float scale_squared = psp_mul(scale, scale);
    const std::uint32_t position = call_set(rt, ctx, 0x08AF26F0u, {actor});
    const std::uint32_t direction = call_set(rt, ctx, 0x08AF2724u, {actor});
    const std::uint32_t value = word(rt, word(rt, self + 8u) + 0x68u);
    call_set(rt, ctx, 0x08AF8904u, {word(rt, self + 8u), value});
    const std::uint32_t list = word(rt, self + 0xCu);
    const std::uint32_t count = call_virtual_at(rt, ctx, list, 8u, {list});
    if (signed_of(count) > 0) {
        const std::uint32_t y_slot = position + 4u;
        const std::uint32_t z_slot = position + 8u;
        for (std::uint32_t index = 0u; index != count; ++index) {
            const std::uint32_t elements = word(rt, self + 0xCu);
            call_virtual_at(rt, ctx, elements, 0xCu, {elements, index, frame.at(0x1Cu)});
            const std::uint32_t world = word(rt, self + 8u);
            const std::uint32_t element = sext16(half_u(rt, frame.at(0x1Cu)));
            const std::uint32_t point = word(rt, frame.at(0x24u));
            const std::uint32_t row = element * 96u + word(rt, world + 0x30u);
            const std::uint32_t record = word(rt, word(rt, world + 0xA4u) + (sext16(half_u(rt, row + 0x2Cu)) << 2));
            const float dx = float_at(rt, point) - float_at(rt, position);
            const float dy = float_at(rt, point + 4u) - float_at(rt, y_slot);
            const float dz = float_at(rt, point + 8u) - float_at(rt, z_slot);
            const float radius = float_at(rt, record + 0x20u);
            const float distance_squared = (psp_mul(dx, dx) + psp_mul(dy, dy)) + psp_mul(dz, dz);
            const float limit = psp_mul(scale_squared, psp_mul(radius, radius));
            if (limit < distance_squared) continue;
            const float along = (psp_mul(dx, float_at(rt, direction)) + psp_mul(dy, float_at(rt, direction + 4u))) + psp_mul(dz, float_at(rt, direction + 8u));
            if (along < psp_mul(radius, -2.0f)) continue;
            const std::uint32_t box = word(rt, frame.at(0x20u));
            const std::uint32_t pointer_x = record + 0x24u;
            const std::uint32_t pointer_y = record + 0x28u;
            const std::uint32_t pointer_z = record + 0x2Cu;
            put(rt, frame.at(0x2Cu), word(rt, box));
            put(rt, frame.at(0x30u), word(rt, box + 4u));
            put(rt, frame.at(0x34u), word(rt, box + 8u));
            put(rt, frame.at(0x38u), word(rt, box + 0xCu));
            put(rt, frame.at(0x110u), pointer_x);
            put(rt, frame.at(0x104u), pointer_y);
            put(rt, frame.at(0x100u), pointer_z);
            call_setf(rt, ctx, 0x08B4B114u, {frame.at(0x2Cu), frame.at(0x80u)}, {float_at(rt, point), float_at(rt, point + 4u), float_at(rt, point + 8u)});
            const std::uint32_t plane = word(rt, frame.at(0x28u));
            const float height = -((psp_mul(float_at(rt, plane), float_at(rt, point)) + psp_mul(float_at(rt, plane + 8u), float_at(rt, point + 8u))) +
                                   float_at(rt, plane + 0xCu)) /
                                 float_at(rt, plane + 4u);
            put_float(rt, frame.at(0u), float_at(rt, point));
            put_float(rt, frame.at(4u), height);
            put_float(rt, frame.at(8u), float_at(rt, point + 8u));
            call_set(rt, ctx, 0x08AF52E4u, {plane, frame.at(0u), frame.at(0x3Cu)});
            const float gap = ctx.fpr[0];
            if (0.0f < gap) {
                call_setf(rt, ctx, 0x08B5894Cu, {}, {psp_mul(gap, std::bit_cast<float>(0xBCA3D70Au))});
                call_set(rt, ctx, 0x08B569A0u, {});
                call_set(rt, ctx, 0x08AF5394u, {frame.at(0xC0u), frame.at(0xCu), word(rt, frame.at(0x28u))});
                call_set(rt, ctx, 0x08B566BCu, {frame.at(0xC0u)});
                call_set(rt, ctx, 0x08B566BCu, {frame.at(0x80u)});
                call_setf(rt, ctx, 0x08B56364u, {}, {-float_at(rt, record + 0x24u), -float_at(rt, record + 0x28u), -float_at(rt, record + 0x2Cu)});
                const std::uint32_t slot = sext16(half_u(rt, frame.at(0x1Cu)));
                call_set(rt, ctx, 0x08AF9E88u, {word(rt, self + 8u), (slot << 1) + 1u, value, 0u});
                call_set(rt, ctx, 0x08B56940u, {});
                call_setf(rt, ctx, 0x08B5894Cu, {}, {0.0f});
            }
            call_set(rt, ctx, 0x08B569A0u, {});
            call_set(rt, ctx, 0x08B566BCu, {frame.at(0x80u)});
            call_setf(rt, ctx, 0x08B56364u, {},
                      {-float_at(rt, word(rt, frame.at(0x110u))), -float_at(rt, word(rt, frame.at(0x104u))), -float_at(rt, word(rt, frame.at(0x100u)))});
            const std::uint32_t slot = sext16(half_u(rt, frame.at(0x1Cu)));
            const std::uint32_t current_world = word(rt, self + 8u);
            const std::uint32_t extra = call_set(rt, ctx, 0x08AF2954u, {actor});
            call_set(rt, ctx, 0x08AF9E88u, {current_world, slot << 1, value, extra});
            call_set(rt, ctx, 0x08B56940u, {});
        }
    }
    call_set(rt, ctx, 0x08AF8434u, {word(rt, self + 8u)});
}
} // namespace hot_batch_115
} // namespace gt::game

#define HOT115(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_115::name, gt::ReturnKind::kind)
// HOT115(0x08AD0C9Cu, func_08AD0C9C, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08B13388u, func_08B13388, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08B1554Cu, func_08B1554C, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08C4C0A0u, func_08C4C0A0, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08AEE144u, func_08AEE144, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08C0E874u, func_08C0E874, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08AD90ACu, func_08AD90AC, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x088175B8u, func_088175B8, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08AC9CC8u, func_08AC9CC8, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08A270ACu, func_08A270AC, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT115(0x08A54B50u, func_08A54B50, Word);  // batch 115: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT115(0x08B71394u, func_08B71394, DoubleWord);
// HOT115(0x08BBAA74u, func_08BBAA74, Word);  // unregistered 2026-11-05: with the batch-329 set the synthetic gate (dealer,race)
// deterministically faults the decompiled run at 0x0002594C where the original returns (a0=0x09492F20 a1=0x09EDBAB8). The
// function reads frame +0x20 (lw 0x20($sp) at 08BBAC24, then 4 words from it) and never writes it: suspected stale-stack
// read (FINDINGS: "A callee can read a stale stack slot", func_0894D484). Route cases were equal (15 per route).
