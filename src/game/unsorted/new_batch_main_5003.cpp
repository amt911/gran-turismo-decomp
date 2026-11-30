
// ===== merged from draft batch 85 (mergedrafts.sh) =====
// New batch main 85: big tokenizer/parser-shaped functions, DRAFT written as structured C from `tools.disasm` (unverified: the gate
// has not run). The stack locals the original hands to its callees (cursor records, six-byte token records) live in a GuestFrame.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_85 {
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
// A guest call whose callee answers in v0 and v1 (a small struct by value).
GuestResult call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
// A six-byte record (word + half) at a possibly unaligned address: the original's swl/swr pair and sh.
void put_record(Runtime &rt, u32 at, u32 low, u32 high) {
    for (u32 i = 0; i < 4u; ++i) rt.memory().store8(at + i, (low >> (8u * i)) & 0xFFu);
    rt.memory().store16(at + 4u, high & 0xFFFFu);
}

// s0..s7 and fp (s8) are callee-saved: the function puts them back at its end.
struct SavedS {
    AllegrexContext &ctx;
    u32 value[9];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (int i = 0; i < 8; ++i) value[i] = c.gpr[16 + i];
        value[8] = c.gpr[30];
    }
    ~SavedS() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = value[i];
        ctx.gpr[30] = value[8];
    }
};

// The original's reference-counted pointer boilerplate (ll/sc loops), single-threaded here. Afterwards v0 = 1 (the `sc` result / delay-slot
// li), v1 = the counter's address, as in the asm.
void ref_inc(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
u32 ref_dec(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}
// `lw v1, 0(obj); lw v0, slot(v1); jalr v0` with a0 = obj.
void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[3] = word(rt, object);
    call_indirect(rt, ctx, target, {object});
}
// Drop one strong reference of a control block; the last one disposes (+8) and drops the weak count, whose last one destroys (+0xC).
void ref_release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (ref_dec(rt, ctx, block + 4u) != 1u) return;
    call_virtual(rt, ctx, block, 8u);
    if (ref_dec(rt, ctx, block + 8u) != 1u) return;
    call_virtual(rt, ctx, block, 0xCu);
}
// `*slot = block` with the new block's count raised and the old block's released.
void ref_assign(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    if (block != 0u) ref_inc(rt, ctx, block + 4u);
    const u32 old = word(rt, slot);
    if (old != 0u) ref_release(rt, ctx, old);
    else ctx.gpr[3] = old + 4u;
    put(rt, slot, block);
}

// The original's assertion helper: a null pointer is reported through f_257B7C(message) and execution goes on.
void check_not_null(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// A copy-on-write string's release: the representation sits 0xC bytes before the data; the shared empty one (0x08D74FD0) is never
// freed, any other drops a reference (f_35C804 answers the old count) and is destroyed at the last one.
void string_release(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch, u32 empty = 0x08D74FD0u) {
    const u32 rep = data - 0xCu;
    if (rep == empty) return;
    const s32 old = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (old <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// 0x08A4E198: a token loop. a0 = scanner, a1 = text pointer. The cursor (pointer word at sp+0x20) and the token length (sp+4) sit on
// the stack; the scanner holds an output object at +0x20 (its +0x70 word tracks the current token, +0x3C a mark) and a flag byte at +0x24.
// v0 = total length consumed, -1 when f_3CC rejected a record.
namespace scan_08A4E198 {
constexpr u32 kNext = 0x08A4DF6Cu;      // (cursor, length out) -> token
constexpr u32 kMark = 0x08A4DFB4u;      // (scanner, cursor) -> mark
constexpr u32 kPair = 0x08A4E01Cu;      // (scanner, cursor) -> record (v0, v1)
constexpr u32 kSkip = 0x08A4E6F4u;      // (output, 0, flag)
constexpr u32 kRecord = 0x08A4F5C0u;    // (token) -> record (v0, v1)
constexpr u32 kAccept = 0x08A4F3CCu;    // (output, record, flag) -> nonzero = reject

u32 output(Runtime &rt, u32 self) { return word(rt, self + 0x20u); }

// f_5C0(token) -> record stored at `slot`, then f_3CC; returns f_3CC's answer.
u32 emit_record(Runtime &rt, AllegrexContext &ctx, u32 self, u32 token, u32 slot) {
    const u32 out = output(rt, self);
    const GuestResult record = call_pair(rt, ctx, kRecord, {token});
    put_record(rt, slot, record.v0, record.v1);
    const u32 flag = byte_at(rt, self + 0x24u);
    return call(rt, ctx, kAccept, {out, slot, flag});
}
// f_01C(scanner, cursor) -> record stored at `slot`.
void pair_record(Runtime &rt, AllegrexContext &ctx, u32 self, u32 cursor, u32 slot) {
    const GuestResult record = call_pair(rt, ctx, kPair, {self, cursor});
    put_record(rt, slot, record.v0, record.v1);
}
} // namespace scan_08A4E198


// 0x08963418 (a0 = out, a1 = source {id, id2}): zeroes the 4-word output, builds a reference-counted object from source[0] (a 0xA0-byte
// allocation and its 16-byte control block, kept in out[0] / out[1]) and, when source[1] is set, a second shared pair in out[2] / out[3].
void func_08963418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_id = word(rt, source);
    const u32 second_id = word(rt, source + 4u);
    for (u32 i = 0; i < 4u; ++i) put(rt, self + 4u * i, 0u);
    if (first_id != 0u) {
        const u32 text = call(rt, ctx, 0x08B2B4D8u, {0x80u, first_id});
        call(rt, ctx, 0x08BE43E4u, {frame.at(0u), text, 0x08B35254u});
        const u32 object = call(rt, ctx, 0x08B62344u, {0xA0u});
        call(rt, ctx, 0x08BE45C4u, {object, frame.at(0u), first_id, 0u});
        put(rt, frame.at(0x18u), object);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, block + 4u, 1u);
        put(rt, block + 0xCu, object);
        put(rt, block, 0x08CC6928u);
        put(rt, block + 8u, 1u);
        put(rt, frame.at(0x1Cu), block);
        call(rt, ctx, 0x08B8E380u, {frame.at(0x1Cu), object, object, 1u});
        const u32 text_block = word(rt, frame.at(4u));
        if (text_block != 0u) ref_release(rt, ctx, text_block);
        ctx.gpr[2] = word(rt, frame.at(0x18u));
        const u32 new_block = word(rt, frame.at(0x1Cu));
        const u32 old_block = word(rt, self + 4u);
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = old_block;
        if (new_block != old_block) ref_assign(rt, ctx, self + 4u, new_block);
        const u32 local_block = word(rt, frame.at(0x1Cu));
        if (local_block != 0u) ref_release(rt, ctx, local_block);
    }
    if (second_id != 0u) {
        const u32 name = call(rt, ctx, 0x08B59AC8u, {second_id});
        call(rt, ctx, 0x08BE43E4u, {frame.at(8u), name, 0x08B59ADCu});
        call(rt, ctx, 0x08BE449Cu, {frame.at(0x10u), frame.at(8u), second_id, 0u});
        ctx.gpr[2] = word(rt, frame.at(0x10u));
        const u32 old_block = word(rt, self + 0xCu);
        const u32 new_block = word(rt, frame.at(0x14u));
        put(rt, self + 8u, ctx.gpr[2]);
        ctx.gpr[3] = old_block;
        if (new_block != old_block) ref_assign(rt, ctx, self + 0xCu, new_block);
        const u32 local_block = word(rt, frame.at(0x14u));
        if (local_block != 0u) ref_release(rt, ctx, local_block);
        const u32 text_block = word(rt, frame.at(0xCu));
        if (text_block != 0u) ref_release(rt, ctx, text_block);
    }
}

// 0x089CFE68 (a0 = object, a1 = flag, a2 = count): resizes the current one of the object's two element vectors (selected by the word at
// +0x178, vector records of begin/end/capacity at +0x160 + 12 * selector) to `count` elements by building the other one (copying the
// first elements, creating fresh 0x24-byte ones), switches the selector, then destroys the surplus of the old vector and, with the flag,
// registers a new entry in a map. v0 = the last call's result, or the vector's begin when the size already matched.
void func_089CFE68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x80u);
    const u32 selector = word(rt, self + 0x178u);
    const u32 current = self + (selector << 4) - (selector << 2) + 0x160u;
    put(rt, frame.at(0x44u), flag);
    const u32 old_size = static_cast<u32>(static_cast<s32>(word(rt, current + 4u) - word(rt, current)) >> 2);
    put(rt, frame.at(0x40u), old_size);
    if (old_size == count) {
        ctx.gpr[2] = word(rt, current);
        ctx.gpr[3] = old_size;
        return;
    }
    call(rt, ctx, 0x08B344E0u, {0x08CF510Cu});
    const u32 other_selector = 1u - word(rt, self + 0x178u);
    const u32 other = self + (other_selector << 4) - (other_selector << 2) + 0x160u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A1A720u, {fresh});
    put(rt, frame.at(8u), fresh);
    call(rt, ctx, 0x08A5BAB8u, {frame.at(0xCu), frame.at(8u)});
    const u32 other_end = word(rt, other + 4u);
    const u32 other_begin = word(rt, other);
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        const u32 bytes = count << 2;
        put(rt, frame.at(0x48u), bytes);
        call(rt, ctx, 0x08C028F0u, {other, other_begin + bytes});
    } else {
        call(rt, ctx, 0x08C02A4Cu, {other, other_end, count - other_size, frame.at(0xCu)});
        put(rt, frame.at(0x48u), count << 2);
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            if (static_cast<s32>(index) < static_cast<s32>(word(rt, frame.at(0x40u)))) {
                const u32 destination = offset + word(rt, other);
                const u32 source = offset + word(rt, current);
                if (destination != source) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
            } else {
                const u32 begin = word(rt, other);
                const u32 element = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
                call(rt, ctx, 0x08A1A720u, {element});
                put(rt, frame.at(4u), element);
                const u32 destination = offset + begin;
                call(rt, ctx, 0x08A5BAB8u, {frame.at(0x14u), frame.at(4u)});
                if (destination != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x14u))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            }
            ++index;
            offset += 4u;
        } while (count != index);
    }
    call(rt, ctx, 0x08B344E0u, {0x08CF5134u});
    const u32 toggled = 1u - word(rt, self + 0x178u);
    const u32 mark = word(rt, self + 0x198u);
    put(rt, self + 0x178u, toggled);
    call(rt, ctx, 0x089CE914u, {self, mark});
    put(rt, self + 0x1A4u, 0xFFFFFFFFu);
    if (word(rt, frame.at(0x44u)) != 0u) {
        put(rt, frame.at(0x20u), 0x08CCFD88u);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        put(rt, frame.at(0x30u), frame.at(0x28u));
        put(rt, frame.at(0x34u), frame.at(0x28u));
        const u32 key = call(rt, ctx, 0x089B9E60u);
        put(rt, frame.at(0u), key);
        const u32 node = call(rt, ctx, 0x08BF9104u, {frame.at(0x24u), frame.at(0u)});
        u32 entry = node;
        if (node == frame.at(0x28u) || word(rt, frame.at(0u)) < word(rt, node + 0x10u)) {
            put(rt, frame.at(0x18u), word(rt, frame.at(0u)));
            put(rt, frame.at(0x1Cu), 0u);
            entry = call(rt, ctx, 0x08BF99BCu, {frame.at(0x24u), node, frame.at(0x18u)});
        }
        const u32 block = call(rt, ctx, 0x08B62344u, {0xCu});
        put(rt, block, 0x08CCF278u);
        put(rt, block + 4u, 0x08C02440u);
        put(rt, block + 8u, 0u);
        put(rt, entry + 0x14u, block);
        put(rt, frame.at(0x20u), 0x08CCF268u);
        put(rt, frame.at(0x3Cu), self);
        call(rt, ctx, 0x089A9314u, {word(rt, frame.at(0x44u)), frame.at(0x20u)});
        put(rt, frame.at(0x20u), 0x08CCF268u);
        call(rt, ctx, 0x089FD82Cu, {frame.at(0x20u)});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CF5134u});
    call(rt, ctx, 0x08B1C47Cu);
    const u32 old_selector = 1u - word(rt, self + 0x178u);
    const u32 surplus = self + (old_selector << 4) - (old_selector << 2) + 0x160u;
    u32 offset = word(rt, frame.at(0x48u));
    u32 index = count;
    while (index < static_cast<u32>(static_cast<s32>(word(rt, surplus + 4u) - word(rt, surplus)) >> 2)) {
        u32 element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA69DCu});
        call(rt, ctx, 0x08969178u, {frame.at(0x20u), element + 0xCu});
        element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA69DCu});
        element += 0xCu;
        call(rt, ctx, 0x08969188u, {frame.at(0x10u), 0x08CF6ED8u});
        if (element != frame.at(0x10u)) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0x10u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        u32 entry = word(rt, frame.at(0x20u));
        if (entry != 0u) {
            const u32 pending = word(rt, frame.at(0x44u));
            if (pending != 0u) {
                call(rt, ctx, 0x089BA4D8u, {entry, pending});
                entry = word(rt, frame.at(0x20u));
            }
            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6984u});
            call(rt, ctx, 0x089BA6CCu, {entry, 0u});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
        ++index;
        offset += 4u;
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CF510Cu});
}

