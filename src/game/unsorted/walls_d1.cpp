// Functions that reach an import that blocks or has side effects (walls-d1), written by hand from `tools.disasm`. Guest frames
// keep the original sizes and offsets; calls are made in the original order with the original argument registers.
//
// 0x08B5A018 (self = a0, budget = a1): a delta list of 16-byte timer nodes at self (next index at +3, delay at +6, 0xFF
// ends it). While the word at self +0x208 (a half: ticks pending) is below the budget, the head of the list at +0x204 is run
// (0x08B59BC0 then 0x08B59D6C). Then the list at +0x200 is walked past every node whose delay is below the budget and the
// node is split off; v0 is the node index.
//
// 0x08C6F004 (output = a0, source = a1, begin = a2, end = a3): builds a string from the pieces of a pattern (NUL separated,
// made by 0x08C74968) formatted with 0x08B60890 into a stack buffer that only grows the stack, appended with 0x08C75AF8;
// between pieces the fill byte at 0x08CDBE28 is pushed. v0 = output.
//
// 0x08A4D0E8 (self = a0, text = a1, a2, lines = a3, t0 byte, t1 byte, f12): for each line of the text, a copy of it on the
// stack is measured (0x08A4CFCC with 1), aligned by the mode bits at +0x58, then drawn (the same with 0, unless the t1 byte
// is set) and 0x08A4CF24 moves on. v0 = the number of lines when it is positive.
//
// 0x08A1E0BC (a0, a1 = out string, a2, a3 = count, t0 = three objects): formats a message from the objects' names into a
// string that is assigned to a1.
//
// 0x08A1E4B4 (a0, a1 = out string, a2, a3 = count, t0 = up to six objects): the longer form of the same.
//
// 0x089AFA10 (self = a0, list = a1, out vector = a2): builds a local map entry with a functor, asks the object at self +0x14 to
// visit it, then copies the entries without bit 0x200 of +0x138 into the output vector under two locks.
//
// 0x08A13BE0 (self = a0): the movie thread's loop; it ends when the byte at self +0x41 is set.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_d1 {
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

// The same for a callee that takes f12.
GuestResult call_with_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                            float f12) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.fpr[12] = f12;
    const GuestResult result = call_guest(rt, ctx, address, arguments, {f12});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_full(rt, ctx, ctx.gpr[2], arguments).v0;
}

inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `ins reg, zero, 0, 4`: clear the low four bits.
inline u32 align16(u32 value) { return (value >> 4) << 4; }
inline s32 max_of(s32 a, s32 b) { return a < b ? b : a; }

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kAtomicAdd = 0x08B60804u;

// The release of a reference counted string: `data` is its character pointer, `flag` a byte of the caller's frame.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    const u32 rep = data - 0xCu;
    ctx.gpr[2] = kEmptyStringRep;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_full(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}).v0) <= 0) {
        (void)call_full(rt, ctx, 0x08B8542Cu, {rep, flag});
    }
}

