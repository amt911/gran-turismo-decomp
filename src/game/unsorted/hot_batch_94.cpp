// Hot batch 94: reached functions of 121-170 instructions left by batch 93 (the probe `tools.decomp_gate probe b93p`, 192 reached; batch 93 took 44, 150 remained) plus the candidates batch 93 had read and left (func_08C0E3B8, func_08C4BB10, func_08BF1768, func_08B22694). (main includes batch 93, 6,370 functions.) Before any function was read its address was searched for in src/ (main and the open PR branches: only #223, a GPU change, is open).
//
// How the functions were found: `tools.shapes --skeleton` over the 150 reached, not-done functions gives 149 clusters, all single functions except the pair batch 93 already wrote and left unregistered (args_to_vector), so this batch has no skeleton family to start from. They were read one by one with `tools.disasm`, the pending ones with the fewest FPU, jump-table and import-stub calls first; reading found four families: a vector assignment of 0x30- and 0x28-byte records (vector_assign: func_08BECF40, func_08BF4CF0, its row = shift, inverse of 3 or 5, element size, last copied offset,
// the three callees and the allocator pair), a stream parser that fills 2 or 4 floats (parse_floats: func_089765C0, func_089B31F0, a sibling of batch 93's scan_block) and the three fill-inserts batch 93 left (func_08C4BB10, func_08BF1768, func_08C0E3B8), which reuse batch 93's fill_insert_grow with a row each (copied here: the two files cannot share a helper in an anonymous namespace). The other functions are constructors (func_0897B108, func_088D671C, func_08BACF7C, func_0886CE44, func_088A4D18, func_08BD5870, func_088A0BD8), by-value struct returns (func_08B32B5C, func_088D2320, func_0881B0D8),
// string-slot natives (func_089F37AC, func_08A2982C, func_089E9F90, func_089AF6A0, func_08A18270, func_08C4DA5C), vector insertions (func_08C16984, func_08C3D298), assignments (func_08C0CECC, func_089DDA80) and similar. The role words in the comments (holder, string, vector, record, cell, queue, slot) describe the shape of the accesses; none is a name from the game.
//
// Registered (32): see the HOT94 lines at the end; written but not registered (3, each commented HOT94 line says why): func_088FE08C (its one reached call stops on `kernel isolation (LwMutex contention)`: not comparable, compared 0), func_08A1F5D4 (every case stops on the import stub sceLibFont::0xA834319D, compared 0) and func_0888C2B8 (compared once, on the options route of the coverage run, then not reached in the next runs: its sabotage was not detected, so it is not registered).
// Left (read, not written): the float-heavy and jump-table functions (func_08B71720, func_08ABE53C, func_08AEB4CC, func_088616A8 / func_08860890, func_08B8F080, func_08B0B8CC, func_088B4F3C, func_08AFFA70, func_088DC974, func_08905300, func_089230A4), the map, allocator and lock functions (func_08A7A3D4, func_08A535A4, func_08A7F5FC, func_08BB6964, func_08AACAF8, func_089C8C70, func_08A13BE0 (a worker loop)) and the script natives with several modes (func_08C23158, func_089BACAC, func_08A14D6C, func_08BD4270).
//
// Gates (fast gate, five routes uncapped): every registered function compared at least once with 0 mismatches and at least one compared case that changed memory; `tools.decomp_gate sabotage` pins 32 of 32 (func_0888C2B8 was the one that was not and is unregistered); `tools.contract_audit` finds nothing new (the two registrations of batch 90 whose callers read v1); `tools.family_members --check` reads no row of this file; `tools.literal_check` finds 0 literals missing in the 35 functions with 7 `--allow` entries
// (0x3F and 0x7F of func_089DDA80 are the widths of its `ins` / `ext` bit fields, 0xED of func_08B32B5C and func_08B22694 is the 0xE8 + 4 + 1 bytes of their unrolled value copy, 0xAAAAAAAB / 0xCCCCCCCD of func_08BECF40 / func_08BF4CF0 are `lui` / `ori` pairs on two registers, 0x3FFFFFFF of func_08C3D298 likewise); each one was checked against the asm by hand and they are on paths every compared case takes. The offsets of the big constructors follow the asm's base registers (v1 = this + 0x15C, a2 = this + 0x94 + 0x50 ...) so the tool reads them.
// The helper and template bodies, which the tool skips, were checked by hand: copy_blocks (16-byte blocks), release_cell (D_08D74FD0 = 0x08D74FD0, +4 / +0xC, the two callees), clear_vector_words (8, 4, 0xC offsets, func_08C02614 / func_08A5BC54), fill_insert_grow (limit 0xFFFFFFFF >> shift, the overflow size -(1 << shift), allocators 08B35DA0 / 08B35840(0x10, bytes) / 08A5BC20(bytes, 4)), vector_assign (the rows 4 / 0xAAAAAAAB / 0x30 / 0x2C and 3 / 0xCCCCCCCD / 0x28 / 0x24, tags sp + 0..3), parse_floats (frame 0x50 / 0x60, 0x08D74FDC, 0x7D, sp + 0x14 / 0x18 / 0x8 / 0x4) and copy_fields.
// Findings of the first gate: func_08A1F328 faulted on every case (`Guest memory access outside PSP RAM/EDRAM at 0x13990043`): the first read used a disassembly with every `lw $sN, off($sp)` hidden to skip the epilogues, and `lw $s0, 4($sp)` at 0x08A1F3E0 is a real load (the object func_08A1EC18 stored); a scan of all 35 functions for loads of callee-saved registers from sp whose offset is no save slot found no other (FINDINGS). The other 34 passed the first time.
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand). The weakest proofs: the room-left halves of func_08C4BB10, func_08BF1768, func_08C0E3B8 and func_08C3D298 (only the reallocating half ran), the copy paths of vector_assign (only empty sources ran), the halfword copy of func_088D671C's second block and the aligned third block, the early exit of func_08933C5C and the types of func_08C4DA5C other than the one that ran.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20 / $f21 are saved and restored by SavedFloat where they are used. The delay slot of a `jal` / `jalr` runs BEFORE the call,
// a `bnel` / `beql` / `bgtzl` / `blezl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths; every "the delay slot of ..." comment below names the instruction right after the branch it says. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack (spills the original makes and nothing reads, the intermediate copies through sp) is not reproduced, the harness ignores it; the frames that callees read are.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_94 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
// lwl / lwr pair at `address` + 3 / + 0: the little-endian word that starts at an unaligned address; swl / swr at + 3 / + 0 store one.
inline std::uint32_t word_unaligned(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::uint32_t>(rt.memory().load8(address)) | static_cast<std::uint32_t>(rt.memory().load8(address + 1u)) << 8 |
           static_cast<std::uint32_t>(rt.memory().load8(address + 2u)) << 16 | static_cast<std::uint32_t>(rt.memory().load8(address + 3u)) << 24;
}
inline void put_unaligned(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (unsigned i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
// A word load / store that is lw / sw at an aligned address and an lwl+lwr / swl+swr pair at another one (the same bytes either way).
inline std::uint32_t load_word(psprecomp::Runtime &rt, std::uint32_t address) { return (address & 3u) != 0u ? word_unaligned(rt, address) : word(rt, address); }
inline void store_word(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    if ((address & 3u) != 0u) put_unaligned(rt, address, value); else put(rt, address, value);
}
// The unrolled copy of `bytes` (a multiple of 16) the original makes: each block of 16 bytes is read whole (four words) and then written, word-wise when both addresses are aligned and with lwl/lwr/swl/swr otherwise (the same bytes).
inline void copy_blocks(psprecomp::Runtime &rt, std::uint32_t dest, std::uint32_t source, std::uint32_t bytes) {
    for (std::uint32_t offset = 0u; offset != bytes; offset += 16u) {
        const std::uint32_t w0 = load_word(rt, source + offset), w1 = load_word(rt, source + offset + 4u), w2 = load_word(rt, source + offset + 8u), w3 = load_word(rt, source + offset + 12u);
        store_word(rt, dest + offset, w0);
        store_word(rt, dest + offset + 4u, w1);
        store_word(rt, dest + offset + 8u, w2);
        store_word(rt, dest + offset + 12u, w3);
    }
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]) with the object as a0 and the remaining arguments after it.
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// A byte copy (the halfword / word loops of the original move the same bytes in blocks; used for frame temporaries only).
inline void copy_bytes(psprecomp::Runtime &rt, std::uint32_t dest, std::uint32_t source, std::uint32_t bytes) {
    for (std::uint32_t i = 0u; i != bytes; ++i) put8(rt, dest + i, byte_u(rt, source + i));
}

// The ll / sc increment of a reference counter (one thread: a plain load and store).
inline void increment_counter(psprecomp::Runtime &rt, std::uint32_t address) { put(rt, address, word(rt, address) + 1u); }

// The release of a string cell whose data pointer is `data`: nothing happens when data - 0xC is D_08D74FD0 (the shared empty cell), otherwise func_08B60804(data - 4, -1) and, when its result is not positive, func_08B8542C(data - 0xC, flag). Leaves a0 / a1 like the original.
inline void release_cell(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t flag) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the beq
    if (data - 0xCu == 0x08D74FD0u) return;
    const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, flag});
}