// 0x089BD8EC (a0 = object, a1 = out string slot, a2 = key): looks the key up in the table at object+0x5C. Missing: the slot gets the default
// string (0x08CF6ED8) through f_259414. Found: fills the slot from the entry's name unless it was already set, then builds a temporary
// object from the entry (f_1C5C34 ...), asks it twice through virtual slots 0x12C / 0x130 and, per the flag word at +0x60, through 0x150
// (bit 0x20) and 0x160 (bit 0x80). v0 = the answer of the last f_2579EC (the destructor-shaped release every path ends with).
void default_string_into(Runtime &rt, AllegrexContext &ctx, u32 out, u32 slot) {
    call(rt, ctx, 0x08A5D414u, {slot, 0x08CF6ED8u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

void func_089BD8EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    const u32 table = word(rt, self + 0x5Cu);
    if (table == 0u) {
        default_string_into(rt, ctx, out, frame.at(4u));
        return;
    }
    const u32 found = call(rt, ctx, 0x08BFE8D8u, {table, key});
    if (word(rt, self + 0x5Cu) + 4u == found) {
        default_string_into(rt, ctx, out, frame.at(8u));
        return;
    }
    const u32 entry_slot = frame.at(0x14u);
    call(rt, ctx, 0x089FCC10u, {entry_slot, found + 0x14u});
    u32 entry = word(rt, entry_slot);
    const u32 first_entry = entry;
    check_not_null(rt, ctx, entry, 0x08CA5CE4u);
    entry = word(rt, entry_slot);
    const u32 info = word(rt, first_entry + 0x48u);
    check_not_null(rt, ctx, entry, 0x08CA5CE4u);
    if (out != entry + 0x68u) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, entry + 0x68u)});
    if (word(rt, out) != 0u) {
        call(rt, ctx, 0x08A5B9ECu, {entry_slot});
        return;
    }
    call(rt, ctx, 0x089C9C34u, {frame.at(0x18u)});
    const u32 context = call(rt, ctx, 0x089BD660u, {self});
    call(rt, ctx, 0x089BAC14u, {frame.at(0x1Cu)});
    call(rt, ctx, 0x089B39DCu, {frame.at(0x20u), context});
    call(rt, ctx, 0x08AA4748u, {frame.at(0x10u), frame.at(0x20u)});
    call(rt, ctx, 0x08B855E0u, {frame.at(0x20u), frame.at(0x10u)});
    string_release(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
    call(rt, ctx, 0x08BEED1Cu, {frame.at(0x20u), 0x08CA5DBCu, 1u});
    u32 object = word(rt, entry_slot);
    check_not_null(rt, ctx, object, 0x08CA5CE4u);
    const u32 name = call(rt, ctx, 0x089FC900u, {object});
    call(rt, ctx, 0x08B89054u, {frame.at(0x20u), name});
    object = word(rt, frame.at(0x18u));
    check_not_null(rt, ctx, object, 0x08CA5D54u);
    call(rt, ctx, 0x089C843Cu, {object});
    const u32 sink = word(rt, frame.at(0x18u));
    check_not_null(rt, ctx, sink, 0x08CA5D54u);
    call(rt, ctx, 0x089B3484u, {frame.at(0xCu), context});
    call(rt, ctx, 0x089C8294u, {sink, frame.at(0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    if (call(rt, ctx, 0x089C9CE4u, {frame.at(0x20u), frame.at(0x1Cu)}) != 0u) {
        call(rt, ctx, 0x089B8F38u, {info, word(rt, frame.at(0x1Cu)), word(rt, entry_slot)});
        call(rt, ctx, 0x08A7D5FCu, {self, out, key});
        entry = word(rt, entry_slot);
        check_not_null(rt, ctx, entry, 0x08CA5CE4u);
        if (out != entry + 0x68u) call(rt, ctx, 0x08A5BAD8u, {entry + 0x68u, word(rt, out)});
        u32 target = word(rt, frame.at(0x1Cu));
        check_not_null(rt, ctx, target, 0x08CA5CB0u);
        call_virtual(rt, ctx, target, 0x12Cu);
        target = word(rt, frame.at(0x1Cu));
        check_not_null(rt, ctx, target, 0x08CA5CB0u);
        call_virtual(rt, ctx, target, 0x130u);
        u32 flags = word(rt, self + 0x60u);
        if ((flags & 0x20u) != 0u) {
            const u32 first = word(rt, frame.at(0x1Cu));
            check_not_null(rt, ctx, first, 0x08CA5CB0u);
            target = word(rt, frame.at(0x1Cu));
            const u32 handler = word(rt, word(rt, first) + 0x150u);
            check_not_null(rt, ctx, target, 0x08CA5CB0u);
            const u32 argument = call(rt, ctx, 0x089BB23Cu, {target});
            call_indirect(rt, ctx, handler, {first, argument});
            flags = word(rt, self + 0x60u);
        }
        if ((flags & 0x80u) != 0u) {
            const u32 first = word(rt, frame.at(0x1Cu));
            check_not_null(rt, ctx, first, 0x08CA5CB0u);
            target = word(rt, frame.at(0x1Cu));
            const u32 handler = word(rt, word(rt, first) + 0x160u);
            check_not_null(rt, ctx, target, 0x08CA5CB0u);
            const u32 argument = call(rt, ctx, 0x089BD668u, {target});
            call_indirect(rt, ctx, handler, {first, argument});
        }
    }
    object = word(rt, frame.at(0x18u));
    check_not_null(rt, ctx, object, 0x08CA5D54u);
    call(rt, ctx, 0x089C83A4u, {object});
    string_release(rt, ctx, word(rt, frame.at(0x20u)), frame.at(0u));
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    call(rt, ctx, 0x08A5B9ECu, {entry_slot});
}

// 0x089E8408 (a0 = object, a1 = flag, a2 = width, a3 = height): the two-dimensional sibling of func_089CFE68. The element count is
// width * height (low 32 bits); the two element vectors sit at +0x168 + 12 * selector (begin, end), the selector is the word at +0x180.
// v0 = the last call's result, or the vector record's base when the size already matched.
void func_089E8408(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 width = ctx.gpr[6];
    const u32 height = ctx.gpr[7];
    const u32 count = width * height;
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    const u32 selector = word(rt, self + 0x180u);
    const u32 record = self + (selector << 4) - (selector << 2) + 0x160u;
    const u32 current = record + 8u;
    put(rt, frame.at(0x48u), width);
    put(rt, frame.at(0x4Cu), height);
    put(rt, frame.at(0x44u), current);
    const u32 old_size = static_cast<u32>(static_cast<s32>(word(rt, current + 4u) - word(rt, current)) >> 2);
    put(rt, frame.at(0x40u), old_size);
    if (count == old_size) {
        ctx.gpr[2] = record;
        ctx.gpr[3] = old_size;
        return;
    }
    call(rt, ctx, 0x08B344E0u, {0x08CF5734u});
    const u32 other_selector = 1u - word(rt, self + 0x180u);
    const u32 other = self + (other_selector << 4) - (other_selector << 2) + 0x160u + 8u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A1A720u, {fresh});
    put(rt, frame.at(8u), fresh);
    call(rt, ctx, 0x08A5BAB8u, {frame.at(0xCu), frame.at(8u)});
    const u32 other_begin = word(rt, other);
    const u32 other_end = word(rt, other + 4u);
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        const u32 bytes = count << 2;
        put(rt, frame.at(0x50u), bytes);
        call(rt, ctx, 0x08C028F0u, {other, other_begin + bytes});
    } else {
        call(rt, ctx, 0x08C02A4Cu, {other, other_end, count - other_size, frame.at(0xCu)});
        put(rt, frame.at(0x50u), count << 2);
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            if (static_cast<s32>(index) < static_cast<s32>(word(rt, frame.at(0x40u)))) {
                const u32 destination = offset + word(rt, other);
                const u32 source = offset + word(rt, word(rt, frame.at(0x44u)));
                if (destination != source) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
            } else {
                const u32 begin = word(rt, other);
                const u32 element = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
                call(rt, ctx, 0x08A1A720u, {element});
                put(rt, frame.at(4u), element);
                const u32 destination = offset + begin;
                call(rt, ctx, 0x08A5BAB8u, {frame.at(0x14u), frame.at(4u)});
                if (destination != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x14u))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            }
            ++index;
            offset += 4u;
        } while (count != index);
    }
    call(rt, ctx, 0x08B344E0u, {0x08CF575Cu});
    const u32 toggled = 1u - word(rt, self + 0x180u);
    const u32 mark = word(rt, self + 0x19Cu);
    put(rt, self + 0x180u, toggled);
    call(rt, ctx, 0x089E7C4Cu, {self, mark});
    put(rt, self + 0x1A8u, 0xFFFFFFFFu);
    if (flag != 0u) {
        put(rt, frame.at(0x20u), 0x08CCFD88u);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        put(rt, frame.at(0x30u), frame.at(0x28u));
        put(rt, frame.at(0x34u), frame.at(0x28u));
        const u32 key = call(rt, ctx, 0x089B9E60u);
        put(rt, frame.at(0u), key);
        const u32 node = call(rt, ctx, 0x08BF9104u, {frame.at(0x24u), frame.at(0u)});
        u32 entry = node;
        if (node == frame.at(0x28u) || word(rt, frame.at(0u)) < word(rt, node + 0x10u)) {
            put(rt, frame.at(0x18u), word(rt, frame.at(0u)));
            put(rt, frame.at(0x1Cu), 0u);
            entry = call(rt, ctx, 0x08BF99BCu, {frame.at(0x24u), node, frame.at(0x18u)});
        }
        const u32 block = call(rt, ctx, 0x08B62344u, {0xCu});
        put(rt, block, 0x08CCF8F8u);
        put(rt, block + 4u, 0x08C096B0u);
        put(rt, block + 8u, 0u);
        put(rt, entry + 0x14u, block);
        put(rt, frame.at(0x20u), 0x08CCF8E8u);
        put(rt, frame.at(0x3Cu), self);
        call(rt, ctx, 0x089A9314u, {flag, frame.at(0x20u)});
        put(rt, frame.at(0x20u), 0x08CCF8E8u);
        call(rt, ctx, 0x089FD82Cu, {frame.at(0x20u)});
    }
    put(rt, self + 0x154u, width);
    put(rt, self + 0x158u, height);
    const u32 surplus_offset = word(rt, frame.at(0x50u));
    call(rt, ctx, 0x08B3457Cu, {0x08CF575Cu});
    call(rt, ctx, 0x08B1C47Cu);
    const u32 old_selector = 1u - word(rt, self + 0x180u);
    const u32 surplus = self + (old_selector << 4) - (old_selector << 2) + 0x168u;
    u32 offset = surplus_offset;
    u32 index = count;
    while (index < static_cast<u32>(static_cast<s32>(word(rt, surplus + 4u) - word(rt, surplus)) >> 2)) {
        u32 element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A64u});
        call(rt, ctx, 0x08969178u, {frame.at(0x20u), element + 0xCu});
        element = word(rt, offset + word(rt, surplus));
        if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A64u});
        element += 0xCu;
        call(rt, ctx, 0x08969188u, {frame.at(0x10u), 0x08CF6ED8u});
        if (element != frame.at(0x10u)) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0x10u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        u32 entry = word(rt, frame.at(0x20u));
        if (entry != 0u) {
            if (flag != 0u) {
                call(rt, ctx, 0x089BA4D8u, {entry, flag});
                entry = word(rt, frame.at(0x20u));
            }
            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
            call(rt, ctx, 0x089BA6CCu, {entry, 0u});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
        ++index;
        offset += 4u;
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CF5734u});
}

