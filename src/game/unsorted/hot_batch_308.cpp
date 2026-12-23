// Hot batch 308: ninety to ninety-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and bridges, child-object classifiers, a name collector, a node
// builder, resource-chunk readers and name comparisons).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_308 {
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

// 0x08845F08 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08C9CA90, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08846234), 0x08B87108(object, 0x08C9CACC, 0x08845910) and 0x08B878E8(object, name, handler,
// handler) with 0x08C9CAD8 / 0x08845BA8, 0x08C9CAE4 / 0x088467D4, 0x08C9CAF4 / 0x08845CB0 and 0x08C9CB08 / 0x088464EC.
void func_08845F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08C9CA90u, frame.at(0x1u)});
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
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08846234u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08C9CACCu, 0x08845910u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08C9CAD8u, 0x08845BA8u, 0x08845BA8u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08C9CAE4u, 0x088467D4u, 0x088467D4u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08C9CAF4u, 0x08845CB0u, 0x08845CB0u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08C9CB08u, 0x088464ECu, 0x088464ECu});
}
// One candidate of 0x089939D4: puts `candidate` into the object's slot at `slot` when the slot is empty and the record
// 0x08A7BCC0 gives for it has the same first word as the frame cell `cell`.
bool fill_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 slot, u32 candidate, u32 cell) {
    if (word(rt, object + slot) != 0u) return false;
    const u32 record = call_set(rt, ctx, 0x08A7BCC0u, {candidate});
    if (word(rt, record) != word(rt, cell)) return false;
    put(rt, object + slot, candidate);
    return true;
}

