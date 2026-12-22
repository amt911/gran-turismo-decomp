// Hot batch 209: forty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_209 {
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Drops one reference of the counted string representation whose characters start at `data` (representation = data - 0xC):
// nothing for the shared empty one (0x08D74FD0); else 0x08B60804 decrements the count at data - 4 and, at zero or below, 0x08B8542C
// frees the representation (`frame_slot` is its second argument). v0 is `data` / the empty representation's address as the original leaves it.
void release_string_data(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 data, u32 frame_slot) {
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame_slot});
    }
}
// `convert` (a0 = `first_argument`) answers an integer that is turned into a temporary string at frame + 4 (0x08B85EB8 with the
// scratch byte at frame + 1), copied into the one at frame + 8 (0x08A6D2D4), assigned to a0 unless a0 is that one (0x08A5BAD8), and
// both temporaries are released (0x08A5B9EC, then release_string_data).
void convert_and_assign_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert, u32 first_argument) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(8u);
    const u32 text = frame.at(4u);
    const u32 integer = call_args(rt, ctx, convert, {first_argument});
    call_args(rt, ctx, 0x08B85EB8u, {text, integer, frame.at(1u)});
    call_args(rt, ctx, 0x08A6D2D4u, {temp, text});
    ctx.gpr[4] = destination;
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
    release_string_data(rt, ctx, word(rt, text), frame.at(0u));
}
// Fourteen wrappers: a function-local static pair, built on first use. Under the guard byte at `guard` (0x08B6441C takes it,
// 0x08B64494 releases it) the object at `object` gets its two vtables (`inner` at +8, `outer` at +0) and zeros at the member offsets.
// Returns the object's address.
u32 static_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 guard, u32 object, u32 inner, u32 outer) {
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = sext(rt.memory().load8(guard), 8u);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            const u32 first_list = object + 0xCu;
            const u32 second_list = object + 0x1Cu;
            put(rt, object + 8u, inner);
            put(rt, object + 4u, 0u);
            put(rt, first_list, 0u);
            put(rt, first_list + 8u, 0u);
            put(rt, second_list + 8u, 0u);
            put(rt, first_list + 4u, 0u);
            put(rt, second_list + 4u, 0u);
            put(rt, second_list, 0u);
            put(rt, object + 0x2Cu, 0u);
            put(rt, object, outer);
            put(rt, object + 0x30u, 0u);
            call_args(rt, ctx, 0x08B64494u, {guard, first_list});
        }
    }
    ctx.gpr[2] = object;
    return object;
}
// Frees the nodes of a singly linked chain from `node` (next at +8, a child chain at +0xC destroyed first by the function itself at
// 0x08B87AB0 with a0 = `context`, a counted string at +0x14 whose characters are at +0x10, a 0x18-byte block released by 0x08A5BC54).
void destroy_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 context = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    if (node != 0u) {
        do {
            call_args(rt, ctx, 0x08B87AB0u, {context, word(rt, node + 0xCu)});
            const u32 next = word(rt, node + 8u);
            call_args(rt, ctx, 0x08A5B9ECu, {node + 0x14u});
            release_string_data(rt, ctx, word(rt, node + 0x10u), frame.at(0u));
            call_args(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
            node = next;
        } while (node != 0u);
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
namespace {
// A guest call with float arguments ($f12, $f13, ...) from `floats` and a0-a3 from `arguments` (set into the context first, as call_set does);
// v0 / v1 / f0 back as the callee left them.
GuestResult call_with_floats(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target,
                             std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// Copies one record of 0x34 bytes in the order the original does: three blocks of four words, then the word at +0x30.
// Returns the last word read (v0).
u32 copy_record(psprecomp::Runtime &rt, u32 source, u32 destination) {
    u32 last = 0u;
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 w0 = word(rt, source + offset);
        const u32 w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u);
        const u32 w3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
        last = w0;
    }
    last = word(rt, source + 0x30u);
    put(rt, destination + 0x30u, last);
    return last;
}
// The end of the 0x08878248 family: the pointer at `slot` less 0xC is released (0x08B60804 with -1, then 0x08B93554 with
// `frame_slot` when that is not positive), unless it is the empty representation 0x08D75298, which leaves v0 = 0x08D75298.
void release_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 frame_slot) {
    const u32 value = word(rt, slot);
    const u32 header = value - 0xCu;
    if (header == 0x08D75298u) {
        ctx.gpr[2] = 0x08D75298u;
        return;
    }
    const s32 released = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu}));
    if (released <= 0) call_args(rt, ctx, 0x08B93554u, {header, frame_slot});
}
} // namespace