// 0x08A24584 (a0 = document, a1 = table of two {count at +0xC, array at +0x10} records, 8 bytes apart): a serializer. For each of the
// two tables an outer node is created (f_298A70 into sp+0x48); each array element (16 bytes: four halves and a word) becomes an inner
// node (f_27D3F4 into sp+0x4C) that is sent five named fields through its virtual slot 0xA0, then appended to the outer node's vector
// (+0x14); the outer node is appended to the vector of the document's first word. v0 = v1 = 2 (the loop counter at the end).
namespace serialize_08A24584 {
// Appends the node at `item_slot` to the vector record at owner + 0x14 (begin +0, finish +4, end of storage +8) and drops the local reference.
void push_node(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 item_slot) {
    check_not_null(rt, ctx, owner, 0x08CAAE80u);
    const u32 vector = owner + 0x14u;
    u32 finish = word(rt, vector + 4u);
    if (finish == word(rt, vector + 8u)) {
        const u32 hint = word(rt, owner + 0x18u);
        call(rt, ctx, 0x08B8A03Cu, {vector, hint, item_slot});
    } else {
        if (finish != 0u) {
            call(rt, ctx, 0x08A76ABCu, {finish, item_slot});
            finish = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, finish + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {item_slot});
}
// One named field: a string built from `name`, converted (f_2692D4) and a value string (f_281B1C), both handed to the node's virtual slot
// 0xA0; the name string is released afterwards (its `empty` representation is never freed).
void send_field(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 node_slot, u32 empty, u32 name, u32 name_slot,
                u32 converted_slot, u32 value_slot, u32 name_scratch, u32 release_scratch, u32 value) {
    const u32 node = word(rt, node_slot);
    check_not_null(rt, ctx, node, 0x08CAAE44u);
    const u32 handler = word(rt, word(rt, node) + 0xA0u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(name_slot), name, frame.at(name_scratch)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(converted_slot), frame.at(name_slot)});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(value_slot), value});
    call_indirect(rt, ctx, handler, {node, frame.at(converted_slot), frame.at(value_slot)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(value_slot)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(converted_slot)});
    string_release(rt, ctx, word(rt, frame.at(name_slot)), frame.at(release_scratch), empty);
}
} // namespace serialize_08A24584

