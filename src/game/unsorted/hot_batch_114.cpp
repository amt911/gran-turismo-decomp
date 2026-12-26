// Hot batch 114: functions of 141-185 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_114 {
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
// The virtual call as the compiler wrote it with the registers swapped: `lw v0, 0(obj); lw v1, slot(v0); jalr v1`.
inline std::uint32_t call_virtual_v1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// A word read at any alignment (the original's lwl/lwr pair), little-endian.
inline std::uint32_t word_unaligned(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | (byte_u(rt, address + 1u) << 8) | (byte_u(rt, address + 2u) << 16) | (byte_u(rt, address + 3u) << 24);
}

// A word stored at any alignment (the original's swl/swr pair), little-endian.
inline void put_unaligned(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (std::uint32_t index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}
// Copies `bytes` (a multiple of 16) from `source` (any alignment) to the aligned `destination`, 16 bytes at a time: four
// words loaded, then four stored.
inline void copy_blocks(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t bytes) {
    for (std::uint32_t offset = 0u; offset != bytes; offset += 16u) {
        const std::uint32_t a = word_unaligned(rt, source + offset);
        const std::uint32_t b = word_unaligned(rt, source + offset + 4u);
        const std::uint32_t c = word_unaligned(rt, source + offset + 8u);
        const std::uint32_t d = word_unaligned(rt, source + offset + 12u);
        put(rt, destination + offset, a);
        put(rt, destination + offset + 4u, b);
        put(rt, destination + offset + 8u, c);
        put(rt, destination + offset + 12u, d);
    }
}
// wsbw: the bytes of a word reversed.
inline std::uint32_t bswap32(std::uint32_t value) { return __builtin_bswap32(value); }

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


// func_088DC974(self, mode): nothing for mode 0. With n = func_088D9F80(self) the halfword indices 0..n-1 go to a frame
// array, which a selection pass orders: an index i scores v + 1000 x v (v = func_088D4D14(self + 4, i) after
// func_088DAA64(self, i); the 1000 x v part only for v > 0), plus 1000000 when func_088DC90C(self, i) is 0 or 2000000 when it
// is 3. For each position the entry there is swapped with a later one whose score differs when "first < later" differs
// from (mode is not 2 or 4). Last, the inverse permutation (stored at the byte-swapped position) goes to a second frame array
// (frame +8) handed to func_088D4D48(self + 4, array).
void func_088DC974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t mode = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (mode == 0u) return;
    const bool descending = mode != 2u && mode != 4u;
    const std::uint32_t table = frame.at(0u);
    const std::uint32_t inverse = frame.at(8u);
    const std::uint32_t side = self + 4u;
    const auto count = [&]() { return call_set(rt, ctx, 0x088D9F80u, {self}); };
    const auto score = [&](std::uint32_t index) {
        const std::uint32_t base = call_set(rt, ctx, 0x088DAA64u, {self, index});
        const std::uint32_t value = call_set(rt, ctx, 0x088D4D14u, {side, index});
        std::uint32_t result = base;
        if (signed_of(value) > 0) result += value * 1000u;
        const std::uint32_t kind = call_set(rt, ctx, 0x088DC90Cu, {self, index});
        if (kind == 0u) result += 1000000u;
        else if (kind == 3u) result += 2000000u;
        return result;
    };
    const std::uint32_t total = count();
    for (std::int32_t index = 0; index < signed_of(total); ++index) put16(rt, table + static_cast<std::uint32_t>(index) * 2u, static_cast<std::uint32_t>(index));
    std::uint32_t cursor = table;
    std::uint32_t first = 0u;
    while (signed_of(first) < signed_of(count() - 1u)) {
        std::uint32_t held = sext16(half_u(rt, cursor));
        std::uint32_t best = score(held);
        const std::uint32_t next = first + 1u;
        std::uint32_t walk = table + next * 2u;
        for (std::uint32_t other = next; signed_of(other) < signed_of(count()); ++other, walk += 2u) {
            const std::uint32_t candidate = sext16(half_u(rt, walk));
            const std::uint32_t value = score(candidate);
            if (best == value) continue;
            if ((descending ? 1u : 0u) == (signed_of(best) < signed_of(value) ? 1u : 0u)) continue;
            best = value;
            put16(rt, cursor, candidate);
            put16(rt, walk, held);
            held = candidate;
        }
        cursor += 2u;
        first = next;
    }
    std::uint32_t source = table;
    for (std::uint32_t index = 0u; signed_of(index) < signed_of(count()); ++index, source += 2u) {
        const std::uint32_t swapped = ((index & 0x00FF00FFu) << 8) | ((index >> 8) & 0x00FF00FFu);
        put16(rt, inverse + (sext16(half_u(rt, source)) << 1), swapped);
    }
    call_set(rt, ctx, 0x088D4D48u, {side, inverse});
}

