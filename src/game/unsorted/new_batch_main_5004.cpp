
// ===== merged from draft batch 129 (mergedrafts.sh) =====
// New batch main-129: 11 big functions (about 260 instructions each), hand-written structured C from tools.disasm.
// Shapes: counted-pointer (shared_ptr style) assignments and releases, an inlined first-fit pool allocator, string cell releases,
// object builders. DRAFT: unverified, the gate has not run on any of them.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_129 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's (v0 / v1 / f0 of the callee).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call the way the compiler issues it: v1 = the vtable, v0 = the slot's function, then jalr v0.
inline GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments);
}
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

// ll/sc steps on a word of guest memory (single-threaded here): both leave v1 = the address and v0 = 1 (the successful sc).
// The decrement leaves a0 = the old value and answers true when it was 1 (the count reached zero).
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    put(rt, address, old + 1u);
}
// A counted block: use count at +4 down; at zero virtual slot 8, then the weak count at +8 down and at zero slot 0xC (a0 = the block).
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (count_down(rt, ctx, block + 4u)) {
        (void)call_virtual_full(rt, ctx, block, 8u, {block});
        if (count_down(rt, ctx, block + 8u)) (void)call_virtual_full(rt, ctx, block, 0xCu, {block});
    }
}
// The counted-pointer slot assignment: unless the slot already holds `block`, the new block's use count goes up, the old block is
// released and the slot takes the new one.
inline void assign_counted(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    if (word(rt, slot) == block) return;
    if (block != 0u) count_up(rt, ctx, block + 4u);
    const u32 old = word(rt, slot);
    if (old != 0u) release_shared(rt, ctx, old);
    put(rt, slot, block);
}

// ---- functions ----

// 0x08963418 (out = a0, in = a1): out[0..3] = 0; in[0] = text, in[1] = other text. A non-null text builds a counted block
// (strings on the stack, a 0xA0-byte object, a 0x10-byte counted block with vtable 0x08CC6928), out[0] = the object, out[1] = the counted
// block (assigned with reference counting); a non-null in[1] does the same through func_08BE449C into out[2] / out[3].

// The pool allocator state used by func_088B3428 (D_08D75F5C): [4] = vector begin of the chunk list, [8] = its end, [0x14] = the free-list rover,
// [0x18] = the next chunk size in 8-byte units, [0x1C] / [0x20] / [0x24] = totals. D_08D75F50 is its construction guard byte.
constexpr u32 kPool = 0x08D75F5Cu;
constexpr u32 kPoolGuard = 0x08D75F50u;

// The guarded construction: the byte guard is zero and func_08B6441C grants it -> the pool fields get their first values (pool[0] = 0 is the
// store in the delay slot of the release call), func_08B64494 releases the guard and func_08B77B1C registers the destructor 0x088B276C.
void pool_construct_once(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(kPoolGuard) != 0u) return;
    if (call(rt, ctx, 0x08B6441Cu, {kPoolGuard}) == 0u) return;
    put(rt, kPool + 0x18u, 0x1001u);
    put(rt, kPool + 0xCu, 0x08D75F68u);
    put(rt, kPool + 0x10u, 0u);
    put(rt, kPool + 4u, 0u);
    put(rt, kPool + 8u, 0u);
    put(rt, kPool + 0x14u, 0x08D75F68u);
    put(rt, kPool + 0x1Cu, 0u);
    put(rt, kPool + 0x20u, 0u);
    put(rt, kPool + 0x24u, 0u);
    put(rt, kPool, 0u);
    call(rt, ctx, 0x08B64494u, {kPoolGuard});
    call(rt, ctx, 0x08B77B1Cu, {0x088B276Cu});
}

