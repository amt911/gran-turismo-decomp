// Functions of the C++ library's locale facets that reach imports which block (the allocator's and the locale's locks), so the
// synthetic gate compares them only with the harness answering those imports (docs/superpowers/specs/2026-12-21-synth-blocking-
// imports-design.md). Hand-written from `tools.disasm`; 0x08C6304C and 0x08C661C4 start from the earlier drafts of main-session
// batches 1031 and 3591. No names: none of the five has evidence.
//
//  - 0x08C6304C (a0 = money facet object, a1 = holder of the locale's facet table) and 0x08C661C4 (the number facet's twin):
//    fill the object from the facet at the key's slot (copies of its counted strings, its chars, its conversion tables).
//  - 0x08C6500C (a1 = output iterator {streambuf, failed byte}, a2 = ios_base, a3 = fill, t0 = digit string; v0:v1 = the
//    iterator): the money put's formatting of a digit string.
//  - 0x08C65F04 (a0, a1 = output iterator, a2 = international flag, a3 = ios_base, t0 = fill, t2:t3 = the value): prints the
//    value, widens it and hands it to 0x08C6500C or 0x08C65724.
//  - 0x08C773A4 (a0 = file buffer, a1 = characters, a2 = count): converts them through the codecvt facet and writes them; v0 =
//    whether everything was written.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e1 {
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

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// A counted string is a character pointer with its length at -0xC, its capacity at -8 and its reference count at -4.
constexpr u32 kEmptyRecord = 0x08D77498u;  // the shared empty string's header; its characters are at +0xC
constexpr u32 kEmptyChars = 0x08D774A4u;
constexpr u32 kZeroByte = 0x08CDBE28u;

constexpr u32 kRelease = 0x08B60804u;      // counted release: answers the old count
constexpr u32 kDeallocate = 0x08C74884u;
constexpr u32 kAllocate = 0x08B6461Cu;
constexpr u32 kCopyChars = 0x08C742D8u;
constexpr u32 kFacetId = 0x08B5C2B0u;
constexpr u32 kThrowBadCast = 0x08B5A9FCu;
constexpr u32 kThrowFailure = 0x08B5AA30u;
constexpr u32 kUseCtype = 0x08B64C80u;
constexpr u32 kMemcpy = 0x08B79A88u;
constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kReserve = 0x08C75840u;
constexpr u32 kAppendBytes = 0x08C74DD8u;
constexpr u32 kAppendRange = 0x08C75AF8u;
constexpr u32 kAppendRepeat = 0x08C7598Cu;
constexpr u32 kAppendString = 0x08C75D90u;

