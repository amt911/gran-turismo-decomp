// Hot batch 217: fifty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_217 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Objects compared by 0x088977E4 and 0x08898110: the 0x8C bytes at +0 and the 0x10 bytes at +0x8C must agree (0x08B36170 returns 0 for
// equal blocks); the byte-swapped word at +0x9C must agree; the 0x10 bytes at +0xA0 are compared when that word is nonzero or the
// byte-swapped word at +0xA4 is zero; the signed bytes at +0xB0 and +0xB1 must agree.
bool objects_match(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 left, u32 right) {
    if (call_set(rt, ctx, 0x08B36170u, {left, right, 0x8Cu}) != 0u) return false;
    if (call_set(rt, ctx, 0x08B36170u, {left + 0x8Cu, right + 0x8Cu, 0x10u}) != 0u) return false;
    const u32 left_flag = __builtin_bswap32(word(rt, left + 0x9Cu));
    if (left_flag != __builtin_bswap32(word(rt, right + 0x9Cu))) return false;
    const bool compare_block = left_flag != 0u || __builtin_bswap32(word(rt, left + 0xA4u)) == 0u;
    if (compare_block && call_set(rt, ctx, 0x08B36170u, {left + 0xA0u, right + 0xA0u, 0x10u}) != 0u) return false;
    if (load8(left + 0xB0u) != load8(right + 0xB0u)) return false;
    return load8(left + 0xB1u) == load8(right + 0xB1u);
}

// 0x088261CC and 0x08826700 (the query is 0x0885BCA8 / 0x0885C138): for a2 > 0, builds an object through 0x088248E4 into the slot at
// sp + 4 and takes its member at +0x14 (the slot is released, 0x08A5B9EC), calls the vtable slot +0x3C of the object at *a3 (a0 = that
// object) for a value, asks `query` (member, value), and hands {result sp, value, query result, v1 of the last call} to 0x08A5DEE8.
// The result is copied to a0 when it is not sp itself (0x08A5BAD8) and sp is released.
void init_member_copy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 query) {
    const u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder_pointer = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 result = frame.at(0u);
    call_set(rt, ctx, 0x088248E4u, {slot});
    const u32 object = word(rt, slot);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 member = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 holder = word(rt, holder_pointer);
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    const u32 vtable = word(rt, holder);
    const u32 value = call_set(rt, ctx, word(rt, vtable + 0x3Cu), {holder});
    const u32 query_result = call_set(rt, ctx, query, {member, value});
    call_set(rt, ctx, 0x08A5DEE8u, {result, value, query_result, ctx.gpr[3]});
    if (dest != result) call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, result)});
    call_set(rt, ctx, 0x08A5B9ECu, {result});
}

// 0x088A083C and 0x088A090C (offset 0x1C / 0x28): with p = [self+8] and q = [self+0xC], the vectors at p + offset and q + offset are
// copied to temporaries (B and A), B is passed to 0x08B4A5E8 with f12 = the float at self+0x10 and A with f12 = the float at self+0x14
// (kept in f20), D = B is passed with A to 0x08B4AA34, and 0x08BADADC gets {the word a1 stored at sp+0x30, D}. f20 is restored.
void vector_pair_op(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float saved_f20 = ctx.fpr[20];
    GuestFrame frame(ctx, 0x60u);
    const u32 temp_b = frame.at(0x0Cu);
    const u32 temp_a = frame.at(0u);
    const u32 temp_d = frame.at(0x18u);
    put(rt, frame.at(0x30u), out);
    const u32 p = word(rt, self + 8u);
    const u32 q = word(rt, self + 0xCu);
    const u32 vec_p = p + offset;
    const u32 vec_q = q + offset;
    ctx.fpr[12] = std::bit_cast<float>(word(rt, self + 0x10u));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, self + 0x14u));
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_b + k, word(rt, vec_p + k));
    call_set(rt, ctx, 0x08B4A5E8u, {temp_b, vec_p});
    ctx.fpr[12] = ctx.fpr[20];
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_a + k, word(rt, vec_q + k));
    call_set(rt, ctx, 0x08B4A5E8u, {temp_a, vec_p});
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_d + k, word(rt, temp_b + k));
    call_set(rt, ctx, 0x08B4AA34u, {temp_d, temp_d, temp_a});
    call_set(rt, ctx, 0x08BADADCu, {frame.at(0x30u), temp_d});
    ctx.fpr[20] = saved_f20;
}