// Puts the block `block` (header [0] = next, [1] = size in 8-byte units) back into the address-sorted circular free list, searching from `rover`,
// merging it with the following and the preceding free blocks when they touch; pool[0x20] goes down by its size and the rover becomes the
// preceding block.
void pool_free_block(Runtime &rt, u32 block, u32 rover) {
    u32 prev = rover;
    for (;;) {
        const u32 next = word(rt, prev);
        if (prev < block && block < next) break;
        if (!(prev < next) && (prev < block || block < next)) break;
        prev = next;
    }
    put(rt, kPool + 0x20u, word(rt, kPool + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 next = word(rt, prev);
    if (block + (size << 3) != next) {
        put(rt, block, next);
    } else {
        const u32 next_size = word(rt, next + 4u);
        const u32 next_next = word(rt, next);
        put(rt, block + 4u, size + next_size);
        put(rt, block, next_next);
    }
    const u32 prev_size = word(rt, prev + 4u);
    if (block != prev + (prev_size << 3)) {
        put(rt, prev, block);
    } else {
        const u32 block_size = word(rt, block + 4u);
        const u32 block_next = word(rt, block);
        put(rt, prev + 4u, prev_size + block_size);
        put(rt, prev, block_next);
    }
    put(rt, kPool + 0x14u, prev);
}

// 0x088B3428 (this = a0, x = a1, y = a2): this[0] = 0x08CC30D0, this[1] = 0; the pool (built once) lends and takes back one 16-byte unit
// (a first-fit search of its free list, growing it with a new chunk when nothing fits), then this[1] = a new 0x338-byte object
// built by func_088B301C(object, x, y). v0 = that call's.
void func_088B3428(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 x = ctx.gpr[5];
    const u32 y = ctx.gpr[6];
    put(rt, self, 0x08CC30D0u);
    put(rt, self + 4u, 0u);
    pool_construct_once(rt, ctx);
    u32 payload = 0u;
    u32 rover = word(rt, kPool + 0x14u);
    for (;;) {
        u32 block = word(rt, rover);
        const u32 size = word(rt, block + 4u);
        if (size >= 2u) {
            if (size == 2u) {
                put(rt, rover, word(rt, block));
            } else {
                put(rt, block + 4u, size - 2u);
                block += (size - 2u) << 3;
                put(rt, block + 4u, 2u);
            }
            put(rt, kPool + 0x14u, rover);
            const u32 used = word(rt, kPool + 0x20u) + 2u;
            const u32 peak = word(rt, kPool + 0x24u);
            put(rt, kPool + 0x20u, used);
            if (peak < used) put(rt, kPool + 0x24u, used);
            payload = block + 8u;
            break;
        }
        if (word(rt, kPool + 0x14u) != block) {
            rover = block;
            continue;
        }
        // Nothing fits after a whole turn of the free list: a new chunk, at least 2 units.
        u32 units = word(rt, kPool + 0x18u);
        u32 bytes = units << 3;
        if (units < 3u) {
            units = 2u;
            bytes = 0x10u;
        }
        const u32 chunk = call(rt, ctx, 0x08B2B4D8u, {0x10u, bytes});
        put(rt, frame.at(0), chunk);
        if (chunk == 0u) {
            payload = 0u;
            break;
        }
        const u32 next_units = word(rt, kPool + 0x18u);
        const u32 begin = word(rt, kPool + 4u);
        const u32 end = word(rt, kPool + 8u);
        put(rt, kPool + 0x18u, next_units + (next_units >> 1));
        if (begin == end) {
            call(rt, ctx, 0x08BB13D4u, {kPool, begin, frame.at(0)});
        } else {
            if (begin != 0u) put(rt, begin, chunk);
            put(rt, kPool + 4u, word(rt, kPool + 4u) + 4u);
        }
        const u32 chunk_again = word(rt, frame.at(0));
        put(rt, kPool + 0x1Cu, units + word(rt, kPool + 0x1Cu));
        put(rt, chunk_again + 4u, units);
        put(rt, kPool + 0x20u, units + word(rt, kPool + 0x20u));
        if (chunk_again + 8u != 0u) pool_free_block(rt, chunk_again, word(rt, kPool + 0x14u));
        rover = word(rt, kPool + 0x14u);
        payload = 0u;
        if (rover == 0u) break;
    }
    pool_construct_once(rt, ctx);
    if (payload != 0u) pool_free_block(rt, payload - 8u, word(rt, kPool + 0x14u));
    const u32 object = call(rt, ctx, 0x08B62344u, {0x338u});
    call(rt, ctx, 0x088B301Cu, {object, x, y});
    put(rt, self + 4u, object);
}

// 0x088D9178 (this = a0, flag = a1 & 0xFF): a 64-bit stamp (this[0x94]:this[0x90]) is compared with the pending one (this[0x70C]:this[0x708]):
// an empty pending stamp is first computed by func_088D9C24 (the four 0x2F8-byte records at this[0xC0] get their byte +0x10 cleared; a zero flag
// answers 0 right after), a stamp that is already ahead answers 0, a pending one ahead of the current stamp is waited for (func_08B1A844 /
// func_08B2E2B8(10000) loop). Then the three counted-pointer pairs of the object at this + 0x65C are moved out: func_08B8FE44 / func_08B90024
// rebuild them into this + 0x668 / 0x66C / 0x670 / 0x674 (counted pointers assigned), the temporaries are released, the pending stamp is cleared
// and the answer is 1.

// 0x089CFE68 (this = a0, owner = a1, count = a2): this has two vectors of counted pointers (headers at this + 0x160 + 12 * this[0x178]); the
// active one is resized to `count` entries through the other one (func_08B344E0 / func_08B3457C lock D_08CF5134 around the swap): each of the first
// `count` entries of the spare vector becomes a copy of the active entry (a fresh 0x24-byte object when the active vector is shorter), the active index
// flips (this[0x178] = 1 - this[0x178]), func_089CE914(this, this[0x198]) runs and this[0x1A4] = -1. A non-null owner is then registered in a local tree
// (func_08BF9104 / func_08BF99BC) with a 0xC-byte holder (vtable 0x08CCF278), func_089A9314(owner, temp) and func_089FD82C(temp). Finally the entries of the old vector from
// `count` on are visited (func_08969178 / func_08969188 on temporaries, the counted pointer in the entry replaced, func_089BA4D8 / func_089BA6CC on the entry's object).
// v0 = fp[0] when count equals the current size (early return), else the last unlock's answer (D_08CF510C).

// 0x089E8408 (this = a0, owner = a1, width = a2, height = a3): the two-dimensional sibling of func_089CFE68: count = width * height, the vectors
// of counted pointers have their headers at this + 0x168 + 12 * this[0x180] (lock D_08CF5734 / D_08CF575C), the active index flips at this[0x180],
// func_089E7C4C(this, this[0x19C]) runs, this[0x1A8] = -1, the owner (kept in a register, not on the stack) is registered with the holder vtable 0x08CCF8F8,
// then this[0x154] = width, this[0x158] = height and the old vector's entries from `count` on are visited.
// v0 = this + 0x160 + 12 * index (the active header) when count equals the current size (early return), else the last unlock's answer.

// ---- COW string pieces (the standard library's basic_string inlined) used by func_089861BC ----
constexpr u32 kEmptyStringRep = 0x08D74FD0u;  // the shared empty rep; its data is at +0xC

inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline bool is_space_char(s32 c) { return c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B; }

// Appends `ch` to the string whose data pointer is stored at `holder`: the rep (data - 0xC: [0] length, [1] capacity, [2] use count) is made
// unique / larger with func_08B864EC(holder, length + 1, rep) when the capacity is too small or the string is shared, the byte goes at data + length,
// the use count is cleared, the length becomes length + 1 and the terminator is written.
void string_append_char(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 ch) {
    const u32 data = word(rt, holder);
    const u32 rep = data - 0xCu;
    const u32 new_length = word(rt, rep) + 1u;
    if (word(rt, rep + 4u) < new_length || static_cast<s32>(word(rt, rep + 8u)) > 0) {
        call(rt, ctx, 0x08B864ECu, {holder, new_length, rep});
    }
    const u32 current = word(rt, holder);
    rt.memory().store8(current + word(rt, current - 0xCu), static_cast<std::uint8_t>(ch));
    const u32 settled = word(rt, holder);
    put(rt, settled - 4u, 0u);
    put(rt, settled - 0xCu, new_length);
    rt.memory().store8(settled + new_length, 0u);
}
// The string destructor: nothing for the shared empty rep, otherwise the use count (data - 4) goes down by func_08B60804 and a result that is
// not positive frees the rep with func_08B8542C(rep, scratch).
void string_release(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// 0x089861BC (this = a0, cursor = a1: a1[0] = the text pointer): parses `#<digits> "<text>"`. Leading white space is skipped, '#' must follow, then
// white space and a digit; the digits are collected in a string (sp + 8), converted with func_08B77BFC into this[3], white space is skipped again and a
// '"' must follow; the quoted text goes into the string again (an unterminated quote answers 0). A text equal (func_08B36170 compare, length
// difference when equal prefixes) to the constant at 0x08CA3958 (built with func_08B85EB8) is not copied into this[1]; the text always goes to this[2]
// (func_08B855E0). v0 = 1 when the whole form parsed, else 0 (the string temporaries released on every path).
void func_089861BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 holder = frame.at(8);
    u32 cursor = word(rt, ctx.gpr[5]);
    s32 c;
    do {
        c = signed_byte(rt, cursor);
        ++cursor;
    } while (is_space_char(c));
    if (c != 0x23) {
        ctx.gpr[2] = 0u;
        return;
    }
    do {
        c = signed_byte(rt, cursor);
        ++cursor;
    } while (is_space_char(c));
    if (static_cast<u32>(c - 0x30) >= 10u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, holder, kEmptyStringRep + 0xCu);
    u32 next;  // s2: the address after the character at `cursor`
    for (;;) {
        string_append_char(rt, ctx, holder, static_cast<u32>(c));
        next = cursor + 1u;
        c = signed_byte(rt, cursor);
        if (c == 0) {
            // The number ended the text: nothing to convert.
            string_release(rt, ctx, word(rt, holder), frame.at(3));
            ctx.gpr[2] = 0u;
            return;
        }
        if (static_cast<u32>(c - 0x30) >= 10u) break;
        cursor = next;
    }
    // A non-digit follows: the digits become the number this[3].
    const u32 number = call(rt, ctx, 0x08B77BFCu, {word(rt, holder)});
    put(rt, self + 0xCu, number);
    const u32 digits_rep = word(rt, holder) - 0xCu;
    if (digits_rep != kEmptyStringRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {digits_rep + 8u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {digits_rep, frame.at(3)});
        }
    }
    c = signed_byte(rt, cursor);
    for (;;) {
        const bool space = is_space_char(c);
        cursor = next;
        if (!space) break;
        ++next;
        c = signed_byte(rt, cursor);
    }
    if (c != 0x22) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, holder, kEmptyStringRep + 0xCu);
    // `next` is the address of the first text byte, the loop reads on from the one after it.
    u32 text_cursor = next + 1u;
    s32 first = signed_byte(rt, next);
    u32 result = 0u;  // s0
    bool closed = false;
    if (first == 0) {
        // no text at all: the string (empty) is released below, answer 0
    } else {
        s32 ch = first;
        for (;;) {
            if (ch == 0x22) {
                closed = true;
                break;
            }
            string_append_char(rt, ctx, holder, static_cast<u32>(ch));
            ch = signed_byte(rt, text_cursor);
            ++text_cursor;
            if (ch == 0) break;
        }
    }
    if (closed) {
        call(rt, ctx, 0x08B85EB8u, {frame.at(4), 0x08CA3958u, frame.at(2)});
        const u32 parsed = word(rt, holder);
        const u32 constant = word(rt, frame.at(4));
        const u32 parsed_length = word(rt, parsed - 0xCu);
        const u32 constant_rep = constant - 0xCu;
        const u32 constant_length = word(rt, constant - 0xCu);
        put(rt, frame.at(0xC), parsed_length);
        const u32 limit_at = constant_length < parsed_length ? frame.at(0x10) : frame.at(0xC);
        put(rt, frame.at(0x10), constant_length);
        result = parsed_length - constant_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {parsed, constant, word(rt, limit_at), parsed_length});
        if (compared != 0u) result = compared;
        if (constant_rep != kEmptyStringRep) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {constant - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {constant_rep, frame.at(1)});
            }
        }
        if (result == 0u) call(rt, ctx, 0x08B855E0u, {holder, self + 4u});
        call(rt, ctx, 0x08B855E0u, {self + 8u, holder});
        result = 1u;
    }
    const u32 final_data = word(rt, holder);
    const u32 final_rep = final_data - 0xCu;
    if (final_rep != kEmptyStringRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {final_data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {final_rep, frame.at(0)});
        }
    }
    ctx.gpr[2] = result;
}

