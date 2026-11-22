// New batch (main-session) 548: 13 hand-written functions from `tools/disasm`, structured C (named locals, no statement
// per instruction). Delay slots are read as "before the branch / call"; the callee-saved registers the original keeps
// values in are set where the asm sets them and put back at the end, the frame matches the original's `addiu sp, sp, -N`,
// and v0 ends as the asm leaves it on every exit path (including the ones that keep the caller's v0). No names: none of
// these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_548 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 reach the next statement like the original's registers do: a callee that writes no v0
// hands the previous one on to the code after it.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 bswap(u32 value) { return __builtin_bswap32(value); }
// The asm's `wsbh`: a byte swap inside each halfword.
u32 half_swap(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value & 0xFF00FF00u) >> 8); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_gpr_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_gpr_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_gpr_[8];
    u32 saved_fp_;
};

// 0x08850264 (a0 = a tag, a1 = the caller's): a local pair (0x088547C4 / 0x08854678, released) leads through
// 0x088A5D0C to a 0x38-byte block from 0x08B2B5E0 whose 0x38 bytes from +0x258 are copied to its start, then it is
// registered in a global list with 0x08A52AB8(0x08CE2CF8, block, -1, 0x0884F734, 0) and counted at 0x08CE2CEC.
// v0 = the new count.

// 0x088566E8 and 0x088569CC (a0 = this): a local pair (0x088547C4 / 0x08854678, released) goes through `lookup`, which
// fills two values at sp+0xC and sp+0x10; two entries are waited for (0x08A98C1C), the first value goes through
// 0x08A87EEC as a float, the second through 0x08A85B1C, and each of the pair's three parts is released.
void scaled_pair_value(Runtime &rt, AllegrexContext &ctx, u32 lookup) {
    const u32 arg0 = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[18] = frame.at(8u);    // s2 = the local pair
    ctx.gpr[20] = arg0;            // s4
    ctx.gpr[19] = frame.at(0x14u); // s3
    ctx.gpr[17] = frame.at(4u);    // s1
    call(rt, ctx, 0x088547C4u, {frame.at(8u)});
    const u32 local = word(rt, frame.at(8u));
    ctx.gpr[16] = local;  // s0
    if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 object = call(rt, ctx, 0x08854678u, {local}).v0;
    call(rt, ctx, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0x14u), 2u});
    // The `lw s0, 0x14(v0)` in the call's delay slot: the member read before 0x08A87EEC runs.
    ctx.gpr[16] = word(rt, word(rt, frame.at(0x14u)) + 0x14u);
    call_with_floats(rt, ctx, 0x08A87EECu, {frame.at(4u)}, {float_at(rt, frame.at(0xCu))});
    if (ctx.gpr[16] != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[16], word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    ctx.gpr[16] = word(rt, word(rt, frame.at(0x14u)) + 0x14u) + 4u;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), word(rt, frame.at(0x10u))});
    if (ctx.gpr[16] != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[16], word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    if (ctx.gpr[20] != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[20], word(rt, frame.at(0x14u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
}


// 0x08861B20 (a0 = a pointer to a holder, a1, a2, a3, t0): the holder's object is handed to 0x08894098 (at +0x3F88),
// 0x08893C40 (at +0x3F90, with a3) and 0x088618E8 (with a1's 0x088D6310 lookup); then
// 0x088DFB68(holder[0x5AC], a1, t0, 0, 1) answers a state word, and a nonzero answer sets the byte +0x5A9, the word
// +0x30 of holder[0x5B8] and its four callbacks (+0x20, +0x24, +0x2C, +0x28) before 0x0885E7DC(holder). v0 = the word.

// 0x08873260 (a0 = this, a1 = a flag, a2 = a name): bit 3 of the word +0x100 of the command block at +0x5C is set from
// the flag's low bit and four words at +0x120 are cleared. An empty name goes through a local pair (0x08B958A8,
// released by 0x08B60804 / 0x08B93554); a name goes through 0x08B35F60 and 0x08B945C4 with the block's +0x10C. With the
// flag set, 0x08AF43D0(this + 0xC, block + 0x120) finishes. v0 is the asm's: the local's word when its release is
// skipped, else the last release's answer.
void func_08873260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 name = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[20] = 0x08D75298u;  // s4
    ctx.gpr[19] = flag;         // s3
    ctx.gpr[18] = self;         // s2
    ctx.gpr[17] = name;         // s1
    const u32 block = word(rt, self + 0x5Cu);
    const u32 bits = word(rt, block + 0x100u);
    put(rt, block + 0x100u, (bits & ~(1u << 3u)) | ((flag & 1u) << 3u));
    const u32 cleared = word(rt, self + 0x5Cu) + 0x120u;
    put(rt, cleared, 0u);
    put(rt, cleared + 0xCu, 0u);
    put(rt, cleared + 4u, 0u);
    put(rt, cleared + 8u, 0u);
    if (name == 0u || signed_byte(rt, name) == 0) {
        put(rt, frame.at(4u), 0x08D75298u + 0xCu);
        call(rt, ctx, 0x08B958A8u, {frame.at(4u), word(rt, self + 0x5Cu) + 0x10Cu});
        const u32 value = word(rt, frame.at(4u));
        const u32 local = value - 0xCu;
        ctx.gpr[16] = local;   // s0
        ctx.gpr[2] = value;    // the asm's v0 here, before any release overwrites it
        if (local != 0x08D75298u) {
            ctx.gpr[2] = call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu}).v0;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call(rt, ctx, 0x08B93554u, {local, frame.at(1u)});
        }
    } else {
        const u32 index = call(rt, ctx, 0x08B35F60u, {name}).v0;
        const u32 target = word(rt, self + 0x5Cu) + 0x10Cu;
        ctx.gpr[16] = target;
        call(rt, ctx, 0x08B945C4u, {target, ctx.gpr[17], index});
    }
    if (flag != 0u) call(rt, ctx, 0x08AF43D0u, {self + 0xCu, word(rt, self + 0x5Cu) + 0x120u});
}

