// Functions behind calls the synthetic gate could not answer before the scripted-import tier. Hand-written from
// `tools.disasm`, line by line. Not verified yet (draft). No names: none has evidence.
//
// 0x08C66844 / 0x08C67F3C (one body, the only difference is the float conversion callee) and 0x08C677D4 (the integer one)
// format a number into a stack buffer whose size depends on the data, so they move sp the way the original's `alloca` does.
// Arguments: a0, a1 = {stream buffer, failed byte}, a2 = stream state (+0x4 precision, +0x8 width, +0xC flags, +0x6C the
// locale), a3 = fill byte, then t0 = a modifier byte and t2:t3 = a double (float pair), or t0:t1 = a 64-bit integer.
// Result (v0, v1) = the {stream buffer, failed} pair; the three bytes above `failed` are whatever the frame held.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// A virtual call: the slot `offset` of the object's table.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, word(rt, word(rt, object) + offset), arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
u32 sext_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 swapped(u32 value) { return __builtin_bswap32(value); }  // Allegrex wsbw
u32 round16(u32 value) { return value & ~15u; }

constexpr u32 kFacetId = 0x08D77484u;
constexpr u32 kFacetIndex = 0x08B5C2B0u;
constexpr u32 kOperatorNew = 0x08B62344u;
constexpr u32 kCacheTable = 0x08CDBAD8u;
constexpr u32 kFillCache = 0x08C661C4u;
constexpr u32 kInstallCache = 0x08B5C2F8u;
constexpr u32 kPad = 0x08C5F858u;

// The locale's cache for the facet `index`, built on first use.
u32 number_cache(Runtime &rt, AllegrexContext &ctx, u32 locale_at, u32 index, u32 slot) {
    u32 cache = word(rt, slot);
    if (cache != 0u) return cache;
    cache = call_full(rt, ctx, kOperatorNew, {0x68u});
    put(rt, cache, kCacheTable);
    put(rt, cache + 4u, 0u);
    put(rt, cache + 8u, 0u);
    put(rt, cache + 0xCu, 0u);
    put8(rt, cache + 0x10u, 0u);
    put(rt, cache + 0x14u, 0u);
    put(rt, cache + 0x18u, 0u);
    put(rt, cache + 0x1Cu, 0u);
    put(rt, cache + 0x20u, 0u);
    put8(rt, cache + 0x24u, 0u);
    put8(rt, cache + 0x25u, 0u);
    put8(rt, cache + 0x64u, 0u);
    (void)call_full(rt, ctx, kFillCache, {cache, locale_at});
    (void)call_full(rt, ctx, kInstallCache, {word(rt, locale_at), cache, index});
    return word(rt, slot);
}

// Lazy widening table of the character facet: 256 bytes at facet+0x1D, state byte at facet+0x1C (1 = identity, 2 = not).
void build_widen_table(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 facet) {
    const u32 table = frame.at(0x20u);
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, table + i, i);
    const u32 widened = facet + 0x1Du;
    (void)call_slot(rt, ctx, facet, 0x1Cu, {facet, table, frame.at(0x120u), widened});
    put8(rt, facet + 0x1Cu, 1u);
    if (call_full(rt, ctx, 0x08B36170u, {table, widened, 0x100u}) != 0u) put8(rt, facet + 0x1Cu, 2u);
}