// Drops the string whose characters are `data`; `scratch` is the dead local the original hands the deallocator.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 record = data - 0xCu;
    if (record == kEmptyRecord) return;
    if (static_cast<s32>(call_full(rt, ctx, kRelease, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    (void)call_full(rt, ctx, kDeallocate, {record, scratch});
}

// std::string::push_back on the string at `slot`: unshare or grow when needed, then the byte and the terminator.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    u32 data = word(rt, slot);
    const u32 grown = word(rt, data - 0xCu) + 1u;
    if (word(rt, data - 8u) < grown || static_cast<s32>(word(rt, data - 4u)) > 0) {
        (void)call_full(rt, ctx, kReserve, {slot, grown});
        data = word(rt, slot);
    }
    put8(rt, data + word(rt, data - 0xCu), value);
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    put8(rt, data + grown, byte_u(rt, kZeroByte));
}

// The registers the original's prologue saves, in its frame: the guest unwinder reads them when a throw crosses it.
struct Slot {
    unsigned reg;
    u32 offset;
};
void save_slots(Runtime &rt, const AllegrexContext &ctx, u32 base, std::initializer_list<Slot> slots) {
    for (const Slot &slot : slots) put(rt, base + slot.offset, ctx.gpr[slot.reg]);
}

// The entry of the facet table for a locale::id, 0 when there is none: the caller then throws bad_cast.
u32 facet_entry(Runtime &rt, AllegrexContext &ctx, u32 holder_address, u32 key) {
    const u32 index = call_full(rt, ctx, kFacetId, {key}).v0;
    const u32 holder = word(rt, holder_address);
    if (index >= word(rt, holder + 8u)) return 0u;
    const u32 entry = word(rt, word(rt, holder + 4u) + index * 4u);
    if (entry == 0u) ctx.gpr[17] = 0u;  // s1 at the throw
    return entry;
}

// The conversion through the ctype object's table cache (state byte at +0x1C, table at +0x1D): 1 = the identity, copied;
// 0 = not built yet (the 256 identity bytes go through the virtual first, and a difference marks it 2); else converted.
void widen(Runtime &rt, AllegrexContext &ctx, u32 cache, u32 first, u32 length, u32 out, u32 identity, u32 identity_end) {
    const s32 state = byte_s(rt, cache + 0x1Cu);
    if (state == 1) {
        (void)call_full(rt, ctx, kMemcpy, {out, first, length});
        return;
    }
    if (state == 0) {
        for (u32 value = 0u; value != 0x100u; ++value) put8(rt, identity + value, value);
        const u32 table = cache + 0x1Du;
        (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, identity, identity_end, table});
        put8(rt, cache + 0x1Cu, 1u);
        if (call_full(rt, ctx, kMemcmp, {identity, table, 0x100u}).v0 != 0u) put8(rt, cache + 0x1Cu, 2u);
    }
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, first, first + length, out});
}

// ---- 0x08C6304C -----------------------------------------------------------------------------------------------------
void func_08C6304C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x170u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    save_slots(rt, ctx, sp(0u), {{22u, 0x168u}, {18u, 0x158u}, {31u, 0x16Cu}, {21u, 0x164u}, {20u, 0x160u}, {19u, 0x15Cu},
                                 {17u, 0x154u}, {16u, 0x150u}});
    put8(rt, self + 0x43u, 1u);
    const u32 entry = facet_entry(rt, ctx, source, 0x08D77490u);
    if (entry == 0u) {
        ctx.gpr[18] = self;
        ctx.gpr[22] = source;
        throw_call(frame, ctx, kThrowBadCast, 0x08C63468u, {});
        return;
    }

    // One counted string: its length to `length_field`, a copy of its bytes to `buffer_field`.
    const auto copy_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second, u32 first_scratch,
                                 u32 second_scratch) {
        (void)virtual_call(rt, ctx, entry, slot, {sp(first), entry});
        const u32 data = word(rt, sp(first));
        put(rt, self + length_field, word(rt, data - 0xCu));
        release_string(rt, ctx, data, sp(first_scratch));
        const u32 buffer = call_full(rt, ctx, kAllocate, {word(rt, self + length_field)}).v0;
        (void)virtual_call(rt, ctx, entry, slot, {sp(second), entry});
        (void)call_full(rt, ctx, kCopyChars, {sp(second), buffer, word(rt, self + length_field), 0u});
        release_string(rt, ctx, word(rt, sp(second)), sp(second_scratch));
        put(rt, self + buffer_field, buffer);
    };

    copy_string(0x10u, 0xCu, 8u, 0x34u, 0x30u, 8u, 7u);
    bool named = false;
    if (word(rt, self + 0xCu) != 0u) {
        (void)virtual_call(rt, ctx, entry, 0x10u, {sp(0x2Cu), entry});
        u32 data = word(rt, sp(0x2Cu));
        if (static_cast<s32>(word(rt, data - 4u)) >= 0) {
            (void)call_full(rt, ctx, 0x08C75524u, {sp(0x2Cu)});
            data = word(rt, sp(0x2Cu));
        }
        named = byte_s(rt, data) > 0;
        put8(rt, self + 0x10u, named ? 1u : 0u);
        release_string(rt, ctx, word(rt, sp(0x2Cu)), sp(6u));
    } else {
        put8(rt, self + 0x10u, 0u);
    }

    put8(rt, self + 0x11u, virtual_call(rt, ctx, entry, 8u, {entry}));
    put8(rt, self + 0x12u, virtual_call(rt, ctx, entry, 0xCu, {entry}));
    put(rt, self + 0x2Cu, virtual_call(rt, ctx, entry, 0x20u, {entry}));
    copy_string(0x14u, 0x18u, 0x14u, 0x28u, 0x24u, 5u, 4u);
    copy_string(0x18u, 0x20u, 0x1Cu, 0x20u, 0x1Cu, 3u, 2u);
    copy_string(0x1Cu, 0x28u, 0x24u, 0x18u, 0x14u, 1u, 0u);

    // The two four-byte patterns of slots 0x24 / 0x28 pass through an unaligned local on their way to +0x30 / +0x34.
    const auto copy_pattern = [&](u32 slot, u32 field, u32 local, u32 kept) {
        const u32 pattern = virtual_call(rt, ctx, entry, slot, {entry});
        put(rt, sp(0x140u), pattern);
        for (u32 i = 0u; i != 4u; ++i) put8(rt, sp(local + i), pattern >> (8u * i));
        put(rt, self + field, pattern);
        put(rt, sp(kept), pattern);
    };
    copy_pattern(0x24u, 0x30u, 0xDu, 0x3Cu);
    copy_pattern(0x28u, 0x34u, 9u, 0x38u);

    const u32 cache = call_full(rt, ctx, kUseCtype, {source}).v0;
    const u32 digits = word(rt, 0x08CE0E18u);
    widen(rt, ctx, cache, digits, 0xBu, self + 0x38u, sp(0x40u), sp(0x140u));
}