// func_089C8C70(self, a, b): under the lock 0x08CF4E98 a lookup-or-insert in the tree at self + 0x48 (end node self + 0x4C)
// keyed by a string. The key is formatted (func_08B3767C into a 0x80-byte frame buffer from the template 0x08CA6664,
// *a, *b and func_08B49634(word 0x08D69524)) into a string (func_08B85EB8); func_08C00DB4(tree, key) finds it; only
// when absent the value object func_089F0AA4 / func_089F0AF4 is built, the key string made again, and the lower bound
// (func_08C00D14) compared with it (length-limited func_08B36170, then lengths); when not already there the entry is
// inserted (func_08C0195C with a pair built by func_08B88F44 / func_089F09EC) and the value object assigned to the
// entry's +0x14 (func_08A5BAD8) unless it already is it.
void func_089C8C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5];
    const std::uint32_t b = ctx.gpr[6];
    GuestFrame frame(ctx, 0xE0u);
    constexpr std::uint32_t kEmpty = 0x08D74FD0u;
    constexpr std::uint32_t kFree = 0x08B8542Cu;
    constexpr std::uint32_t kLockWord = 0x08CF4E98u;
    const std::uint32_t tree = self + 0x48u;
    const std::uint32_t end = self + 0x4Cu;
    const std::uint32_t buffer = frame.at(0x28u);
    const std::uint32_t key_slot = frame.at(0x10u);
    call_set(rt, ctx, kLock, {kLockWord});
    const std::uint32_t extra = call_set(rt, ctx, 0x08B49634u, {word(rt, 0x08D69524u)});
    const std::uint32_t first = word(rt, a);
    const std::uint32_t second = word(rt, b);
    call_set(rt, ctx, 0x08B3767Cu, {buffer, 0x80u, 0x08CA6664u, first, extra, second});
    call_set(rt, ctx, 0x08B85EB8u, {key_slot, buffer, frame.at(4u)});
    const std::uint32_t found = call_set(rt, ctx, 0x08C00DB4u, {tree, key_slot});
    release_string(rt, ctx, key_slot, kEmpty, kFree, frame.at(2u));
    if (end == found) {
        const std::uint32_t value = frame.at(0x14u);
        const std::uint32_t key = frame.at(0xCu);
        call_set(rt, ctx, 0x089F0AA4u, {value});
        const std::uint32_t value_word = word(rt, value);
        if (value_word == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA638Cu});
        call_set(rt, ctx, 0x089F0AF4u, {value_word, buffer});
        call_set(rt, ctx, 0x08B85EB8u, {key, buffer, frame.at(3u)});
        std::uint32_t hint = call_set(rt, ctx, 0x08C00D14u, {tree, key});
        std::uint32_t entry = hint;
        bool insert = true;
        if (end != hint) {
            const std::uint32_t key_length = word(rt, word(rt, key) - 0xCu);
            const std::uint32_t node_length = word(rt, word(rt, hint + 0x10u) - 0xCu);
            const std::uint32_t common = node_length < key_length ? node_length : key_length;
            std::int32_t order = signed_of(key_length - node_length);
            const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {word(rt, key), word(rt, hint + 0x10u), common});
            if (compared != 0u) order = signed_of(compared);
            insert = order < 0;
        }
        if (insert) {
            const std::uint32_t scratch = frame.at(8u);
            const std::uint32_t pair_key = frame.at(0x20u);
            const std::uint32_t pair = frame.at(0x24u);
            call_set(rt, ctx, 0x089F0AA4u, {scratch});
            call_set(rt, ctx, 0x08B88F44u, {pair_key, key});
            call_set(rt, ctx, 0x089F09ECu, {pair, scratch});
            entry = call_set(rt, ctx, 0x08C0195Cu, {tree, hint, pair_key});
            call_set(rt, ctx, kDestroy, {pair});
            release_string(rt, ctx, pair_key, kEmpty, kFree, frame.at(1u));
            call_set(rt, ctx, kDestroy, {scratch});
        }
        if (entry + 0x14u != value) call_set(rt, ctx, kAssign, {entry + 0x14u, word(rt, value)});
        release_string(rt, ctx, key, kEmpty, kFree, frame.at(0u));
        call_set(rt, ctx, kDestroy, {value});
    }
    call_set(rt, ctx, kUnlock, {kLockWord});
}

