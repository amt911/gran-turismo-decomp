// Hot batch 99: 39 functions written, 36 registered. Pool: a new probe (`b99p`, `tools.decomp_gate probe`) of all 14,157 recompiled functions of at most 420 instructions that no `src/` file defines or registers; 668 are reached by the five routes (463 of 20 or more instructions, the 2-instruction ones are import stubs). Earlier batches filtered
// candidates by "the address does not appear in src/", which also hides functions that are only CALLED by decompiled code (func_08B58874 with 9.7 million calls in the probe and func_08B52578 are in this batch): the right filter is `void func_X(` / a registration. The graphics-library state writers, matrix and polynomial float code, tree / vector container code, path and string helpers and
// per-frame call trees below come from that pool. (main includes batch 98, 6,527 functions.)
//
// Left (read, not written): copy-on-write string code (func_08B8634C, func_08B8A4C0, func_08AACAF8, func_08A32F9C, func_08BF738C), 64-bit / soft-float code (func_08B6EF68, func_08B66E88, func_08B6728C), the VFPU functions (func_08B53D2C, func_08B54D28, ...), the ones that reach sce* imports or take a lock (func_08AEFFE0, func_08AEC210, func_08AF0508, func_08B14A18, func_08B2BFDC, func_08B2BF20), atomic reference counts (func_0887D990, func_08889244), setjmp-style code (func_08B7B34C), long iterators (func_08B00E90, func_08BDBB44, func_08BD4724, func_08A92588) and func_08B20DB0 (a 0x6C0-byte frame), func_08B020EC (reads an uninitialised stack word).
//
// Not registered (3, each has a commented HOT99 line): func_08AE1D6C (the routes only reach its total <= 0 exit: the loop body never ran in 84 compared cases), func_08B57968 (the 109 compared cases all take one arm that writes values already there; four arms never ran) and func_08978080 (compared 0: its tail callee reaches the sceDisplay import in every case).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f19): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

