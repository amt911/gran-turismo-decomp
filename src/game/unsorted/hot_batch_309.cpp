// Hot batch 309: ninety-four to ninety-eight-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and bridges, a child-state machine, stat counters, a name-match
// counter, a request dispatcher and a one-time event setup).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_309 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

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

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08A3972C (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CAD378, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08A3948C), 0x08B87108(object, 0x08CAD3C8, 0x08A392C8), 0x08B878E8(object, name, handler,
// handler) with 0x08CAD3D4 / 0x08A394CC and 0x08CAD3DC / 0x08A395B4, and 0x08B87108(object, name, handler) with 0x08CAD3E4 / 0x08A3927C,
// 0x08CAD3F0 / 0x08A396A4 and 0x08CAD400 / 0x08A39230.
void func_08A3972C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAD378u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A3948Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAD3C8u, 0x08A392C8u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CAD3D4u, 0x08A394CCu, 0x08A394CCu});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CAD3DCu, 0x08A395B4u, 0x08A395B4u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAD3E4u, 0x08A3927Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAD3F0u, 0x08A396A4u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAD400u, 0x08A39230u});
}
// 0x08A34BAC (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CACE80, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08A34788), 0x08B8A004(object, 0x08CF6F24, 0x08A3449C), 0x08B87108(object, name, handler)
// with 0x08CACE88 / 0x08A34450 and 0x08CACE90 / 0x08A34404, and 0x08B878E8(object, name, handler, handler) with 0x08CACE98 / 0x08A347FC,
// 0x08CACEA0 / 0x08A348C0 and 0x08CACEAC / 0x08A349BC.
void func_08A34BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CACE80u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A34788u});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A3449Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CACE88u, 0x08A34450u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CACE90u, 0x08A34404u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CACE98u, 0x08A347FCu, 0x08A347FCu});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CACEA0u, 0x08A348C0u, 0x08A348C0u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CACEACu, 0x08A349BCu, 0x08A349BCu});
}
// 0x0897ABF8 (a0 = the owner, a1 = a pointer, a2 = a count, a3 = a slot): a count below 2 (signed) returns at once. Otherwise
// 0x08A449B8(sp+0x10, a3 + 4) and 0x089C9C34(sp+0xC) fill two frame cells. Each cell's word must be non-null (0x08A5BB7C asserts
// otherwise), and the record at a3 must be non-null. Its virtual +0xC is called with the receiver cell sp+8, then 0x089C4BA8 gives a result
// from the cells and the record's +0x18 word. The receiver cell is released (0x08B60804 / 0x08B8542C) unless it is the empty header
// 0x08D74FD0, and the cells are released through 0x08A5B9EC, 0x08A85B1C and 0x08A5BAD8.
void func_0897ABF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {16u, 0x20u}, {31u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}});
    const u32 object = ctx.gpr[4];
    const u32 slot = ctx.gpr[7];
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 2 ? 1u : 0u;
    if (ctx.gpr[6] != 0u) return;

    const u32 out_a = frame.at(0x10u);
    const u32 out_b = frame.at(0xCu);
    ctx.gpr[4] = out_a;
    ctx.gpr[5] = slot + 4u;
    call_here(rt, ctx, 0x08A449B8u);
    ctx.gpr[4] = out_b;
    call_here(rt, ctx, 0x089C9C34u);

    const u32 cell_b = word(rt, out_b);
    if (cell_b == 0u) {
        ctx.gpr[4] = 0x08CA3268u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 record = word(rt, slot);
    if (record == 0u) {
        ctx.gpr[4] = 0x08CA2F84u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 receiver = frame.at(0x8u);
    ctx.gpr[4] = receiver;
    ctx.gpr[5] = record;
    call_here(rt, ctx, word(rt, word(rt, record) + 0xCu));

    u32 cell_a = word(rt, out_a);
    u32 mid = cell_a;
    if (cell_a == 0u) {
        ctx.gpr[4] = 0x08CA3274u;
        call_here(rt, ctx, 0x08A5BB7Cu);
        cell_a = word(rt, out_a);
    }
    mid = word(rt, mid + 0x14u);
    if (cell_a == 0u) {
        ctx.gpr[4] = 0x08CA3274u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = cell_b;
    ctx.gpr[5] = receiver;
    ctx.gpr[6] = mid;
    ctx.gpr[7] = word(rt, cell_a + 0x18u);
    call_here(rt, ctx, 0x089C4BA8u);
    const u32 result = ctx.gpr[2];

    const u32 handle = word(rt, receiver);
    const u32 header = handle - 0xCu;
    if (header != 0x08D74FD0u) {
        ctx.gpr[4] = handle - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = header;
            ctx.gpr[5] = frame.at(0x0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    const u32 out_c = frame.at(0x4u);
    ctx.gpr[4] = out_b;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[5] = result;
    ctx.gpr[4] = out_c;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, frame.at(0x4u));
    if (object != out_c) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_c;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x089A7414 (a0 = the owner, a1 = a second argument): 0x089A717C(a0, a1) gives an object, or 0 and nothing more. For an object, 0x08B344E0
// is called on the global 0x08CF4994 and the state at +0x18 (with the sub-state at +0x1C) moves on once: from 0 to 1, when the child at +0x20
// has no flag 0x40000 in its word at +0x60 (its virtual +0x1B0 is called first when the sub-state is 0), and from 2 to 3 the same way on the child
// at +0x24. The state is stored at +0x38 and, unless it is 3, 0x089A8978(a1, object) runs. The global is then tail-called through 0x08B3457C.
void func_089A7414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); G[18] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089A717Cu); G[17] = G[2]; if (G[2] != 0u) { G[19] = 0x08CF0000u; G[4] = 0x08CF4994u; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 0x18u); G[2] = 2u; if (G[3] == 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = 1u; if (G[3] == 0u) { G[4] = word(rt, G[16] + 0x20u); G[3] = 1u; put(rt, G[16] + 0x1Cu, G[3]); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1B0u); call_here(rt, ctx, G[2]); } G[3] = word(rt, G[16] + 0x1Cu); G[2] = 1u; } if (G[3] == G[2]) { G[2] = word(rt, G[16] + 0x20u); bool ok = true; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x60u); G[3] = 0x40000u; G[2] &= G[3]; ok = G[2] == 0u; } if (ok) { G[3] = 1u; put(rt, G[16] + 0x18u, G[3]); put(rt, G[16] + 0x1Cu, 0u); } else G[3] = word(rt, G[16] + 0x18u); } else G[3] = word(rt, G[16] + 0x18u);  } else if (G[3] == G[2]) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = 1u; if (G[3] == 0u) { G[4] = word(rt, G[16] + 0x24u); G[3] = 1u; put(rt, G[16] + 0x1Cu, G[3]); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1B0u); call_here(rt, ctx, G[2]); } G[3] = word(rt, G[16] + 0x1Cu); G[2] = 1u; } if (G[3] == G[2]) { G[2] = word(rt, G[16] + 0x24u); bool ok = true; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x60u); G[3] = 0x40000u; G[2] &= G[3]; ok = G[2] == 0u; } if (ok) { G[3] = 3u; G[2] = 2u; put(rt, G[16] + 0x1Cu, G[2]); put(rt, G[16] + 0x18u, G[3]); } else G[3] = word(rt, G[16] + 0x18u); } else G[3] = word(rt, G[16] + 0x18u);  } G[2] = 3u; put(rt, G[16] + 0x38u, G[3]); if (G[3] != G[2]) { G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x089A8978u); } G[4] = 0x08CF4994u; tail = true; } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); } if (tail) jump(ctx, 0x08B3457Cu); } } }
// Releases a handle the way the asm does: the empty header 0x08D74FD0 (the handle minus 0xC) is skipped; otherwise 0x08B60804(handle - 4, -1)
// drops a count and, with none left (v0 <= 0), 0x08B8542C(header, out) frees it.
static void release_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 handle, u32 out) {
    const u32 header = handle - 0xCu;
    if (header == 0x08D74FD0u) return;
    ctx.gpr[4] = handle - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B60804u);
    if (static_cast<s32>(ctx.gpr[2]) <= 0) {
        ctx.gpr[4] = header;
        ctx.gpr[5] = out;
        call_here(rt, ctx, 0x08B8542Cu);
    }
}

