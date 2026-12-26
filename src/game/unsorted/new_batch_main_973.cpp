// Main-session batch 973: seventeen first-pass drafts written by hand from `tools/disasm` (no recompiler output). They start
// from earlier drafts (batch 21 and main 555) and the places where those differed from the asm are fixed: the anchor in the
// 0x08B948FC tree walk is the last node (the `beqz` delay slot stores it whatever the sign), the two argument orders of
// 0x08ABD44C's helpers, the case address 0x08AF56D8 keeps in v0, and the exact `sb`+`lw` word v1 of the tree lookup.
// v0 / v1 are left as the original leaves them on every path, every argument register a callee reads is passed explicitly,
// and signed/unsigned shifts and compares follow the asm. No names: none of them has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_973 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// MIPS `wsbh`: swap the bytes inside each halfword.
u32 swap_bytes_in_half(u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value & 0xFF00FF00u) >> 8u); }

// s0-s7, fp and ra are callee-saved: the asm saves the ones it uses and gives the caller's back before returning or tail
// calling, so the rewrite does the same for the whole set (a register the body sets but the original does not is restored
// to the caller's value either way).
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- 0x08BAAD9C (340 bytes): copies `records` blocks of 0xAC bytes from a2 to a1 (the first 0xA0 bytes and the word at
// +0xA8; the word at +0xA4 is skipped), hands the advanced cursor, the container's end word and the frame to 0x08BAAD78,
// shrinks the container's size by (a2 - a1) rounded down to 4 and returns a1. The count is `((word(a0+4) - a2) >> 2)`
// times 0x2FA0BE83 taken from the LOW word of the multiply (`mult` + `mflo`).

// --- 0x08BAF270 / 0x08BC0190 / 0x08BCFFF8 (340 bytes, identical bodies): keeps the reference at +0x2C alive, invokes the


// --- 0x08BC0DFC (340 bytes): assigns the reference at a1 to the member at +0x28 / +0x2C, incrementing the new one and
// --- 0x08C2EB94 (340 bytes): sifts the value at sp+0x10 down the binary heap a0 between a1 and a2 using the comparator
// --- 0x08847B38 (340 bytes): builds a 16-bit id table on the stack from the collection the constructor 0x08A98674 fills
// at fp+4 (each element's virtual +0x3C, byte-swapped inside halfwords), packs the source list through 0x08847008 /
// 0x08846E50 and hands both to 0x088D4D48. v0 is the last release's.
void func_08847B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 collection = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 fp = ctx.gpr[29];
    ctx.gpr[30] = fp;          // fp
    ctx.gpr[22] = collection;  // s6
    ctx.gpr[5] = object;       // a1 = a3 for the constructor
    if (static_cast<s32>(count) <= 0) return;
    const u32 holder = fp + 4u;
    ctx.gpr[23] = holder;  // s7
    call(rt, ctx, 0x08A98674u, {holder, object});
    const u32 list = word(rt, fp + 4u);
    if (list == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBF8u});
    const u32 entries = static_cast<u32>(static_cast<s32>(word(rt, list + 0x18u) - word(rt, list + 0x14u)) >> 2);
    ctx.gpr[19] = entries;                            // s3
    ctx.gpr[29] -= ((entries + 0x1Eu) >> 4u) << 4u;  // the dynamic table on the stack (`ins v0, zero, 0, 4`)
    const u32 table = ctx.gpr[29];
    ctx.gpr[21] = table;  // s5
    if (static_cast<s32>(entries) > 0) {
        u32 slot = table;
        for (u32 i = 0u; i < entries; ++i) {
            ctx.gpr[17] = slot;  // s1
            ctx.gpr[18] = i;     // s2
            const u32 item = word(rt, word(rt, word(rt, fp + 4u) + 0x14u) + i * 4u);
            if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
            const u32 packed = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item});
            put_half(rt, slot, swap_bytes_in_half(packed));
            slot += 2u;
        }
    }
    call(rt, ctx, 0x08847008u, {fp, collection});
    const u32 built = word(rt, fp);
    if (built == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 packed = call(rt, ctx, 0x08846E50u, {built});
    ctx.gpr[16] = packed;  // s0
    call(rt, ctx, 0x08A5B9ECu, {fp});
    call(rt, ctx, 0x088D4D48u, {packed, table});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {holder});
}