// ---- 0x08C661C4 -----------------------------------------------------------------------------------------------------
void func_08C661C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x150u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    save_slots(rt, ctx, sp(0u), {{21u, 0x144u}, {19u, 0x13Cu}, {31u, 0x14Cu}, {22u, 0x148u}, {20u, 0x140u}, {18u, 0x138u},
                                 {17u, 0x134u}, {16u, 0x130u}});
    put8(rt, self + 0x64u, 1u);
    const u32 entry = facet_entry(rt, ctx, source, 0x08D77484u);
    if (entry == 0u) {
        ctx.gpr[19] = self;
        ctx.gpr[21] = source;
        throw_call(frame, ctx, kThrowBadCast, 0x08C66554u, {});
        return;
    }

    const auto copy_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second, u32 first_scratch,
                                 u32 second_scratch) {
        (void)virtual_call(rt, ctx, entry, slot, {sp(first), entry});
        const u32 data = word(rt, sp(first));
        put(rt, self + length_field, word(rt, data - 0xCu));
        release_string(rt, ctx, data, sp(first_scratch));
        const u32 buffer = call_full(rt, ctx, kAllocate, {word(rt, self + length_field)}).v0;
        (void)virtual_call(rt, ctx, entry, slot, {sp(second), entry});
        (void)call_full(rt, ctx, kCopyChars, {sp(second), buffer, word(rt, self + length_field), 0u});
        release_string(rt, ctx, word(rt, sp(second)), sp(second_scratch));
        put(rt, self + buffer_field, buffer);
    };

    copy_string(0x10u, 0xCu, 8u, 0x20u, 0x1Cu, 6u, 5u);
    if (word(rt, self + 0xCu) != 0u) {
        (void)virtual_call(rt, ctx, entry, 0x10u, {sp(0x18u), entry});
        u32 data = word(rt, sp(0x18u));
        if (static_cast<s32>(word(rt, data - 4u)) >= 0) {
            (void)call_full(rt, ctx, 0x08C75524u, {sp(0x18u)});
            data = word(rt, sp(0x18u));
        }
        put8(rt, self + 0x10u, byte_s(rt, data) > 0 ? 1u : 0u);
        release_string(rt, ctx, word(rt, sp(0x18u)), sp(4u));
    } else {
        put8(rt, self + 0x10u, 0u);
    }
    copy_string(0x14u, 0x18u, 0x14u, 0x14u, 0x10u, 3u, 2u);
    copy_string(0x18u, 0x20u, 0x1Cu, 0xCu, 8u, 1u, 0u);
    put8(rt, self + 0x24u, virtual_call(rt, ctx, entry, 8u, {entry}));
    put8(rt, self + 0x25u, virtual_call(rt, ctx, entry, 0xCu, {entry}));

    const u32 cache = call_full(rt, ctx, kUseCtype, {source}).v0;
    const u32 first_table = word(rt, 0x08CE0E10u);
    widen(rt, ctx, cache, first_table, 0x24u, self + 0x26u, sp(0x24u), sp(0x124u));
    const u32 second_table = word(rt, 0x08CE0E14u);
    widen(rt, ctx, cache, second_table, 0x1Au, self + 0x4Au, sp(0x24u), sp(0x124u));
}