inline float fconst(u32 bits) { return std::bit_cast<float>(bits); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// A guest call with one float argument (f12) whose float result (f0) is returned and also left in ctx.fpr[0].
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float f12) {
    return call_keep(rt, ctx, target, arguments, {f12}).f0;
}

// 0x08948D04 (this = a0, params = a1): a float score from the state at `this` (offsets 0x20, 0x24, 0x68, 0x3A4, 0x418, 0x1350..0x1408, 0x13CC..0x13E0,
// 0x140F, 0x141C) and params[0] / params[1], using func_08949A08 / func_08947A30 (the time term), two func_0894268C records (kinds 0 and 2), func_08946C58 /
// func_089467AC (per-record curves) and func_08B49D7C (a power-like function). v0 untouched; f0 = the score * 0.8 (ReturnKind::Float).
void func_08948D04(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 params = ctx.gpr[5];
    float f20 = float_at(rt, params);
    call_keep(rt, ctx, 0x08949A08u, {self, params});
    float f0 = call_keep(rt, ctx, 0x08947A30u, {self + 0x270u}).f0;
    float f2 = float_at(rt, self + 0x1400u);
    float f5 = fconst(0x3ECCCCCDu);
    float f1 = float_at(rt, self + 0x1408u);
    f2 = f2 - f5;
    float f3 = float_at(rt, self + 0x1404u);
    s32 v0 = signed_half(rt, self + 0x13E0u);
    const float f6 = fconst(0x3F000000u);
    f3 = f3 + f1;
    f2 = psp_mul(f2, f5);
    v0 = v0 - 0x41A;
    f3 = psp_mul(f3, f6);
    f2 = f2 + f5;
    const float f7 = static_cast<float>(v0);
    f5 = float_at(rt, self + 0x1354u);
    float f4 = float_at(rt, self + 0x1350u);
    f1 = 0.0f;
    f3 = f3 - f2;
    f4 = f4 + f5;
    const bool negative = f7 < f1;
    f5 = fconst(0x3F800000u);
    const float f25 = f20 + f0;
    float f28 = psp_mul(f4, f6);
    const float f30 = f3 + f5;
    if (negative) {
        f0 = psp_mul(f7, f7);
        f1 = fconst(0x480D0400u);
        f2 = fconst(0x3F59999Au);
        f0 = f0 / f1;
        f0 = f0 + f2;
        if (f0 < f5) f0 = f5;
        f28 = psp_mul(f28, f0);
    }
    if (rt.memory().load8(self + 0x140Fu) == 7u) {
        f0 = float_at(rt, self + 0x141Cu);
        f1 = float_at(rt, self + 0x13CCu);
        f2 = fconst(0x3F800000u);
        f0 = f0 / f1;
        f0 = f0 + f2;
        f28 = psp_mul(f28, f0);
    }
    const u32 record_a = call(rt, ctx, 0x0894268Cu, {self, 0u, 0u});
    const u32 record_b = call(rt, ctx, 0x0894268Cu, {self, 2u, 0u});
    f0 = float_at(rt, self + 0x1404u);
    f2 = fconst(0x451C4002u);
    float f22 = float_at(rt, self + 0x13D0u);
    f0 = psp_mul(f0, f2);
    f1 = float_at(rt, self + 0x1408u);
    float f21 = float_at(rt, self + 0x13D4u);
    const float f24 = fconst(0x3F000000u);
    f1 = psp_mul(f1, f2);
    f22 = f22 + f0;
    f3 = float_at(rt, record_a + 8u);
    f4 = float_at(rt, record_b + 8u);
    f21 = f21 + f1;
    f22 = psp_mul(f22, f24);
    f1 = float_at(rt, self + 0x3A4u);
    f2 = float_at(rt, self + 0x24u);
    f0 = float_at(rt, self + 0x20u);
    f22 = f22 + f1;
    f2 = psp_mul(f3, f2);
    f0 = psp_mul(f4, f0);
    f21 = psp_mul(f21, f24);
    f1 = float_at(rt, self + 0x418u);
    const float curve_a_arg = f22;
    f2 = f2 + f0;
    f21 = f21 + f1;
    f0 = float_at(rt, self + 0x1350u);
    f1 = float_at(rt, self + 0x1354u);
    const float f26 = psp_mul(f3, f0);
    f0 = fconst(0x3F308D3Du);
    const float f27 = psp_mul(f4, f1);
    const float f29 = psp_mul(f2, f0);
    f0 = call_float(rt, ctx, 0x08946C58u, {self, 0u}, curve_a_arg);
    f20 = f0;
    const float curve_b_arg = f21;
    f0 = call_float(rt, ctx, 0x08946C58u, {self, 2u}, curve_b_arg);
    const float f23_first = f0;
    f0 = call_float(rt, ctx, 0x089467ACu, {record_a + 0x224u}, f20);
    f20 = f0;
    f0 = call_float(rt, ctx, 0x089467ACu, {record_b + 0x224u}, f23_first);
    f0 = psp_mul(f27, f0);
    f20 = psp_mul(f26, f20);
    const u32 mode = rt.memory().load8(self + 0x270u);
    f21 = psp_mul(f21, f0);
    f22 = psp_mul(f22, f20);
    f21 = f21 + f21;
    f22 = f22 + f22;
    const float speed_scale = fconst(0x40FAE148u);
    if (mode == 0u) {
        f1 = psp_mul(f25, speed_scale);
        f3 = 0.0f;
    } else if (mode == 1u) {
        f3 = psp_mul(f25, speed_scale);
        f1 = 0.0f;
    } else {
        f1 = psp_mul(f25, f24);
        f1 = psp_mul(f1, speed_scale);
        f3 = f1;
    }
    f3 = psp_mul(f3, f3);
    f2 = psp_mul(f22, f22);
    f4 = 0.0f;
    f1 = psp_mul(f1, f1);
    f0 = psp_mul(f21, f21);
    float f12 = f2 - f3;
    float f23 = f0 - f1;
    if (f12 < f4) f12 = f4;
    if (f23 < f4) f23 = f4;
    f0 = call_float(rt, ctx, 0x08B49D7Cu, {}, f12);
    f20 = f0;
    f0 = call_float(rt, ctx, 0x08B49D7Cu, {}, f23);
    f2 = f20 / f22;
    f1 = fconst(0x3DCCCCCDu);
    f0 = f0 / f21;
    if (f2 < f1) f2 = f1;
    if (f0 < f1) f0 = f1;
    f1 = psp_mul(f0, f27);
    f20 = psp_mul(f2, f26);
    f12 = fconst(0x3F866666u);
    f0 = fconst(0x3F000000u);
    f20 = f20 + f1;
    f20 = psp_mul(f20, f0);
    f0 = call_float(rt, ctx, 0x08B49D7Cu, {}, f12);
    f12 = fconst(0x3F8D1EB7u);
    f12 = psp_mul(f0, f12);
    f0 = call_float(rt, ctx, 0x08B49D7Cu, {}, f12);
    f12 = f0;
    f0 = call_float(rt, ctx, 0x08B49D7Cu, {}, f12);
    f2 = fconst(0x3F800000u);
    f0 = f0 - f2;
    f3 = float_at(rt, self + 0x68u);
    f4 = float_at(rt, params + 4u);
    f1 = fconst(0x41E80000u);
    f0 = psp_mul(f0, f1);
    const float f5_final = f29 - f2;
    f4 = std::sqrt(f4);
    f1 = std::sqrt(f3);
    f0 = psp_mul(f0, f5_final);
    f0 = f0 + f2;
    f20 = psp_mul(f20, f0);
    f0 = fconst(0x40200000u);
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
    f0 = fconst(0x3F4CCCCDu);
    f0 = psp_mul(f20, f0);
    ctx.fpr[0] = f0;
}

