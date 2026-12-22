// Hot batch 253: sixty-nine- and seventy-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (handle-guarded calls through temporaries, class registrations, observer
// polls, block copies and pointer-to-member calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_253 {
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

// Runs only when a2 > 0. Calls 088248E4 into a cell of the frame, takes its entry and releases the list
// entry through 08A5B9EC; then, through the slot at a3, calls the object's method 0x3C and frees the value it
// returns (0885C2C0 / 0885C188 / 08857EE4 / 08A76AA0), releasing the result with 08A5BAD8 and 08A5B9EC when a0 differs.
void func_08827890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19, 0x1Cu}, {18, 0x18u}, {31, 0x20u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s3: a0
    u32 slot = G[7];         // s2: a3
    u32 cell = G[17];        // s1
    u32 entry = G[16];       // s0
    const auto sync = [&]() { G[16] = entry; G[17] = cell; G[18] = slot; G[19] = self; };
    if (static_cast<s32>(G[6]) > 0) {
        cell = frame.at(8u);
        G[4] = cell;
        sync();
        call_here(rt, ctx, 0x088248E4u);
        entry = word(rt, frame.at(8u));
        if (entry == 0u) {
            G[4] = 0x08C99B4Cu;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = cell;
        cell = word(rt, entry + 0x14u);
        sync();
        call_here(rt, ctx, 0x08A5B9ECu);
        entry = word(rt, slot);
        if (entry == 0u) {
            G[4] = 0x08C99B24u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable = word(rt, entry);
        const u32 method = word(rt, vtable + 0x3Cu);
        G[3] = vtable;
        G[2] = method;
        G[4] = entry;
        sync();
        call_here(rt, ctx, method);
        G[5] = G[2];
        G[4] = cell;
        sync();
        call_here(rt, ctx, 0x0885C2C0u);
        G[5] = G[2];
        G[2] = 0xFFFFFFFFu;
        u32 out = 0u;
        if (G[5] != G[2]) {
            G[4] = cell;
            sync();
            call_here(rt, ctx, 0x0885C188u);
            const u32 found = G[2];
            entry = frame.at(4u);
            if (found != 0u) {
                G[5] = found;
                G[4] = entry;
                G[6] = 0u;
                sync();
                call_here(rt, ctx, 0x08857EE4u);
                out = entry;
            }
        } else {
            out = frame.at(0u);
            G[4] = out;
            sync();
            call_here(rt, ctx, 0x08A76AA0u);
        }
        if (out != 0u) {
            G[5] = word(rt, out);
            if (self != out) {
                G[4] = self;
                sync();
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            G[4] = out;
            sync();
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[31] = word(rt, frame.at(0x20u));
}
// Runs only when a2 >= 3 (signed). Resolves the cell pair at a3 (both cells asserted non-null): the first cell's
// object gives a value through 088297A8 / 088294D0 and 08A5B9EC, the second object's method 0x3C gives a value,
// then 08860FF8 gets both results and the third value from the cell at a3 + 8.
void func_0882AB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17, 0x14u}, {31, 0x24u}, {20, 0x20u}, {19, 0x1Cu}, {18, 0x18u}, {16, 0x10u}});
    u32 cell = G[7];         // s1: a3, the cell pair (cell[0], cell[1]); cell + 8 is a third cell
    u32 obj = G[16];         // s0
    u32 tmp = G[18];         // s2: the temporary at sp+4, then the first result
    u32 third = G[19];       // s3
    u32 fourth = G[20];      // s4
    const auto sync = [&]() { G[16] = obj; G[17] = cell; G[18] = tmp; G[19] = third; G[20] = fourth; };
    G[6] = static_cast<s32>(G[6]) < 3 ? 1u : 0u;
    if (G[6] == 0u) {
        tmp = frame.at(4u);
        G[4] = tmp;
        sync();
        call_here(rt, ctx, 0x088297A8u);
        obj = word(rt, frame.at(4u));
        if (obj == 0u) {
            G[4] = 0x08C9A2F8u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = obj;
        sync();
        call_here(rt, ctx, 0x088294D0u);
        fourth = G[2];
        G[4] = tmp;
        sync();
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = frame.at(0u);
        G[5] = cell + 8u;
        sync();
        call_here(rt, ctx, 0x0884D660u);
        obj = word(rt, frame.at(0u));
        if (obj == 0u) {
            G[4] = 0x08C9A32Cu;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = obj;
        sync();
        call_here(rt, ctx, 0x0884D3D8u);
        third = G[2];
        G[4] = frame.at(0u);
        sync();
        call_here(rt, ctx, 0x08A5B9ECu);
        obj = word(rt, cell);
        if (obj == 0u) {
            G[4] = 0x08C9A2B4u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable = word(rt, obj);
        const u32 method = word(rt, vtable + 0x3Cu);
        G[3] = vtable;
        G[2] = method;
        G[4] = obj;
        sync();
        call_here(rt, ctx, method);
        tmp = G[2];
        obj = word(rt, cell + 4u);
        if (obj == 0u) {
            G[4] = 0x08C9A2B4u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable2 = word(rt, obj);
        const u32 method2 = word(rt, vtable2 + 0x3Cu);
        G[3] = vtable2;
        G[2] = method2;
        G[4] = obj;
        sync();
        call_here(rt, ctx, method2);
        G[6] = G[2];
        G[4] = fourth;
        G[5] = tmp;
        G[7] = third;
        sync();
        call_here(rt, ctx, 0x08860FF8u);
    }
    G[31] = word(rt, frame.at(0x24u));
}
void func_08833EB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, handle); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); }; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); object(G[19]); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x624u, G[2]); } else { G[18] = frame.at(4u); object(G[18]); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = load8(G[16] + 0x624u); G[4] = frame.at(0u); G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_0883932C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t temporary = frame.at(0u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x28u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); call_here(rt, ctx, 0x08838FBCu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9BBF8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08838DC4u); G[19] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x0893205Cu); G[20] = frame.at(8u); G[18] = G[2]; G[4] = G[20]; G[5] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[21] = temporary; if (static_cast<std::int32_t>(G[18]) > 0) { G[17] = 0u; G[3] = word(rt, frame.at(8u)); do { G[5] = G[17]; G[2] = G[17] << 2; G[16] = word(rt, G[3] + 0x14u); G[4] = G[19]; G[17] += 1u; G[16] += G[2]; call_here(rt, ctx, 0x08932100u); G[6] = G[2]; G[4] = temporary; G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[16]; if (G[16] != temporary) { G[5] = word(rt, temporary); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); } while (G[18] != G[17]); } G[5] = word(rt, frame.at(8u)); if (G[22] != G[20]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_088DCFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t target = 0x08B3457Cu; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); G[17] = word(rt, G[4] + 0x28u); G[18] = word(rt, G[4] + 0x20u); G[20] = word(rt, G[4] + 0x1Cu); G[19] = G[17] + 0xC8u; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x088DC8C0u); G[4] = G[19]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[16] + 0x24u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x20u, G[2]); G[3] = 0xFFFFFFFFu; G[4] = G[17]; G[5] = G[18]; put(rt, G[16] + 0x30u, G[2]); put(rt, G[16] + 0x34u, G[3]); store8(G[16] + 0x2Cu, 0u); call_here(rt, ctx, 0x088DC8C0u); G[4] = G[17]; if (G[2] == 0u) { G[2] = 3u; put(rt, G[20] + 0x2C8u, G[2]); G[6] = word(rt, G[17] + 0x90u); G[7] = word(rt, G[17] + 0x94u); call_here(rt, ctx, 0x088D9C24u); put(rt, G[20] + 0x2D0u, G[2]); G[4] = G[19]; put(rt, G[20] + 0x2D4u, G[3]); store8(G[20] + 0x2B4u, 0u); } else { G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[20]; call_here(rt, ctx, 0x088E7F1Cu); G[4] = G[20]; target = 0x088E8688u; } } G[31] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, target); } }
// Copies the 0x1D0-byte block of the list at object+0x1FC (from +0x10) to object+0x10, four words per pass. Then calls
// 08B4A774 with object+0x1E4, that copy, a frame block (0, 0, 0, 1.0f) and the copy's end. Then 088DA5F4(a1, a3) gives a
// record: when it is non-null with a first word that is 0 as an integer, or when it is null and (float)word(object+0x1F4)
// times the float at a2 is at least 5.0f, it calls 089281E4(word(object+0x1E0), 0). Returns the last call's v0.
void func_0891C920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}, {31, 0x20u}});
    auto &F = ctx.fpr;
    const u32 object = G[4];                 // s0: a0
    const u32 key = G[5];                    // s2: a1
    const u32 scale = G[6];                  // s3: a2, the address of a float
    const u32 slot = G[7];                   // s1: a3
    const u32 record = object + 0x10u;       // the copy's destination
    const u32 block = frame.at(0u);
    const auto sync = [&]() { G[16] = object; G[17] = slot; G[18] = key; G[19] = scale; };

    const u32 list = word(rt, object + 0x1FCu);
    const u32 list_end = list + 0x1E0u;
    u32 from = list + 0x10u;
    u32 to = record;
    do {
        const u32 w0 = word(rt, from);
        const u32 w1 = word(rt, from + 4u);
        const u32 w2 = word(rt, from + 8u);
        const u32 w3 = word(rt, from + 0xCu);
        put(rt, to, w0);
        put(rt, to + 4u, w1);
        put(rt, to + 8u, w2);
        put(rt, to + 0xCu, w3);
        from += 0x10u;
        to += 0x10u;
    } while (from != list_end);

    F[0] = 1.0f;
    put_float(rt, block + 0xCu, F[0]);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    sync();
    call_set(rt, ctx, 0x08B4A774u, {object + 0x1E4u, record, block, to});

    sync();
    const u32 hit = call_set(rt, ctx, 0x088DA5F4u, {key, slot});
    bool clear;
    if (hit != 0u) {
        F[0] = float_at(rt, hit + 0x10u);
        clear = static_cast<float>(static_cast<s32>(word(rt, hit + 0x10u))) == 0.0f;
    } else {
        F[0] = static_cast<float>(static_cast<s32>(word(rt, object + 0x1F4u)));
        const float weight = float_at(rt, scale);
        F[0] = psp_mul(F[0], weight);
        clear = std::bit_cast<float>(0x40A00000u) <= F[0];
    }
    if (clear) {
        sync();
        call_set(rt, ctx, 0x089281E4u, {word(rt, object + 0x1E0u), 0u});
    }
    G[31] = word(rt, frame.at(0x20u));
}
void func_08937460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x120u); const std::uint32_t text = frame.at(0u); put(rt, frame.at(0x104u), G[17]); G[17] = G[4]; G[4] = 0xCu; put(rt, frame.at(0x114u), G[31]); put(rt, frame.at(0x110u), G[20]); put(rt, frame.at(0x10Cu), G[19]); G[19] = 0x08CA0000u; put(rt, frame.at(0x108u), G[18]); G[18] = G[17] + 0xCu; put(rt, frame.at(0x100u), G[16]); call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08937B44u); put(rt, G[17] + 0x1ECu, G[16]); G[5] = G[18]; G[4] = text; call_here(rt, ctx, 0x08B7BB6Cu); G[5] = 0x08CA220Cu; G[4] = text; call_here(rt, ctx, 0x08B7B9ACu); G[4] = word(rt, G[17] + 0x1ECu); G[5] = text; call_here(rt, ctx, 0x08937BFCu); G[4] = text; G[5] = G[18]; G[20] = G[2]; call_here(rt, ctx, 0x08B7BB6Cu); G[3] = word(rt, G[17] + 8u); G[2] = 0x08CDDE0Cu; G[3] = (G[3] << 2) + G[2]; G[5] = word(rt, G[3]); G[4] = text; call_here(rt, ctx, 0x08B7B9ACu); G[4] = 0xCu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08937B44u); put(rt, G[17] + 0x1F0u, G[16]); G[4] = text; G[5] = 0x08CA21D8u; call_here(rt, ctx, 0x08B7B9ACu); G[6] = 0x08CA21D8u; G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x089372C8u); G[5] = G[2]; G[4] = 0x10u; G[16] = G[2]; call_here(rt, ctx, 0x08937AFCu); G[4] = word(rt, G[17] + 0x1F0u); G[7] = G[16]; G[5] = text; G[6] = G[2]; call_here(rt, ctx, 0x08937CA0u); G[2] = G[20] + G[2]; G[31] = word(rt, frame.at(0x114u)); G[20] = word(rt, frame.at(0x110u)); G[19] = word(rt, frame.at(0x10Cu)); G[18] = word(rt, frame.at(0x108u)); G[17] = word(rt, frame.at(0x104u)); G[16] = word(rt, frame.at(0x100u)); } } }
// Registration step for the object at a0: calls 08B85EB8 with the temporary at sp+4, then the method its vtable
// gives (0x108) on that temporary, takes the value back and releases it (08B60804 / 08B8542C / 089FB8D4 / 08A5BA08 /
// 08A5B930), stores the new value at +0x38 and registers the object's three tables (08B8850C, 08B87108, 08B878E8).
void func_0899A540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s2: a0
    u32 method = 0u;         // s1: the vtable method at +0x108, read before the first call
    u32 found = G[16];       // s0: the temporary at sp+4, then the released value's result
    const auto sync = [&]() { G[16] = found; G[17] = method; G[18] = self; };
    method = word(rt, word(rt, self) + 0x108u);
    found = frame.at(4u);
    G[4] = found;
    G[5] = 0x08CA4598u;
    G[6] = frame.at(1u);
    sync();
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = found;
    G[4] = self;
    sync();
    call_here(rt, ctx, method);
    const u32 value = word(rt, frame.at(4u));
    found = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (found != 0x08D74FD0u) {
        sync();
        call_here(rt, ctx, 0x08B60804u);
        G[4] = found;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) {
            sync();
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    sync();
    call_here(rt, ctx, 0x089FB8D4u);
    found = G[2];
    G[4] = found;
    if (found != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5BA08u);
    }
    const u32 old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5B930u);
    }
    put(rt, self + 0x38u, found);
    G[4] = self;
    G[5] = 0x08CF6F14u;
    G[6] = 0x0899A3B0u;
    sync();
    call_here(rt, ctx, 0x08B8850Cu);
    G[4] = self;
    G[5] = 0x08CA45D0u;
    G[6] = 0x08999FC0u;
    sync();
    call_here(rt, ctx, 0x08B87108u);
    G[4] = self;
    G[5] = 0x08CA45E0u;
    G[6] = 0x08999B74u;
    G[7] = 0x08999B74u;
    sync();
    call_here(rt, ctx, 0x08B878E8u);
    G[31] = word(rt, frame.at(0x1Cu));
}
// Walks the list at object+0xF4, one node per pass (the node goes through 08A7BDB0 and 08968A38, which returns the next one;
// 0 ends the walk). Each pass passes the frame cells to 08B85EB8, reads the pointer at a1 and the entry it points to (-0xC),
// and sends them to 08B36170; when the entry ends up zero the node is recorded. Unless the entry is the list end 0x08D74FD0,
// it calls 08B60804 and, when that result is <= 0, 08B8542C. Returns the last recorded node (0 when none).
void func_089B3A9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x34u}, {30, 0x30u}, {23, 0x2Cu}, {22, 0x28u}, {21, 0x24u}, {20, 0x20u}, {19, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 cell = G[5];                   // s5: a1, the address of a pointer
    u32 node = word(rt, G[4] + 0xF4u);       // s2: the first node
    u32 entry = G[16];                       // s0
    u32 item = G[17];                        // s1
    u32 scan = G[19];                        // s3
    u32 result = 0u;                         // s4: the answer, 0 until a node is recorded
    const u32 end = 0x08D74FD0u;             // fp: the list end
    const u32 buf_a = frame.at(4u);          // s7
    const u32 buf_b = frame.at(1u);          // s6
    const auto sync = [&]() {
        G[16] = entry; G[17] = item; G[18] = node; G[19] = scan; G[20] = result; G[21] = cell; G[22] = buf_b; G[23] = buf_a; G[30] = end;
    };
    if (node != 0u) {
        do {
            sync();
            const u32 value = call_set(rt, ctx, 0x08A7BDB0u, {node});
            sync();
            call_set(rt, ctx, 0x08B85EB8u, {buf_a, value, buf_b});
            const u32 head = word(rt, cell);
            entry = word(rt, head - 0xCu);
            item = word(rt, buf_a);
            put(rt, frame.at(8u), entry);
            scan = item - 0xCu;
            const u32 scan_value = word(rt, scan);
            const u32 sel = scan_value < entry ? frame.at(0xCu) : frame.at(8u);
            put(rt, frame.at(0xCu), scan_value);
            entry -= scan_value;
            const u32 sel_value = word(rt, sel);
            sync();
            const u32 got = call_set(rt, ctx, 0x08B36170u, {head, item, sel_value, sel});
            if (got != 0u) entry = got;
            if (entry == 0u) result = node;
            if (scan != end) {
                sync();
                call_set(rt, ctx, 0x08B60804u, {item - 4u, 0xFFFFFFFFu});
                G[4] = scan;
                G[5] = frame.at(0u);
                if (static_cast<s32>(G[2]) <= 0) {
                    sync();
                    call_here(rt, ctx, 0x08B8542Cu);
                }
            }
            sync();
            node = call_set(rt, ctx, 0x08968A38u, {node});
        } while (node != 0u);
    }
    G[2] = result;
    G[31] = word(rt, frame.at(0x34u));
}
// Registration step for the object at a0: calls 08B85EB8 with the temporary at sp+4, then the method its vtable
// gives (0x108) on that temporary, takes the value back and releases it (08B60804 / 08B8542C / 089FB8D4 / 08A5BA08 /
// 08A5B930), stores the new value at +0x38 and registers the object's three tables (08B8850C, 08B8A004, 08B878E8).
void func_089D5970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s2: a0
    u32 method = 0u;         // s1: the vtable method at +0x108, read before the first call
    u32 found = G[16];       // s0: the temporary at sp+4, then the released value's result
    const auto sync = [&]() { G[16] = found; G[17] = method; G[18] = self; };
    method = word(rt, word(rt, self) + 0x108u);
    found = frame.at(4u);
    G[4] = found;
    G[5] = 0x08CA6DB0u;
    G[6] = frame.at(1u);
    sync();
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = found;
    G[4] = self;
    sync();
    call_here(rt, ctx, method);
    const u32 value = word(rt, frame.at(4u));
    found = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (found != 0x08D74FD0u) {
        sync();
        call_here(rt, ctx, 0x08B60804u);
        G[4] = found;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) {
            sync();
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    sync();
    call_here(rt, ctx, 0x089D5B30u);
    found = G[2];
    G[4] = found;
    if (found != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5BA08u);
    }
    const u32 old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5B930u);
    }
    put(rt, self + 0x38u, found);
    G[4] = self;
    G[5] = 0x08CF6F14u;
    G[6] = 0x089D5A90u;
    sync();
    call_here(rt, ctx, 0x08B8850Cu);
    G[4] = self;
    G[5] = 0x08CF6F24u;
    G[6] = 0x089D58D0u;
    sync();
    call_here(rt, ctx, 0x08B8A004u);
    G[4] = self;
    G[5] = 0x08CA6DC0u;
    G[6] = 0x089D57ECu;
    G[7] = 0u;
    sync();
    call_here(rt, ctx, 0x08B8D51Cu);
    G[31] = word(rt, frame.at(0x1Cu));
}
// func_089D5970 with other constants:
void func_08A32BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s2: a0
    u32 method = 0u;         // s1: the vtable method at +0x108, read before the first call
    u32 found = G[16];       // s0: the temporary at sp+4, then the released value's result
    const auto sync = [&]() { G[16] = found; G[17] = method; G[18] = self; };
    method = word(rt, word(rt, self) + 0x108u);
    found = frame.at(4u);
    G[4] = found;
    G[5] = 0x08CACBA8u;
    G[6] = frame.at(1u);
    sync();
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = found;
    G[4] = self;
    sync();
    call_here(rt, ctx, method);
    const u32 value = word(rt, frame.at(4u));
    found = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (found != 0x08D74FD0u) {
        sync();
        call_here(rt, ctx, 0x08B60804u);
        G[4] = found;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) {
            sync();
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    sync();
    call_here(rt, ctx, 0x08A76A94u);
    found = G[2];
    G[4] = found;
    if (found != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5BA08u);
    }
    const u32 old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5B930u);
    }
    put(rt, self + 0x38u, found);
    G[4] = self;
    G[5] = 0x08CF6F14u;
    G[6] = 0x08A32AE4u;
    sync();
    call_here(rt, ctx, 0x08B8850Cu);
    G[4] = self;
    G[5] = 0x08CACC0Cu;
    G[6] = 0x08A32678u;
    sync();
    call_here(rt, ctx, 0x08B87108u);
    G[4] = self;
    G[5] = 0x08CACC14u;
    G[6] = 0x08A327A4u;
    G[7] = 0u;
    sync();
    call_here(rt, ctx, 0x08B8D51Cu);
    G[31] = word(rt, frame.at(0x1Cu));
}
// Runs only when a2 >= 3. Calls the method at +0x3C of the object at word(a3), then the methods at +0x54 of the objects at
// word(a3+4) and word(a3+8) (a null object calls 08A5BB7C with 0x08CA8B0C); the second and third results are f21 and f20.
// 08A01338(sp, a1) then writes the object at sp; 08A01C8C(object, f21, f20, a2 = the first result, a1 = 0) runs
// (a null object calls 08A5BB7C with 0x08CA8B14 first); 08A5B9EC releases sp.
void func_08A01EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x20u}, {19, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}, {53, 0x34u}, {52, 0x30u}});
    auto &F = ctx.fpr;
    G[6] = static_cast<s32>(G[6]) < 3 ? 1u : 0u;
    if (G[6] == 0u) {
        const u32 source = G[7];             // s1: a3
        const u32 key = G[5];                // s2: a1
        u32 object = G[16];                  // s0
        u32 first = G[19];                   // s3
        const auto sync = [&]() { G[16] = object; G[17] = source; G[18] = key; G[19] = first; };
        const auto member = [&](u32 at, u32 slot) {
            object = word(rt, at);
            if (object == 0u) {
                G[4] = 0x08CA8B0Cu;
                sync();
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            G[3] = vtable;
            G[2] = word(rt, vtable + slot);
            G[4] = object;
            sync();
            call_here(rt, ctx, G[2]);
        };
        member(source, 0x3Cu);
        first = G[2];
        member(source + 4u, 0x54u);
        F[21] = F[0];
        member(source + 8u, 0x54u);
        F[20] = F[0];
        G[4] = frame.at(0u);
        G[5] = key;
        sync();
        call_here(rt, ctx, 0x08A01338u);
        object = word(rt, frame.at(0u));
        F[12] = F[21];
        if (object == 0u) {
            G[4] = 0x08CA8B14u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
            F[12] = F[21];
        }
        F[13] = F[20];
        G[4] = object;
        G[6] = first;
        G[5] = 0u;
        sync();
        call_here(rt, ctx, 0x08A01C8Cu);
        G[4] = frame.at(0u);
        sync();
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[31] = word(rt, frame.at(0x20u));
}
// Runs only when a2 >= 3. Calls the method at +0x3C of the object at word(a3), then the methods at +0x54 of the objects at
// word(a3+4) and word(a3+8) (a null object calls 08A5BB7C with 0x08CA8B0C); the second and third results are f21 and f20.
// 08A01338(sp, a1) then writes the object at sp; 08A01C8C(object, f21, f20, a2 = the first result, a1 = 1) runs
// (a null object calls 08A5BB7C with 0x08CA8B14 first); 08A5B9EC releases sp.
void func_08A01FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x20u}, {19, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}, {53, 0x34u}, {52, 0x30u}});
    auto &F = ctx.fpr;
    G[6] = static_cast<s32>(G[6]) < 3 ? 1u : 0u;
    if (G[6] == 0u) {
        const u32 source = G[7];             // s1: a3
        const u32 key = G[5];                // s2: a1
        u32 object = G[16];                  // s0
        u32 first = G[19];                   // s3
        const auto sync = [&]() { G[16] = object; G[17] = source; G[18] = key; G[19] = first; };
        const auto member = [&](u32 at, u32 slot) {
            object = word(rt, at);
            if (object == 0u) {
                G[4] = 0x08CA8B0Cu;
                sync();
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            G[3] = vtable;
            G[2] = word(rt, vtable + slot);
            G[4] = object;
            sync();
            call_here(rt, ctx, G[2]);
        };
        member(source, 0x3Cu);
        first = G[2];
        member(source + 4u, 0x54u);
        F[21] = F[0];
        member(source + 8u, 0x54u);
        F[20] = F[0];
        G[4] = frame.at(0u);
        G[5] = key;
        sync();
        call_here(rt, ctx, 0x08A01338u);
        object = word(rt, frame.at(0u));
        F[12] = F[21];
        if (object == 0u) {
            G[4] = 0x08CA8B14u;
            sync();
            call_here(rt, ctx, 0x08A5BB7Cu);
            F[12] = F[21];
        }
        F[13] = F[20];
        G[4] = object;
        G[6] = first;
        G[5] = 1u;
        sync();
        call_here(rt, ctx, 0x08A01C8Cu);
        G[4] = frame.at(0u);
        sync();
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[31] = word(rt, frame.at(0x20u));
}
// Runs only when a2 >= 2. Calls 08A85940(sp+8, a3) and reads the pointer at sp+8 (null: 08A5BB7C with 0x08CAD294);
// 08A855E8 of it is the first result, and 08A5B9EC releases sp+8. The same for sp+4 and a3+4 gives the second result;
// the second minus the first, as a float, goes through 08B1ECFC and is added to the first result (as a float); the
// truncated sum is passed to 08A85B1C with sp. Then 08A5BAD8 (a0 and the word at sp, when a0 differs from sp) and 08A5B9EC(sp).
void func_08A38304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19, 0x1Cu}, {21, 0x24u}, {20, 0x20u}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}, {31, 0x28u}});
    auto &F = ctx.fpr;
    const u32 result_cell = frame.at(0u);
    const u32 first_cell = frame.at(8u);
    const u32 second_cell = frame.at(4u);
    const u32 target = G[4];                 // s4: a0
    const u32 source = G[7];                 // s1: a3
    u32 pointer = G[16];                     // s0
    u32 first_result = G[18];                // s2
    const auto sync = [&]() {
        G[16] = pointer; G[17] = source; G[18] = first_result; G[19] = first_cell; G[20] = target; G[21] = second_cell;
    };
    G[6] = static_cast<s32>(G[6]) < 2 ? 1u : 0u;
    if (G[6] == 0u) {
        sync();
        call_set(rt, ctx, 0x08A85940u, {first_cell, source});
        pointer = word(rt, first_cell);
        if (pointer == 0u) {
            sync();
            call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD294u});
        }
        sync();
        first_result = call_set(rt, ctx, 0x08A855E8u, {pointer});
        sync();
        call_set(rt, ctx, 0x08A5B9ECu, {first_cell});
        sync();
        call_set(rt, ctx, 0x08A85940u, {second_cell, source + 4u});
        pointer = word(rt, second_cell);
        if (pointer == 0u) {
            sync();
            call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD294u});
        }
        sync();
        pointer = call_set(rt, ctx, 0x08A855E8u, {pointer});
        pointer -= first_result;
        sync();
        call_set(rt, ctx, 0x08A5B9ECu, {second_cell});
        F[12] = static_cast<float>(static_cast<s32>(pointer));
        sync();
        call_here(rt, ctx, 0x08B1ECFCu);
        F[1] = static_cast<float>(static_cast<s32>(first_result));
        F[0] = F[0] + F[1];
        F[0] = std::bit_cast<float>(static_cast<u32>(trunc_w_s(F[0])));
        sync();
        call_set(rt, ctx, 0x08A85B1Cu, {result_cell, bits_of(F[0])});
        G[4] = target;
        if (target != result_cell) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, result_cell)});
        sync();
        call_set(rt, ctx, 0x08A5B9ECu, {result_cell});
    }
    G[31] = word(rt, frame.at(0x28u));
}
// Registration step for the object at a0: calls 08B85EB8 with the temporary at sp+4, then the method its vtable
// gives (0x108) on that temporary, takes the value back and releases it (08B60804 / 08B8542C / 08A7BC7C / 08A5BA08 /
// 08A5B930), stores the new value at +0x38 and registers the object's tables (08B8A004 twice, 08B87108).
void func_08A52C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x20u}, {19, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s2: a0
    u32 method = 0u;         // s1: the vtable method at +0x108, read before the first call
    u32 found = G[16];       // s0: the temporary at sp+4, then the released value's result
    u32 high = 0x08A50000u;  // s3: the high half of a constant used by the table registrations
    const auto sync = [&]() { G[16] = found; G[17] = method; G[18] = self; G[19] = high; };
    method = word(rt, word(rt, self) + 0x108u);
    found = frame.at(4u);
    G[4] = found;
    G[5] = 0x08CAF4A8u;
    G[6] = frame.at(1u);
    sync();
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = found;
    G[4] = self;
    sync();
    call_here(rt, ctx, method);
    const u32 value = word(rt, frame.at(4u));
    found = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (found != 0x08D74FD0u) {
        sync();
        call_here(rt, ctx, 0x08B60804u);
        G[4] = found;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) {
            sync();
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    sync();
    call_here(rt, ctx, 0x08A7BC7Cu);
    found = G[2];
    G[4] = found;
    if (found != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5BA08u);
    }
    const u32 old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5B930u);
    }
    put(rt, self + 0x38u, found);
    G[4] = self;
    G[5] = 0x08CF6FE0u;
    G[6] = 0x08A52F9Cu;
    sync();
    call_here(rt, ctx, 0x08B8A004u);
    G[4] = self;
    G[5] = 0x08CF6F34u;
    G[6] = 0x08A52F9Cu;
    sync();
    call_here(rt, ctx, 0x08B8A004u);
    G[4] = self;
    G[5] = 0x08CAF518u;
    G[6] = 0x08A52EC4u;
    sync();
    call_here(rt, ctx, 0x08B87108u);
    G[31] = word(rt, frame.at(0x20u));
}
// Registration step for the object at a0: calls 08B85EB8 with the temporary at sp+4, then the method its vtable
// gives (0x108) on that temporary, takes the value back and releases it (08B60804 / 08B8542C / 08A76A94 / 08A5BA08 /
// 08A5B930), stores the new value at +0x38 and registers the object's tables (08B87108 twice, 08B878E8).
void func_08A70820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x1Cu}, {18, 0x18u}, {17, 0x14u}, {16, 0x10u}});
    const u32 self = G[4];   // s2: a0
    u32 method = 0u;         // s1: the vtable method at +0x108, read before the first call
    u32 found = G[16];       // s0: the temporary at sp+4, then the released value's result
    const auto sync = [&]() { G[16] = found; G[17] = method; G[18] = self; };
    method = word(rt, word(rt, self) + 0x108u);
    found = frame.at(4u);
    G[4] = found;
    G[5] = 0x08CB0964u;
    G[6] = frame.at(1u);
    sync();
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = found;
    G[4] = self;
    sync();
    call_here(rt, ctx, method);
    const u32 value = word(rt, frame.at(4u));
    found = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (found != 0x08D74FD0u) {
        sync();
        call_here(rt, ctx, 0x08B60804u);
        G[4] = found;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) {
            sync();
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    sync();
    call_here(rt, ctx, 0x08A76A94u);
    found = G[2];
    G[4] = found;
    if (found != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5BA08u);
    }
    const u32 old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) {
        sync();
        call_here(rt, ctx, 0x08A5B930u);
    }
    put(rt, self + 0x38u, found);
    G[4] = self;
    G[5] = 0x08CB0974u;
    G[6] = 0x08A705F8u;
    sync();
    call_here(rt, ctx, 0x08B87108u);
    G[4] = self;
    G[5] = 0x08CB097Cu;
    G[6] = 0x08A704C8u;
    sync();
    call_here(rt, ctx, 0x08B87108u);
    G[4] = self;
    G[5] = 0x08CB0984u;
    G[6] = 0x08A7051Cu;
    G[7] = 0x08A7051Cu;
    sync();
    call_here(rt, ctx, 0x08B878E8u);
    G[31] = word(rt, frame.at(0x1Cu));
}
void func_08B0DAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[17]); G[17] = 0x08D70000u; put(rt, frame.at(0u), G[16]); G[16] = word(rt, 0x08D7734Cu); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(8u), G[18]); auto ask = [&](std::uint32_t slot) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + slot); call_here(rt, ctx, G[2]); return G[2] != 0u; }; for (; G[16] != 0u; G[16] = word(rt, G[16])) { if (!ask(0x1Cu)) { G[2] = 0u; goto done; } } G[16] = word(rt, 0x08D7734Cu); for (; G[16] != 0u; G[16] = word(rt, G[16])) { const bool yes = ask(0x24u); G[18] = 0u; if (!yes) goto last; } G[16] = word(rt, 0x08D7734Cu); G[18] = 1u; for (; G[16] != 0u; G[16] = word(rt, G[16])) { const bool yes = ask(0x28u); G[18] = 0u; if (!yes) goto last; } G[18] = 1u; last: G[16] = word(rt, 0x08D7734Cu); G[2] = G[18]; for (; G[16] != 0u; G[16] = word(rt, G[16])) { const bool yes = ask(0x2Cu); G[2] = 0u; if (!yes) goto done; } G[2] = G[18]; done: G[31] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// Copies a 60-byte record. The object at a0 gives a value through its method at +0xA0 (kept in s2) and a second one through
// 08B17A98; its method at +0xA4 fills the record at sp+0x40, which is copied to sp+0 and then to the cell at a1 + 0xA8 (both 60
// bytes), and 08B17AA8 gets the kept value, the record's word 13 and the cell's end.
void func_08B168B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{31, 0x90u}, {19, 0x8Cu}, {18, 0x88u}, {17, 0x84u}, {16, 0x80u}});
    const u32 self = G[4];          // s0: a0
    const u32 cell = G[5];          // s3: a1, the destination cell
    u32 kept = G[18];               // s2: the result of the method at +0xA0
    const u32 record = frame.at(0x40u);   // s1: the record filled by the method at +0xA4
    const auto sync = [&]() { G[16] = self; G[17] = record; G[18] = kept; G[19] = cell; };
    const u32 vtable = word(rt, self);
    const u32 method0 = word(rt, vtable + 0xA0u);
    G[3] = vtable;
    G[2] = method0;
    G[4] = self;
    sync();
    call_here(rt, ctx, method0);
    kept = G[2];
    G[4] = kept;
    sync();
    call_here(rt, ctx, 0x08B17A98u);
    const u32 third = G[2];
    const u32 vtable2 = word(rt, self);
    const u32 method4 = word(rt, vtable2 + 0xA4u);
    G[3] = vtable2;
    G[2] = method4;
    G[4] = record;
    G[5] = self;
    G[6] = third;
    sync();
    call_here(rt, ctx, method4);
    for (u32 i = 0; i < 15u; ++i) put(rt, frame.at(4u * i), word(rt, frame.at(0x40u + 4u * i)));
    for (u32 i = 0; i < 15u; ++i) put(rt, cell + 0xA8u + 4u * i, word(rt, frame.at(4u * i)));
    G[2] = word(rt, frame.at(0x38u));
    G[3] = word(rt, frame.at(0x30u));
    G[4] = kept;
    G[5] = word(rt, frame.at(0x34u));
    G[6] = cell + 0xD8u;
    G[7] = frame.at(0x30u);
    sync();
    call_here(rt, ctx, 0x08B17AA8u);
    G[31] = word(rt, frame.at(0x90u));
}
void func_08B44F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); const std::uint32_t local = frame.at(0u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4] + 0x12Cu; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[3] = word(rt, G[4]); put(rt, G[4] + 0xBCu, 0u); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] != 0u) { G[18] = 1u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x3Cu); call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[16] + 0x8DCu; G[7] = G[3]; call_here(rt, ctx, 0x08B3F098u); G[4] = G[17]; if (G[2] != 0u) { store8(G[2] + 5u, G[18]); call_here(rt, ctx, 0x08B3457Cu); G[3] = 1u; store8(G[16] + 0xB9u, G[18]); } else { G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = 0xFFFFFFFFu; G[3] = 0u; put(rt, G[16] + 0xBCu, G[2]); } } else { put(rt, local, 0u); put(rt, local + 4u, 0u); put(rt, local + 8u, 0u); put(rt, local + 0xCu, 0u); call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[4] = G[17]; put(rt, local + 0xCu, G[3]); put(rt, local + 8u, G[2]); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; G[5] = 3u; G[6] = local; G[7] = 0x10u; G[8] = 1u; call_here(rt, ctx, 0x08B429D0u); G[3] = 1u; if (G[2] == 0u) { G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0xBCu, G[2]); G[3] = 0u; } } G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[2] = G[3]; } } }
// Member-pointer call: a0 is `this`, the word at +0x18 is the pointer's adjustment (odd: a virtual slot), the word at +0x14 its
// function. Calls it on the adjusted `this` with the value at a2, then the member at +0x1C (the same rule with the
// returned value and the flag at +0x20) with a temporary; the temporaries are released through 08BE9EEC / 08A5BAD8 /
// 08A5B9EC, and the result word is checked with 08B60804 / 08B8542C.
void func_08C037D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[4] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[2] = G[4] & 1u; G[5] = word(rt, G[16] + 0x14u); if (G[2] != 0u) { G[2] = sra(G[4], 1); G[4] = G[6] + G[2]; G[2] = word(rt, G[4]) + G[5]; G[2] = word(rt, G[2]); } else { G[2] = sra(G[4], 1); G[4] = G[6] + G[2]; G[2] = G[5]; } call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x20u); G[6] = G[2]; G[2] = G[5] & 1u; if (G[2] == 0u) G[3] = word(rt, G[16] + 0x1Cu); else { G[2] = sra(G[5], 1); G[2] = G[6] + G[2]; G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x1Cu); G[3] += G[4]; G[3] = word(rt, G[3]); } G[16] = frame.at(4u); G[5] = sra(G[5], 1); G[5] = G[6] + G[5]; G[4] = G[16]; G[17] = frame.at(8u); call_here(rt, ctx, G[3]); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08BE9EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[17]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_088287C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(8u); put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; G[4] = G[17]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[6]; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[18] = G[7]; call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08C99B4Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[17]; G[17] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[19]) > 0) { G[2] = word(rt, G[18]); G[19] = frame.at(4u); if (G[2] == 0u) { G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x0885BEE0u); } else { G[5] = G[18]; G[4] = G[19]; call_here(rt, ctx, 0x088435A8u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9A1E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x0885BEE0u); } } else { G[4] = G[17]; call_here(rt, ctx, 0x0885BF50u); G[5] = G[2]; G[4] = value; call_here(rt, ctx, 0x08844530u); G[5] = word(rt, value); if (G[20] != value) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = value; call_here(rt, ctx, 0x08A5B9ECu); } G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_253
} // namespace gt::game