void format_float(Runtime &rt, AllegrexContext &ctx, u32 convert) {
    const u32 self = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 ios = ctx.gpr[6];
    const u32 fill = sext_byte(ctx.gpr[7]);
    const u32 modifier = sext_byte(ctx.gpr[8]);
    const u32 value_low = ctx.gpr[10];
    const u32 value_high = ctx.gpr[11];

    GuestFrame frame(ctx, 0x180u);
    const u32 stream = word(rt, iterator);
    const u32 failed_byte = byte_at(rt, iterator + 4u);
    put(rt, frame.at(0x128u), self);
    put(rt, frame.at(0x12Cu), fill);
    put(rt, frame.at(0x130u), value_low);
    put(rt, frame.at(0x134u), value_high);
    put(rt, frame.at(0x124u), stream);
    put(rt, frame.at(0x120u), failed_byte);
    const u32 fp = frame.at(0u);
    const u32 locale_at = ios + 0x6Cu;

    const u32 index = call_full(rt, ctx, kFacetIndex, {kFacetId});
    const u32 facets = word(rt, word(rt, ios + 0x6Cu) + 0xCu);
    put(rt, fp + 0x138u, 0u);
    const u32 slot = facets + (index << 2);
    put(rt, fp + 0x13Cu, 0u);
    const u32 cache = number_cache(rt, ctx, locale_at, index, slot);

    s32 precision = static_cast<s32>(word(rt, ios + 4u));
    const u32 flags = word(rt, ios + 0xCu);
    if (precision < 0) precision = 6;
    const u32 room = (flags & 4u) != 0u ? static_cast<u32>(precision) + 0x138u : static_cast<u32>(precision) + 0x1Eu;
    const u32 format = fp + 0x10u;
    ctx.gpr[29] -= round16(room + 0x1Eu);
    (void)call_full(rt, ctx, 0x08B659B4u, {ios, format, modifier});
    const u32 c_locale = call_full(rt, ctx, 0x08B5C230u, {});
    put(rt, fp, c_locale);
    u32 length = call_full(rt, ctx, convert,
                           {ctx.gpr[29], 0u, format, ctx.gpr[7], word(rt, fp + 0x130u), word(rt, fp + 0x134u), fp,
                            static_cast<u32>(precision)});
    put(rt, fp + 4u, length);
    const u32 facet = call_full(rt, ctx, 0x08B64C80u, {locale_at});
    length = word(rt, fp + 4u);
    const u32 state = static_cast<u32>(signed_byte(rt, facet + 0x1Cu));
    const u32 narrow = ctx.gpr[29];
    ctx.gpr[29] -= round16(length + 0x1Eu);
    const u32 narrow_end = narrow + length;
    u32 wide = ctx.gpr[29];

    if (state == 1u) {
        (void)call_full(rt, ctx, 0x08B79A88u, {wide, narrow, narrow_end - narrow});
    } else {
        if (state == 0u) build_widen_table(rt, ctx, frame, facet);
        (void)call_slot(rt, ctx, facet, 0x1Cu, {facet, narrow, narrow_end, wide});
    }

    u32 dot;
    if (byte_at(rt, facet + 0x1Cu) != 0u) {
        dot = byte_at(rt, facet + 0x4Bu);
    } else {
        build_widen_table(rt, ctx, frame, facet);
        dot = call_slot(rt, ctx, facet, 0x18u, {facet, 0x2Eu});
    }
    const u32 dot_length = word(rt, fp + 4u);
    const u32 decimal_point = static_cast<u32>(signed_byte(rt, cache + 0x24u));
    const u32 found = call_full(rt, ctx, 0x08B79998u, {wide, sext_byte(dot), dot_length});
    if (found != 0u) put8(rt, found, decimal_point);

    const u32 grouping_used = byte_at(rt, cache + 0x10u);
    s32 count = static_cast<s32>(word(rt, fp + 4u));
    bool group = grouping_used != 0u;
    if (group && found == 0u && count >= 3) {
        const s32 first = signed_byte(rt, narrow + 1u);
        group = false;
        if (first < 0x3A) {
            const s32 second = signed_byte(rt, narrow + 2u);
            group = second < 0x3A && first >= 0x30 && second >= 0x30;
        }
    }
    if (group) {
        const s32 lead = signed_byte(rt, narrow);
        ctx.gpr[29] -= round16((static_cast<u32>(count) << 1) + 0x1Eu);
        const u32 grouped = ctx.gpr[29];
        u32 sign = 0u;
        u32 prefix = 0u;
        if (lead == '-' || lead == '+') {
            const u32 first_wide = byte_at(rt, wide);
            const u32 whole = word(rt, fp + 4u);
            sign = 1u;
            put8(rt, grouped, first_wide);
            prefix = 1u;
            put(rt, fp + 4u, whole - 1u);
        }
        (void)call_full(rt, ctx, 0x08C5B9A4u,
                        {word(rt, fp + 0x128u), word(rt, cache + 8u), word(rt, cache + 0xCu),
                         static_cast<u32>(signed_byte(rt, cache + 0x25u)), found, grouped + prefix, wide + prefix, fp + 4u});
        count = static_cast<s32>(sign + word(rt, fp + 4u));
        put(rt, fp + 4u, static_cast<u32>(count));
        wide = grouped;
    }

    const s32 width = static_cast<s32>(word(rt, ios + 8u));
    if (count < width) {
        ctx.gpr[29] -= round16(static_cast<u32>(width) + 0x1Eu);
        const u32 padded = ctx.gpr[29];
        (void)call_full(rt, ctx, kPad,
                        {word(rt, fp + 0x128u), word(rt, fp + 0x12Cu), static_cast<u32>(width), ios, padded, wide, fp + 4u});
        count = static_cast<s32>(word(rt, fp + 4u));
        wide = padded;
    }

    u32 failed = word(rt, fp + 0x120u);
    put(rt, ios + 8u, 0u);
    if (failed == 0u) {
        const u32 buffer = word(rt, fp + 0x124u);
        const u32 written = call_slot(rt, ctx, buffer, 0x30u, {buffer, wide, static_cast<u32>(count)});
        failed = static_cast<u32>(count) != written ? 1u : word(rt, fp + 0x120u);
    }
    put8(rt, fp + 0xCu, failed);
    const u32 result_stream = word(rt, fp + 0x124u);
    const u32 result_flag = word(rt, fp + 0xCu);
    put(rt, fp + 0x138u, result_stream);
    put(rt, fp + 0x13Cu, result_flag);
    ctx.gpr[2] = word(rt, fp + 0x138u);
    ctx.gpr[3] = word(rt, fp + 0x13Cu);
}