// A floating-point register as it was at entry (the original saves the callee-saved $f20 / $f21 in its frame and restores them before it returns).
class SavedFloat {
public:
    SavedFloat(psprecomp::AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

// func_088FE08C(out, a1, a2, a3): func_08B0CE58(sp + 0x80) and func_088FDF98(out) first. With a2 != 0, func_08B10170(sp + 0xC0, a1, a2, a3, 1) builds a 0x3C-byte record, otherwise func_08B10204(sp + 0x100, a1, 1) does and out[4] = its word at +0x20; the record (the copies through sp + 0x40 / sp are dead stack) lands at sp + 0x80. out[0] = 0 when the words at +0x10 and +0x14 of the record are both zero, else the word at +0x20;
// a non-zero out[0] is passed to func_088FDFE0. v0 = out[0].
[[maybe_unused]] void func_088FE08C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x160u);
    const std::uint32_t record = frame.at(0x80u);
    (void)call_set(rt, ctx, 0x08B0CE58u, {record});
    (void)call_set(rt, ctx, 0x088FDF98u, {out});
    if (a2 != 0u) {
        const std::uint32_t built = frame.at(0xC0u);
        (void)call_set(rt, ctx, 0x08B10170u, {built, a1, a2, a3, 1u});
        copy_blocks(rt, record, built, 0x30u);
        for (std::uint32_t i = 0u; i != 12u; i += 4u) put(rt, record + 0x30u + i, word(rt, built + 0x30u + i));
    } else {
        const std::uint32_t built = frame.at(0x100u);
        (void)call_set(rt, ctx, 0x08B10204u, {built, a1, 1u});
        copy_blocks(rt, record, built, 0x30u);
        for (std::uint32_t i = 0u; i != 12u; i += 4u) put(rt, record + 0x30u + i, word(rt, built + 0x30u + i));
        put(rt, out + 4u, word(rt, frame.at(0xA0u)));
    }
    if ((word(rt, frame.at(0x90u)) | word(rt, frame.at(0x94u))) == 0u) put(rt, out, 0u);
    else put(rt, out, word(rt, frame.at(0xA0u)));
    ctx.gpr[2] = word(rt, out);
    if (ctx.gpr[2] != 0u) {
        (void)call_set(rt, ctx, 0x088FDFE0u, {ctx.gpr[2]});
        ctx.gpr[2] = word(rt, out);
    }
}