// Constructor: vtable 0x08CBDAB8u at +0; a member of 0x20u bytes from 0x08B62344, built by 0x08931B74u, at +0x14u.
// Its function-local static at 0x08D75178u (guard byte 0x08D75170u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBA8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_0883A244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBDAB8u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x20u});
    call_args(rt, ctx, 0x08931B74u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D75170u;
    const u32 object = 0x08D75178u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBEBA8u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
void func_08A261E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48DCCu, 0x08D6950Cu);
}
void func_08B87AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
// Walks the children of a node (child pointers at +4, a pointer list of extra words at +8, ended by a zero)
// and calls 08B8E6C0 on each with the same wanted node and this + extra; when the node is the wanted one, it calls its vtable slot +0xC instead and adds extra to v0.
void func_08B8E6C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 wanted = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    if (node == wanted) {
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, word(rt, vtable + 0xCu));
        ctx.gpr[2] += extra;
        return;
    }
    ctx.gpr[2] = 0u;
    u32 cursor = word(rt, node + 4u);
    if (cursor != 0u) {
        ctx.gpr[2] = word(rt, cursor);
        u32 extra_slot = word(rt, node + 8u);
        if (ctx.gpr[2] != 0u) {
            for (;;) {
                const u32 child = ctx.gpr[2];
                call_args(rt, ctx, 0x08B8E6C0u, {self, child, wanted, word(rt, extra_slot) + extra});
                cursor += 4u;
                extra_slot += 4u;
                if (ctx.gpr[2] != 0u) break;
                ctx.gpr[2] = word(rt, cursor);
                if (ctx.gpr[2] == 0u) break;
            }
        }
    }
}
void func_08B9D090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754B8u, 0x08D75928u, 0x08C89848u, 0x08CC0DC8u);
}
void func_08B9D2BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75620u, 0x08D75960u, 0x08C89848u, 0x08CC0D08u);
}
void func_08B9D4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754D8u, 0x08D75998u, 0x08C89848u, 0x08CC0BF8u);
}
void func_08B9D714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754E0u, 0x08D759D0u, 0x08C89848u, 0x08CC07C8u);
}
void func_08B9D958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75500u, 0x08D75A08u, 0x08C89848u, 0x08CC05C8u);
}
void func_08B9DB84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75540u, 0x08D75A40u, 0x08C89848u, 0x08CC02D8u);
}
void func_08B9E47C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75548u, 0x08D75AE8u, 0x08C89848u, 0x08CC0110u);
}
void func_08B9E6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75550u, 0x08D75B20u, 0x08C89848u, 0x08CC0028u);
}
void func_08BB964C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76028u, 0x08D76090u, 0x08C8A384u, 0x08CC3D58u);
}
void func_08BB9860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76020u, 0x08D760C8u, 0x08C8A384u, 0x08CC3C98u);
}
void func_08BC50AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D761F0u, 0x08D766D8u, 0x08C8A47Cu, 0x08CC4CD0u);
}
void func_08BC593C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76208u, 0x08D76750u, 0x08C8A47Cu, 0x08CC4940u);
}
void func_08BC5DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76260u, 0x08D767ACu, 0x08C8A47Cu, 0x08CC4560u);
}
void func_08BC6018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D761F8u, 0x08D767E4u, 0x08C8A47Cu, 0x08CC4428u);
}
// Constructor: vtable 0x08CBD9A8u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x0888EC10u, at +0x14u.
// Its function-local static at 0x08D75188u (guard byte 0x08D75180u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBD8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08843230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD9A8u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x8u});
    call_args(rt, ctx, 0x0888EC10u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D75180u;
    const u32 object = 0x08D75188u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBEBD8u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD898u at +0; a member of 0x88u bytes from 0x08B62344, built by 0x088D441Cu, at +0x14u.
// Its function-local static at 0x08D75198u (guard byte 0x08D75190u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC08u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08844238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD898u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x88u});
    call_args(rt, ctx, 0x088D441Cu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D75190u;
    const u32 object = 0x08D75198u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBEC08u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD788u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08893F7Cu, at +0x14u.
// Its function-local static at 0x08D751A8u (guard byte 0x08D751A0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEC38u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08845394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD788u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x8u});
    call_args(rt, ctx, 0x08893F7Cu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D751A0u;
    const u32 object = 0x08D751A8u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBEC38u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD678u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x08894444u, at +0x14u.
// Its function-local static at 0x08D751B8u (guard byte 0x08D751B0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBED68u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08846134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD678u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x8u});
    call_args(rt, ctx, 0x08894444u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D751B0u;
    const u32 object = 0x08D751B8u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBED68u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD568u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x088D65DCu, at +0x14u.
// Its function-local static at 0x08D751C8u (guard byte 0x08D751C0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBED98u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08848B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD568u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x8u});
    call_args(rt, ctx, 0x088D65DCu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D751C0u;
    const u32 object = 0x08D751C8u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBED98u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD018u at +0; a member of 0x30u bytes from 0x08B62344, built by 0x08897B8Cu, at +0x14u.
// Its function-local static at 0x08D751D8u (guard byte 0x08D751D0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEDC8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_0884F37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD018u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x30u});
    call_args(rt, ctx, 0x08897B8Cu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D751D0u;
    const u32 object = 0x08D751D8u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBEDC8u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBD128u at +0; a member of 0x430u bytes from 0x08B62344, built by 0x088A4D18u, at +0x14u.
// Its function-local static at 0x08D751F8u (guard byte 0x08D751F0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBF308u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08858C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD128u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x430u});
    call_args(rt, ctx, 0x088A4D18u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D751F0u;
    const u32 object = 0x08D751F8u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CBF308u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CC12A0u at +0; a member of 0x40u bytes from 0x08B62344, built by 0x088811F8u, at +0xCu.
// Its function-local static at 0x08D75E20u (guard byte 0x08D75E18u; first use: 0x08B6441C takes the guard, then vtable 0x08CC1378u and 0x08B64494 releases it)
// is stored at +0xCu+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08881248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x0887E1E0u);
    put(rt, self, 0x08CC12A0u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x40u});
    call_args(rt, ctx, 0x088811F8u, {member});
    put(rt, self + 0xCu, member);
    const u32 handle = self + 0xCu;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D75E18u;
    const u32 object = 0x08D75E20u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CC1378u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CD0C48u at +0; a member of 0xCu bytes from 0x08B62344, built by 0x08A1B34Cu, at +0x14u.
// Its function-local static at 0x08D77110u (guard byte 0x08D77108u; first use: 0x08B6441C takes the guard, then vtable 0x08CD0D58u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08A1BF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CD0C48u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0xCu});
    call_args(rt, ctx, 0x08A1B34Cu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D77108u;
    const u32 object = 0x08D77110u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CD0D58u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CD06F8u at +0; a member of 0x8Cu bytes from 0x08B62344, built by 0x08A24D04u, at +0x14u.
// Its function-local static at 0x08D77140u (guard byte 0x08D77138u; first use: 0x08B6441C takes the guard, then vtable 0x08CD0DE8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08A25158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CD06F8u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x8Cu});
    call_args(rt, ctx, 0x08A24D04u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D77138u;
    const u32 object = 0x08D77140u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CD0DE8u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CBE6A0u at +0; a member of 0x28u bytes from 0x08B62344, built by 0x08B09F98u, at +0x14u.
// Its function-local static at 0x08D77150u (guard byte 0x08D77148u; first use: 0x08B6441C takes the guard, then vtable 0x08CD1E00u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08A2D9E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBE6A0u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x28u});
    call_args(rt, ctx, 0x08B09F98u, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D77148u;
    const u32 object = 0x08D77150u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CD1E00u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
// Constructor: vtable 0x08CD13B0u at +0; a member of 0x1Cu bytes from 0x08B62344, built by 0x08B0B06Cu, at +0x14u.
// Its function-local static at 0x08D77178u (guard byte 0x08D77170u; first use: 0x08B6441C takes the guard, then vtable 0x08CD1E80u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
void func_08A3E5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CD13B0u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x1Cu});
    call_args(rt, ctx, 0x08B0B06Cu, {member});
    put(rt, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D77170u;
    const u32 object = 0x08D77178u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, object, 0x08CD1E80u);
            call_args(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    put(rt, handle + 4u, object);
}
void func_08A26290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48CFCu, 0x08D6950Cu);
}
void func_08A263E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48CB8u, 0x08D6950Cu);
}
void func_08A26498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48C30u, 0x08D6950Cu);
}
void func_08A26548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48BFCu, 0x08D6950Cu);
}
// Walks the children of a node (child pointers at +4, a pointer list of extra words at +8, ended by a zero)
// and calls 08B93430 on each with the same wanted node and this + extra; when the node is the wanted one, it calls its vtable slot +0xC instead and adds extra to v0.
void func_08B93430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Walks the children of a node (child pointers at +4, a pointer list of extra words at +8, ended by a zero)
// and calls 08B9A4C4 on each with the same wanted node and this + extra; when the node is the wanted one, it calls its vtable slot +0xC instead and adds extra to v0.
void func_08B9A4C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Walks the children of a node (child pointers at +4, a pointer list of extra words at +8, ended by a zero)
// and calls 08BA3AD4 on each with the same wanted node and this + extra; when the node is the wanted one, it calls its vtable slot +0xC instead and adds extra to v0.
void func_08BA3AD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 wanted = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    if (node == wanted) {
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, word(rt, vtable + 0xCu));
        ctx.gpr[2] += extra;
        return;
    }
    ctx.gpr[2] = 0u;
    u32 cursor = word(rt, node + 4u);
    if (cursor != 0u) {
        ctx.gpr[2] = word(rt, cursor);
        u32 extra_slot = word(rt, node + 8u);
        if (ctx.gpr[2] != 0u) {
            for (;;) {
                const u32 child = ctx.gpr[2];
                call_args(rt, ctx, 0x08BA3AD4u, {self, child, wanted, word(rt, extra_slot) + extra});
                cursor += 4u;
                extra_slot += 4u;
                if (ctx.gpr[2] != 0u) break;
                ctx.gpr[2] = word(rt, cursor);
                if (ctx.gpr[2] == 0u) break;
            }
        }
    }
}
// Walks the children of a node (child pointers at +4, a pointer list of extra words at +8, ended by a zero)
// and calls 08BA4830 on each with the same wanted node and this + extra; when the node is the wanted one, it calls its vtable slot +0xC instead and adds extra to v0.
void func_08BA4830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 wanted = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    if (node == wanted) {
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, word(rt, vtable + 0xCu));
        ctx.gpr[2] += extra;
        return;
    }
    ctx.gpr[2] = 0u;
    u32 cursor = word(rt, node + 4u);
    if (cursor != 0u) {
        ctx.gpr[2] = word(rt, cursor);
        u32 extra_slot = word(rt, node + 8u);
        if (ctx.gpr[2] != 0u) {
            for (;;) {
                const u32 child = ctx.gpr[2];
                call_args(rt, ctx, 0x08BA4830u, {self, child, wanted, word(rt, extra_slot) + extra});
                cursor += 4u;
                extra_slot += 4u;
                if (ctx.gpr[2] != 0u) break;
                ctx.gpr[2] = word(rt, cursor);
                if (ctx.gpr[2] == 0u) break;
            }
        }
    }
}
void func_08B87B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
void func_08C01C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
void func_08A2F29C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B09974u, word(rt, 0x08CF6648u));
}
// Fills a value at frame+4 for a2 > 0 (0x08A2D338, a0 = frame+4, a1 = a3), converts it through 0x08A2D1B8 and 0x08B09C78 (global at
// 0x08CF6648; the fallback string 0x08CAC7A8 is built by 0x08A5BB7C when the value is zero), stores the result at frame+0 (0x08A97A6C),
// copies it into a0 unless a0 is that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
void func_08A2F6A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}});
    const u32 target = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    const u32 temp = frame.at(0u);
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    if (static_cast<s32>(a2) > 0) {
        call_args(rt, ctx, 0x08A2D338u, {slot, a3, a2, a3});
        const u32 value = word(rt, slot);
        const u32 global = word(rt, 0x08CF6648u);
        if (value == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CAC7A8u});
        const u32 first = call_args(rt, ctx, 0x08A2D1B8u, {value});
        const u32 second = call_args(rt, ctx, 0x08B09C78u, {global, first});
        call_args(rt, ctx, 0x08A97A6Cu, {temp, second});
        if (target != temp) call_args(rt, ctx, 0x08A5BAD8u, {target, word(rt, temp)});
        call_args(rt, ctx, 0x08A5B9ECu, {temp});
        call_args(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
void func_08A3FB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F684u); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA84u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A2F34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B09504u, word(rt, 0x08CF6648u));
}
// Fills a value at frame+4 for a2 > 0 (0x08A2D338), converts it through 0x08A2D1B8 and 0x08B09D50 (global at 0x08CF6648; the
// fallback string 0x08CAC7A8 is built by 0x08A5BB7C when the value is zero), stores the result at frame+0 (0x08A97A6C), copies it into
// a0 unless a0 is that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
void func_08A2F750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 target = G[4];
    const u32 slot = frame.at(4u);
    const u32 temp = frame.at(0u);
    if (static_cast<s32>(G[6]) > 0) {
        call_args(rt, ctx, 0x08A2D338u, {slot, G[7], G[6], G[7]});
        const u32 value = word(rt, slot);
        const u32 global = word(rt, 0x08CF6648u);
        if (value == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CAC7A8u});
        const u32 first = call_args(rt, ctx, 0x08A2D1B8u, {value});
        const u32 second = call_args(rt, ctx, 0x08B09D50u, {global, first});
        call_args(rt, ctx, 0x08A97A6Cu, {temp, second});
        if (target != temp) call_args(rt, ctx, 0x08A5BAD8u, {target, word(rt, temp)});
        call_args(rt, ctx, 0x08A5B9ECu, {temp});
        call_args(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
// Fills two slots (0x08A3F76C at frame+0, 0x08A3F8E8 at frame+4), builds the first one's member through 0x08B21C64 and
// 0x08B21858 into the second (each guarded by 0x08CADA50 / 0x08CADA70 when empty), copies the second slot into a0 unless a0 is
// that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
void func_08A3FD58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F76Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA50u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Sets the object's vtable (0x08CBE1F0) and a block from 0x08B62344(0x39E4) (its +4 passed to 0x08B89CD4, the block kept at +0x14).
// When the byte at 0x08D75118 is clear it takes the guard there (0x08B6441C; the slot at 0x08D75120 then gets vtable 0x08CBE310 and
// the guard is released by 0x08B64494). The slot 0x08D75120 is stored at +0x18.
void func_0881A5B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_args(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBE1F0u);
    const u32 member = call_args(rt, ctx, 0x08B62344u, {0x39E4u});
    call_args(rt, ctx, 0x08B89CD4u, {member + 4u});
    const u32 slot = self + 0x14u;
    put(rt, slot, member);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    const u32 guard = 0x08D75118u;
    const u32 flag = signed_byte(rt, guard);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            put(rt, 0x08D75120u, 0x08CBE310u);
            call_args(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, slot + 4u, 0x08D75120u);
}
// Polls the sub-object at +0x5AC of the object's object for up to 450 rounds (0x088D6B38; nonzero ends it with 1). Between rounds
// 0x08B1A844 and 0x088D4C9C gate a 100000-unit wait (0x08B2E2B8) that the byte at +0x5BC of the sub-object can skip. Returns 0 otherwise.
void func_0885FCA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = word(rt, G[2] + 0x5ACu); G[4] = G[18]; call_here(rt, ctx, 0x088D6AD0u); G[4] = G[18]; for (;;) { G[17] += 1u; call_here(rt, ctx, 0x088D6B38u); if (G[2] != 0u) { G[2] = 1u; break; } call_here(rt, ctx, 0x08B1A844u); if (G[2] != 0u) { G[2] = 0u; break; } G[2] = word(rt, G[16]); G[4] = word(rt, G[2] + 0x5ACu); G[4] += 4u; call_here(rt, ctx, 0x088D4C9Cu); G[4] = 0x186A0u; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x5ACu); G[5] = load8(G[3] + 0x5BCu); if (G[5] == 0u) { G[2] = 0u; break; } } call_here(rt, ctx, 0x08B2E2B8u); G[2] = 0x1C2u; G[4] = G[18]; if (G[17] == G[2]) { G[2] = 0u; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Sets the object's vtable (0x08CBF770), runs 0x0886A8B8 for indices 0-2 and 0x0886AA0C for 2, 5 and 6, then calls the virtual of
// the object at +0x74 (its member at +0x70 as a1) and clears both; returns through 0x0886A858 on a0 = the object.
void func_0886E648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF770u; G[18] = 3u; G[17] = G[4]; G[16] = 0u; put(rt, G[4], G[2]); G[5] = G[16]; do { G[4] = G[17]; G[16] += 1u; G[6] = 0u; call_here(rt, ctx, 0x0886A8B8u); G[5] = G[16]; } while (G[16] != G[18]); G[5] = 2u; G[4] = G[17]; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[17]; G[5] = 5u; call_here(rt, ctx, 0x0886AA0Cu); G[16] = G[17] + 0x70u; G[4] = G[17]; G[5] = 6u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[17] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[17] + 0x70u, 0u); } G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0886A858u); }
// Three sums of the object's fields (+4 and +0x1C, +0x28 and +0x40, +0x4C and +0x64, read through its pointer at +0xC) go through
// 0x08B70F28 as floats; each answer goes to 0x08B96B54 with a0 = a1 and a1 = 0x08C9F858 / 0x08C9F868 / 0x08C9F878 (the last as a tail call).
void func_08871614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 target = G[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 source = word(rt, object + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_with_floats(rt, ctx, 0x08B70F28u, {}, {x});
        call_args(rt, ctx, 0x08B96B54u, {target, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_with_floats(rt, ctx, 0x08B70F28u, {}, {y});
        call_args(rt, ctx, 0x08B96B54u, {target, 0x08C9F868u, second.v0, second.v1});
        const GuestResult third = call_with_floats(rt, ctx, 0x08B70F28u, {}, {z});
        G[4] = target;
        G[5] = 0x08C9F878u;
        G[6] = third.v0;
        G[7] = third.v1;
    }
    call_here(rt, ctx, 0x08B96B54u);
}
// Fills the pair at frame+0x10 through 0x088755E4 (with the owner, frame+4 and the pair; its count at frame+0x18), and when the count is
// at least 3 releases the owner's first member (0x0886AFA8, then 0x0887CB18 on its +4); then the pair is released (release_tail).
void func_08878248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = G[4];
    const u32 pair = frame.at(0x10u);
    const u32 slot = frame.at(4u);
    call_args(rt, ctx, 0x08AB85F0u, {pair});
    call_args(rt, ctx, 0x088755E4u, {owner, slot, pair, 3u});
    const u32 count = word(rt, frame.at(0x18u));
    if (static_cast<s32>(count) >= 3) {
        const u32 head = call_args(rt, ctx, 0x0886AFA8u, {word(rt, owner)});
        call_args(rt, ctx, 0x0887CB18u, {head + 4u, slot});
    }
    release_tail(rt, ctx, pair, frame.at(0u));
}
// Two pairs of 0x08AB856C / 0x08B77BFC results; when the count at frame+0xC is positive, 0x0886CB54 gets the owner's first word, the
// second pair value and the first one. Then the frame+4 pair is released (release_tail).
void func_088787F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = G[4];
    const u32 slot = frame.at(4u);
    call_args(rt, ctx, 0x08AB85F0u, {slot});
    const u32 first = call_args(rt, ctx, 0x08AB856Cu, {slot});
    const u32 second = call_args(rt, ctx, 0x08B77BFCu, {first});
    const u32 third = call_args(rt, ctx, 0x08AB856Cu, {slot});
    const u32 fourth = call_args(rt, ctx, 0x08B77BFCu, {third});
    if (static_cast<s32>(word(rt, frame.at(0xCu))) > 0) {
        call_args(rt, ctx, 0x0886CB54u, {word(rt, owner), fourth, second});
    }
    release_tail(rt, ctx, slot, frame.at(0u));
}
// Fills the pair at frame+4 through 0x08AB85F0 / 0x08AB856C and 0x088756F0; a handle from 0x0886A9A0 (with a1 = 4) that is nonzero goes to
// 0x0887051C with three zero floats. The pair is then released (release_tail).
void func_08879670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = G[4];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 slot = frame.at(4u);
        call_args(rt, ctx, 0x08AB85F0u, {slot});
        const u32 found = call_args(rt, ctx, 0x08AB856Cu, {slot});
        const u32 handle = call_args(rt, ctx, 0x088756F0u, {owner, 0u, found});
        if (handle != 0u) {
            const u32 result = call_args(rt, ctx, 0x0886A9A0u, {handle, 4u});
            if (result != 0u) call_with_floats(rt, ctx, 0x0887051Cu, {result}, {0.0f, 0.0f, 0.0f});
        }
        release_tail(rt, ctx, slot, frame.at(0u));
    }
}
// Sets the object's vtable (0x08CC11C8) and the member at +0x70 (0x08CC1204), runs 0x0886AA0C for 5, 2, 4, 6 and 3, then calls the
// virtual of the object at +0x78 (its +0x74 as a1) and clears both; the member at +0x70 becomes 0x08CC1180; returns through 0x0886A858.
void func_0887FBE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC11C8u; G[5] = 5u; G[17] = G[4] + 0x74u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC1204u; put(rt, G[4] + 0x70u, G[2]); call_here(rt, ctx, 0x0886AA0Cu); static constexpr std::uint32_t ks[4] = {2u, 4u, 6u, 3u}; for (std::uint32_t k : ks) { G[4] = G[16]; G[5] = k; call_here(rt, ctx, 0x0886AA0Cu); } G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x74u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x74u, 0u); } G[2] = 0x08CC1180u; put(rt, G[16] + 0x70u, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
// Compares an entry of the state at holder+0x618 with the record from 0x088DA788: for a2 = 1 the state's slots +0x210 / +0x214 against
// the record's +0x70; otherwise the record's index (+0x30) picks a 12-byte entry and a word at +0x100 + 4 * index. a3 picks the order.
// Returns the first difference in v0 and the second (also a3) in v1.
void func_0888CAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[7] & 0xFFu; G[16] = G[6] & 0xFFu; G[2] = word(rt, G[4] + 4u); G[4] = G[2]; G[17] = word(rt, G[2] + 0x618u); call_here(rt, ctx, 0x088DA788u); G[5] = G[2]; G[2] = 1u; if (G[16] == G[2]) { G[9] = word(rt, G[17] + 0x214u); G[3] = word(rt, G[17] + 0x210u); G[4] = word(rt, G[5] + 0x70u); } else { G[2] = word(rt, G[5] + 0x30u); G[3] = G[2] << 4; G[2] <<= 2; G[3] -= G[2]; G[3] = G[17] + G[3]; G[2] += G[5]; G[9] = word(rt, G[3] + 0x14u); G[4] = word(rt, G[2] + 0x100u); G[3] = word(rt, G[3] + 0x10u); } G[8] = G[4] - G[3]; if (G[18] != 0u) { G[2] = word(rt, G[5] + 0x14u); G[8] = G[3] - G[4]; G[2] -= G[9]; } else { G[2] = word(rt, G[5] + 0x14u); G[2] = G[9] - G[2]; } G[7] = G[2]; G[3] = G[7]; G[2] = G[8]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two cases on the bytes at +0x10 / +0x11: when +0x11 is 1 and +0x10 is clear, the count at +4 (divided by 10 as the original does) sets
// the block size at +4 and 0x08891A74 runs on the block at +0x14, then both flags become 1 and 0. Otherwise, when +0x10 is 1, the count
// doubles, 0x08891A74 runs with a1 = a2 = 0, and both flags clear.
void func_08891B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = G[4];
    if (load8(object + 0x11u) == 1u) {
        const u32 flag = load8(object + 0x10u);
        if (flag != 0u) {
            G[2] = flag;
            return;
        }
        const u32 count = word(rt, object + 4u);
        const u32 quotient = static_cast<u32>((static_cast<std::uint64_t>(count) * 0xCCCCCCCDu) >> 32) >> 2;
        const u32 size = (quotient * 2u + 0x7Fu) & ~0x7Fu;
        const u32 base = word(rt, object) + size;
        put(rt, object + 4u, size);
        call_args(rt, ctx, 0x08891A74u, {object + 0x14u, base, quotient * 3u});
        store8(object + 0x10u, 1u);
        store8(object + 0x11u, 0u);
        return;
    }
    const u32 mode = load8(object + 0x10u);
    if (mode != 1u) {
        G[2] = mode;
        return;
    }
    put(rt, object + 4u, word(rt, object + 4u) << 1);
    call_args(rt, ctx, 0x08891A74u, {object + 0x14u, 0u, 0u});
    store8(object + 0x11u, 0u);
    store8(object + 0x10u, 0u);
}
// Moves the pending record: a nonzero word at +0xC becomes +8 (and +0xC clears). The record at +8 is copied to +0x10 (copy_record), and when
// the byte at +0x78 is set, the record at +0x44 is copied to the one at +8 and the byte clears. v0 = the last word read.
void func_088A1004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = G[4];
    u32 last = word(rt, record + 0xCu);
    if (last != 0u) {
        put(rt, record + 8u, last);
        put(rt, record + 0xCu, 0u);
    }
    const u32 source = word(rt, record + 8u);
    last = source;
    if (source != 0u) {
        last = copy_record(rt, source, record + 0x10u);
        if (load8(record + 0x78u) != 0u) {
            const u32 target = word(rt, record + 8u);
            store8(record + 0x78u, 0u);
            last = copy_record(rt, record + 0x44u, target);
        }
    }
    G[2] = last;
}
// Stores the record's word at +4 in frame+0 and calls 0x08BB15E4(a1, frame+0). Then, for each of the record's +4 words, 0x08BB1610 with
// a1 = the word at +0 plus the index; then 0x088BA424 on the +8 block (size (+0xC + 0x1F) / 32 * 4), 0x08BB1610 at +0x12 and 0x08BB163C
// at +0x13 on its result.
void func_088B3D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08BB15E4u); G[3] = word(rt, G[16] + 4u); if (G[3] != 0u) { G[17] = 0u; G[5] = word(rt, G[16]); for (;;) { G[4] = G[18]; G[5] += G[17]; call_here(rt, ctx, 0x08BB1610u); G[3] = word(rt, G[16] + 4u); G[17] += 1u; G[3] = G[17] < G[3] ? 1u : 0u; if (G[3] == 0u) break; G[5] = word(rt, G[16]); } } G[6] = word(rt, G[16] + 0xCu); G[5] = word(rt, G[16] + 8u); G[4] = G[18]; G[6] += 0x1Fu; G[6] >>= 5; G[6] <<= 2; call_here(rt, ctx, 0x088BA424u); G[4] = G[18]; G[5] = G[16] + 0x12u; call_here(rt, ctx, 0x08BB1610u); G[4] = G[2]; G[5] = G[16] + 0x13u; call_here(rt, ctx, 0x08BB163Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Returns 0 when the byte at +0x34 is clear or the count at +0x2C is zero. Otherwise the value a2 goes through 0x088FAE64 and 0x088FB17C
// (floats from the record's +0 and +4), and its result through 0x088D0C80; when the byte at a1 is set, 0x088D0934 runs with a3, and the
// result is stored at +0x140.
void func_088D1034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = G[4];
    const u32 pointer = G[5];
    const u32 value = G[6];
    const u32 extra = G[7];
    if (load8(record + 0x34u) == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 count = word(rt, record + 0x2Cu);
    if (count == 0u) {
        G[2] = 0u;
        return;
    }
    const GuestResult a = call_with_floats(rt, ctx, 0x088FAE64u, {value, count - 1u, 0u}, {});
    const GuestResult b = call_with_floats(rt, ctx, 0x088FB17Cu, {value, G[5], G[6], G[7]},
                                           {a.f0, float_at(rt, record + 4u), float_at(rt, record + 0u)});
    const GuestResult c = call_with_floats(rt, ctx, 0x088D0C80u, {record, pointer, G[6], G[7]}, {b.f0});
    const u32 converted = c.v0;
    if (load8(pointer) != 0u) {
        call_args(rt, ctx, 0x088D0934u, {record, extra, converted});
    } else {
        G[2] = 0u;
    }
    put(rt, record + 0x140u, converted);
}
// Calls the virtual at +0x74 of the object at +0x538 (its a0), then, when the object's +0xB4 is set, 0x088EDD5C on a 0x1C-byte record
// built on the frame; the object at +0x538 then calls its virtual at +0xA0 and, when that answers nonzero, 0x088EE154 runs on a1.
void func_088EC56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[2] = word(rt, G[6] + 0x538u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x74u); G[16] = G[6]; call_here(rt, ctx, G[2]); G[7] = G[2]; G[5] = G[2]; G[2] = word(rt, G[16] + 0xB4u); G[4] = G[16]; G[6] = frame.at(0u); if (G[2] != 0u) { G[3] = word(rt, G[16] + 0xC0u); G[2] = 1u; put(rt, frame.at(0u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), 0u); G[3] = word(rt, G[7] + 0x10u); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x14u), 0u); store8(frame.at(0x18u), 0u); call_here(rt, ctx, 0x088EDD5Cu); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) call_here(rt, ctx, 0x088EE154u); } } G[16] = s0; G[17] = s1; }
// When the byte at +0x29 is clear: sets it, fills the record at +0x44 from the word at +0x34 and runs 0x08ABB984 on it, then fills the
// record at +0x68 from the word at +0x3C the same way; then tail-calls 0x08911130 on the object. When the byte is set, returns it.
void func_089116D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 first = object + 0x44u;
    const u32 second = object + 0x68u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 flag = load8(object + 0x29u);
        if (flag != 0u) {
            G[2] = flag;
            return;
        }
        const u32 head = word(rt, object + 0x34u);
        store8(object + 0x29u, 1u);
        put(rt, first + 4u, head);
        put(rt, first + 8u, 0u);
        store8(first + 0xCu, 0u);
        call_args(rt, ctx, 0x08ABB984u, {first, 0u});
        store8(first + 0xDu, 1u);
        const u32 tail = word(rt, object + 0x3Cu);
        put(rt, second + 8u, 0u);
        put(rt, second + 4u, tail);
        store8(second + 0xCu, 0u);
        call_args(rt, ctx, 0x08ABB984u, {second, 0u});
        store8(second + 0xDu, 1u);
    }
    G[4] = object;
    call_here(rt, ctx, 0x08911130u);
}
// Runs 0x08927120 on the object (its result is the record), then 0x08928D44 on the object; the object's byte at +0x2107 picks the scale
// (9 times the first float, times 1/16 when set), and 0x08B4E360 runs on the object with the record's floats at +0x84 / +0x88 and 16/9 (or the scale).
// Returns the object.
void func_08928D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 record = call_args(rt, ctx, 0x08927120u, {object});
    call_args(rt, ctx, 0x08928D44u, {object});
    const u32 flag = static_cast<u32>(load8(object + 0x2107u));
    ctx.fpr[1] = psp_mul(ctx.fpr[0], std::bit_cast<float>(0x41100000u));
    ctx.fpr[12] = ctx.fpr[0];
    ctx.fpr[13] = std::bit_cast<float>(0x3FE38E39u);
    if (flag != 0u) {
        ctx.fpr[12] = psp_mul(ctx.fpr[1], std::bit_cast<float>(0x3D800000u));
        ctx.fpr[15] = float_at(rt, record + 0x88u);
        ctx.fpr[14] = float_at(rt, record + 0x84u);
        call_args(rt, ctx, 0x08B4E360u, {self});
    } else {
        ctx.fpr[15] = float_at(rt, record + 0x88u);
        ctx.fpr[14] = float_at(rt, record + 0x84u);
        ctx.fpr[13] = std::bit_cast<float>(0x3FE38E39u);
        call_args(rt, ctx, 0x08B4E360u, {self});
    }
    ctx.gpr[2] = self;
}
// Runs 0x08939F4C on the object, then records the chain of 0x0893A210 / 0x0893A0D0 / 0x0893A3A4 / 0x0893A104 / 0x0893A3DC on it
// (storing a2, a3 and 1 in the results), then 0x08B79A88 on the last result with a1 = a3 and the word at +4; tail-calls 0x08939F54.
void func_0893A4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[20] = G[7]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08939F4Cu); G[4] = G[16]; call_here(rt, ctx, 0x0893A210u); G[5] = G[2]; G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x0893A0D0u); put(rt, G[2], G[18]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A3A4u); put(rt, G[2], G[19]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A104u); G[3] = 1u; G[5] = G[17]; G[4] = G[16]; put(rt, G[2], G[3]); call_here(rt, ctx, 0x0893A3DCu); G[4] = G[2]; G[6] = word(rt, G[16] + 4u); G[5] = G[20]; call_here(rt, ctx, 0x08B79A88u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08939F54u); }
// Sets the object's two vtables (0x08CB92F8 at +0, 0x08CB9530 at +0x38), runs 0x08965B78 on the word at +0x80 and 0x08968F98 on the
// word at +0xD0, releases the chain at +0xCC (0x08B60804, and 0x08B8542C when that is not positive) unless it is the empty representation
// 0x08D74FD0, then runs 0x08A5B9EC, 0x089B8884 and 0x089BBAC8 on the object's members and 0x08A5BC54 on the object (0xF0, 4).
void func_0896BABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB92F8u; G[3] = 0x08CB9530u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x80u); put(rt, G[16], G[2]); put(rt, G[16] + 0x38u, G[3]); call_here(rt, ctx, 0x08965B78u); G[4] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, 0x08968F98u); G[3] = word(rt, G[16] + 0xCCu); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0xA0u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x84u; call_here(rt, ctx, 0x089B8884u); G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); G[4] = G[16]; G[5] = 0xF0u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
// 0x0898D910 (a0 = the object, a1 = ?, a2 = a holder; v0 = 0 by default, else 2): the holder's code at +0x28 selects a step: 0xFF52 and 0xFF97 run
// 0x0898D854(object, 1), 0xFF54 and 0xFF99 run 0x0898D8A0(object, 1), 0xFF55 runs 0x0898D854(object, 0x10) and 0xFF56 runs 0x0898D8A0(object,
// 0x10); every one of them answers 2. Code 0xFF1B clears the object's word +0x4BC and byte +0x4C0 when that byte is set, also answering 2.
void func_0898D910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 code = word(rt, holder + 0x28u);
    u32 answer = 0u;
    if (code == 0xFF52u || code == 0xFF97u) {
        call_set(rt, ctx, 0x0898D854u, {object, 0x1u});
        answer = 0x2u;
    } else if (code == 0xFF54u || code == 0xFF99u) {
        call_set(rt, ctx, 0x0898D8A0u, {object, 0x1u});
        answer = 0x2u;
    } else if (code == 0xFF55u) {
        call_set(rt, ctx, 0x0898D854u, {object, 0x10u});
        answer = 0x2u;
    } else if (code == 0xFF56u) {
        call_set(rt, ctx, 0x0898D8A0u, {object, 0x10u});
        answer = 0x2u;
    } else if (code == 0xFF1Bu) {
        if (load8(object + 0x4C0u) != 0u) {
            put(rt, object + 0x4BCu, 0u);
            store8(object + 0x4C0u, 0u);
        }
        answer = 0x2u;
    }
    ctx.gpr[2] = answer;
}
// 0x089A33F0 (a0 = the object, a1 = a holder whose word is the argument): when the object's word +0x150 is set and 0x089F0B0C
// takes it, the word +0x150 is read again and 0x089F0B28 answers for it (0x08A5BB7C first when that word is zero, with 0x08CA4D10
// in a0). Otherwise 0x089C9C34 fills a temporary, its word is passed to 0x089C5AD8 and the temporary to 0x08A5B9EC; v0 is the answer.
void func_089A33F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 holder = G[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    u32 answer = 0u;
    const u32 first = word(rt, object + 0x150u);
    if (first != 0u && call_set(rt, ctx, 0x089F0B0Cu, {first, word(rt, holder)}) != 0u) {
        const u32 linked = word(rt, object + 0x150u);
        if (linked == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA4D10u});
        answer = call_set(rt, ctx, 0x089F0B28u, {linked, word(rt, holder)});
    } else {
        call_set(rt, ctx, 0x089C9C34u, {frame.at(0u)});
        const u32 second = word(rt, frame.at(0u));
        if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA4D1Cu});
        answer = call_set(rt, ctx, 0x089C5AD8u, {second, holder});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[2] = answer;
}
// 0x08A29BEC (a0 = the destination string): an integer from 0x08B2DE38 (a buffer of 0x100 bytes at frame + 0xC) is turned into a
// temporary string at frame + 4 by 0x08B85EB8 (scratch byte at frame + 1), copied into the one at frame + 8 by 0x08A6D2D4, assigned
// to the destination unless it is that one (0x08A5BAD8), and both temporaries are released; v1 is the released string's data.
void func_08A29BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = G[4];
    GuestFrame frame(ctx, 0x120u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x110u}, {17u, 0x114u}, {18u, 0x118u}, {31u, 0x11Cu}});
    const u32 text = frame.at(4u);
    const u32 temp = frame.at(8u);
    const u32 integer = call_set(rt, ctx, 0x08B2DE38u, {frame.at(0xCu), 0x100u});
    call_set(rt, ctx, 0x08B85EB8u, {text, integer, frame.at(1u)});
    call_set(rt, ctx, 0x08A6D2D4u, {temp, text});
    ctx.gpr[4] = destination;
    if (destination != temp) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_set(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 data = word(rt, text);
    ctx.gpr[3] = data;
    release_string_data(rt, ctx, data, frame.at(0u));
}
// 0x08A32174 (a0 = the destination): the global at 0x08D77158 is created on first use (0x08A5BC20 of 0x14 bytes, 0x08A31D30 on it,
// stored, 0x08A5BA28, 0x08A9DD14 into a frame slot; that slot, when zero, gets 0x08A5BB7C with 0x08CACB38; 0x08A9BACC with 0x08C1AA80;
// then 0x08A5B9EC). Its word is then copied into a frame slot and 0x08A76AB4 answers with the destination.
void func_08A32174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = G[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    if (word(rt, 0x08D77158u) == 0u) {
        const u32 created = call_set(rt, ctx, 0x08A5BC20u, {0x14u, 0x4u});
        call_set(rt, ctx, 0x08A31D30u, {created});
        put(rt, 0x08D77158u, created);
        call_set(rt, ctx, 0x08A5BA28u, {created});
        call_set(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const u32 first = word(rt, frame.at(0u));
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACB38u});
        call_set(rt, ctx, 0x08A9BACCu, {first, 0x08C1AA80u});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    put(rt, frame.at(4u), word(rt, 0x08D77158u));
    call_set(rt, ctx, 0x08A76AB4u, {destination, frame.at(4u)});
}
// 0x08A38C1C (a0 = the object): the float 0x08A38BE0 answers is stored in the object's +0xD4 (nudged by 0x3A83126F when it equals the
// stored one); 0x08B29034 gets the object's +0x24 with that value clamped to 1.0 above and 0.3 (0.01 below 1.0) as the second float;
// the answer is the object's float +0x2C.
void func_08A38C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_here(rt, ctx, 0x08A38BE0u);
    float value = ctx.fpr[0];
    if (value == float_at(rt, object + 0xD4u)) {
        value = value + std::bit_cast<float>(0x3A83126Fu);
    } else {
        put_float(rt, object + 0xD4u, value);
    }
    float shown = value;
    float scale = std::bit_cast<float>(0x3E99999Au);
    if (1.0f < value) {
        shown = 1.0f;
    } else if (value < 1.0f) {
        scale = std::bit_cast<float>(0x3C23D70Au);
    }
    ctx.fpr[12] = shown;
    ctx.fpr[13] = scale;
    ctx.gpr[4] = object + 0x24u;
    call_here(rt, ctx, 0x08B29034u);
    ctx.fpr[0] = float_at(rt, object + 0x2Cu);
}
// 0x08A3A5BC (a0 = the object, a1, a2 and a3 & 0xFF, f12 = a scale): when the object's word +0x14 is set, 0x08A3A4CC runs on the object and
// the float +0x28 it leaves goes to 0x08ABC9D0 (when above zero) or 0x08ABC990 (otherwise) with the word +0x14 and the arguments; the
// answer is stored in the object's word +0x18 and is v0. Zero +0x14 answers 0 and does nothing else.
void func_08A3A5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 kind = G[5];
    const u32 third = G[6];
    const u32 flag = G[7] & 0xFFu;
    const float scale = ctx.fpr[12];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}, {52u, 0x20u}});
    ctx.fpr[20] = scale;
    if (word(rt, object + 0x14u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[4] = object;
    ctx.fpr[12] = float_at(rt, object + 0x28u);
    call_here(rt, ctx, 0x08A3A4CCu);
    const float value = float_at(rt, object + 0x28u);
    ctx.gpr[5] = kind;
    ctx.gpr[6] = third;
    ctx.gpr[7] = flag;
    ctx.fpr[13] = scale;
    if (0.0f < value) {
        ctx.fpr[12] = value;
        ctx.gpr[4] = word(rt, object + 0x14u);
        call_here(rt, ctx, 0x08ABC9D0u);
    } else {
        ctx.fpr[12] = scale;
        ctx.gpr[4] = word(rt, object + 0x14u);
        call_here(rt, ctx, 0x08ABC990u);
    }
    put(rt, object + 0x18u, ctx.gpr[2]);
}
// 0x08A411A8 (a0 = a list, a1 = a slot holding an object, a2 = a value): the object's method at +0x3C answers an index. When the index is
// not below zero and is below the list's count ((word +0x18 - word +0x14) / 4), the element at the index goes with the value to 0x08A40E90;
// when that element is not the frame slot, 0x08A5BAD8 takes the slot's word too; 0x08A5B9EC then releases the slot. Otherwise v0 is the list's
// first word (index not below zero) or the index, and v1 is zero. Zero object: 0x08A5BB7C with 0x08CADB98 first.
void func_08A411A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[16] = word(rt, G[5]); G[4] = 0x08CADB98u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[3] = G[17] + 0x14u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[3] + 4u); G[4] = G[5] << 2; G[16] = G[2] + G[4]; G[3] -= G[2]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 2); G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[18]; if (G[3] != 0u) { call_here(rt, ctx, 0x08A40E90u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A56DDC (a0 = an object whose word +0x14 is a handler, a1 = a slot holding a second object): the handler's method at +0x164 is
// asked with the handler (zero answers 0); otherwise the slot's object's method at +0x5C fills a frame struct, 0x08A566A8 takes it with
// the first object, and 0x08A69D68 releases it. v0 is 1 when 0x08A566A8 answered non-zero, else 0.
void func_08A56DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 slot = G[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 handler = word(rt, object + 0x14u);
    ctx.gpr[4] = 0x08CAF798u;
    if (handler == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = handler;
    const u32 probe = call_indirect(rt, ctx, word(rt, word(rt, handler) + 0x164u), {handler});
    if (probe == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 second = word(rt, slot);
    ctx.gpr[4] = 0x08CAF778u;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[5] = second;
    ctx.gpr[4] = frame.at(0u);
    call_indirect(rt, ctx, word(rt, word(rt, second) + 0x5Cu), {frame.at(0u), second});
    const bool answered = call_set(rt, ctx, 0x08A566A8u, {object, frame.at(0u)}) != 0u;
    call_set(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    ctx.gpr[2] = answered ? 1u : 0u;
}
// 0x08A5E7BC (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x50 answers a 64-bit value (v0 low, v1 high); 0x08A97A6C gets a frame struct and a flag that is 1 when the value is below
// the pair (unsigned); the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A5E7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[3] < G[19] ? 1u : 0u; G[5] = 0u; if (G[2] != 0u) G[5] = 1u; else if (G[3] == G[19]) { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] != 0u) G[5] = 1u; } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A5E86C (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x50 answers a 64-bit value (v0 low, v1 high); 0x08A97A6C gets a frame struct and a flag that is 1 when the value is above
// the pair (unsigned); the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A5E86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[19] < G[3] ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[19] != G[3]) G[5] = 1u; else { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A5E9CC (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x50 answers a 64-bit value (v0 low, v1 high); 0x08A97A6C gets a frame struct and a flag that is 1 when the value is below
// the pair (unsigned); the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A5E9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[3] < G[19] ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[3] != G[19]) G[5] = 1u; else { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A6FC50 (a0 = the destination, a1 = a table whose word +0x14 is a base, a2 = an index): the table's signed byte at base + index goes to
// 0x08C24838 with a frame text (frame + 4) and a scratch byte (frame + 1); the text is copied into frame + 8 (0x08A6D2D4), assigned to the
// destination (0x08A76ABC), and both temporaries are released (0x08A5B9EC, then release_string_data). v0 is the destination.
void func_08A6FC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = G[4];
    const u32 table = G[5];
    const u32 index = G[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 text = frame.at(4u);
    const u32 temp = frame.at(8u);
    const u32 byte_address = word(rt, table + 0x14u) + index;
    call_set(rt, ctx, 0x08C24838u, {text, 1u, sext(load8(byte_address), 8u), frame.at(1u)});
    call_set(rt, ctx, 0x08A6D2D4u, {temp, text});
    call_set(rt, ctx, 0x08A76ABCu, {destination, temp});
    call_set(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 data = word(rt, text);
    ctx.gpr[3] = data;
    release_string_data(rt, ctx, data, frame.at(0u));
    ctx.gpr[2] = destination;
}
// 0x08A83960 (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x40 answers a 64-bit value (v0 low, v1 high, signed high word); 0x08A97A6C gets a frame struct and a flag that is 1 when
// the value is below the pair; the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A83960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[5] = 0u; if (G[2] != 0u) G[5] = 1u; else if (G[3] == G[19]) { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] != 0u) G[5] = 1u; } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A83A10 (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x40 answers a 64-bit value (v0 low, v1 high, signed high word); 0x08A97A6C gets a frame struct and a flag that is 1 when
// the value is above the pair; the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A83A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[19]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[19] != G[3]) G[5] = 1u; else { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A83B70 (a0 = an object with a 64-bit pair at +0x18, a1 = a slot to receive the answer, a3 = a slot holding a second object): the second
// object's method at +0x40 answers a 64-bit value (v0 low, v1 high, signed high word); 0x08A97A6C gets a frame struct and a flag that is 1 when
// the value is below the pair; the frame struct then goes to the slot through 0x08A5BAD8 (unless it is the frame itself) and is released by 0x08A5B9EC.
void func_08A83B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[3] != G[19]) G[5] = 1u; else { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A840F4 (a0 = an object with a 64-bit value at +0x18 (low) and +0x1C (high), a1 = a slot to receive the answer, a3 = a slot holding
// a holder): the holder's method at +0x4C answers a shift amount; the value is shifted right arithmetically by it (the 64-bit result is
// split into a low and a high word, with the sign fill when the amount has bit 5 set) and 0x08A83160 gets the frame struct, the flag
// (amount & 0x20), and the two words. The frame struct then goes to the slot through 0x08A5BAD8 and is released by 0x08A5B9EC.
void func_08A840F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[18]; call_here(rt, ctx, G[2]); G[3] = ~G[2]; G[4] = G[17] << 1; G[4] <<= (G[3] & 31u); G[6] = G[16] >> (G[2] & 31u); G[5] = G[2] & 0x20u; G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> (G[2] & 31u)); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 31); G[6] = G[4] | G[6]; if (G[5] != 0u) G[6] = G[7]; G[4] = frame.at(0u); if (G[5] != 0u) G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08ABA264: first pass over the chain at 0x08D77180 (link at +0, item at +4): each item is inserted by 0x08B1FC10 (with the chain at
// 0x08CFFA20, the item + 0xC) before the first node of that chain (links at +8, first at +4) whose key at +0x18 is above the item's key at +0x18.
// Second pass: the chain at 0x08CFFA20 (+4 first, +8 next) gets its entries' vtable slot +8 called on each entry object.
void func_08ABA264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D70000u; G[16] = word(rt, 0x08D77180u); G[17] = 0x08D00000u; if (G[16] != 0u) { G[2] = 0x08CFFA20u; do { G[6] = word(rt, G[16] + 4u); G[5] = word(rt, G[2] + 4u); G[4] = word(rt, G[6] + 0x18u); while (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x18u); G[2] = G[4] < G[2] ? 1u : 0u; if (G[2] != 0u) break; G[5] = word(rt, G[5] + 8u); } G[6] += 0xCu; G[4] = 0x08CFFA20u; call_here(rt, ctx, 0x08B1FC10u); G[16] = word(rt, G[16]); G[2] = 0x08CFFA20u; } while (G[16] != 0u); } G[2] = 0x08CFFA20u; G[16] = word(rt, G[2] + 4u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); G[16] = G[3]; } } G[16] = s0; G[17] = s1; }
// 0x08AC223C (a0 = an object): when the flags word at +0x20 is clear, a child at +8 and a list at +0xC are set, sets bit 0 of the flags and
// walks the list: its base at +0 and count at +2 (halfwords) give the first entry at list + base. Per entry, 0x08AC26A4 runs on the entry
// (temporary at frame + 0), the child's vtable slot +0x18 on the child, and 0x08AC26B4 on the temporary; the next entry is the byte at +6 further on.
void func_08AC223C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    const u32 object = ctx.gpr[4];
    const u32 flags = word(rt, object + 0x20u);
    ctx.gpr[2] = flags & 1u;
    ctx.gpr[3] = flags;
    if ((flags & 1u) == 0u) {
        const u32 child = word(rt, object + 8u);
        ctx.gpr[2] = child;
        if (child != 0u) {
            const u32 list = word(rt, object + 0xCu);
            ctx.gpr[2] = flags | 1u;
            if (list != 0u) {
                put(rt, object + 0x20u, flags | 1u);
                const u32 base = static_cast<u32>(load16(list));
                const u32 count = static_cast<u32>(load16(list + 2u));
                ctx.gpr[2] = base;
                ctx.gpr[3] = count;
                if (static_cast<s32>(count) > 0) {
                    u32 entry = list + base;
                    u32 index = 0u;
                    u32 current = list;
                    bool more = true;
                    do {
                        call_args(rt, ctx, 0x08AC26A4u, {frame.at(0u), entry});
                        const u32 target = word(rt, object + 8u);
                        const u32 method = word(rt, word(rt, target) + 0x18u);
                        index += 1u;
                        call_args(rt, ctx, method, {target, frame.at(0u)});
                        call_args(rt, ctx, 0x08AC26B4u, {frame.at(0u)});
                        const u32 stride = static_cast<u32>(load8(entry + 6u));
                        current = word(rt, object + 0xCu);
                        const u32 limit = static_cast<u32>(load16(current + 2u));
                        more = static_cast<s32>(index) < static_cast<s32>(limit);
                        entry += stride;
                    } while (more);
                    ctx.gpr[2] = 0u;
                    ctx.gpr[3] = current;
                }
            }
        }
    }
}
// 0x08AC7548 (a0 = an object, a1 and a2 = two values): 0x08B344E0 runs on the object first; 0x08C7AB40 then takes the object's word +0x2C with
// the two values and two zeroed frame words (a3 = frame, t0 = frame + 4), and its signed answer r sets the object's bytes +0x28 / +0x29 and the
// word at a2 as follows: r < 0 and r - (-0x80630023) < 2 (unsigned): count 1 and *a2 = 0; r < 0 otherwise: count 2 and byte +0x28 = 1; r >= 0:
// byte +0x29 = (frame word != 0) and count 0. 0x08B3457C runs last on the object; v0 is the count.
void func_08AC7548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[18] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 0x2Cu); G[5] = G[16]; G[6] = G[18]; G[7] = frame.at(0u); G[8] = frame.at(4u); put(rt, frame.at(0u), 0u); G[16] = 0u; put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08C7AB40u); G[3] = 0x7F9CFFDDu; G[3] = G[2] + G[3]; G[3] = G[3] < 2u ? 1u : 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, frame.at(0u)); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x29u, G[2]); } else { G[16] = 1u; if (G[3] == 0u) { G[2] = 1u; G[16] = 2u; store8(G[17] + 0x28u, G[2]); } else put(rt, G[18], 0u); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AC76E8 (a0 = an object, f12 = a scale): 0x08B34888 runs on the object + 8 first. The float +0x558 decides: when it is positive and the byte
// +0x565 is zero, +0x55C is zeroed and +0x560 gets 1 / scale when 1/64 < scale (else 64); otherwise +0x558, +0x55C and +0x560 are zeroed and
// 0x08AC766C runs on the object. Last, the tail call 0x08B34B24 runs with the object + 8.
void func_08AC76E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B34888u); ctx.fpr[1] = 0.0f; ctx.fpr[0] = float_at(rt, G[16] + 0x558u); G[4] = G[16]; G[5] = 0u; int mode = 0; if (ctx.fpr[0] <= ctx.fpr[1]) mode = 1; else { G[2] = load8(G[16] + 0x565u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool big = ctx.fpr[0] < ctx.fpr[20]; G[1] = 0x42800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); if (G[2] != 0u) { put(rt, G[16] + 0x558u, 0u); mode = 2; } else { put_float(rt, G[16] + 0x55Cu, ctx.fpr[1]); if (big) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[20]; } put_float(rt, G[16] + 0x560u, ctx.fpr[0]); } } if (mode != 0) { if (mode == 1) put(rt, G[16] + 0x558u, 0u); put(rt, G[16] + 0x55Cu, 0u); put(rt, G[16] + 0x560u, 0u); call_here(rt, ctx, 0x08AC766Cu); } G[4] = G[17]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
// 0x08AD6950 (a0 = an object): each of the child pointers at +0x94, +0x84, +0x74, +0x64, +0x54, +0x44 and +0x34 that is set goes to 0x08B64654;
// then the tail call 0x08AD690C runs with the object + 8.
void func_08AD6950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(rt, object + offset);
            if (child != 0u) {
                ctx.gpr[4] = child;
                call_here(rt, ctx, 0x08B64654u);
            }
        }
        ctx.gpr[4] = object + 8u;
    }
    jump(ctx, 0x08AD690Cu);
}
// 0x08AE21E8 (a0 = an index below 0x20, a1 / a2 = two signed values): the pair is stored at 0x08D40674 + 8 * index (the first at +0x134, the second at
// +0x138) when 0 <= a2 <= a1 <= word(0x08D40674 + 0x28) - 1; otherwise, with bit 0 of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C90FE4,
// 0xC8D, 0x08C913E0) logs it (t0-t3 hold a0, a1, a2 and a1 there, as the asm copies them).
void func_08AE21E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    bool bad = true;
    if (index < 0x20u) {
        const u32 state = 0x08D40674u;
        const u32 last = word(rt, state + 0x28u) - 0x1u;
        if (static_cast<s32>(first) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(first))
            && static_cast<s32>(second) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(second))
            && !(static_cast<s32>(second) < static_cast<s32>(first))) {
            const u32 entry = state + (index << 3);
            put(rt, entry + 0x138u, second);
            put(rt, entry + 0x134u, first);
            // the asm leaves the entry in v0 on this exit
            ctx.gpr[2] = entry;
            bad = false;
        }
    }
    if (bad && (word(rt, 0x08CDFB3Cu) & 0x1u) != 0u) {
        ctx.gpr[2] = call_set(rt, ctx, 0x08AD83B8u,
                              {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xC8Du, 0x08C913E0u, index, first, second, first});
    } else if (bad) {
        // the asm's `lui v0` half still holds 0x08CDFB3C's high half
        ctx.gpr[2] = high_half(0x08CDFB3Cu);
    }
}
// 0x08AE942C (a0 = an index): clears the 0x08D40A38 record's table (0x108C bytes at 0x08D40A38 through 0x08B36018), stores the index at +8,
// allocates index * 0x38 bytes (0x08AD84B4) into +4 and, when that worked and the count at +8 is positive, writes 0, 1, 2... at the
// entries' +0 (stride 0x38), then sets the record's word to 1. v0 is 1 when the allocation worked, else 0.
void func_08AE942C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 record = 0x08D40A38u;
    call_args(rt, ctx, 0x08B36018u, {record, 0u, 0x108Cu});
    put(rt, record + 8u, index);
    const u32 block = call_args(rt, ctx, 0x08AD84B4u, {index * 0x38u, 1u});
    put(rt, record + 4u, block);
    u32 answer = 0u;
    if (block != 0u) {
        if (static_cast<s32>(word(rt, record + 8u)) > 0) {
            u32 number = 0u;
            u32 offset = 0u;
            do {
                put(rt, word(rt, record + 4u) + offset, number);
                number += 1u;
                offset += 0x38u;
            } while (static_cast<s32>(number) < static_cast<s32>(word(rt, record + 8u)));
        }
        put(rt, record, 1u);
        answer = 1u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B057F0 (a0 = an output, a1 = an input, f12 = a scale kept in f20): 0x08C45EA8 on the input gives two words (v0 / v1) that are stored in
// a record in the frame and handed with the record to 0x08BBBECC, then 0x08C46508 writes the output from the record. The same again on the
// input + 0xC with f20 as f12, into the record's second half, ending with 0x08C46508 on the output + 0xC. v0 is that last call's result.
void func_08B057F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 input = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {52u, 0x40u}});
    ctx.fpr[20] = ctx.fpr[12];
    const u32 record = frame.at(0x10u);
    ctx.gpr[4] = input;
    call_here(rt, ctx, 0x08C45EA8u);
    const u32 first_v0 = ctx.gpr[2];
    const u32 first_v1 = ctx.gpr[3];
    put(rt, frame.at(0xCu), first_v1);
    put(rt, frame.at(0x20u), first_v0);
    put(rt, frame.at(0x24u), first_v1);
    put(rt, frame.at(8u), first_v0);
    ctx.gpr[4] = record;
    ctx.gpr[5] = first_v0;
    ctx.gpr[6] = frame.at(0xCu);
    call_here(rt, ctx, 0x08BBBECCu);
    ctx.gpr[4] = out;
    ctx.gpr[5] = record;
    call_here(rt, ctx, 0x08C46508u);
    ctx.fpr[12] = ctx.fpr[20];
    ctx.gpr[4] = input + 0xCu;
    call_here(rt, ctx, 0x08C45EA8u);
    const u32 second_v0 = ctx.gpr[2];
    const u32 second_v1 = ctx.gpr[3];
    ctx.gpr[5] = second_v0;
    put(rt, frame.at(4u), second_v1);
    put(rt, frame.at(0x20u), second_v0);
    put(rt, frame.at(0x24u), second_v1);
    put(rt, frame.at(0u), second_v0);
    ctx.gpr[4] = record;
    ctx.gpr[6] = frame.at(4u);
    call_here(rt, ctx, 0x08BBBECCu);
    ctx.gpr[4] = out + 0xCu;
    ctx.gpr[5] = record;
    call_here(rt, ctx, 0x08C46508u);
}
// 0x08B0AC14 (a0 = 1 or 0, a1 = 0xFFFF; anything else returns with v0 = 1): the a0 = 1 path runs 0x08B28DCC twice and 0x08B09738 on
// 0x08D473E8 / 0x08D473C0 / 0x08D4734C, then tail-calls 0x08C4C598 with a0 = 0x08D47414. The a0 = 0 path stores 0x08CD7B10 at 0x08D47414
// (after 0x08B1F878 on it), runs 0x08B28DC4 on 0x08D47394 and 0x08D473C0, then tail-calls 0x08B28DC4 with a0 = 0x08D473E8.
// A1 other than 0xFFFF returns early (v0 = 0xFFFF) on both paths.
void func_08B0AC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[4] = 0x08D473E8u;
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08D4734Cu;
            call_here(rt, ctx, 0x08B09738u);
            ctx.gpr[4] = 0x08D47414u;
            target = 0x08C4C598u;
        } else {
            ctx.gpr[3] = 0x08D40000u;
            if (ctx.gpr[4] != 0u) return;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08D47414u;
            if (ctx.gpr[5] != 0xFFFFu) return;
            ctx.gpr[2] = 0x08CD7B10u;
            put(rt, 0x08D47414u, ctx.gpr[2]);
            call_here(rt, ctx, 0x08B1F878u);
            ctx.gpr[4] = 0x08D47394u;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[4] = 0x08D473E8u;
            target = 0x08B28DC4u;
        }
    }
    jump(ctx, target);
}
// 0x08B0F840 (a2 = a 2-word value, a3 = a pair of ranges, t0 = a byte): 0x08B0EA48 returns an object (v0); when it is set, the object's
// vtable slot +8 builds the new item (a0 = word +0x54 of the object), which takes the byte at +0x14, the value at +0x28 / +0x2C and
// clears +0x30. The record's +0x7C clears, and each non-empty range of the pair is copied into +0x6C/+0x70 and +0x74/+0x78.
// v0 is the record (0 when 0x08B0EA48 finds none).
void func_08B0F840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[8] & 0xFFu;
    const u32 value = ctx.gpr[6];
    const u32 ranges = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
    call_here(rt, ctx, 0x08B0EA48u);
    const u32 record = ctx.gpr[2];
    if (record != 0u) {
        ctx.gpr[4] = word(rt, record + 0x54u);
        const u32 vtable = word(rt, ctx.gpr[4]);
        ctx.gpr[3] = vtable;
        const u32 builder = word(rt, vtable + 8u);
        ctx.gpr[2] = builder;
        call_here(rt, ctx, builder);
        const u32 item = ctx.gpr[2];
        store8(item + 0x30u, 0u);
        const u32 value_low = word(rt, value);
        const u32 value_high = word(rt, value + 4u);
        store8(item + 0x14u, mode);
        put(rt, item + 0x28u, value_low);
        put(rt, item + 0x2Cu, value_high);
        put(rt, record + 0x7Cu, 0u);
        if (word(rt, ranges) != 0u) {
            put(rt, record + 0x6Cu, word(rt, ranges));
            put(rt, record + 0x70u, word(rt, ranges + 4u));
        }
        if (word(rt, ranges + 8u) != 0u) {
            put(rt, record + 0x74u, word(rt, ranges + 8u));
            put(rt, record + 0x78u, word(rt, ranges + 0xCu));
        }
    }
    ctx.gpr[2] = record;
}
// 0x08B272D4 (a0 = an object, a1 = a byte value): takes the next free slot (the 15-bit counter at +0x1C, plus one) for the value. Its
// index entry (a half pair at table + 4 * slot, table = word +0x18) and the value-to-slot half (at values + 2 * value, values = word +0x14)
// are rewired: a counted free list (+0x1E) is used first; else an old slot that the value's table points to is cleared. The slot's byte
// (at word +0x10 + slot) takes the value. Always returns -1.
void func_08B272D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    const u32 table = word(rt, object + 0x18u);
    const u32 values = word(rt, object + 0x14u);
    const u32 slot = (load16(object + 0x1Cu) + 1u) & 0x7FFFu;
    const u32 bytes = word(rt, object + 0x10u) + slot;
    const u32 entry = table + (slot << 2);
    const u32 value_half = values + (value << 1);
    const u32 free_count = load16(object + 0x1Eu);
    store16(object + 0x1Cu, slot);
    if (free_count != 0u) {
        store16(object + 0x1Eu, free_count - 1u);
    } else {
        const u32 linked = sext(load16(entry + 2u), 16);
        if (static_cast<s32>(linked) >= 0) {
            store16(table + (linked << 2), 0xFFFFu);
        } else {
            store16(values + (load8(bytes) << 1), 0xFFFFu);
        }
    }
    const u32 moved = sext(load16(value_half), 16);
    const u32 slot_short = sext(slot & 0xFFFFu, 16);
    if (static_cast<s32>(moved) >= 0) {
        store16(table + (moved << 2) + 2u, slot_short);
    }
    store16(entry + 2u, 0xFFFFu);
    store16(entry, moved);
    store8(bytes, value);
    store16(value_half, slot_short);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// 0x08B2BDB8 (a0 = an owner, a1 = a size): first-fit allocation from the free list at owner + 0x38 (nodes: size at +0, next at +4, in