void func_08A24584(Runtime &rt, AllegrexContext &ctx) {
    using namespace serialize_08A24584;
    const u32 self = ctx.gpr[4];
    u32 table = ctx.gpr[5];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    const u32 inner = frame.at(0x4Cu);
    const u32 outer = frame.at(0x48u);
    put(rt, frame.at(0x54u), self);
    u32 pass = 0u;
    put(rt, frame.at(0x50u), 0u);
    do {
        call(rt, ctx, 0x08A98A70u, {outer});
        if (static_cast<s32>(word(rt, table + 0xCu)) > 0) {
            const u32 empty = word(rt, 0x08CB606Cu);
            s32 index = 0;
            do {
                const u32 array = word(rt, table + 0x10u);
                const u32 record = array + (static_cast<u32>(index) << 4);
                call(rt, ctx, 0x08A813F4u, {inner});
                auto half = [&](u32 offset) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(record + offset)))); };
                send_field(rt, ctx, frame, inner, empty, 0x08CAAE4Cu, 0x40u, 0x44u, 0x3Cu, 9u, 4u, half(0u));
                send_field(rt, ctx, frame, inner, empty, 0x08CAAE58u, 0x34u, 0x38u, 0x30u, 8u, 3u, half(2u));
                send_field(rt, ctx, frame, inner, empty, 0x08CAAE60u, 0x28u, 0x2Cu, 0x24u, 7u, 2u, half(4u));
                send_field(rt, ctx, frame, inner, empty, 0x08CAAE68u, 0x1Cu, 0x20u, 0x18u, 6u, 1u, half(6u));
                send_field(rt, ctx, frame, inner, empty, 0x08CAAE70u, 0x10u, 0x14u, 0x0Cu, 5u, 0u, word(rt, record + 8u));
                push_node(rt, ctx, word(rt, outer), inner);
                ++index;
            } while (index < static_cast<s32>(word(rt, table + 0xCu)));
        }
        push_node(rt, ctx, word(rt, word(rt, frame.at(0x54u))), outer);
        table += 8u;
        pass = word(rt, frame.at(0x50u)) + 1u;
        put(rt, frame.at(0x50u), pass);
    } while (pass != 2u);
    ctx.gpr[2] = 2u;
    ctx.gpr[3] = pass;
}

} // namespace
} // namespace new_batch_main_85
} // namespace gt::game

#define NEW85(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_85::name, gt::ReturnKind::kind)
NEW85(0x08963418u, func_08963418, Word);
NEW85(0x089CFE68u, func_089CFE68, Word);
NEW85(0x089BD8ECu, func_089BD8EC, Word);
NEW85(0x089E8408u, func_089E8408, Word);
NEW85(0x08A24584u, func_08A24584, Word);

// ===== merged from draft batch 110 (mergedrafts.sh) =====
// New batch main-session 110: re-drafts of functions whose first draft MISMATCHED the original in the synthetic gate (or faulted).
// Written by hand as structured C from `tools.disasm`; each one was re-read against the asm for the register the gate named.
// Draft, unverified: the writer does not run the gate (docs/agents/decomp-workflow.md). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_110 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A one-argument call kept out of line: a constructor with a hundred of them compiles in seconds, not minutes, at -O3.
[[gnu::noinline]] u32 call_one(Runtime &rt, AllegrexContext &ctx, u32 target, u32 argument) {
    ctx.gpr[2] = call_guest(rt, ctx, target, {argument});
    return ctx.gpr[2];
}
// A call whose arguments are floats ($f12-...) and whose answer may be in $f0 / $v1.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// A byte-wise copy (the original's lwl/lwr + swl/swr pairs are unaligned word copies).
void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 length) {
    for (u32 offset = 0u; offset < length; ++offset) rt.memory().store8(destination + offset, rt.memory().load8(source + offset));
}

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// $f20-$f31 are callee-saved the same way.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The shared tail of several functions: `block = word(holder) - 0xC` is released unless it is `shared`; v0 is `shared` when it is
// (the `lui/addiu` constant is still in v0 at the exit), else what the last call answered.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 shared, u32 free_function, u32 slot) {
    const u32 block = word(rt, holder) - 0xCu;
    ctx.gpr[2] = shared;
    if (block == shared) return;
    const u32 status = call(rt, ctx, 0x08B60804u, {word(rt, holder) - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(status) <= 0) call(rt, ctx, free_function, {block, slot});
}

// 0x0882D4BC (a0 = a record, a1 = a first key, a2 = a second key, a3 = a third): 0x08B85EB8(&temporary, a2, &byte),
// 0x0899C764(&value, a0, a1, &temporary, a3), 0x089A9324(a0, &value), release the value and the temporary.

// 0x08877354 (a0 = a factory): 0x08AB85F0 / 0x08AB856C on a temporary, 0x08B77BF4(key) whose v0/v1 pair goes to
// 0x08B71EC8(v0, v1) as a float; when the temporary's +0xC is positive, 0x088757B0(factory, 0x08CA0074) and its +0xC member
// through 0x08AF4458 with the float; then release the temporary.

// 0x088D4014 (a0 = an output record, a1 = a holder, a2 = an index): 0x088D2F9C(sp) and 0x088DB5C4(word(a1)) run, then
// 0x088D9F80(word(a1)) answers a total. With 0x088DB5C4's answer zero, 0x088D3E98(a0) runs and v0 = a0. Otherwise the total (1 when
// it is <= 0) bounds the index (index >= total becomes total - 1, signed), 0x088FB028(count) is divided by the total as a float and
// times the index, and 0x088D390C(word(word(a1) + 0x61C), sp, sp + 0xC, 6) fills a block the record then copies; its byte +0x20 is 1.

// 0x088D0DC4 (a0 = this, a2 = a source, a3 = a holder whose byte +0 says whether to look at all, t0 = an object): with the byte set,
// this+0x1C (its bits an integer) times 0x088FB028(object) plus this+0x20 is compared with this+0x18 (an integer) times
// 0x088FB028(object) plus this+0; unless the second is below the first, each of the four slots (0x088D6218(source + 4, index) read
// as an integer converted to float) that is not negative goes 0x088FB0C8(object) -> 0x088FB144(object, .., this+4, this+0) and,
// when that answers positively and the slot's word at this + 0x184 + 4 * index is 0x481907FF, 0x088FB17C(object, ..) with this's
// byte +0x5A set and 0x088D0C80(this, holder), whose answer becomes that word. v0 is what the last call left (the byte when it is 0).

// 0x08891F04 (a0 = this): nothing when its word 0 is clear (v0 = 0); 0x088F8BAC(word + 0x94, 0, 0) and
// 0x0888F53C(this + 8, this's two words) answer a count, and 0x0888FBF8(this + 8, the six words +0x8C..+0x9C, count, -1
// when this's byte +0x10 is clear else 0) runs; a buffer of ((count * 4) + 0x1E) with the low four bits cleared is taken
// from the stack and filled by 0x088F8BAC(word + 0x94, buffer, count), then for every entry 0x08890C5C(this + 8, index),
// 0x08890B20(this + 8, index) and 0x08896040(entry, answer, answer) run; the object at word +0x94 gets its virtual +0x1C,
// this's byte +0xA0 becomes 1 and 0x088910B8(this + 0x14) runs. v0 = 1 (0 when there was nothing to do).

// 0x088B0AA0 (a0 = a string object, a1 = a source that may be null): the object's word 0 becomes the shared empty string
// 0x08D752A4 (and nothing else runs when the source is null); otherwise 0x088B04F4(&local, source) and
// 0x08B957D8(object, &local) build the string, and the local's block is released. Then, refreshing the object's word after
// every 0x08BAFF30(object) call (the word -4's sign says one is needed), a leading '/' skips the '~' check that would else
// run 0x08BAFD74(object, 0, 0x08CA0A24, 10); while the last character (0x08B99E48(object, length - 1, 0) shortens the
// string) is '/' or ' ' the object is trimmed, and any other character answers the object itself.

// 0x088D57A0 (a0 = a pointer to the destination pointer, a1 = the source): copies 0x60 bytes from a1 to the block word(a0)
// points at, 0x20 bytes from a1 + 0x60 to block + 0x60 (word by word; the original's lwl/lwr and swl/swr are its
// unaligned carries), then the two bytes a1 + 0x80 to block + 0x80; 0x088EF51C(block + 0x82) and 0x088D4800() finish.
// v0 = the source plus 0x88... 0x088D4800 answers 0x90, so v0 = a1 + 0x90, the end of what was copied.