#define HOT253(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_253::name, gt::ReturnKind::kind)
HOT253(0x08827890u, func_08827890, Word);
HOT253(0x0882AB54u, func_0882AB54, Word);
// HOT253(0x08833EB8u, func_08833EB8, Word);  // no comparable synthetic case yet
// HOT253(0x0883932Cu, func_0883932C, Word);  // no comparable synthetic case yet
// HOT253(0x088DCFD0u, func_088DCFD0, Word);  // no comparable synthetic case yet
HOT253(0x0891C920u, func_0891C920, Word);
// HOT253(0x08937460u, func_08937460, Word);  // no comparable synthetic case yet
HOT253(0x0899A540u, func_0899A540, Word);
HOT253(0x089B3A9Cu, func_089B3A9C, Word);
HOT253(0x089D5970u, func_089D5970, Word);
HOT253(0x08A32BF4u, func_08A32BF4, Word);
HOT253(0x08A01EE8u, func_08A01EE8, Word);
HOT253(0x08A01FFCu, func_08A01FFC, Word);
HOT253(0x08A38304u, func_08A38304, Word);
HOT253(0x08A52C1Cu, func_08A52C1C, Word);
HOT253(0x08A70820u, func_08A70820, Word);
// HOT253(0x08B0DAB8u, func_08B0DAB8, Word);  // no comparable synthetic case yet
HOT253(0x08B168B8u, func_08B168B8, Word);
// HOT253(0x08B44F40u, func_08B44F40, Word);  // no comparable synthetic case yet
// HOT253(0x08C037D0u, func_08C037D0, Word);  // no comparable synthetic case yet
// HOT253(0x088287C4u, func_088287C4, Word);  // no comparable synthetic case yet