// ---- 0x08C6500C -----------------------------------------------------------------------------------------------------
// ---- 0x08C65F04 -----------------------------------------------------------------------------------------------------
void func_08C65F04(Runtime &rt, AllegrexContext &ctx) {
    GuestVarFrame frame(ctx, 0x190u);  // the blocks taken below move sp
    const auto fp = [&](u32 offset) { return frame.at(offset); };
    const u32 result = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 international = ctx.gpr[6] & 0xFFu;
    const u32 ios = ctx.gpr[7];
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[8])));
    const u32 value_low = ctx.gpr[10];
    const u32 value_high = ctx.gpr[11];

    const u32 iterator_failed = byte_u(rt, iterator + 4u);
    const u32 iterator_buffer = word(rt, iterator);
    put(rt, fp(0x138u), result);
    put8(rt, fp(0x1Cu), iterator_failed);
    put(rt, fp(0x13Cu), international);
    put(rt, fp(0x18u), iterator_buffer);
    put(rt, fp(0x140u), fill);
    const u32 locale = fp(8u);
    (void)call_full(rt, ctx, 0x08B5C450u, {locale, ios + 0x6Cu});
    const u32 ctype = call_full(rt, ctx, kUseCtype, {locale}).v0;

    ctx.gpr[29] -= 0x150u;  // the printed value
    const u32 printed = ctx.gpr[29];
    const u32 c_locale = call_full(rt, ctx, 0x08B5C230u).v0;
    put(rt, fp(4u), c_locale);
    const u32 length =
        call_full(rt, ctx, 0x08C6F354u,
                  {printed, 0u, 0x08CB5810u, ctx.gpr[7], value_low, value_high, fp(4u), 0u})
            .v0;
    put(rt, fp(0x134u), length);
    put(rt, fp(0x130u), printed + length);

    ctx.gpr[29] -= 0x150u;  // the widened characters
    const u32 wide = ctx.gpr[29];
    widen(rt, ctx, ctype, printed, word(rt, fp(0x130u)) - printed, wide, fp(0x20u), fp(0x120u));

    const u32 digits_string = fp(0xCu);
    (void)call_full(rt, ctx, 0x08C749D0u, {digits_string, wide, word(rt, fp(0x134u)), fp(1u)});
    const u32 put_money = word(rt, fp(0x13Cu)) != 0u ? 0x08C6500Cu : 0x08C65724u;
    const GuestResult written = call_full(
        rt, ctx, put_money, {word(rt, fp(0x138u)), fp(0x18u), ios, word(rt, fp(0x140u)), digits_string});
    put(rt, fp(0x124u), written.v1);
    const u32 data = word(rt, digits_string);
    const u32 failed = byte_u(rt, fp(0x124u));
    put(rt, fp(0x10u), written.v0);
    put(rt, fp(0x120u), written.v0);
    put8(rt, fp(0x14u), failed);
    release_string(rt, ctx, data, fp(0u));
    (void)call_full(rt, ctx, 0x08B5D34Cu, {locale});
    ctx.gpr[2] = word(rt, fp(0x10u));
    ctx.gpr[3] = word(rt, fp(0x14u));
}

