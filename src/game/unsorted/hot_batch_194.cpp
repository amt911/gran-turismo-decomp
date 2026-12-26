// Hot batch 194: twenty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_194 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Destructor: the vtable, the shared string at +4 released (0x08B60804 / 0x08C74884 unless it is the empty one), then the base (0x08B640F4).
void destroy_string_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 characters = word(rt, self + 4u);
    const u32 rep = characters - 0xCu;
    put(rt, self, vtable);
    if (rep != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {rep, slot});
    }
    call(rt, ctx, 0x08B640F4u, {self});
}
// Release the words at +8, +0x14 and +0x1C (0x08B61FC0) when the flag byte at +0x64 is set, after storing the vtable.
void release_flagged_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    if (rt.memory().load8(self + 0x64u) == 0u) return;
    for (const u32 offset : {8u, 0x14u, 0x1Cu}) {
        const u32 member = word(rt, self + offset);
        ctx.gpr[2] = member;
        if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
    }
}
// `read(a1, a2)` with the errno slot (0x08D774A8) cleared first; on -1 the slot's value (when set) is stored through a0.
void call_with_errno_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    put(rt, 0x08D774A8u, 0u);
    const u32 result = call(rt, ctx, 0x08B779D8u, {ctx.gpr[5], ctx.gpr[6]});
    if (result == 0xFFFFFFFFu) {
        const u32 error = word(rt, 0x08D774A8u);
        if (error != 0u) put(rt, out, error);
    }
    ctx.gpr[2] = result;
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Shared body of the string-holder releases below. Stores the vtable at self, then reads the shared string at self+offset: its header is
// characters - 0xC, and the empty string (0x08D74FD0) is never released. Otherwise 0x08B60804(characters - 4, -1) drops the reference,
// and when its result is <= 0 it frees the header through 0x08B8542C(header, &slot), where slot is frame offset 0. Last, `finish`(self).
void release_shared_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 vtable, u32 offset, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 characters = word(rt, self + offset);
    const u32 header = characters - 0xCu;
    put(rt, self, vtable);
    if (header != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call_set(rt, ctx, finish, {self});
}
// 0x08B862D8: stores the vtable 0x08CB7218, releases the shared string at +0x14, then calls 0x08A780B0(self).
void func_08B862D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB7218u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
// The destructor shape of a holder of a shared string: self gets the vtable; the string's characters pointer (at `characters_offset`)
// has its header 0xC below it. The header is released by 0x08B60804(characters - 4, -1) unless it is the `empty` one; when that returns
// <= 0, `destroy` runs on the header (a1 = the frame slot `scratch`). Then `base` runs on self.
void destroy_shared_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 scratch, u32 vtable, u32 characters_offset,
                           u32 empty, u32 destroy, u32 base) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    put(rt, self, vtable);
    const u32 characters = word(rt, self + characters_offset);
    const u32 header = characters - 0xCu;
    ctx.gpr[17] = header;
    if (header != empty) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {characters - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, destroy, {header, scratch});
    }
    call_set(rt, ctx, base, {self});
}
// The value of a virtual call on the handle that `pointer` names: a null handle first runs 0x08A5BB7C with `fallback`. a0 = the handle,
// a1 is left as it is; the result is the callee's v0.
u32 virtual_of_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 pointer, u32 fallback, u32 slot) {
    const u32 handle = word(rt, pointer);
    ctx.gpr[16] = handle;
    if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {fallback});
    const u32 method = word(rt, word(rt, handle) + slot);
    return call_set(rt, ctx, method, {handle});
}
// The shape of the handle functions: the value of the handle's virtual `slot` goes to `store` (a0 = the stack temporary, a1 = the value);
// then 0x08A76ABC(self, temporary) takes it, 0x08A5B9EC destroys the temporary, and v0 = self.
void apply_handle_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 temporary, u32 pointer, u32 fallback, u32 slot,
                        u32 store) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 value = virtual_of_handle(rt, ctx, pointer, fallback, slot);
    call_set(rt, ctx, store, {temporary, value});
    call_set(rt, ctx, 0x08A76ABCu, {self, temporary});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    ctx.gpr[2] = self;
}
// 0x08AA2508: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x48; 0x08AB022C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA2508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA257C: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x38; 0x08A7334C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA257C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA25F0: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x44; 0x08AB19B0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA25F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA2664: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x34; 0x08A960C0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA2664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA26D8: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x30; 0x08A97A6C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA26D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A733AC: the handle at *a2 (null: 0x08A5BB7C with 0x08CB0BA8) gives a value through its virtual +0x38; 0x08A7334C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A733AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB0BA8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A96120: the handle at *a2 (null: 0x08A5BB7C with 0x08CB21E8) gives a value through its virtual +0x34; 0x08A960C0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A96120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB21E8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB028C (a0 = self, a2 = slot holding an object): a null object is reported through 0x08A5BB7C (string 0x08CB3A78) first;
// the object's vtable slot +0x48 gives a value for 0x08AB022C, then the frame word goes to 0x08A76ABC and 0x08A5B9EC; v0 = self.
void func_08AB028C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3A78u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB1A10 (a0 = self, a2 = slot holding an object): as 0x08AB028C, but the object's vtable slot +0x44 gives the value for 0x08AB19B0;
// a null object is reported through 0x08A5BB7C (string 0x08CB3AF0); v0 = self.
void func_08AB1A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3AF0u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08BD3008 (a0 = self, a1 = key, a2 = out): 0x08AF8904 on word(self+4); then 0x08BD2DC4(key, the signed byte at self+0x24, ...) whose result is
// a3; tail-calls 0x08AFA170(word(link), out, link, result), link = word(self+4).
void func_08BD3008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x24u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
// 0x08BD311C: as 0x08BD3008, with the signed byte at self+0x14 instead of +0x24.
void func_08BD311C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x14u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
// 0x08ACB484 (a0 = self): 0x08B34888 on the member at self+0x60; while the byte at self+0x8D is set, 0x08B34B2C on that member; then the
// vtable slot +0x20 on self; then 0x08B34B24 on the member. v0 = the word at self+0x90.
void func_08ACB484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08ACC640: the same steps as 0x08ACB484 (0x08B34888, 0x08B34B2C while the byte at self+0x8D is set, the vtable slot +0x20, 0x08B34B24).
// v0 = the word at self+0x90.
void func_08ACC640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x0886F268 (a0 = object): stores the vtable at +0, calls 0x0886AA0C(object, 5) and 0x0886AA0C(object, 2), releases the
// shared pointer at +0x74 (its vtable's first entry, given the word at +0x70) and clears both, then tail-calls
// 0x0886A858(object).
void func_0886F268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF7D8u; G[5] = 5u; G[16] = G[4]; G[17] = G[16] + 0x70u; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
// 0x088741E4 (a0 = object): stores 0x08CBFA98 at +0, calls 0x088740A8(word +0xC), releases the shared pointer at +0x10
// (its vtable's first entry, given the word at +0xC) and clears both, stores 0x08CBF428 at +0 and tail-calls
// 0x08B64654(object).
void func_088741E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBFA98u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[4] = word(rt, G[4] + 0xCu); put(rt, G[16], G[2]); call_here(rt, ctx, 0x088740A8u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// 0x088757EC (a0, a1): 0x088756F0(a0, 0, a1) gives a value that 0x0886A950 compares with 0x08C9FF94 and 0x08C9FF90; when
// both match, 0x0886AB7C(value, 0x08C9FF90) is tail-called, otherwise the function just returns.
void func_088757EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[5] = 0x08C9FF94u; G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[5] = 0x08C9FF90u; G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; tail = G[2] == 0u; } } } G[16] = s0; if (tail) jump(ctx, 0x0886AB7Cu); }
// 0x0887F9E0 (a0 = object, f12 = value): 0x0887C5A4(object+0x64) runs first, then 0x0886F82C(word(+0x74)+0x14),
// 0x08885B50(word(+0x74)+4) and 0x0886F86C(word(+0x74)+0x50) each get the value in f12, and 0x0887C5A4(object+0x64) is
// tail-called with whatever f12 the last callee left.
void func_0887F9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[17] = G[4] + 0x64u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x0887C5A4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x74u) + 0x14u; call_here(rt, ctx, 0x0886F82Cu); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 4u; call_here(rt, ctx, 0x08885B50u); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 0x50u; call_here(rt, ctx, 0x0886F86Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x0887C5A4u); }
// 0x088A24D0 (a0 = object, a1 = first, a2 = second): both indices are checked through 0x088A2364, then the byte table at
// object+0xC is written at the two indices, skipping either one that is -1.
void func_088A24D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x088A2364u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x088A2364u); G[3] = 0xFFFFFFFFu; if (G[18] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[18]; store8(G[2], G[16]); } if (G[16] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[16]; store8(G[2], G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088D45D8: the two small counters of the object at a0: the signed byte +0x78 counts up to 3 and the unsigned byte +0x79 picks
// the 40-byte entry for the call (0x08B09298); +0x79 restarts at 0 once it has reached 3 (signed test), then both advance.
// 0x088ECF3C: the object at a0 (self) and the sub-object at self + 0x1C8: calls 0x08B344E0 on the sub-object; when the byte at
// (a1 + self) + 0x210 is set, calls the function at slot +0x74 of self's vtable (with self and a1) and clears the byte; then
// tail-calls 0x08B3457C on the sub-object.
void func_088ECF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x1C8u; G[17] = G[4]; G[4] = G[19]; G[18] = G[5] + G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; G[2] = load8(G[18] + 0x210u); G[5] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 0x74u); call_here(rt, ctx, G[3]); store8(G[18] + 0x210u, 0u); } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// 0x088EF034: the object at a0 (self) with the sub-object at self + 8: calls 0x08B344E0 on the sub-object; releases the word at +4
// (0x08B61FC0) when set and clears it; then, from the word at +0 (an object), calls the function at its vtable slot +4 with that
// object when it is set; then calls 0x08B3457C on the sub-object and tail-calls 0x08B28DC4 on it.
void func_088EF034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[2] = word(rt, G[16]); put(rt, G[16] + 4u, 0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28DC4u); }
// 0x08927278: calls slot +0x10 of the vtable of each of the 13 objects at self + 0x1F70 + 4k (k = 0..12), in order; then stores -1
// at +0x1FB0 and the word at +0x1F70 (read again after the calls) at +0x1FA4. v0 = -1 on exit.
void func_08927278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; G[4] = word(rt, G[16] + 0x1F70u); for (;;) { G[17] += 1u; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); G[16] += 4u; call_here(rt, ctx, G[2]); if (G[17] == G[18]) break; G[4] = word(rt, G[16] + 0x1F70u); } G[3] = word(rt, G[19] + 0x1F70u); G[2] = 0xFFFFFFFFu; put(rt, G[19] + 0x1FB0u, G[2]); put(rt, G[19] + 0x1FA4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x089C12F4: calls 0x08B344E0 on self + 0x2B0 and 0x08B855E0 on self + 0x230 (a1 = the argument); then, when the word at +0x264 is set,
// calls its vtable slot +0x1C with that object and self + 0x22C as a1. Tail-calls 0x08B3457C on self + 0x2B0.
void func_089C12F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x230u; G[5] = G[17]; call_here(rt, ctx, 0x08B855E0u); G[2] = word(rt, G[16] + 0x264u); G[16] += 0x22Cu; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// 0x089D8474: stores the float argument (f12) at +0x1C of the object returned by its method at vtable slot +0x1D4 (called with a0 = self
// and a1 = the index). When the byte at +0x8C of self is set, first calls the method at vtable slot +0x1C8 and takes the index as
// result - index - 1.
void func_089D8474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D4u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); put_float(rt, G[2] + 0x1Cu, ctx.fpr[20]); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// 0x089DA370: the same walk as 0x089D8474 without the float: when the byte at +0x8C of the object at a0 is set, calls its vtable slot
// +0x1C8 first (index = result - index - 1); then calls the method at vtable slot +0x1D0 and returns the word at +8 of its result,
// or, when the byte at +0x8C is set, 1 if that word is 0 and 0 otherwise.
void func_089DA370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); G[2] = word(rt, G[2] + 8u); G[4] = load8(G[16] + 0x8Cu); G[3] = G[2] < 1u ? 1u : 0u; if (G[4] != 0u) G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A60E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[4] + 0x18u; call_here(rt, ctx, 0x08A77FF8u); G[5] = 0x08CF6ED8u; G[4] = frame.at(0u); G[16] = G[18] + 0x14u; call_here(rt, ctx, 0x08A61BC0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08C1F510u); put(rt, G[18] + 0x18u, G[17]); put(rt, G[17] + 4u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A6576C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0xBu; G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2A48u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[3] %= 0x100u; put(rt, G[4] + 4u, G[3]); G[4] += 8u; call_here(rt, ctx, 0x08A75D04u); G[5] = G[17]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x18u; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A6972Cu); }
// 0x08ABAB9C: calls 0x08B34888(a0 + 0x14, a1). A record (a1) whose flag byte at +0x10 is still clear gets it set and is linked at the
// end of the list at +0x44/+0x48 of a0; then 0x08B28BE8 runs on the list head (a0 + 0x14). Ends with a tail call into 0x08B34B24 with a0 = a0 + 0x14.
void func_08ABAB9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x14u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x10u); G[4] = G[18]; if (G[2] == 0u) { G[2] = 1u; store8(G[16] + 0x10u, G[2]); G[2] = word(rt, G[17] + 0x48u); if (G[2] == 0u) put(rt, G[17] + 0x44u, G[16]); else put(rt, G[2] + 4u, G[16]); put(rt, G[17] + 0x48u, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08B28BE8u); G[4] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08AD6854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = (G[5] + 3u) >> 2 << 2; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[16]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[18] = G[4]; G[17] = G[6]; G[19] = ctx.lo; call_here(rt, ctx, 0x08C3E138u); G[5] = G[17]; G[4] = G[18] + 0x1Cu; call_here(rt, ctx, 0x08B2AE10u); G[4] = G[19]; call_here(rt, ctx, 0x08B2B5E0u); G[5] = G[2]; G[4] = G[18]; G[6] = G[19]; G[7] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B2B760u); }
void func_08B0A9F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x48u; G[16] = G[4]; G[4] = G[18]; G[17] = 0u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 4u); G[5] = word(rt, G[16]); if (G[4] != G[5]) { do { G[2] = (G[4] << 2) + G[16]; G[3] = G[4] + 1u; G[4] = G[3] % 0x10u; G[17] = word(rt, G[2] + 8u); } while (G[4] != G[5]); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Walks 0xC-byte records from a0 up to a1 and writes them to the array at a2. A nonzero destination gets 0x08A6972C(dst, src),
// then the word at src+4 is stored at dst+4 and 0x08A76ABC(dst+8, src+8) runs. Cursors advance by 0xC either way.
// Returns the next destination.
void func_08C2C46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[4] = G[16]; G[5] = G[17]; if (G[16] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 8u; G[5] = G[17] + 8u; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08A76ABCu); } G[17] += 0xCu; G[16] += 0xCu; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Insertion step on the 16-bit index list that ends at a0 (scanning down from a0 - 2): while the key of the new index a1 is smaller
// than the key of the index read, that index moves one slot up; then a1 is stored in the gap. A key is the float at
// base + index*240 + 4*[a2] + 0x98, with base = word([a2+4]) and a1 sign-extended. Leaf: no frame, no calls.
void func_08C48FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[6]); G[5] = sext(G[5] % 0x10000u, 16u); G[11] = word(rt, G[6] + 4u); G[3] = G[5] << 4; G[2] = G[5] << 8; G[9] = G[4]; G[10] = G[2] - G[3]; G[7] <<= 2; G[8] = G[4] - 2u; for (;;) { G[6] = sext(load16(G[8]), 16u); G[3] = word(rt, G[11]); G[4] = G[6] << 4; G[2] = G[6] << 8; G[2] -= G[4]; G[2] = G[3] + G[2]; G[3] += G[10]; G[3] += G[7]; G[2] += G[7]; ctx.fpr[1] = float_at(rt, G[3] + 0x98u); ctx.fpr[0] = float_at(rt, G[2] + 0x98u); if (!(ctx.fpr[1] < ctx.fpr[0])) break; store16(G[9], G[6]); G[9] = G[8]; G[8] -= 2u; } store16(G[9], G[5]); }
// 0x08C72C84 (a0 = the record's address, a1 = an object): calls the object's vtable slot 0x10 with a0 pointing at a stack record,
// then copies the eight words it returned to the record's address, which is also returned in v0.
// 0x08C7A730 (a0 = an object): sets its vtable words at +0, +8 and +0xB0, calls 0x08C786B4 on the base at +0xC, then calls 0x08C553B0 on
// the object with a1 = 0x08CDC424, sets the +0xB0 vtable to 0x08CDB088 and tail-calls 0x08B6543C with the +0xB0 base as a0.
void func_08C7A730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC454u; G[16] = G[4]; G[3] = 0x08CDC468u; put(rt, G[4], G[2]); G[2] = 0x08CDC47Cu; put(rt, G[16] + 0xB0u, G[2]); G[4] += 0xCu; put(rt, G[16] + 8u, G[3]); call_here(rt, ctx, 0x08C786B4u); G[5] = 0x08CDC424u; G[4] = G[16]; call_here(rt, ctx, 0x08C553B0u); G[2] = 0x08CDB088u; put(rt, G[16] + 0xB0u, G[2]); G[4] = G[16] + 0xB0u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_194
} // namespace gt::game

