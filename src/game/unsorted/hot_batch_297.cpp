// Hot batch 297: seventy-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a cost product, a spline sample, a code-table search, a capped 64-bit read and state resets).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_297 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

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

// The body of 0x088D12AC after its early-out (self+0x18 zero): looks up the record for (owner, key) and, when its count is above
// zero and self's float passes a ratio test on that count, clears the +0x10 word of the records it finds. Returns v0 as the asm does.
u32 scan_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self, u32 owner, u32 key, u32 target) {
    const u32 pending = word(rt, self + 0x18u);
    if (pending != 0u) return pending;
    const u32 record = call_set(rt, ctx, 0x088DA588u, {owner, key});
    if (record == 0u) return 0u;
    const u32 count = word(rt, record + 0x10u);
    if (static_cast<s32>(count) <= 0) return count;
    ctx.fpr[12] = 0.0f;
    ctx.fpr[13] = float_at(rt, self);
    const u32 status = call_set(rt, ctx, 0x088FB100u, {target, 0u});
    // The count is read again after the call, as the asm does.
    const float scaled = (static_cast<float>(static_cast<s32>(word(rt, record + 0x10u))) / 3.6f) * 3.0f;
    if (!(ctx.fpr[0] <= scaled)) return status;
    const u32 first = call_set(rt, ctx, 0x088D6358u, {owner + 4u});
    ctx.gpr[3] = 1u;
    if (first == 1u) {
        put(rt, record + 0x10u, 0u);
        return 1u;
    }
    const u32 second = call_set(rt, ctx, 0x088D6358u, {owner + 4u});
    ctx.gpr[3] = 6u;
    if (second != 6u) return second;
    if (call_set(rt, ctx, 0x088DB2C8u, {owner, key}) == 0u) return 0u;
    const u32 n = call_set(rt, ctx, 0x088D9F80u, {owner});
    if (static_cast<s32>(n) <= 0) return n;
    u32 last = 0u;
    for (u32 i = 0u; i < n; ++i) {
        last = call_set(rt, ctx, 0x088DA588u, {owner, i});
        if (last != 0u) put(rt, last + 0x10u, 0u);
    }
    return last;
}

// Binary search of a code table at `base` (`count` rows of 8 bytes, sorted by (length, code): length byte at +0, value byte at
// +1, code word at +4) for (length, code). On a hit `value` is the row's value byte. `probed` gets the value byte of each row read.
bool find_code_row(psprecomp::Runtime &rt, u32 base, u32 count, u32 length, u32 code, u32 &value, u32 &probed) {
    u32 low = 0xFFFFFFFFu;
    u32 high = count;
    while (true) {
        const u32 mid = sra(low + high, 1u);
        const u32 row = base + (mid << 3u);
        const u32 row_length = static_cast<u32>(load8(row));
        const u32 row_code = word(rt, row + 4u);
        const u32 row_value = static_cast<u32>(load8(row + 1u));
        probed = row_value;
        if (row_length == length && row_code == code) {
            value = row_value;
            return true;
        }
        const bool below = row_length < length || (row_length == length && row_code < code);
        if (below) low = mid;
        else high = mid;
        if (high == low + 1u) return false;
    }
}

// The code search shared by 0x089382B0 and 0x0893923C (they differ only in the table and row offsets of self). For each length
// from 9 to 32 the code is the low `length` bits of a1; the first length whose (length, code) row exists stores that row's value
// byte at a2 and returns the length. Otherwise it returns 0. v1 is the value byte of the last row read.
u32 search_code_table(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self, u32 table_at, u32 base_at) {
    const u32 bits = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 count = word(rt, word(rt, self + table_at) + 4u);
    const u32 base = word(rt, self + base_at);
    u32 probed = 0u;
    for (u32 length = 9u; length < 0x21u; ++length) {
        const u32 code = bits & ((1u << (length & 31u)) - 1u);
        u32 value = 0u;
        if (find_code_row(rt, base, count, length, code, value, probed)) {
            store8(out, value);
            ctx.gpr[3] = probed;
            return length;
        }
    }
    ctx.gpr[3] = probed;
    return 0u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_297
} // namespace gt::game

#define HOT297(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_297::name, gt::ReturnKind::kind)
// HOT297(0x088CFB14u, func_088CFB14, Float);  // no comparable synthetic case yet
// HOT297(0x088DE740u, func_088DE740, Word);  // no comparable synthetic case yet
// HOT297(0x088EAC34u, func_088EAC34, Word);  // no comparable synthetic case yet