// ---- 0x08B5A018 ----
void func_08B5A018(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 budget = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 index;
    if (static_cast<s32>(half_at(rt, self + 0x208u)) < static_cast<s32>(budget)) {
        index = byte_at(rt, self + 0x204u);
        if (index == 0xFFu) {
            ctx.gpr[2] = 0xFFu;
            return;
        }
        for (;;) {
            (void)call_full(rt, ctx, 0x08B59BC0u, {self, self + 0x204u, index});
            (void)call_full(rt, ctx, 0x08B59D6Cu, {self, index});
            if (!(static_cast<s32>(half_at(rt, self + 0x208u)) < static_cast<s32>(budget))) break;
            index = byte_at(rt, self + 0x204u);
            if (index == 0xFFu) {
                ctx.gpr[2] = 0xFFu;
                return;
            }
        }
    }
    index = byte_at(rt, self + 0x200u);

    // Walk past the nodes whose delay is below the budget; `longest` ends as the largest delay seen.
    s32 longest = 0;
    if (index != 0xFFu) {
        u32 delay = half_at(rt, self + (index << 4) + 6u);
        s32 over = static_cast<s32>(delay - budget);
        while (over < 0) {
            index = byte_at(rt, self + (index << 4) + 3u);
            longest = max_of(longest, static_cast<s32>(delay));
            if (index == 0xFFu) break;
            delay = half_at(rt, self + (index << 4) + 6u);
            over = static_cast<s32>(delay - budget);
        }
        if (over >= 0) longest = max_of(longest, over);
    }
    const u32 offset = index << 4;
    for (u32 next = byte_at(rt, self + offset + 3u); next != 0xFFu;) {
        const u32 node = self + (next << 4);
        const u32 delay = half_at(rt, node + 6u);
        next = byte_at(rt, node + 3u);
        longest = max_of(longest, static_cast<s32>(delay));
    }
    put_half(rt, self + 0x208u, static_cast<u32>(longest));

    const u32 entry = self + offset;
    if (budget == half_at(rt, entry + 6u)) {
        (void)call_full(rt, ctx, 0x08B59BC0u, {self, self + 0x200u, index});
        ctx.gpr[2] = index;
        return;
    }
    const s32 free_index = static_cast<std::int8_t>(byte_at(rt, self + 0x206u));
    if (free_index == 0xFF) {
        ctx.gpr[2] = 0xFFu;
        return;
    }
    const u32 split = self + (static_cast<u32>(free_index) << 4);
    const u32 split_byte = static_cast<u32>(free_index) & 0xFFu;
    put_byte(rt, self + 0x206u, byte_at(rt, split + 3u));
    const u32 previous = byte_at(rt, entry + 4u);
    const u32 value = word(rt, entry + 8u);
    put_byte(rt, split + 5u, index);
    put_byte(rt, split + 4u, previous);
    const u32 link = byte_at(rt, entry + 4u);
    put(rt, split + 8u, value);
    put_half(rt, split + 6u, budget);
    if (link != 0u) put_byte(rt, self + (link << 4) + 5u, split_byte);
    const u32 rest = half_at(rt, entry + 6u) - budget;
    const u32 moved = word(rt, entry + 8u) + (budget << 13);
    put(rt, entry + 8u, moved);
    put_byte(rt, entry + 4u, split_byte);
    put_half(rt, entry + 6u, rest);
    ctx.gpr[2] = static_cast<u32>(free_index);
}

// ---- 0x08C6F004 ----
void func_08C6F004(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 begin = ctx.gpr[6];
    const u32 end = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const u32 base = frame.at(0u);  // fp: the buffers below move sp, `base` stays
    (void)call_full(rt, ctx, 0x08C74968u, {base + 4u, begin, end, base + 2u});
    u32 pattern = word(rt, base + 4u);
    constexpr u32 kEmptyRep = 0x08D77498u;
    const u32 pattern_length = word(rt, pattern - 0xCu);
    const u32 fill = byte_at(rt, 0x08CDBE28u);
    put(rt, output, kEmptyRep + 0xCu);
    const u32 pattern_end = pattern + pattern_length;
    u32 span = (end - begin) << 1;
    for (;;) {
        ctx.gpr[29] -= align16(span + 0x1Eu);
        u32 buffer = ctx.gpr[29];
        u32 written = call_full(rt, ctx, 0x08B60890u, {source, buffer, pattern, span}).v0;
        if (!(written < span)) {
            ctx.gpr[29] -= align16(written + 0x1Fu);
            span = written + 1u;
            buffer = ctx.gpr[29];
            written = call_full(rt, ctx, 0x08B60890u, {source, buffer, pattern, span}).v0;
        }
        (void)call_full(rt, ctx, 0x08C75AF8u, {output, buffer, written});
        const u32 piece_end = pattern + call_full(rt, ctx, 0x08B35F60u, {pattern}).v0;
        if (pattern_end == piece_end) break;
        u32 data = word(rt, output);
        const u32 length = word(rt, data - 0xCu);
        const u32 capacity = word(rt, data - 8u);
        const u32 grown = length + 1u;
        pattern = piece_end + 1u;
        if (capacity < grown || static_cast<s32>(word(rt, data - 4u)) > 0) {
            (void)call_full(rt, ctx, 0x08C75840u, {output, grown});
            data = word(rt, output);
        }
        const u32 current = word(rt, data - 0xCu);
        put_byte(rt, data + current, 0u);
        const u32 text = word(rt, output);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, grown);
        put_byte(rt, text + grown, fill);
    }
    const u32 pieces = word(rt, base + 4u);
    const u32 rep = pieces - 0xCu;
    if (rep != kEmptyRep) {
        if (static_cast<s32>(call_full(rt, ctx, kAtomicAdd, {pieces - 4u, 0xFFFFFFFFu}).v0) <= 0) {
            (void)call_full(rt, ctx, 0x08C74884u, {rep, base});
        }
    }
    ctx.gpr[2] = output;
}