void func_08C66844(Runtime &rt, AllegrexContext &ctx) { format_float(rt, ctx, 0x08C6F354u); }
void func_08C67F3C(Runtime &rt, AllegrexContext &ctx) { format_float(rt, ctx, 0x08C6F250u); }

void func_08C677D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 ios = ctx.gpr[6];
    const u32 fill = sext_byte(ctx.gpr[7]);
    const u32 low = ctx.gpr[8];
    const u32 high = ctx.gpr[9];

    GuestFrame frame(ctx, 0x70u);
    const u32 fp = frame.at(0u);
    const u32 stream = word(rt, iterator);
    const u32 failed_byte = byte_at(rt, iterator + 4u);
    put(rt, fp + 0x18u, self);
    put(rt, fp + 0x1Cu, fill);
    put(rt, fp + 0x14u, stream);
    put(rt, fp + 0x10u, failed_byte);
    const u32 locale_at = ios + 0x6Cu;

    const u32 index = call_full(rt, ctx, kFacetIndex, {kFacetId});
    const u32 facets = word(rt, word(rt, ios + 0x6Cu) + 0xCu);
    put(rt, fp + 0x20u, 0u);
    const u32 slot = facets + (index << 2);
    put(rt, fp + 0x24u, 0u);
    const u32 cache = number_cache(rt, ctx, locale_at, index, slot);

    ctx.gpr[29] -= 0x40u;
    const u32 buffer = ctx.gpr[29];
    const u32 literals = cache + 0x26u;
    const u32 flags = word(rt, ios + 0xCu);
    const u32 buffer_end = buffer + 0x28u;
    u32 magnitude_low = low;
    u32 magnitude_high = high;
    if (static_cast<s32>(high) < 0) {
        magnitude_low = 0u - low;
        magnitude_high = 0u - high - (magnitude_low != 0u ? 1u : 0u);
    }
    u32 count = call_full(rt, ctx, 0x08C5B850u,
                          {buffer_end, buffer_end, magnitude_low, magnitude_high, literals, flags, 0u});
    const u32 use_grouping = byte_at(rt, cache + 0x10u);
    u32 text = buffer - count + 0x28u;
    put(rt, fp, count);
    if (use_grouping != 0u) {
        ctx.gpr[29] -= round16((count << 1) + 0x20u);
        const u32 separator = static_cast<u32>(signed_byte(rt, cache + 0x25u));
        const u32 grouping = word(rt, cache + 8u);
        const u32 grouping_size = word(rt, cache + 0xCu);
        const u32 grouped = ctx.gpr[29] + 2u;
        (void)call_full(rt, ctx, 0x08C59E34u,
                        {word(rt, fp + 0x18u), grouping, grouping_size, separator, ios, grouped, text, fp});
        text = grouped;
    }

    const u32 base = flags & 0x4Au;
    const bool nonzero = (low | high) != 0u;
    if (base == 0x40u) {  // octal
        count = word(rt, fp);
        if ((flags & 0x200u) != 0u && nonzero) {
            count = word(rt, fp) + 1u;
            --text;
            put8(rt, text, byte_at(rt, literals + 4u));
            put(rt, fp, count);
        }
    } else if (base == 8u) {  // hexadecimal
        count = word(rt, fp);
        if ((flags & 0x200u) != 0u && nonzero) {
            const u32 letter = byte_at(rt, literals + ((flags >> 14) & 1u) + 2u);
            put8(rt, text - 1u, letter);
            count = word(rt, fp) + 2u;
            text -= 2u;
            const u32 zero = byte_at(rt, literals + 4u);
            put(rt, fp, count);
            put8(rt, text, zero);
        }
    } else {
        const bool negative = static_cast<s32>(high) < 0;
        if (negative) {
            const u32 minus = byte_at(rt, literals);
            --text;
            count = word(rt, fp) + 1u;
            put8(rt, text, minus);
            put(rt, fp, count);
        } else if (nonzero && (flags & 0x800u) != 0u) {
            const u32 plus = byte_at(rt, literals + 1u);
            --text;
            count = word(rt, fp) + 1u;
            put8(rt, text, plus);
            put(rt, fp, count);
        } else {
            count = word(rt, fp);
        }
    }

    const s32 width = static_cast<s32>(word(rt, ios + 8u));
    if (static_cast<s32>(count) < width) {
        ctx.gpr[29] -= round16(static_cast<u32>(width) + 0x1Eu);
        const u32 padded = ctx.gpr[29];
        (void)call_full(rt, ctx, kPad,
                        {word(rt, fp + 0x18u), word(rt, fp + 0x1Cu), static_cast<u32>(width), ios, padded, text, fp});
        count = word(rt, fp);
        text = padded;
    }

    u32 failed = word(rt, fp + 0x10u);
    put(rt, ios + 8u, 0u);
    if (failed == 0u) {
        const u32 sink = word(rt, fp + 0x14u);
        const u32 written = call_slot(rt, ctx, sink, 0x30u, {sink, text, count});
        failed = count != written ? 1u : word(rt, fp + 0x10u);
    }
    put8(rt, fp + 8u, failed);
    const u32 result_stream = word(rt, fp + 0x14u);
    const u32 result_flag = word(rt, fp + 8u);
    put(rt, fp + 0x20u, result_stream);
    put(rt, fp + 0x24u, result_flag);
    ctx.gpr[2] = word(rt, fp + 0x20u);
    ctx.gpr[3] = word(rt, fp + 0x24u);
}

