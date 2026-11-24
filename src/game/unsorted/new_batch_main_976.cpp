// Main-session batch 976: functions re-drafted from their disassembly (some from the older batch-22 drafts, fixed where
// the asm disagreed with them). Structured C from tools.disasm, hand-written, no recompiler output.
// Delay slots are read as "before the branch / call". v0 ends as the asm leaves it on every exit path, the s-registers
// are put back as the original's epilogue does, and every register a callee reads is passed.
// Skipped on purpose: 0x08B754C4 and 0x08B75B04 (they restore ra from a saved slot and resume elsewhere: longjmp-shaped).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_976 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0, v1 and a1 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
         std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }

// The high word of a 64-bit argument: the asm's `sra <reg>, <value>, 31`.
u32 sign_word(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); }

// `(value + signbit) >> 1`, the asm's signed halving (rounds toward zero).
s32 halve(s32 value) { return (value + (value < 0 ? 1 : 0)) >> 1; }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// The counted block a `word + 8` record carries: the block at `pointer` (its base is pointer - 0xC) is skipped when it is
// the shared empty block 0x08D74FD0 (and v0 keeps that constant, as the compare leaves it), or when
// 0x08B60804(pointer - 4, -1) answers a positive count; otherwise 0x08B8542C(base, marker) frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;
        return;
    }
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}

// The 0x40-byte identity 0x0891B64C writes at sp + 0x80: ones at +0, +0x14, +0x28, +0x3C and zeros at the other slots below
// +0x30 (the translation column is the caller's).
void put_identity_matrix(Runtime &rt, u32 address) {
    put_float(rt, address, 1.0f);
    put_float(rt, address + 0x14u, 1.0f);
    put_float(rt, address + 0x28u, 1.0f);
    put_float(rt, address + 0x3Cu, 1.0f);
    put(rt, address + 0x10u, 0u);
    put(rt, address + 0x20u, 0u);
    put(rt, address + 4u, 0u);
    put(rt, address + 0x24u, 0u);
    put(rt, address + 8u, 0u);
    put(rt, address + 0x18u, 0u);
    put(rt, address + 0xCu, 0u);
    put(rt, address + 0x1Cu, 0u);
    put(rt, address + 0x2Cu, 0u);
}

// 0x0884EFAC (a0 = a destination object, a1 = passed on, a2 = a count, a3 = an object): 0x0884D660(&local, a1) answers an
// object (0x08A5BB7C reports 0x08C9D198 when missing) that 0x0884D3D8 answers a record for, the local being released; with a
// positive count the object's +0xC virtual fills a local whose 8 bytes are copied (0x08B7C830) to
// 0x08896FB0(record) + 0x80 and released; otherwise 0x08B85EB8(&second, 0x08896FB0(record) + 0x80, &marker) and
// 0x08A6D2D4(&third, &second) build a value the destination takes (0x08A5BAD8), and both locals are released.

// 0x0885FAA4 (a0 = this, a1 = an index, a2 = an argument): the record this + index * 0x50 + 0x4120 is taken,
// 0x088A79AC(sp, 0) fills a record and two of the three 0x30-byte locals at sp + 0x40 are built (0x08897B8C);
// 0x08866510(record + 0x44, record + 0x48, &local, sp, sp + 0x40) answers the byte at sp + 0x11 that, when set, runs
// 0x0885F938(this, index, sp + 0x40, 0x088DCD28(this + 0x5AC, index), (a2 == -1 ? record + 0x24 : -1), record + 0x1B,
// record + 0x18); when a2 is -1 the object 0x088F8CC0(this + 0x5B4, index, record + 0x24) gets its +0x10(0) and +0x1C(0)
// virtuals and its byte +0xB cleared; the record's byte +0x19 becomes 1, 0x088F8A84(this + 0x5B4, index, record + 0x24)
// runs and the other local is released. v0 = 1 when the byte was set, else 0.