// copy_fields(dest, source, count, element, last): the element copy of the vector assignments below: `count` elements of `element` bytes, of which only the words at +4..+last are copied (the word at +0 stays).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `for (std::uint32_t i = 0u; i != count; ++i, dest += element, source += element) {`; `for (std::uint32_t offset = 4u; offset <= last; offset += 4u) put(rt, dest + offset, word(rt, source`
inline void copy_fields(psprecomp::Runtime &rt, std::uint32_t dest, std::uint32_t source, std::uint32_t count, std::uint32_t element, std::uint32_t last) {
    for (std::uint32_t i = 0u; i != count; ++i, dest += element, source += element) {
        for (std::uint32_t offset = 4u; offset <= last; offset += 4u) put(rt, dest + offset, word(rt, source + offset));
    }
}

// The assignment of a vector {begin, end, capacity} of `element`-byte records (func_08BECF40: 0x30 bytes, func_08BF4CF0: 0x28). v0 = self. Nothing happens for self == other. With count = the element count of `other` (the byte length >> shift times the inverse of 3 or 5 mod 2^32) and room = the capacity of self in elements:
// room < count: block = func_08B35840(0x10, bytes) / func_08A5BC20(bytes, 4) (`pooled` = the second; bytes = (length >> shift) << shift), `construct`(other.begin, other.end, block, sp) copies into it, `destroy_old`(self.begin, self.end, sp + 3) destroys the old elements, a non-null old block is freed (func_08B35254(block) / func_08A5BC54(block, ((capacity - block) >> shift) << shift, 4)), self = {block, block + bytes, block + bytes}.
// Otherwise size = the element count of self: size >= count copies `count` elements field-wise (words +4..+last) over the old ones and destroys the rest (`destroy_range`(begin + count * element, end, sp + 2)); size < count copies `size` elements field-wise and `construct`(other.begin + (self length & ~(2^shift - 1)), other.end, self.end, sp + 1) constructs the remaining ones. In the last two cases self.end = self.begin + count * element; in the first self.end = block + bytes.
struct VectorAssignRow {
    unsigned shift;
    std::uint32_t inverse, element, last, construct, destroy_old, destroy_range;
    bool pooled;
};
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other != self) {`; `const std::uint32_t block = Row.pooled ? call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u}) : call_set(rt, `; `if (Row.pooled) {`; `if (old_block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_block, ctx.gpr[2] << Row.shift, 4u});`; `} else if (old_block != 0u) {`; `if (!(size < count)) {`; `if (signed_of(count) > 0) {`; `if (signed_of(size) > 0) {`
template <VectorAssignRow Row>
void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (other != self) {
        const std::uint32_t begin = word(rt, self), capacity = word(rt, self + 8u);
        const std::uint32_t room = (static_cast<std::uint32_t>(signed_of(capacity - begin) >> Row.shift)) * Row.inverse;
        std::uint32_t other_end = word(rt, other + 4u), other_begin = word(rt, other);
        const std::uint32_t units = static_cast<std::uint32_t>(signed_of(other_end - other_begin) >> Row.shift);
        const std::uint32_t count = units * Row.inverse;
        std::uint32_t used;  // a0 / a1 at the shared end: the byte length of the new contents
        if (room < count) {
            const std::uint32_t bytes = units << Row.shift;
            const std::uint32_t block = Row.pooled ? call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u}) : call_set(rt, ctx, 0x08B35840u, {0x10u, bytes});
            (void)call_set(rt, ctx, Row.construct, {other_begin, other_end, block, frame.at(0u)});
            (void)call_set(rt, ctx, Row.destroy_old, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
            const std::uint32_t old_block = word(rt, self);
            if (Row.pooled) {
                ctx.gpr[2] = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - old_block) >> Row.shift);
                if (old_block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_block, ctx.gpr[2] << Row.shift, 4u});
            } else if (old_block != 0u) {
                (void)call_set(rt, ctx, 0x08B35254u, {old_block});
            }
            put(rt, self + 8u, block + bytes);
            put(rt, self, block);  // the delay slot of the j
            used = bytes;
        } else {
            const std::uint32_t end = word(rt, self + 4u);
            const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> Row.shift) * Row.inverse;
            if (!(size < count)) {
                if (signed_of(count) > 0) {
                    copy_fields(rt, begin, other_begin, count, Row.element, Row.last);
                    (void)call_set(rt, ctx, Row.destroy_range, {begin + count * Row.element, word(rt, self + 4u), frame.at(2u)});
                } else {
                    (void)call_set(rt, ctx, Row.destroy_range, {begin, end, frame.at(2u)});
                }
            } else {
                if (signed_of(size) > 0) {
                    copy_fields(rt, begin, other_begin, size, Row.element, Row.last);
                    other_begin = word(rt, other);
                    other_end = word(rt, other + 4u);
                }
                const std::uint32_t this_begin = word(rt, self), this_end = word(rt, self + 4u);
                const std::uint32_t done_bytes = (this_end - this_begin) & ~((1u << Row.shift) - 1u);
                (void)call_set(rt, ctx, Row.construct, {other_begin + done_bytes, other_end, this_end, frame.at(1u)});
            }
            used = count * Row.element;
        }
        put(rt, self + 4u, word(rt, self) + used);
    }
    ctx.gpr[2] = self;
}

void func_08BECF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_assign<VectorAssignRow{4u, 0xAAAAAAABu, 0x30u, 0x2Cu, 0x08BECEACu, 0x08BE5BC0u, 0x08BE58F0u, false}>(rt, ctx);
}
void func_08BF4CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_assign<VectorAssignRow{3u, 0xCCCCCCCDu, 0x28u, 0x24u, 0x08BF4C70u, 0x08BE5C0Cu, 0x08BE593Cu, true}>(rt, ctx);
}

// copy16(dest, source): four words read whole, then written.
inline void copy16(psprecomp::Runtime &rt, std::uint32_t dest, std::uint32_t source) {
    const std::uint32_t w0 = word(rt, source), w1 = word(rt, source + 4u), w2 = word(rt, source + 8u), w3 = word(rt, source + 0xCu);
    put(rt, dest, w0);
    put(rt, dest + 4u, w1);
    put(rt, dest + 8u, w2);
    put(rt, dest + 0xCu, w3);
}

// copy_element_0x40(dest, source): one 0x40-byte element of func_08C0CECC: the words at +4..+0x1C are read, then written, then func_089FB570(dest + 0x20, source + 0x20) and func_089FB570(dest + 0x30, source + 0x30) copy the two members behind them (the word at +0 stays).
inline void copy_element_0x40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t dest, std::uint32_t source) {
    const std::uint32_t w8 = word(rt, source + 8u), wc = word(rt, source + 0xCu), w10 = word(rt, source + 0x10u), w14 = word(rt, source + 0x14u), w18 = word(rt, source + 0x18u), w1c = word(rt, source + 0x1Cu), w4 = word(rt, source + 4u);
    put(rt, dest + 8u, w8);
    put(rt, dest + 0xCu, wc);
    put(rt, dest + 0x10u, w10);
    put(rt, dest + 0x14u, w14);
    put(rt, dest + 0x18u, w18);
    put(rt, dest + 0x1Cu, w1c);
    put(rt, dest + 4u, w4);  // the delay slot of the first jal
    (void)call_set(rt, ctx, 0x089FB570u, {dest + 0x20u, source + 0x20u});
    (void)call_set(rt, ctx, 0x089FB570u, {dest + 0x30u, source + 0x30u});
}

// The reallocating half shared by the fill-insert functions (copied from batch 93's fill_insert_grow, where it serves nine of them; here func_08C4BB10, func_08BF1768 and func_08C0E3B8): the vector {begin, end, capacity} of elements of (1 << shift) bytes receives `count` copies of *value before `position`.
// size = (end - begin) >> shift; a size over `limit` - count calls func_08B5ADDC(message) first; bytes = (size + max(size, count)) << shift (-(1 << shift) on overflow of the sum); the block comes from func_08A5BC20(bytes, 4) (the old block is freed with func_08A5BC54(begin, ((capacity - begin) >> shift) << shift, 4)) or, with
// `plain`, from func_08B35DA0(bytes) (nothing is allocated when the sum is 0; the old block is freed with func_08B35254(begin)). Then e = copy_block(begin, position, block, sp + 3), fill_block(e, count, value, sp + 2), last = copy_block(position, end', e + (count << shift), sp + 1), destroy_range(begin, end', sp), the old block is freed and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
struct GrowRow {
    std::uint32_t copy_block, fill_block, destroy_range, message, limit;
    unsigned shift;
    bool plain;
    std::uint32_t align = 0u;  // non-zero: the block comes from func_08B35840(align, bytes) (no zero check) and is freed like the plain one
};
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (g.limit - size < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {g.message});`; `const std::uint32_t larger = size < count ? count : size;`; `if (g.align != 0u)`; `if (!overflow) bytes = sum << g.shift;`; `} else if (!g.plain)`; `if (!overflow) bytes = sum << g.shift;`; `if (!overflow)`; `if (sum == 0u)`; `if (allocate)`; `if (!g.plain && g.align == 0u)`; `if (old_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<std::uint32_t>(signed_of(cap`; `if (old_begin != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old_begin});`
inline void fill_insert_grow(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t vector, std::uint32_t position, std::uint32_t count, std::uint32_t value, const GrowRow &g) {
    const std::uint32_t end = word(rt, vector + 4u);
    std::uint32_t begin = word(rt, vector);
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> g.shift);
    put(rt, frame.at(0xCu), size);
    if (g.limit - size < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {g.message});
    const std::uint32_t larger = size < count ? count : size;
    const std::uint32_t sum = size + larger;
    const bool overflow = sum < size;
    std::uint32_t bytes = 0u - (1u << g.shift);
    std::uint32_t block = 0u;
    if (g.align != 0u) {
        if (!overflow) bytes = sum << g.shift;
        block = call_set(rt, ctx, 0x08B35840u, {g.align, bytes});
        begin = word(rt, vector);
    } else if (!g.plain) {
        if (!overflow) bytes = sum << g.shift;
        block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    } else {
        bool allocate = true;
        if (!overflow) {
            bytes = 0u;
            if (sum == 0u) {
                allocate = false;
            } else {
                bytes = sum << g.shift;
            }
        }
        if (allocate) {
            block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
            begin = word(rt, vector);
        }
    }
    const std::uint32_t first = call_set(rt, ctx, g.copy_block, {begin, position, block, frame.at(3u)});
    (void)call_set(rt, ctx, g.fill_block, {first, count, value, frame.at(2u)});
    const std::uint32_t last = call_set(rt, ctx, g.copy_block, {position, word(rt, vector + 4u), (count << g.shift) + first, frame.at(1u)});
    (void)call_set(rt, ctx, g.destroy_range, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const std::uint32_t old_begin = word(rt, vector), capacity = word(rt, vector + 8u);
    if (!g.plain && g.align == 0u) {
        ctx.gpr[4] = old_begin;
        ctx.gpr[2] = static_cast<std::uint32_t>(signed_of(capacity - old_begin) >> g.shift);
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<std::uint32_t>(signed_of(capacity - old_begin) >> g.shift) << g.shift, 4u});
    } else {
        ctx.gpr[2] = block + bytes;  // the delay slot of the beqz
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old_begin});
    }
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, last);
    put(rt, vector, block);
}
// parse_floats<Count, Literal, Defaults>(this, stream): func_089765C0 (2 floats, Literal 0x08CA2E50, Defaults 0x08C8BD9C) and func_089B31F0 (4 floats, Literal 0x08CA5618, Defaults 0x08C8C8F8). A copy of the string at this + 4 (func_08B88F44) is compared with the literal string (the common length, then the length difference when the bytes agree; both strings are released with release_cell).
// When they differ nothing else happens. Otherwise the cell sp[0x14] is set to the shared empty cell + 0xC (0x08D74FDC) and func_08987A74(stream, &cell) runs once (the answer is dropped); the Count floats at sp + 0x18 start as the words at Defaults; then, while func_08987A74(stream, &cell) answers neither -1 nor 0x7D, the float func_08B71EC8(func_08B77BF4(cell string)) is stored at the cursor, and when the cursor reaches the end func_0898682C(stream, 1) runs.
// An answer of -1 also calls func_0898682C(stream, 1); an answer of 0x7D does not. The floats are then stored to this[0xC][0..Count) and the cell is released. v0 = the last call's answer, or this[0xC] when none followed it.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `GuestFrame frame(ctx, Count == 2u ? 0x50u : 0x60u);`; `if (answer != 0u) difference = answer;`; `if (difference != 0u) return;`; `if (item == 0xFFFFFFFFu) {`; `if (item == 0x7Du) break;`
template <unsigned Count, std::uint32_t Literal, std::uint32_t Defaults>
void parse_floats(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], stream = ctx.gpr[5];
    GuestFrame frame(ctx, Count == 2u ? 0x50u : 0x60u);
    const std::uint32_t text = frame.at(8u), literal = frame.at(4u), cell = frame.at(0x14u);
    (void)call_set(rt, ctx, 0x08B88F44u, {text, self + 4u});
    (void)call_set(rt, ctx, 0x08B85EB8u, {literal, Literal, frame.at(3u)});
    const std::uint32_t text_data = word(rt, text), literal_data = word(rt, literal);
    const std::uint32_t text_length = word(rt, text_data - 0xCu), literal_length = word(rt, literal_data - 0xCu);
    put(rt, frame.at(0xCu), text_length);
    put(rt, frame.at(0x10u), literal_length);
    std::uint32_t difference = text_length - literal_length;
    const std::uint32_t answer = call_set(rt, ctx, 0x08B36170u, {text_data, literal_data, std::min(text_length, literal_length)});
    if (answer != 0u) difference = answer;  // the movn after the jal
    release_cell(rt, ctx, literal_data, frame.at(2u));
    release_cell(rt, ctx, word(rt, text), frame.at(1u));
    if (difference != 0u) return;
    put(rt, cell, 0x08D74FDCu);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08987A74u, {stream, cell});
    for (std::uint32_t i = 0u; i != Count; ++i) put(rt, frame.at(0x18u + 4u * i), word(rt, Defaults + 4u * i));
    std::uint32_t cursor = frame.at(0x18u);
    const std::uint32_t end = frame.at(0x18u + 4u * Count);
    for (;;) {
        const std::uint32_t item = call_set(rt, ctx, 0x08987A74u, {stream, cell});
        if (item == 0xFFFFFFFFu) {
            (void)call_set(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
        ctx.fpr[0] = float_at(rt, frame.at(0x18u));  // the delay slot of the beq
        if (item == 0x7Du) break;
        (void)call_set(rt, ctx, 0x08B77BF4u, {word(rt, cell)});
        const std::uint32_t low = ctx.gpr[2], high = ctx.gpr[3];
        (void)call_set(rt, ctx, 0x08B71EC8u, {low, high});
        put_float(rt, cursor, ctx.fpr[0]);
        cursor += 4u;
        if (cursor == end) {
            (void)call_set(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
    }
    ctx.fpr[0] = float_at(rt, frame.at(0x18u));
    for (std::uint32_t i = 0u; i != Count; ++i) {
        ctx.gpr[2] = word(rt, self + 0xCu);
        put(rt, ctx.gpr[2] + 4u * i, word(rt, frame.at(0x18u + 4u * i)));
        ctx.fpr[0] = float_at(rt, frame.at(0x18u + 4u * i));
    }
    release_cell(rt, ctx, word(rt, cell), frame.at(0u));
}

void func_089765C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { parse_floats<2u, 0x08CA2E50u, 0x08C8BD9Cu>(rt, ctx); }
void func_089B31F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { parse_floats<4u, 0x08CA5618u, 0x08C8C8F8u>(rt, ctx); }
// func_089B31F0 with other constants:
void func_089B2E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { parse_floats<4u, 0x08CA55C0u, 0x08C8C8E4u>(rt, ctx); }

// func_0888C2B8(self, key): s3 = func_08893D14(self[0x10]) records; for each index i, r = func_08893D38(self[0x10], i) gives a record whose three floats at +0, +4, +8 are copied to sp[0..8], func_08893B80(self[0x10], (int8)r[0xC]) and func_088DAF90(self[4], ..) give an index and, when it is not negative, func_088E0984(self[4], index, sp, r + 0x10, 0, 0) runs. Then self[0x1C] == 2 calls func_088928F4(self[0x14]), == 1 func_08892084(self[0x14]);
// when func_088D4DB8(key) answers non-zero, the byte 1 is stored at *(self[4][0x618]) and func_088D5A04(self[4] + 4, 0) and func_088D5AB8(self[4] + 4, 1) run. With n = func_088D9F80(self[4]): when self[0x34] is non-zero its byte at +0x1C34 becomes 1, its halfword at +0x1C32 = func_088DA160(self[4]) and, for each i < n, its halfword at +0x1558 + 2 * i is 0 when func_088D62FC(key) answers non-zero, else func_088DA1C8(self[4], i);
// then (whether or not self[0x34] was non-zero, for n > 0) every i < n gets a mode s0 = func_088D6358(key) (2 stays 2 when func_088D62FC(key) != 1, otherwise 1, or 2 when func_088DB2C8(self[4], i) answers non-zero), 0xC when func_088D4DB8(key) is non-zero, and func_088D31B0(self[4][0x620], i, s0) and func_088D3020(self[4][0x620], i, s0) run. Last: func_089178D0(self[8]) and func_088936A4(self[0x18], &sp[0x10]) with sp[0x10] = 4. v0 = the last call's answer.
// Both loops over n run only for n > 0 (blez at 0x0888C404 / 0x0888C460 jump to the final calls).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(s3) > 0) {`; `do {`; `if (signed_of(r2) >= 0) (void)call_set(rt, ctx, 0x088E0984u, {word(rt, s1 + 4u), r2, frame.at(0u), s`; `} while (s3 != s2);`; `if (mode == 2u) (void)call_set(rt, ctx, 0x088928F4u, {word(rt, s1 + 0x14u)});`; `else if (mode == 1u) (void)call_set(rt, ctx, 0x08892084u, {word(rt, s1 + 0x14u)});`; `if (call_set(rt, ctx, 0x088D4DB8u, {s4}) != 0u) {`; `if (v1 != 0u) {`; `if (answer != 0u) {`; `if (s0 == 2u) {`; `if (answer != 1u) {`; `if (call_set(rt, ctx, 0x088DB2C8u, {word(rt, s1 + 4u), s2}) != 0u) s0 = 2u;`; `if (answer != 0u) s0 = 0xCu;`
[[maybe_unused]] void func_0888C2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s1 = ctx.gpr[4], s4 = ctx.gpr[5];
    GuestFrame frame(ctx, 0xD0u);
    std::uint32_t s3 = call_set(rt, ctx, 0x08893D14u, {word(rt, s1 + 0x10u)});
    if (signed_of(s3) > 0) {
        std::uint32_t s2 = 0u;
        do {
            const std::uint32_t index = s2;
            ++s2;  // the delay slot of the jal
            const std::uint32_t s0 = call_set(rt, ctx, 0x08893D38u, {word(rt, s1 + 0x10u), index});
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0u), word(rt, s0));
            put(rt, frame.at(4u), word(rt, s0 + 4u));
            put(rt, frame.at(8u), word(rt, s0 + 8u));
            const std::uint32_t a1 = sext8(byte_u(rt, s0 + 0xCu));  // the delay slot of the jal
            const std::uint32_t r1 = call_set(rt, ctx, 0x08893B80u, {word(rt, s1 + 0x10u), a1});
            const std::uint32_t r2 = call_set(rt, ctx, 0x088DAF90u, {word(rt, s1 + 4u), r1});
            if (signed_of(r2) >= 0) (void)call_set(rt, ctx, 0x088E0984u, {word(rt, s1 + 4u), r2, frame.at(0u), s0 + 0x10u, 0u, 0u});
        } while (s3 != s2);
    }
    const std::uint32_t mode = word(rt, s1 + 0x1Cu);
    if (mode == 2u) (void)call_set(rt, ctx, 0x088928F4u, {word(rt, s1 + 0x14u)});
    else if (mode == 1u) (void)call_set(rt, ctx, 0x08892084u, {word(rt, s1 + 0x14u)});
    if (call_set(rt, ctx, 0x088D4DB8u, {s4}) != 0u) {
        const std::uint32_t v1 = word(rt, s1 + 4u);
        put8(rt, word(rt, v1 + 0x618u), 1u);
        (void)call_set(rt, ctx, 0x088D5A04u, {word(rt, s1 + 4u) + 4u, 0u});
        (void)call_set(rt, ctx, 0x088D5AB8u, {word(rt, s1 + 4u) + 4u, 1u});
    }
    s3 = call_set(rt, ctx, 0x088D9F80u, {word(rt, s1 + 4u)});
    const std::uint32_t v1 = word(rt, s1 + 0x34u);
    if (v1 != 0u) {
        put8(rt, v1 + 0x1C34u, 1u);
        const std::uint32_t s0 = word(rt, s1 + 0x34u);  // the delay slot of the jal
        const std::uint32_t v0 = call_set(rt, ctx, 0x088DA160u, {word(rt, s1 + 4u)});
        put16(rt, s0 + 0x1C32u, v0);  // the delay slot of the blez
        if (signed_of(s3) > 0) {
            for (std::uint32_t s2 = 0u; s2 != s3; ++s2) {
                const std::uint32_t answer = call_set(rt, ctx, 0x088D62FCu, {s4});
                ctx.gpr[5] = s2;
                if (answer != 0u) {
                    put16(rt, (s2 << 1) + word(rt, s1 + 0x34u) + 0x1558u, 0u);
                } else {
                    const std::uint32_t slot = call_set(rt, ctx, 0x088DA1C8u, {word(rt, s1 + 4u), s2});
                    const std::uint32_t holder = word(rt, s1 + 0x34u);  // the delay slot of the jal
                    put16(rt, (s2 << 1) + holder + 0x1558u, slot);
                }
            }
        }
    }
    if (signed_of(s3) > 0) {
        for (std::uint32_t s2 = 0u; s2 != s3;) {
            std::uint32_t s0 = call_set(rt, ctx, 0x088D6358u, {s4});
            if (s0 == 2u) {
                const std::uint32_t answer = call_set(rt, ctx, 0x088D62FCu, {s4});
                ctx.gpr[5] = s2;  // the delay slot of the bne
                if (answer != 1u) {
                    s0 = 2u;
                } else {
                    s0 = 1u;  // the delay slot of the jal
                    if (call_set(rt, ctx, 0x088DB2C8u, {word(rt, s1 + 4u), s2}) != 0u) s0 = 2u;
                }
            }
            const std::uint32_t answer = call_set(rt, ctx, 0x088D4DB8u, {s4});
            const std::uint32_t v1b = word(rt, s1 + 4u);
            if (answer != 0u) s0 = 0xCu;  // movn s0, a0, v0
            (void)call_set(rt, ctx, 0x088D31B0u, {word(rt, v1b + 0x620u), s2, s0});
            const std::uint32_t index = s2;
            ++s2;  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x088D3020u, {word(rt, word(rt, s1 + 4u) + 0x620u), index, s0});
        }
    }
    (void)call_set(rt, ctx, 0x089178D0u, {word(rt, s1 + 8u)});
    put(rt, frame.at(0x10u), 4u);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x088936A4u, {word(rt, s1 + 0x18u), frame.at(0x10u)});
}