// s0-s3 as the original holds them while it calls, put back at the end.
// The registers the original's prologue saves, in its frame: the guest unwinder reads them when a throw crosses it.
struct Slot {
    unsigned reg;
    u32 offset;
};
void save_slots(Runtime &rt, const AllegrexContext &ctx, u32 base, std::initializer_list<Slot> slots) {
    for (const Slot &slot : slots) put(rt, base + slot.offset, ctx.gpr[slot.reg]);
}

class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i != 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    // The body leaves by a throw: the registers stay as the original holds them there.
    void release() { released_ = true; }
    ~SavedRegisters() {
        if (released_) return;
        for (unsigned i = 0u; i != 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
    bool released_{false};
};

// The stream's virtual base (the `ios` part): object + the offset stored at table - 0xC.
u32 ios_of(Runtime &rt, u32 object) { return object + word(rt, word(rt, object) - 0xCu); }

constexpr u32 kSetState = 0x08C54CFCu;

// The 60-byte record 0x08B0EC60 fills (the original copies it 16 bytes at a time, then 12).
void copy_record(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i != 0x3Cu; i += 4u) put(rt, to + i, word(rt, from + i));
}

// a0 = stream, a2 / a3 = two arguments for the facet's virtual call. v0 = a0.
void func_08C7125C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument2 = ctx.gpr[6];
    const u32 argument3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(ctx);
    save_slots(rt, ctx, frame.at(0u), {{17u, 0x44u}, {19u, 0x4Cu}, {18u, 0x48u}, {31u, 0x50u}, {16u, 0x40u}});
    ctx.gpr[17] = self;
    ctx.gpr[18] = argument2;
    ctx.gpr[19] = argument3;
    (void)call_full(rt, ctx, 0x08C70314u, {frame.at(0x20u), self});
    const u32 entered = byte_at(rt, frame.at(0x20u));
    u32 object = word(rt, frame.at(0x24u));

    if (entered != 0u) {
        const u32 state_at = ios_of(rt, self);
        ctx.gpr[16] = state_at;
        u32 ios;
        if (byte_at(rt, state_at + 0x75u) == 0u) {
            const u32 filled = call_full(rt, ctx, 0x08C5477Cu, {state_at, 0x20u});
            put8(rt, state_at + 0x74u, filled);
            put8(rt, state_at + 0x75u, 1u);
        }
        ios = ios_of(rt, self);
        const u32 fill = static_cast<u32>(signed_byte(rt, state_at + 0x74u));
        const u32 base = word(rt, ios + 0xCu) & 0x4Au;
        const u32 facet = word(rt, ios + 0x80u);
        if (facet == 0u) {
            saved.release();
            throw_call(frame, ctx, 0x08B5A9FCu, 0x08C71460u, {});
            return;
        }
        const bool unsigned_form = base == 0x40u || base == 8u;
        const u32 request = frame.at(unsigned_form ? 0x18u : 0x08u);
        const u32 iterator = word(rt, ios + 0x78u);
        const u32 table = word(rt, facet);
        put8(rt, request + 4u, iterator < 1u ? 1u : 0u);
        put(rt, request, iterator);
        ctx.gpr[3] = iterator;  // a facet that leaves v1 alone hands this back
        const u32 answer = call_full(rt, ctx, word(rt, table + (unsigned_form ? 0x18u : 0x14u)),
                                     {facet, request, ios, fill, argument2, argument3});
        put(rt, frame.at(0x34u), ctx.gpr[3]);
        const u32 bad = byte_at(rt, frame.at(0x34u));
        put(rt, frame.at(unsigned_form ? 0x10u : 0x00u), answer);
        put(rt, frame.at(0x30u), answer);
        put8(rt, frame.at(unsigned_form ? 0x14u : 0x04u), bad);
        if (bad != 0u) {
            const u32 sub = ios_of(rt, self);
            (void)call_full(rt, ctx, kSetState, {sub, word(rt, sub + 0x14u) | 1u});
        }
        object = word(rt, frame.at(0x24u));
    }

    const u32 head = ios_of(rt, object);
    ctx.gpr[3] = head;
    if ((word(rt, head + 0xCu) & 0x2000u) != 0u && call_full(rt, ctx, 0x08B62318u, {}) == 0u) {
        const u32 again = word(rt, frame.at(0x24u));
        ctx.gpr[3] = word(rt, again);
        const u32 slot = word(rt, ios_of(rt, again) + 0x78u);
        if (slot != 0u) {
            const u32 synced = call_slot(rt, ctx, slot, 0x18u, {slot});
            ctx.gpr[3] = 0xFFFFFFFFu;
            if (synced == 0xFFFFFFFFu) {
                const u32 last = ios_of(rt, word(rt, frame.at(0x24u)));
                (void)call_full(rt, ctx, kSetState, {last, word(rt, last + 0x14u) | 1u});
            }
        }
    }
    ctx.gpr[2] = self;
}