// 0x08891F04 (a0 = this): nothing when its word 0 is clear (v0 = 0); 0x088F8BAC(word + 0x94, 0, 0) and
// 0x0888F53C(this + 8, this's two words) answer a count, and 0x0888FBF8(this + 8, the six words +0x8C..+0x9C, count, -1
// when this's byte +0x10 is clear else 0) runs; a buffer of ((count * 4) + 0x1E) with the low four bits cleared is taken
// from the stack and filled by 0x088F8BAC(word + 0x94, buffer, count), then for every entry 0x08890C5C(this + 8, index),
// 0x08890B20(this + 8, index) and 0x08896040(entry, answer, answer) run; the object at word +0x94 gets its virtual +0x1C,
// this's byte +0xA0 becomes 1 and 0x088910B8(this + 0x14) runs. v0 = 1 (0 when there was nothing to do).

// 0x088E5E60 (a0 = this, a1 and a2 = two words, a3 = a pointer to five words that may be null): nothing when this's first
// word's +0x534 word is 1 (v0 = 0); 0x08B344E0(word + 0xEC) locks, the object's virtual +0x50(word + 0x548) and
// +0x50(-1) answer two records that must agree on their words +0x28 and +0x2C (else the second is dropped), the lock is
// released, and a zero record answers 0. Otherwise the +0xC4 locks (this's word 0's and, when set, its word +4's) are taken,
// 0x088ED374(this's word, 1) answers a record {a1, a2, byte +8 = 1, byte +9 = 0} that also takes a3's five words with its
// byte +9 set to 1, the locks are released and v0 = 1 (or 0 when the record is missing).

// 0x088E6E14 (a0 = this, a1 = a value): 0x088E6D90(this, -1) answers a 64-bit pair that 0x088EF438(this's word 0's word
// +0xAC, 0x50, pair) takes; then 0x088EF430(command, 3, 0x08B09974(0x08B0979C())), 0x088EF438(command, 0x18,
// 0x08B08A88, 0), 0x088EF438(command, 5, 0x08B08A70, high), 0x088EF438(command, 6, this's +0x550, high),
// 0x088EF438(command, 4, (this's +0x548 == -1 or == +0x54C) ? 1 : 0, 0), 0x088EF438(command, 1, this's +0x548, high),
// 0x088EF430(command, 0x2E, 0x08B08AA0), 0x088EF438(command, 2, this's +0x54C, high) and 0x088EF438(command, 0x17, a1,
// high) run, and 0x088EF440(command) finishes (a tail call).

// 0x0891B64C (a0 = a 3-float output, a1 = an object whose word +8's +0x61C is a matrix, a2 = three floats): 0x088D390C(matrix,
// sp, sp + 0xC, 6, a2 + 4) fills three floats and three angles; 0x08B4E648(&matrix) starts it, the three floats go into its
// translation column and an identity with the three angles (0x08B4E9D4, 0x08B4F3B0, 0x08B4F2E4, 0x08B4F47C) composes it; a
// second identity with a2's first float as its translation goes through 0x08B4E9D4 again and 0x08B4A774(&result, &matrix,
// &origin) answers the output. v0 = the output.