// func_08AE6620(config): initialises the pool table at D_08D40978. memset(table, 0, 0xC0); func_08AD8960(config, name, table + off, size) registers four entries (D_08C91930 at +0x28 / 0x20, D_08C91940 at +0x40 / 0x40, D_08C91950 at +0x58 / 0x40, D_08C91960 at +0xBC / 0); when table[0xBC] is non-zero and bit 2 of the word at D_08CDFB3C is set,
// func_08AD8464(D_08C91970) runs; func_08AE65FC is called for the sixteen 6-byte records from D_08D409D4; then three pools are allocated with func_08AD84B4(count * size, 1) (table[0x28] * 160, table[0x40] * 0xB8, table[0x58] * 40 bytes) and each one is linked with func_08AD8C18(list head, block, count, size) (heads at table + 0x14, 0x2C, 0x44; table[4] / [0x14] / [0x2C] / [0x44] point at themselves, [0xC] / [0x1C] / [0x34] / [0x4C] = -1, [0x10] / [0x20] / [0x38] / [0x50] = 0); a failed allocation frees the earlier blocks (func_08AD85C8 of table[0x54], [0x3C], [0x24] when non-zero) and answers 0. On success table[0] = 1 and v0 = 1.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, s0 + 0xBCu) != 0u && (word(rt, 0x08CDFB3Cu) & 4u) != 0u) (void)call_set(rt, ctx, 0x08AD`; `for (const std::uint32_t slot : {0x54u, 0x3Cu, 0x24u}) {`; `if (block != 0u) (void)call_set(rt, ctx, 0x08AD85C8u, {block});`; `if (block == 0u) return fail();`
void func_08AE6620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t s1 = ctx.gpr[4];
    const std::uint32_t s0 = 0x08D40978u;
    (void)call_set(rt, ctx, 0x08B36018u, {s0, 0u, 0xC0u});
    (void)call_set(rt, ctx, 0x08AD8960u, {s1, 0x08C91930u, s0 + 0x28u, 0x20u});
    (void)call_set(rt, ctx, 0x08AD8960u, {s1, 0x08C91940u, s0 + 0x40u, 0x40u});
    (void)call_set(rt, ctx, 0x08AD8960u, {s1, 0x08C91950u, s0 + 0x58u, 0x40u});
    (void)call_set(rt, ctx, 0x08AD8960u, {s1, 0x08C91960u, s0 + 0xBCu, 0u});
    if (word(rt, s0 + 0xBCu) != 0u && (word(rt, 0x08CDFB3Cu) & 4u) != 0u) (void)call_set(rt, ctx, 0x08AD8464u, {0x08C91970u});
    std::uint32_t record = 0x08D409D4u;
    for (std::int32_t left = 0xF; left >= 0; --left, record += 6u) (void)call_set(rt, ctx, 0x08AE65FCu, {record});
    const auto fail = [&]() {
        for (const std::uint32_t slot : {0x54u, 0x3Cu, 0x24u}) {
            const std::uint32_t block = word(rt, s0 + slot);
            if (block != 0u) (void)call_set(rt, ctx, 0x08AD85C8u, {block});
        }
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
    };
    const std::uint32_t minus_one = 0xFFFFFFFFu;
    std::uint32_t count = word(rt, s0 + 0x28u);
    std::uint32_t block = call_set(rt, ctx, 0x08AD84B4u, {((count << 2) + count) << 5, 1u});
    put(rt, s0 + 0x24u, block);  // the delay slot of the beqz
    if (block == 0u) return fail();
    std::uint32_t v1 = s0 + 0x14u, v0 = s0 + 4u;
    put(rt, s0 + 4u, v0);
    put(rt, v0 + 0xCu, 0u);
    put(rt, v0 + 4u, v0);
    put(rt, v0 + 8u, minus_one);
    put(rt, s0 + 0x14u, v1);
    put(rt, v1 + 4u, v1);
    put(rt, v1 + 8u, minus_one);
    put(rt, v1 + 0xCu, 0u);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08AD8C18u, {v1, block, word(rt, s0 + 0x28u), 0xA0u});
    count = word(rt, s0 + 0x40u);
    block = call_set(rt, ctx, 0x08AD84B4u, {count * 0xB8u, 1u});
    put(rt, s0 + 0x3Cu, block);  // the delay slot of the beqz
    if (block == 0u) return fail();
    v0 = s0 + 0x2Cu;
    put(rt, s0 + 0x2Cu, v0);
    put(rt, v0 + 4u, v0);
    put(rt, v0 + 8u, minus_one);
    put(rt, v0 + 0xCu, 0u);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08AD8C18u, {v0, block, word(rt, s0 + 0x40u), 0xB8u});
    count = word(rt, s0 + 0x58u);
    block = call_set(rt, ctx, 0x08AD84B4u, {((count << 2) + count) << 3, 1u});
    put(rt, s0 + 0x54u, block);  // the delay slot of the beqz
    if (block == 0u) return fail();
    v0 = s0 + 0x44u;
    put(rt, s0 + 0x44u, v0);
    put(rt, v0 + 8u, minus_one);
    put(rt, v0 + 4u, v0);
    put(rt, v0 + 0xCu, 0u);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08AD8C18u, {v0, block, word(rt, s0 + 0x58u), 0x28u});
    put(rt, s0, 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = 1u;
}

