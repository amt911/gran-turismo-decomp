// Hot batch 236: fifty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, flag scans, block copies, destructors and float copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_236 {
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

// 0x0881E8E4 (a0 = the destination string, a2 = a count, a3 = a pointer to an object): with a count above 0, the text at frame +4 (0x0881BD98, with
// 0x08A5BB7C(0x08C98F48) when it is null) gives a number through 0x0881B068 and is released; the object (0x08A5BB7C(0x08C98EFC) when null) has its
// virtual +0x3C called and 0x0881AF04(number, result) turns that into a value, which 0x08857EE4(frame +0, value, 0) formats. The destination takes the
// slot (0x08A5BAD8 unless it is the slot) and the slot is released (0x08A5B9EC).
void func_0881E8E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4], count = ctx.gpr[6], object_pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {20u, 0x20u}, {18u, 0x18u}, {31u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 text = frame.at(0x4u), slot = frame.at(0x0u);
    ctx.gpr[19] = text;
    ctx.gpr[20] = destination;
    ctx.gpr[18] = object_pointer;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x0881BD98u, {text});
    const u32 held = word(rt, text);
    ctx.gpr[16] = held;
    if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 number = call_set(rt, ctx, 0x0881B068u, {held});
    ctx.gpr[17] = number;
    call_set(rt, ctx, 0x08A5B9ECu, {text});
    const u32 object = word(rt, object_pointer);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
    const u32 value = call_set(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    const u32 turned = call_set(rt, ctx, 0x0881AF04u, {number, value});
    call_set(rt, ctx, 0x08857EE4u, {slot, turned, 0u});
    if (destination != slot) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0882DE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], count = ctx.gpr[6], source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {16u, 0x10u}});
    const u32 slot = frame.at(0x4u), temporary = frame.at(0u);
    ctx.gpr[17] = slot;
    ctx.gpr[19] = object;
    ctx.gpr[18] = source;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088297A8u, {slot, ctx.gpr[5]});
    const u32 holder = word(rt, slot);
    ctx.gpr[16] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 inner = call_set(rt, ctx, 0x088294D0u, {holder});
    ctx.gpr[16] = inner;
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 target = call_set(rt, ctx, 0x0885EDF8u, {inner});
    ctx.gpr[17] = target;
    const u32 node = word(rt, source);
    ctx.gpr[16] = node;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 chosen = call_set(rt, ctx, word(rt, word(rt, node) + 0x3Cu), {node});
    const u32 made = call_set(rt, ctx, 0x088D76ECu, {target, chosen});
    call_set(rt, ctx, 0x08A85B1Cu, {temporary, 0u});
    if (object != temporary) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}
// 0x0882FA68 (a0 = the destination, a1 = the argument, a2 = the count, a3 = the object): when a2 > 0, calls the object's
// virtual +0x30 (asserting 0x08C9A2B4 when null) and keeps the result in s2, fills a slot at frame+4 with
// 0x088297A8(frame+4, a1), turns its object into a text with 0x088294D0/0x0885EDF8 (asserting 0x08C9A2F8 when null),
// releases the slot, stores s2 at text+0x5BA and hands the text to 0x08A85B1C(frame, 0), releasing the destination's
// text when it differs from frame. v0 = the last call's result.
void func_0882FA68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x24u}, {18u, 0x18u}, {16u, 0x10u}});
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 held = word(rt, object);
        ctx.gpr[16] = held;
        if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 target = word(rt, word(rt, held) + 0x30u);
        const u32 result = call_set(rt, ctx, target, {held});
        ctx.gpr[18] = result;
        call_set(rt, ctx, 0x088297A8u, {frame.at(4u), argument});
        const u32 slot = word(rt, frame.at(4u));
        ctx.gpr[16] = slot;
        if (slot == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        call_set(rt, ctx, 0x088294D0u, {slot});
        const u32 converted = call_set(rt, ctx, 0x0885EDF8u, {ctx.gpr[2]});
        ctx.gpr[16] = converted;
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        store8(converted + 0x5BAu, result);
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 0u});
        if (destination != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x088313DC (a0 = the destination string, a2 = a count, a3 = a pointer to an object): with a count above 0, the text at frame +4 (0x088297A8, with
// 0x08A5BB7C(0x08C9A2F8) when it is null) becomes a number (0x088294D0) and is released (0x08A5B9EC); 0x0885EDEC(number) turns it into a value and the
// object (0x08A5BB7C(0x08C9A2B4) when null) has its virtual +0x3C called, whose result 0x088DF13C(value, result) turns into the object whose word at
// +0x7C 0x08A85B1C formats on the frame at +0. The destination takes that slot (0x08A5BAD8 unless it is the slot) and the slot is released.
void func_088313DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4], count = ctx.gpr[6], object_pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {16u, 0x10u}});
    const u32 text = frame.at(0x4u), slot = frame.at(0x0u);
    ctx.gpr[17] = text;
    ctx.gpr[19] = destination;
    ctx.gpr[18] = object_pointer;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088297A8u, {text});
    const u32 held = word(rt, text);
    ctx.gpr[16] = held;
    if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 number = call_set(rt, ctx, 0x088294D0u, {held});
    ctx.gpr[16] = number;
    call_set(rt, ctx, 0x08A5B9ECu, {text});
    const u32 value = call_set(rt, ctx, 0x0885EDECu, {number});
    ctx.gpr[17] = value;
    const u32 object = word(rt, object_pointer);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 called = call_set(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    const u32 result = call_set(rt, ctx, 0x088DF13Cu, {value, called});
    call_set(rt, ctx, 0x08A85B1Cu, {slot, word(rt, result + 0x7Cu)});
    if (destination != slot) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}