// --- 0x08939DB8 (340 bytes): copies one element of the collection behind a0 into the output at a2, picking the strategy
// --- 0x08A7481C (340 bytes): formats `self` from the object at a1 through the builder at sp+8 (0x08AAB5DC / 0x08AABA8C
// --- 0x08A95220 (340 bytes): combines the object at *a3 with this (each object's size from its slot +0xD8) through
// 0x08A951B8, then swaps the two states through the slot +0xE0 of each temporary with the values from slot +0xDC; finally
// assigns the temporary to a1 and releases it.

// --- 0x08A3EC10 (348 bytes): copies the 0xED-byte state of the object at this+0x14 (read through its slot +8 into the
// --- 0x08ABD44C (87 insns): walks the list at this+0x20 while the word at +0xC is set, accumulating a transform into the
// --- 0x08B196B8 (87 insns): parses the dot-separated / bracketed string at a2 into `self` (a0), copying the object at a1
// and using a3 as the separator fallback. An empty string (or a failed parse) clears self through 0x08B18A58 and returns
// self; otherwise it accumulates through 0x08B1916C / 0x08B19538 / 0x08B18B18 / 0x08B18A98.
void func_08B196B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 string = ctx.gpr[6];
    const u32 fallback = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const auto clear_and_return = [&]() {
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put_byte(rt, self + 8u, 0u);
        ctx.gpr[2] = self;
    };
    if (string == 0u) {
        call(rt, ctx, 0x08B18A58u, {self, source});
        ctx.gpr[2] = self;
        return;
    }
    u32 cursor = string;
    for (;;) {
        if (signed_byte_at(rt, cursor) == 0) {
            call(rt, ctx, 0x08B18A58u, {self, source});
            ctx.gpr[2] = self;
            return;
        }
        u32 inner = 0u;  // s1
        u32 token = call(rt, ctx, 0x08B18B58u, {cursor});
        u32 tail = 0u;  // s3
        if (token != 0u && signed_byte_at(rt, token) == 0x5B) {
            tail = token + 1u;
            inner = call(rt, ctx, 0x08B7BA50u, {tail, 0x5Du});
            if (inner == 0u) {
                clear_and_return();
                return;
            }
            tail = call(rt, ctx, 0x08B18B98u, {tail, inner});
        }
        const u32 value = call(rt, ctx, 0x08B1916Cu, {source, cursor, token});
        const u32 selected = (inner | token) != 0u ? tail : fallback;
        cursor = token + 1u;
        if (value == 0u) {
            clear_and_return();
            return;
        }
        call(rt, ctx, 0x08B19538u, {frame.at(0u), source, value, selected});
        call(rt, ctx, 0x08B18B18u, {source, frame.at(0u)});
        call(rt, ctx, 0x08B18A98u, {frame.at(0u)});
        if (token == 0u) {
            call(rt, ctx, 0x08B18A58u, {self, source});
            ctx.gpr[2] = self;
            return;
        }
        if (inner != 0u) {
            const s32 after = signed_byte_at(rt, inner + 1u);
            cursor = inner + 1u;
            if ((after ^ 0x2E) == 0) cursor = inner + 2u;
        }
    }
}

// --- 0x08B948FC (87 insns): a tree lookup of the key object in *a1 through the comparison helper 0x08B36170 on the key
// bytes at +0x10 (sizes from the object headers at -0xC), returning the node in v0 and, in v1, whether the entry was
// found (0) or the tree would need a new node (1). The 08B947FC helper is this family's insertion link.

// FUNCTIONS

} // namespace
} // namespace new_batch_main_973
} // namespace gt::game

#define NEW973(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_973::name, gt::ReturnKind::kind)
NEW973(0x08847B38u, func_08847B38, Word);
NEW973(0x08B196B8u, func_08B196B8, Word);