// address order). A node at least a1 + 8 bytes big is split: the block is taken from its front and the rest stays listed after it. Otherwise
// the whole node is unlinked. v0 is the node, or 0 when no node is big enough.
void func_08B2BDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 size = ctx.gpr[5];
    u32 node = word(rt, owner + 0x38u);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 node_size = word(rt, node);
    u32 next = word(rt, node + 4u);
    u32 prev = 0u;
    if (node_size < size) {
        // skip the nodes too small for the block; `prev` is the last one passed
        u32 cursor = next;
        for (;;) {
            if (next == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            node_size = word(rt, cursor);
            const bool too_small = node_size < size;
            next = word(rt, next + 4u);
            if (!too_small) {
                prev = node;
                node = cursor;
                break;
            }
            node = cursor;
            cursor = next;
        }
    }
    if (node_size >= size + 8u) {
        const u32 remainder_size = node_size - size - 4u;
        const u32 rest = node + 4u + (size & ~3u);
        put(rt, rest + 4u, next);
        next = rest;
        put(rt, node, size);
        put(rt, rest, remainder_size);
    }
    ctx.gpr[2] = node;
    if (prev == 0u) put(rt, owner + 0x38u, next);
    else put(rt, prev + 4u, next);
}
// 0x08B40FD4 (a0 = an object): 0x4E9C is passed to the virtual slot +0x54 of the pointer at the object's +0xB0 (its class's method).
// When that returns a non-negative value, the object's +0xB0 pointer gets 0x08B47AB8 on a stack record (its word +0x14 = 5), 0x08B47BC0 and
// 0x08B47BB4 on the record, then its virtual slot +0x58 with 0x4E9B, and 0x08B47ACC on the record. v0 is 1 when the slot +0x58 call's result is not zero.
void func_08B40FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x540u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x530u}, {17u, 0x534u}, {18u, 0x538u}});
    const u32 owner = word(rt, object + 0xB0u);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = 0x4E9Cu;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[3] = word(rt, owner);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
    call_here(rt, ctx, ctx.gpr[2]);
    u32 answer = 0u;
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[2]) >= 0) {
        call_here(rt, ctx, 0x08B47AB8u);
        const u32 target_owner = word(rt, object + 0xB0u);
        put(rt, frame.at(0x14u), 5u);
        ctx.gpr[2] = word(rt, target_owner);
        ctx.gpr[5] = 0u;
        ctx.gpr[4] = frame.at(0u);
        const u32 method = word(rt, ctx.gpr[2] + 0x58u);
        call_here(rt, ctx, 0x08B47BC0u);
        const u32 range = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47BB4u);
        const u32 pair = ctx.gpr[2];
        ctx.gpr[4] = target_owner;
        ctx.gpr[5] = range;
        ctx.gpr[6] = pair;
        ctx.gpr[7] = 0x4E9Bu;
        call_here(rt, ctx, method);
        const u32 accepted = ctx.gpr[2];  // taken in the delay slot of the next call
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47ACCu);
        answer = accepted != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B471FC (a0 = an object, a1 = a pointer to a pointer, a2 = a flag byte): 0x08B3FA98 on a record in the frame, then 0x08B3F8A0 for