// 0x08938428 and 0x089393B4 (the callee is 0x089383E4 / 0x08939370): a0 = self, a1 = table (a count byte, then bit fields), a2 = out.
// For each entry i the 4 bytes at data + ((bit < 0 ? bit + 7 : bit) >> 3) form a little-endian word, shifted right by the bit offset
// within the byte (((bit + sign) & 7) - sign, sign = 7 for a negative bit), and callee(self, value, out + i) returns the bit count
// the offset advances by. Returns the count (0 leaves the table unread).
u32 read_bit_fields(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 count = static_cast<u32>(load8(table));
    if (count == 0u) return 0u;
    const u32 data = table + 1u;
    u32 bit = 0u;
    for (u32 i = 0u; i < count; ++i) {
        const s32 signed_bit = static_cast<s32>(bit);
        const u32 base = data + static_cast<u32>((signed_bit < 0 ? signed_bit + 7 : signed_bit) >> 3);
        const u32 window = static_cast<u32>(load8(base)) | (static_cast<u32>(load8(base + 1u)) << 8) |
                           (static_cast<u32>(load8(base + 2u)) << 16) | (static_cast<u32>(load8(base + 3u)) << 24);
        const u32 sign = signed_bit < 0 ? 7u : 0u;
        const u32 shift = ((bit + sign) & 7u) - sign;
        const u32 value = window >> (shift & 31u);
        bit += call_set(rt, ctx, callee, {self, value, out + i});
    }
    return count;
}

// 0x08A29268 and 0x08A29338 (the getter is 0x08B1D900 / 0x08B1D860): for a1 > 0, the object at *a2 (the text 0x08CAB54C when it is null)
// calls its vtable slot +0xC into the slot sp + 8 (a0 = that slot, a1 = the object). When 0x08B1D7BC accepts the value there, the getter
// gives a result for 0x08A85B1C with the slot sp + 4; that result is copied to a0 when it is not the slot (0x08A5BAD8) and the slot is
// released (0x08A5B9EC). Then the word at sp + 8 minus 12 is released through 0x08B8542C with (word - 12, sp), unless it is the static
// sentinel 0x08D74FD0 or 0x08B60804 (word - 4, -1) returns a positive value.
void destroy_bound_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 getter) {
    const u32 dest = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 holder = ctx.gpr[6];
    if (count <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(8u);
    const u32 object = word(rt, holder);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAB54Cu});
    const u32 vtable = word(rt, object);
    call_set(rt, ctx, word(rt, vtable + 0xCu), {out, object});
    if (call_set(rt, ctx, 0x08B1D7BCu, {word(rt, out)}) != 0u) {
        const u32 value = call_set(rt, ctx, getter, {word(rt, out), 0u});
        const u32 slot = frame.at(4u);
        call_set(rt, ctx, 0x08A85B1Cu, {slot, value});
        if (dest != slot) call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, slot)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    }
    const u32 node = word(rt, out) - 0xCu;
    if (node == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {word(rt, out) - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
}

// Which value a bound member gets from the query: the raw v0, v0 != 0 (sltu), or the float f0 moved to f12 (the member's a1 kept).
enum class QueryUse { kRaw, kNonZero, kFloat };

// 0x08BFFAFC, 0x08C0AC4C, 0x08C0AE20 and 0x08C0AAE0 (each with its own build, make, text and query): for a2 > 0, builds an object through
// `build` into the slot sp + 4, takes the bound member of that object (the pointer or vtable offset at a0 = holder, adjusted by holder + 4:
// odd = vtable), makes a second object through `make` into sp (a3 as the argument), checks it against null (`text`), asks it through
// `query`, and calls the member with (self, the query value as chosen by `use`). Both slots are released (0x08A5B9EC).
void bound_member_with_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build, u32 make, u32 text, u32 query,
                             QueryUse use) {
    const u32 count = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    const u32 holder = ctx.gpr[8];
    const u32 pointer = word(rt, holder);
    const u32 adjustment = word(rt, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    u32 member = pointer;
    call_set(rt, ctx, build, {outer});
    const u32 self = word(rt, outer) + sra(adjustment, 1);
    if ((adjustment & 1u) != 0u) member = word(rt, word(rt, self) + pointer);
    call_set(rt, ctx, make, {frame.at(0u), argument});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {text});
    const u32 result = call_set(rt, ctx, query, {object});
    switch (use) {
    case QueryUse::kRaw:
        call_set(rt, ctx, member, {self, result});
        break;
    case QueryUse::kNonZero:
        call_set(rt, ctx, member, {self, result != 0u ? 1u : 0u});
        break;
    case QueryUse::kFloat:
        ctx.fpr[12] = ctx.fpr[0];
        call_set(rt, ctx, member, {self});
        break;
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {outer});
}
// 0x08BFE92C, 0x08C1D2DC and 0x08C35280 (one shape, three member calls): appends a node to the list at self. The flag a0 is 1
// when a1 is set or a2 is self + 4, else whether the first word of a3 is below the word at a2 + 0x10 (unsigned). A node of 0x18
// bytes is allocated (0x08A5BC20); when its + 0x10 part is non-null it is set up (0x08A6972C) and `member` is called on its + 0x14.
// Then 0x08B5F2B8 takes the flag, the node, a2 and self + 4; the list count at self + 0x14 goes up by one. v0 is the node.
void append_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 owner = self + 4u;
    u32 flag = 1u;
    if (ctx.gpr[5] == 0u && other != owner) {
        flag = word(rt, source) < word(rt, other + 0x10u) ? 1u : 0u;
    }
    ctx.gpr[4] = 0x18u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 result = ctx.gpr[2];
    const u32 node = result + 0x10u;
    ctx.gpr[5] = source;
    ctx.gpr[4] = node;
    if (node != 0u) {
        call_here(rt, ctx, 0x08A6972Cu);
        ctx.gpr[5] = source + 4u;
        ctx.gpr[4] = result + 0x14u;
        call_here(rt, ctx, member);
    }
    ctx.gpr[4] = flag;
    ctx.gpr[5] = result;
    ctx.gpr[6] = other;
    ctx.gpr[7] = owner;
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = result;
    ctx.gpr[3] = count;
}
// 0x088A8854 / 0x088A8924 / 0x088A89F4: the float-vector chain of the object at self + 4, at offset k (0x10, 0x1C, 0x28): three floats
// of the object at +k are copied to the frame, 0x08B4A5E8 is called with self's x (f12) and the frame vector, then 0x08B4A5E8 again with
// self's y (f12) and the sub-object's vector at +8 +k; the sum (vector at sp + 0x18) goes through 0x08B4AA34 and 0x08BADADC with the
// entry a1 stored at sp + 0x30.
void float_vector_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 k) {
    const u32 self = ctx.gpr[4];
    const u32 entry_a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 vec_a = frame.at(0xCu);
    const u32 vec_b = frame.at(0x18u);
    const u32 slot = frame.at(0x30u);
    put(rt, slot, entry_a1);
    const u32 object = word(rt, self + 4u);
    const u32 sub = word(rt, self + 8u);
    put_float(rt, vec_a, float_at(rt, object + k));
    put_float(rt, vec_a + 4u, float_at(rt, object + k + 4u));
    put_float(rt, vec_a + 8u, float_at(rt, object + k + 8u));
    ctx.gpr[4] = vec_a;
    ctx.gpr[5] = object + k;
    ctx.fpr[12] = float_at(rt, self + 0xCu);
    const float self_y = float_at(rt, self + 0x10u);
    call_here(rt, ctx, 0x08B4A5E8u);
    ctx.fpr[12] = self_y;
    ctx.gpr[4] = frame.at(0u);
    put_float(rt, frame.at(0u), float_at(rt, sub + k));
    put_float(rt, frame.at(4u), float_at(rt, sub + k + 4u));
    put_float(rt, frame.at(8u), float_at(rt, sub + k + 8u));
    call_here(rt, ctx, 0x08B4A5E8u);
    for (u32 i = 0u; i < 12u; i += 4u) put(rt, vec_b + i, word(rt, vec_a + i));
    ctx.gpr[4] = vec_b;
    ctx.gpr[5] = vec_b;
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4AA34u);
    ctx.gpr[5] = vec_b;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08BADADCu);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_217
} // namespace gt::game

