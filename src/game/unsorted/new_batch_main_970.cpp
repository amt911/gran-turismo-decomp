// New batch main-970: functions whose earlier drafts had no gate detail kept, re-read from `tools.disasm` line by line.
// Every step is the original's, in the original's order: a delay slot runs before its branch / call, the argument
// registers are written to ctx exactly as the original writes them before its `jal` (`call_set`) or `jalr`
// (`call_virtual`, which also starts v0 at the target as the real jump does), a callee's leftover a1 is carried on where
// the original carries it (`GuestResult::a1`), callee-saved registers are set where the asm sets them and put back at the
// end, and v0 / f0 end as the asm leaves them on every exit path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_970 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using u16 = std::uint16_t;

// The argument registers an original writes before its `jal`, in a0-a3 / t0-t3 order.
void set_arguments(AllegrexContext &ctx, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
}

// A direct `jal`: the arguments reach ctx as the original leaves them, v0 / v1 / f0 come back as the call leaves them.
GuestResult call_set_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                            std::initializer_list<float> floats = {}) {
    set_arguments(ctx, arguments);
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set_result(rt, ctx, target, arguments, {}).v0;
}

// A `lw v0, slot(vtable); jalr v0`: v0 starts at the target, as the real jump leaves it.
GuestResult call_virtual_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                                std::initializer_list<float> floats = {}) {
    set_arguments(ctx, arguments);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_virtual_result(rt, ctx, target, arguments, {}).v0;
}

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }

// s0-s7 and fp are callee-saved: set where the original sets them (a callee may read them), put back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// f20-f22 are callee-saved too.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]), f22_(ctx.fpr[22]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
        ctx_.fpr[22] = f22_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
    float f21_;
    float f22_;
};

// 0x08ACE7A8 (a0 = this): 0x08C7ADA8(this + 0x1C0) looks a list entry up; zero ends the function with v0 = 0, and a
// code from 0x08C7ADA0(this + 0x1C0, found, found) that is negative or zero ends it with 0x08ACE768(this). The arrays at
// this + 0x328 (records of 0xEC from this + 0x334) and this + 0x32C (records of 0xF0 from this + 0x420) are walked with
// 0x08ACD4F0 and 0x08ACD8B4; v0 ends 0, or the word at this + 0x32C when that is <= 0. `blezl` pairs at 0x08ACE7F0 and
// 0x08ACE874 are the compiler's, not extra checks: both delays load the next count.

// 0x08BA8C48 (a0 = this): the vtable 0x08CC1918 is stored, the array ending at this + 0x28 (records of 0xC from
// this + 0x40 down) is walked from the end with 0x08BA76B8(record, record + 4, sp + 1) and each held object released
// with 0x08B35254; then the vtable 0x08CC18E0 and the reference counts at node + 4 / node + 8 of the node at this + 0x1C
// (each released through the virtual at + 8 / + 0xC when it drops to zero), 0x08B8E5D8(this + 8, this + 0xC, sp),
// 0x08B35254(this + 8) and the vtable 0x08CBF518 finish. v0 = 0x08CBF518.