// func_08B0B8CC(self, source): func_08B0B630(self); a reader object in the frame (func_08B0CC04) is opened on `source`
// (func_08B0C9AC with a {1, self->+0xC, self->+0x10} record when the byte self->+8 is set, else func_08B0C99C). When it
// opened (frame word +0x54 = 0): the first 16 bytes (func_08B0C650) must read as 0x33627067 after a byte swap; then a
// second 16-byte header is read, its size field (byte-swapped) allocated (func_08B2B4D8(0x10, size)), the 32 header bytes
// stored in it (any alignment), the remainder read into the block (func_08B0C650), func_08B0B508 and, for each of
// the byte-swapped count of entries at block +0xC, a (word, size rounded up to 16) pair read (func_08B0C650);
// func_08B0B1F8(block, block); self->+4 = block, self->+0 = 0. Then func_08B0C778; and when self->+0 or self->+4 and the
// callback self->+0x14 are set, that callback runs as (self, i) for i below the entry count (self->+0 ? its +0xC :
// byte-swapped +0xC of self->+4) read again every time. Ends with func_08B0C808(reader).
void func_08B0B8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x190u);
    const std::uint32_t reader = frame.at(0x50u);
    const auto finish = [&]() { call_set(rt, ctx, 0x08B0C808u, {reader}); };
    call_set(rt, ctx, 0x08B0B630u, {self});
    call_set(rt, ctx, 0x08B0CC04u, {reader});
    if (byte_u(rt, self + 8u) != 0u) {
        const std::uint32_t record = frame.at(0x20u);
        const std::uint32_t last = word(rt, self + 0x10u);
        put(rt, record, 1u);
        put(rt, record + 4u, word(rt, self + 0xCu));
        put(rt, record + 8u, last);
        call_set(rt, ctx, 0x08B0C9ACu, {reader, source, record, last});
    } else {
        call_set(rt, ctx, 0x08B0C99Cu, {reader, source, 0u, 0u});
    }
    if (word(rt, frame.at(0x54u)) != 0u) return finish();
    const std::uint32_t header = frame.at(0x2Cu);
    const std::uint32_t request = frame.at(0x18u);
    put(rt, request, header);
    put(rt, request + 4u, 0x10u);
    call_set(rt, ctx, 0x08B0C650u, {reader, request});
    if (bswap32(word(rt, header)) == 0x33627067u) {
        const std::uint32_t second = frame.at(0x3Cu);
        const std::uint32_t request2 = frame.at(0x10u);
        put(rt, request2, second);
        put(rt, request2 + 4u, 0x10u);
        call_set(rt, ctx, 0x08B0C650u, {reader, request2});
        std::uint32_t size = bswap32(word(rt, frame.at(0x44u)));
        const std::uint32_t block = call_set(rt, ctx, 0x08B2B4D8u, {0x10u, size});
        const std::uint32_t values[8] = {word(rt, frame.at(0x2Cu)), word(rt, frame.at(0x30u)), word(rt, frame.at(0x34u)), word(rt, frame.at(0x38u)),
                                         word(rt, frame.at(0x3Cu)), word(rt, frame.at(0x40u)), word(rt, frame.at(0x44u)), word(rt, frame.at(0x48u))};
        for (std::uint32_t index = 0u; index < 8u; ++index) put_unaligned(rt, block + index * 4u, values[index]);
        std::uint32_t entry = block + 0x20u;
        size -= 0x20u;
        const std::uint32_t request3 = frame.at(8u);
        put(rt, request3 + 4u, size);
        put(rt, request3, entry);
        call_set(rt, ctx, 0x08B0C650u, {reader, request3});
        call_set(rt, ctx, 0x08B0B508u, {block});
        const std::uint32_t pair = frame.at(0u);
        for (std::int32_t index = 0; index < signed_of(bswap32(word(rt, block + 0xCu))); ++index) {
            const std::uint32_t amount = bswap32(word(rt, entry + 8u));
            const std::uint32_t tag = bswap32(word(rt, entry + 4u));
            entry += 0x10u;
            put(rt, pair, tag);
            put(rt, pair + 4u, (amount + 0xFu) & ~0xFu);
            call_set(rt, ctx, 0x08B0C650u, {reader, pair});
        }
        call_set(rt, ctx, 0x08B0B1F8u, {block, block});
        put(rt, self + 4u, block);
        put(rt, self, 0u);
    }
    call_set(rt, ctx, 0x08B0C778u, {reader});
    const std::uint32_t holder = word(rt, self);
    if (holder == 0u && word(rt, self + 4u) == 0u) return finish();
    if (word(rt, self + 0x14u) == 0u) return finish();
    for (std::uint32_t index = 0u;; ++index) {
        const std::uint32_t current = word(rt, self);
        const std::uint32_t count = current != 0u ? word(rt, current + 0xCu) : bswap32(word(rt, word(rt, self + 4u) + 0xCu));
        if (!(signed_of(index) < signed_of(count))) break;
        const std::uint32_t callback = word(rt, self + 0x14u);
        ctx.gpr[2] = callback;
        call_set(rt, ctx, callback, {self, index});
    }
    finish();
}