// The body shared by 0x08AA53C4 and 0x08AA575C (they differ only in the call to `target`): the record at the table's first word has its
// virtual +0xC called with sp+0xC; the table's second word has its virtual +0xC called with sp+0x10; then `target(sp+4, sp+0xC, sp+0x10)`
// and 0x08A6D2D4(sp+4) fill sp+8 for the object, which is released and freed with 0x08A5BAD8 / 0x08A5B9EC and the three cells.
static void pair_visit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 object, u32 table, u32 target) {
    const u32 first = word(rt, table);
    if (first == 0u) {
        ctx.gpr[4] = 0x08CB2CD4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 out_c = frame.at(0xCu);
    ctx.gpr[4] = out_c;
    ctx.gpr[5] = first;
    call_here(rt, ctx, word(rt, word(rt, first) + 0xCu));

    const u32 second = word(rt, table + 4u);
    if (second == 0u) {
        ctx.gpr[4] = 0x08CB2CD4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 out_a = frame.at(0x10u);
    ctx.gpr[4] = out_a;
    ctx.gpr[5] = second;
    call_here(rt, ctx, word(rt, word(rt, second) + 0xCu));

    const u32 out_b = frame.at(0x4u);
    ctx.gpr[4] = out_b;
    ctx.gpr[5] = out_c;
    ctx.gpr[6] = out_a;
    call_here(rt, ctx, target);

    const u32 out_d = frame.at(0x8u);
    ctx.gpr[4] = out_d;
    ctx.gpr[5] = out_b;
    call_here(rt, ctx, 0x08A6D2D4u);

    ctx.gpr[5] = word(rt, out_d);
    if (object != out_d) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_d;
    call_here(rt, ctx, 0x08A5B9ECu);
    release_handle(rt, ctx, word(rt, out_b), frame.at(0x2u));
    release_handle(rt, ctx, word(rt, out_a), frame.at(0x1u));
    release_handle(rt, ctx, word(rt, out_c), frame.at(0x0u));
}

// 0x08AA53C4 (a0 = the object, a1 = the mode, a2 = a table of two records): for mode 2 (v0 = 2 otherwise) the pair is visited with
// 0x08AA51E0 as the middle call (see pair_visit).
void func_08AA53C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {31u, 0x30u}, {19u, 0x2Cu}, {16u, 0x20u}});
    ctx.gpr[2] = 2u;
    if (ctx.gpr[5] != 2u) return;
    pair_visit(rt, ctx, frame, ctx.gpr[4], ctx.gpr[6], 0x08AA51E0u);
}
// 0x08AA575C (a0 = the object, a1 = the mode, a2 = a table of two records): as 0x08AA53C4, with 0x08AA553C as the middle call (see pair_visit).
void func_08AA575C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {31u, 0x30u}, {19u, 0x2Cu}, {16u, 0x20u}});
    ctx.gpr[2] = 2u;
    if (ctx.gpr[5] != 2u) return;
    pair_visit(rt, ctx, frame, ctx.gpr[4], ctx.gpr[6], 0x08AA553Cu);
}
// 0x08A7FA70 (a0 = the object, a1 = a second argument): 0x08AAB5DC(sp+0xC, a1) and 0x08A9DD14(sp+8) fill the first cells; the record in
// sp+8 must be non-null (0x08A5BB7C asserts otherwise) and gives 0x08A9BC30's result, which goes to 0x08A7C0F0 with sp+0x10. Then 0x08AABA8C,
// 0x08A7F8E8 and 0x08AAB710 run on the cells, and 0x08AABA8C returns the value 0x08AAB540 and 0x08B88F44 use. The cells are released
// (0x08B60804 / 0x08B8542C) unless they hold the empty header 0x08D74FD0. Returns the object.
void func_08A7FA70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {17u, 0x24u}, {31u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 out_a = frame.at(0x4u);
    const u32 out_b = frame.at(0x8u);
    const u32 out_c = frame.at(0xCu);
    const u32 out_d = frame.at(0x10u);

    ctx.gpr[4] = out_c;
    call_here(rt, ctx, 0x08AAB5DCu);
    ctx.gpr[4] = out_b;
    call_here(rt, ctx, 0x08A9DD14u);

    const u32 record = word(rt, out_b);
    if (record == 0u) {
        ctx.gpr[4] = 0x08CB1348u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08A9BC30u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = out_d;
    call_here(rt, ctx, 0x08A7C0F0u);
    ctx.gpr[4] = out_b;
    call_here(rt, ctx, 0x08A5B9ECu);

    ctx.gpr[4] = out_c;
    ctx.gpr[5] = 0x08CB14A8u;
    call_here(rt, ctx, 0x08AABA8Cu);
    const u32 chosen = ctx.gpr[2];
    ctx.gpr[6] = word(rt, out_d);
    ctx.gpr[4] = out_a;
    ctx.gpr[5] = argument;
    ctx.gpr[7] = 0x08CB14B4u;
    call_here(rt, ctx, 0x08A7F8E8u);
    ctx.gpr[4] = chosen;
    ctx.gpr[5] = out_a;
    call_here(rt, ctx, 0x08AAB710u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = 0x08CB14B8u;
    call_here(rt, ctx, 0x08AABA8Cu);

    release_handle(rt, ctx, word(rt, out_a), frame.at(0x1u));

    ctx.gpr[4] = out_c;
    call_here(rt, ctx, 0x08AAB540u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B88F44u);
    ctx.gpr[4] = out_d;
    call_here(rt, ctx, 0x08A5B9ECu);

    release_handle(rt, ctx, word(rt, out_c), frame.at(0x0u));
    ctx.gpr[2] = object;
}
// 0x08806730 (a0 = the object, a1 = a second argument, a3 = a record whose words +0 and +4 are objects; virtual +0x3C is their first method):
// for a2 >= 2 (signed) the first object's method gives a value and the second object's method a rank, and 0x08A57854(sp+4, a1)
// fills sp+4. The sp+4 cell's word (non-null, 0x08C97DD8 / 0x08C97DBC assert) picks a target cell (its +0x1C, or else the +0x18 cell's +0xC);
// the target's first word takes the value when it is negative or larger, and its second word takes the rank when that is smaller.
// The result (0 / 1 / 3 flags) goes to 0x08A85B1C with sp+0, and sp+0 is released as in the other functions. Returns nothing new (v0 is the last call's).
void func_08806730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x28u}, {19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x2Cu}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 second_arg = ctx.gpr[5];
    const u32 record = ctx.gpr[7];
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 2 ? 1u : 0u;
    if (ctx.gpr[6] != 0u) return;

    const u32 first_obj = word(rt, record);
    if (first_obj == 0u) {
        ctx.gpr[4] = 0x08C97DA8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = first_obj;
    call_here(rt, ctx, word(rt, word(rt, first_obj) + 0x3Cu));
    const u32 value = ctx.gpr[2];

    const u32 second_obj = word(rt, record + 4u);
    if (second_obj == 0u) {
        ctx.gpr[4] = 0x08C97DA8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = second_obj;
    call_here(rt, ctx, word(rt, word(rt, second_obj) + 0x3Cu));
    const u32 rank = ctx.gpr[2];  // kept in s5 in the delay slot of the next call (08806794), not that call's v0
    const u32 out_a = frame.at(0x4u);
    ctx.gpr[4] = out_a;
    ctx.gpr[5] = second_arg;
    call_here(rt, ctx, 0x08A57854u);

    const u32 cell = word(rt, out_a);
    if (cell == 0u) {
        ctx.gpr[4] = 0x08C97DD8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    u32 target = word(rt, cell + 0x1Cu);
    if (target == 0u) {
        const u32 alt = word(rt, cell + 0x18u);
        if (alt == 0u) {
            ctx.gpr[4] = 0x08C97DBCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        target = word(rt, alt + 0xCu);
    }
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);

    u32 flag_a = 0u;
    const u32 old_value = word(rt, target);
    if (static_cast<s32>(old_value) < 0) {
        flag_a = 1u;
        put(rt, target, value);
    } else if (static_cast<s32>(value) < 0) {
        flag_a = 0u;
    } else if (static_cast<s32>(value) < static_cast<s32>(old_value)) {
        flag_a = 1u;
        put(rt, target, value);
    }

    u32 flag_b = 0u;
    if (static_cast<s32>(rank) < static_cast<s32>(word(rt, target + 4u))) {
        put(rt, target + 4u, rank);
        flag_b = 1u;
    }

    u32 mode = flag_a != 0u ? 3u : 0u;
    if (flag_b != 0u) mode |= 1u;
    const u32 out_e = frame.at(0x0u);
    ctx.gpr[4] = out_e;
    ctx.gpr[5] = mode;
    call_here(rt, ctx, 0x08A85B1Cu);

    ctx.gpr[5] = word(rt, out_e);
    if (object != out_e) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_e;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08840D84 (a0 = the object, a1 = a count, a2 = a pointer to an object whose virtual +0xC fills sp+8): for a count above 0 (signed), 0x08931090
// gives n and 0x08A98C1C(sp+0xC, n) runs. For each i below n, 0x0893119C(i, sp+0x14, 0x40) gives a value; when it is not negative, 0x08930170
// and 0x08A5DEE8 fill sp+0x10, 0x0883B7F8(1, sp+0x10) runs, and 0x08B35FD8(the sp+8 handle, its result) counts a zero result. The count goes
// to 0x08A85B1C(sp+4, count), the object's +4 cell is released as in the other functions (0x08A5BAD8 unless it is the object), and the sp+8 handle
// is released through 0x08B60804 / 0x08B8542C unless it is the empty header 0x08D74FD0.
void func_08840D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x74u}, {31u, 0x7Cu}, {22u, 0x78u}, {20u, 0x70u}, {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const u32 object = ctx.gpr[4];
    if (static_cast<s32>(ctx.gpr[5]) <= 0) return;

    const u32 out_handle = frame.at(0x8u);
    const u32 out_count = frame.at(0xCu);
    const u32 out_a = frame.at(0x4u);
    const u32 out_key = frame.at(0x14u);
    const u32 out_val = frame.at(0x10u);

    const u32 record = word(rt, ctx.gpr[6]);
    if (record == 0u) {
        ctx.gpr[4] = 0x08C9BD48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[5] = record;
    ctx.gpr[4] = out_handle;
    call_here(rt, ctx, word(rt, word(rt, record) + 0xCu));
    call_here(rt, ctx, 0x08931090u);
    const u32 count = ctx.gpr[2];
    ctx.gpr[4] = out_count;
    ctx.gpr[5] = count;
    call_here(rt, ctx, 0x08A98C1Cu);

    u32 zeros = 0u;
    if (static_cast<s32>(count) > 0) {
        u32 i = 0u;
        do {
            ctx.gpr[4] = i;
            ctx.gpr[5] = out_key;
            ctx.gpr[6] = 0x40u;
            call_here(rt, ctx, 0x0893119Cu);
            i += 1u;
            if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                ctx.gpr[4] = out_key;
                call_here(rt, ctx, 0x08930170u);
                ctx.gpr[6] = ctx.gpr[2];
                ctx.gpr[7] = ctx.gpr[3];
                ctx.gpr[4] = out_val;
                call_here(rt, ctx, 0x08A5DEE8u);
                ctx.gpr[4] = 1u;
                ctx.gpr[5] = out_val;
                call_here(rt, ctx, 0x0883B7F8u);
                ctx.gpr[4] = word(rt, out_handle);
                ctx.gpr[5] = ctx.gpr[2];
                call_here(rt, ctx, 0x08B35FD8u);
                if (ctx.gpr[2] == 0u) zeros += 1u;
                ctx.gpr[4] = out_val;
                call_here(rt, ctx, 0x08A5B9ECu);
            }
        } while (count != i);
    }

    ctx.gpr[5] = zeros;
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, out_a);
    if (object != out_a) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = out_count;
    call_here(rt, ctx, 0x08A5B9ECu);
    release_handle(rt, ctx, word(rt, out_handle), frame.at(0x0u));
}
// 0x08830D6C (a0 = the object, a2 = a count, a3 = a pointer to an object): for a count above 0 (signed), 0x088297A8(sp+8, a1) fills sp+8 and
// the object there gives a value through 0x088294D0; 0x08A5B9EC releases sp+8. The pointer's object is checked (0x08C9A2B4 asserts) and
// 0x08A6BF34 / 0x08A76F20 decide whether it is a string. A string is formatted through its virtual +0xC and 0x08931014, its cell is released
// (0x08B60804 / 0x08B8542C) unless it is the empty header 0x08D74FD0; otherwise its virtual +0x50 gives the pair. 0x0885FD54 gives a value
// that 0x08A97A6C stores in sp+4, which is released with the object's cells as in the other functions.
void func_08830D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 pointer = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;

    const u32 out_s = frame.at(0x8u);
    const u32 out_c = frame.at(0xCu);
    const u32 out_a = frame.at(0x4u);
    // The callees spill s0-s4 on the stack, where later stale reads find them: keep the original's values.
    ctx.gpr[19] = object;
    ctx.gpr[17] = pointer;
    ctx.gpr[18] = out_s;
    ctx.gpr[4] = out_s;
    call_here(rt, ctx, 0x088297A8u);
    const u32 first = word(rt, out_s);
    if (first == 0u) {
        ctx.gpr[4] = 0x08C9A2F8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[16] = first;
    ctx.gpr[4] = first;
    call_here(rt, ctx, 0x088294D0u);
    const u32 key = ctx.gpr[2];
    ctx.gpr[20] = key;
    ctx.gpr[4] = out_s;
    call_here(rt, ctx, 0x08A5B9ECu);

    const u32 probe = word(rt, pointer);
    ctx.gpr[16] = probe;
    ctx.gpr[4] = 0x08CA0000u;
    if (probe == 0u) {
        ctx.gpr[4] = 0x08C9A2B4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    call_here(rt, ctx, 0x08A6BF34u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = probe;
    call_here(rt, ctx, 0x08A76F20u);
    const bool str = ctx.gpr[2] != 0u;
    const u32 owner = word(rt, pointer);
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08C9A2B4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 owner_class = word(rt, owner);
    ctx.gpr[3] = owner_class;  // a virtual that does not set v1 leaves the class as the pair's second word

    u32 value = 0u;
    u32 value_class = 0u;
    if (str) {
        ctx.gpr[5] = owner;
        ctx.gpr[4] = out_c;
        call_here(rt, ctx, word(rt, owner_class + 0xCu));
        ctx.gpr[4] = word(rt, out_c);
        call_here(rt, ctx, 0x08931014u);
        ctx.gpr[4] = word(rt, out_c);
        value = ctx.gpr[2];
        value_class = ctx.gpr[3];
        ctx.gpr[16] = value;
        ctx.gpr[17] = value_class;
        ctx.gpr[18] = ctx.gpr[4] - 12u;
        release_handle(rt, ctx, ctx.gpr[4], frame.at(0x0u));
    } else {
        ctx.gpr[4] = owner;
        call_here(rt, ctx, word(rt, owner_class + 0x50u));
        value = ctx.gpr[2];
        value_class = ctx.gpr[3];
        ctx.gpr[16] = value;
        ctx.gpr[17] = value_class;
    }

    ctx.gpr[4] = key;
    ctx.gpr[6] = value;
    ctx.gpr[7] = value_class;
    call_here(rt, ctx, 0x0885FD54u);
    ctx.gpr[16] = out_a;
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[5] = word(rt, out_a);
    if (object != out_a) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x0888D088 (a0 = the object, a1 = an index, a2 = a key, a3 = a limit, t0 = a byte): 0x0889410C(the word at +0xC) gives an entry whose kind
// word picks the test: kind 1 takes the first non-zero of its +0xC / +0x8 / +0x4 words below the limit (unsigned); kind 2 first calls
// 0x088DA1C8(the word at +4, key) and tests that count + 1 against the same words (signed); kind 4 calls 0x088CEF68 on the word at +4 +0x628
// when it is not zero and tests it against the words (signed). The chosen method is the object's virtual +0x70 (with t1 = 0) or +0x6C (with
// t1 = the byte) on the object at +0, called with the index and the key cell sp+0.
void func_0888D088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}});
    const u32 wanted = ctx.gpr[8] & 0xFFu;
    const u32 limit = ctx.gpr[7];
    const u32 index = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = word(rt, self + 0xCu);
    call_here(rt, ctx, 0x0889410Cu);
    store16(frame.at(0u), key);
    const u32 entry = ctx.gpr[2];
    const u32 kind = word(rt, entry);

    bool use70 = false;
    if (kind == 1u) {
        u32 n = word(rt, entry + 0xCu);
        if (n == 0u) n = word(rt, entry + 0x8u);
        if (n == 0u) n = word(rt, entry + 0x4u);
        use70 = n != 0u && n < limit;
    } else if (kind == 2u) {
        ctx.gpr[4] = word(rt, self + 0x4u);
        ctx.gpr[5] = key;
        call_here(rt, ctx, 0x088DA1C8u);
        const u32 count_plus_one = ctx.gpr[2] + 1u;
        u32 n = word(rt, entry + 0xCu);
        if (n == 0u) {
            n = word(rt, entry + 0x8u);
            if (n == 0u) n = word(rt, entry + 0x4u);
        }
        if (static_cast<s32>(n) > 0) use70 = static_cast<s32>(n) < static_cast<s32>(count_plus_one);
    } else if (kind == 4u) {
        const u32 inner = word(rt, word(rt, self + 0x4u) + 0x628u);
        u32 q = 0u;
        if (inner != 0u) {
            ctx.gpr[4] = inner;
            call_here(rt, ctx, 0x088CEF68u);
            q = ctx.gpr[2];
        }
        u32 n = word(rt, entry + 0xCu);
        if (n == 0u) {
            n = word(rt, entry + 0x8u);
            if (n == 0u) n = word(rt, entry + 0x4u);
        }
        if (static_cast<s32>(n) > 0) use70 = static_cast<s32>(q) < static_cast<s32>(n);
    }

    const u32 object = word(rt, self);
    const u32 method = word(rt, object + (use70 ? 0x70u : 0x6Cu));
    ctx.gpr[2] = object;
    ctx.gpr[4] = self;
    ctx.gpr[5] = index;
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = 1u;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = use70 ? 0u : wanted;
    call_here(rt, ctx, method);
}
// 0x088EBD38 (a0 = the object): once (the flag at +0x588 is 0), four children of the object at +0x538 each give a method result stored at
// +0x578, +0x580, +0x57C and +0x584, with the global 0x08CDD564 / 0x08CDD3E8 / 0x08CDD3CC / 0x08CDD3B0 as the argument. Then a record built on
// the frame (0x08CA0B24 with the word at 0x08CE9C54, and 0x08CA0B34 with the word at +0x590) is passed to the methods at +0x7C, and the results
// are stored at 0x08CDD3AC and +0x58C. The flag is set to 1 and the function returns 1.
void func_088EBD38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[5] = 0x08CDD564u;
    ctx.gpr[6] = object;
    if (load8(object + 0x588u) == 0u) {
        const u32 first_child = word(rt, object + 0x538u);
        ctx.gpr[4] = first_child;
        call_here(rt, ctx, word(rt, word(rt, first_child) + 0x78u));
        put(rt, object + 0x578u, ctx.gpr[2]);

        ctx.gpr[5] = 0x08CDD3E8u;
        const u32 second_child = word(rt, object + 0x538u);
        ctx.gpr[4] = second_child;
        ctx.gpr[6] = object;
        call_here(rt, ctx, word(rt, word(rt, second_child) + 0x78u));
        put(rt, object + 0x580u, ctx.gpr[2]);

        ctx.gpr[5] = 0x08CDD3CCu;
        const u32 third_child = word(rt, object + 0x538u);
        ctx.gpr[4] = third_child;
        ctx.gpr[6] = object;
        call_here(rt, ctx, word(rt, word(rt, third_child) + 0x7Cu));
        put(rt, object + 0x57Cu, ctx.gpr[2]);

        ctx.gpr[5] = 0x08CDD3B0u;
        const u32 fourth_child = word(rt, object + 0x538u);
        ctx.gpr[4] = fourth_child;
        ctx.gpr[6] = object;
        call_here(rt, ctx, word(rt, word(rt, fourth_child) + 0x7Cu));
        put(rt, object + 0x584u, ctx.gpr[2]);

        ctx.gpr[8] = 1u;
        const u32 global_word = word(rt, 0x08CE9C54u);
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = object;
        if (global_word != 0u) {
            const u32 owner = word(rt, object + 0x538u);
            put(rt, frame.at(0u), 0x08CA0B24u);
            put(rt, frame.at(4u), global_word);
            put(rt, frame.at(8u), 0x3E8u);
            put(rt, frame.at(0xCu), 6u);
            store8(frame.at(0x11u), ctx.gpr[8]);
            store8(frame.at(0x10u), ctx.gpr[8]);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            ctx.gpr[4] = owner;
            call_here(rt, ctx, word(rt, word(rt, owner) + 0x7Cu));
            put(rt, 0x08CDD3ACu, ctx.gpr[2]);
        }

        const u32 detail = word(rt, object + 0x590u);
        ctx.gpr[4] = detail;
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = object;
        if (detail != 0u) {
            const u32 tail_word = word(rt, object + 0x594u);
            const u32 owner = word(rt, object + 0x538u);
            put(rt, frame.at(0u), 0x08CA0B34u);
            put(rt, frame.at(4u), detail);
            put(rt, frame.at(8u), tail_word);
            put(rt, frame.at(0xCu), 9u);
            store8(frame.at(0x10u), 0u);
            store8(frame.at(0x11u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            ctx.gpr[4] = owner;
            call_here(rt, ctx, word(rt, word(rt, owner) + 0x7Cu));
            put(rt, object + 0x58Cu, ctx.gpr[2]);
        }
    }
    store8(object + 0x588u, 1u);
    ctx.gpr[2] = 1u;
}
// 0x08A14980 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CA9A6C, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A2A110() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08A14940) and 0x08B87108(object, name, handler) for 0x08CA9AAC / 0x08A14FF0, 0x08CA9AB8 /
// 0x08A146EC, 0x08CA9AC4 / 0x08A14650, 0x08CA9AD0 / 0x08A1503C, 0x08CA9AE0 / 0x08A1511C, 0x08CA9AE8 / 0x08A1424C and 0x08CA9AF0 / 0x08A14254.
void func_08A14980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CA9A6Cu, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A2A110u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A14940u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AACu, 0x08A14FF0u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AB8u, 0x08A146ECu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AC4u, 0x08A14650u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AD0u, 0x08A1503Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AE0u, 0x08A1511Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AE8u, 0x08A1424Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA9AF0u, 0x08A14254u});
}
// The body shared by 0x08A6ED00 and 0x08A6EE88 (their asm is the same). For a count above 0 (signed): the word at `pointer` (non-null, 0x08CB06B8
// asserts) is an object whose virtual +0xC fills sp+8; the word at `second_pointer` (also non-null) is one whose +0xC fills sp+0xC. For a count of at least 2
// the word at second_pointer +4 gives a value through its virtual +0x3C. 0x08B8D750(sp+8, the sp+0xC word, the value, the word before that word) gives
// the result, the sp+0xC and sp+8 handles are released (0x08B60804 / 0x08B8542C), and the result goes to 0x08A85B1C(sp+4, result) with the sp+4 cell
// released as in the other functions. For a count of 0 or less the result is -1.
static void scan_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 object, u32 pointer, u32 count, u32 second_pointer) {
    const u32 out_a = frame.at(0x4u);
    const u32 out_b = frame.at(0x8u);
    const u32 out_c = frame.at(0xCu);
    u32 result = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        const u32 first = word(rt, pointer);
        if (first == 0u) {
            ctx.gpr[4] = 0x08CB06B8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = out_b;
        ctx.gpr[5] = first;
        call_here(rt, ctx, word(rt, word(rt, first) + 0xCu));

        const u32 second = word(rt, second_pointer);
        if (second == 0u) {
            ctx.gpr[4] = 0x08CB06B8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = out_c;
        ctx.gpr[5] = second;
        call_here(rt, ctx, word(rt, word(rt, second) + 0xCu));

        ctx.gpr[6] = 0u;
        if (static_cast<s32>(count) >= 2) {
            const u32 third = word(rt, second_pointer + 4u);
            if (third == 0u) {
                ctx.gpr[4] = 0x08CB06B8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = third;
            call_here(rt, ctx, word(rt, word(rt, third) + 0x3Cu));
            ctx.gpr[6] = ctx.gpr[2];
        }
        ctx.gpr[5] = word(rt, out_c);
        ctx.gpr[4] = out_b;
        ctx.gpr[7] = word(rt, ctx.gpr[5] - 0xCu);
        call_here(rt, ctx, 0x08B8D750u);
        result = ctx.gpr[2];

        release_handle(rt, ctx, word(rt, out_c), frame.at(0x1u));
        release_handle(rt, ctx, word(rt, out_b), frame.at(0x0u));
    }
    ctx.gpr[5] = result;
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, out_a);
    if (object != out_a) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out_a;
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A6ED00 (a0 = the object, a1 = a pointer, a2 = a count, a3 = a second pointer): see scan_pair.
void func_08A6ED00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x24u}, {16u, 0x10u}});
    scan_pair(rt, ctx, frame, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]);
}
// 0x08A6EE88 (a0 = the object, a1 = a pointer, a2 = a count, a3 = a second pointer): the same body as 0x08A6ED00 (see scan_pair).
void func_08A6EE88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x24u}, {16u, 0x10u}});
    scan_pair(rt, ctx, frame, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_309
} // namespace gt::game

#define HOT309(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_309::name, gt::ReturnKind::kind)
HOT309(0x08A3972Cu, func_08A3972C, Word);
HOT309(0x08A34BACu, func_08A34BAC, Word);
HOT309(0x0897ABF8u, func_0897ABF8, Word);
HOT309(0x089A7414u, func_089A7414, Word);
HOT309(0x08AA53C4u, func_08AA53C4, Word);
HOT309(0x08AA575Cu, func_08AA575C, Word);
HOT309(0x08A7FA70u, func_08A7FA70, Word);
HOT309(0x08806730u, func_08806730, Word);
HOT309(0x08840D84u, func_08840D84, Word);
HOT309(0x08830D6Cu, func_08830D6C, Word);
HOT309(0x0888D088u, func_0888D088, Word);
HOT309(0x088EBD38u, func_088EBD38, Word);
HOT309(0x08A14980u, func_08A14980, Word);
HOT309(0x08A6ED00u, func_08A6ED00, Word);
HOT309(0x08A6EE88u, func_08A6EE88, Word);