// 0x08C2605C and 0x08C27F70 (a0 = owner, a1 = list node, a2 = a word): 0x08A5BC20(0x18, 4, a2, a3) allocates a copy whose
// members +0x10 / +0x14 are copied from the node's (+0x10 with 0x08A6972C, +0x14 with `second_copy`), the node's word and
// the given word go to +0 / +4, and a node's +0xC child is copied with a recursive call at `address`. The node's +8 chain
// is walked the same way, each new copy linked through +8 and back through the previous copy's +4. v0 = the first copy.
u32 clone_nodes(Runtime &rt, AllegrexContext &ctx, u32 address, u32 second_copy) {
    const u32 owner = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 word_argument = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    u32 argument2 = word_argument;  // a2 while the allocator's own a2 is not written (it reads neither a2 nor a3)
    ctx.gpr[20] = owner;           // s4
    ctx.gpr[16] = node;            // s0
    ctx.gpr[17] = word_argument;   // s1
    const u32 created = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u, argument2, extra});
    ctx.gpr[19] = created;  // s3
    if (created + 0x10u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {created + 0x10u, node + 0x10u});
        call_set(rt, ctx, second_copy, {created + 0x14u, node + 0x14u});
    }
    put(rt, created + 0xCu, 0u);
    const u32 source = word(rt, node);
    const u32 child = word(rt, node + 0xCu);
    put(rt, created + 4u, word_argument);
    put(rt, created, source);
    put(rt, created + 8u, 0u);
    if (child != 0u) {
        argument2 = created;
        put(rt, created + 0xCu, call_set(rt, ctx, address, {owner, child, created}));
    }
    u32 next = word(rt, node + 8u);
    if (next == 0u) {
        ctx.gpr[2] = created;
        return created;
    }
    u32 previous = created;  // s2
    for (;;) {
        const u32 copy = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u, argument2, extra});
        ctx.gpr[16] = copy;      // s0
        ctx.gpr[18] = previous;  // s2
        if (copy + 0x10u != 0u) {
            call_set(rt, ctx, 0x08A6972Cu, {copy + 0x10u, next + 0x10u});
            call_set(rt, ctx, second_copy, {copy + 0x14u, next + 0x14u});
        }
        put(rt, copy + 0xCu, 0u);
        const u32 grandchild = word(rt, next + 0xCu);
        put(rt, copy + 4u, previous);
        put(rt, copy + 8u, 0u);
        put(rt, copy, word(rt, next));
        put(rt, previous + 8u, copy);
        argument2 = copy;
        if (grandchild != 0u) put(rt, copy + 0xCu, call_set(rt, ctx, address, {owner, grandchild, copy}));
        next = word(rt, next + 8u);
        previous = copy;
        if (next == 0u) break;
    }
    ctx.gpr[2] = created;
    return created;
}
void func_08C2605C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    clone_nodes(rt, ctx, 0x08C2605Cu, 0x08A76ABCu);
}
void func_08C27F70(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    clone_nodes(rt, ctx, 0x08C27F70u, 0x08A5D424u);
}

// 0x088CFB14 (a0 = this, a1 = an object): 0x088DA788(word(this), word(this + 0x10)) answers a holder whose float and
// this's +0x144 go to 0x088CFA9C(this, f12, f13) -> f22, then 0x088CF414(this, float(this + 0x140)) -> this + 0x114 and
// 0x088CF4AC(this, f22) -> this + 0x120. The object's virtual +0x1C -> 0x088CF4F8(this, f0) -> this + 0x118,
// 0x088CF554(this) -> this + 0x11C. The product of this's +0x114, +0x120 and +0x118, scaled by 1000 and 1/60, is
// compared with zero: above it 0x088CF5F4(this, product, f22, virtual) runs, else this + 0xBC is cleared. f0 = the scaled
// product (or zero).

// 0x088DE740 (a0 = this): 0x088D6FD4(this, 0, 0, -1) starts it, then while the counter is below 0x088D9F80(this):
// 0x088DE24C(this, 1, 0) steps it, the entry at word(this + 0xC0) + offset whose byte + 0x2B4 is set and that
// 0x088E85E8 accepts gets this's words + 0x90 / + 0x94 through 0x088D9C24 (its v1 too), its + 0x2C8 set to 1, the answers
// at + 0x2D0 / + 0x2D4 and the byte cleared, then 0x088D9BBC(this, 0, 0) runs. 0x088E7690(word(this + 0x594)) when
// present, 0x088DC1B8(this, 3), the virtual +0x6C of word(this + 0x148) and the virtual +0x18 of word(this + 0x14C) when
// present finish, then the bytes this + 0x21 and this + 0x1E are cleared. v0 is the last virtual call's answer.