// The shared body of 0x088C7948 / 0x088C9918 (a1 = four vertices): the two projection blocks come from 0x08B5A668, the alpha of
// the frame's 0x18 value gives the colour (a raw value under `limit` is scaled to 0..1 by multiplying by 0.125 or dividing by 12,
// below 0 gives 0, above 1 gives 255; a raw value at or over the limit, or NaN, gives 255), 0x60 bytes come from 0x08B550E0 and
// hold four 0x18-byte vertices (u, v, colour, x, y, z): the vertex u/v pair is one of two variants, the positions come from
// the projected points at sp + 0x20, 0x30, 0x50, 0x40; the list is submitted through six more calls.
u32 sprite_colour(float raw, float limit, bool divide) {
    float value = 255.0f;
    if (raw < limit) {
        const float unit = divide ? raw / limit : psp_mul(raw, 0.125f);
        if (unit < 0.0f) {
            value = 0.0f;
        } else if (!(1.0f < unit)) {
            value = psp_mul(unit, 255.0f);
        }
    }
    u32 bits;
    if (value >= 2147483648.0f) {
        bits = static_cast<u32>(trunc_w_s(value - 2147483648.0f)) | 0x80000000u;
    } else {
        bits = static_cast<u32>(trunc_w_s(value));
    }
    return bits < 0x100u ? (bits << 24) | 0x00FFFFFFu : 0xFFFFFFFFu;
}
void sprite_quad(Runtime &rt, AllegrexContext &ctx, float limit, bool divide) {
    const u32 vertices = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx);
    GuestFrame frame(ctx, 0x90u);
    // 0x088C7948 tests the low byte of a2 and takes the second variant when it is set; 0x088C9918 tests all of a2 and takes it when it is zero.
    ctx.gpr[22] = divide ? flag : flag & 0xFFu;
    const bool second_variant = divide ? ctx.gpr[22] == 0u : ctx.gpr[22] != 0u;
    const u32 base = frame.at(0u);
    const u32 projected = frame.at(0x20u);
    ctx.gpr[20] = vertices;
    ctx.fpr[20] = 1.0f;
    put_float(rt, vertices + 0xCu, 1.0f);
    call(rt, ctx, 0x08B5A668u, {0u, base, vertices, 0u, 0u});
    call(rt, ctx, 0x08B5A668u, {1u, frame.at(0x10u), base, 0u, 0u});
    const u32 colour = sprite_colour(float_at(rt, frame.at(0x18u)), limit, divide);
    ctx.gpr[21] = colour;
    const u32 out = call(rt, ctx, 0x08B550E0u, {0x60u});
    ctx.gpr[17] = out;
    call(rt, ctx, 0x08B56A00u, {0u});
    ctx.gpr[19] = projected;
    ctx.gpr[18] = 4u;
    for (u32 index = 0u; index != 4u; ++index) {
        ctx.gpr[16] = index + 1u;
        put_float(rt, vertices + index * 0x10u + 0xCu, 1.0f);
        call(rt, ctx, 0x08B5A7F0u, {projected + index * 0x10u, vertices + index * 0x10u});
    }
    put(rt, out + 8u, colour);
    // (u, v) of the four vertices: first variant 1 1 / 0 1 / 1 0 / 0 0, second variant 0 1 / 1 1 / 0 0 / 1 0.
    static const float kFirst[4][2] = {{1.0f, 1.0f}, {0.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}};
    static const float kSecond[4][2] = {{0.0f, 1.0f}, {1.0f, 1.0f}, {0.0f, 0.0f}, {1.0f, 0.0f}};
    static const u32 kSource[4] = {0x20u, 0x30u, 0x50u, 0x40u};
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 vertex = out + index * 0x18u;
        const float *uv = second_variant ? kSecond[index] : kFirst[index];
        put_float(rt, vertex, uv[0]);
        put_float(rt, vertex + 4u, uv[1]);
        put(rt, vertex + 8u, colour);
        put(rt, vertex + 0xCu, word(rt, frame.at(kSource[index])));
        put(rt, vertex + 0x10u, word(rt, frame.at(kSource[index] + 4u)));
        put(rt, vertex + 0x14u, word(rt, frame.at(kSource[index] + 8u)));
    }
    call(rt, ctx, 0x08B569A0u, {out + 0x48u});
    call(rt, ctx, 0x08B56510u, {out + 0x48u});
    call(rt, ctx, 0x08B555F8u, {out});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    call(rt, ctx, 0x08B55588u, {4u, 4u});
    call(rt, ctx, 0x08B56940u, {4u});
}

// 0x088C7948 (a0 ignored, a1 = four vertices, a2 = flag): the sprite quad with alpha from raw / 8, the second vertex variant
// when the low byte of a2 is set.

// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): the same with alpha from raw / 12 and the second variant when a2 is zero.

// 0x088CBC70 (a0 = mode, a1 = version): the static constructor (mode 1) and destructor (mode 0) of the four 0xB60-byte objects
// at 0x08CE6E10 (construction: 0x08B28DCC each, the fields at state + 0x5C8..0x614 with state = object + 0x28, then two tables of
// 0x24 records zeroed); destruction goes from 0x08CE9030 down to 0x08CE6E10 through 0x088CBBC8 and 0x08B28DC4. The version must be
// 0xFFFF. v0 is 0x08CE9B90 after a construction, what the last destructor call answered after a destruction, else 0xFFFF
// (mode 1 with another version) or 1 (mode other than 0 and 1 ... which still holds the 0xFFFF the delay slot loaded: see below).

// 0x088D2098 (a0 = destination, a1 = source): unpacks a packed record. Byte 0, then (as unaligned words) bytes 1..4 and 5..8 go to
// +4 and +8; the blocks 0xC0 bytes from source + 9, 0x40 from + 0xC9, 0xC0 from + 0x109, then 12 bytes (+0x1C9) to +0x20C, a word
// (+0x1D5) to +0x218, 12 bytes (+0x1D9) to +0x220 and 16 bytes (+0x1E5) to +0x304. v0 = source + 0x1F5 (the last pointer the
// original computed in v0, after the last block it copies).

// A byte-swapped (big-endian file) word that is relocated: the word is swapped to native order, `delta` is added and the sum is
// swapped back and stored. Answers the native (relocated) value.
u32 swap_word(u32 value) { return __builtin_bswap32(value); }
u32 relocate_word(Runtime &rt, u32 address, u32 delta) {
    const u32 native = delta + swap_word(word(rt, address));
    put(rt, address, swap_word(native));
    return native;
}