// Adds one entry to the target behind the +4 slot when the count is positive: resolves the slot with 0x088297A8 and
// 0x088294D0 (asserting the inner pointer) and releases it, turns it into the target with 0x0885EDF8, asks the node at
// the source pointer (asserted) for its +0x3C virtual value and hands both to 0x088D76EC; the result is published
// from the +0 temporary with 0x08A85B1C, moved into the object and the temporary released.
// 0x0886B6F0 (a0 = 1, a1 = 0xFFFF): calls 0x08B93A70(slot) for each 12-byte slot from 0x08CE2E58 up to 0x08CE2E88,
// clears the word at 0x08CE2E88 and tail-jumps to 0x08B28DCC with a0 = 0x08CE2E30. With a0 = 0 and a1 = 0xFFFF it calls
// 0x08B28DC4(0x08CE2E30), then calls the virtual slot 0 of the object in each slot from 0x08CE2E7C down to 0x08CE2E58 with
// the slot as a0 (v0 after it is the last callee's). Any other arguments return v0 = 0xFFFF.
void func_0886B6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        ctx.gpr[2] = 0xFFFFu;
        if (ctx.gpr[4] == 1u) {
            if (ctx.gpr[5] == 0xFFFFu) {
                ctx.gpr[18] = 0x08CE0000u;
                ctx.gpr[17] = 0x08CE2E88u;
                u32 slot = 0x08CE2E58u;
                do {
                    ctx.gpr[4] = slot;
                    slot += 0xCu;
                    ctx.gpr[16] = slot;
                    call_here(rt, ctx, 0x08B93A70u);
                } while (slot != ctx.gpr[17]);
                ctx.gpr[2] = 0x08CE2E58u;
                put(rt, ctx.gpr[2] + 0x30u, 0u);
                ctx.gpr[4] = 0x08CE2E30u;
                tail = true;
            }
        } else if (ctx.gpr[4] == 0u && ctx.gpr[5] == 0xFFFFu) {
            ctx.gpr[4] = 0x08CE2E30u;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[2] = 0x08CE2E88u;
            ctx.gpr[18] = 0x08CE2E58u;
            ctx.gpr[3] = ctx.gpr[2];
            u32 slot = 0x08CE2E7Cu;
            for (;;) {
                ctx.gpr[2] = word(rt, slot);
                ctx.gpr[16] = slot;
                ctx.gpr[3] = word(rt, ctx.gpr[2]);
                ctx.gpr[4] = slot;
                ctx.gpr[17] = slot - 0xCu;
                call_here(rt, ctx, ctx.gpr[3]);
                ctx.gpr[3] = slot;
                if (slot == 0x08CE2E58u) break;
                slot -= 0xCu;
            }
        }
    }
    if (tail) jump(ctx, 0x08B28DCCu);
}
void func_08879CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; put(rt, frame.at(0x28u), G[31]); G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[16] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[5] = 2u; if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = word(rt, G[17]); call_here(rt, ctx, 0x0886B4E8u); G[16] = G[2]; } G[4] = word(rt, G[17]); call_here(rt, ctx, 0x0886B080u); G[4] = G[2]; G[5] = G[16]; G[6] = 0u; G[7] = 0u; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } G[4] = G[17]; call_here(rt, ctx, 0x08875524u); G[4] = G[2]; G[5] = 0u; call_here(rt, ctx, 0x0887BEF4u); G[4] = word(rt, G[17]); call_here(rt, ctx, 0x0886BFC0u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x088B17A8 (a0 = an object, a1 = a source, a2 = a count, f12 = a scale): returns 0 unless the object's word +8 is set and
// its byte +0x328 is set. Then 0x088B16A4(a1) gives an index i and the table word at object + 4i + 0x2CC is the element; when
// it is not null, 0x088BB44C(frame +0x10, element, frame +0, object + 0x10; stack: s1, 0, 0, -1) runs, then 0x088BDA50(object's
// word +8, frame +0x10, object + 0x10, frame +0). The result is f0 * 3.6 truncated toward zero. f12 is kept in f20 for the call.
void func_088B17A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x100u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0xD4u}, {16u, 0xD0u}, {18u, 0xD8u}, {19u, 0xDCu}, {31u, 0xE0u}, {52u, 0xF0u}});
    ctx.fpr[20] = ctx.fpr[12];
    const u32 object = ctx.gpr[4];
    ctx.gpr[17] = ctx.gpr[6];
    ctx.gpr[4] = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    if (word(rt, object + 8u) == 0u || load8(object + 0x328u) == 0u) return;
    ctx.gpr[18] = object + 0x10u;
    call_here(rt, ctx, 0x088B16A4u);
    const u32 index = ctx.gpr[2];
    ctx.gpr[8] = index;
    ctx.gpr[2] = (index << 2) + object;
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x2CCu);
    ctx.gpr[19] = frame.at(0x10u);
    ctx.gpr[4] = ctx.gpr[19];
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = ctx.gpr[18];
    ctx.gpr[5] = ctx.gpr[3];
    if (ctx.gpr[3] == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, frame.at(0xCu), ctx.gpr[2]);
    put(rt, frame.at(0u), ctx.gpr[17]);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    call_here(rt, ctx, 0x088BB44Cu);
    ctx.fpr[12] = ctx.fpr[20];
    ctx.gpr[4] = word(rt, object + 8u);
    ctx.gpr[5] = ctx.gpr[19];
    ctx.gpr[6] = ctx.gpr[18];
    ctx.gpr[7] = frame.at(0u);
    call_here(rt, ctx, 0x088BDA50u);
    ctx.gpr[1] = 0x40666666u;
    ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
    ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0])));
    ctx.gpr[2] = bits_of(ctx.fpr[0]);
}
void func_088F3484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    u32 first = (ctx.gpr[5] + 1u) & 3u;
    const u32 second = (ctx.gpr[6] + 1u) & 3u;
    const u32 rows = ctx.gpr[7];
    const u32 pairs = ctx.gpr[8];
    const u32 block = ctx.gpr[9];
    const u32 first_block = ctx.gpr[10];
    const u32 corner_rows = ctx.gpr[11];
    put_float(rt, rows, float_at(rt, first_block));
    put_float(rt, rows + 0x4u, float_at(rt, first_block + 0x4u));
    put_float(rt, rows + 0x8u, float_at(rt, first_block + 0x8u));
    put_float(rt, pairs, float_at(rt, first_block + 0xCu));
    put_float(rt, pairs + 0x4u, float_at(rt, first_block + 0x10u));
    put_float(rt, rows + 0xCu, float_at(rt, block));
    put_float(rt, rows + 0x10u, float_at(rt, block + 0x4u));
    put_float(rt, rows + 0x14u, float_at(rt, block + 0x8u));
    put_float(rt, pairs + 0x8u, float_at(rt, block + 0xCu));
    put_float(rt, pairs + 0xCu, float_at(rt, block + 0x10u));
    u32 row_out = rows + 0x18u;
    u32 pair_out = pairs + 0x10u;
    u32 count = 2u;
    while (first != second) {
        const u32 source = corner_rows + first * 12u;
        put_float(rt, row_out, float_at(rt, source));
        put_float(rt, row_out + 0x4u, float_at(rt, source + 0x4u));
        put_float(rt, row_out + 0x8u, float_at(rt, source + 0x8u));
        row_out += 0xCu;
        const u32 table = word(rt, owner + 0x1A4u) + first * 8u;
        put_float(rt, pair_out, float_at(rt, table));
        put_float(rt, pair_out + 0x4u, float_at(rt, table + 0x4u));
        pair_out += 0x8u;
        ++count;
        first = (first + 1u) & 3u;
    }
    ctx.gpr[2] = count;
}
// 0x089192D8 (a0 = the object, a1 = ?, a3 = a value for a1 of 0x089261BC; v0 = whatever the copy leaves): 0x089261BC(object, a1, a3) decides
// whether 0x089277A4(word(object + 0x1E0), 3) or (..., 0xC) supplies the data; the 0x1D0 bytes at its +0x10 are copied to the object's +0x10 and
// the four floats at object's +0x50 to +0x1E4.
void func_089192D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = object;
    const u32 choice = call_set(rt, ctx, 0x089261BCu, {object, ctx.gpr[5], ctx.gpr[7], ctx.gpr[7]});
    const u32 source = call_set(rt, ctx, 0x089277A4u, {word(rt, object + 0x1E0u), choice != 0u ? 0x3u : 0xCu});
    for (u32 offset = 0x10u; offset != 0x1E0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset), second = word(rt, source + offset + 0x4u);
        const u32 third = word(rt, source + offset + 0x8u), fourth = word(rt, source + offset + 0xCu);
        put(rt, object + offset, first);
        put(rt, object + offset + 0x4u, second);
        put(rt, object + offset + 0x8u, third);
        put(rt, object + offset + 0xCu, fourth);
    }
    const u32 floats = object + 0x50u, copy = object + 0x1E4u;
    ctx.gpr[2] = floats;
    put_float(rt, copy, float_at(rt, floats));
    put_float(rt, copy + 0x4u, float_at(rt, floats + 0x4u));
    put_float(rt, copy + 0x8u, float_at(rt, floats + 0x8u));
    put_float(rt, copy + 0xCu, float_at(rt, floats + 0xCu));
}
// 0x088F3484 (a0 = the owner, a1 / a2 = two corner indices, a3 = the 12-byte row output, t0 = the 8-byte pair output, t1 = a 5-float block, t2 = another
// 5-float block, t3 = 12-byte corner rows; v0 = the number of rows written): the two 12-byte rows at a3 take the first three floats of t2 and of t1 (a3 and
// a3 + 0xC), the pairs at t0 take t2's fourth and fifth floats (t0) and t1's (t0 + 8). Then (a1 + 1) & 3 up to (a2 + 1) & 3, exclusive, each index copies
// its 12-byte row from t3 to the rows after them and its 8-byte pair from the owner's word +0x1A4 to the pairs after them; the count starts at 2 and grows.
// Scans a two-byte-wide table from the first pointer to the second: two presence queries (0x35 and 0x38) seed
// a bit set (+8 when the second is present), then each entry whose low byte is 6 or 0xB answers another query
// (0x36 sets +2, 0x39 sets +4) and the scan advances two bytes, reloading the end pointer after each query.
// Returns the accumulated bits.
void func_0892B0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {19u, 0xCu}, {31u, 0x18u}, {17u, 0x4u}, {16u, 0x0u}, {21u, 0x14u}, {20u, 0x10u}});
    ctx.gpr[18] = argument;
    ctx.gpr[19] = object;
    u32 status = call_set(rt, ctx, 0x08B21410u, {argument, 0x35u});
    const u32 second = call_set(rt, ctx, 0x08B21410u, {argument, 0x38u});
    u32 position = word(rt, object);
    u32 limit = word(rt, object + 0x4u);
    if (second != 0u) status |= 0x8u;
    ctx.gpr[17] = status;
    ctx.gpr[16] = position;
    if (limit != position) {
        for (;;) {
            const u32 character = load8(position);
            if (character == 0x6u) {
                const u32 present = call_set(rt, ctx, 0x08B21410u, {argument, 0x36u});
                limit = word(rt, object + 0x4u);
                if (present != 0u) status |= 0x2u;
                position += 0x2u;
            } else if (character == 0xBu) {
                const u32 present = call_set(rt, ctx, 0x08B21410u, {argument, 0x39u});
                limit = word(rt, object + 0x4u);
                if (present != 0u) status |= 0x4u;
                position += 0x2u;
            } else {
                position += 0x2u;
            }
            if (limit == position) break;
        }
    }
    ctx.gpr[16] = position;
    ctx.gpr[17] = status;
    ctx.gpr[2] = status;
}
// Scans a two-byte-wide table from the first pointer to the second: two presence queries (0x35 and 0x38) seed
// a bit set (+8 when the second is present), then each entry whose low byte is 6 or 0xB answers another query
// (0x36 sets +2, 0x39 sets +4) and the scan advances two bytes, reloading the end pointer after each query.
// Returns the accumulated bits.
// Copies the 0x3C bytes at frame +0x40 to frame +0, 16 bytes at a time, then the last 3 words.
static void copy_block(psprecomp::Runtime &rt, std::uint32_t &source, std::uint32_t &destination) {
    const u32 w0 = word(rt, source), w1 = word(rt, source + 4u), w2 = word(rt, source + 8u), w3 = word(rt, source + 0xCu);
    put(rt, destination, w0);
    put(rt, destination + 4u, w1);
    put(rt, destination + 8u, w2);
    put(rt, destination + 0xCu, w3);
    source += 0x10u;
    destination += 0x10u;
}