// a0 = object, a1, a2, a3 = two more arguments. Loads a resource list, then walks it with a file reader per entry;
// v0 = 1 when the whole list went through (0 when it was not opened or an entry aborted it).
void func_08B0BCBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 argument2 = ctx.gpr[6];
    const u32 argument3 = ctx.gpr[7];
    const u32 limit = ctx.gpr[8];
    GuestFrame frame(ctx, 0x520u);
    SavedRegisters saved(ctx);
    const u32 table = frame.at(0x1E0u);
    const u32 writer = frame.at(0x2F8u);
    const u32 path = frame.at(0x10u);
    const u32 other = frame.at(0x20u);

    put(rt, frame.at(0x4E4u), argument3);
    put(rt, frame.at(0x4E0u), argument2);
    (void)call_full(rt, ctx, 0x08B0CC04u, {table});
    u32 result = 0u;
    if (call_full(rt, ctx, 0x08B0BB3Cu, {self, source, table}) != 0u) {
        const u32 header = word(rt, self + 4u);
        const u32 count = swapped(word(rt, header + 0xCu));
        const u32 offset = swapped(word(rt, header + 0x18u));
        result = 1u;
        put(rt, frame.at(0x4DCu), count);
        put(rt, frame.at(0x4D8u), offset);
        const u32 buffer = call_full(rt, ctx, 0x08B2B4D8u, {0x10u, limit});
        if (static_cast<s32>(word(rt, frame.at(0x4DCu))) > 0) {
            put(rt, frame.at(0x4D4u), result);
            put(rt, frame.at(0x4D0u), 0u);
            bool more = true;
            while (more) {
                (void)call_full(rt, ctx, 0x08B0F1F4u, {word(rt, frame.at(0x4E4u))});
                (void)call_full(rt, ctx, 0x08B0CC04u, {writer});
                const u32 root = word(rt, frame.at(0x4E4u));
                put(rt, path, frame.at(0x60u));
                put(rt, path + 4u, 0x80u);
                put(rt, path + 8u, 0u);
                put8(rt, frame.at(0x60u), 0u);
                (void)call_full(rt, ctx, 0x08B1CBFCu, {path, root});
                (void)call_full(rt, ctx, 0x08B238C0u, {path});
                (void)call_full(rt, ctx, 0x08B0EC60u, {frame.at(0x410u), word(rt, path)});
                copy_record(rt, other, frame.at(0x410u));

                bool abort = false;
                if (word(rt, other) != 0u) {
                    abort = call_full(rt, ctx, 0x08B0F06Cu, {word(rt, path), 1u}) != 0u;
                }
                u32 wanted = 0u;
                if (!abort) {
                    (void)call_full(rt, ctx, 0x08B0C99Cu, {writer, word(rt, frame.at(0x4E4u)), 1u, 1u});
                    abort = word(rt, frame.at(0x2FCu)) != 0u;
                }
                if (!abort) {
                    wanted = call_full(rt, ctx, 0x08B0B294u, {self, word(rt, frame.at(0x4D8u))});
                    if (wanted == 0u) {
                        // The original then spins a counter up to the entry count, which leaves no trace.
                        (void)call_full(rt, ctx, 0x08B0C778u, {writer});
                        abort = true;
                    }
                }
                if (abort) {
                    (void)call_full(rt, ctx, 0x08B0C808u, {writer});
                    result = 0u;
                    break;
                }

                const u32 total = round16(wanted + 0xFu);
                const u32 next_offset = word(rt, frame.at(0x4D8u)) + total;
                put(rt, frame.at(0x4D8u), next_offset);
                u32 complete = 1u;
                if (static_cast<s32>(total) > 0) {
                    u32 done = 0u;
                    const u32 request = frame.at(8u);
                    for (;;) {
                        const u32 left = total - done;
                        const u32 size = static_cast<s32>(left) < static_cast<s32>(limit) ? left : limit;
                        const u32 end = done + size;
                        u32 overrun = end - wanted;
                        if (!(static_cast<s32>(wanted) < static_cast<s32>(end))) overrun = 0u;
                        put(rt, request + 4u, size);
                        put(rt, request, buffer);
                        const u32 got = call_full(rt, ctx, 0x08B0C650u, {table, request, size});
                        const u32 useful = got - overrun;
                        done += got;
                        if (static_cast<s32>(got) < static_cast<s32>(size)) {
                            complete = 0u;
                            break;
                        }
                        put(rt, frame.at(0u), buffer);
                        put(rt, frame.at(4u), useful);
                        const u32 wrote = call_full(rt, ctx, 0x08B0C508u, {writer, frame.at(0u)});
                        if (static_cast<s32>(wrote) < static_cast<s32>(useful)) {
                            complete = 0u;
                            break;
                        }
                        if (!(static_cast<s32>(done) < static_cast<s32>(total))) break;
                    }
                }
                (void)call_full(rt, ctx, 0x08B0C778u, {writer});

                const u32 entry_offset = (word(rt, frame.at(0x4D0u)) << 4) + 0x20u;
                const u32 name = swapped(word(rt, word(rt, self + 4u) + entry_offset));
                const s32 lead = signed_byte(rt, name);
                const bool parent = lead == '.' && signed_byte(rt, name + 1u) == lead;
                if (!parent) {
                    const u32 name_buffer = frame.at(0xE0u);
                    const u32 wanted_path = word(rt, frame.at(0x4E0u));
                    put(rt, path, name_buffer);
                    put(rt, path + 4u, 0x80u);
                    put(rt, path + 8u, 0u);
                    put8(rt, name_buffer, 0u);
                    (void)call_full(rt, ctx, 0x08B23928u, {path, wanted_path});
                    (void)call_full(rt, ctx, 0x08B23A70u,
                                    {path, swapped(word(rt, word(rt, self + 4u) + entry_offset))});
                    if (complete == 0u) {
                        put(rt, frame.at(0x4D4u), 0u);
                    } else {
                        put(rt, other, frame.at(0x160u));
                        put(rt, other + 4u, 0x80u);
                        put(rt, other + 8u, 0u);
                        put8(rt, frame.at(0x160u), 0u);
                        (void)call_full(rt, ctx, 0x08B1CBFCu, {other, name_buffer});
                        (void)call_full(rt, ctx, 0x08B238C0u, {other});
                        const u32 info = frame.at(0x450u);
                        (void)call_full(rt, ctx, 0x08B0EC60u, {info, word(rt, other)});
                        const u32 kept = frame.at(0x60u);
                        copy_record(rt, kept, info);
                        bool failed = false;
                        if (word(rt, kept) != 0u) {
                            failed = call_full(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u;
                        }
                        if (!failed) {
                            const u32 latest = frame.at(0x490u);
                            (void)call_full(rt, ctx, 0x08B0EC60u, {latest, word(rt, path)});
                            copy_record(rt, kept, latest);
                            bool rename = word(rt, kept) != 0u;
                            if (!rename) {
                                const u32 made = call_full(rt, ctx, 0x08B0F1F4u, {word(rt, path)});
                                if (made == 0u || made == 9u) {
                                    rename = true;
                                } else {
                                    failed = true;
                                }
                            }
                            if (rename) {
                                failed = call_full(rt, ctx, 0x08B0EFACu,
                                                   {word(rt, frame.at(0x4E4u)), word(rt, path)}) != 0u;
                            }
                        }
                        if (failed) put(rt, frame.at(0x4D4u), 0u);
                    }
                }
                (void)call_full(rt, ctx, 0x08B0C808u, {writer});
                const u32 next = word(rt, frame.at(0x4D0u)) + 1u;
                put(rt, frame.at(0x4D0u), next);
                more = word(rt, frame.at(0x4DCu)) != next;
                if (!more) result = word(rt, frame.at(0x4D4u));
            }
        }
        (void)call_full(rt, ctx, 0x08B35254u, {buffer});
        (void)call_full(rt, ctx, 0x08B0C778u, {table});
    }
    (void)call_full(rt, ctx, 0x08B0C808u, {table});
    ctx.gpr[2] = result;
}

