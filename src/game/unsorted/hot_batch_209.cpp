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
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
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

// Walks the children of a node (child pointers at +4, a list of extra words at +8, ended by a zero) and calls itself on
// each with the same wanted node and its extra word added; on the wanted node it calls the object's vtable slot +0xC
// instead and adds the extra to v0. Four instances of one template: they differ only in the function they call back.
void find_in_tree(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 itself) {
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
                call_args(rt, ctx, itself, {self, child, wanted, word(rt, extra_slot) + extra});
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
void func_08A3FB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F684u); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA84u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills two slots (0x08A3F76C at frame+0, 0x08A3F8E8 at frame+4), builds the first one's member through 0x08B21C64 and
// 0x08B21858 into the second (each guarded by 0x08CADA50 / 0x08CADA70 when empty), copies the second slot into a0 unless a0 is
// that slot (0x08A5BAD8), and releases both slots (0x08A5B9EC).
void func_08A3FD58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F76Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA50u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Polls the sub-object at +0x5AC of the object's object for up to 450 rounds (0x088D6B38; nonzero ends it with 1). Between rounds
// 0x08B1A844 and 0x088D4C9C gate a 100000-unit wait (0x08B2E2B8) that the byte at +0x5BC of the sub-object can skip. Returns 0 otherwise.
void func_0885FCA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = word(rt, G[2] + 0x5ACu); G[4] = G[18]; call_here(rt, ctx, 0x088D6AD0u); G[4] = G[18]; for (;;) { G[17] += 1u; call_here(rt, ctx, 0x088D6B38u); if (G[2] != 0u) { G[2] = 1u; break; } call_here(rt, ctx, 0x08B1A844u); if (G[2] != 0u) { G[2] = 0u; break; } G[2] = word(rt, G[16]); G[4] = word(rt, G[2] + 0x5ACu); G[4] += 4u; call_here(rt, ctx, 0x088D4C9Cu); G[4] = 0x186A0u; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x5ACu); G[5] = load8(G[3] + 0x5BCu); if (G[5] == 0u) { G[2] = 0u; break; } } call_here(rt, ctx, 0x08B2E2B8u); G[2] = 0x1C2u; G[4] = G[18]; if (G[17] == G[2]) { G[2] = 0u; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Sets the object's vtable (0x08CBF770), runs 0x0886A8B8 for indices 0-2 and 0x0886AA0C for 2, 5 and 6, then calls the virtual of
// the object at +0x74 (its member at +0x70 as a1) and clears both; returns through 0x0886A858 on a0 = the object.
void func_0886E648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF770u; G[18] = 3u; G[17] = G[4]; G[16] = 0u; put(rt, G[4], G[2]); G[5] = G[16]; do { G[4] = G[17]; G[16] += 1u; G[6] = 0u; call_here(rt, ctx, 0x0886A8B8u); G[5] = G[16]; } while (G[16] != G[18]); G[5] = 2u; G[4] = G[17]; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[17]; G[5] = 5u; call_here(rt, ctx, 0x0886AA0Cu); G[16] = G[17] + 0x70u; G[4] = G[17]; G[5] = 6u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[17] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[17] + 0x70u, 0u); } G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0886A858u); }
// Compares an entry of the state at holder+0x618 with the record from 0x088DA788: for a2 = 1 the state's slots +0x210 / +0x214 against
// the record's +0x70; otherwise the record's index (+0x30) picks a 12-byte entry and a word at +0x100 + 4 * index. a3 picks the order.
// Returns the first difference in v0 and the second (also a3) in v1.
void func_0888CAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[7] & 0xFFu; G[16] = G[6] & 0xFFu; G[2] = word(rt, G[4] + 4u); G[4] = G[2]; G[17] = word(rt, G[2] + 0x618u); call_here(rt, ctx, 0x088DA788u); G[5] = G[2]; G[2] = 1u; if (G[16] == G[2]) { G[9] = word(rt, G[17] + 0x214u); G[3] = word(rt, G[17] + 0x210u); G[4] = word(rt, G[5] + 0x70u); } else { G[2] = word(rt, G[5] + 0x30u); G[3] = G[2] << 4; G[2] <<= 2; G[3] -= G[2]; G[3] = G[17] + G[3]; G[2] += G[5]; G[9] = word(rt, G[3] + 0x14u); G[4] = word(rt, G[2] + 0x100u); G[3] = word(rt, G[3] + 0x10u); } G[8] = G[4] - G[3]; if (G[18] != 0u) { G[2] = word(rt, G[5] + 0x14u); G[8] = G[3] - G[4]; G[2] -= G[9]; } else { G[2] = word(rt, G[5] + 0x14u); G[2] = G[9] - G[2]; } G[7] = G[2]; G[3] = G[7]; G[2] = G[8]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Stores the record's word at +4 in frame+0 and calls 0x08BB15E4(a1, frame+0). Then, for each of the record's +4 words, 0x08BB1610 with
// a1 = the word at +0 plus the index; then 0x088BA424 on the +8 block (size (+0xC + 0x1F) / 32 * 4), 0x08BB1610 at +0x12 and 0x08BB163C
// at +0x13 on its result.
void func_088B3D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08BB15E4u); G[3] = word(rt, G[16] + 4u); if (G[3] != 0u) { G[17] = 0u; G[5] = word(rt, G[16]); for (;;) { G[4] = G[18]; G[5] += G[17]; call_here(rt, ctx, 0x08BB1610u); G[3] = word(rt, G[16] + 4u); G[17] += 1u; G[3] = G[17] < G[3] ? 1u : 0u; if (G[3] == 0u) break; G[5] = word(rt, G[16]); } } G[6] = word(rt, G[16] + 0xCu); G[5] = word(rt, G[16] + 8u); G[4] = G[18]; G[6] += 0x1Fu; G[6] >>= 5; G[6] <<= 2; call_here(rt, ctx, 0x088BA424u); G[4] = G[18]; G[5] = G[16] + 0x12u; call_here(rt, ctx, 0x08BB1610u); G[4] = G[2]; G[5] = G[16] + 0x13u; call_here(rt, ctx, 0x08BB163Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls the virtual at +0x74 of the object at +0x538 (its a0), then, when the object's +0xB4 is set, 0x088EDD5C on a 0x1C-byte record
// built on the frame; the object at +0x538 then calls its virtual at +0xA0 and, when that answers nonzero, 0x088EE154 runs on a1.
void func_088EC56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[2] = word(rt, G[6] + 0x538u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x74u); G[16] = G[6]; call_here(rt, ctx, G[2]); G[7] = G[2]; G[5] = G[2]; G[2] = word(rt, G[16] + 0xB4u); G[4] = G[16]; G[6] = frame.at(0u); if (G[2] != 0u) { G[3] = word(rt, G[16] + 0xC0u); G[2] = 1u; put(rt, frame.at(0u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), 0u); G[3] = word(rt, G[7] + 0x10u); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x14u), 0u); store8(frame.at(0x18u), 0u); call_here(rt, ctx, 0x088EDD5Cu); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) call_here(rt, ctx, 0x088EE154u); } } G[16] = s0; G[17] = s1; }
// Runs 0x08939F4C on the object, then records the chain of 0x0893A210 / 0x0893A0D0 / 0x0893A3A4 / 0x0893A104 / 0x0893A3DC on it
// (storing a2, a3 and 1 in the results), then 0x08B79A88 on the last result with a1 = a3 and the word at +4; tail-calls 0x08939F54.
void func_0893A4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[20] = G[7]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08939F4Cu); G[4] = G[16]; call_here(rt, ctx, 0x0893A210u); G[5] = G[2]; G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x0893A0D0u); put(rt, G[2], G[18]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A3A4u); put(rt, G[2], G[19]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A104u); G[3] = 1u; G[5] = G[17]; G[4] = G[16]; put(rt, G[2], G[3]); call_here(rt, ctx, 0x0893A3DCu); G[4] = G[2]; G[6] = word(rt, G[16] + 4u); G[5] = G[20]; call_here(rt, ctx, 0x08B79A88u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08939F54u); }
// Sets the object's two vtables (0x08CB92F8 at +0, 0x08CB9530 at +0x38), runs 0x08965B78 on the word at +0x80 and 0x08968F98 on the
// word at +0xD0, releases the chain at +0xCC (0x08B60804, and 0x08B8542C when that is not positive) unless it is the empty representation
// 0x08D74FD0, then runs 0x08A5B9EC, 0x089B8884 and 0x089BBAC8 on the object's members and 0x08A5BC54 on the object (0xF0, 4).
void func_0896BABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB92F8u; G[3] = 0x08CB9530u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x80u); put(rt, G[16], G[2]); put(rt, G[16] + 0x38u, G[3]); call_here(rt, ctx, 0x08965B78u); G[4] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, 0x08968F98u); G[3] = word(rt, G[16] + 0xCCu); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0xA0u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x84u; call_here(rt, ctx, 0x089B8884u); G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); G[4] = G[16]; G[5] = 0xF0u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
// 0x08A411A8 (a0 = a list, a1 = a slot holding an object, a2 = a value): the object's method at +0x3C answers an index. When the index is
// not below zero and is below the list's count ((word +0x18 - word +0x14) / 4), the element at the index goes with the value to 0x08A40E90;
// when that element is not the frame slot, 0x08A5BAD8 takes the slot's word too; 0x08A5B9EC then releases the slot. Otherwise v0 is the list's
// first word (index not below zero) or the index, and v1 is zero. Zero object: 0x08A5BB7C with 0x08CADB98 first.
void func_08A411A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[16] = word(rt, G[5]); G[4] = 0x08CADB98u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[3] = G[17] + 0x14u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[3] + 4u); G[4] = G[5] << 2; G[16] = G[2] + G[4]; G[3] -= G[2]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 2); G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[18]; if (G[3] != 0u) { call_here(rt, ctx, 0x08A40E90u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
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
// 0x08AC7548 (a0 = an object, a1 and a2 = two values): 0x08B344E0 runs on the object first; 0x08C7AB40 then takes the object's word +0x2C with
// the two values and two zeroed frame words (a3 = frame, t0 = frame + 4), and its signed answer r sets the object's bytes +0x28 / +0x29 and the
// word at a2 as follows: r < 0 and r - (-0x80630023) < 2 (unsigned): count 1 and *a2 = 0; r < 0 otherwise: count 2 and byte +0x28 = 1; r >= 0:
// byte +0x29 = (frame word != 0) and count 0. 0x08B3457C runs last on the object; v0 is the count.
void func_08AC7548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[18] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 0x2Cu); G[5] = G[16]; G[6] = G[18]; G[7] = frame.at(0u); G[8] = frame.at(4u); put(rt, frame.at(0u), 0u); G[16] = 0u; put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08C7AB40u); G[3] = 0x7F9CFFDDu; G[3] = G[2] + G[3]; G[3] = G[3] < 2u ? 1u : 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, frame.at(0u)); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x29u, G[2]); } else { G[16] = 1u; if (G[3] == 0u) { G[2] = 1u; G[16] = 2u; store8(G[17] + 0x28u, G[2]); } else put(rt, G[18], 0u); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B471FC (a0 = an object, a1 = a pointer to a pointer, a2 = a flag byte): 0x08B3FA98 on a record in the frame, then 0x08B3F8A0 for
// the object's +0x8D value; 0x08C7AE50 takes the record and both results. When that is not negative and the flag is zero, the object's
// vtable slot +0xB0 is called on the object (a1 = the record, a2 = the value, a3 = the frame word +4). v0 is 0x08C7AE50's result.
void func_08B471FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x40u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[16] = G[5]; G[20] = G[6] & 0xFFu; call_here(rt, ctx, 0x08B3FA98u); G[4] = G[19]; G[17] = word(rt, G[16]); G[2] = 0x2400u; put(rt, frame.at(4u), G[2]); G[16] = G[18] + 0x8Du; call_here(rt, ctx, 0x08B3F8A0u); G[5] = G[2]; G[4] = G[17]; G[6] = frame.at(0u); G[7] = G[16]; G[8] = frame.at(4u); G[9] = 0u; G[10] = 1u; call_here(rt, ctx, 0x08C7AE50u); G[4] = G[18]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = G[19]; G[6] = G[16]; if (G[20] == 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0xB0u); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, G[2]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08C20F98 (a0 = an object, a1 = a source pointer): 0x08A6158C and 0x08A6159C on the source (the second also gets the object's word +8)
// give two results. 0x08A61BC0 takes the source (from a stack slot) and the text slot. The pointer that the first result addresses (its word)
// is used when not zero; else 0x08A5BB7C runs first on 0x08CB0284. The pointer's vtable slot +0xD0 is called with that pointer, the text slot,
// the object's word +8 and the second result, then 0x08A5B9EC releases the text.
void func_08C20F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[16] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[5] = word(rt, G[19] + 8u); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A6159Cu); G[4] = G[18]; G[5] = frame.at(0u); G[20] = G[2]; put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A61BC0u); G[4] = 0x08CB0284u; G[17] = word(rt, G[17]); if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[17]); G[6] = word(rt, G[19] + 8u); G[4] = G[17]; G[3] = word(rt, G[2] + 0xD0u); G[7] = G[20]; G[5] = G[18]; call_here(rt, ctx, G[3]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_209
} // namespace gt::game