#define HOT194(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_194::name, gt::ReturnKind::kind)
// HOT194(0x08B862D8u, func_08B862D8, Word);  // no comparable synthetic case yet
// HOT194(0x08AA2508u, func_08AA2508, Word);  // no comparable synthetic case yet
// HOT194(0x08AA257Cu, func_08AA257C, Word);  // no comparable synthetic case yet
// HOT194(0x08AA25F0u, func_08AA25F0, Word);  // no comparable synthetic case yet
// HOT194(0x08AA2664u, func_08AA2664, Word);  // no comparable synthetic case yet
// HOT194(0x08AA26D8u, func_08AA26D8, Word);  // no comparable synthetic case yet
// HOT194(0x08A733ACu, func_08A733AC, Word);  // no comparable synthetic case yet
// HOT194(0x08A96120u, func_08A96120, Word);  // no comparable synthetic case yet
// HOT194(0x08AB028Cu, func_08AB028C, Word);  // no comparable synthetic case yet
// HOT194(0x08AB1A10u, func_08AB1A10, Word);  // no comparable synthetic case yet
// HOT194(0x08BD3008u, func_08BD3008, Word);  // no comparable synthetic case yet
// HOT194(0x08BD311Cu, func_08BD311C, Word);  // no comparable synthetic case yet
// HOT194(0x08ACB484u, func_08ACB484, Word);  // no comparable synthetic case yet
// HOT194(0x08ACC640u, func_08ACC640, Word);  // no comparable synthetic case yet
// HOT194(0x0886F268u, func_0886F268, Word);  // no comparable synthetic case yet
// HOT194(0x088741E4u, func_088741E4, Word);  // no comparable synthetic case yet
// HOT194(0x088757ECu, func_088757EC, Word);  // no comparable synthetic case yet
// HOT194(0x0887F9E0u, func_0887F9E0, Word);  // no comparable synthetic case yet
// HOT194(0x088A24D0u, func_088A24D0, Word);  // no comparable synthetic case yet
// HOT194(0x088ECF3Cu, func_088ECF3C, Word);  // no comparable synthetic case yet
// HOT194(0x088EF034u, func_088EF034, Word);  // no comparable synthetic case yet
// HOT194(0x08927278u, func_08927278, Word);  // no comparable synthetic case yet
// HOT194(0x089C12F4u, func_089C12F4, Word);  // no comparable synthetic case yet
// HOT194(0x089D8474u, func_089D8474, Word);  // no comparable synthetic case yet
// HOT194(0x089DA370u, func_089DA370, Word);  // no comparable synthetic case yet
// HOT194(0x08A60E5Cu, func_08A60E5C, Word);  // no comparable synthetic case yet
// HOT194(0x08A6576Cu, func_08A6576C, Word);  // no comparable synthetic case yet
// HOT194(0x08ABAB9Cu, func_08ABAB9C, Word);  // no comparable synthetic case yet
// HOT194(0x08AD6854u, func_08AD6854, Word);  // no comparable synthetic case yet
// HOT194(0x08B0A9F4u, func_08B0A9F4, Word);  // no comparable synthetic case yet
// HOT194(0x08C2C46Cu, func_08C2C46C, Word);  // no comparable synthetic case yet
// HOT194(0x08C48FC4u, func_08C48FC4, Word);  // no comparable synthetic case yet
// HOT194(0x08C7A730u, func_08C7A730, Word);  // no comparable synthetic case yet
