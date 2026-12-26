// Main-session batch 137 (draft, unverified): six large float-heavy functions written as structured C from `tools.disasm`.
// No names: none has evidence. Floats are single precision as on the Allegrex FPU (psp_mul for the multiplies).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_137 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments in f12..: v0, v1 and f0 are the callee's afterwards.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `trunc.w.s`: round toward zero, saturating (NaN and positive overflow give 0x7FFFFFFF).
s32 trunc_w_s(float value) {
    if (value != value) return 0x7FFFFFFF;
    if (value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// --- 0x08810FAC (a0 = object, a1 = destination, a2, a3, t0, t1): draws a seven-digit counter and two small numbers into `destination`
// through 0x089DB078 / 0x089DAEA0 (glyph rows of the table at *(object + 0x224)); ends with a tail call to 0x089DB5CC.
// The table's float at +8 is a row count n; row i starts at table + ((i - (n - 1)) << 4) + 0x300.
u32 row_address(Runtime &rt, u32 table, s32 index) {
    const s32 count = trunc_w_s(float_at(rt, table + 8u));
    return table + (static_cast<u32>(index - (count - 1)) << 4) + 0x300u;
}
void glyph(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 slot, u32 row, float f14, float f15) {
    callf(rt, ctx, 0x089DB078u, {destination, slot}, {float_at(rt, row), float_at(rt, row + 4u), f14, f15});
}



float float_from(u32 bits) { return std::bit_cast<float>(bits); }
// The FPU's divide: 0/0 and inf/inf are the PSP's default NaN (0x7FC00000).
float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return float_from(0x7FC00000u);
    return a / b;
}
float field(Runtime &rt, u32 base, u32 offset) { return float_at(rt, base + offset); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// --- 0x08B6975C: argument reduction of a double (a0 = low word, a1 = high word) modulo pi/2 (the fdlibm __ieee754_rem_pio2 shape) with
// the double arithmetic done by the soft-float helpers: 0x08B712B0 / 0x08B71328 (the two add-class ops), 0x08B71394 (multiply),
// 0x08B71DC8 (to int), 0x08B71CE0 (from int), 0x08B6E268 (absolute value), 0x08B71980 (compare), 0x08B6C518 (large-argument reduction).
// a2 = output pair (y0 at +0, y1 at +8, each as low/high words); v0 = the quadrant count (negated for a negative argument).
struct Dbl {
    u32 lo;
    u32 hi;
};
Dbl dbl_op(Runtime &rt, AllegrexContext &ctx, u32 target, Dbl a, Dbl b) {
    const GuestResult r = callf(rt, ctx, target, {a.lo, a.hi, b.lo, b.hi}, {});
    return {r.v0, r.v1};
}
// `ext rd, rs, 20, 11`: the biased exponent field of a double's high word.
s32 exponent_of(u32 high) { return static_cast<s32>((high << 1) >> 21); }
Dbl dbl_const(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
void put_dbl(Runtime &rt, u32 address, Dbl value) {
    put(rt, address, value.lo);
    put(rt, address + 4u, value.hi);
}

// --- 0x08B76AC0 (a0 = an index object, a1 = a key): looks `key` up in the object's table of ranges, (re)building the table first when
// the packed header word at +0x10 says it is stale. obj+0x10: bit 0 = built, bit 1 = list-of-lists, bit 2 = packed ranges, bits 3-10 =
// the packed kind, bits 11.. = the entry count; obj+0xC = the table (+0 next, +4 count, +8.. entry pointers), obj+0 = the lowest key.
// The rebuild merges two freshly allocated tables (0x08B35DA0) with the comparator chosen from the flags (0x08B773C0 / 0x08B760A8 /
// 0x08B76080), then the search is a binary search over the entries (start at +8, size at +0xC). v0 = the entry found, or 0.
void func_08B76AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    const u32 sentinel = 0x08D72CF0u;
    const auto abort_path = [&]() { call(rt, ctx, 0x08B77B04u); };
    const auto lookup = [&](u32 flags) {
        u32 found = 0u;
        if (flags & 1u) {
            if (flags & 4u) {
                const u32 table = word(rt, object + 0xCu);
                const u32 high_start = word(rt, table + 4u);
                if (high_start != 0u) {
                    u32 low = 0u;
                    u32 high = high_start;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const u32 entry = word(rt, table + 8u + (mid << 2));
                        const u32 packed = call(rt, ctx, 0x08B75F68u, {entry + 4u - word(rt, entry + 4u)});
                        const u32 kind = (packed << 24) >> 24;
                        const u32 info = call(rt, ctx, 0x08B75EDCu, {kind, object});
                        const u32 start_at = call(rt, ctx, 0x08B75DA0u, {kind, info, entry + 8u, frame.at(4u)});
                        call(rt, ctx, 0x08B75DA0u, {kind & 0xFu, 0u, start_at, frame.at(0u)});
                        const u32 start = word(rt, frame.at(4u));
                        if (key < start) {
                            high = mid;
                        } else {
                            if (key < start + word(rt, frame.at(0u))) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            } else if ((flags & 0x7F8u) != 0u) {
                const u32 table = word(rt, object + 0xCu);
                const u32 kind = (flags << 21) >> 24;
                const u32 info = call(rt, ctx, 0x08B75EDCu, {kind, object});
                const u32 total = word(rt, table + 4u);
                if (total != 0u) {
                    u32 low = 0u;
                    u32 high = total;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const u32 entry = word(rt, table + 8u + (mid << 2));
                        const u32 start_at = call(rt, ctx, 0x08B75DA0u, {kind, info, entry + 8u, frame.at(0u)});
                        call(rt, ctx, 0x08B75DA0u, {kind & 0xFu, 0u, start_at, frame.at(4u)});
                        const u32 start = word(rt, frame.at(0u));
                        if (key < start) {
                            high = mid;
                        } else {
                            if (key < start + word(rt, frame.at(4u))) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            } else {
                const u32 table = word(rt, object + 0xCu);
                u32 high = word(rt, table + 4u);
                if (high != 0u) {
                    u32 low = 0u;
                    do {
                        const u32 mid = (low + high) >> 1;
                        const u32 entry = word(rt, table + 8u + (mid << 2));
                        const u32 start = word(rt, entry + 8u);
                        if (key < start) {
                            high = mid;
                        } else {
                            if (key < start + word(rt, entry + 0xCu)) { found = entry; break; }
                            low = mid + 1u;
                        }
                    } while (low < high);
                }
            }
        } else if (flags & 2u) {
            for (u32 list = word(rt, object + 0xCu); word(rt, list) != 0u; list += 4u) {
                found = call(rt, ctx, 0x08B764ACu, {object, word(rt, list), key});
                if (found != 0u) break;
            }
        } else {
            found = call(rt, ctx, 0x08B764ACu, {object, word(rt, object + 0xCu), key});
        }
        ctx.gpr[2] = found;
    };
    const u32 entry_flags = word(rt, object + 0x10u);
    put(rt, frame.at(0x30u), key);
    if (entry_flags & 1u) {
        lookup(entry_flags);
        return;
    }
    u32 count = entry_flags >> 11;
    put(rt, frame.at(0x2Cu), count);
    if (count == 0u) {
        // recount the entries of the list-of-lists (or of the single table), then build when something is there
        u32 total;
        if (entry_flags & 2u) {
            total = 0u;
            for (u32 list = word(rt, object + 0xCu); word(rt, list) != 0u; list += 4u) total += call(rt, ctx, 0x08B7634Cu, {object, word(rt, list)});
            ctx.gpr[2] = total;
        } else {
            total = call(rt, ctx, 0x08B7634Cu, {object, word(rt, object + 0xCu)});
        }
        put(rt, frame.at(0x2Cu), total);
        put(rt, object + 0x10u, (word(rt, object + 0x10u) & 0x7FFu) | (total << 11));
        const u32 stored = word(rt, object + 0x10u);
        if (total != (stored >> 11)) put(rt, object + 0x10u, stored & 0x7FFu);
        count = total;
        if (count == 0u) {
            if (key < word(rt, object)) { ctx.gpr[2] = 0u; return; }
            lookup(word(rt, object + 0x10u));
            return;
        }
    }
    // Build the merged table for `count` entries.
    const u32 bytes = (count << 2) + 8u;
    const u32 first = call(rt, ctx, 0x08B35DA0u, {bytes});
    put(rt, frame.at(8u), first);
    if (first != 0u) {
        put(rt, first + 4u, 0u);
        const u32 second = call(rt, ctx, 0x08B35DA0u, {bytes});
        put(rt, frame.at(0xCu), second);
        if (second != 0u) put(rt, second + 4u, 0u);
        if (word(rt, object + 0x10u) & 2u) {
            for (u32 list = word(rt, object + 0xCu); word(rt, list) != 0u; list += 4u) call(rt, ctx, 0x08B76638u, {object, frame.at(8u), word(rt, list)});
        } else {
            call(rt, ctx, 0x08B76638u, {object, frame.at(8u), word(rt, object + 0xCu)});
        }
        u32 chain = word(rt, frame.at(8u));
        put(rt, frame.at(0x28u), chain);
        if (chain != 0u && word(rt, chain + 4u) != word(rt, frame.at(0x2Cu))) { abort_path(); return; }
        const u32 flags = word(rt, object + 0x10u);
        const u32 comparator = (flags & 4u) ? 0x08B773C0u : ((flags & 0x7F8u) != 0u ? 0x08B760A8u : 0x08B76080u);
        put(rt, frame.at(0x1Cu), comparator);
        u32 merged = word(rt, frame.at(0xCu));
        put(rt, frame.at(0x24u), merged);
        if (merged == 0u) {
            call(rt, ctx, 0x08B76274u, {object, comparator, chain});
        } else {
            u32 kept = 0u;      // t0
            u32 moved = 0u;     // t1
            const u32 entries = word(rt, chain + 4u);
            put(rt, frame.at(0x20u), entries);
            if (entries != 0u) {
                // Link every entry to the previous smaller one (a chain of A's entries in B's slots).
                u32 placed = 0u;
                u32 link = sentinel;
                for (;;) {
                    put(rt, merged + 8u + (placed << 2), link);
                    const u32 current = placed++;
                    link = chain + 8u + (current << 2);
                    if (placed == entries) break;
                    for (;;) {
                        if (link == sentinel) break;
                        const s32 order = static_cast<s32>(call_indirect(rt, ctx, comparator, {object, word(rt, chain + 8u + (placed << 2)), word(rt, link)}));
                        if (order >= 0) break;
                        const u32 slot = merged + (((link - (chain + 8u)) >> 2) << 2);
                        link = word(rt, slot + 8u);
                        put(rt, slot + 8u, 0u);
                        if (link == sentinel) break;
                    }
                }
                // Split the entries: those whose slot stayed linked remain in A, the others move to B.
                u32 scan_b = merged;
                u32 scan_a = chain;
                u32 write_a = chain + 8u;
                u32 write_b = merged + 8u;
                u32 index = 0u;
                do {
                    const u32 slot = word(rt, scan_b + 8u);
                    const u32 value = word(rt, scan_a + 8u);
                    ++index;
                    if (slot != 0u) {
                        ++kept;
                        put(rt, write_a, value);
                        write_a += 4u;
                    } else {
                        ++moved;
                        put(rt, write_b, value);
                        write_b += 4u;
                    }
                    scan_b += 4u;
                    scan_a += 4u;
                } while (word(rt, frame.at(0x20u)) != index);
                chain = word(rt, frame.at(8u));
                merged = word(rt, frame.at(0xCu));
            }
            put(rt, word(rt, frame.at(0x28u)) + 4u, kept);
            put(rt, word(rt, frame.at(0x24u)) + 4u, moved);
            if (word(rt, chain + 4u) + word(rt, merged + 4u) != word(rt, frame.at(0x2Cu))) { abort_path(); return; }
            call(rt, ctx, 0x08B76274u, {object, word(rt, frame.at(0x1Cu)), merged});
            merged = word(rt, frame.at(0xCu));
            const u32 merged_count = word(rt, merged + 4u);
            if (merged_count != 0u) {
                const u32 target = word(rt, frame.at(8u));
                u32 sorted = word(rt, target + 4u);
                u32 position = merged + (merged_count << 2) + 4u;
                u32 down = merged_count;
                u32 done = 0u;
                do {
                    down -= 1u;
                    const u32 item = word(rt, position);
                    put(rt, frame.at(0x18u), item);
                    if (sorted != 0u) {
                        u32 source = target + (sorted << 2) + 4u;
                        u32 sink = target + ((sorted + down) << 2) + 8u;
                        u32 walk = sorted;
                        u32 shifted = 0u;
                        for (;;) {
                            const u32 next = walk - 1u;
                            const s32 order = static_cast<s32>(call_indirect(rt, ctx, word(rt, frame.at(0x1Cu)), {object, word(rt, source), item}));
                            if (order <= 0) { sorted = walk; break; }
                            put(rt, sink, word(rt, source));
                            ++shifted;
                            source -= 4u;
                            sink -= 4u;
                            if (sorted == shifted) { sorted = next; break; }
                            walk = next;
                        }
                    }
                    put(rt, target + ((sorted + down) << 2) + 8u, item);
                    ++done;
                    position -= 4u;
                } while (done != merged_count);
                put(rt, target + 4u, word(rt, target + 4u) + word(rt, merged + 4u));
            }
            call(rt, ctx, 0x08B35254u, {merged});
        }
        const u32 table = word(rt, frame.at(8u));
        put(rt, table, word(rt, object + 0xCu));
        put(rt, object + 0xCu, table);
        put(rt, object + 0x10u, word(rt, object + 0x10u) | 1u);
    }
    if (key < word(rt, object)) { ctx.gpr[2] = 0u; return; }
    lookup(word(rt, object + 0x10u));
}

} // namespace
} // namespace new_batch_main_137
} // namespace gt::game

#define NEW137(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_137::name, gt::ReturnKind::kind)
NEW137(0x08B76AC0u, func_08B76AC0, Word);