#define HOT209(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_209::name, gt::ReturnKind::kind)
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
// HOT209(0x08A3FB80u, func_08A3FB80, Word);  // no comparable synthetic case yet
// HOT209(0x08A3FD58u, func_08A3FD58, Word);  // no comparable synthetic case yet
// HOT209(0x0885FCA4u, func_0885FCA4, Word);  // no comparable synthetic case yet
// HOT209(0x0886E648u, func_0886E648, Word);  // no comparable synthetic case yet
// HOT209(0x0888CAFCu, func_0888CAFC, DoubleWord);  // no comparable synthetic case yet
// HOT209(0x088B3D38u, func_088B3D38, Word);  // no comparable synthetic case yet
// HOT209(0x088EC56Cu, func_088EC56C, Word);  // no comparable synthetic case yet
// HOT209(0x0893A4ACu, func_0893A4AC, Word);  // no comparable synthetic case yet
// HOT209(0x0896BABCu, func_0896BABC, Word);  // no comparable synthetic case yet
// HOT209(0x08A411A8u, func_08A411A8, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E7BCu, func_08A5E7BC, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E86Cu, func_08A5E86C, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E9CCu, func_08A5E9CC, Word);  // no comparable synthetic case yet
// HOT209(0x08A83960u, func_08A83960, Word);  // no comparable synthetic case yet
// HOT209(0x08A83A10u, func_08A83A10, Word);  // no comparable synthetic case yet
// HOT209(0x08A83B70u, func_08A83B70, Word);  // no comparable synthetic case yet
// HOT209(0x08A840F4u, func_08A840F4, Word);  // no comparable synthetic case yet
// HOT209(0x08AC7548u, func_08AC7548, Word);  // no comparable synthetic case yet
// HOT209(0x08B471FCu, func_08B471FC, Word);  // no comparable synthetic case yet
// HOT209(0x08C20F98u, func_08C20F98, Word);  // no comparable synthetic case yet