// The null-pointer report of a counted-pointer dereference: func_08A5BB7C(message) when the pointer is null.
inline void null_report(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// The "not found" answer: a default counted pointer (func_08A5D414(slot, 0x08CF6ED8)) assigned to *out unless out is that very slot, then released.
void answer_default(Runtime &rt, AllegrexContext &ctx, u32 out, u32 slot) {
    call(rt, ctx, 0x08A5D414u, {slot, 0x08CF6ED8u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x089BD8EC (this = a0, out = a1, key = a2): looks key up in the tree at this[0x5C] (func_08BFE8D8); not found (or no tree) -> *out gets a default
// counted pointer. Found: the entry's counted pointer (entry + 0x14, copied with func_089FCC10) is read (a null one is reported with func_08A5BB7C),
// its member +0x68 goes to *out (func_08A5BAD8) and, when *out is still empty, a new object is built on the stack (func_089C9C34 / func_089BD660 /
// func_089BAC14 / func_089B39DC / func_08AA4748, the string at sp + 0x20 filled by func_08B855E0 / func_08BEED1C / func_08B89054, func_089C843C, func_089B3484 /
// func_089C8294) and, when func_089C9CE4 accepts it, installed (func_089B8F38, func_08A7D5FC), its virtual slots 0x12C / 0x130 called, and for the flags 0x20 / 0x80
// of this[0x60] the slots 0x150 / 0x160 with func_089BB23C / func_089BD668 answers. Every temporary is released (func_08A5B9EC, the string rep through
// func_08B60804 / func_08B8542C). v0 = the last release's answer.

// `ins rt, rs, pos, size`: the low `size` bits of rs replace the bits pos.. of rt.
inline u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

// One output block of func_08B07630 (block + 0xC / 0x18 / 0x24 are three sub-slots filled from the source's pieces): the pair
// func_08BAE264(src + 0xC, T) becomes block + 0xC (func_08BAE2B0), func_08C46D64(T) becomes block + 0x18 (func_08BAE364), and the pair
// func_08BAE264(src + 0x18, T) goes through func_08C4ACC8 (its argument is a two-word pair at sp + pair_at) into sp + 0x60 and then block + 0x24.
void build_block(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 block, u32 source, u32 temp, u32 pair_at, bool pass_pair_twice) {
    const GuestResult first = call_keep(rt, ctx, 0x08BAE264u, {source + 0xCu, temp});
    if (pass_pair_twice) {
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, first.v0, first.v1, first.v0, first.v1});
    } else {
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, first.v0, first.v1});
    }
    const u32 length = call(rt, ctx, 0x08C46D64u, {temp});
    call(rt, ctx, 0x08BAE364u, {block + 0x18u, length});
    const GuestResult second = call_keep(rt, ctx, 0x08BAE264u, {source + 0x18u, temp});
    put(rt, frame.at(pair_at), second.v0);
    put(rt, frame.at(pair_at + 4u), second.v1);
    const u32 record = call(rt, ctx, 0x08C4ACC8u, {frame.at(pair_at)});
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x60), word(rt, record), word(rt, record + 4u)});
    call(rt, ctx, 0x08BAE364u, {block + 0x24u, frame.at(0x60)});
}
// The float part of the two extra blocks: the four func_08BBBEC4(block + 0 / 0xC / 0x18 / 0x24, limit) answers are summed ((a + b) + (c + d)) into block[0x64],
// block[0x60] = value, block[0x68] = scale, and block[0x6C] gets three bit fields (12 / 10 / 10 bits) before func_08B06978(block, s3, t0, a1).
void finish_extra_block(Runtime &rt, AllegrexContext &ctx, u32 block, float value, float scale, u32 s3, u32 t0, u32 a1_arg, u32 field0,
                        u32 field1, u32 field2) {
    put_float(rt, block + 0x60u, value);
    put_float(rt, block + 0x68u, scale);
    const float a = call_keep(rt, ctx, 0x08BBBEC4u, {block, s3 + 0x38u}).f0;
    const float b = call_keep(rt, ctx, 0x08BBBEC4u, {block + 0xCu, s3 + 0x50u}).f0;
    const float c = call_keep(rt, ctx, 0x08BBBEC4u, {block + 0x18u, t0 + 0x38u}).f0;
    const float d = call_keep(rt, ctx, 0x08BBBEC4u, {block + 0x24u, t0 + 0x50u}).f0;
    float low = a + b;
    float high = c + d;
    low = low + high;
    u32 bits = word(rt, block + 0x6Cu);
    put_float(rt, block + 0x64u, low);
    bits = insert_bits(bits, field0, 0u, 12u);
    bits = insert_bits(bits, field1, 12u, 10u);
    bits = insert_bits(bits, field2, 22u, 10u);
    put(rt, block + 0x6Cu, bits);
    call(rt, ctx, 0x08B06978u, {block, s3, t0, a1_arg});
}