// func_088D2098(dest, source): copies fields of a packed record (source read at any alignment): byte +0, words +1 / +5 to
// dest +4 / +8, then 0xC0 bytes from +9 to dest +0xC, 0x40 from +0xC9 to dest +0xCC, 0xC0 from +0x109 to dest +0x14C, three
// words from +0x1C9 to dest +0x20C, one from +0x1D5 to +0x218, three from +0x1D9 to +0x220, four from +0x1E5 to +0x304. v0 = source + 0x1F5.
void func_088D2098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t dest = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    put8(rt, dest, byte_u(rt, source));
    put(rt, dest + 4u, word_unaligned(rt, source + 1u));
    put(rt, dest + 8u, word_unaligned(rt, source + 5u));
    copy_blocks(rt, dest + 0xCu, source + 9u, 0xC0u);
    copy_blocks(rt, dest + 0xCCu, source + 0xC9u, 0x40u);
    copy_blocks(rt, dest + 0x14Cu, source + 0x109u, 0xC0u);
    put(rt, dest + 0x20Cu, word_unaligned(rt, source + 0x1C9u));
    put(rt, dest + 0x210u, word_unaligned(rt, source + 0x1CDu));
    put(rt, dest + 0x214u, word_unaligned(rt, source + 0x1D1u));
    put(rt, dest + 0x218u, word_unaligned(rt, source + 0x1D5u));
    put(rt, dest + 0x220u, word_unaligned(rt, source + 0x1D9u));
    put(rt, dest + 0x224u, word_unaligned(rt, source + 0x1DDu));
    put(rt, dest + 0x228u, word_unaligned(rt, source + 0x1E1u));
    put(rt, dest + 0x304u, word_unaligned(rt, source + 0x1E5u));
    put(rt, dest + 0x308u, word_unaligned(rt, source + 0x1E9u));
    put(rt, dest + 0x30Cu, word_unaligned(rt, source + 0x1EDu));
    put(rt, dest + 0x310u, word_unaligned(rt, source + 0x1F1u));
    ctx.gpr[2] = source + 0x1F5u;
}