namespace gt::game {
namespace hot_batch_99 {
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
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// A virtual call the way the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0. A callee that returns without setting v0 hands the function's address on to the caller's code, so both registers are set like the original sets them.
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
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

// Shared by func_08C1C1A8 / func_08BE9D90 (the same unique-key insert of a red-black tree whose keys are counted strings: a string's length is the word at data - 0xC, a node's key pointer is at node + 0x10, left / right children at node + 8 / 0xC, the tree's header at tree + 4, its leftmost node at tree[0xC]).
// The descent compares the key with each node: n = min(lengths), r = func_08B36170(key, node key, n) (a memcmp), the order is r when non-zero, else the length difference; a negative order goes left. The last node visited is s4; when the key does not belong before s4 the predecessor candidate is s4 itself,
// otherwise s4 is the leftmost node (insert at once) or its predecessor func_08B5F174(s4) is compared again (order of predecessor against key, memcmp(predecessor key, key, n)); an order >= 0 means the key exists (flag 0, result = that node), a negative one inserts with `insert`(tree, 0, s4, key) (flag 1, result = the new node).
// v0 = the node, v1 = the word at sp + 0xC whose low byte is the flag (the upper bytes are stale stack, not compared).
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (compared != 0u) order = compared;`; `if (insert_now) s2 = call_set(rt, ctx, insert, {tree, 0u, s4, key});`; `const std::uint32_t flag = insert_now ? 1u : 0u;`.
void rb_find_insert(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t insert) {
    const std::uint32_t tree = ctx.gpr[4];
    const std::uint32_t key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    std::uint32_t s2 = word(rt, tree + 8u);
    std::uint32_t s4 = tree + 4u;
    bool predecessor_check = false;
    if (s2 != 0u) {
        for (;;) {
            const std::uint32_t text = word(rt, key);
            const std::uint32_t key_length = word(rt, text - 0xCu);
            const std::uint32_t node_text = word(rt, s2 + 0x10u);
            const std::uint32_t node_length = word(rt, node_text - 0xCu);
            std::uint32_t order = key_length - node_length;
            const std::uint32_t shorter = node_length < key_length ? node_length : key_length;
            const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {text, node_text, shorter});
            if (compared != 0u) order = compared;
            const std::uint32_t next = (order >> 31) == 0u ? word(rt, s2 + 0xCu) : word(rt, s2 + 8u);
            const bool goes_left = (order >> 31) != 0u;
            if (next != 0u) {
                s2 = next;
                continue;
            }
            s4 = s2;
            if (!goes_left) predecessor_check = true;
            break;
        }
    }
    bool insert_now = false;
    if (!predecessor_check) {
        if (s4 == word(rt, tree + 0xCu)) {
            insert_now = true;
        } else {
            s2 = call_set(rt, ctx, 0x08B5F174u, {s4});
        }
    }
    if (!insert_now) {
        const std::uint32_t node_text = word(rt, s2 + 0x10u);
        const std::uint32_t text = word(rt, key);
        const std::uint32_t node_length = word(rt, node_text - 0xCu);
        const std::uint32_t key_length = word(rt, text - 0xCu);
        const std::uint32_t shorter = key_length < node_length ? key_length : node_length;
        std::uint32_t order = node_length - key_length;
        const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {node_text, text, shorter});
        if (compared != 0u) order = compared;
        insert_now = signed_of(order) < 0;
    }
    if (insert_now) s2 = call_set(rt, ctx, insert, {tree, 0u, s4, key});
    const std::uint32_t flag = insert_now ? 1u : 0u;
    put8(rt, frame.at(0xCu), flag);
    ctx.gpr[2] = s2;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

// The polynomial p(z) = ((((((z * C0 + C1) * z + C2) * z + C3) * z + C4) * z + C5) * z + C6) * z + 1 of func_08B49D98 (C0..C6 = 0x3D0F2DE7, 0x3BEC93BC, 0x3CCA7312, 0x3CF68352, 0x3D36EF92, 0x3D999946, 0x3E2AAAAB), products with the PSP multiply.
float arcsine_poly(float z) {
    float p = psp_mul(z, std::bit_cast<float>(0x3D0F2DE7u));
    p = p + std::bit_cast<float>(0x3BEC93BCu);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CCA7312u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3CF68352u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D36EF92u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3D999946u);
    p = psp_mul(z, p);
    p = p + std::bit_cast<float>(0x3E2AAAABu);
    p = psp_mul(z, p);
    return p + 1.0f;
}
// Shared by func_08C12E58 / func_08C0E654 (assignment of a vector whose elements are 16 / 32 bytes: begin / end / capacity-end words at +0 / +4 / +8; v0 = this): the same plan as func_08BEF574. Capacity < n: a new block func_08B35840(0x10, n bytes), `uninit_copy`(other.begin, other.end, block, sp) copies, `destroy_range`(begin, end, sp+3) destroys the old range,
// the old block is released with func_08B35254(begin) when it exists, begin = block, capacity-end = block + n bytes. Size >= n: each of the n elements is assigned (`element_copy`: for the 32-byte kind a pair is copied with func_089641C4(dst, src) and the word at +0x10, nothing when dst == src; for the 16-byte kind func_089FB570(dst, src)), then `destroy_tail`(begin + n elements, end, sp+2).
// Size < n: the first `size` elements are assigned and `uninit_copy`(other.begin + ((end - begin) & ~(element - 1)), other.end, end, sp+1) copies the rest. end = begin + n bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (other == self) {`; `if (wide_elements) {`; `if (src != dst) {`; `if (!(size < s4)) {`; `if (signed_of(s4) > 0) {`; `if (signed_of(size) > 0) {`; `for (std::uint32_t i = 0u; i != size; ++i) {`.
template <unsigned Shift, std::uint32_t UninitCopy, std::uint32_t DestroyRange, std::uint32_t DestroyTail, bool WideElements>
void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr unsigned shift = Shift;
    constexpr std::uint32_t uninit_copy = UninitCopy;
    constexpr std::uint32_t destroy_range = DestroyRange;
    constexpr std::uint32_t destroy_tail = DestroyTail;
    constexpr bool wide_elements = WideElements;
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t step = 1u << shift;
    std::uint32_t s0 = word(rt, other);
    std::uint32_t s2 = word(rt, other + 4u);
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - word(rt, self)) >> shift);
    std::uint32_t s4 = static_cast<std::uint32_t>(signed_of(s2 - s0) >> shift);
    const auto assign = [&](std::uint32_t dst, std::uint32_t src) {
        if (wide_elements) {
            if (src != dst) {
                (void)call_set(rt, ctx, 0x089641C4u, {dst, src});
                put(rt, dst + 0x10u, word(rt, src + 0x10u));
            }
        } else {
            (void)call_set(rt, ctx, 0x089FB570u, {dst, src});
        }
    };
    std::uint32_t bytes;
    if (capacity < s4) {
        s4 <<= shift;
        const std::uint32_t block = call_set(rt, ctx, 0x08B35840u, {0x10u, s4});
        (void)call_set(rt, ctx, uninit_copy, {s0, s2, block, frame.at(0u)});
        (void)call_set(rt, ctx, destroy_range, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        const std::uint32_t old = word(rt, self);
        if (old != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 8u, block + s4);
        put(rt, self, block);
        bytes = s4;
    } else {
        std::uint32_t a2 = word(rt, self + 4u);
        const std::uint32_t a0 = word(rt, self);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(a2 - a0) >> shift);
        std::uint32_t s1 = a0;
        if (!(size < s4)) {
            if (signed_of(s4) > 0) {
                for (std::uint32_t i = 0u; i != s4; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                a2 = word(rt, self + 4u);
            }
            (void)call_set(rt, ctx, destroy_tail, {s1, a2, frame.at(2u)});
        } else {
            if (signed_of(size) > 0) {
                for (std::uint32_t i = 0u; i != size; ++i) {
                    assign(s1, s0);
                    s0 += step;
                    s1 += step;
                }
                s0 = word(rt, other);
                s2 = word(rt, other + 4u);
                a2 = word(rt, self + 4u);
            }
            const std::uint32_t used = (a2 - a0) & ~(step - 1u);
            (void)call_set(rt, ctx, uninit_copy, {s0 + used, s2, a2, frame.at(1u)});
        }
        bytes = s4 << shift;
    }
    put(rt, self + 4u, word(rt, self) + bytes);
    ctx.gpr[2] = self;
}