// 0x08A75738 (a0 = this, a1 = a holder whose word 0's word +4 is an object, a2 = a name, a3 = an argument):
// 0x08A98220(this, holder, name, argument) runs and this's vtable word becomes 0x08CD3AE8; 0x08A7F8E8(&local, name, 0,
// 0x08CB0D94) then 0x08B88F44(&second, &local) and 0x08BEED1C(&second, 0x08CB0D94, 2) run, the same for the object (with its
// 0x08B35F60 size) into a third local that 0x08A69654(this + 0x14, &third) takes, the three locals' blocks are released
// (markers sp + 2, sp + 1, sp) and 0x08A76ABC(this + 0x18, argument) finishes.
void func_08A75738(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 name = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    SavedRegisters saved(ctx);
    ctx.gpr[21] = argument;      // s5
    ctx.gpr[20] = self;          // s4
    ctx.gpr[19] = holder;        // s3
    ctx.gpr[17] = frame.at(4u);  // s1
    ctx.gpr[16] = name;          // s0
    call(rt, ctx, 0x08A98220u, {self, holder, name, argument});
    put(rt, self, 0x08CD3AE8u);
    call(rt, ctx, 0x08A7F8E8u, {frame.at(4u), name, 0u, 0x08CB0D94u});
    call(rt, ctx, 0x08B88F44u, {frame.at(8u), frame.at(4u)});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(8u), 0x08CB0D94u, 2u});
    const u32 object = word(rt, word(rt, holder) + 4u);
    ctx.gpr[18] = object;
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), frame.at(8u)});
    const u32 size = call(rt, ctx, 0x08B35F60u, {object});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(0xCu), object, size});
    call(rt, ctx, 0x08A69654u, {self + 0x14u, frame.at(0xCu)});
    release_counted(rt, ctx, word(rt, frame.at(0xCu)), frame.at(2u));
    release_counted(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    release_counted(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    call(rt, ctx, 0x08A76ABCu, {self + 0x18u, argument});
}

// 0x08A9C1C0 (a0 = a destination object, a1 = a source object, a2 and a3 = pointers to two objects, t0, t1 and t2 =
// three arguments): 0x08A76AA0(a0) runs first; with the object at (a2's object) + 0x30 holding a non-empty list (+0x1C to
// +0x20, 4-byte entries), the object at a3 is checked (0x08A7BDBC) and, when that answers 0, gets
// 0x08A7BE18(object, a1 + 0x34); 0x08A90BF4(object at a2, object at a3) runs, 0x08A62AB8(&local) answers a block that
// 0x08A64008(&record, block, a2, t0, t1, t2) takes, the destination is assigned the record (0x08A5BAD8) and both the record
// and the local are released. v0 = the destination.
void func_08A9C1C0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x40u);
    const u32 destination = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const u32 fifth = ctx.gpr[8];
    const u32 sixth = ctx.gpr[9];
    const u32 seventh = ctx.gpr[10];
    SavedRegisters saved(ctx);
    ctx.gpr[19] = destination;  // s3
    ctx.gpr[20] = second;       // s4
    ctx.gpr[17] = third;        // s1
    ctx.gpr[18] = fourth;       // s2
    ctx.gpr[21] = fifth;        // s5
    ctx.gpr[22] = sixth;        // s6
    ctx.gpr[23] = seventh;      // s7
    call(rt, ctx, 0x08A76AA0u, {destination});
    if (word(rt, third) == 0u) {
        ctx.gpr[2] = destination;
        return;
    }
    const u32 holder = word(rt, word(rt, third) + 0x30u);  // s0
    ctx.gpr[16] = holder;
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2580u});
    if ((word(rt, holder + 0x20u) - word(rt, holder + 0x1Cu)) >> 2 == 0u) {
        ctx.gpr[2] = destination;
        return;
    }
    const u32 object = word(rt, fourth);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    if (call(rt, ctx, 0x08A7BDBCu, {object}) == 0u) {
        const u32 other = word(rt, fourth);
        ctx.gpr[16] = other;
        if (other == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
        call(rt, ctx, 0x08A7BE18u, {other, word(rt, second + 0x34u)});
    }
    const u32 first_object = word(rt, third);
    ctx.gpr[16] = first_object;
    if (first_object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2588u});
    call(rt, ctx, 0x08A90BF4u, {first_object, word(rt, fourth)});
    call(rt, ctx, 0x08A62AB8u, {frame.at(4u)});
    const u32 block = word(rt, frame.at(4u));
    ctx.gpr[16] = block;
    if (block == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2590u});
    call(rt, ctx, 0x08A64008u, {frame.at(0u), block, third, fifth, sixth, seventh});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    ctx.gpr[2] = destination;
}