// func_08B6DFD0(x = f12, y = f13, iy = a0): the libm float tangent kernel (fdlibm's __kernel_tan shape) over the
// coefficients at 0x08CB6520..0x08CB6564; returns in f0. |x| below 2^-28: x itself (iy = 1), 1 / |x| (x = 0 and
// iy = -1; func_08B663A4 is the fabs) or -1 / x. |x| above 0.6744: x = (pi/4 - x) + (pi/4lo - y) with y = 0 first (sign
// folded). The odd polynomial gives w = x + r; iy = 1 returns w, otherwise -1 / w with the low 12 bits of w and of the
// quotient cleared (the usual correction); for the large range the closed form sign x (iy - 2 (x - (w w / (w + iy) - r))).
void func_08B6DFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    float x = ctx.fpr[12];
    float y = ctx.fpr[13];
    const std::uint32_t iy = ctx.gpr[4];
    const std::uint32_t hx = std::bit_cast<std::uint32_t>(x);
    const std::uint32_t ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto finish = [&](float result) { ctx.fpr[0] = result; };
    if (signed_of(ix) <= 0x317FFFFF) {
        if (ctx.fpu_float_to_word(x, 1u) == 0u) {
            if ((ix | (iy + 1u)) == 0u) {
                const float magnitude = call_setf(rt, ctx, 0x08B663A4u, {}, {x}).f0;
                return finish(constant(0x08CB6520u) / magnitude);
            }
            if (iy == 1u) return finish(x);
            return finish(constant(0x08CB6524u) / ctx.fpr[12]);
        }
    } else if (signed_of(ix) > 0x3F2CA13F) {
        if (signed_of(hx) < 0) {
            x = -x;
            y = -y;
        }
        const float high = constant(0x08CB6528u) - x;
        const float low = constant(0x08CB652Cu) - y;
        y = 0.0f;
        x = high + low;
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float odd = psp_mul(w, constant(0x08CB6548u));
    float even = psp_mul(w, constant(0x08CB6530u));
    odd = odd + constant(0x08CB654Cu);
    even = even + constant(0x08CB6534u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6550u);
    even = even + constant(0x08CB6538u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6554u);
    even = even + constant(0x08CB653Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6558u);
    even = even + constant(0x08CB6540u);
    odd = psp_mul(w, odd);
    const float xz = psp_mul(x, z);
    float tail = psp_mul(w, even);
    odd = odd + constant(0x08CB655Cu);
    tail = tail + constant(0x08CB6544u);
    odd = psp_mul(z, odd);
    tail = tail + odd;
    const float last = psp_mul(xz, constant(0x08CB6560u));
    float inner = psp_mul(xz, tail);
    inner = y + inner;
    float rest = psp_mul(z, inner);
    rest = y + rest;
    rest = rest + last;
    const float sum = x + rest;
    if (signed_of(ix) > 0x3F2CA13F) {
        const float step = static_cast<float>(signed_of(iy));
        const float sign = static_cast<float>(1 - ((signed_of(hx) >> 30) & 2));
        float quotient = psp_mul(sum, sum) / (sum + step);
        quotient = quotient - rest;
        quotient = x - quotient;
        quotient = psp_mul(quotient, constant(0x08CB6564u));
        const float inside = step + quotient;
        return finish(psp_mul(sign, inside));
    }
    if (iy == 1u) return finish(sum);
    float inverse = constant(0x08CB6524u) / sum;
    const float head = std::bit_cast<float>(std::bit_cast<std::uint32_t>(sum) & ~0xFFFu);
    float correction = head - x;
    correction = rest - correction;
    const float cut = std::bit_cast<float>(std::bit_cast<std::uint32_t>(inverse) & ~0xFFFu);
    float product = psp_mul(head, cut);
    const float scaled = psp_mul(correction, cut);
    product = product + constant(0x08CB6520u);
    product = product + scaled;
    inverse = psp_mul(inverse, product);
    finish(cut + inverse);
}