// s0-s7, fp and ra as the original holds them at a call. Its callees spill them, and the text reader below can read those
// dead spill slots, so they have to hold the original's values; the caller's are put back on the way out.
struct LiveRegisters {
    explicit LiveRegisters(AllegrexContext &context) : ctx(context) {
        for (unsigned k = 0; k < 8u; ++k) saved[k] = ctx.gpr[16u + k];
        saved[8] = ctx.gpr[30];
        saved[9] = ctx.gpr[31];
    }
    LiveRegisters(const LiveRegisters &) = delete;
    LiveRegisters &operator=(const LiveRegisters &) = delete;
    ~LiveRegisters() {
        for (unsigned k = 0; k < 8u; ++k) ctx.gpr[16u + k] = saved[k];
        ctx.gpr[30] = saved[8];
        ctx.gpr[31] = saved[9];
    }
    void set(std::initializer_list<u32> s, u32 fp, u32 return_address) {
        unsigned reg = 16u;
        for (const u32 value : s) ctx.gpr[reg++] = value;
        ctx.gpr[30] = fp;
        ctx.gpr[31] = return_address;
    }
    AllegrexContext &ctx;
    u32 saved[10];
};

// ---- 0x08A4D0E8 ----
void func_08A4D0E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 text = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const s32 lines = static_cast<s32>(ctx.gpr[7]);
    const u32 style = ctx.gpr[8] & 0xFFu;
    const u32 measure_only = ctx.gpr[9] & 0xFFu;
    const float scale = ctx.fpr[12];
    GuestFrame frame(ctx, 0x60u);
    // The two locals the original keeps in its frame, right above the line buffers: a line that ends in a cut multi-byte
    // character makes the text reader run past the terminator and into them.
    const u32 locals = ctx.gpr[29];
    put(rt, locals, static_cast<u32>(lines));
    if (lines <= 0) return;
    put(rt, locals + 4u, measure_only);
    LiveRegisters live(ctx);
    u32 last_buffer = ctx.gpr[18];
    for (s32 line = 0;;) {
        u32 length = 0u;
        if (text != 0u) {
            const s32 first = static_cast<std::int8_t>(byte_at(rt, text));
            if (first != 0 && first != '\n') {
                u32 cursor = text + 1u;
                for (;;) {
                    const u32 c = byte_at(rt, cursor);
                    ++length;
                    if (c == 0u || c == '\n') break;
                    ++cursor;
                }
            }
        }
        ctx.gpr[29] -= align16(length + 1u + 0x1Eu);
        const u32 buffer = ctx.gpr[29];
        const u32 next = text + length + 1u;
        const u32 index = static_cast<u32>(line);
        live.set({self, length, last_buffer, length, text, index, style, third}, locals, 0x08A4D1A4u);
        (void)call_full(rt, ctx, 0x08B7C830u, {buffer, text, length + 1u});
        put(rt, self + 0x28u, 0u);
        put_byte(rt, buffer + length, 0u);
        live.set({self, length, last_buffer, length, next, index, style, third}, locals, 0x08A4D1D0u);
        (void)call_full(rt, ctx, 0x08A4CFCCu, {self, buffer, third, style, 1u});
        last_buffer = buffer;
        text = next;
        const float width = float_at(rt, self + 0x28u);
        if (float_at(rt, self + 0x34u) < width) put_float(rt, self + 0x34u, width);
        const u32 align = byte_at(rt, self + 0x58u) & 3u;
        const float room = float_at(rt, self + 0x50u) - float_at(rt, self + 0x48u);
        if (align == 1u) {
            put_float(rt, self + 0x28u, psp_mul(room - width, 0.5f));
        } else if (align == 2u) {
            put_float(rt, self + 0x28u, room - width);
        }
        if (measure_only == 0u) {
            live.set({self, length, buffer, length, next, index, style, third}, locals, 0x08A4D25Cu);
            (void)call_with_float(rt, ctx, 0x08A4CFCCu, {self, buffer, third, style, 0u}, scale);
        }
        live.set({self, length, buffer, length, next, index + 1u, style, third}, locals, 0x08A4D26Cu);
        (void)call_with_float(rt, ctx, 0x08A4CF24u, {self}, scale);
        ++line;
        if (line == lines) break;
    }
    ctx.gpr[2] = static_cast<u32>(lines);
}