// 0x08B07630 (out = a0, a1, source = a2, s3 = a3, t0, t1, t2, t3, f12, f13): fills three consecutive 0x70-byte-ish blocks of `out` from `source`
// (out + 0, out + 0x70, out + 0xE0; each three sub-slots built by build_block). Block 0 copies source[0..2], takes source[0x34] / func_08B060E8 as its floats and
// 0xFFF / t1 / t2 as bit fields; a zero source[0x28] ends there (v0 = 1). Otherwise func_08B0562C(source, sp + 0x48, sp + 0x54) gives two more 12-byte
// pieces for block 1 (source[0x38]) and block 2 (source[0x3C]), each with scale source[0x28] and the fields t3 / t1 / t2, and v0 = 3.
void func_08B07630(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x100u);
    const u32 out = ctx.gpr[4];
    const u32 a1_arg = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 s3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    const u32 t2 = ctx.gpr[10];
    const u32 t3 = ctx.gpr[11];
    const float f12 = ctx.fpr[12];
    const float f13 = ctx.fpr[13];
    put(rt, out, word(rt, source));
    put(rt, out + 4u, word(rt, source + 4u));
    put(rt, out + 8u, word(rt, source + 8u));
    build_block(rt, ctx, frame, out, source, source, 0x38u, true);
    put(rt, out + 0x68u, 0u);
    put_float(rt, out + 0x60u, float_at(rt, source + 0x34u));
    const float scored = call_keep(rt, ctx, 0x08B060E8u, {out, source, s3, t0}, {f12, f13}).f0;
    put_float(rt, out + 0x64u, scored);
    u32 bits = word(rt, out + 0x6Cu);
    bits = insert_bits(bits, 0xFFFu, 0u, 12u);
    bits = insert_bits(bits, t1, 12u, 10u);
    bits = insert_bits(bits, t2, 22u, 10u);
    put(rt, out + 0x6Cu, bits);
    call(rt, ctx, 0x08B06978u, {out, s3, t0, a1_arg});
    const float scale = float_at(rt, source + 0x28u);
    if (scale == 0.0f) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 temp_a = frame.at(0x48);
    const u32 temp_b = frame.at(0x54);
    call(rt, ctx, 0x08B0562Cu, {source, temp_a, temp_b});
    const u32 block_a = out + 0x70u;
    put(rt, block_a, word(rt, temp_a));
    put(rt, block_a + 8u, word(rt, frame.at(0x50)));
    put(rt, block_a + 4u, word(rt, frame.at(0x4C)));
    build_block(rt, ctx, frame, block_a, source, temp_a, 0x28u, true);
    finish_extra_block(rt, ctx, block_a, float_at(rt, source + 0x38u), scale, s3, t0, a1_arg, t3, t1, t2);
    const u32 block_b = out + 0xE0u;
    put(rt, block_b, word(rt, frame.at(0x54)));
    put(rt, block_b + 8u, word(rt, frame.at(0x5C)));
    put(rt, block_b + 4u, word(rt, frame.at(0x58)));
    build_block(rt, ctx, frame, block_b, source, temp_b, 0x18u, false);
    finish_extra_block(rt, ctx, block_b, float_at(rt, source + 0x3Cu), scale, s3, t0, a1_arg, t3, t1, t2);
    ctx.gpr[2] = 3u;
}

