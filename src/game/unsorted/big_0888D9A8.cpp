// 0x0888D9A8 (a0 = self, a1 = argument, a2 = request): updates one request entry of the object's three tables
// (168-byte entries at +0x34->+0xD78 with their ids at +0x1018, 432-byte counters at +0x1560). Written from tools.disasm
// as structured C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888D9A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set the way the original sets them before its `jal`: a callee that reads a
// register the call does not pass sees what an earlier, different call left there (batches 93/96).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
             std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The same, keeping v0 and v1 (a 64-bit answer split over the pair: the caller reads v1 too).
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 signed_byte(u32 value) { return static_cast<u32>(static_cast<std::int8_t>(static_cast<std::uint8_t>(value))); }
u32 signed_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(static_cast<std::uint16_t>(value))); }
s32 sext8(u32 value) { return static_cast<std::int8_t>(static_cast<std::uint8_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------
// 0x0888D9A8 (a0 = self, a1 = argument, a2 = request). One request entry of the object's three tables (168-byte
// entries at +0x34->+0xD78, their ids at +0x1018, 432-byte counters at +0x1560): the entry's state is copied out to
// a stack block at sp+0x10, patched from the request, run through the id lookups, and copied back. sp+0..sp+8 is a
// three-word argument block handed to 0x088D2774 / 0x088D26B4 / 0x0888B24C. `fresh` is the request's byte at +5.
void update_request_entry(Runtime &rt, AllegrexContext &ctx, u32 self, u32 argument, u32 request, u32 base) {
    const u32 buffer = base + 0x10u;
    const u32 table = word(rt, self + 0x34u);
    const u32 index = signed_half(half_at(rt, request));  // s2: `lh`
    // 0x0888D9F4: the entry's state comes into the stack block.
    call_set(rt, ctx, 0x0888A878u, {buffer, table + static_cast<u32>(static_cast<s32>(index) * 168) + 0xD78u});
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one and the request count byte.
    const u32 byte4 = signed_byte(byte_at(rt, request + 4u));  // `lb`
    const s32 byte5 = sext8(byte_at(rt, request + 5u));        // `lb`
    const u32 fresh = byte5 != 0 ? 1u : 0u;                    // s4: `sltu s4, zero, v0`
    const u32 old_count = byte_at(rt, buffer + 0x13u);          // a0: `lbu`
    u32 counter_byte = (byte4 + 1u) & 0xFFu;                    // v1
    if (fresh != 0u) counter_byte = 0u;                         // `movn v1, zero, s4`
    put8(rt, buffer + 0x11u, 1u);
    put8(rt, buffer + 0x13u, counter_byte);
    put_half(rt, buffer + 0x14u, half_at(rt, request + 2u));
    put8(rt, buffer + 0x12u, fresh);
    // 0x0888DA54: a new request carries its own 64-bit pair (the halfword's sign as the high word), an old one keeps
    // the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = word(rt, request + 8u);
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = word(rt, buffer + 0x20u);
        pair_high = word(rt, buffer + 0x24u);
    }
    put(rt, buffer + 0x20u, pair_low);
    put(rt, buffer + 0x24u, pair_high);
    // 0x0888DA90: `count` words from the request's +0x10 and `count` sign-extended halfwords from its +0x50.
    const u32 count = old_count + 1u;
    for (u32 i = 0u; i < count; ++i) {
        put(rt, buffer + 0x28u + i * 4u, word(rt, request + 0x10u + i * 4u));
        put(rt, buffer + 0x68u + i * 4u, signed_half(half_at(rt, request + 0x50u + i * 2u)));
    }
    // 0x0888DAB4: the entry's id object, then the request's word at +0x70.
    const u32 moved = call_set(rt, ctx, 0x088DA788u, {word(rt, self + 4u), index});  // s3
    const u32 holder = word(rt, self + 4u);
    u32 request_word = word(rt, request + 0x70u);
    if (fresh != 0u) {
        // 0x0888DAE8: the stored pair decides whether the request is written back (the table's byte at +0x1C35
        // flips the sense of the comparison).
        const u32 entry = table + static_cast<u32>(static_cast<s32>(index) * 168) + 0x1018u;
        // An entry whose byte at +0x11 is clear is always overwritten (`beqz v0, 0x0888DB30`); a set one is overwritten
        // unless its stored pair equals the request's, or the table's sense byte (+0x1C35) matches the pair order.
        bool replace = true;
        if (byte_at(rt, entry + 0x11u) != 0u) {
            const u32 stored_low = word(rt, entry + 0x20u);
            const u32 stored_high = word(rt, entry + 0x24u);
            const u32 sense = byte_at(rt, table + 0x1C35u);
            if (stored_low == pair_low && stored_high == pair_high) {
                replace = false;
            } else {
                bool lower;  // a1
                if (pair_high < stored_high) lower = true;
                else if (pair_high != stored_high) lower = false;
                else lower = pair_low < stored_low;
                replace = sense != (lower ? 1u : 0u);
            }
        }
        if (replace) {
            call_set(rt, ctx, 0x0888A878u, {entry, buffer});
            call_set(rt, ctx, 0x0888AF70u, {word(rt, self + 0x34u), buffer});
        }
        request_word = word(rt, request + 0x70u);  // read again after the write-back, as the original does
        // 0x0888DB48: the argument block, then the moved entry's update (its +0x38 takes the first answer).
        put(rt, base, index);
        put(rt, base + 4u, request_word);
        put(rt, base + 8u, signed_half(half_at(rt, request + 2u)) + 1u);
        put(rt, moved + 0x38u, call_set(rt, ctx, 0x088D2774u, {word(rt, holder + 0x618u), base, holder}));
        call_set(rt, ctx, 0x088D0934u, {moved, byte4, request_word});
        call_set(rt, ctx, 0x088D097Cu, {moved, word(rt, request + 8u)});
        put(rt, moved + 0x194u, request_word);
        put(rt, moved + 0x70u, request_word);
        // 0x0888DBB4: the counter by index, wrapped to a halfword; `(wrapped - 1) % 100` picks the slot at +0x1C of
        // the 432-byte record (the remainder keeps the sign of the dividend).
        const u32 record = table + static_cast<u32>(static_cast<s32>(index) * 432) + 0x1560u;
        const u32 wrapped = signed_half(half_at(rt, record + 2u) + half_at(rt, request + 2u));
        put_half(rt, record + 4u, wrapped);
        const s32 slot = static_cast<s32>(wrapped) - 1;
        put(rt, record + 0x1Cu + static_cast<u32>(slot % 100) * 4u, pair_low);
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        put(rt, base, index);
        put(rt, base + 4u, request_word);
        put(rt, base + 8u, signed_half(half_at(rt, request + 2u)));
        put(rt, moved + 0x38u, call_set(rt, ctx, 0x088D26B4u, {word(rt, holder + 0x618u), base, byte4}));
        call_set(rt, ctx, 0x088D0934u, {moved, byte4, request_word});
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last step.
    call_set(rt, ctx, 0x0888A878u, {table + static_cast<u32>(static_cast<s32>(index) * 168) + 0xD78u, buffer});
    call_set(rt, ctx, 0x0888AD94u, {table, index, buffer});
    if (call_set(rt, ctx, 0x088D62FCu, {argument}) != 0u) return;
    if (call_set(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), index}) != 1u) return;
    const u32 first = call_pair(rt, ctx, 0x0888CAFCu, {self, index, fresh, 1u});
    const u32 second = ctx.gpr[3];  // v1 of that call, tested at 0x0888DD20
    put(rt, base, first);
    put(rt, base + 4u, second);
    put(rt, buffer + 0xB0u, first);
    put(rt, buffer + 0xB4u, second);
    u32 selected;
    if (fresh != 0u) {
        selected = word(rt, word(rt, holder + 0x618u) + 0x20Cu);
    } else {
        // 0x0888DCE8: the compiler reaches the slot as `base + 12 * slot - 12`, then loads at +0xC.
        const u32 slot_index = word(rt, moved + 0x2Cu);
        selected = word(rt, word(rt, holder + 0x618u) + slot_index * 12u);
    }
    if (call_set(rt, ctx, 0x08918438u, {word(rt, self + 8u), selected, 0u}) == 0u) return;
    if (second != 0u) return;
    call_set(rt, ctx, 0x0888B24Cu, {self, 0u, 0u, base});
}

// 0x0888DD40: v0 = the request's byte at +5 (sign-extended `lb`); when it is set, 0x088936DC(self->+0x18) answers and
// becomes v0 instead. Every exit of the body above lands here.
void finish_request(Runtime &rt, AllegrexContext &ctx, u32 self, u32 request) {
    const u32 flag = signed_byte(byte_at(rt, request + 5u));
    ctx.gpr[2] = flag;
    if (flag != 0u) ctx.gpr[2] = call_set(rt, ctx, 0x088936DCu, {word(rt, self + 0x18u)});
}

void func_0888D9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];      // s1
    const u32 argument = ctx.gpr[5];  // fp
    const u32 request = ctx.gpr[6];   // s0
    GuestFrame frame(ctx, 0x100u);
    const u32 table = word(rt, self + 0x34u);
    if (table != 0u && byte_at(rt, table + 0x1C34u) != 0u)
        update_request_entry(rt, ctx, self, argument, request, frame.at(0u));
    finish_request(rt, ctx, self, request);
}

} // namespace
} // namespace big_0888D9A8
} // namespace gt::game

GT_DECOMP(0x0888D9A8u, gt::game::big_0888D9A8::func_0888D9A8, gt::ReturnKind::Word);