// a0 = a table of 8-byte entries (inline at +0x24, capacity +0x64, pointer +0x68), a1 = the index wanted (0x7FFFFFFF: the
// spare entry at +0x1C / +0x20 chosen by the low byte of a2). v0 = the entry's address.
void func_08B65728(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(ctx);
    save_slots(rt, ctx, frame.at(0u), {{20u, 0x10u}, {21u, 0x14u}, {19u, 0xCu}, {18u, 8u}, {17u, 4u}, {16u, 0u}, {31u, 0x18u}});
    const u32 inline_table = self + 0x24u;
    ctx.gpr[20] = inline_table;
    ctx.gpr[21] = flag;
    ctx.gpr[19] = 8u;
    ctx.gpr[18] = inline_table;
    ctx.gpr[17] = self;
    ctx.gpr[16] = index;
    u32 capacity = 8u;
    u32 table = inline_table;
    if (static_cast<s32>(index) >= 8) {
        if (index == 0x7FFFFFFFu) {
            const u32 state = word(rt, self + 0x14u) | 1u;
            const u32 thrown = state & word(rt, self + 0x10u);
            put(rt, self + 0x14u, state);
            if (thrown != 0u) {
                saved.release();
                ctx.gpr[19] = index + 1u;
                throw_call(frame, ctx, 0x08B5AA30u, 0x08B658A4u, {0x08CB5BA8u});
                return;
            }
            put(rt, self + (flag != 0u ? 0x20u : 0x1Cu), 0u);
            ctx.gpr[3] = 0u;
            ctx.gpr[2] = self + 0x1Cu;
            return;
        }
        capacity = index + 1u;
        ctx.gpr[19] = capacity;
        table = call_full(rt, ctx, 0x08B6461Cu, {capacity << 3});
        ctx.gpr[18] = table;
        if (index != 0xFFFFFFFFu) {
            for (u32 i = 0u; i != capacity; ++i) {
                put(rt, table + 8u * i, 0u);
                put(rt, table + 8u * i + 4u, 0u);
            }
            ctx.gpr[3] = capacity;
        }
        const s32 previous_capacity = static_cast<s32>(word(rt, self + 0x64u));
        const u32 previous = word(rt, self + 0x68u);
        if (previous_capacity > 0) {
            u32 offset = 0u;
            for (s32 i = 0; i < previous_capacity; ++i, offset += 8u) {
                const u32 first = word(rt, previous + offset);
                const u32 second = word(rt, previous + offset + 4u);
                put(rt, table + offset, first);
                put(rt, table + offset + 4u, second);
                ctx.gpr[3] = second;
            }
        }
        if (previous != 0u && previous != inline_table) {
            (void)call_full(rt, ctx, 0x08B61FC0u, {previous});
            put(rt, self + 0x68u, 0u);
        }
    }
    put(rt, self + 0x64u, capacity);
    put(rt, self + 0x68u, table);
    ctx.gpr[2] = table + (index << 3);
}