// 0x08890068 (a0 = a pointer to a header): the header's word +4 is its own address as written by the converter (a big-endian
// word); delta = header - that. A zero delta (already relocated) answers 0. Otherwise every pointer of the file is relocated by
// delta: the words at +0xA0, 0xA4, 0xAC, 0xB4, 0xBC, 0xCC, 0xDC (the records), 0xEC (the words) and 0xF4 (the halfwords), the
// pointers inside each of the (+0xD8) records of 0x20 bytes (+4, +8, +0xC and +0x14, the table of (+0x10) entries of 0x10 bytes
// whose words +0 and +4 are relocated too), the word +8 of each of the (+0xE8) entries of 0x20 bytes at +0xEC and of each of the
// (+0xF0) entries of 0x10 bytes at +0xF4; +4 becomes the header's own address. The counts are compared as signed values. v0 = 1.
void func_08890068(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = word(rt, ctx.gpr[4]);
    const u32 delta = header - swap_word(word(rt, header + 4u));
    if (delta == 0u) {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 records = relocate_word(rt, header + 0xDCu, delta);
    relocate_word(rt, header + 0xA0u, delta);
    relocate_word(rt, header + 0xA4u, delta);
    relocate_word(rt, header + 0xACu, delta);
    relocate_word(rt, header + 0xB4u, delta);
    relocate_word(rt, header + 0xBCu, delta);
    relocate_word(rt, header + 0xCCu, delta);
    relocate_word(rt, header + 0xECu, delta);
    relocate_word(rt, header + 0xF4u, delta);
    put(rt, header + 4u, swap_word(header));
    const s32 record_count = static_cast<s32>(swap_word(word(rt, header + 0xD8u)));
    for (s32 index = 0; index < record_count; ++index) {
        const u32 record = records + static_cast<u32>(index) * 0x20u;
        const u32 entries = relocate_word(rt, record + 0x14u, delta);
        relocate_word(rt, record + 4u, delta);
        relocate_word(rt, record + 8u, delta);
        relocate_word(rt, record + 0xCu, delta);
        for (s32 entry = 0; entry < static_cast<s32>(swap_word(word(rt, record + 0x10u))); ++entry) {
            relocate_word(rt, entries + static_cast<u32>(entry) * 0x10u, delta);
            relocate_word(rt, entries + static_cast<u32>(entry) * 0x10u + 4u, delta);
        }
    }
    const u32 words = swap_word(word(rt, header + 0xECu));
    for (s32 index = 0; index < static_cast<s32>(swap_word(word(rt, header + 0xE8u))); ++index) {
        relocate_word(rt, words + static_cast<u32>(index) * 0x20u + 8u, delta);
    }
    const u32 halfwords = swap_word(word(rt, header + 0xF4u));
    for (s32 index = 0; index < static_cast<s32>(swap_word(word(rt, header + 0xF0u))); ++index) {
        relocate_word(rt, halfwords + static_cast<u32>(index) * 0x10u + 8u, delta);
    }
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 1u;
}

// 0x08890554 (a0 = the address of the header word): undoes the load relocation of 0x08890068: the big-endian word at +4 is the
// delta to subtract (zero: nothing to do, v0 = 0), the field is cleared, and every pointer (the three tables - 0x10-byte entries
// at +0xF4 with their +8, 0x20-byte entries at +0xEC with their +8, the 0x20-byte records at +0xDC with their +4 / +8 / +0xC /
// +0x14 and the 0x10-byte entry pairs the +0x14 table holds - then the header's own pointer fields) gets the delta removed. The
// counts are compared as signed values. v0 = 1 when it ran.

// A virtual call: the target is the word at `slot` of the vtable the object's first word points at (a0 = the arguments' first).
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// 0x0890F664 (a0 = first, a1 = list, a2 = holder): holder's virtual +8 answers one count and 0x08AB8718(list) the other; the
// smaller (signed) is the count and for every index below it holder's virtual +0xC(holder, index, 0) selects an object (0 when
// it is null or when its +8 does not answer above zero; then the object is its +0xC(selected, 0)), the object's +0x24 answers the
// value stored at first + 0x80 + 4 * index (the previous one is kept), its +0x10 fills sp + 8 and 0x08AB8A28(list, index, sp + 8)
// runs, its +0x14 fills sp + 0x14 and 0x08AB8930(list, index, sp + 0x14) runs; an unchanged value runs its +0x18(object, sp + 8)
// and 0x08AB8A04(list, index, sp + 8), else 0x08AB8720(list, index). Each step ends with 0x08AB897C(list, index, 0, 1.0).

// An `lbu / ori / sb` setter: the byte at `address` gets `bits` set and v0 is the new byte.
void set_byte_bits(Runtime &rt, AllegrexContext &ctx, u32 address, u32 bits) {
    ctx.gpr[2] = rt.memory().load8(address) | bits;
    rt.memory().store8(address, static_cast<std::uint8_t>(ctx.gpr[2]));
}
// The same on a word (`lw / ori / sw`).
void set_word_bits(Runtime &rt, AllegrexContext &ctx, u32 address, u32 bits) {
    ctx.gpr[2] = word(rt, address) | bits;
    put(rt, address, ctx.gpr[2]);
}

// 0x0892AB78 (a0 = the object, a1 = a selector, a2 = a flag): the object's setter switch. With a2 clear or a selector over 0x2C
// nothing runs (v0 is the caller's). The 45-entry jump table at 0x08C8A8E0 picks the setter (the table was read from the ELF):
// 0, 10, 15..22 and 35 do nothing; 1 / 2 add 2 / -2 to the halfword at +4 (the byte +1 is cleared and bit 0 of the byte +0 too;
// v0 = the 32-bit sum); 3, 5, 6, 7 set the halfword at +8 / +0xA / +0xE / +0xC (to 1; case 7 ORs 1) and clear bits of the byte +0
// (v0 = the new byte, except case 7 whose v0 is the new halfword); 4, 11, 12, 13 OR 1 / 2 / 4 / 8 into the byte at +7; 8 / 9 add 1 / -1
// to the byte at +2 (v0 = the 32-bit sum); the others OR a bit into a word: +0x28 (14: 2, 28: 1, 29: 0x10, 30: 0x20, 31: 4, 32: 8),
// +0x24 (33: 2, 34: 1, 23: 0x40, 24: 0x10, 25: 0x20, 26: 0x80, 27: 0x100), +0x20 (36: 0x80), +0x38 (37..44: 1 << (selector - 0x25)).

// ins: replaces `size` bits of `target` at `position` with the low bits of `value`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
    return (target & ~mask) | ((value << position) & mask);
}

// 0x088AA774 (a0 = object, a1 = a position vector, f12..f15 = four scale values): rebuilds the object's render block from the
// data record at word[word[a0 + 0x4C] + 0x14] (v0 = 0 when either is null). The 0x280-byte block at object + 0x5C is cleared; then,
// with s4 = object + 0xDC (the original addresses the rest of the block from it), the (+0, signed byte) points of the record are
// written at s4 + 0x10 * i relative to the position (w = 1), the point count and the row counts are packed into the bit field
// at s4 + 0x1FC (count at bits 0, 4, 8; the (+1) row count at 12 and 16; the (+2) pair count at 20 and 25), the rows (record + 0x184
// + 0x10 * i; the fourth float plus 0x08BAE7C8's answer) go to s4 + 0xE0 + 0x10 * i, the byte pairs (+0x244) to s4 + 0x1C0, the two
// 4-float vectors to s4 + 0x1A0 / 0x1B0 for 0x08BAE824, and the object's defaults follow (0x80..0x88 from the position, 0xB4, 0xBC,
// 0x8C, 0xA0 = 1 / f15, 1 / f12, 1 / f13, 1 / f14; 0xC0 / 0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC = 1). v0 = 1.

// 0x089006DC / 0x08900A38 (a0 = the object; the two functions are the same code): constructor. Three vtable words go to +0, +4, +8,
// then the member constructors run one after another on this + offset (each field is defaulted where the asm stores, usually in
// the delay slot of the next call, i.e. before it), including 0x08BA1BA8(this + 0x10) after the +0x28 default, and the body ends in
// a tail call to 0x089000CC with a0 = the object and v0 = the last call's result.
void construct_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float thousand = std::bit_cast<float>(0x447A0000u);
    {
        SavedRegisters saved(ctx);
        SavedFloats floats(ctx);
        GuestFrame frame(ctx, 0x50u);
        ctx.gpr[16] = object;
        ctx.gpr[17] = object + 0xCu;
        ctx.gpr[18] = object + 0x10u;
        ctx.fpr[20] = half;
        ctx.fpr[21] = one;
        ctx.fpr[22] = thousand;
        ctx.fpr[23] = hundred;
    put(rt, object, 0x08CC5408u);
    put(rt, object + 4u, 0x08CC5438u);
    put(rt, object + 8u, 0x08CC5454u);

    call_one(rt, ctx, 0x08BA0210u, object + 0xCu);
    call_one(rt, ctx, 0x08BA0140u, object + 0xCu);
    call_one(rt, ctx, 0x08BA1C34u, object + 0xCu);
    call_one(rt, ctx, 0x08BA2360u, object + 0x10u);
    put_float(rt, object + 0x10u, one);
    call_one(rt, ctx, 0x08BA22D4u, object + 0x14u);
    put_float(rt, object + 0x14u, std::bit_cast<float>(0x3F666666u));  // 0.9
    call_one(rt, ctx, 0x08BA21E4u, object + 0x18u);
    put_float(rt, object + 0x18u, thousand);
    call_one(rt, ctx, 0x08BA20F4u, object + 0x1Cu);
    put_float(rt, object + 0x1Cu, one);
    call_one(rt, ctx, 0x08BA2004u, object + 0x20u);
    put(rt, object + 0x20u, 0u);
    call_one(rt, ctx, 0x08BA1F14u, object + 0x24u);
    put_float(rt, object + 0x24u, std::bit_cast<float>(0x43480000u));  // 200.0
    call_one(rt, ctx, 0x08BA1E24u, object + 0x28u);
    put(rt, object + 0x28u, 0u);
    call_one(rt, ctx, 0x08BA1BA8u, object + 0x10u);
    call_one(rt, ctx, 0x08BA1704u, object + 0x2Cu);
    call_one(rt, ctx, 0x08BA1678u, object + 0x3Cu);
    put_float(rt, object + 0x3Cu, hundred);
    call_one(rt, ctx, 0x08BA1588u, object + 0x40u);
    put_float(rt, object + 0x40u, thousand);
    call_one(rt, ctx, 0x08BA1498u, object + 0x44u);
    put(rt, object + 0x44u, 0u);
    call_one(rt, ctx, 0x08BA1AB8u, object + 0x2Cu);
    call_one(rt, ctx, 0x08BA3718u, object + 0x48u);
    call_one(rt, ctx, 0x08B9FE44u, object + 0x3E8u);
    call_one(rt, ctx, 0x08BA1964u, object + 0x3E8u);
    call_one(rt, ctx, 0x08BC624Cu, object + 0x3F8u);
    const u32 quaternion = object + 0x3F8u;
    put_float(rt, quaternion, one);
    put_float(rt, quaternion + 4u, one);
    put_float(rt, quaternion + 8u, one);
    put_float(rt, quaternion + 0xCu, half);
    call_one(rt, ctx, 0x08BCC9C8u, object + 0x3F8u);
    call_one(rt, ctx, 0x08BCBD68u, object + 0x408u);
    call_one(rt, ctx, 0x08BCBCDCu, object + 0x40Cu);
    call_one(rt, ctx, 0x08BCBBECu, object + 0x410u);
    call_one(rt, ctx, 0x08BCBAFCu, object + 0x414u);
    call_one(rt, ctx, 0x08BCBA0Cu, object + 0x418u);
    call_one(rt, ctx, 0x08BCB91Cu, object + 0x41Cu);
    call_one(rt, ctx, 0x08BCB82Cu, object + 0x420u);
    call_one(rt, ctx, 0x08BCB73Cu, object + 0x424u);
    call_one(rt, ctx, 0x08BCB64Cu, object + 0x428u);
    call_one(rt, ctx, 0x08BCB55Cu, object + 0x42Cu);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);  // 0.1
    put_float(rt, object + 0x42Cu, tenth);
    put_float(rt, object + 0x414u, tenth);
    put_float(rt, object + 0x41Cu, tenth);
    put_float(rt, object + 0x424u, tenth);
    put_float(rt, object + 0x428u, half);
    put_float(rt, object + 0x408u, one);
    put_float(rt, object + 0x40Cu, half);
    put_float(rt, object + 0x410u, half);
    put_float(rt, object + 0x418u, half);
    put_float(rt, object + 0x420u, half);
    call_one(rt, ctx, 0x08BCC93Cu, object + 0x408u);
    call_one(rt, ctx, 0x08BC5B70u, object + 0x430u);
    call_one(rt, ctx, 0x08BC5C54u, object + 0x440u);
    const u32 vector = object + 0x430u;
    put(rt, vector, 0u);
    put_float(rt, vector + 0xCu, one);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put_float(rt, object + 0x440u, one);
    call_one(rt, ctx, 0x08BCC84Cu, object + 0x430u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x444u);
    call_one(rt, ctx, 0x08BCC75Cu, object + 0x444u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x454u);
    call_one(rt, ctx, 0x08BCC66Cu, object + 0x454u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x464u);
    call_one(rt, ctx, 0x08BCC57Cu, object + 0x464u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x474u);
    call_one(rt, ctx, 0x08BCC48Cu, object + 0x474u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x484u);
    call_one(rt, ctx, 0x08BCC39Cu, object + 0x484u);
    call_one(rt, ctx, 0x08BBA094u, object + 0x494u);
    call_one(rt, ctx, 0x08BCC2ACu, object + 0x494u);
    call_one(rt, ctx, 0x08BBA1DCu, object + 0x4A4u);
    call_one(rt, ctx, 0x08BCC1BCu, object + 0x4A4u);
    call_one(rt, ctx, 0x08BC52E0u, object + 0x4A8u);
    put_float(rt, object + 0x4A8u, hundred);
    call_one(rt, ctx, 0x08BC53B0u, object + 0x4ACu);
    put_float(rt, object + 0x4ACu, thousand);
    call_one(rt, ctx, 0x08BC5480u, object + 0x4B0u);
    put(rt, object + 0x4B0u, 0u);
    call_one(rt, ctx, 0x08BC5550u, object + 0x4B4u);
    rt.memory().store8(object + 0x4B4u, 0u);
    call_one(rt, ctx, 0x08BCC0CCu, object + 0x4A8u);
    }
    tail_call(ctx, 0x089000CCu, {object});
}