// func_08A1F5D4(out, count, args): a script native that builds a string cell from one or two object arguments (the objects are args[0] and args[1]; a null one first calls func_08A5BB7C(D_08CAA480), which returns at once, and is then read anyway). With count == 1: the virtual slot 0xC of args[0] fills the cell sp[0xC] (a0 = &cell, a1 = the object), t = func_08A4D2D4(D_08CF68E8, cell, 0) and func_08A97A6C(&r, t) fills the cell r = sp[8]; out takes it (func_08A5BAD8(out, r) unless out is the temporary)
// and r is destroyed (func_08A5B9EC); the cell sp[0xC] is released (release_cell with flag sp + 2). With count == 2 the same runs with the second object's slot 0xC filling the cell sp[0x10], func_08A4D2D4(D_08CF68E8, sp[0xC], sp[0x10]) and r = sp[4]; the cells sp[0x10] and sp[0xC] are released (flags sp + 1 and sp). Any other count leaves v0 = 2. v0 = the last call's answer.
[[maybe_unused]] void func_08A1F5D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], count = ctx.gpr[5], args = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[2] = 1u;
    const auto object = [&](std::uint32_t index) {
        const std::uint32_t value = word(rt, args + 4u * index);
        if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        return value;
    };
    if (count == 1u) {
        const std::uint32_t first = object(0u);
        const std::uint32_t slot = word(rt, word(rt, first) + 0xCu);
        const std::uint32_t result = frame.at(8u);
        (void)call_set(rt, ctx, slot, {frame.at(0xCu), first});
        const std::uint32_t found = call_set(rt, ctx, 0x08A4D2D4u, {word(rt, 0x08CF68E8u), word(rt, frame.at(0xCu)), 0u});
        (void)call_set(rt, ctx, 0x08A97A6Cu, {result, found});
        ctx.gpr[5] = word(rt, frame.at(8u));
        if (out != result) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {result});
        release_cell(rt, ctx, word(rt, frame.at(0xCu)), frame.at(2u));
        return;
    }
    ctx.gpr[2] = 2u;
    if (count != 2u) return;
    const std::uint32_t first = object(0u);
    (void)call_set(rt, ctx, word(rt, word(rt, first) + 0xCu), {frame.at(0xCu), first});
    const std::uint32_t second = object(1u);
    const std::uint32_t slot = word(rt, word(rt, second) + 0xCu);
    const std::uint32_t result = frame.at(4u);  // the delay slot of the jalr
    (void)call_set(rt, ctx, slot, {frame.at(0x10u), second});
    const std::uint32_t found = call_set(rt, ctx, 0x08A4D2D4u, {word(rt, 0x08CF68E8u), word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u))});
    (void)call_set(rt, ctx, 0x08A97A6Cu, {result, found});
    ctx.gpr[5] = word(rt, frame.at(4u));
    if (out != result) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {result});
    release_cell(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
    release_cell(rt, ctx, word(rt, frame.at(0xCu)), frame.at(0u));
}

}  // namespace
}  // namespace hot_batch_94
}  // namespace gt::game

#define HOT94(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_94::name, gt::ReturnKind::kind)
#define HOT94N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_94::name, gt::ReturnKind::kind)
// Not registered (its only reached call stops on kernel isolation (LwMutex contention): not comparable, compared 0 on all five routes): HOT94(0x088FE08Cu, func_088FE08C, Word);
HOT94(0x08BECF40u, func_08BECF40, Word);
HOT94(0x08BF4CF0u, func_08BF4CF0, Word);
HOT94(0x089765C0u, func_089765C0, Word);
HOT94(0x089B31F0u, func_089B31F0, Word);
HOT94(0x089B2E94u, func_089B2E94, Word);
// Not registered (compared once on the options route of the coverage run (equal, changed memory) but not reached in the later fast runs, and its sabotage was not detected: its call comes at the end of a route and depends on the wall-clock): HOT94(0x0888C2B8u, func_0888C2B8, Word);
HOT94(0x08AE6620u, func_08AE6620, Word);
// Not registered (every case stops on the import stub 0x08C7ACA0 (sceLibFont::0xA834319D): not comparable, compared 0 on all five routes (24-40 calls each)): HOT94(0x08A1F5D4u, func_08A1F5D4, Word);