// ---- 0x08A1E0BC ----
constexpr u32 kAssertNoObject = 0x08CAA324u;
constexpr u32 kAssertNoSource = 0x08CAA370u;

// The object pointer at `address`, asserting when it is null.
u32 checked_object(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 object = word(rt, address);
    if (object == 0u) (void)call_full(rt, ctx, kAssert, {kAssertNoObject});
    return object;
}

// Copies the names of the list object at `holder` into a new array of 20 byte records, ending with an empty one.
u32 collect_names(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 item_slot, u32 name_slot, u32 flag) {
    const u32 list = word(rt, holder);
    const u32 count = call_slot(rt, ctx, list, 0x7Cu, {list});
    const u32 names = call_full(rt, ctx, 0x08B6461Cu, {(count + 1u) * 20u}).v0;
    if (static_cast<s32>(count) > 0) {
        u32 record = names;
        for (u32 i = 0u;;) {
            const u32 object = checked_object(rt, ctx, holder);
            (void)call_slot(rt, ctx, object, 0x84u, {item_slot, object, i});
            ++i;
            const u32 item = checked_object(rt, ctx, item_slot);
            (void)call_slot(rt, ctx, item, 0xCu, {name_slot, item});
            (void)call_full(rt, ctx, 0x08A5B9ECu, {item_slot});
            (void)call_full(rt, ctx, 0x08B7C830u, {record, word(rt, name_slot), 0x14u});
            const u32 name = word(rt, name_slot);
            record += 0x14u;
            release_string(rt, ctx, name, flag);
            if (i == count) break;
        }
    }
    put_byte(rt, names + count * 20u, 0u);
    return names;
}

void func_08A1E0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const u32 objects = ctx.gpr[8];
    GuestFrame frame(ctx, 0x80u);
    (void)call_full(rt, ctx, 0x08A1D50Cu, {frame.at(0xCu), key});
    const u32 source = word(rt, frame.at(0xCu));
    if (source == 0u) (void)call_full(rt, ctx, kAssert, {kAssertNoSource});
    const u32 catalog = call_full(rt, ctx, 0x08A1CB14u, {source}).v0;
    (void)call_full(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    u32 text;
    if (count < 2) {
        text = call_full(rt, ctx, 0x08A1D398u, {catalog, first, 0u, 0u}).v0;
    } else {
        u32 object = checked_object(rt, ctx, objects);
        (void)call_slot(rt, ctx, object, 0xCu, {frame.at(0x10u), object});
        object = checked_object(rt, ctx, objects + 4u);
        (void)call_slot(rt, ctx, object, 0xCu, {frame.at(0x14u), object});
        const u32 name0 = word(rt, frame.at(0x10u));
        const u32 name1 = word(rt, frame.at(0x14u));
        put(rt, frame.at(0x1Cu), name0);
        put(rt, frame.at(0x20u), name1);
        u32 names = 0u;
        if (count == 3 && word(rt, objects + 8u) != 0u) {
            names = collect_names(rt, ctx, objects + 8u, frame.at(8u), frame.at(0x18u), frame.at(2u));
        }
        text = call_full(rt, ctx, 0x08A1D398u, {catalog, first, frame.at(0x1Cu), names}).v0;
        (void)call_full(rt, ctx, 0x08B64654u, {names});
        release_string(rt, ctx, word(rt, frame.at(0x14u)), frame.at(1u));
        release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0u));
    }
    const u32 result = frame.at(4u);
    (void)call_full(rt, ctx, 0x08A85B1Cu, {result, text});
    ctx.gpr[2] = out;
    if (out != result) (void)call_full(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
    (void)call_full(rt, ctx, 0x08A5B9ECu, {result});
}