// ---- 0x08C773A4 -----------------------------------------------------------------------------------------------------
constexpr u32 kFileWrite = 0x08B617A8u;

void func_08C773A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 characters = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    GuestVarFrame frame(ctx, 0x50u);  // the converted bytes taken below move sp
    const u32 to_next = frame.at(0u);
    const u32 from_next = frame.at(4u);
    save_slots(rt, ctx, frame.base(), {{30u, 0x3Cu}, {20u, 0x30u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x40u}, {22u, 0x38u},
                                       {21u, 0x34u}, {19u, 0x2Cu}, {18u, 0x28u}});
    // Leaves by a throw helper with the original's s0-s6 and fp: the unwinder starts from them.
    const auto leave = [&](u32 helper, u32 return_address, std::initializer_list<u32> live) {
        unsigned reg = 16u;
        for (const u32 value : live) ctx.gpr[reg++] = value;
        ctx.gpr[30] = frame.base();
        frame.leave_by_throw();
        ctx.gpr[31] = return_address;
        tail_call(ctx, helper, {0x08CB5C58u});
    };

    u32 facet = word(rt, self + 0x90u);
    if (facet == 0u) {
        leave(kThrowBadCast, 0x08C77590u, {self, count, ctx.gpr[18], ctx.gpr[19], characters});
        return;
    }
    if (virtual_call(rt, ctx, facet, 0x18u, {facet}) != 0u) {  // no conversion
        const u32 written = call_full(rt, ctx, kFileWrite, {self + 0x24u, characters, count}).v0;
        ctx.gpr[2] = written == count ? 1u : 0u;
        return;
    }
    facet = word(rt, self + 0x90u);
    const u32 state = self + 0x48u;
    const u32 longest = virtual_call(rt, ctx, facet, 0x20u, {facet});
    facet = word(rt, self + 0x90u);
    const u32 room = longest * count;
    const u32 converted = frame.alloca_bytes(room, 0x1Eu, 4u);
    const u32 result = virtual_call(rt, ctx, facet, 8u,
                                    {facet, state, characters, characters + count, from_next, converted,
                                     converted + room, to_next});

    u32 source = converted;
    u32 length = 0u;
    if (result < 2u) {
        length = word(rt, to_next) - converted;
    } else if (result == 3u) {
        source = characters;
        length = count;
    } else {
        leave(kThrowFailure, 0x08C7759Cu, {self, count, result, characters, characters, state, from_next});
        return;
    }

    const u32 sink = self + 0x24u;
    u32 written = call_full(rt, ctx, kFileWrite, {sink, source, length}).v0;
    u32 expected = length;
    if (result == 1u && length == written) {  // partial: convert the rest and write it
        facet = word(rt, self + 0x90u);
        const u32 again = virtual_call(rt, ctx, facet, 8u,
                                       {facet, state, word(rt, from_next), word(rt, self + 0x14u), from_next, source,
                                        source + written, to_next});
        const u32 next = word(rt, to_next);
        if (again == 2u) {
            leave(kThrowFailure, 0x08C7759Cu, {next, length, result, source, sink, state, from_next});
            return;
        }
        expected = next - source;
        written = call_full(rt, ctx, kFileWrite, {sink, source, expected}).v0;
    }
    ctx.gpr[2] = written == expected ? 1u : 0u;
}

}  // namespace
}  // namespace walls_e1
}  // namespace gt::game

GT_DECOMP(0x08C6304Cu, gt::game::walls_e1::func_08C6304C, gt::ReturnKind::Word);
GT_DECOMP(0x08C661C4u, gt::game::walls_e1::func_08C661C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C65F04u, gt::game::walls_e1::func_08C65F04, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C773A4u, gt::game::walls_e1::func_08C773A4, gt::ReturnKind::Word);