// 0x08938B0C (a0 = a record, a2 = a pointer, a3 = a value): 0x08B10170 fills frame +0x40 (0x3C bytes, copied to frame +0), then
// record+8 = a3 and record+4 = a2. If the word at a2 is 0x42445447, 0x08938AA4(record, a2) and 0x0893A31C(record+0x28, word of
// word(record+4)+0xC, 3) run and the result is record+8's word; otherwise the result is a3 (-1).
void func_08938B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x80u}, {17u, 0x84u}, {18u, 0x88u}, {19u, 0x8Cu}, {31u, 0x90u}});
    ctx.gpr[8] = 1u;
    ctx.gpr[18] = ctx.gpr[4];
    ctx.gpr[19] = ctx.gpr[7];
    ctx.gpr[17] = ctx.gpr[6];
    ctx.gpr[16] = frame.at(0x40u);
    ctx.gpr[4] = ctx.gpr[16];
    call_here(rt, ctx, 0x08B10170u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = frame.at(0x70u);
    do {
        copy_block(rt, ctx.gpr[16], ctx.gpr[6]);
    } while (ctx.gpr[16] != ctx.gpr[7]);
    put(rt, ctx.gpr[18] + 8u, ctx.gpr[19]);
    ctx.gpr[7] = 0xFFFFFFFFu;
    put(rt, ctx.gpr[18] + 4u, ctx.gpr[17]);
    const u32 tail8 = word(rt, ctx.gpr[16] + 8u);
    const u32 tail0 = word(rt, ctx.gpr[16]);
    const u32 tail4 = word(rt, ctx.gpr[16] + 4u);
    const u32 magic_at = word(rt, ctx.gpr[17]);
    put(rt, ctx.gpr[6] + 8u, tail8);
    put(rt, ctx.gpr[6], tail0);
    put(rt, ctx.gpr[6] + 4u, tail4);
    ctx.gpr[2] = 0x42445447u;
    if (magic_at == 0x42445447u) {
        ctx.gpr[5] = ctx.gpr[17];
        ctx.gpr[4] = ctx.gpr[18];
        call_here(rt, ctx, 0x08938AA4u);
        ctx.gpr[2] = word(rt, ctx.gpr[18] + 4u);
        ctx.gpr[4] = ctx.gpr[18] + 0x28u;
        ctx.gpr[6] = 3u;
        ctx.gpr[5] = word(rt, ctx.gpr[2] + 0xCu);
        call_here(rt, ctx, 0x0893A31Cu);
        ctx.gpr[7] = word(rt, ctx.gpr[18] + 8u);
    }
    ctx.gpr[2] = ctx.gpr[7];
}
void func_08997A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CCBE20u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, G[4], G[2]); G[2] = 0x08CCC078u; G[4] += 0x184u; put(rt, G[17] + 0x38u, G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x180u; call_here(rt, ctx, 0x08A5B9ECu); G[3] = G[17] + 0x158u; G[2] = G[17] + 0x170u; if (G[3] == 0u) goto members; G[16] = G[17] + 0x164u; G[18] = 2u; if (G[3] == G[2]) { G[4] = word(rt, G[17] + 0x154u); goto release; } element: G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BF0F4Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) { G[18] -= 1u; call_here(rt, ctx, 0x08A5BC54u); } else { G[18] -= 1u; } { const bool last = G[18] == 0u; G[16] -= 0xCu; if (!last) goto element; } members: G[4] = word(rt, G[17] + 0x154u); release: if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[17]; call_here(rt, ctx, 0x08994D78u); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A4FB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x120u); put(rt, frame.at(0x114u), G[17]); put(rt, frame.at(0x110u), G[16]); put(rt, frame.at(0x118u), G[31]); G[17] = G[4]; call_here(rt, ctx, 0x08A4F8B4u); G[16] = G[2]; G[4] = 0u; if (G[2] != 0u) { G[4] = G[2]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08C7AC78u); G[4] = 0u; if (G[2] == 0u) { G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A4F76Cu); ctx.fpr[0] = float_at(rt, frame.at(0x30u)); ctx.fpr[1] = float_at(rt, frame.at(0x34u)); G[6] = load16(frame.at(0x50u)); ctx.fpr[2] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); ctx.fpr[1] = -ctx.fpr[1]; G[7] = G[6] & 0xFFu; G[5] = G[7] & 3u; G[2] = bits_of(ctx.fpr[2]); ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[1]))); G[4] = G[2] + 1u; G[2] = load16(frame.at(0x52u)); store8(G[17] + 6u, G[4]); store8(G[17] + 5u, G[2]); G[2] = bits_of(ctx.fpr[0]); store8(G[17] + 4u, G[6]); G[3] = G[2] + 1u; store8(G[17] + 7u, G[3]); if (G[5] != 0u) { G[2] = G[7] + 1u; do { G[7] = G[2] & 0xFFu; G[3] = G[7] & 3u; G[2] = G[7] + 1u; } while (G[3] != 0u); store8(G[17] + 4u, G[7]); } G[3] = load8(G[17] + 5u); G[2] = G[7] >> 1; G[4] = 1u; { const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[3]); ctx.lo = static_cast<std::uint32_t>(product); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32); } G[2] = ctx.lo; G[2] += 0xFu; G[2] &= ~0xFu; store16(G[17] + 0x12u, G[2]); } } G[17] = word(rt, frame.at(0x114u)); G[16] = word(rt, frame.at(0x110u)); G[2] = G[4]; } } }
void func_08AB4168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x18u), G[18]); G[4] = 0x08CB3D0Cu; G[18] = frame.at(8u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[6]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[5] = G[17]; G[4] = G[20]; call_here(rt, ctx, 0x08AB4090u); G[5] = G[20]; G[4] = G[18]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = G[18]; G[4] = G[19]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08ACA674 (a1 = a string, a2 = a destination buffer, a3 = its length): with a string that 0x08ACA4BC accepts and a buffer and length set, the text at
// +8 is copied into the 0x40-byte buffer at frame +4 (0x08ACA30C) and the count at +0x22C goes through 0x08ACA438 into the zeroed word at frame +0; the
// two must not fail (a negative status ends there). Then 0x08B3767C(destination, length, 0x08CB49A4, frame +4, count) formats the text. v0 = the last
// status (0x80001000 when nothing ran).
void func_08ACA674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 text = ctx.gpr[5], destination = ctx.gpr[6], length = ctx.gpr[7];
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x5Cu}, {18u, 0x58u}, {16u, 0x50u}, {31u, 0x64u}, {20u, 0x60u}, {17u, 0x54u}});
    const u32 buffer = frame.at(0x4u), count_slot = frame.at(0x0u);
    ctx.gpr[16] = text;
    ctx.gpr[18] = destination;
    ctx.gpr[19] = length;
    u32 status = 0x80000000u | 0x1000u;
    ctx.gpr[17] = status;
    if (text == 0u) {
        ctx.gpr[2] = status;
        return;
    }
    if (call_set(rt, ctx, 0x08ACA4BCu, {text}) == 0u) {
        ctx.gpr[2] = status;
        return;
    }
    if (destination == 0u || length == 0u) {
        ctx.gpr[2] = status;
        return;
    }
    ctx.gpr[20] = buffer;
    put(rt, count_slot, 0u);
    status = call_set(rt, ctx, 0x08ACA30Cu, {text + 0x8u, buffer, 0x40u});
    ctx.gpr[17] = status;
    if (static_cast<s32>(status) < 0) {
        ctx.gpr[2] = status;
        return;
    }
    status = call_set(rt, ctx, 0x08ACA438u, {text + 0x22Cu, count_slot});
    ctx.gpr[17] = status;
    if (static_cast<s32>(status) < 0) {
        ctx.gpr[2] = status;
        return;
    }
    call_set(rt, ctx, 0x08B3767Cu, {destination, length, 0x08CB49A4u, buffer, word(rt, count_slot)});
    ctx.gpr[2] = status;
}
// 0x08AE2F08 (a0 = a value): the node after the head at 0x08D40944 is taken if its word +8 is not negative (else the node
// is 0). A node is moved out of its list, its record at node+0x14 gets word +8 = -1, +0xC = 0, its +0x10 = a0, and the record
// is linked at the head 0x08D40934; the result is the node's word +8. With no node, 0x08AD83B8 is called when 0x08CDFB3C has bit 1
// set (a debug trace), and the result is -1.
void func_08AE2F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    ctx.gpr[2] = 0x08D40000u;
    ctx.gpr[7] = 0x08D40944u;
    ctx.gpr[3] = word(rt, ctx.gpr[7] + 4u);
    ctx.gpr[5] = 0u;
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
    ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
    if (ctx.gpr[2] == 0u) ctx.gpr[5] = ctx.gpr[3];
    const u32 node = ctx.gpr[5];
    if (node != 0u) {
        const u32 record = node + 0x14u;
        ctx.gpr[3] = record;
        ctx.gpr[6] = word(rt, node);
        const u32 next = ctx.gpr[6];
        put(rt, record + 8u, 0xFFFFFFFFu);
        ctx.gpr[2] = 1u;
        ctx.gpr[7] -= 0x10u;
        put(rt, record + 0xCu, 0u);
        put(rt, record + 4u, record);
        put(rt, node + 0x14u, record);
        put(rt, node + 0x10u, ctx.gpr[4]);
        put(rt, node + 0xCu, ctx.gpr[2]);
        if (next != node) {
            const u32 prev = word(rt, node + 4u);
            put(rt, next + 4u, prev);
            put(rt, node + 4u, node);
            put(rt, prev, next);
            put(rt, node, node);
        }
        ctx.gpr[2] = 0x08D40000u;
        ctx.gpr[3] = word(rt, 0x08D40934u);
        put(rt, node + 4u, ctx.gpr[7]);
        put(rt, ctx.gpr[3] + 4u, node);
        ctx.gpr[2] = word(rt, node + 4u);
        put(rt, node, ctx.gpr[3]);
        ctx.gpr[4] = word(rt, node + 8u);
        put(rt, ctx.gpr[2], node);
    } else {
        ctx.gpr[2] = 0x08CE0000u;
        ctx.gpr[3] = word(rt, 0x08CDFB3Cu);
        ctx.gpr[5] = 0x08C9145Cu;
        ctx.gpr[7] = 0x08C914A4u;
        ctx.gpr[3] &= 2u;
        ctx.gpr[6] = 0x10Cu;
        if (ctx.gpr[3] != 0u) {
            ctx.gpr[2] = 0x08CE0000u;
            ctx.gpr[4] = word(rt, 0x08CDFB44u);
            call_here(rt, ctx, 0x08AD83B8u);
        }
        ctx.gpr[4] = 0xFFFFFFFFu;
    }
    ctx.gpr[2] = ctx.gpr[4];
}
// 0x08B16CC4 (a0 = an object, a1 = a destination): the object's virtual +0xAC fills frame +0x40 (a1 = the object, a2 = the
// destination); that 0x3C-byte record is copied to frame +0 and from there to destination + 0xA8, 16 bytes at a time with the
// last 3 words after each run.
void func_08B16CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x84u}, {16u, 0x80u}, {31u, 0x88u}});
    ctx.gpr[17] = ctx.gpr[5];
    ctx.gpr[6] = ctx.gpr[17];
    ctx.gpr[16] = frame.at(0x40u);
    ctx.gpr[5] = ctx.gpr[4];
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xACu);
    ctx.gpr[4] = ctx.gpr[16];
    call_here(rt, ctx, ctx.gpr[3]);
    ctx.gpr[8] = frame.at(0u);
    ctx.gpr[6] = frame.at(0x70u);
    do {
        copy_block(rt, ctx.gpr[16], ctx.gpr[8]);
    } while (ctx.gpr[16] != ctx.gpr[6]);
    ctx.gpr[2] = word(rt, ctx.gpr[16] + 8u);
    ctx.gpr[3] = word(rt, ctx.gpr[16]);
    ctx.gpr[4] = word(rt, ctx.gpr[16] + 4u);
    ctx.gpr[6] = ctx.gpr[17] + 0xA8u;
    put(rt, ctx.gpr[8] + 8u, ctx.gpr[2]);
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[9] = frame.at(0x30u);
    put(rt, ctx.gpr[8], ctx.gpr[3]);
    put(rt, ctx.gpr[8] + 4u, ctx.gpr[4]);
    do {
        copy_block(rt, ctx.gpr[7], ctx.gpr[6]);
    } while (ctx.gpr[7] != ctx.gpr[9]);
    ctx.gpr[2] = word(rt, ctx.gpr[7] + 8u);
    ctx.gpr[3] = word(rt, ctx.gpr[7]);
    ctx.gpr[4] = word(rt, ctx.gpr[7] + 4u);
    put(rt, ctx.gpr[6] + 8u, ctx.gpr[2]);
    put(rt, ctx.gpr[6], ctx.gpr[3]);
    put(rt, ctx.gpr[6] + 4u, ctx.gpr[4]);
}
void func_08B2F468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = object;
    store8(object + 0x6u, 1u);
    put(rt, object + 0x12A8u, 0xFFFFFFFFu);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    put(rt, object + 0xA0u, 0u);
    put(rt, object + 0xA4u, 0u);
    put(rt, object + 0xA8u, 0u);
    put(rt, object + 0xACu, 0u);
    put(rt, object + 0x12B0u, 0u);
    put(rt, object + 0x12B4u, 0u);
    store8(object + 0x5u, 0u);
    store8(object + 0x7u, 0u);
    store8(object + 0x8u, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x8F8u, 0u);
    call_set(rt, ctx, 0x08B36018u, {object + 0x1Cu, 0u, 0x80u});
    call_set(rt, ctx, 0x08B36018u, {object + 0xB0u, 0u, 0x848u});
    call_set(rt, ctx, 0x08B36018u, {object + 0x928u, 0u, 0x980u});
    call_set(rt, ctx, 0x08B36018u, {object + 0x12B8u, 0u, 0x8300u});
    call_set(rt, ctx, 0x08B36018u, {object + 0x95B8u, 0u, 0x80u});
    call_set(rt, ctx, 0x08B2F44Cu, {object});
    const u32 tail = object + 0x10000u;
    ctx.gpr[3] = 0u;
    ctx.gpr[2] = 0u;
    store8(tail - 0x69B8u, 0u);
    put(rt, tail - 0x69C0u, 0u);
    put(rt, tail - 0x69BCu, 0u);
}
// 0x08B37B44 (a0 = a record whose word +4 is a list of nodes at +0x1C, each node's kind a halfword at +8; v0 = the size): walks the list:
// kind 2 adds the node's own recursive size (0x08B37B44(node + 0x14)), kinds 3 and 4 add that plus 2, kind 1 adds it plus 1, and any other
// kind ends the walk; v0 is the sum.
void func_08B37B44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 start = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x18u}});
    ctx.gpr[21] = 1u;
    ctx.gpr[20] = 4u;
    ctx.gpr[19] = 3u;
    ctx.gpr[18] = 2u;
    ctx.gpr[17] = 0u;
    ctx.gpr[16] = start;
    u32 total = 0u;
    for (;;) {
        const u32 node = word(rt, ctx.gpr[16] + 0x4u);
        if (node == 0u) break;
        const u32 kind = load16(node + 0x8u);
        ctx.gpr[17] = total;
        if (kind == 2u) {
            total += call_set(rt, ctx, 0x08B37B44u, {node + 0x14u});
        } else if (kind == 3u || kind == 4u) {
            total += call_set(rt, ctx, 0x08B37B44u, {node + 0x14u}) + 2u;
        } else if (kind == 1u) {
            total += call_set(rt, ctx, 0x08B37B44u, {node + 0x14u}) + 1u;
        } else {
            break;
        }
        ctx.gpr[16] = word(rt, ctx.gpr[16] + 0x4u) + 0x1Cu;
    }
    ctx.gpr[2] = total;
}
// Wipes and initialises a large object: a byte flag at +6 and one at +5/+7/+8 cleared, -1 into the +0xC and
// +0x12A8 sentinels, eight words zeroed, six regions inside the object cleared through the block-fill
// helper, its own constructor-helper called, and a last 3-field group at +0x9640 cleared off a +0x10000 base.
// 0x08B496C0 (a0 = n, a1 = x): for n = 1 or 2, classifies x: a remainder of x mod 100 in [10, 19] gives 0x08CB5758,
// otherwise x mod 10 of 1, 2, 3 gives 0x08CB575C, 0x08CB5760, 0x08CB5764 and any other remainder 0x08CB5758. For any
// other n the result is 0x08C955B4. v0 = the result (the remainders are signed, from multiply-high by reciprocals).
void func_08B496C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    constexpr u32 kDefault = 0x08C955B4u;
    const u32 n = ctx.gpr[4];
    if (n != 1u && n != 2u) {
        ctx.gpr[2] = kDefault;
        return;
    }
    const s32 x = static_cast<s32>(ctx.gpr[5]);
    const s32 sign = x >> 31;
    const s32 hundreds = (static_cast<s32>((static_cast<std::int64_t>(x) * static_cast<std::int32_t>(0x51EB851Fu)) >> 32) >> 5) - sign;
    const s32 low_hundred = x - hundreds * 100;
    if (static_cast<u32>(low_hundred - 10) < 10u) {
        ctx.gpr[2] = 0x08CB5758u;
        return;
    }
    const s32 tens = (static_cast<s32>((static_cast<std::int64_t>(x) * static_cast<std::int32_t>(0x66666667u)) >> 32) >> 2) - sign;
    const s32 units = x - tens * 10;
    if (units == 1) ctx.gpr[2] = 0x08CB575Cu;
    else if (units == 2) ctx.gpr[2] = 0x08CB5760u;
    else if (units == 3) ctx.gpr[2] = 0x08CB5764u;
    else ctx.gpr[2] = 0x08CB5758u;
}
// 0x08BA23EC (a0 = the object): allocates 0x20 bytes, fills them with the defaults 1.0, 0.9, 1000.0 and 200.0 at their
// offsets through the 0x08BA2xxx/0x08BA1xxx setters, zeroes the other fields, initialises the object at a0 from the
// block with 0x08B9DC50 and sets its flag to 1. v0 = the object.
void func_08BA23EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(4u), ctx.gpr[17]);
    ctx.gpr[17] = ctx.gpr[4];
    ctx.gpr[4] = 0x20u;
    put(rt, frame.at(8u), ctx.gpr[31]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[16] = block;
    ctx.fpr[20] = std::bit_cast<float>(0x3F800000u);
    ctx.gpr[4] = block;
    call_here(rt, ctx, 0x08BA2360u);
    put_float(rt, block, ctx.fpr[20]);
    ctx.gpr[4] = block + 4u;
    call_here(rt, ctx, 0x08BA22D4u);
    ctx.fpr[0] = std::bit_cast<float>(0x3F666666u);
    put_float(rt, block + 4u, ctx.fpr[0]);
    ctx.gpr[4] = block + 8u;
    call_here(rt, ctx, 0x08BA21E4u);
    ctx.fpr[0] = std::bit_cast<float>(0x447A0000u);
    put_float(rt, block + 8u, ctx.fpr[0]);
    ctx.gpr[4] = block + 0xCu;
    call_here(rt, ctx, 0x08BA20F4u);
    put_float(rt, block + 0xCu, ctx.fpr[20]);
    ctx.gpr[4] = block + 0x10u;
    call_here(rt, ctx, 0x08BA2004u);
    ctx.gpr[4] = block + 0x14u;
    put(rt, block + 0x10u, 0u);
    call_here(rt, ctx, 0x08BA1F14u);
    ctx.fpr[0] = std::bit_cast<float>(0x43480000u);
    put_float(rt, block + 0x14u, ctx.fpr[0]);
    ctx.gpr[4] = block + 0x18u;
    call_here(rt, ctx, 0x08BA1E24u);
    put(rt, block + 0x18u, 0u);
    const u32 self = ctx.gpr[17];
    ctx.gpr[5] = block;
    ctx.gpr[4] = self;
    put(rt, block + 0x1Cu, 0u);
    ctx.gpr[6] = 0u;
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    store8(self + 8u, 0u);
    call_here(rt, ctx, 0x08B9DC50u);
    store8(self + 8u, 1u);
    ctx.gpr[2] = self;
    ctx.gpr[17] = word(rt, frame.at(4u));
    ctx.gpr[16] = word(rt, frame.at(0u));
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
}
void func_08BECA44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0u), G[16]); G[2] = G[5] + 0x30u; G[8] = G[4]; put(rt, frame.at(4u), G[31]); G[6] = word(rt, G[4] + 4u); G[16] = G[5]; if (G[2] != G[6]) { G[3] = G[6] - G[2]; G[2] = 0xAAAA0000u; G[3] = sra(G[3], 4); G[2] = 0xAAAAAAABu; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[7] = ctx.lo; G[5] += 0x2Cu; if (static_cast<std::int32_t>(G[7]) > 0) { G[6] = 0u; G[4] = G[16] + 0x5Cu; do { ctx.fpr[0] = float_at(rt, G[4] - 0x20u); ctx.fpr[1] = float_at(rt, G[4] - 0x1Cu); G[2] = word(rt, G[4] - 0x28u); G[3] = word(rt, G[4] - 0x24u); ctx.fpr[2] = float_at(rt, G[4] - 0x18u); ctx.fpr[3] = float_at(rt, G[4] - 0x14u); ctx.fpr[4] = float_at(rt, G[4] - 0x10u); put(rt, G[5] - 0x28u, G[2]); G[6] += 1u; put(rt, G[5] - 0x24u, G[3]); put_float(rt, G[5] - 0x20u, ctx.fpr[0]); put_float(rt, G[5] - 0x1Cu, ctx.fpr[1]); put_float(rt, G[5] - 0x18u, ctx.fpr[2]); put_float(rt, G[5] - 0x14u, ctx.fpr[3]); put_float(rt, G[5] - 0x10u, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[4] - 0xCu); put_float(rt, G[5] - 0xCu, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] - 8u); put_float(rt, G[5] - 8u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[4] - 4u); put_float(rt, G[5] - 4u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4]); G[4] += 0x30u; put_float(rt, G[5], ctx.fpr[1]); G[5] += 0x30u; } while (G[6] != G[7]); G[6] = word(rt, G[8] + 4u); } } G[4] = G[6] - 0x30u; put(rt, G[8] + 4u, G[4]); G[2] = word(rt, G[6] - 0x30u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); G[2] = G[16]; G[16] = word(rt, frame.at(0u)); } } }
void func_08BEDF34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); G[22] = G[6]; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[4] = word(rt, G[4]); G[20] = G[5]; if (G[4] != G[19]) { G[18] = G[4]; G[21] = 0x08CA0000u; do { G[16] = word(rt, G[4] + 8u); G[17] = word(rt, G[18]); G[4] = 0x08CA2F7Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08A76F20u); G[4] = 0xCu; G[5] = 4u; if (G[2] != 0u) { call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 8u; G[4] = G[2]; G[5] = G[18] + 8u; if (G[2] != 0u) call_here(rt, ctx, 0x089FDAC8u); G[4] = G[16]; G[5] = G[22]; call_here(rt, ctx, 0x08B5C078u); G[4] = G[19]; G[5] = G[18]; call_here(rt, ctx, 0x08BEDE24u); } G[18] = G[17]; G[4] = G[17]; } while (G[19] != G[17]); } G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08C0D458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0u), G[16]); G[8] = word(rt, G[4]); G[16] = word(rt, G[4] + 4u); G[3] = word(rt, G[4] + 8u); G[2] = G[5] - G[8]; G[19] = sra(G[2], 6); if (G[16] != G[3] && G[16] == G[5]) { G[4] = G[16] + 0x20u; G[5] = G[6] + 0x20u; if (G[16] != 0u) { G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6] + 8u); ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[16] + 4u, G[2]); G[2] = 0x08CCFC90u; put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); put(rt, G[16], G[2]); call_here(rt, ctx, 0x089FA280u); G[4] = G[16] + 0x30u; G[5] = G[18] + 0x30u; call_here(rt, ctx, 0x089FA280u); G[16] = word(rt, G[17] + 4u); G[8] = word(rt, G[17]); } G[2] = G[16] + 0x40u; put(rt, G[17] + 4u, G[2]); } else { call_here(rt, ctx, 0x08C0D100u); G[8] = word(rt, G[17]); } G[2] = G[19] << 6; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[2] = G[8] + G[2]; } } }
void func_08C20910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); G[21] = G[5]; put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); call_here(rt, ctx, 0x08A813F4u); G[4] = G[21]; G[5] = word(rt, G[19] + 8u); G[5] <<= 1; call_here(rt, ctx, 0x08A6159Cu); G[5] = G[2]; G[2] = word(rt, G[19] + 8u); G[2] <<= 1; G[4] = G[21]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = G[5]; G[18] = 0u; G[20] = 0x08CB0000u; G[16] = word(rt, frame.at(0u)); do { G[18] += 2u; G[4] = 0x08CB029Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = G[17]; G[6] = G[17] + 4u; G[3] = word(rt, G[2] + 0xA0u); G[4] = G[16]; G[17] += 8u; call_here(rt, ctx, G[3]); G[2] = word(rt, G[19] + 8u); G[2] <<= 1; G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] = word(rt, frame.at(0u)); } while (G[2] != 0u); G[4] = G[21]; } G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_236
} // namespace gt::game