// Constructor shared by 0x08B04D98 and 0x08B05084: a0 = holder (pool, type object), a1 = a name (0 = none), a2 = a size
// (0 = 0x40), a3 = a count (0 = 0x40 entries of 4 bytes). Builds a 0x120-byte pool, then tail-calls 0x08B039F8.
void construct_pool(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 size = ctx.gpr[6] != 0u ? ctx.gpr[6] : 0x40u;
    const u32 count = ctx.gpr[7];
    u32 kept_name;
    {
        GuestFrame frame(ctx, 0x40u);
        SavedRegisters saved(ctx);
        put(rt, frame.at(8u), name);
        // The original's s-registers and fp at the calls: the containers fill new elements from words of their own frames
        // that nothing wrote, where they had spilled these registers.
        ctx.gpr[16] = count;
        ctx.gpr[23] = size;
        ctx.gpr[30] = holder;
        const u32 pool = call_full(rt, ctx, kOperatorNew, {0x120u});
        put(rt, frame.at(4u), 0x40u);
        put(rt, frame.at(0u), 0x100u);
        if (count != 0u) {
            put(rt, frame.at(4u), count);
            put(rt, frame.at(0u), count << 2);
        }
        const u32 live[7] = {pool + 0x7Cu, pool + 0xA8u, pool + 0x44u, pool + 0x2Cu, pool + 0x60u, pool + 0x38u, pool};
        for (unsigned i = 0u; i != 7u; ++i) ctx.gpr[16u + i] = live[i];
        const u32 all = 0xFFFFFFFFu;
        put16(rt, pool + 0xCu, all);
        put16(rt, pool + 0x1Cu, all);
        put(rt, pool + 0x0u, 0u);
        put(rt, pool + 0x4u, 0u);
        put(rt, pool + 0x8u, 0u);
        put16(rt, pool + 0xEu, all);
        put(rt, pool + 0x14u, pool);
        put(rt, pool + 0x10u, 0u);
        put16(rt, pool + 0x1Eu, all);
        put(rt, pool + 0x24u, pool);
        put(rt, pool + 0x20u, 0u);
        put(rt, pool + 0x30u, 0u);
        put(rt, pool + 0x34u, 0u);
        put(rt, pool + 0x2Cu, 0u);
        put(rt, pool + 0x38u, 0u);
        put(rt, pool + 0x3Cu, 0u);
        put(rt, pool + 0x40u, 0u);
        put(rt, pool + 0x48u, 0u);
        put(rt, pool + 0x4Cu, 0u);
        put(rt, pool + 0x44u, 0u);
        put16(rt, pool + 0x50u, all);
        put16(rt, pool + 0x52u, all);
        put(rt, pool + 0x58u, pool + 0x44u);
        put(rt, pool + 0x54u, 0u);
        put(rt, pool + 0x64u, 0u);
        put(rt, pool + 0x68u, 0u);
        put(rt, pool + 0x60u, 0u);
        put16(rt, pool + 0x6Cu, all);
        put16(rt, pool + 0x6Eu, all);
        put(rt, pool + 0x74u, pool + 0x60u);
        put(rt, pool + 0x70u, 0u);
        put(rt, pool + 0x7Cu, 0u);
        put(rt, pool + 0x80u, 0u);
        put(rt, pool + 0x84u, 0u);
        put16(rt, pool + 0x8Au, all);
        put(rt, pool + 0x90u, pool + 0x7Cu);
        put16(rt, pool + 0x9Au, all);
        put(rt, pool + 0x8Cu, 0u);
        put(rt, pool + 0xA0u, pool + 0x7Cu);
        put16(rt, pool + 0x88u, all);
        put(rt, pool + 0x9Cu, 0u);
        put16(rt, pool + 0x98u, all);
        put(rt, pool + 0xA8u, 0u);
        put(rt, pool + 0xACu, 0u);
        put(rt, pool + 0xB0u, 0u);
        (void)call_full(rt, ctx, 0x08C4A6B0u, {pool, size});
        (void)call_full(rt, ctx, 0x08C4A4ACu, {pool + 0x2Cu, size});
        (void)call_full(rt, ctx, 0x08C4A3B8u, {pool + 0xA8u, word(rt, frame.at(4u))});
        (void)call_full(rt, ctx, 0x08C4A2C4u, {pool + 0x38u, 2u});
        (void)call_full(rt, ctx, 0x08C4A8F8u, {pool + 0x44u, 0x20u});
        (void)call_full(rt, ctx, 0x08C4A7CCu, {pool + 0x60u, word(rt, frame.at(0u))});
        (void)call_full(rt, ctx, 0x08C4A594u, {pool + 0x7Cu, size});

        put(rt, pool + 0xB4u, 0u);
        put(rt, pool + 0xB8u, 0xC11CCCCDu);
        put(rt, pool + 0xBCu, 0u);
        put(rt, pool + 0xC0u, 0u);
        put8(rt, pool + 0xC4u, 0u);
        put(rt, pool + 0xC8u, 0u);
        put(rt, pool + 0xCCu, 0u);
        put(rt, pool + 0xD0u, 0u);
        put(rt, pool + 0xDCu, 0u);
        put(rt, pool + 0xD8u, 0u);
        put(rt, pool + 0xD4u, 0u);
        put(rt, pool + 0xE0u, 0u);
        put(rt, pool + 0xE8u, 0u);
        put(rt, pool + 0xE4u, 0u);
        put(rt, pool + 0xF4u, 0u);
        put(rt, pool + 0xECu, 0u);
        put(rt, pool + 0xF0u, 0u);
        put(rt, pool + 0x11Cu, 0x3F000000u);
        put(rt, pool + 0x108u, 5u);
        put(rt, pool + 0x10Cu, 0x37D1B717u);
        put(rt, pool + 0x110u, 0x3A9FB50Fu);
        put(rt, pool + 0x118u, 0x3DCCCCCDu);
        put(rt, pool + 0xF8u, 0u);
        put(rt, pool + 0x114u, 0x3DCCCCCDu);
        put(rt, holder, pool);

        constexpr u32 kGuard = 0x08D77330u;
        constexpr u32 kTypeObject = 0x08D77338u;
        if (byte_at(rt, kGuard) == 0u && call_full(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
            put(rt, kTypeObject, 0x08CD79B0u);
            (void)call_full(rt, ctx, 0x08B64494u, {kGuard});
        }
        put(rt, holder + 4u, kTypeObject);
        kept_name = word(rt, frame.at(8u));
    }
    tail_call(ctx, 0x08B039F8u, {holder, kept_name != 0u ? kept_name : 0x60u, 0x10u});
    ctx.gpr[3] = kept_name;
}

}  // namespace
}  // namespace walls_e2
}  // namespace gt::game

GT_DECOMP(0x08C66844u, gt::game::walls_e2::func_08C66844, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C67F3Cu, gt::game::walls_e2::func_08C67F3C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C677D4u, gt::game::walls_e2::func_08C677D4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C7125Cu, gt::game::walls_e2::func_08C7125C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0BCBCu, gt::game::walls_e2::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B65728u, gt::game::walls_e2::func_08B65728, gt::ReturnKind::Word);
static const ::gt::DecompRegistrar gt_walls_e2_04d98{0x08B04D98u, "gt::game::walls_e2::construct_pool",
                                                     &gt::game::walls_e2::construct_pool, gt::ReturnKind::Word};
static const ::gt::DecompRegistrar gt_walls_e2_05084{0x08B05084u, "gt::game::walls_e2::construct_pool",
                                                     &gt::game::walls_e2::construct_pool, gt::ReturnKind::Word};