// ---- 0x08A1E4B4 ----
void func_08A1E4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const u32 objects = ctx.gpr[8];
    GuestFrame frame(ctx, 0x90u);
    const u32 holder = frame.at(0x18u);
    (void)call_full(rt, ctx, 0x08A98C1Cu, {holder, 2u});
    if (count < 4) {
        const u32 result = frame.at(4u);
        (void)call_full(rt, ctx, 0x08A85B1Cu, {result, 0xDu});
        if (out != result) (void)call_full(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
        (void)call_full(rt, ctx, 0x08A5B9ECu, {result});
        (void)call_full(rt, ctx, 0x08A5B9ECu, {holder});
        return;
    }
    (void)call_full(rt, ctx, 0x08A1D50Cu, {frame.at(0x14u), key});
    const u32 source = word(rt, frame.at(0x14u));
    if (source == 0u) (void)call_full(rt, ctx, kAssert, {kAssertNoSource});
    const u32 catalog = call_full(rt, ctx, 0x08A1CB14u, {source}).v0;
    put(rt, frame.at(0x54u), catalog);
    (void)call_full(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    u32 object = checked_object(rt, ctx, objects);
    (void)call_slot(rt, ctx, object, 0xCu, {frame.at(0x1Cu), object});
    object = checked_object(rt, ctx, objects + 4u);
    (void)call_slot(rt, ctx, object, 0xCu, {frame.at(0x20u), object});
    object = checked_object(rt, ctx, objects + 8u);
    (void)call_slot(rt, ctx, object, 0xCu, {frame.at(0x24u), object});
    object = checked_object(rt, ctx, objects + 0xCu);
    const u32 flag = call_slot(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
    const u32 name0 = word(rt, frame.at(0x1Cu));
    object = word(rt, objects + 0x10u);
    put(rt, frame.at(0x30u), name0);
    const u32 name2 = word(rt, frame.at(0x24u));
    const u32 name1 = word(rt, frame.at(0x20u));
    put(rt, frame.at(0x38u), name2);
    put(rt, frame.at(0x34u), name1);
    if (object == 0u) (void)call_full(rt, ctx, kAssert, {kAssertNoObject});
    const u32 value0 = call_slot(rt, ctx, object, 0xDCu, {object, 0u});
    object = word(rt, objects + 0x10u);
    put(rt, frame.at(0x3Cu), value0);
    if (object == 0u) (void)call_full(rt, ctx, kAssert, {kAssertNoObject});
    const u32 value1 = call_slot(rt, ctx, object, 0xD8u, {object});
    put(rt, frame.at(0x40u), value1);
    u32 names = 0u;
    if (count == 6 && word(rt, objects + 0x14u) != 0u) {
        names = collect_names(rt, ctx, objects + 0x14u, frame.at(0x10u), frame.at(0x2Cu), frame.at(3u));
    }
    put(rt, frame.at(0x28u), 0u);
    const u32 text = call_full(rt, ctx, 0x08A1CECCu,
                               {catalog, first, frame.at(0x30u), names, frame.at(0x28u), flag}).v0;
    (void)call_full(rt, ctx, 0x08B64654u, {names});

    u32 target = word(rt, word(rt, holder) + 0x14u);
    (void)call_full(rt, ctx, 0x08A85B1Cu, {frame.at(0xCu), text});
    if (target != frame.at(0xCu)) (void)call_full(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0xCu))});
    (void)call_full(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});

    const u32 second = word(rt, frame.at(0x28u));
    target = word(rt, word(rt, holder) + 0x14u) + 4u;
    (void)call_full(rt, ctx, 0x08A85B1Cu, {frame.at(8u), second});
    if (target != frame.at(8u)) (void)call_full(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(8u))});
    (void)call_full(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});

    if (out != holder) (void)call_full(rt, ctx, 0x08A5BAD8u, {out, word(rt, holder)});
    release_string(rt, ctx, word(rt, frame.at(0x24u)), frame.at(2u));
    release_string(rt, ctx, word(rt, frame.at(0x20u)), frame.at(1u));
    release_string(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(0u));
    (void)call_full(rt, ctx, 0x08A5B9ECu, {holder});
}

// ---- 0x089AFA10 ----
constexpr u32 kFunctorVtable = 0x08CCFD88u;
constexpr u32 kEmptyFunctorVtable = 0x08CCEAB8u;
constexpr u32 kEntryVtable = 0x08CCEAC8u;
constexpr u32 kEntryHandler = 0x08BF8A30u;
constexpr u32 kListLock = 0x08CF4AA4u;
constexpr u32 kFlagLock = 0x08CF4A7Cu;
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;