// func_088638A8(holder, a1) -> a tail jump to func_08863630(holder->+0, a1). (The code after its two instructions, from
// 0x088638B0, is a separate function that no jump of this one reaches.)
void func_088638A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08863630u, {word(rt, ctx.gpr[4])});
}

// func_08BBF0D0(vector, position, count, value): the libstdc++ vector::_M_fill_insert for 16-byte elements {string, word,
// word, word} (vector = {begin, end, capacity}). Nothing for count 0. With room: a frame element made from *value (string
// copy func_08B9432C, the three words copied); when more elements follow the position than count, the last `count` are
// copied up (func_08BBEF50), the earlier ones moved backward (string assign func_08B957D8 + the three words) and the gap
// filled (func_08BBD954); otherwise the surplus copies are made at the end (func_08BBEFC8), the tail copied after them
// (func_08BBF048) and the old gap filled; the frame string is released (empty rep 0x08D75298, free func_08B93554). Full: length
// checked (func_08B5ADDC(0x08CA0DC4) beyond 0x0FFFFFFF elements), a block of size + max(size, count) elements allocated
// (func_08B35DA0), front copied (func_08BBE8D0), count copies made (func_08BBE850), the rest copied, the old range destroyed
// (func_08BBEBE4) and freed (func_08B35254), the vector updated; v0 = block + bytes.
void func_08BBF0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t vector = ctx.gpr[4];
    const std::uint32_t position = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    if (count == 0u) return;
    if (static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - word(rt, vector + 4u)) >> 4) >= count) {
        const std::uint32_t copy = frame.at(0xCu);
        call_set(rt, ctx, 0x08B9432Cu, {copy, value});
        const std::uint32_t end = word(rt, vector + 4u);
        std::uint32_t after = static_cast<std::uint32_t>(signed_of(end - position) >> 4);
        put(rt, frame.at(0x10u), word(rt, value + 4u));
        put(rt, frame.at(0x14u), word(rt, value + 8u));
        put(rt, frame.at(0x18u), word(rt, value + 0xCu));
        if (count < after) {
            call_set(rt, ctx, 0x08BBEF50u, {end - count * 16u, end, end, frame.at(7u)});
            std::uint32_t source = end - count * 16u;
            after = static_cast<std::uint32_t>(signed_of(source - position) >> 4);
            put(rt, vector + 4u, word(rt, vector + 4u) + count * 16u);
            if (signed_of(after) > 0) {
                std::uint32_t target = end;
                for (std::uint32_t moved = 0u; moved != after; ++moved) {
                    target -= 0x10u;
                    source -= 0x10u;
                    call_set(rt, ctx, 0x08B957D8u, {target, source});
                    const std::uint32_t w1 = word(rt, source + 4u);
                    const std::uint32_t w2 = word(rt, source + 8u);
                    const std::uint32_t w3 = word(rt, source + 0xCu);
                    put(rt, target + 4u, w1);
                    put(rt, target + 8u, w2);
                    put(rt, target + 0xCu, w3);
                }
            }
            call_set(rt, ctx, 0x08BBD954u, {position, position + count * 16u, copy});
        } else {
            call_set(rt, ctx, 0x08BBEFC8u, {end, count - after, copy, frame.at(6u)});
            const std::uint32_t moved_end = word(rt, vector + 4u) + (count - after) * 16u;
            put(rt, vector + 4u, moved_end);
            call_set(rt, ctx, 0x08BBF048u, {position, end, moved_end, frame.at(5u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 16u);
            call_set(rt, ctx, 0x08BBD954u, {position, end, copy});
        }
        release_string(rt, ctx, copy, 0x08D75298u, 0x08B93554u, frame.at(0u));
        return;
    }
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(word(rt, vector + 4u) - word(rt, vector)) >> 4);
    if (0x0FFFFFFFu - size < count) call_set(rt, ctx, 0x08B5ADDCu, {0x08CA0DC4u});
    const std::uint32_t bigger = size < count ? count : size;
    const std::uint32_t grown = size + bigger;
    const bool overflow = grown < size;
    const std::uint32_t bytes = overflow ? 0xFFFFFFF0u : grown << 4;
    std::uint32_t block = 0u;
    if (overflow || grown != 0u) block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
    const std::uint32_t middle = call_set(rt, ctx, 0x08BBE8D0u, {word(rt, vector), position, block, frame.at(4u)});
    call_set(rt, ctx, 0x08BBE850u, {middle, count, value, frame.at(3u)});
    const std::uint32_t finish = call_set(rt, ctx, 0x08BBE8D0u, {position, word(rt, vector + 4u), middle + count * 16u, frame.at(2u)});
    call_set(rt, ctx, 0x08BBEBE4u, {word(rt, vector), word(rt, vector + 4u), frame.at(1u)});
    const std::uint32_t begin = word(rt, vector);
    if (begin != 0u) call_set(rt, ctx, 0x08B35254u, {begin});
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, finish);
    put(rt, vector, block);
}