// 0x08BC728C (out = a0, pair = a1: pair[0] = the object, pair[1] = its counted block, key = a2: *key = a string, value = a3, extra = t0): under the lock
// object + 0x6C (func_08B34888 / func_08B34B24) the circular list at object + 0x98 is searched for a node whose string (node[2]) equals *key
// (func_08B36170 compare of the shorter length, then the lengths). Not found (or a null object) -> out = {0, 0}; found with value == 0 -> the node is erased
// (func_08BBFE68) and out = {0, 0}; found with a value -> func_08B2CB18(object + 8, value, extra) answers a handle that goes into node[3], a new 0x18-byte counted
// block (vtable 0x08CC52B8: handle, object, counted block) is built and replaces node[4] (weak count at +8), and out = {handle, block}.
// Every counted-block reference taken is released the way the original does (four references taken, three released here, the temporaries left to
// func_08B8E380). func_08BBCFA0(pair) closes every path. v0 = out.
void func_08BC728C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 out = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    put(rt, frame.at(0x10), pair);
    const u32 holder = word(rt, pair);
    if (holder == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        ctx.gpr[2] = out;
        return;
    }
    call(rt, ctx, 0x08B34888u, {holder + 0x6Cu});
    const u32 object = word(rt, pair);
    const u32 head = object + 0x98u;
    u32 node = head;
    const u32 first = word(rt, head);
    if (first != head) {
        const u32 key_data = word(rt, key);
        node = first;
        for (;;) {
            const u32 node_length = word(rt, word(rt, node + 8u) - 0xCu);
            const u32 key_length = word(rt, key_data - 0xCu);
            const u32 limit = key_length < node_length ? key_length : node_length;
            const u32 compared = call(rt, ctx, 0x08B36170u, {word(rt, node + 8u), key_data, limit});
            if (compared == 0u && node_length == key_length) break;
            node = word(rt, node);
            if (node == head) break;
        }
    }
    if (node == head) {
        put(rt, out, 0u);
    } else if (value == 0u) {
        call(rt, ctx, 0x08BBFE68u, {head, node});
        put(rt, out, 0u);
    } else {
        const u32 lock = object + 0x6Cu;
        call(rt, ctx, 0x08B34888u, {lock});
        const u32 handle = call(rt, ctx, 0x08B2CB18u, {object + 8u, value, extra});
        call(rt, ctx, 0x08B34B24u, {lock});
        const u32 target = word(rt, pair);
        const u32 counted = word(rt, pair + 4u);
        if (counted != 0u) count_up(rt, ctx, counted + 4u);
        put(rt, frame.at(8), handle);
        if (counted != 0u) {
            count_up(rt, ctx, counted + 4u);
            count_up(rt, ctx, counted + 4u);
        }
        const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, block + 4u, 1u);
        put(rt, block, 0x08CC52B8u);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, handle);
        put(rt, block + 0x10u, target);
        put(rt, block + 0x14u, counted);
        if (counted != 0u) count_up(rt, ctx, counted + 4u);
        put(rt, frame.at(0xC), block);
        if (counted != 0u) release_shared(rt, ctx, counted);
        ctx.gpr[2] = word(rt, frame.at(0xC));
        if (ctx.gpr[2] == 0u) {
            const u32 target_lock = target + 0x6Cu;
            const u32 target_list = target + 8u;
            call(rt, ctx, 0x08B34888u, {target_lock});
            call(rt, ctx, 0x08B2CE7Cu, {target_list, handle});
            const u32 answer = call(rt, ctx, 0x08B2D1A8u, {target_list});
            if (answer == word(rt, target + 0x68u)) call(rt, ctx, 0x08B34CA0u, {target_lock});
            call(rt, ctx, 0x08B34B24u, {target_lock});
            call(rt, ctx, 0x08BBEA18u, {target + 0x98u, target_list});
        }
        ctx.gpr[5] = handle;
        if (counted != 0u) release_shared(rt, ctx, counted);
        call(rt, ctx, 0x08B8E380u, {frame.at(0xC), handle, handle});
        if (counted != 0u) release_shared(rt, ctx, counted);
        put(rt, node + 0xCu, word(rt, frame.at(8)));
        const u32 made = word(rt, frame.at(0xC));
        const u32 slot = node + 0x10u;
        if (made != 0u) count_up(rt, ctx, made + 8u);
        const u32 old = word(rt, slot);
        if (old != 0u && count_down(rt, ctx, old + 8u)) call_virtual_full(rt, ctx, old, 0xCu, {old});
        put(rt, slot, made);
        put(rt, out, word(rt, frame.at(8)));
        const u32 result_block = word(rt, frame.at(0xC));
        put(rt, out + 4u, result_block);
        if (result_block != 0u) {
            count_up(rt, ctx, result_block + 4u);
            const u32 again = word(rt, frame.at(0xC));
            if (again != 0u) release_shared(rt, ctx, again);
        }
        call(rt, ctx, 0x08BBCFA0u, {word(rt, frame.at(0x10))});
        ctx.gpr[2] = out;
        return;
    }
    put(rt, out + 4u, 0u);
    call(rt, ctx, 0x08BBCFA0u, {word(rt, frame.at(0x10))});
    ctx.gpr[2] = out;
}