void func_089AFA10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x70u);
    const u32 functor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    put(rt, functor, kFunctorVtable);
    put(rt, frame.at(0x34u), 0u);
    put(rt, header, 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), header);
    put(rt, frame.at(0x30u), header);
    const u32 key = call_full(rt, ctx, 0x089FEDFCu, {}).v0;
    put(rt, frame.at(4u), key);
    const u32 found = call_full(rt, ctx, 0x08BF9104u, {map, frame.at(4u)}).v0;
    u32 node = found;
    if (found == header || word(rt, frame.at(4u)) < word(rt, found + 0x10u)) {
        put(rt, frame.at(8u), word(rt, frame.at(4u)));
        put(rt, frame.at(0xCu), 0u);
        node = call_full(rt, ctx, 0x08BF99BCu, {map, found, frame.at(8u)}).v0;
    }
    const u32 entry = call_full(rt, ctx, 0x08B62344u, {0xCu}).v0;
    put(rt, entry, kEntryVtable);
    put(rt, entry + 4u, kEntryHandler);
    put(rt, entry + 8u, 0u);
    put(rt, node + 0x14u, entry);
    const u32 visitor = word(rt, self + 0x14u);
    put(rt, functor, kEmptyFunctorVtable);
    (void)call_full(rt, ctx, 0x0897876Cu, {visitor, functor});

    const u32 copy = frame.at(0x10u);
    put(rt, copy, 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    (void)call_full(rt, ctx, kLock, {kListLock});
    if (copy != list) (void)call_full(rt, ctx, 0x08BFBB38u, {copy, list});
    (void)call_full(rt, ctx, kUnlock, {kListLock});

    (void)call_full(rt, ctx, 0x08BF9B6Cu, {out, word(rt, out), word(rt, out + 4u)});
    const u32 stop = word(rt, frame.at(0x14u));
    for (u32 item = word(rt, copy); item != stop; item += 4u) {
        const u32 value = word(rt, item);
        if ((word(rt, value + 0x138u) & 0x200u) != 0u) continue;
        u32 last = word(rt, out + 4u);
        if (last != word(rt, out + 8u)) {
            if (last != 0u) {
                put(rt, last, value);
                last = word(rt, out + 4u);
            }
            put(rt, out + 4u, last + 4u);
        } else {
            (void)call_full(rt, ctx, 0x08BFB9D8u, {out, word(rt, out + 4u), item});
        }
    }
    (void)call_full(rt, ctx, kLock, {kListLock});
    if (list != out) (void)call_full(rt, ctx, 0x08BFBB38u, {list, out});
    (void)call_full(rt, ctx, kUnlock, {kListLock});
    (void)call_full(rt, ctx, kLock, {kFlagLock});
    put_byte(rt, self + 0x3Cu, 1u);
    (void)call_full(rt, ctx, kUnlock, {kFlagLock});
    (void)call_full(rt, ctx, 0x08B1C47Cu, {});
    (void)call_full(rt, ctx, 0x08BF8B48u, {word(rt, copy), word(rt, frame.at(0x14u)), frame.at(0u)});
    const u32 data = word(rt, copy);
    const s32 capacity = static_cast<s32>(word(rt, frame.at(0x18u)) - data) >> 2;
    ctx.gpr[2] = static_cast<u32>(capacity);
    if (data != 0u) (void)call_full(rt, ctx, 0x08A5BC54u, {data, static_cast<u32>(capacity) << 2, 4u});
    put(rt, functor, kEmptyFunctorVtable);
    ctx.gpr[2] = kEmptyFunctorVtable;
    (void)call_full(rt, ctx, 0x089FD82Cu, {functor});
}

// ---- 0x08A13BE0 ----
constexpr u32 kEnter = 0x08B34888u;
constexpr u32 kLeave = 0x08B34B24u;
constexpr u32 kSetState = 0x08A1369Cu;