#define HOT236(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_236::name, gt::ReturnKind::kind)
HOT236(0x0881E8E4u, func_0881E8E4, Word);
HOT236(0x0882DE9Cu, func_0882DE9C, Word);
HOT236(0x0882FA68u, func_0882FA68, Word);
HOT236(0x088313DCu, func_088313DC, Word);
HOT236(0x0886B6F0u, func_0886B6F0, Word);
// HOT236(0x08879CB8u, func_08879CB8, Word);  // no comparable synthetic case yet
HOT236(0x088B17A8u, func_088B17A8, Word);
HOT236(0x088F3484u, func_088F3484, Word);
HOT236(0x089192D8u, func_089192D8, Word);
HOT236(0x0892B0A0u, func_0892B0A0, Word);
HOT236(0x08938B0Cu, func_08938B0C, Word);
// HOT236(0x08997A4Cu, func_08997A4C, Word);  // no comparable synthetic case yet
// HOT236(0x08A4FB80u, func_08A4FB80, Word);  // no comparable synthetic case yet
// HOT236(0x08AB4168u, func_08AB4168, Word);  // no comparable synthetic case yet
HOT236(0x08ACA674u, func_08ACA674, Word);
HOT236(0x08AE2F08u, func_08AE2F08, Word);
HOT236(0x08B16CC4u, func_08B16CC4, Word);
HOT236(0x08B2F468u, func_08B2F468, Word);
HOT236(0x08B37B44u, func_08B37B44, Word);
HOT236(0x08B496C0u, func_08B496C0, Word);
HOT236(0x08BA23ECu, func_08BA23EC, Word);
// HOT236(0x08BECA44u, func_08BECA44, Word);  // no comparable synthetic case yet
// HOT236(0x08BEDF34u, func_08BEDF34, Word);  // no comparable synthetic case yet
// HOT236(0x08C0D458u, func_08C0D458, Word);  // no comparable synthetic case yet
// HOT236(0x08C20910u, func_08C20910, Word);  // no comparable synthetic case yet