// 0x088EAC34 (a0 = this, a1 = a flag byte): the virtual +0x9C of word(this + 0x538) decides whether to go on. The
// 0x234-byte block at sp is cleared (0x08B36018), 0x08B08A88 / 0x08B089F8 (its answer is the byte at sp + 4) /
// 0x08B7C830 / 0x088D4808 (a0 = sp + 5, as 0x08B7C830 left it) fill the head of it, 0x08B08AC0 and 0x08B79A88 fill the
// 0x20-byte block at sp + 0x25 with it, and 0x08B08A70's answer goes to sp + 0x22C. sp + 0x228 is 0x088D4808's answer (the
// value the virtual's t0 gets too) and sp + 0x230 this. Then the virtual +0x28 of the manager's vtable runs with
// (manager, sp, word(this + 0xA8), 0x08B08AC0 answer, 0x088D4808 answer, flag); when it answers nonzero the words at
// this + 0x560..0x574 are cleared. v0 = 1 or 0.
void func_088EAC34(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x260u);
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;  // s5
    ctx.gpr[20] = self;                   // s4
    const u32 manager = word(rt, self + 0x538u);
    const u32 accepted = call_virtual(rt, ctx, word(rt, word(rt, manager) + 0x9Cu), {manager});
    ctx.gpr[21] = flag;
    u32 result = 0u;
    if (accepted != 0u) {
        call_set(rt, ctx, 0x08B36018u, {frame.at(0u), 0u, 0x234u});
        const u32 item = call_set(rt, ctx, 0x08B08A88u, {word(rt, self + 0xA8u)});
        const u32 head = call_set(rt, ctx, 0x08B089F8u, {word(rt, self + 0xA8u)});
        put(rt, frame.at(0u), item);
        put8(rt, frame.at(4u), head);
        call_set(rt, ctx, 0x08B7C830u, {frame.at(5u), 0x08C89F2Cu, 0x20u});
        const u32 ready = call_set(rt, ctx, 0x088D4808u, {frame.at(5u), 0x08C89F2Cu, 0x20u});
        const u32 described = call_set(rt, ctx, 0x08B08AC0u, {word(rt, self + 0xA8u)});
        ctx.gpr[18] = described;  // s2
        call_set(rt, ctx, 0x08B79A88u, {frame.at(0x25u), described, ready});
        put(rt, frame.at(0x228u), ready);  // the delay slot of the next call
        const u32 kind = call_set(rt, ctx, 0x08B08A70u, {word(rt, self + 0xA8u)});
        const u32 table = word(rt, self + 0x538u);
        ctx.gpr[17] = table;      // s1
        ctx.gpr[16] = word(rt, self + 0xA8u);  // s0
        put16(rt, frame.at(0x22Cu), kind);
        put(rt, frame.at(0x230u), self);
        const u32 handler = word(rt, word(rt, table) + 0x28u);
        ctx.gpr[19] = handler;  // s3
        const u32 owner = call_set(rt, ctx, 0x08B08AC0u, {ctx.gpr[16]});
        const u32 ok = call_virtual(rt, ctx, handler,
                                    {table, frame.at(0u), ctx.gpr[16], owner, ready, flag});
        if (ok != 0u) {
            put(rt, self + 0x574u, 0u);
            put(rt, self + 0x560u, 0u);
            put(rt, self + 0x564u, 0u);
            put(rt, self + 0x568u, 0u);
            put(rt, self + 0x570u, 0u);
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

// 0x08978248 (a0 = a scratch record, a1 = a scene, a2 = a count, a3 = a four-pointer block, f12 = a value): when a2 is
// below 4 only the release of the record at sp runs. Otherwise the four pointers at a3.. are each checked
// (0x08A5BB7C(0x08CA2F94) for the scene, 0x08CA2F84 for a pointer) and their virtual +0x54 read into f22, f21, f20 and
// f15, those go to 0x089772E0(scene, f12..f15), and the record is released with 0x08A5B9EC(sp).

// 0x089CDC0C (a0 = this, a1 = an object, a2 = a key): with a key, 0x089BB6C0(sp + 8, key) then 0x08969244(sp + 0xC, sp + 8)
// and the release of sp + 8; the object at sp + 0xC must be there (0x08A5BB7C(0x08CA6984) otherwise) and 0x0896A7B0 takes
// it with 1, 0x089CDA4C(this, object, sp + 0xC) and 0x089CD49C(sp + 4, this) run, the object at sp + 4 is released with
// 0x0896A35C(sp + 4, 0, 0, this + 0x158, this + 0x15C) after its check, and sp + 4 and sp + 0xC are released. Without a key
// 0x08969188(sp, 0x08CF6ED8), 0x089CDA4C(this, object, sp) and the release of sp run. v0 is the last release's answer.

// 0x08B3E908 (a0 = this): the 0x320 bytes at this are copied to this + 0x320, then the word(this + 0x644) - 1 entries
// after it are ordered: entry i's (word, word + 4) picks the following entry whose 64-bit (low, high = sign of low) pair
// is the smallest against it, that entry moves to slot i, entry i goes to its slot, and the answer is the address
// (this + 8 * slot) of the last move (or word(this + 0x644) - 1 when that is <= 0). v0 = 0 otherwise is what the loop's
// own `slt` leaves.

// 0x08BC97C8, 0x08BD2378 and 0x08BD5108 (a0 = this, the vtable word differs): this's word + 0x10 is released with
// 0x08B34888; while its word + 0x2C is zero, 0x08B34B24 runs, the object at word(holder + 0x38) is released through its
// first virtual with word(holder + 0x34) and both cleared, then 0x08B28BE0 and 0x08B64654; otherwise the count at + 0x2C
// drops, and at zero the pair at + 0x34 / + 0x38 moves out (the first released through its virtual + 8, the second
// through its first virtual with the first) and 0x08B34C1C runs when the byte at + 0x30 is set. The vtable 0x08CBF488
// finishes and is v0.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 holder = word(rt, self + 0x10u);
    ctx.gpr[17] = self;    // s1
    ctx.gpr[16] = holder;  // s0
    put(rt, self, vtable);
    call_set(rt, ctx, 0x08B34888u, {holder});
    if (word(rt, holder + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {holder});
        ctx.gpr[18] = holder + 0x34u;  // s2
        const u32 held = word(rt, holder + 0x38u);
        if (held != 0u) {
            call_virtual(rt, ctx, word(rt, word(rt, held)), {held, word(rt, holder + 0x34u)});
            put(rt, holder + 0x38u, 0u);
            put(rt, holder + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {holder});
        call_set(rt, ctx, 0x08B64654u, {holder});
    } else {
        u32 first = 0u;   // s2
        u32 second = 0u;  // s3
        put(rt, holder + 0x2Cu, word(rt, holder + 0x2Cu) - 1u);
        if (word(rt, holder + 0x2Cu) == 0u) {
            const u32 held = word(rt, holder + 0x34u);
            if (held != 0u) {
                second = word(rt, holder + 0x38u);
                first = held;
                put(rt, holder + 0x34u, 0u);
                put(rt, holder + 0x38u, 0u);
            }
            if (byte_at(rt, holder + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {holder});
        }
        call_set(rt, ctx, 0x08B34B24u, {holder});
        if (first != 0u) call_virtual(rt, ctx, word(rt, word(rt, first) + 8u), {first});
        if (second != 0u) call_virtual(rt, ctx, word(rt, word(rt, second)), {second, first});
    }
    put(rt, self, 0x08CBF488u);
    ctx.gpr[2] = 0x08CBF488u;
}
void func_08BD5108(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    release_holder(rt, ctx, 0x08CC5570u);
}

// 0x08BE427C (a0 = a list head): each node of the circular list from word(a0) is released. Its child chain at node + 0x18
// (next through + 4) is walked: the pair (sp + 8 = the previous child, sp + 4 = the child) goes to 0x08BBD1B8(node + 0x18)
// which answers a pair kept in the stack block, then the child's virtual + 4 runs. The pointer at node + 0x10 has its
// count at + 8 dropped and, at zero, is released through its virtual + 0xC; the word at node + 8, unless it ends in the
// empty-string marker 0x08D75298, goes to 0x08B60804(word - 4, -1) and, when that answers <= 0, to 0x08B93554(word - 0xC,
// sp); then 0x08B35254(node). v0 is that last release's answer (v0 is the caller's on the empty list).

// 0x088331F4 (a0 = an object, a1 = a name, a2 = a count, a3 = a pointer to the object): with a positive count the
// object's virtual +0x54 is read (f20) and 0x088297A8(sp + 8, name) -> the string at sp + 8 (0x08A5BB7C(0x08C9A2F8) when
// missing) -> 0x088294D0 -> 0x0885EDF8, and 1000 * f20 truncated goes to its +0x648 as a float. Without one
// 0x088297A8(sp + 4, name), 0x088294D0, 0x0885EDEC -> (the word at +0x648 read as an integer) / 1000, 0x08A87EEC(sp,
// f12) and, when a0 is not sp, 0x08A5BAD8(a0, word(sp)). The string at sp + 4 or sp + 8 is released either way.

// 0x0889DEE4 (a0 = this, a1 = a three-float vector, a2 = a three-float vector): the virtual +0x14 fills sp + 0x24, the
// virtual +0x10 fills sp, the three floats at sp + 0x24 are negated, 0x08B4AA68(a1, a1, sp) and 0x08B4BAA8(sp + 0x24, a1)
// run, and the virtual +0x2C fills sp + 0xC (a1) and sp + 0x18 (a2). Then for each of the three components: with
// a1[i] < spC[i] - a2[i], or spD[i] + a2[i] < a1[i], the answer is 0; after the three, 1.

// 0x0892A454 (a0 = a vector, a1 = a record, a2 / a3 as the caller leaves them): 0x0892A424(sp + 4, a1) prepares, the
// record's index word(a1) is compared (unsigned) with (word(a0 + 4) - word(a0)) / 28: below it 0x08BDEE7C(a0,
// word(a0) + index * 28, word(a0 + 4)) runs, otherwise 0x08BDF434(a0, index - count, sp + 4). Then 0x08BDD7C8(word(sp + 0x14),
// word(sp + 0x18), sp + 1) and the release of word(sp + 0x14), 0x08BDD7B8(word(sp + 8), word(sp + 0xC), sp) and the
// release of word(sp + 8); the record's own table is walked with 0x0892A37C(word(a0) + i * 0x1C, word(word(a1 + 4) +
// i * 4)). v0 = 0 (the loop's own `sltu`).

// 0x0898B0E0 (a0 = an output name, a1 = a holder, a2 / a3 as the caller leaves them): 0x089896CC(sp + 0xC, a1) answers the
// record at sp + 0xC (0x08CA39F0 reported when missing), whose floats +0x1F0 and +0x1EC are kept. 0x08A98C1C(sp + 8, 2)
// formats one, the output name is released (0x08A5BAD8 when it is not sp + 8) and sp + 8 is released. word(a0) begins a
// second string: 0x08A87EEC(sp + 4, f20) then the virtual at word(word(a0) + 0x88) with (a0, 0, sp + 4), released; the same
// with f21 into sp and the virtual with (a0, 1, sp), then sp, sp + 8 and sp + 0xC are released.

// 0x0899000C (a0 = this): bit 14 of word(this + 0xE0) is taken out and kept, the words at +0x220 and +0x224 cleared, the
// block at +0x4A8..+0x4C0 zeroed (the word +0x4B4 is 1), the bytes at +0x1F4 and +0x166 set to 1, +0x168 and +0x16C
// cleared, this + 0x120 gets 1 and 0x40000 is ORed into +0xE0. Then the 0x80 slots from this + 0x228 are each formatted
// with 0x08B855E0 and their string released (0x08B60804(word - 4, -1) and 0x08B8542C(word - 0xC, sp) when that answers <= 0,
// the empty-string marker 0x08D74FD0 skipped). Bit 14 comes back at the end and is v0 there.

} // namespace
} // namespace new_batch_main_970
} // namespace gt::game

#define NEW970(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_970::name, gt::ReturnKind::kind)

NEW970(0x08C2605Cu, func_08C2605C, Word);
NEW970(0x08C27F70u, func_08C27F70, Word);
NEW970(0x088EAC34u, func_088EAC34, Word);
NEW970(0x08BD5108u, func_08BD5108, Word);