void func_08A13BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xA0u);
    const u32 path = frame.at(0u);
    const u32 lock = self + 0x10u;
    const u32 request = self + 0x178u;
    const u32 player = self + 0x240u;
    const u32 size = self + 0x5Cu;
    for (u32 running = 0u;; running = 1u) {
        (void)call_full(rt, ctx, kSetState, {self, 0u});
        (void)call_full(rt, ctx, kEnter, {lock});
        put_byte(rt, self + 0x1F9u, running);
        put_byte(rt, self + 0x40u, 0u);
        (void)call_full(rt, ctx, 0x08B28C04u, {lock});
        put_byte(rt, self + 0x1F9u, 0u);
        (void)call_full(rt, ctx, kLeave, {lock});
        const u32 quit = byte_at(rt, self + 0x41u);
        if (quit != 0u) {
            ctx.gpr[2] = quit;
            return;
        }
        (void)call_full(rt, ctx, 0x08A13604u, {self, 0u});
        (void)call_full(rt, ctx, kEnter, {lock});
        (void)call_full(rt, ctx, 0x08A19AE4u, {request, self + 0x140u});
        put(rt, self + 0x1C4u, 0u);
        put(rt, self + 0x1C0u, 0u);
        put(rt, size + 4u, 0u);
        put(rt, size + 8u, 0u);
        put(rt, size + 0xCu, 0u);
        const u32 previous = byte_at(rt, request + 0x15u);
        put_byte(rt, request + 0x15u, 0u);
        put(rt, self + 0xCu, 1u);
        (void)call_full(rt, ctx, kLeave, {lock});
        (void)call_full(rt, ctx, 0x08A19A9Cu, {request, path, 0x80u});
        const u32 pair = self + 0x1A0u;
        const u32 extra = (word(rt, pair) != 0u && word(rt, pair + 4u) != 0u) ? pair : 0u;
        (void)call_full(rt, ctx, 0x08ACCCA0u, {player, byte_at(rt, request + 0x16u)});
        (void)call_full(rt, ctx, 0x08ACDEF0u, {player, path, extra});
        if (call_full(rt, ctx, 0x08ACCCA8u, {player}).v0 != 0u && call_full(rt, ctx, kSetState, {self, 2u}).v0 != 0u) {
            (void)call_full(rt, ctx, 0x08ACCD2Cu, {player});
            (void)call_full(rt, ctx, 0x08ACE9DCu, {player, 0u, size, word(rt, self + 0x1BCu)});
            (void)call_full(rt, ctx, 0x08ACCDFCu, {player, 0u, word(rt, self + 0x48u), word(rt, self + 0x4Cu)});
            if (call_full(rt, ctx, 0x08ACCC60u, {player, word(rt, self + 0x784u)}).v0 != 0u) {
                (void)call_full(rt, ctx, 0x08ACEB40u, {player, word(rt, self + 0x784u), self + 0xA0u, 0x2000u});
                (void)call_full(rt, ctx, 0x08ACCC50u, {player, word(rt, self + 0x784u), previous ^ 1u});
                const u32 state = call_full(rt, ctx, 0x08ACCC60u, {player, word(rt, self + 0x784u)}).v0;
                put_byte(rt, request + 0x15u, state);
            }
            (void)call_full(rt, ctx, kEnter, {lock});
            (void)call_with_float(rt, ctx, 0x08ACD174u, {player}, float_at(rt, request + 0x18u));
            (void)call_full(rt, ctx, 0x08A13654u, {self, 1u});
            (void)call_full(rt, ctx, kLeave, {lock});
            (void)call_full(rt, ctx, 0x08A13604u, {self, 1u});
            (void)call_full(rt, ctx, 0x08B28C44u, {self + 0x200u});
            (void)call_full(rt, ctx, 0x08ACE760u, {player});
            (void)call_full(rt, ctx, 0x08A13654u, {self, 0u});
        }
        (void)call_full(rt, ctx, kSetState, {self, 3u});
        (void)call_full(rt, ctx, 0x08ACDD14u, {player});
    }
}

}  // namespace
}  // namespace walls_d1
}  // namespace gt::game

GT_DECOMP(0x08B5A018u, gt::game::walls_d1::func_08B5A018, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F004u, gt::game::walls_d1::func_08C6F004, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D0E8u, gt::game::walls_d1::func_08A4D0E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A1E0BCu, gt::game::walls_d1::func_08A1E0BC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1E4B4u, gt::game::walls_d1::func_08A1E4B4, gt::ReturnKind::Word);
GT_DECOMP(0x089AFA10u, gt::game::walls_d1::func_089AFA10, gt::ReturnKind::Word);
GT_DECOMP(0x08A13BE0u, gt::game::walls_d1::func_08A13BE0, gt::ReturnKind::Word);