// 0x08867268 (this = a0): nothing (v0 untouched) when this[0x5AC] (the owner) is 0. func_088DB4F8(owner) runs; with this[0x9C] set, func_088CE914(this + 0x45D4)
// decides: zero (or this[0x9C] == 0) frees the shared block record K = 0x08CE2E0C ([0] = block, [1] = size) after func_0890B5F0(this[0x98]) when that is
// set (v0 = 0 when K[1] is 0, else the last call's), non-zero is the work path. The work path first makes K hold a fresh 0x42000-byte block (func_08B59ADC of
// the old one, func_08B59AC8(0x42000), func_08B52D70(block, 0x42000, 0x10)) unless K[1] is already 0x42000; then func_0890B4FC(this[0x98]), a 13-word record built by
// func_08AF4DF4(sp + 0xF0, func_08AFAA04(), 0) is copied to sp + 0x44, a float f23 = func_08ACF14C(word 0x08CFFAAC), the counters at this + 0x400C / 0x4010 are
// stepped, an object is found through owner[0x5C8]'s virtual slots (0x1C table slot 0xC, then slots 8 and 0xC of the object; a zero answer ends with v0 = 0),
// a record with the vtables 0x08CC58A8 / 0x08CD7168 / 0x08CD7200 is built in the frame (floats from 0x08CE2DF4 when this[0x3FCC] is set), func_08AFD0EC,
// func_08866B40, func_0890B92C, func_08B4E734 x2, func_08867D0C(this, this + 0x45D4), func_088D9CCC(owner) (zero -> func_08B2DBE0), and the frame objects are
// destroyed (func_08AFD06C x4, func_08AF484C x3 with the vtable 0x08CD7310). v0 = the last call's.
void func_08867268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, self + 0x5ACu);
    if (owner == 0u) return;
    GuestFrame frame(ctx, 0x170u);
    constexpr u32 kRecord = 0x08CE2E0Cu;
    call(rt, ctx, 0x088DB4F8u, {owner});
    const u32 s4 = self + 0x45D4u;
    bool work = false;
    if (rt.memory().load8(self + 0x9Cu) != 0u) work = call(rt, ctx, 0x088CE914u, {s4}) != 0u;
    if (!work) {
        const u32 current = word(rt, self + 0x98u);
        if (current != 0u) call(rt, ctx, 0x0890B5F0u, {current});
        if (word(rt, kRecord + 4u) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        call(rt, ctx, 0x08B59ADCu, {word(rt, kRecord)});
        put(rt, kRecord + 4u, 0u);
        put(rt, kRecord, 0u);
        call(rt, ctx, 0x08B52D70u, {0u, 0u, 0x10u});
        return;
    }
    if (word(rt, kRecord + 4u) != 0x42000u) {
        call(rt, ctx, 0x08B59ADCu, {word(rt, kRecord)});
        put(rt, kRecord + 4u, 0u);
        put(rt, kRecord, 0u);
        const u32 block = call(rt, ctx, 0x08B59AC8u, {0x42000u});
        put(rt, kRecord + 4u, 0x42000u);
        put(rt, kRecord, block);
        call(rt, ctx, 0x08B52D70u, {block, 0x42000u, 0x10u});
    }
    const u32 s5 = frame.at(0x44);
    call(rt, ctx, 0x0890B4FCu, {word(rt, self + 0x98u)});
    const u32 seed = call(rt, ctx, 0x08AFAA04u);
    call(rt, ctx, 0x08AF4DF4u, {frame.at(0xF0), seed, 0u});
    for (u32 index = 0u; index != 13u; ++index) put(rt, s5 + index * 4u, word(rt, frame.at(0xF0) + index * 4u));
    const float f23 = call_keep(rt, ctx, 0x08ACF14Cu, {word(rt, 0x08CFFAACu)}).f0;
    const u32 counter = word(rt, self + 0x400Cu);
    const u32 extra = rt.memory().load8(self + 0x3FCCu);
    if (static_cast<s32>(counter) <= 0) {
        rt.memory().store8(frame.at(0), 0u);
        call(rt, ctx, 0x08B8E4E0u, {self + 0x4014u + counter, self + 0x4015u, frame.at(0)});
    }
    const s32 stepped = static_cast<s32>(word(rt, self + 0x4010u)) + 1;
    put(rt, self + 0x4010u, static_cast<u32>(stepped < 0 ? stepped : 0));
    put(rt, self + 0x400Cu, 1u);
    put(rt, word(rt, self + 0x98u) + 0xE0u, 0u);
    if (extra != 0u) {
        const u32 current = word(rt, self + 0x98u);
        call_keep(rt, ctx, 0x08AF26C0u, {word(rt, current)}, {float_at(rt, 0x08CE2E00u)});
    }
    const u32 owner_object = word(rt, word(rt, self + 0x5ACu) + 0x5C8u);
    const u32 table = word(rt, owner_object + 0x1Cu);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + 0xCu);
    const u32 found = call(rt, ctx, ctx.gpr[2], {owner_object + 0x1Cu, 0u, 0u});
    if (found == 0u) return;
    if (call_virtual(rt, ctx, found, 8u, {found}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 item = call_virtual(rt, ctx, found, 0xCu, {found, 0u});
    if (item == 0u) return;
    put(rt, frame.at(0xC), 0x08CC58A8u);
    put(rt, frame.at(0x28), 0x08CD7168u);
    put_float(rt, frame.at(0x3C), 52.0f);
    put(rt, frame.at(0x10), item);
    put(rt, frame.at(0x2C), 0u);
    put(rt, frame.at(0x30), 0u);
    put(rt, frame.at(0x34), 0u);
    const float one = 1.0f;
    put_float(rt, frame.at(0x38), one);
    put(rt, frame.at(0x40), 0u);
    float f20;
    float f21;
    float f22;
    float f24;
    float f2;
    if (extra != 0u) {
        f2 = float_at(rt, 0x08CE2E04u);
        f24 = float_at(rt, 0x08CE2DF4u);
        f22 = float_at(rt, 0x08CE2DF8u);
        f21 = float_at(rt, 0x08CE2DFCu);
        f20 = float_at(rt, 0x08CE2E00u);
    } else {
        f22 = 0.0f;
        f20 = one;
        f21 = one;
        f24 = f22;
        f2 = one;
    }
    float f0 = psp_mul(f21, f23);
    f0 = f0 / f20;
    const u32 temp_a = frame.at(0x14);
    put_float(rt, frame.at(0x24), f2);
    u32 s2 = 0u;
    put(rt, frame.at(0x18), 0u);
    put(rt, frame.at(0x1C), 0u);
    put(rt, temp_a, 0x08CD7200u);
    put_float(rt, frame.at(0x20), f0);
    if (!(f23 == 0.0f)) {
        ctx.gpr[2] = word(rt, 0x08CD7200u + 0x2Cu);
        call(rt, ctx, ctx.gpr[2], {temp_a, 0u});
        s2 = temp_a;
    }
    call_keep(rt, ctx, 0x08AFD0ECu, {frame.at(0x78), word(rt, frame.at(0x44)), word(rt, frame.at(0x48)), 0u, 0u}, {f24, f22, f21, f20, one, one});
    const u32 temp_b = frame.at(0xC);
    put(rt, frame.at(4), item);
    put(rt, frame.at(8), temp_b);
    call(rt, ctx, 0x08866B40u, {self, frame.at(4)});
    call(rt, ctx, 0x0890B92Cu, {word(rt, self + 0x98u), s5, s2, 0u});
    put(rt, word(rt, self + 0x98u) + 0x30u, 0u);
    call(rt, ctx, 0x08B4E734u, {self + 0x4290u, word(rt, self + 0x98u) + 0x60u});
    call(rt, ctx, 0x08B4E734u, {self + 0x4390u, word(rt, self + 0x98u) + 0xA0u});
    call(rt, ctx, 0x08867D0Cu, {self, s4});
    if (call(rt, ctx, 0x088D9CCCu, {word(rt, self + 0x5ACu)}) == 0u) call(rt, ctx, 0x08B2DBE0u);
    call(rt, ctx, 0x08AFD06Cu, {frame.at(0xD0)});
    call(rt, ctx, 0x08AFD06Cu, {frame.at(0xB4)});
    call(rt, ctx, 0x08AFD06Cu, {frame.at(0x98)});
    call(rt, ctx, 0x08AFD06Cu, {frame.at(0x7C)});
    constexpr u32 kVtable = 0x08CD7310u;
    put(rt, temp_a, kVtable);
    call(rt, ctx, 0x08AF484Cu, {temp_a});
    put(rt, frame.at(0x28), kVtable);
    call(rt, ctx, 0x08AF484Cu, {frame.at(0x28)});
    put(rt, temp_b, kVtable);
    call(rt, ctx, 0x08AF484Cu, {temp_b});
}

} // namespace
} // namespace new_batch_main_129
} // namespace gt::game

#define NEWM129(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_129::name, gt::ReturnKind::kind)
NEWM129(0x088B3428u, func_088B3428, Word);
NEWM129(0x089861BCu, func_089861BC, Word);
NEWM129(0x08948D04u, func_08948D04, Float);
NEWM129(0x08B07630u, func_08B07630, Word);
NEWM129(0x08BC728Cu, func_08BC728C, Word);
NEWM129(0x08867268u, func_08867268, Word);

// ===== merged from draft batch 184 (mergedrafts.sh) =====
// New batch main 184 (main session): functions no src/ file defines or registers, written by hand from
// `tools.disasm` as structured C. Draft batch, not yet verified by the differential gate.
// Three shapes dominate and share a helper each:
//  - the *conditional copy assignment* (14 instances, 0x30-byte frame): a0 = the destination holder, a1 = a source
//    holder whose word is the object; an accessor builds a handle from (a0, 0), a comparison call decides whether the
//    source word moves into the destination, and a temporary built on the stack is moved in when the comparison
//    answers zero. v0 = 1 when something was moved in, else 0.
//  - the *angle pair builders* (four instances at 0x08C53A04..0x08C53BFC): a0 = a parameter block of floats, three
//    output floats; one call clamps a value to [-1, 1], the next completes the angle, and a zero angle writes one
//    output to 0 and computes one angle, a non-zero one computes two.
//  - the *constructors/destructors* at 0x0887AFB4, 0x089C9528, 0x08A13E70/0x08A13F1C and 0x08A142C8: a vtable store,
//    a run of member calls and a tail call (the original's `j target` after the frame is popped).
// Skipped here: 0x08B7B2E4, 0x08B7B34C and 0x08B17104 are setjmp/longjmp-shaped (they store or reload s0-s7, sp, fp,
// ra and f20-f31 in a record), which does not decompile into a call without modelling the guest's own return address.
// No names: none of these has evidence. Branches the routes may not take were compared with the asm by hand; the
// delay-slot notes are on each body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_184 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same leaving v0/v1/f0 as the callee left them (the float helpers below read the callee's f0 and keep v0/v1).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
void assign_from_holder(Runtime &rt, AllegrexContext &ctx, u32 accessor) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = word(rt, source);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, 0u});
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 handle = call(rt, ctx, accessor, {destination, 0u});
    if (call(rt, ctx, 0x08A76F20u, {object, handle}) != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
        ctx.gpr[2] = 1u;
        return;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    call(rt, ctx, 0x08A76AA0u, {frame.at(0)});
    u32 moved = 0u;
    if (word(rt, frame.at(0)) != 0u) {
        call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0))});
        moved = 1u;
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    ctx.gpr[2] = moved;
}