// func_08B65F0C(x = f12): the libm float arctangent (fdlibm's atanf shape), result in f0. ix = |x| bits: above 0x507FFFFF a
// NaN gives x + x, else +-(pi/2 hi + lo) (constants 0x08CB6264 / 0x08CB6268); below 2^-29 x itself (the 0x08CB626C "huge" test);
// from 0.4375 the argument is reduced by the id = 0..3 step (|x| from func_08B663A4 as the fabs): (2|x| - 1) / (2 + |x|),
// (|x| - 1) / (|x| + 1), (|x| - 1.5) / (1 + 1.5 |x|) or -1 / |x| (constants 0x08CB6270.. 0x08CB627C); then the polynomial
// of the 11 coefficients at 0x08CB6280..0x08CB62A8 in z = x x: without a reduction (id -1) x - x (s1 + s2), else
// atan_hi[id] - ((x (s1 + s2) - atan_lo[id]) - x) (tables 0x08C96034 / 0x08C96024), negated for a negative input.
void func_08B65F0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    float x = ctx.fpr[12];
    const std::uint32_t hx = std::bit_cast<std::uint32_t>(x);
    const std::uint32_t ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto finish = [&](float result) { ctx.fpr[0] = result; };
    std::int32_t id;
    if (signed_of(ix) > 0x507FFFFF) {
        if (signed_of(ix) > 0x7F800000) return finish(x + x);
        if (signed_of(hx) <= 0) return finish((-constant(0x08CB6264u)) - constant(0x08CB6268u));
        return finish(constant(0x08CB6264u) + constant(0x08CB6268u));
    }
    if (signed_of(ix) > 0x3EDFFFFF) {
        const float magnitude = call_setf(rt, ctx, 0x08B663A4u, {}, {ctx.fpr[12]}).f0;
        if (signed_of(ix) > 0x3F97FFFF) {
            if (signed_of(ix) > 0x401BFFFF) {
                id = 3;
                x = constant(0x08CB627Cu) / magnitude;
            } else {
                id = 2;
                const float three_halves = constant(0x08CB6278u);
                const float scaled = psp_mul(magnitude, three_halves);
                const float numerator = magnitude - three_halves;
                x = numerator / (scaled + constant(0x08CB6270u));
            }
        } else if (signed_of(ix) > 0x3F2FFFFF) {
            id = 1;
            const float one = constant(0x08CB6270u);
            x = (magnitude - one) / (magnitude + one);
        } else {
            id = 0;
            const float doubled = magnitude + magnitude;
            const float numerator = doubled - constant(0x08CB6270u);
            x = numerator / (magnitude + constant(0x08CB6274u));
        }
    } else {
        id = -1;
        if (!(signed_of(ix) > 0x30FFFFFF)) {
            if (constant(0x08CB6270u) < x + constant(0x08CB626Cu)) return finish(x);
        }
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float even = psp_mul(w, constant(0x08CB6280u));
    float odd = psp_mul(w, constant(0x08CB6298u));
    even = even + constant(0x08CB6284u);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB629Cu);
    even = even + constant(0x08CB6288u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A0u);
    even = even + constant(0x08CB628Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A4u);
    even = even + constant(0x08CB6290u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A8u);
    even = even + constant(0x08CB6294u);
    odd = psp_mul(w, odd);
    even = psp_mul(z, even);
    if (id < 0) {
        const float sum = even + odd;
        return finish(x - psp_mul(x, sum));
    }
    float rest = even + odd;
    rest = psp_mul(x, rest);
    rest = rest - float_at(rt, 0x08C96024u + static_cast<std::uint32_t>(id) * 4u);
    rest = rest - x;
    const float result = float_at(rt, 0x08C96034u + static_cast<std::uint32_t>(id) * 4u) - rest;
    finish(signed_of(hx) >= 0 ? result : -result);
}

