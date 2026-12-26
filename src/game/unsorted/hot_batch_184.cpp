// Hot batch 184: nineteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_184 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Call the virtual at `slot` of every object on the intrusive list whose head is the word at `head` (v0 starts as the `lui` half).
void walk_global_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 head, u32 slot) {
    ctx.gpr[2] = high_half(head);
    for (u32 node = word(rt, head); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
    }
}
// A vtable, a flag at +4 and a handle at +8 returned by 0x08B61BD0(&{value}) (frame slot).
void construct_with_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, ctx.gpr[6] != 0u ? 1u : 0u);
    put(rt, self, vtable);
    put(rt, slot, ctx.gpr[5]);
    put(rt, self + 8u, call(rt, ctx, 0x08B61BD0u, {slot}));
}

// A vtable, flag/value fields and 0x...(self, 0, 0): `flag_at_4` is a1 != 0 (or a2 != 0 in the second layout).
void construct_flag_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 value_at_4, u32 value_at_8, u32 init) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, value_at_4);
    put(rt, self, vtable);
    put(rt, self + 8u, value_at_8);
    call(rt, ctx, init, {self, 0u, 0u});
}
// `0x08966174(self)` accepts, and every bit of `mask` is set in the word +0x30 of word(self + 0x80).
void state_has_all(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 mask) {
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (call(rt, ctx, 0x08966174u, {self}) == 0u) result = 0u;
    else if ((word(rt, word(rt, self + 0x80u) + 0x30u) & mask) != mask) result = 0u;
    ctx.gpr[2] = result;
}
// `base(self, kind, a1)`, then the vtable; the caller tail-calls 0x08A90480(self + 0xC, a2).
void construct_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A644FCu, {self, kind, ctx.gpr[5]});
    put(rt, self, vtable);
}
// Handler at +0x14 (when set) called on the object at +0xC; the caller tail-calls 0x08A5BB5C.
void run_handler(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 handler = word(rt, self + 0x14u);
    ctx.gpr[2] = vtable;
    put(rt, self, vtable);
    if (handler != 0u) {
        const u32 object = word(rt, self + 0xCu);
        if (object != 0u) call_indirect(rt, ctx, handler, {object});
    }
}
// The object at word(owner + 0x1C), or word(word(owner + 0x18) + 0xC) with the "missing" complaint when that is unset.
u32 owner_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 owner, u32 text) {
    const u32 direct = word(rt, owner + 0x1Cu);
    ctx.gpr[2] = direct;
    if (direct != 0u) return direct;
    const u32 holder = word(rt, owner + 0x18u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {text});
    return word(rt, holder + 0xCu);
}
// Call the virtual at +0xC of every object on the global list at 0x08CFFA28 (v0 starts as the `lui` half).
void walk_objects(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = high_half(0x08CFFA28u);
    for (u32 node = word(rt, 0x08CFFA28u); node != 0u; node = word(rt, node + 4u)) {
        const u32 object = word(rt, node);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
    }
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

u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void release_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 4u);
    put(rt, self, 0x08CC6110u);
    ctx.gpr[2] = 0x08CC6110u;
    if (object != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
        put(rt, self + 4u, 0u);
    }
}
void func_0880AE0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x0880AD24u); G[4] = 0x08C98334u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, 0x0880AA94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_088B160C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC3050u; G[3] = 5u; G[7] = word(rt, G[4]); put(rt, frame.at(8u), G[5]); G[8] = G[4]; G[6] = frame.at(0u); put(rt, frame.at(4u), 5u); G[4] = G[7]; put(rt, frame.at(0u), G[2]); G[3] = word(rt, G[7]); G[2] = word(rt, G[3] + 0x30u); G[5] = word(rt, G[8] + 4u); call_here(rt, ctx, G[2]); }
void func_08994DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC8EC0u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC9118u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x11Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x118u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0298Cu); }
void func_089E8848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089BD668u); G[5] = G[2]; G[4] = G[17]; G[6] = G[16]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x089E8408u); }
// Calls 0x0896422C with a0 unchanged, then tail-jumps to 0x08B2A034 with its result as a0 and the original a1..a3.
void func_08A135B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; G[18] = word(rt, G[16] + 0x1C0u); call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A139E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; G[18] = load8(G[16] + 0x782u); call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// func_08A1AA6C with other constants:
void func_08A17CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = G[6]; G[11] = G[5]; G[10] = word(rt, G[3]); G[3] = G[7]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; G[7] = G[2]; G[2] = G[8]; G[8] = G[3]; if (G[10] == 0u) { G[7] = G[2]; G[8] = G[9]; } else { G[4] = G[11]; G[5] = G[2]; G[6] = G[9]; } jump(ctx, 0x08966B20u); }
void func_08A35114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08A34E98u); G[4] = G[16]; call_here(rt, ctx, 0x08A35088u); G[16] = word(rt, G[16] + 0x1Cu); G[4] = 0x08CACEC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A3A6FCu); }
void func_08A35848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCE588u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A35114u); G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A780B0u); }
// 0x08A3DA14: builds a temporary at sp with 0x08A3D8B0, takes its owner (0x08CAD8CC's complaint when there is
// none), passes the owner's +0x14 to 0x08A3D718 and destroys the temporary with 0x08A5B9EC.
void func_08A3DA14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A3D8B0u); G[4] = 0x08CAD8CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A3D718u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08A66DB8: a constructor: byte 0x24 stored at self + 4 with only the low byte of the word kept, the
// vtable, 0x08A75D04(self + 8) and zero at self + 0x14.
void func_08A66DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x24u; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2E30u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[4] += 8u; G[3] &= 0xFFu; put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08A75D04u); put(rt, G[16] + 0x14u, 0u); } G[16] = s0; }
// 0x08ABA360: calls the virtual at +0x10 of word(node) for every node of the global list at 0x08CFFA24, following
// the +8 link; v0 starts as the list's `lui` half.
void func_08ABA360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08CFFA24u); G[16] = word(rt, 0x08CFFA24u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0x8u); G[16] = G[3]; } } G[16] = s0; }
// 0x08ABA3AC: calls the virtual at +0x14 of word(node) for every node of the global list at 0x08CFFA28, following
// the +4 link; v0 starts as the list's `lui` half.
void func_08ABA3AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08CFFA28u); G[16] = word(rt, 0x08CFFA28u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0x4u); G[16] = G[3]; } } G[16] = s0; }
// 0x08ABCDE0: calls the virtual at +8 of word(node + 4) for every node of the global list at 0x08D77190, following
// the +0 link, then tail-calls 0x08ABB298 with the last object in a0.
void func_08ABCDE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D77190u); G[16] = word(rt, 0x08D77190u); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; jump(ctx, 0x08ABB298u); }
// Calls 0x08ACA30C(self, buffer, 0x40) with a 0x40-byte stack buffer; when it returns >= 0 calls
// 0x08ACAA20(self, buffer, self, 8, self+0x220).
void func_08ACAC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[5] = frame.at(0u); G[6] = 0x40u; G[16] = G[4]; call_here(rt, ctx, 0x08ACA30Cu); G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[16]; G[7] = 8u; G[8] = G[16] + 0x220u; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08ACAA20u); } G[16] = s0; }
// Calls 0x08B34888 and 0x08C7B1E8 on the sub-object at a0+0xA8, then 0x08B34B24 on it again; returns 1 when the
// second call's result is non-negative, else 0 (the sign bit is kept across the third call).
void func_08ACBBA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); call_here(rt, ctx, 0x08C7B1E8u); G[16] = G[2]; G[4] = G[17]; G[16] >>= 31; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16] ^ 1u; } G[16] = s0; G[17] = s1; }
// Walks the node chain at `head`: each node is stored in the array at a0 while the word at its +8 is non-negative
// (a negative +8 ends the chain). Returns the count; a0 is left past the last entry, v1 = 0.
u32 copy_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 head) {
    u32 out = ctx.gpr[4];
    u32 count = 0u;
    u32 node = word(rt, head);
    if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    while (node != 0u) {
        put(rt, out, node);
        count += 1u;
        out += 4u;
        node = word(rt, node + 4u);
        if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = out;
    ctx.gpr[5] = count;
    return count;
}
// Copies the chain at the global 0x08D40638 into the array at a0 (see copy_chain); returns the count.
void func_08ADB39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_chain(rt, ctx, 0x08D40638u);
}
// Copies the chain at the global 0x08D4067C into the array at a0 (see copy_chain); returns the count.
void func_08ADE268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_chain(rt, ctx, 0x08D4067Cu);
}
// Frees the object held in the global at `slot` when it is set: 0x08AD85C8 on the word at slot+`field`, then
// 0x08B36018(slot, 0, `size`). v0 is the high half of slot either way.
void release_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 field, u32 size) {
    ctx.gpr[2] = high_half(slot);
    ctx.gpr[3] = word(rt, slot);
    if (ctx.gpr[3] == 0u) return;
    ctx.gpr[4] = word(rt, slot + field);
    call_here(rt, ctx, 0x08AD85C8u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = size;
    call_here(rt, ctx, 0x08B36018u);
}
// Releases the object held in the global 0x08D40628 when it is set (see release_global).
void func_08ADB4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40628u, 4u, 0x4Cu);
}
// Releases the object held in the global 0x08D40674 when it is set (see release_global).
void func_08ADDF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40674u, 0x24u, 0x2BCu);
}
// Releases the object held in the global 0x08D40A38 when it is set (see release_global).
void func_08AE94DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_global(rt, ctx, 0x08D40A38u, 4u, 0x108Cu);
}
// Calls the virtual at +0xC of the object at +4 of every node of the list at 0x08D7734C (the node's next word at +0).
void func_08B0D8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D7734Cu); G[16] = word(rt, 0x08D7734Cu); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
// Calls the virtual at +0x8 of the object at +4 of every node of the list at 0x08D7734C (the node's next word at +0).
void func_08B0D90C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D7734Cu); G[16] = word(rt, 0x08D7734Cu); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
void func_08B17240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08D61100u); G[16] = G[4]; G[4] = 0x08D61100u; call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D51100u; G[4] = G[16]; put(rt, G[16] + 0x10u, G[2]); call_here(rt, ctx, 0x08B181E0u); G[4] = 0x08D61100u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08B1AB08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D689E4u); G[4] = 0x08D689E4u; call_here(rt, ctx, 0x08B344E0u); G[4] = load8(0x08D68A2Eu); G[3] = 1u; G[2] = high_half(0x08D68A2Du); store8(0x08D68A2Du, G[3]); if (G[4] == 0u) call_here(rt, ctx, 0x08B1A9E4u); G[4] = 0x08D689E4u; } G[16] = s0; jump(ctx, 0x08B3457Cu); }
void func_08B2D78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[2] = 1u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, G[4]); } } }
void func_08B2D7D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[2] = 2u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, G[4]); } } }
void func_08B3EA3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0x640u); G[2] = static_cast<std::int32_t>(G[5]) < 100 ? 1u : 0u; G[8] = G[4]; if (G[2] == 0u) { put(rt, G[4] + 0x640u, 0u); G[5] = 0u; } G[2] = word(rt, G[8] + 0x644u); G[3] = (G[5] << 3) + G[8]; G[5] += 1u; G[9] = G[2] + 1u; G[2] = static_cast<std::int32_t>(G[2]) < 100 ? 1u : 0u; put(rt, G[3], G[6]); put(rt, G[3] + 4u, G[7]); put(rt, G[8] + 0x640u, G[5]); if (G[2] != 0u) put(rt, G[8] + 0x644u, G[9]); jump(ctx, 0x08B3E908u); }
// 0x08B42310 (a0 = an object): writes the vtable 0x08CDA9A0 at +0, builds the member at +0x12C through 0x08B28DC4,
// the one at +0xCC through 0x08B2C3BC and the base through 0x08B404C8, calls 0x08B08420(object) and tail-calls
// 0x08B64654(object) after restoring the frame.
// 0x08B46328 (a0 = an object): calls its virtual at +0x14, clears the byte at +0x8C, calls the virtual at +0x4C of the
// object the vtable word points to (that word passed in a1 too), and tail-calls the virtual at +0x18 of the current
// vtable word.
// 0x08B4D434 (a0 = a destination matrix, a1 = a source matrix): a0 gets a1's nine floats transposed, one source column
// at a time (a1+0,4,8 -> a0+0,0xC,0x18; a1+0xC,0x10,0x14 -> a0+4,0x10,0x1C; a1+0x18,0x1C,0x20 -> a0+8,0x14,0x20). The
// original alternates its loads between f1 and f0 and ends with f1 = a1[0x20], f0 = a1[0x1C].
void func_08B5A4FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = high_half(0x08D6CE00u); G[16] = 0x08D6CE00u; G[4] = G[16]; call_here(rt, ctx, 0x08C7AA38u); G[4] = word(rt, G[16] + 0x30u); call_here(rt, ctx, 0x08C7AC28u); G[4] = word(rt, G[16] + 0x24u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B84B5Cu); G[3] = high_half(0x08D6E0F0u); store8(0x08D6E0F0u, 0u); } G[16] = s0; }
// 0x08C00980 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C00980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB00 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB4C (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2AB98 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2AB98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// 0x08C2F9A4 (a0 = a node of a circular list): frees every following node with 0x08A5BC54(node, 0xC, 4) until the walk comes
// back to a0.
void func_08C2F9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// Copies a 3x3 float matrix from a1 to a0 transposed (element row*3+col goes to col*3+row). f1 and f0 end as elements 8 and 7.
void func_08C464BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    const u32 destination = ctx.gpr[4];
    for (u32 i = 0; i < 9u; ++i) {
        const unsigned reg = (i % 2u == 0u) ? 1u : 0u;
        ctx.fpr[reg] = float_at(rt, source + i * 4u);
        put_float(rt, destination + ((i % 3u) * 3u + i / 3u) * 4u, ctx.fpr[reg]);
    }
}
// Fills the object at a0 from the descriptor at a1: words from the descriptor's +0, +4, +8, +0xC, +0x10, +0x14 and from the
// words at -0xC of its +0, +4, +0xC pointers. v0 = object + the first offset, v1 = the value stored there.
void func_08C553B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = word(rt, G[5] + 0xCu); G[10] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[6] = word(rt, G[9] - 0xCu); G[7] = word(rt, G[10] - 0xCu); G[2] = word(rt, G[3] - 0xCu); G[11] = word(rt, G[5] + 8u); G[3] = word(rt, G[5] + 0x14u); G[8] = word(rt, G[5] + 0x10u); G[2] = G[4] + G[2]; G[6] = G[4] + G[6]; G[7] = G[4] + G[7]; put(rt, G[2], G[3]); put(rt, G[4] + 4u, 0u); put(rt, G[4] + 8u, G[9]); put(rt, G[6] + 8u, G[8]); put(rt, G[4], G[10]); put(rt, G[7], G[11]); }
// Same as func_08C57034 (0x08C5477C(object + offset, 0xA), then the result), but tail-calls 0x08B5F7EC(object, a1, the result).
void func_08C6F4DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C5477Cu); G[6] = G[2]; G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B5F7ECu); }
// Calls 0x08C78130(object + offset); when it answers 0, tail-calls 0x08C54CFC(base, word(base + 0x14) | 4), where base is the
// object plus the offset-to-top word at the vtable's -0xC. Otherwise returns the callee's answer.
static void forward_to_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[16] = object;
        ctx.gpr[4] = object + offset;
        call_here(rt, ctx, 0x08C78130u);
        if (ctx.gpr[2] != 0u) return;
    }
    const u32 base = object + word(rt, word(rt, object) - 0xCu);
    tail_call(ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 4u});
}
// Forwards to the base at this + 0x4 (see forward_to_base).
void func_08C782C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_to_base(rt, ctx, 0x4u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_184
} // namespace gt::game