// --- the vtable constructors/destructors ---

// 0x08B54104 (VFPU): v0 = the bit pattern of |m * (a0, 1) transformed by E100 twice| and f0 = f12 * that length.
// a0 = three words (a 3-vector), a1 = a 4x4 matrix in VFPU M200, a2 = a 4x4 matrix in VFPU M100. The result is the
// distance between the two transformed points, scaled by the incoming f12 (mul.s in the `jr $ra` delay slot).

// 0x0887AFB4 (a0 = an object): the vtable 0x08CBFDA8, a 0x56C-byte record allocated (0x08B62344) and built
// (0x0887AE54) into +4, and the global 0x08D753F0 stored at +8. When the byte at 0x08D753E8 is zero, 0x08B6441C
// decides: non-zero stores the shared 0x08CBFE28 at 0x08D753F0 and runs 0x08B64494 on it either way.
// v0 = the last call's result, or the address pair's `lui` half (0x08D70000) when the byte was already set.

// 0x0881EF0C (a0 = the output holder, a1 = a source the first callee keeps): 0x0881BD98 builds a handle at sp
// (checked against 0x08C98F48), 0x0881B068 resolves it, 0x0881AA7C reads a value, 0x08A950D0 builds a 0x10-byte
// record at sp+4 from that value, and 0x0881B324 takes the resolved object with the record's word at +0x14. The
// output is released (0x08A5BAD8) when it is not sp+4, then the record (0x08A5B9EC): v0 = that release's answer.
// `lw s0, 0x0(sp)` (tools.sp_loads) is the frame slot the first callee filled, not a register reload: it is the
// `word(rt, handle)` below.

// 0x088D0CCC (a0 = the output object, a1 = an index the first callee reads, a2 = a value): 0x088DCD28(a2, a1) names
// an object; its virtual at vtable +0x8C gives a count, and for every index below it the virtual at vtable +0x90
// runs: a non-zero answer increments the word at +0x5C of the output, a zero answer lowers the flag (s4) to 0. The
// byte at +0x5B becomes the flag, and v0 = the last virtual answer or the incremented counter.

// 0x088E649C (a0 = a holder, a1 = a byte): with the lock 0x08B344E0 taken on the first object's block at +0xEC, its
// virtual at vtable +0x50 (a1 = -1) answers an object whose byte at +0xA takes the value; unlocked with 0x08B3457C.
// When the second object at +4 exists the same runs on its block, and the work continues in the tail call
// 0x08B3457C on that block. v0 = 0 on the early return (the loaded +4 word).

// 0x089C9528 (a0 = object): the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through
// 0x08C012FC, point its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run 0x089C946C, release the arrays at
// +0x48 (0x08C01C34), +0x40, +0x3C and +0x38, release +0x30 (0x08C00980), trim +0x14 again, 0x08A780B0, and
// continue in the tail call 0x08A5BC54(a0, 0x80, 4).

// 0x08A13E70 and 0x08A13F1C (byte-identical bodies; a0 = object): store the vtable 0x08CD0418,
// 0x08ACF184(word(0x08CFFAAC), 0), the byte at +0x41 becomes 1, then 0x08A1371C, 0x08B28C74(+0x10),
// 0x08B1B99C(word(+0x3C)), 0x08A12AE0, 0x08ACEF04(+0x240), 0x08B28BE0(+0x200), 0x08A19DD4(+0x178),
// 0x08A19DD4(+0x140), 0x08B241A0(+0xA0), 0x08C15D30(+0x5C), 0x08B28BE0(+0x10), and continue in the tail call
// 0x089C16C8(a0).
void construct_with_shared_registry(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 sub = self + 0x10u;
        put(rt, self, 0x08CD0418u);
        call(rt, ctx, 0x08ACF184u, {word(rt, 0x08CFFAACu), 0u});
        rt.memory().store8(self + 0x41u, 1u);
        call(rt, ctx, 0x08A1371Cu, {self});
        call(rt, ctx, 0x08B28C74u, {sub});
        call(rt, ctx, 0x08B1B99Cu, {word(rt, self + 0x3Cu)});
        call(rt, ctx, 0x08A12AE0u, {self});
        call(rt, ctx, 0x08ACEF04u, {self + 0x240u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x200u});
        call(rt, ctx, 0x08A19DD4u, {self + 0x178u});
        call(rt, ctx, 0x08A19DD4u, {self + 0x140u});
        call(rt, ctx, 0x08B241A0u, {self + 0xA0u});
        call(rt, ctx, 0x08C15D30u, {self + 0x5Cu});
        call(rt, ctx, 0x08B28BE0u, {sub});
    }
    tail_call(ctx, 0x089C16C8u, {self});
}

// 0x08A142C8 (a0 = object, a1 = a string cell): lock 0x08B34888(object + 0xAC); the word at +0x108 is compared and
// set to 1 with an ll/sc pair, and a non-zero word yields the lock back through 0x08B34B2C first. 0x08B7C830
// copies 0x1F bytes of the cell (the word at +(a1)) into +0x18D, 0x08B34B24 unlocks, 0x08B28C74 runs on +0xD8, and the
// work continues in the tail call 0x08B28C44(object + 0xAC).

// 0x08C53A04 (a0 = the parameter block, a1/a2/a3 = float outputs): a2 takes the clamped value, a3 the second angle
// on the non-zero path, and a1 the final angle on both paths. f0 = the last 0x08B4A430 result.

// 0x08C53AAC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value, a2 the second angle on
// the non-zero path, and a3 the final angle on both paths.

// 0x08C53B54 (a0 = the parameter block, a1/a2/a3 = float outputs): a3 takes the clamped value (negated before the
// first call), a2 the second angle on the non-zero path, and a1 the final angle on both paths.

// 0x08C53BFC (a0 = the parameter block, a1/a2/a3 = float outputs): a1 takes the clamped value (negated before the
// first call), a3 the second angle on the non-zero path, and a2 the final angle on both paths.

// --- the conditional copy assignments, one per accessor ---
void func_0899AEA0(Runtime &rt, AllegrexContext &ctx) { assign_from_holder(rt, ctx, 0x0899A8F8u); }

} // namespace
} // namespace new_batch_main_184
} // namespace gt::game

#define MAIN184(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_184::name, gt::ReturnKind::kind)
MAIN184(0x0899AEA0u, func_0899AEA0, Word);