// func_08A20010(target): a string (func_08A69B3C(frame, 0x08CAA6BC)) names a new 0x38-byte object (func_08A5BC20(0x38, 4),
// initialised by func_08A7E914(object, string)) which is stored in a value object in the frame and assigned to *target
// (func_08A76AB4(target, &holder)); the string is destroyed (func_08A69D68). Then 13 members are registered on *target
// (func_08A5BB7C(0x08CAA6C8) when it is null): func_08B86FB0(*target, name, function) for the (name, guest function) pairs of
// the table below. Returns target.
void func_08A20010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t name = frame.at(0u);
    const std::uint32_t holder = frame.at(4u);
    call_set(rt, ctx, 0x08A69B3Cu, {name, 0x08CAA6BCu});
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call_set(rt, ctx, 0x08A7E914u, {object, name});
    put(rt, holder, object);
    call_set(rt, ctx, 0x08A76AB4u, {target, holder});
    call_set(rt, ctx, 0x08A69D68u, {name});
    static constexpr std::uint32_t kMembers[13][2] = {
        {0x08CAA6D0u, 0x08A2041Cu}, {0x08CAA6D8u, 0x08A20414u}, {0x08CAA6E0u, 0x08A2040Cu}, {0x08CAA6E8u, 0x08A20404u},
        {0x08CAA6F0u, 0x08A203FCu}, {0x08CAA6F8u, 0x08A20360u}, {0x08CAA700u, 0x08A1FF94u}, {0x08CAA70Cu, 0x08A206E8u},
        {0x08CAA718u, 0x08A20424u}, {0x08CAA724u, 0x08A20514u}, {0x08CAA734u, 0x08A2055Cu}, {0x08CAA740u, 0x08A205ACu},
        {0x08CAA74Cu, 0x08A205FCu}};
    for (const auto &member : kMembers) {
        const std::uint32_t owner = word(rt, target);
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA6C8u});
        call_set(rt, ctx, 0x08B86FB0u, {owner, member[0], member[1]});
    }
    ctx.gpr[2] = target;
}

} // namespace hot_batch_114
} // namespace gt::game

#define HOT114(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_114::name, gt::ReturnKind::kind)
// HOT114(0x088DC974u, func_088DC974, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x089C8C70u, func_089C8C70, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x08B0B8CCu, func_08B0B8CC, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x088D2098u, func_088D2098, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT114(0x08B6DFD0u, func_08B6DFD0, Float);
// HOT114(0x088638A8u, func_088638A8, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x08BBF0D0u, func_08BBF0D0, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT114(0x08B65F0Cu, func_08B65F0C, Float);
// HOT114(0x08A20010u, func_08A20010, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