// 0x089939D4 (a0 = the object, a1 = the entry to skip): clears the object's slots +0x138, +0x13C, +0x140, then walks the
// list at +0xF4 and places each candidate other than the skip entry in the first free slot that fill_slot accepts; the
// candidate that follows is 0x08968A38's result. Then slot +0x138 (when set) goes through 0x0896A7B0 and 0x089662F8 or
// 0x089663BC, and the three frame cells are released with 0x08A69D68.
void func_089939D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {18u, 0x18u}, {17u, 0x14u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 skip = ctx.gpr[5];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    put(rt, object + 0x138u, 0u);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x140u, 0u);
    call_set(rt, ctx, 0x08A69B3Cu, {cell0, 0x08CA4140u});
    call_set(rt, ctx, 0x08A69B3Cu, {cell4, 0x08CA4148u});
    call_set(rt, ctx, 0x08A69B3Cu, {cell8, 0x08CA4154u});
    u32 candidate = word(rt, object + 0xF4u);
    // The callee-saved registers as the original holds them: callees spill them into frames that later callees read.
    ctx.gpr[16] = candidate;
    ctx.gpr[17] = object;
    ctx.gpr[18] = skip;
    ctx.gpr[19] = cell8;
    ctx.gpr[20] = cell4;
    while (candidate != 0u) {
        ctx.gpr[16] = candidate;
        if (candidate != skip) {
            if (!fill_slot(rt, ctx, object, 0x138u, candidate, cell0) &&
                !fill_slot(rt, ctx, object, 0x13Cu, candidate, cell4)) {
                fill_slot(rt, ctx, object, 0x140u, candidate, cell8);
            }
        }
        candidate = call_set(rt, ctx, 0x08968A38u, {candidate});
    }
    ctx.gpr[16] = 0u;
    if (word(rt, object + 0x138u) != 0u) {
        call_set(rt, ctx, 0x0896A7B0u, {word(rt, object + 0x138u), 1u});
        const u32 flag = word(rt, object + 0x120u);
        const u32 slot0 = word(rt, object + 0x138u);
        if (flag != 0u) {
            call_set(rt, ctx, 0x089662F8u, {slot0, 1u});
        } else {
            call_set(rt, ctx, 0x089663BCu, {slot0, 1u});
        }
    }
    call_set(rt, ctx, 0x08A69D68u, {cell8});
    call_set(rt, ctx, 0x08A69D68u, {cell4});
    call_set(rt, ctx, 0x08A69D68u, {cell0});
}
// 0x08809740 (a0 = the object): stores the object in a cell, runs helper calls on the records of two cells
// (0x08A3A90C, 0x08A3A7E4, 0x08A3A810, 0x08A76AAC, 0x08A3B330), then 0x089C9C34, 0x089C4FD4, 0x089F13E8 and
// 0x0897783C on the record words, and releases the six cells with 0x08A5B9EC.
void func_08809740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 object = ctx.gpr[4];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell10 = frame.at(0x10u);
    const u32 cell12 = frame.at(0xCu);
    const u32 cell14 = frame.at(0x14u);
    const u32 cell18 = frame.at(0x18u);
    put(rt, cell8, object);
    call_set(rt, ctx, 0x08A3A90Cu, {cell12, cell8});
    u32 record = word(rt, cell12);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98178u});
    call_set(rt, ctx, 0x08A3A7E4u, {cell10, record});
    record = word(rt, cell12);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98178u});
    call_set(rt, ctx, 0x08A3A810u, {cell14, record});
    call_set(rt, ctx, 0x08A76AACu, {cell18, 0x08CF6ED8u});
    record = word(rt, cell12);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98178u});
    call_set(rt, ctx, 0x08A3B330u, {record, 0u, 0u, cell18, cell18});
    call_set(rt, ctx, 0x089C9C34u, {cell4});
    const u32 rec4 = word(rt, cell4);
    if (rec4 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98180u});
    const u32 v = call_set(rt, ctx, 0x089C4FD4u, {rec4});
    call_set(rt, ctx, 0x089F13E8u, {cell0, cell10, 1u, cell14});
    call_set(rt, ctx, 0x0897783Cu, {v, cell0});
    call_set(rt, ctx, 0x08A5B9ECu, {cell0});
    call_set(rt, ctx, 0x08A5B9ECu, {cell4});
    call_set(rt, ctx, 0x08A5B9ECu, {cell18});
    call_set(rt, ctx, 0x08A5B9ECu, {cell14});
    call_set(rt, ctx, 0x08A5B9ECu, {cell10});
    call_set(rt, ctx, 0x08A5B9ECu, {cell12});
}
// 0x08809980 (a0 = the object): calls 0x08A9DD14 on a cell and fills four more cells from its results and the
// object's helpers (0x08A9BD30, 0x08A7C0F0, 0x08A7C0D8, 0x08B85EB8, 0x08A76724, 0x08A7DCD8, 0x08A75A88), then a
// count check on the cell +4 record through 0x08B60804 / 0x08B8542C, a last 0x08B87108 call, and the releases.
void func_08809980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 cell0 = frame.at(0x0u);
    const u32 cell1 = frame.at(0x1u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    const u32 cell16 = frame.at(0x10u);
    const u32 cell20 = frame.at(0x14u);
    call_set(rt, ctx, 0x08A9DD14u, {cell8});
    const u32 first = word(rt, cell8);
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9818Cu});
    const u32 pointer = call_set(rt, ctx, 0x08A9BD30u, {first});
    call_set(rt, ctx, 0x08A7C0F0u, {cell12, pointer});
    call_set(rt, ctx, 0x08A5B9ECu, {cell8});
    call_set(rt, ctx, 0x08A7C0D8u, {cell16, 0x08CF6ED8u});
    const u32 second = word(rt, cell12);
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98194u});
    call_set(rt, ctx, 0x08B85EB8u, {cell4, 0x08C9819Cu, cell1});
    call_set(rt, ctx, 0x08A76724u, {cell20, cell4});
    call_set(rt, ctx, 0x08A7DCD8u, {second, cell16, cell20});
    call_set(rt, ctx, 0x08A75A88u, {cell20});
    const u32 text = word(rt, cell4);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, cell0});
    }
    const u32 third = word(rt, cell16);
    if (third == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C981ACu});
    call_set(rt, ctx, 0x08B87108u, {third, 0x08C981B4u, 0x088098ACu});
    call_set(rt, ctx, 0x08A5B9ECu, {cell16});
    call_set(rt, ctx, 0x08A5B9ECu, {cell12});
}
// 0x08827200 (a0 = the object, a2 = the argument count, a3 = the two stream slots): when a2 >= 3, calls
// 0x088248E4 on a cell and the record it leaves, reads the stream at *a3 through its virtual +0x3C, and takes
// 0x0885BBF0 of that and the record's +0x14. If that is >= 0, the second stream feeds 0x0884D660 / 0x0884D3D8 and
// 0x0885C1D0; then 0x08A97A6C with the sign flag and the releases.
void func_08827200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 table = ctx.gpr[7];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    if (static_cast<s32>(ctx.gpr[6]) >= 3) {
        call_set(rt, ctx, 0x088248E4u, {cell8, ctx.gpr[5]});
        const u32 record = word(rt, cell8);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 len = word(rt, record + 0x14u);
        call_set(rt, ctx, 0x08A5B9ECu, {cell8});
        const u32 stream = word(rt, table);
        if (stream == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const u32 method = word(rt, word(rt, stream) + 0x3Cu);
        const u32 first = call_set(rt, ctx, method, {stream});
        const u32 r = call_set(rt, ctx, 0x0885BBF0u, {len, first});
        if (static_cast<s32>(r) >= 0) {
            const u32 stream2 = word(rt, table + 4u);
            if (stream2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
            const u32 method2 = word(rt, word(rt, stream2) + 0x3Cu);
            const u32 mid = call_set(rt, ctx, method2, {stream2});
            call_set(rt, ctx, 0x0884D660u, {cell4, table + 8u});
            const u32 text_cell = word(rt, cell4);
            if (text_cell == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A194u});
            const u32 text = call_set(rt, ctx, 0x0884D3D8u, {text_cell});
            call_set(rt, ctx, 0x08A5B9ECu, {cell4});
            call_set(rt, ctx, 0x0885C1D0u, {len, r, mid, text});
        }
        const u32 flag = (~r) >> 31;
        call_set(rt, ctx, 0x08A97A6Cu, {cell0, flag});
        const u32 released = word(rt, cell0);
        if (object != cell0) call_set(rt, ctx, 0x08A5BAD8u, {object, released});
        call_set(rt, ctx, 0x08A5B9ECu, {cell0});
    }
}
void func_089D0BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x30u), G[31]); G[19] = frame.at(0x10u); G[18] = G[4]; G[4] = G[19]; G[16] = G[6]; G[17] = G[7]; call_here(rt, ctx, 0x089CD62Cu); G[2] = 1u; if (G[16] == 0u) { G[17] = word(rt, frame.at(0x10u)); G[16] = frame.at(8u); if (G[17] == 0u) { G[4] = 0x08CA69B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = G[17]; G[4] = G[16]; G[17] = frame.at(0xCu); call_here(rt, ctx, 0x089CD884u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(0xCu)); if (G[18] != G[17]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[18] = word(rt, frame.at(0x10u)); if (G[16] == G[2]) { if (G[18] == 0u) { G[4] = 0x08CA69B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA697Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089CD344u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08AB7260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[18] = G[4]; G[4] = frame.at(0xCu); G[21] = G[5]; G[5] = G[18]; call_here(rt, ctx, 0x08AB7004u); G[2] = frame.at(0x10u); G[4] = word(rt, G[18] + 0x14u); G[17] = word(rt, frame.at(0xCu)); G[8] = frame.at(0x14u); G[7] = word(rt, G[4] - 0xCu); G[5] = G[17]; G[19] = G[17] - 0xCu; put(rt, frame.at(0x10u), G[7]); G[3] = word(rt, G[17] - 0xCu); G[6] = G[3] < G[7] ? 1u : 0u; put(rt, frame.at(0x14u), G[3]); if (G[6] == 0u) G[8] = G[2]; G[16] = G[7] - G[3]; G[6] = word(rt, G[8]); call_here(rt, ctx, 0x08B36170u); G[3] = 0x08D70000u; G[20] = 0x08D74FD0u; if (G[2] != 0u) G[16] = G[2]; if (G[19] != G[20]) { G[4] = G[17] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[19]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(2u); call_here(rt, ctx, 0x08B8542Cu); } } G[5] = G[18]; if (G[16] != 0u) { G[4] = frame.at(8u); call_here(rt, ctx, 0x08AB6F7Cu); G[7] = word(rt, G[18] + 0x14u); G[6] = word(rt, frame.at(8u)); G[5] = 0x08CB428Cu; G[4] = G[21]; call_here(rt, ctx, 0x08A767ECu); G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[16] != G[20]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = frame.at(4u); call_here(rt, ctx, 0x08AB6F7Cu); G[6] = word(rt, frame.at(4u)); G[5] = 0x08CB42A0u; G[4] = G[21]; call_here(rt, ctx, 0x08A767ECu); G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; if (G[16] != G[20]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[18] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x08827D0C (a0 = the object, a2 = the argument count, a3 = the two stream slots): when a2 >= 2, calls 0x088248E4 on a
// cell and the record it leaves, takes 0x0885C2C0 of the stream's virtual +0x3C and the record's +0x14. If the result is
// not -1, a second stream's virtual feeds 0x0885C228; a non-zero answer releases cell +8 with 0x0884F674, otherwise cell
// +4 goes to 0x08A76AA0. Otherwise cell 0 goes to 0x08A76AA0. Then the chosen cell's word goes to 0x08A5BAD8 (with the
// object) when the cell is not the object, and the cell is released with 0x08A5B9EC.
void func_08827D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 table = ctx.gpr[7];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    if (static_cast<s32>(ctx.gpr[6]) >= 2) {
        call_set(rt, ctx, 0x088248E4u, {cell12, ctx.gpr[5]});
        const u32 record = word(rt, cell12);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 owner = word(rt, record + 0x14u);
        call_set(rt, ctx, 0x08A5B9ECu, {cell12});
        const u32 stream = word(rt, table);
        if (stream == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const u32 method = word(rt, word(rt, stream) + 0x3Cu);
        const u32 n = call_set(rt, ctx, method, {stream});
        const u32 found = call_set(rt, ctx, 0x0885C2C0u, {owner, n});
        u32 cell = cell0;
        if (found != 0xFFFFFFFFu) {
            const u32 stream2 = word(rt, table + 4u);
            if (stream2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
            const u32 method2 = word(rt, word(rt, stream2) + 0x3Cu);
            const u32 m = call_set(rt, ctx, method2, {stream2});
            const u32 hit = call_set(rt, ctx, 0x0885C228u, {owner, found, m});
            if (hit != 0u) {
                call_set(rt, ctx, 0x0884F674u, {cell8, hit});
                cell = cell8;
            } else {
                call_set(rt, ctx, 0x08A76AA0u, {cell4});
                cell = cell4;
            }
        } else {
            call_set(rt, ctx, 0x08A76AA0u, {cell0});
        }
        const u32 released = word(rt, cell);
        if (object != cell) call_set(rt, ctx, 0x08A5BAD8u, {object, released});
        call_set(rt, ctx, 0x08A5B9ECu, {cell});
    }
}
void func_08830BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x20u), G[20]); G[18] = frame.at(8u); G[21] = G[4]; G[4] = G[18]; G[19] = G[6]; G[17] = G[7]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[18]; G[20] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = static_cast<std::int32_t>(G[19]) < 2 ? 1u : 0u; bool have = true; if (G[2] == 0u) { G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2]; } else { G[18] = 0u; have = static_cast<std::int32_t>(G[19]) > 0; } bool named = false; if (have) { G[2] = word(rt, G[17]); G[19] = frame.at(4u); named = G[2] != 0u; } if (named) { G[5] = G[17]; G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A30Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[5] = G[2]; G[4] = G[20]; G[7] = G[18] != 0u ? 1u : 0u; G[6] = 0u; call_here(rt, ctx, 0x08860500u); G[4] = G[19]; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = G[20]; G[7] = G[18] != 0u ? 1u : 0u; G[5] = 0u; G[6] = 1u; call_here(rt, ctx, 0x08860500u); G[16] = G[2]; } G[4] = frame.at(0u); G[5] = G[16] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[21] != frame.at(0u)) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[18] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[20] = word(rt, frame.at(0x20u)); }  } }
// 0x08827B98 (a0 = the object, a2 = the argument count, a3 = the two stream slots): as 0x08827200, but the first
// lookup is 0x0885C2C0 and the chain runs only when that result is not -1; the sign flag is (result != -1).
void func_08827B98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 table = ctx.gpr[7];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    if (static_cast<s32>(ctx.gpr[6]) >= 3) {
        call_set(rt, ctx, 0x088248E4u, {cell8, ctx.gpr[5]});
        const u32 record = word(rt, cell8);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 len = word(rt, record + 0x14u);
        call_set(rt, ctx, 0x08A5B9ECu, {cell8});
        const u32 stream = word(rt, table);
        if (stream == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const u32 method = word(rt, word(rt, stream) + 0x3Cu);
        const u32 first = call_set(rt, ctx, method, {stream});
        const u32 r = call_set(rt, ctx, 0x0885C2C0u, {len, first});
        if (r != 0xFFFFFFFFu) {
            const u32 stream2 = word(rt, table + 4u);
            if (stream2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
            const u32 method2 = word(rt, word(rt, stream2) + 0x3Cu);
            const u32 mid = call_set(rt, ctx, method2, {stream2});
            call_set(rt, ctx, 0x0884D660u, {cell4, table + 8u});
            const u32 text_cell = word(rt, cell4);
            if (text_cell == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A194u});
            const u32 text = call_set(rt, ctx, 0x0884D3D8u, {text_cell});
            call_set(rt, ctx, 0x08A5B9ECu, {cell4});
            call_set(rt, ctx, 0x0885C1D0u, {len, r, mid, text});
        }
        const u32 flag = r != 0xFFFFFFFFu ? 1u : 0u;
        call_set(rt, ctx, 0x08A97A6Cu, {cell0, flag});
        const u32 released = word(rt, cell0);
        if (object != cell0) call_set(rt, ctx, 0x08A5BAD8u, {object, released});
        call_set(rt, ctx, 0x08A5B9ECu, {cell0});
    }
}
// 0x0883F9A8 (a0 = the object): calls 0x08931090 for a count and 0x08A98A70 on a cell; then for each of the count
// entries, 0x0893119C (index, cell, 0x40) and, when it is >= 0, a fill of the record's list (0x08B85EB8, 0x08A6D2D4,
// 0x08B8A03C or 0x08A76ABC) and a size check through 0x08B60804 / 0x08B8542C; then the release.
void func_0883F9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x70u}, {21u, 0x64u}, {20u, 0x60u}, {31u, 0x74u}, {23u, 0x6Cu}, {22u, 0x68u}, {19u, 0x5Cu}, {18u, 0x58u}, {17u, 0x54u}, {16u, 0x50u}});
    const u32 object = ctx.gpr[4];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell1 = frame.at(0x1u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    const u32 cell16 = frame.at(0x10u);
    const u32 count = call_set(rt, ctx, 0x08931090u, {});
    call_set(rt, ctx, 0x08A98A70u, {cell12});
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const u32 result = call_set(rt, ctx, 0x0893119Cu, {index, cell16, 0x40u});
            const u32 entry = word(rt, cell12);
            if (static_cast<s32>(result) >= 0) {
                if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C42Cu, cell16, cell1});
                call_set(rt, ctx, 0x08B85EB8u, {cell4, cell16, cell1});
                const u32 slot = entry + 0x14u;
                call_set(rt, ctx, 0x08A6D2D4u, {cell8, cell4});
                const u32 cur = word(rt, slot + 4u);
                if (cur == word(rt, slot + 8u)) {
                    call_set(rt, ctx, 0x08B8A03Cu, {slot, word(rt, entry + 0x18u), cell8});
                } else {
                    u32 next = cur;
                    if (cur != 0u) {
                        call_set(rt, ctx, 0x08A76ABCu, {cur, cell8});
                        next = word(rt, slot + 4u);
                    }
                    put(rt, slot + 4u, next + 4u);
                }
                call_set(rt, ctx, 0x08A5B9ECu, {cell8});
                const u32 value = word(rt, cell4);
                const u32 header = value - 0xCu;
                if (header != 0x08D74FD0u) {
                    const u32 n = call_set(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
                    if (static_cast<s32>(n) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, cell0});
                }
            }
            index += 1u;
        } while (count != index);
    }
    const u32 released = word(rt, cell12);
    if (object != cell12) call_set(rt, ctx, 0x08A5BAD8u, {object, released});
    call_set(rt, ctx, 0x08A5B9ECu, {cell12});
}
void func_0887A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = frame.at(8u); G[19] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[20] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[18] = G[2]; G[2] = word(rt, frame.at(0x10u)); if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x7Cu; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x0887FFBCu); G[4] = G[17]; G[5] = 3u; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x10u); G[3] = 0x24u; put(rt, G[4] + 0xCu, G[3]); G[2] |= 3u; G[2] &= ~4u; put(rt, G[4] + 0x10u, G[2]); } G[5] = word(rt, G[19]); G[6] = G[20]; G[4] = frame.at(4u); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[17]; call_here(rt, ctx, 0x0887F7C8u); G[4] = G[17]; G[5] = 1u; call_here(rt, ctx, 0x0886ADECu); G[4] = word(rt, G[19]); G[5] = G[17]; call_here(rt, ctx, 0x0886B2E8u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[17] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B93554u); } } } G[4] = word(rt, frame.at(8u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B93554u); } }  G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); G[20] = word(rt, frame.at(0x30u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
// 0x0897E0AC (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CA334C, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x0897E00C) and 0x08B87108(object, name, handler) for the names 0x08CA3358 / 0x0897DC1C,
// 0x08CA3360 / 0x0897DCEC, 0x08CA336C / 0x0897DDBC, 0x08CA3374 / 0x0897DE4C, 0x08CA337C / 0x0897DEDC and 0x08CA3384 / 0x0897DB90.
void func_0897E0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CA334Cu, frame.at(0x1u)});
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
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x0897E00Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA3358u, 0x0897DC1Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA3360u, 0x0897DCECu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA336Cu, 0x0897DDBCu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA3374u, 0x0897DE4Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA337Cu, 0x0897DEDCu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CA3384u, 0x0897DB90u});
}
// 0x0886E4D8 (a0 = the object, a1 = the key): 0x08AC26D4 on a cell, then 0x08AC2690 of the key; when it is the tag
// 0x52455346, a fixed chain on the key's record (0x08AC2730, 0x08AC2900, 0x08AC26DC, 0x08B7B8C4) and, when that is 0, a
// second chain (0x08AC2730, 0x08AC2A8C, 0x08AC26DC, 0x0886C798, 0x08AC28B8, 0x0886DF08) that ends with a size check
// through 0x08B60804 / 0x08B93554. The final 0x08AC26DC releases the first cell.
void func_0886E4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    const u32 cell14 = frame.at(0x14u);
    const u32 cell16 = frame.at(0x10u);
    const u32 cell18 = frame.at(0x18u);
    call_set(rt, ctx, 0x08AC26D4u, {cell16, 0u});
    const u32 tag = call_set(rt, ctx, 0x08AC2690u, {key});
    if (tag == 0x52455346u) {
        call_set(rt, ctx, 0x08AC2730u, {cell12, key, 0u});
        call_set(rt, ctx, 0x08AC2900u, {cell12});
        const u32 p = call_set(rt, ctx, 0x08AC26DCu, {cell12});
        const u32 q = call_set(rt, ctx, 0x08B7B8C4u, {p, 0x08C9F788u});
        if (q == 0u) {
            call_set(rt, ctx, 0x08AC2730u, {cell8, key, 2u});
            call_set(rt, ctx, 0x08AC2A8Cu, {cell8, cell14, 0u});
            call_set(rt, ctx, 0x08AC26DCu, {cell8});
            const u32 n = word(rt, cell14);
            if (n != 0u) {
                const u32 field = word(rt, object + 0x1Cu);
                call_set(rt, ctx, 0x0886C798u, {cell18, field, n, ctx.gpr[7], ctx.gpr[8]});
                const u32 rec = word(rt, cell18);
                call_set(rt, ctx, 0x08AC2730u, {cell4, key, 1u});
                const u32 v = call_set(rt, ctx, 0x08AC28B8u, {cell4});
                call_set(rt, ctx, 0x0886DF08u, {object, rec, v});
                call_set(rt, ctx, 0x08AC26DCu, {cell4});
                const u32 value = word(rt, cell18);
                const u32 header = value - 0xCu;
                if (header != 0x08D75298u) {
                    const u32 r = call_set(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
                    if (static_cast<s32>(r) <= 0) call_set(rt, ctx, 0x08B93554u, {header, cell0});
                }
            }
        }
    }
    call_set(rt, ctx, 0x08AC26DCu, {cell16});
}
// 0x0886F2DC (a0 = the object, a1 = the key): as 0x0886E4D8 with other helpers: the tag chain is the same, the
// q constant is 0x08C9F7B0, and the second chain stores the cell +8 word at cell +0x10, calls 0x08AC2900 and
// 0x0886C798 (no zero test), 0x08AC28B8 and 0x0886EB48, then the same size check (0x08D75298) through 0x08B60804 / 0x08B93554.
void func_0886F2DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 cell0 = frame.at(0x0u);
    const u32 cell4 = frame.at(0x4u);
    const u32 cell8 = frame.at(0x8u);
    const u32 cell12 = frame.at(0xCu);
    const u32 cell14 = frame.at(0x14u);
    const u32 cell16 = frame.at(0x10u);
    call_set(rt, ctx, 0x08AC26D4u, {cell16, 0u});
    const u32 tag = call_set(rt, ctx, 0x08AC2690u, {key});
    if (tag == 0x52455346u) {
        call_set(rt, ctx, 0x08AC2730u, {cell12, key, 0u});
        call_set(rt, ctx, 0x08AC2900u, {cell12});
        const u32 p = call_set(rt, ctx, 0x08AC26DCu, {cell12});
        const u32 q = call_set(rt, ctx, 0x08B7B8C4u, {p, 0x08C9F7B0u});
        if (q == 0u) {
            call_set(rt, ctx, 0x08AC2730u, {cell8, key, 2u});
            const u32 v8 = word(rt, cell8);
            put(rt, cell16, v8);
            call_set(rt, ctx, 0x08AC26DCu, {cell8});
            const u32 field = word(rt, object + 0x1Cu);
            const u32 n = call_set(rt, ctx, 0x08AC2900u, {cell16});
            call_set(rt, ctx, 0x0886C798u, {cell14, field, n, ctx.gpr[7], ctx.gpr[8]});
            const u32 rec = word(rt, cell14);
            call_set(rt, ctx, 0x08AC2730u, {cell4, key, 1u});
            const u32 v = call_set(rt, ctx, 0x08AC28B8u, {cell4});
            call_set(rt, ctx, 0x0886EB48u, {object, rec, v});
            call_set(rt, ctx, 0x08AC26DCu, {cell4});
            const u32 value = word(rt, cell14);
            const u32 header = value - 0xCu;
            ctx.gpr[2] = 0x08D75298u;  // returned for the empty string (the last call writes no v0)
            if (header != 0x08D75298u) {
                const u32 r = call_set(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(r) <= 0) call_set(rt, ctx, 0x08B93554u, {header, cell0});
            }
        }
    }
    call_set(rt, ctx, 0x08AC26DCu, {cell16});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_308
} // namespace gt::game

#define HOT308(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_308::name, gt::ReturnKind::kind)
HOT308(0x08845F08u, func_08845F08, Word);
HOT308(0x089939D4u, func_089939D4, Word);
HOT308(0x08809740u, func_08809740, Word);
HOT308(0x08809980u, func_08809980, Word);
HOT308(0x08827200u, func_08827200, Word);
// HOT308(0x089D0BE0u, func_089D0BE0, Word);  // no comparable synthetic case yet
// HOT308(0x08AB7260u, func_08AB7260, Word);  // no comparable synthetic case yet
HOT308(0x08827D0Cu, func_08827D0C, Word);
// HOT308(0x08830BFCu, func_08830BFC, Word);  // no comparable synthetic case yet
HOT308(0x08827B98u, func_08827B98, Word);
HOT308(0x0883F9A8u, func_0883F9A8, Word);
// HOT308(0x0887A28Cu, func_0887A28C, Word);  // no comparable synthetic case yet
HOT308(0x0897E0ACu, func_0897E0AC, Word);
HOT308(0x0886E4D8u, func_0886E4D8, Word);
HOT308(0x0886F2DCu, func_0886F2DC, Word);