// @@END

}  // namespace
// Batch 160: more members of the 0x08BE9D90 family (tools.family_rows), verified by synthetic cases.
void func_08B948FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08B947FCu); }
void func_08BF6F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08BF6E48u); }
void func_08C01800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C016FCu); }
void func_08C334A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C333A0u); }
void func_08C33AE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C339E8u); }
void func_08C4EB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C4EA54u); }
}  // namespace hot_batch_99
}  // namespace gt::game

#define HOT99(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_99::name, gt::ReturnKind::kind)
#define HOT99N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_99::name, gt::ReturnKind::kind)

// HOT99REGS
// HOT99(0x08B57968u, func_08B57968, Word);  // HOT99: 109 compared cases all take the f12 == constant arm of kind 7 (idempotent writes, none changed memory); the other four arms never ran
// HOT99(0x08AE1D6Cu, func_08AE1D6C, Word);  // HOT99: the routes only reach the total <= 0 exit (the whole loop body never ran in 84 compared cases, none changed memory)
// HOT99(0x08978080u, func_08978080, Word);  // HOT99: compared 0 in every run (all 25 cases not comparable: the tail callee func_089C4558 reaches the sceDisplay import)
// HOT99(0x08B948FCu, func_08B948FC, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08BF6F58u, func_08BF6F58, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C01800u, func_08C01800, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C334A0u, func_08C334A0, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C33AE8u, func_08C33AE8, DoubleWord);  // no comparable synthetic case yet
// HOT99(0x08C4EB54u, func_08C4EB54, DoubleWord);  // no comparable synthetic case yet