// 0x0885FAA4 (a0 = this, a1 = an index, a2 = an argument): the record this + index * 0x50 + 0x4120 is taken,
// 0x088A79AC(sp, 0) fills a record and two of the three 0x30-byte locals at sp + 0x40 are built (0x08897B8C);
// 0x08866510(record + 0x44, record + 0x48, &local, sp, sp + 0x40) answers the byte at sp + 0x11 that, when set, runs
// 0x0885F938(this, index, sp + 0x40, 0x088DCD28(this + 0x5AC, index), (a2 == -1 ? record + 0x24 : -1), record + 0x1B,
// record + 0x18); when a2 is -1 the object 0x088F8CC0(this + 0x5B4, index, record + 0x24) gets its +0x10(0) and +0x1C(0)
// virtuals and its byte +0xB cleared; the record's byte +0x19 becomes 1, 0x088F8A84(this + 0x5B4, index, record + 0x24)
// runs and both locals are released (0x088978B4 at sp + 0x70, then sp + 0x40). v0 = 1 when the byte was set, else 0.

// 0x08865FF4 (a0 = this): nothing when this's word +8 or its byte +0x18 is clear; with the byte +0x19 set,
// 0x0892BB10() answers a state whose words +0x20 and +0x28 are taken, and bit 7 of (the state's +0x20 except this's
// +0x1C) selects whether 0x088DE9CC(this's word +8) and 0x088D9CCC answer a positive flag (else the byte +0x24); without
// it the same two calls answer that flag and this's +0x1C/+0x20 are cleared. The flag then runs 0x088DA0BC(this's word +8)
// and, when that answers non-zero, 0x08865F7C(this, the other flag) or 0x088D7744(this's word +8, flag) and, when this's
// word +0x10 is set, 0x088936A4(word, &record of the flag and the 0x088DE9CC answer).

// 0x088726B8 (a0 = this, a1 = a position, a2 = three floats, f12 = an angle that is negated first): a 4x4 matrix at sp
// (a translation of the negated angle at +8, ones on its diagonal) is built with 0x08B4E648(matrix, a1) and a second at
// sp + 0x60 (ones on its diagonal, the three floats in its last column) with 0x08B4E9D4(matrix, &second); the three
// rotations 0x08B4F3B0(matrix, a2 + 4), 0x08B4F2E4(matrix, a2), 0x08B4F47C(matrix, a2 + 8) and
// 0x08B4A774(&first, matrix, &first) compose them, then the same rotations and 0x08B4A774(&second, matrix, &second) do it
// again; 0x08AF43B4(this + 0xC, a1), 0x08AF43D0(this + 0xC, &first) and 0x08AF43EC(this + 0xC, &second) finish.

// 0x088CD2FC (a0 = object, a1 = index): builds the normal/tangent frame of element `index` (stride 40 at +0x30) from its own
// floats and the next element's (index+1, or index-35 when that reaches 0x24), normalises both, and writes three vectors at
// +0x640, +0x64C and +0x658 of the 36-byte slot. Index 0x46 takes the other operand order. v0 = object + index * 40.

// func_088A48C8(self = a0): the destructor that follows func_088A3750: the vtable words 0x08CC29A8 (self), 0x08CC2C30 /
// 0x08CC2C4C (self + 0x318 / +0x31C) and func_088A8420(self + 0x318), the blocks at +0x338 (func_08BAE078(+0x338,
// +0x33C, frame +1), then func_08B35254) and +0x32C (func_08BAC238(+0x32C, +0x330, frame), then func_08B35254), the vtable
// words 0x08CC2A98 / 0x08CC2AB0, the object at self + 0x274 through its first virtual (and cleared), 0x08CC2CB8 /
// 0x08CC2DDC at self + 0x20, four objects ending at self + 0x158 (steps of 0xC, first virtual, self's address) and four
// ending at self + 0x118 (steps of 0x1C), 0x08CBF428 / 0x08CC16A0 at self + 0x20, 0x08CC2AD8 at self + 0x10,
// func_088A7548(self + 8), 0x08CC2AE8 at self and func_08B64654(self). v0 = its result.
} // namespace
} // namespace new_batch_main_110
} // namespace gt::game

#define NEW110(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_110::name, gt::ReturnKind::kind)
NEW110(0x08890068u, func_08890068, Word);