// the object's +0x8D value; 0x08C7AE50 takes the record and both results. When that is not negative and the flag is zero, the object's
// vtable slot +0xB0 is called on the object (a1 = the record, a2 = the value, a3 = the frame word +4). v0 is 0x08C7AE50's result.
void func_08B471FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x40u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[16] = G[5]; G[20] = G[6] & 0xFFu; call_here(rt, ctx, 0x08B3FA98u); G[4] = G[19]; G[17] = word(rt, G[16]); G[2] = 0x2400u; put(rt, frame.at(4u), G[2]); G[16] = G[18] + 0x8Du; call_here(rt, ctx, 0x08B3F8A0u); G[5] = G[2]; G[4] = G[17]; G[6] = frame.at(0u); G[7] = G[16]; G[8] = frame.at(4u); G[9] = 0u; G[10] = 1u; call_here(rt, ctx, 0x08C7AE50u); G[4] = G[18]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = G[19]; G[6] = G[16]; if (G[20] == 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0xB0u); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, G[2]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08B48258 (a0 = an object, a1 / a2 / a3 = three values): a 0x570-byte frame whose record (sp + 0x18) is filled by 0x08B47AB8 and 0x08B47AE8
// (the third value, the first value on the stack at +0x2C). 0x08B3FA98 runs on the frame's other slot; then the object's vtable slot +0xB0
// gives the method, which gets the object, the frame slot, and the results of 0x08B47BC0 and 0x08B47BB4 on the record. Ends with 0x08B47ACC on
// the record and returns its result.
void func_08B48258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x570u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x550u}, {17u, 0x554u}, {18u, 0x558u}, {19u, 0x55Cu}, {20u, 0x560u}});
    const u32 record = frame.at(0x18u);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47AB8u);
    put(rt, frame.at(0x2Cu), first);
    ctx.gpr[4] = record;
    ctx.gpr[5] = second;
    ctx.gpr[6] = third;
    call_here(rt, ctx, 0x08B47AE8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B3FA98u);
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = record;
    const u32 method = word(rt, vtable + 0xB0u);
    call_here(rt, ctx, 0x08B47BC0u);
    const u32 range = ctx.gpr[2];
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47BB4u);
    const u32 pair = ctx.gpr[2];
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = range;
    ctx.gpr[7] = pair;
    call_here(rt, ctx, method);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47ACCu);
}
// 0x08B4BB74 (a0 = an output of 12 bytes, a1 = a 3-float vector): the vector's length comes from 0x08B4A720 (sqrt of its result). A length
// below 0x358637BE (about 1e-6) writes the output (1.0 at +0xC, zeros at +0 / +4 / +8). Otherwise the vector is scaled by 1 / length into the frame
// (0x08B4A5E8 on it, with the length as f12) and 0x08B4BB00 writes the output from it. f20 (the length) is kept across the calls.
void func_08B4BB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {52u, 0x20u}});
    call_args(rt, ctx, 0x08B4A720u, {vector});
    ctx.fpr[20] = std::sqrt(ctx.fpr[0]);
    ctx.fpr[0] = std::bit_cast<float>(0x358637BEu);
    ctx.gpr[4] = frame.at(0u);
    if (ctx.fpr[20] < ctx.fpr[0]) {
        ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
        put_float(rt, out + 0xCu, ctx.fpr[0]);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put(rt, out + 8u, 0u);
    } else {
        ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
        ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[20];
        ctx.fpr[0] = float_at(rt, vector + 8u);
        ctx.fpr[1] = float_at(rt, vector);
        ctx.fpr[2] = float_at(rt, vector + 4u);
        put_float(rt, frame.at(8u), ctx.fpr[0]);
        put_float(rt, frame.at(0u), ctx.fpr[1]);
        put_float(rt, frame.at(4u), ctx.fpr[2]);
        call_here(rt, ctx, 0x08B4A5E8u);
        ctx.fpr[12] = ctx.fpr[20];
        ctx.gpr[4] = out;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B4BB00u);
    }
}
// 0x08B61010 (a0 = an object, a1 = the byte address, a2 / a3 / t0 = three values): two lookups through 0x08B79794 (the second on the object's
// word +0x10), 0x08B7BBF4 on the first result, 0x08B7BC8C on a1..t0 and the byte address, then 0x08B35254 on the second lookup. The byte at the
// address is cleared when the last lookup gave zero. (The routine's own v0 is the one 0x08B35254 leaves.)
void func_08B61010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 object = ctx.gpr[4];
    const u32 byte_address = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 first = call_args(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 second = call_args(rt, ctx, 0x08B7BBF4u, {first});
    call_args(rt, ctx, 0x08B79794u, {0u, word(rt, object + 0x10u)});
    const u32 last = call_args(rt, ctx, 0x08B7BC8Cu, {byte_address, a2, a3, t0});
    call_args(rt, ctx, 0x08B79794u, {0u, second});
    call_args(rt, ctx, 0x08B35254u, {second});
    if (last == 0u) store8(byte_address, 0u);
}
// 0x08BC1E90 (a0 = an object): sets its vtable to 0x08CC5270. When its inner member at +4 is set, 0x08B93CD8 takes the string at +8
// into a local with 0x08BC1CB4 on the member (the local is the first argument's address), then the local's counted string is released
// (0x08B60804, and 0x08B93554 at zero or below, unless it is the static empty one 0x08D75298). Ends with vtable 0x08CC5288 and 0x08B64654.
void func_08BC1E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5270u; G[18] = frame.at(4u); G[16] = G[4]; G[6] = frame.at(1u); G[4] = G[18]; G[17] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); if (G[17] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B93CD8u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08BC1CB4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[2] = 0x08CC5288u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BE3BD0 (a1 = a list node, a2 = an amount): allocates a 0x1C-byte record (0x08B62344), copies the node's +0xC and +0x14 links into it
// with the amount at +0x18, moves the amount from the node's +0x18 to its +0x14, and links the record in as the node's new first entry
// (the node's list head at +0, and the record's owner at +0x10). v0 is the record, or 0 when the allocation failed.
void func_08BE3BD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 node = ctx.gpr[5];
    const u32 amount = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 record = call_args(rt, ctx, 0x08B62344u, {0x1Cu});
    if (record != 0u) {
        put(rt, record + 0x18u, amount);
        put(rt, record + 0x14u, word(rt, node + 0x14u));
        put(rt, record + 0xCu, word(rt, node + 0xCu));
        const u32 owner_link = word(rt, node + 0xCu);
        put(rt, node + 0x14u, word(rt, node + 0x14u) + amount);
        put(rt, node + 0x18u, word(rt, node + 0x18u) - amount);
        put(rt, record + 0x10u, node);
        if (owner_link != 0u) put(rt, owner_link + 0x10u, record);
        const u32 head = word(rt, node);
        put(rt, node + 0xCu, record);
        if (head == 0u) {
            put(rt, record, 0u);
        } else {
            put(rt, record + 4u, 0u);
            put(rt, record, head);
            put(rt, record + 8u, word(rt, head));
            const u32 head_next = word(rt, head);
            if (head_next != 0u) put(rt, head_next + 4u, record);
            put(rt, head, record);
        }
    }
    ctx.gpr[2] = record;
}
// 0x08C20F98 (a0 = an object, a1 = a source pointer): 0x08A6158C and 0x08A6159C on the source (the second also gets the object's word +8)
// give two results. 0x08A61BC0 takes the source (from a stack slot) and the text slot. The pointer that the first result addresses (its word)
// is used when not zero; else 0x08A5BB7C runs first on 0x08CB0284. The pointer's vtable slot +0xD0 is called with that pointer, the text slot,
// the object's word +8 and the second result, then 0x08A5B9EC releases the text.
void func_08C20F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[16] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[5] = word(rt, G[19] + 8u); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A6159Cu); G[4] = G[18]; G[5] = frame.at(0u); G[20] = G[2]; put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A61BC0u); G[4] = 0x08CB0284u; G[17] = word(rt, G[17]); if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[17]); G[6] = word(rt, G[19] + 8u); G[4] = G[17]; G[3] = word(rt, G[2] + 0xD0u); G[7] = G[20]; G[5] = G[18]; call_here(rt, ctx, G[3]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08C2268C (a0 = an object): sets its vtable to 0x08CD36C0, releases the counted strings at +0x1C and then +0x18 (release_string_data,
// with the frame's two scratch slots), and sets the vtable to 0x08CD3680, which v0 returns.
void func_08C2268C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    put(rt, object, 0x08CD36C0u);
    release_string_data(rt, ctx, word(rt, object + 0x1Cu), frame.at(1u));
    release_string_data(rt, ctx, word(rt, object + 0x18u), frame.at(0u));
    put(rt, object, 0x08CD3680u);
    ctx.gpr[2] = 0x08CD3680u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_209
} // namespace gt::game

#define HOT209(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_209::name, gt::ReturnKind::kind)
HOT209(0x0883A244u, func_0883A244, Word);
HOT209(0x08A261E0u, func_08A261E0, Word);
HOT209(0x08B87AB0u, func_08B87AB0, Word);
HOT209(0x08B8E6C0u, func_08B8E6C0, Word);
HOT209(0x08B9D090u, func_08B9D090, Word);
HOT209(0x08B9D2BCu, func_08B9D2BC, Word);
HOT209(0x08B9D4E8u, func_08B9D4E8, Word);
HOT209(0x08B9D714u, func_08B9D714, Word);
HOT209(0x08B9D958u, func_08B9D958, Word);
HOT209(0x08B9DB84u, func_08B9DB84, Word);
HOT209(0x08B9E47Cu, func_08B9E47C, Word);
HOT209(0x08B9E6A8u, func_08B9E6A8, Word);
HOT209(0x08BB964Cu, func_08BB964C, Word);
HOT209(0x08BB9860u, func_08BB9860, Word);
HOT209(0x08BC50ACu, func_08BC50AC, Word);
HOT209(0x08BC593Cu, func_08BC593C, Word);
HOT209(0x08BC5DA8u, func_08BC5DA8, Word);
HOT209(0x08BC6018u, func_08BC6018, Word);
HOT209(0x08843230u, func_08843230, Word);
HOT209(0x08844238u, func_08844238, Word);
HOT209(0x08845394u, func_08845394, Word);
HOT209(0x08846134u, func_08846134, Word);
HOT209(0x08848B00u, func_08848B00, Word);
HOT209(0x0884F37Cu, func_0884F37C, Word);
HOT209(0x08858C90u, func_08858C90, Word);
HOT209(0x08881248u, func_08881248, Word);
HOT209(0x08A1BF20u, func_08A1BF20, Word);
HOT209(0x08A25158u, func_08A25158, Word);
HOT209(0x08A2D9E8u, func_08A2D9E8, Word);
HOT209(0x08A3E5BCu, func_08A3E5BC, Word);
HOT209(0x08A26290u, func_08A26290, Word);
HOT209(0x08A263E8u, func_08A263E8, Word);
HOT209(0x08A26498u, func_08A26498, Word);
HOT209(0x08A26548u, func_08A26548, Word);
HOT209(0x08B93430u, func_08B93430, Word);
HOT209(0x08B9A4C4u, func_08B9A4C4, Word);
HOT209(0x08BA3AD4u, func_08BA3AD4, Word);
HOT209(0x08BA4830u, func_08BA4830, Word);
HOT209(0x08B87B60u, func_08B87B60, Word);
HOT209(0x08C01C34u, func_08C01C34, Word);
HOT209(0x08A2F29Cu, func_08A2F29C, Word);
HOT209(0x08A2F6A0u, func_08A2F6A0, Word);
// HOT209(0x08A3FB80u, func_08A3FB80, Word);  // no comparable synthetic case yet
HOT209(0x08A2F34Cu, func_08A2F34C, Word);
HOT209(0x08A2F750u, func_08A2F750, Word);
// HOT209(0x08A3FD58u, func_08A3FD58, Word);  // no comparable synthetic case yet
HOT209(0x0881A5B4u, func_0881A5B4, Word);
// HOT209(0x0885FCA4u, func_0885FCA4, Word);  // no comparable synthetic case yet
// HOT209(0x0886E648u, func_0886E648, Word);  // no comparable synthetic case yet
HOT209(0x08871614u, func_08871614, Word);
HOT209(0x08878248u, func_08878248, Word);
HOT209(0x088787F4u, func_088787F4, Word);
HOT209(0x08879670u, func_08879670, Word);
HOT209(0x0887FBE0u, func_0887FBE0, Word);
// HOT209(0x0888CAFCu, func_0888CAFC, DoubleWord);  // no comparable synthetic case yet
HOT209(0x08891B40u, func_08891B40, Word);
HOT209(0x088A1004u, func_088A1004, Word);
// HOT209(0x088B3D38u, func_088B3D38, Word);  // no comparable synthetic case yet
HOT209(0x088D1034u, func_088D1034, Word);
// HOT209(0x088EC56Cu, func_088EC56C, Word);  // no comparable synthetic case yet
HOT209(0x089116D0u, func_089116D0, Word);
HOT209(0x08928D74u, func_08928D74, Word);
// HOT209(0x0893A4ACu, func_0893A4AC, Word);  // no comparable synthetic case yet
// HOT209(0x0896BABCu, func_0896BABC, Word);  // no comparable synthetic case yet
HOT209(0x0898D910u, func_0898D910, Word);
HOT209(0x089A33F0u, func_089A33F0, Word);
HOT209(0x08A29BECu, func_08A29BEC, Word);
HOT209(0x08A32174u, func_08A32174, Word);
HOT209(0x08A38C1Cu, func_08A38C1C, Float);
HOT209(0x08A3A5BCu, func_08A3A5BC, Word);
// HOT209(0x08A411A8u, func_08A411A8, Word);  // no comparable synthetic case yet
HOT209(0x08A56DDCu, func_08A56DDC, Word);
// HOT209(0x08A5E7BCu, func_08A5E7BC, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E86Cu, func_08A5E86C, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E9CCu, func_08A5E9CC, Word);  // no comparable synthetic case yet
HOT209(0x08A6FC50u, func_08A6FC50, Word);
// HOT209(0x08A83960u, func_08A83960, Word);  // no comparable synthetic case yet
// HOT209(0x08A83A10u, func_08A83A10, Word);  // no comparable synthetic case yet
// HOT209(0x08A83B70u, func_08A83B70, Word);  // no comparable synthetic case yet
// HOT209(0x08A840F4u, func_08A840F4, Word);  // no comparable synthetic case yet
HOT209(0x08ABA264u, func_08ABA264, Word);
HOT209(0x08AC223Cu, func_08AC223C, Word);
// HOT209(0x08AC7548u, func_08AC7548, Word);  // no comparable synthetic case yet
HOT209(0x08AC76E8u, func_08AC76E8, Word);
HOT209(0x08AD6950u, func_08AD6950, Word);
HOT209(0x08AE21E8u, func_08AE21E8, Word);
HOT209(0x08AE942Cu, func_08AE942C, Word);
HOT209(0x08B057F0u, func_08B057F0, Word);
HOT209(0x08B0AC14u, func_08B0AC14, Word);
HOT209(0x08B0F840u, func_08B0F840, Word);
HOT209(0x08B272D4u, func_08B272D4, Word);
HOT209(0x08B2BDB8u, func_08B2BDB8, Word);
HOT209(0x08B40FD4u, func_08B40FD4, Word);
// HOT209(0x08B471FCu, func_08B471FC, Word);  // no comparable synthetic case yet
HOT209(0x08B48258u, func_08B48258, Word);
HOT209(0x08B4BB74u, func_08B4BB74, Word);
HOT209(0x08B61010u, func_08B61010, Word);
HOT209(0x08BC1E90u, func_08BC1E90, Word);
HOT209(0x08BE3BD0u, func_08BE3BD0, Word);
// HOT209(0x08C20F98u, func_08C20F98, Word);  // no comparable synthetic case yet
HOT209(0x08C2268Cu, func_08C2268C, Word);