#define HOT184(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_184::name, gt::ReturnKind::kind)
// HOT184(0x0880AE0Cu, func_0880AE0C, Word);  // no comparable synthetic case yet
// HOT184(0x088B160Cu, func_088B160C, Word);  // no comparable synthetic case yet
// HOT184(0x08994DC4u, func_08994DC4, Word);  // no comparable synthetic case yet
// HOT184(0x089E8848u, func_089E8848, Word);  // no comparable synthetic case yet
// HOT184(0x08A135B8u, func_08A135B8, Word);  // no comparable synthetic case yet
// HOT184(0x08A139E4u, func_08A139E4, Word);  // no comparable synthetic case yet
// HOT184(0x08A17CD8u, func_08A17CD8, Word);  // no comparable synthetic case yet
// HOT184(0x08A35114u, func_08A35114, Word);  // no comparable synthetic case yet
// HOT184(0x08A35848u, func_08A35848, Word);  // no comparable synthetic case yet
// HOT184(0x08A3DA14u, func_08A3DA14, Word);  // no comparable synthetic case yet
// HOT184(0x08A66DB8u, func_08A66DB8, Word);  // no comparable synthetic case yet
// HOT184(0x08ABA360u, func_08ABA360, Word);  // no comparable synthetic case yet
// HOT184(0x08ABA3ACu, func_08ABA3AC, Word);  // no comparable synthetic case yet
// HOT184(0x08ABCDE0u, func_08ABCDE0, Word);  // no comparable synthetic case yet
// HOT184(0x08ACAC0Cu, func_08ACAC0C, Word);  // no comparable synthetic case yet
// HOT184(0x08ACBBA8u, func_08ACBBA8, Word);  // no comparable synthetic case yet
HOT184(0x08ADB39Cu, func_08ADB39C, Word);
HOT184(0x08ADE268u, func_08ADE268, Word);
HOT184(0x08ADB4BCu, func_08ADB4BC, Word);
HOT184(0x08ADDF3Cu, func_08ADDF3C, Word);
HOT184(0x08AE94DCu, func_08AE94DC, Word);
// HOT184(0x08B0D8C0u, func_08B0D8C0, Word);  // no comparable synthetic case yet
// HOT184(0x08B0D90Cu, func_08B0D90C, Word);  // no comparable synthetic case yet
// HOT184(0x08B17240u, func_08B17240, Word);  // no comparable synthetic case yet
// HOT184(0x08B1AB08u, func_08B1AB08, Word);  // no comparable synthetic case yet
// HOT184(0x08B2D78Cu, func_08B2D78C, Word);  // no comparable synthetic case yet
// HOT184(0x08B2D7D8u, func_08B2D7D8, Word);  // no comparable synthetic case yet
// HOT184(0x08B3EA3Cu, func_08B3EA3C, Word);  // no comparable synthetic case yet
// HOT184(0x08B5A4FCu, func_08B5A4FC, Word);  // no comparable synthetic case yet
// HOT184(0x08C00980u, func_08C00980, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB00u, func_08C2AB00, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB4Cu, func_08C2AB4C, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB98u, func_08C2AB98, Word);  // no comparable synthetic case yet
// HOT184(0x08C2F9A4u, func_08C2F9A4, Word);  // no comparable synthetic case yet
HOT184(0x08C464BCu, func_08C464BC, Word);
// HOT184(0x08C553B0u, func_08C553B0, Word);  // no comparable synthetic case yet
// HOT184(0x08C6F4DCu, func_08C6F4DC, Word);  // no comparable synthetic case yet
// HOT184(0x08C782C4u, func_08C782C4, Word);  // no comparable synthetic case yet