// ===== merged from draft batch 114 (mergedrafts.sh) =====
// New batch main-114 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the
// differential gate (unverified: Claude runs the gates afterwards).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_114 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The intrusive reference counts of the engine's smart pointers: strong count at +4, weak count at +8 of the control block, the
// dispose virtual at vtable +8 and the destroy virtual at vtable +0xC. An `ll/sc` pair is a plain read-modify-write here and leaves v0 = 1
// (the sc result, or the `addiu v0, zero, 1` in the branch's delay slot).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}
void drop(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    u32 old = word(rt, control + 4u);
    put(rt, control + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    old = word(rt, control + 8u);
    put(rt, control + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// Replaces the control block held at `slot`: the new one is retained first, the old one dropped, then the slot is stored.
void assign_control(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 control) {
    retain(rt, ctx, control);
    const u32 old = word(rt, slot);
    drop(rt, ctx, old);
    put(rt, slot, control);
}

// 0x08863348 (a0 = object, a1, a2 = key words): when 0x089624FC(object + 0x44BC) is 0, builds the pair of smart pointers with
// 0x08963418 and stores them at +0x44BC/+0x44C0 and +0x44C4/+0x44C8 (replacing the controls held there), then drops the temporaries.

// 0x089A2C00 (a0 = phase, a1 = key): the static initialiser/finaliser of a module. Only key 0xFFFF acts: phase 1 registers the module's
// 0x14 named entries, phase 0 tail calls the finaliser 0x08B28DC4(0x08CF4950). v0 = 1 for other phases, 0xFFFF for another key,
// else the last call's result.
struct NamedEntry {
    u32 source;
    u32 name;
    u32 label;
    u32 slot;
};

// 0x088627F4 (a0 = object): when the world at object[0] + 0x3F80 passes the two checks, builds the three transforms (sp, sp+8, sp+0x10),
// then for each of the byte-swapped count of entries at the record's +0xD8 builds two 0x30-byte slots, runs 0x08862150 and destroys them;
// v0 = 0 when a check fails or an entry fails, else the result of 0x088622CC (a failed entry leaves 0).

// The engine's null check on a smart pointer dereference: 0x08A5BB7C(message) when the pointer is null (the code goes on afterwards).
void check_not_null(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// The copy loop of 0x08C23B9C: the elements of a vector of 12-byte records (begin at `list`, end at list + 4) are assigned (holder reset
// 0x08A5BAD8 on the record's +8 field) from the words of the destination array, skipping a field that already is that word. The count
// is recomputed each time: (end - begin) >> 2, times 0xAAAAAAAB (an exact division by 3).
void assign_records(Runtime &rt, AllegrexContext &ctx, u32 list, u32 begin, u32 end, u32 destination) {
    u32 offset = 0;
    u32 index = 0;
    for (;;) {
        const u32 count = (static_cast<u32>(static_cast<s32>(end - begin) >> 2)) * 0xAAAAAAABu;
        const u32 field = begin + offset + 8u;
        offset += 0xCu;
        const bool more = index < count;
        index++;
        if (!more) break;
        if (field != destination) {
            call(rt, ctx, 0x08A5BAD8u, {field, word(rt, destination)});
            end = word(rt, list + 4u);
            begin = word(rt, list);
        }
        destination += 4u;
    }
}

// 0x08C23B9C (a0 = object, a1 = target): builds a new 0x34-byte node from the object's member at +8, then copies the two record lists of
// it (at +0x24 and +0x18) into the target's arrays, and finally registers a derived 0x1C-byte holder with the target.
void func_08C23B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 owner = word(rt, self + 8u);
    check_not_null(rt, ctx, owner, 0x08CB02F0u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x34u, 4u});
    call(rt, ctx, 0x08A90D6Cu, {node, owner});
    put(rt, frame.at(0xC), node);
    call(rt, ctx, 0x08A90470u, {frame.at(0x1C), frame.at(0xC)});
    u32 holder = word(rt, frame.at(0x1C));
    check_not_null(rt, ctx, holder, 0x08CB02F0u);
    u32 list = holder + 0x24u;
    u32 destination = call(rt, ctx, 0x08A6159Cu, {target, (static_cast<u32>(static_cast<s32>(word(rt, list + 4u) - word(rt, holder + 0x24u)) >> 2)) * 0xAAAAAAABu});
    assign_records(rt, ctx, list, word(rt, holder + 0x24u), word(rt, list + 4u), destination);
    holder = word(rt, frame.at(0x1C));
    check_not_null(rt, ctx, holder, 0x08CB02F0u);
    list = holder + 0x18u;
    destination = call(rt, ctx, 0x08A6159Cu, {target, (static_cast<u32>(static_cast<s32>(word(rt, list + 4u) - word(rt, holder + 0x18u)) >> 2)) * 0xAAAAAAABu});
    assign_records(rt, ctx, list, word(rt, holder + 0x18u), word(rt, list + 4u), destination);
    const u32 total = call(rt, ctx, 0x08A61624u, {target});
    holder = word(rt, frame.at(0x1C));
    check_not_null(rt, ctx, holder, 0x08CB02F0u);
    call(rt, ctx, 0x08A90BF4u, {holder, total});
    call(rt, ctx, 0x08A6972Cu, {frame.at(0x14), 0x08CF6FE8u});
    call(rt, ctx, 0x08A76AA0u, {frame.at(0x10)});
    call(rt, ctx, 0x08A6972Cu, {frame.at(0), frame.at(0x14)});
    call(rt, ctx, 0x08A74A4Cu, {frame.at(4), frame.at(0), frame.at(0x1C)});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x08A80550u, {object, frame.at(0x10), frame.at(4)});
    put(rt, frame.at(8), object);
    call(rt, ctx, 0x08A76AB4u, {frame.at(0x18), frame.at(8)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0)});
    call(rt, ctx, 0x08A61584u, {target, frame.at(0x18)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0x14)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1C)});
}

// 0x0888C2B8 (a0 = object, a1 = key): copies the placement entries of the list at +0x10 to the object at +4, resets the mode at +0x1C,
// then sets up the per-slot state; v0 = the result of the last call (0x088936A4).
void func_0888C2B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0xD0u);
    const u32 count = call(rt, ctx, 0x08893D14u, {word(rt, self + 0x10u)});
    for (u32 index = 0; static_cast<s32>(count) > 0 && index != count;) {
        const u32 entry = call(rt, ctx, 0x08893D38u, {word(rt, self + 0x10u), index});
        index++;
        put(rt, frame.at(0), 0u);
        put(rt, frame.at(4), 0u);
        put(rt, frame.at(8), 0u);
        put(rt, frame.at(0), word(rt, entry));
        put(rt, frame.at(4), word(rt, entry + 4u));
        put(rt, frame.at(8), word(rt, entry + 8u));
        const u32 handle = call(rt, ctx, 0x08893B80u, {word(rt, self + 0x10u), static_cast<u32>(signed_byte(rt, entry + 0xCu))});
        const u32 slot = call(rt, ctx, 0x088DAF90u, {word(rt, self + 4u), handle});
        if (static_cast<s32>(slot) >= 0) call(rt, ctx, 0x088E0984u, {word(rt, self + 4u), slot, frame.at(0), entry + 0x10u, 0u, 0u});
    }
    const u32 mode = word(rt, self + 0x1Cu);
    if (mode == 2u) {
        call(rt, ctx, 0x088928F4u, {word(rt, self + 0x14u)});
    } else if (mode == 1u) {
        call(rt, ctx, 0x08892084u, {word(rt, self + 0x14u)});
    }
    if (call(rt, ctx, 0x088D4DB8u, {key}) != 0u) {
        const u32 owner = word(rt, self + 4u);
        rt.memory().store8(word(rt, owner + 0x618u), 1u);
        call(rt, ctx, 0x088D5A04u, {word(rt, self + 4u) + 4u, 0u});
        call(rt, ctx, 0x088D5AB8u, {word(rt, self + 4u) + 4u, 1u});
    }
    const u32 total = call(rt, ctx, 0x088D9F80u, {word(rt, self + 4u)});
    u32 index = 0;
    const u32 extra = word(rt, self + 0x34u);
    if (extra != 0u) {
        rt.memory().store8(extra + 0x1C34u, 1u);
        const u32 target = word(rt, self + 0x34u);
        const u32 half = call(rt, ctx, 0x088DA160u, {word(rt, self + 4u)});
        rt.memory().store16(target + 0x1C32u, static_cast<std::uint16_t>(half));
        if (static_cast<s32>(total) > 0) {
            for (index = 0; index != total;) {
                const u32 result = call(rt, ctx, 0x088D62FCu, {key});
                if (result != 0u) {
                    rt.memory().store16(word(rt, self + 0x34u) + index * 2u + 0x1558u, 0u);
                } else {
                    const u32 value = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), index});
                    rt.memory().store16(word(rt, self + 0x34u) + index * 2u + 0x1558u, static_cast<std::uint16_t>(value));
                }
                index++;
            }
        }
        index = 0;
    }
    if (static_cast<s32>(total) > 0) {
        for (index = 0; index != total; ++index) {
            u32 state = call(rt, ctx, 0x088D6358u, {key});
            if (state == 2u) {
                if (call(rt, ctx, 0x088D62FCu, {key}) == 1u) {
                    state = call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), index}) != 0u ? 2u : 1u;
                } else {
                    state = 2u;
                }
            }
            const u32 locked = call(rt, ctx, 0x088D4DB8u, {key});
            const u32 owner = word(rt, self + 4u);
            if (locked != 0u) state = 0xCu;
            call(rt, ctx, 0x088D31B0u, {word(rt, owner + 0x620u), index, state});
            call(rt, ctx, 0x088D3020u, {word(rt, word(rt, self + 4u) + 0x620u), index, state});
        }
    }
    call(rt, ctx, 0x089178D0u, {word(rt, self + 8u)});
    put(rt, frame.at(0x10), 4u);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0x10)});
}

} // namespace
} // namespace new_batch_main_114
} // namespace gt::game

#define NEW114(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_114::name, gt::ReturnKind::kind)
NEW114(0x08C23B9Cu, func_08C23B9C, Word);
NEW114(0x0888C2B8u, func_0888C2B8, Word);