// 0x0887A600 (a0 = this, a1 = a name): a local at sp+8 is built by 0x08AB85F0 and 0x08AB856C answers two name pointers;
// 0x088756F0(this, 0x08CA0088, the second pointer unless it is empty) answers an object that 0x0886C798 reads a value
// from (released by 0x08B60804 / 0x08B93554) and 0x0887EE68 sets; a failed lookup answers 0x08D75298. The local's header
// is released the same way.

// 0x08890D80 (a0 = this, a1 = a word, a2, a3, t0 = a byte): the word a1 and the byte t0 are stored byte-reversed
// (wsbw) into the structure 0x0888F548 answers, at +0xE0 and +0x64 (the record is big-endian); 0x08890CC8 and
// 0x08B2DEE4 run first (its v1 and v0 go byte-reversed to +0x18 / +0x1C), then 0x08890068 and 0x0889095C(this, 0).
// 0x088DF13C(a2, a3) answers a record: its byte-reversed pointer at +0xC puts its word +0x7C at +0x7C of that
// destination, its 16 words +0x80 are copied, and the word +0x7C is written byte-reversed to +0x78 and +0x88 and as
// 0xFFFF to +0x70. v0 = the byte-reversed word +0x7C of the record.

// 0x0897AEE4 (a0, a1, a2 = a count, a3 = a pointer to a member): with a count of zero or less nothing happens (v0 stays
// the caller's). Above it, the member's virtual +0xC fills a local at sp+0x10; 0x089C9C34 builds a local at sp+8 and
// 0x089C4C20 looks the count word up in it, its answer put through 0x08A44D9C(sp+4, answer, word at sp+0xC, 1) and
// released. The sp+0x10 header is released (0x08B60804 / 0x08B8542C).
void func_0897AEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = self;  // s2
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;  // v0 untouched, as the asm's `blez` leaves it
    put(rt, frame.at(0xCu), 0u);
    const u32 member = word(rt, ctx.gpr[7]);
    ctx.gpr[16] = member;  // s0
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
    ctx.gpr[17] = frame.at(8u);  // s1 (the jalr's delay slot)
    call_indirect(rt, ctx, word(rt, word(rt, member) + 0xCu), {frame.at(0x10u), member});
    const u32 local = call(rt, ctx, 0x089C9C34u, {frame.at(8u)}).v0;
    ctx.gpr[16] = local;
    if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3268u});
    const u32 found = call(rt, ctx, 0x089C4C20u, {local, word(rt, frame.at(0x10u)), frame.at(0xCu)}).v0;
    ctx.gpr[16] = found;
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    if (found != 0u) {
        ctx.gpr[17] = frame.at(4u);
        call(rt, ctx, 0x08A44D9Cu, {frame.at(4u), found, word(rt, frame.at(0xCu)), 1u});
        if (ctx.gpr[18] != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[18], word(rt, frame.at(4u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    }
    const u32 holder = word(rt, frame.at(0x10u));
    const u32 header = holder - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        ctx.gpr[2] = call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// 0x08849408, 0x08849628, 0x08849738 (a0, a1, a2 = a count, a3 = a pointer to a member): a local pair
// (0x08847008 / 0x08846E50, released) is built; above a zero count the member's virtual +0x3C answer goes through
// `first_target` with the converted value as the first argument; otherwise the converted value goes through
// `second_target` and the answer to 0x08A85B1C with the local at sp, which is released. v0 = the last call's answer.
void convert_member_value(Runtime &rt, AllegrexContext &ctx, u32 first_target, u32 second_target) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = ctx.gpr[7];  // s2 = a3
    ctx.gpr[17] = self;        // s1 = a0
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 slot = frame.at(8u);
        ctx.gpr[19] = slot;  // s3
        call(rt, ctx, 0x08847008u, {slot});
        const u32 local = word(rt, slot);
        ctx.gpr[16] = local;  // s0
        if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call(rt, ctx, 0x08846E50u, {local}).v0;
        ctx.gpr[17] = converted;  // s1 (the 0x08A5B9EC delay slot)
        call(rt, ctx, 0x08A5B9ECu, {slot});
        const u32 member = word(rt, ctx.gpr[18]);
        ctx.gpr[16] = member;
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member});
        call(rt, ctx, first_target, {ctx.gpr[17], value});
        return;
    }
    const u32 slot = frame.at(4u);
    ctx.gpr[18] = slot;
    call(rt, ctx, 0x08847008u, {slot});
    const u32 local = word(rt, slot);
    ctx.gpr[16] = local;
    if (local == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call(rt, ctx, 0x08846E50u, {local}).v0;
    ctx.gpr[16] = converted;
    call(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 value = call(rt, ctx, second_target, {converted}).v0;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    if (ctx.gpr[17] != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {ctx.gpr[17], word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x08B01F0C (a0-a3, t0-t3 and four words on the stack at the entry sp): a signed a3 < t3 takes the first path, which
// copies the four stack words into its own outgoing slots and calls 0x08B01D1C with a2 as the caller passed it.
// Otherwise 0x08C46D64(the fourth stack word) builds a value, 0x08BAE364 fills a local at sp+0x14 with it, and
// 0x08B01D1C gets the arguments rotated: a3 = t3, t0-t2 = the stack words, t3 = a3, and t0-t2's incoming values (plus
// the local's address) as its four stack words. a2 arrives one lower (^1) for this path.

// 0x08BEB8D8 and eight byte-identical siblings (a0 = this, a1 = an object holder, a2): the pointer-to-member at
// +0x18 of `this` is called on *(a1) with the adjustment at +0x14; the same for the member at +0x28 with the
// adjustment at +0x24, its answer (or 0x08BE9070's value when the member is not virtual) called with a local at sp+4
// built by 0x08BE9070 from a2. The local's header is released (0x08B60804 / 0x08B8542C). v0 = the last answer.
void virtual_member_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[20] = ctx.gpr[6];  // s4 = a2
    ctx.gpr[16] = self;        // s0
    const u32 object = word(rt, ctx.gpr[5]);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const s32 delta = static_cast<s32>(member) >> 1;
    const u32 target = (member & 1u) != 0u ? word(rt, word(rt, object + static_cast<u32>(delta)) + adjust) : adjust;
    const u32 result = call_indirect(rt, ctx, target,
                                     {object + static_cast<u32>(delta), object, adjust, member});
    const u32 second_member = word(rt, self + 0x28u);
    ctx.gpr[19] = result;  // s3
    const s32 second_delta = static_cast<s32>(second_member) >> 1;
    const u32 slot_base = result + static_cast<u32>(second_delta);
    const u32 offset = word(rt, self + 0x24u);
    const u32 second_target = (second_member & 1u) != 0u ? word(rt, word(rt, slot_base) + offset) : offset;
    ctx.gpr[18] = second_target;  // s2
    const u32 slot = frame.at(4u);
    ctx.gpr[16] = slot;  // s0 = sp+4
    call(rt, ctx, 0x08BE9070u, {slot, ctx.gpr[20]});
    // The `jalr s2` (not v0): the asm's v0 is 0x08BE9070's answer there, which `call` leaves in place.
    call(rt, ctx, ctx.gpr[18], {slot_base, slot});
    const u32 value = word(rt, slot);
    const u32 header = value - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        ctx.gpr[2] = call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu}).v0;
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}


// 0x08C01094 (a0 = a container, a1 = a flag, a2, a3 = a pointer to a member holder): with the flag clear and a2 not
// a0 + 4, the difference between the two word-0xC headers 0x08B36170 answers for is taken and a negative one sets the
// flag byte. 0x08A5BC20(0x1C, 4) allocates; past its +0x10 the 0x08B88F44 constructor runs, the word +4 of the holder
// lands at its +0x14, and 0x089BAC2C builds its +0x18 from the holder's +8. 0x08B5F2B8(flag, block, a2, a0 + 4)
// finishes and the container's counter +0x14 is bumped. v0 = the block.

} // namespace
} // namespace new_batch_main_548
} // namespace gt::game

#define NEW548(address, name) GT_DECOMP(address, gt::game::new_batch_main_548::name, gt::ReturnKind::Word)
NEW548(0x08873260u, func_08873260);
NEW548(0x0897AEE4u, func_0897AEE4);