#define HOT217(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_217::name, gt::ReturnKind::kind)
// HOT217(0x08BFE808u, func_08BFE808, Word);  // no comparable synthetic case yet
// HOT217(0x08C3A1A4u, func_08C3A1A4, Word);  // no comparable synthetic case yet
// HOT217(0x08C25B2Cu, func_08C25B2C, Word);  // no comparable synthetic case yet
// HOT217(0x0885C8A8u, func_0885C8A8, Word);  // no comparable synthetic case yet
// HOT217(0x0885FE4Cu, func_0885FE4C, Word);  // no comparable synthetic case yet
// HOT217(0x08878D44u, func_08878D44, Word);  // no comparable synthetic case yet
// HOT217(0x08A5B5C0u, func_08A5B5C0, Word);  // no comparable synthetic case yet
// HOT217(0x08AB7190u, func_08AB7190, Word);  // no comparable synthetic case yet
// HOT217(0x08ACBD20u, func_08ACBD20, Word);  // no comparable synthetic case yet
// HOT217(0x08AD2204u, func_08AD2204, Word);  // no comparable synthetic case yet
// HOT217(0x08B62934u, func_08B62934, Word);  // no comparable synthetic case yet
// HOT217(0x08BAB554u, func_08BAB554, Word);  // no comparable synthetic case yet
// HOT217(0x08BAC46Cu, func_08BAC46C, Word);  // no comparable synthetic case yet
// HOT217(0x08BDB598u, func_08BDB598, Word);  // no comparable synthetic case yet
// HOT217(0x08BF4814u, func_08BF4814, Word);  // no comparable synthetic case yet
// HOT217(0x08C4B43Cu, func_08C4B43C, Word);  // no comparable synthetic case yet