// 0x08ABF410 (a0 = this): the destructor 0x08ABEF54 also runs (vtable word 0x08CD6390 stored, 0x08ABF6C0(this + 0x144) and
// 0x08B28DC4(this + 0x11C), then the 16 slots this + 0x110 / +0x114 / +0x118, 0x10 bytes apart downwards: the +0x110 word is
// cleared for every slot, and the slots whose +0x118 word is set have their 0x20-byte elements at +0x114 (count in its word
// -4) released through their first virtual from the last down, the array block and the +0x118 block freed (0x08B61FC0) and
// both words cleared; the vtable word 0x08CD63D8 is stored last and stays in v0), then 0x08B64654(this) frees the object
// itself (a tail call).
void func_08ABF410(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    put(rt, self, 0x08CD6390u);
    call(rt, ctx, 0x08ABF6C0u, {self + 0x144u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x11Cu});
    if (self + 0x1Cu != 0u && self + 0x1Cu != self + 0x11Cu) {
        for (u32 index = 0u; index != 16u; ++index) {
            const u32 third = self + 0x110u - index * 0x10u;
            const u32 second = self + 0x114u - index * 0x10u;
            const u32 first = self + 0x118u - index * 0x10u;
            put(rt, third, 0u);  // the branch's delay slot: cleared whether the slot is used or not
            if (word(rt, first) == 0u) continue;
            const u32 elements = word(rt, second);
            if (elements != 0u) {
                const u32 end = elements + (word(rt, elements - 4u) << 5);
                if (elements != end) {
                    u32 element = end - 0x20u;
                    do {
                        call_indirect(rt, ctx, word(rt, word(rt, element)), {element});
                        element -= 0x20u;
                    } while (word(rt, second) != element + 0x20u);
                }
                call(rt, ctx, 0x08B61FC0u, {elements - 4u});
            }
            if (word(rt, first) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, first)});
            put(rt, second, 0u);
            put(rt, first, 0u);
        }
    }
    put(rt, self, 0x08CD63D8u);
    ctx.gpr[2] = 0x08CD63D8u;
    tail_call(ctx, 0x08B64654u, {self});
}

// 0x08AF1C40 (a0 = a pool whose +0x298 word counts entries of 0x14 bytes from +0x10, a1 = the owner, a2 = a mask): for every
// entry whose word +0x10 meets the mask with a bit, the entry's word +8 names a list record that receives a new (or pooled)
// 0x88-byte node: the node is allocated (0x08B35DA0) when the pool's +0xC list is empty or when the pool's +0x10 node is the
// last one (its +0x80 back link), the owner goes to the node's +4, the pool's +0xC/+0x10 pointers and +0x14 count are
// adjusted (the +0xC list wraps when its +0x10 node points back to it), the node is appended to the record's list (its +4
// first node, its +8 last node whose word 0 chains on, its +0xC count), and the pool's chosen node (this + 0xC when they are
// equal, else its +0x80 back link + 0x78) is written to the list node's word +0. v0 = the last count written, else the
// caller's.
void func_08AF1C40(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 mask = ctx.gpr[6];
    SavedRegisters saved(ctx);
    u32 result = ctx.gpr[2];
    if (mask == 0u) return;
    const s32 count = static_cast<s32>(word(rt, self + 0x298u));
    if (count <= 0) return;
    const u32 first_slot = self + 0xCu;  // s1
    u32 entry = self + 0x10u;            // s3
    for (s32 index = 0; index != count; ++index) {
        if ((mask & word(rt, entry + 0x10u)) == 0u) {
            entry += 0x14u;
            continue;
        }
        const u32 list = word(rt, entry + 8u);  // s6
        const u32 head = word(rt, first_slot);  // s0
        if (head == 0u) {
            const u32 node = call(rt, ctx, 0x08B35DA0u, {0x88u});
            put(rt, self + 0x10u, node);
            put(rt, first_slot, node);
            put(rt, self + 4u, node);
            put(rt, self + 8u, node);
            put(rt, node + 0x80u, 0u);
            put(rt, node + 0x84u, 0u);
        } else if (word(rt, self + 0x10u) == head + 0x80u) {
            const u32 node = call(rt, ctx, 0x08B35DA0u, {0x88u});
            put(rt, node + 0x84u, 0u);
            put(rt, head + 0x84u, node);
            put(rt, first_slot, node);
            put(rt, node + 0x80u, head);
            put(rt, self + 0x10u, node);
        }
        const u32 tail = word(rt, self + 0x10u);
        if (tail != 0u) put(rt, tail + 4u, owner);
        const u32 cursor = word(rt, self + 0x10u);
        const u32 before = word(rt, first_slot);
        const u32 next = cursor + 8u;
        put(rt, self + 0x10u, next);  // the compare's delay slot: written whether it wraps or not
        if (next == before + 0x80u) {
            const u32 following = word(rt, before + 0x84u);
            if (following != 0u) {
                put(rt, self + 0x10u, following);
                put(rt, first_slot, following);
            }
        }
        const u32 counter = word(rt, self + 0x14u) + 1u;
        put(rt, self + 0x14u, counter);
        const u32 after = word(rt, self + 0x10u);
        const u32 before_again = word(rt, first_slot);
        const u32 slot = before_again != after ? after - 8u : word(rt, after + 0x80u) + 0x78u;
        const u32 link = list + 4u;
        const u32 last = word(rt, link + 4u);
        put(rt, link + 4u, slot);
        if (last != 0u) put(rt, last, slot);
        else put(rt, link, slot);
        put(rt, slot, 0u);
        const u32 total = word(rt, link + 8u) + 1u;
        put(rt, link + 8u, total);
        result = total;
        entry += 0x14u;
    }
    ctx.gpr[2] = result;
}

// 0x08B8B630 (a0 = the base of an array of 0x18-byte records, a1 = the record count, a2 = a limit, a3 = the record to
// insert): when the limit is below the count the position is found by binary search — s3 = (count - 1) / 2 first, then
// (s3 - 1) / 2 while the limit stays below s3: 0x08B8A72C compares the searched record's key (its words +8/+0xC) with the
// new record's, and a non-zero answer moves the searched record down to slot s0 (the record's two leading words stored,
// its tail by 0x08B8AD88 when the slots differ), s0 becoming s3; a zero answer picks that slot instead. The new record's two
// leading words then go to the slot, and when its tail address differs from the record's own the rest is copied by
// 0x08B8AD88 (a tail call). Otherwise the record is appended at slot count. v0 = the record's first word.

// 0x08BF9C34 (a0..a3 = two half-open ranges of 8-byte records, t0 = one past the output's end): merges the ranges backwards
// (the larger record of the two current ones is written first, by the key at the record's word +0x134, then by its word +4)
// and copies the rest of the unfinished range back; v0 = the lowest address written.

// 0x08C58700 (a0 = this): 0x08B5C450(&state, this + word(this's first word - 0xC) + 0x6C), 0x08B64C80(&state) and
// 0x08B5D34C(&state) answer a table whose word +0x18 holds character classes; the reader at this + word(-0xC) + 0x78 gives a
// character (its byte +8 while below its word +0xC, else its virtual +0x24). A -1 marks the end: this's +0x14 word gets
// bit 1 through 0x08C54CFC and the answer is this; otherwise the character's class byte (its low byte's index) with bit 3
// clear answers this too, and while it is set the next character is taken the same way (its position advanced) until a -1
// or a class without bit 3.

} // namespace
} // namespace new_batch_main_976
} // namespace gt::game

#define NEWMAIN976(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_976::name, gt::ReturnKind::kind)
NEWMAIN976(0x08A75738u, func_08A75738, Word);
NEWMAIN976(0x08A9C1C0u, func_08A9C1C0, Word);
NEWMAIN976(0x08ABF410u, func_08ABF410, Word);
NEWMAIN976(0x08AF1C40u, func_08AF1C40, Word);
