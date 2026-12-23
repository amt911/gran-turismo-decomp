// Main-session batch 218: constructor-shaped object builders and two long dispatch/loop bodies, structured C read from
// tools.disasm. The input shapes that make them runnable by the synthetic generator are in
// /tmp/claude-1000/shapes_main218.txt (copied into config/synth_shapes.txt where they verify).
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate;
// drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_218_f17 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `lw v1, 0(vtable); lw v0, slot(v1); jalr v0` call: v1 keeps the vtable and v0 the slot's address before the call,
// so a callee that never writes v0 answers its own address (as the original's caller then sees it).
GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, function, arguments);
    return GuestResult{value, ctx.fpr[0], ctx.gpr[3], ctx.gpr[5]};
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with float arguments in $f12 / $f13 whose answer and v1 land back in the context.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A virtual call whose answer is a float in $f0 (the slot the original then stores with swc1).
float call_virtual_value(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    (void)call_virtual(rt, ctx, object, offset, arguments);
    return ctx.fpr[0];
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The `ll/sc` reference-count steps of a counted pointer (single-threaded here: the store always succeeds on the first
// try). Both leave v1 = the word's address and v0 = 1, the successful `sc`; the decrement also leaves a0 = the old value
// and answers whether it was 1 (the count reached zero).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    put(rt, address, old + 1u);
}
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// A counted pointer's release: its use count at +4 goes down; on the last use the virtual slot 8 runs, then the weak
// count at +8 and, when that was the last one too, slot 0xC (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// ---- 0x088FC794 / 0x088FCA30: the same constructor compiled twice (only the branch displacements differ) ----
// this = a0, source = a1 (16 bytes: word +0, counted pointer +4, word +8, counted pointer +0xC), other = a2, flag = a3.
// this[0] = the vtable 0x08CC4310; this[1] = a new 0x3C-byte object (func_08B62344, initialised by func_08B28D34);
// this[2..5] = source's four words (the two counted pointers incremented at their +4); this[0x30] = the low byte of a3;
// this[0x18..0x2C] = 0; func_08906A44(this + 0x34, source, other, this + 4); this[0x3C] = 0x08CC5470;
// func_08900A38(this + 0x6C); func_08910FA0(this + 0x528); the pair other->vtable[0x38](other) answers goes to
// this[0x530] / this[0x534]; func_08BC9A34(sp + 8, this, both) fills the counted pointer pair at sp + 8, func_08BC7ED8
// releases its first word, and the second word is released by the shared release (slot 8 / slot 0xC on the last use).
// Then func_089312DC(this[0x530], this[0x534]) is formatted into a 0x40-byte buffer (func_08B3767C) and
// func_08BC0808(this + 0x538, source, buffer, this + 4, 0x10, sp) runs on it; sp + 4's counted pointer is released the
// same way. v0 is left as the last call left it (the original leaves it unset: registered Void).
// s0-s5 hold what the original keeps in them: callees save them, and some of those saves outlive the call.
struct KeptRegisters {
    explicit KeptRegisters(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 6u; ++i) value[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters() {
        for (unsigned i = 0u; i < 6u; ++i) ctx.gpr[16u + i] = value[i];
    }
    AllegrexContext &ctx;
    u32 value[6];
};
void construct_holder(Runtime &rt, AllegrexContext &ctx) {
    const KeptRegisters kept(ctx);
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    ctx.gpr[17] = self;
    ctx.gpr[18] = other;
    ctx.gpr[19] = source;
    ctx.gpr[21] = flag;
    put(rt, self, 0x08CC4310u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x3Cu});
    ctx.gpr[16] = object;
    (void)call(rt, ctx, 0x08B28D34u, {object});
    put(rt, object + 0x2Cu, 0u);
    store8(rt, object + 0x30u, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x38u, 0u);
    put(rt, self + 4u, object);
    put(rt, self + 8u, word(rt, source));
    const u32 first = word(rt, source + 4u);
    put(rt, self + 0xCu, first);
    if (first != 0u) count_up(rt, ctx, first + 4u);
    put(rt, self + 0x10u, word(rt, source + 8u));
    const u32 second = word(rt, source + 0xCu);
    put(rt, self + 0x14u, second);
    if (second != 0u) count_up(rt, ctx, second + 4u);
    const u32 member = self + 4u;
    ctx.gpr[20] = member;
    store8(rt, self + 0x30u, flag);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);  // the jal's delay slot: before func_08906A44 runs
    (void)call(rt, ctx, 0x08906A44u, {self + 0x34u, source, other, member});
    put(rt, self + 0x3Cu, 0x08CC5470u);
    (void)call(rt, ctx, 0x08900A38u, {self + 0x6Cu});
    (void)call(rt, ctx, 0x08910FA0u, {self + 0x528u});
    const GuestResult pair = call_virtual_full(rt, ctx, other, 0x38u, {other});
    put(rt, self + 0x530u, pair.v0);
    put(rt, self + 0x534u, pair.v1);
    put(rt, self + 0x538u, 0u);
    put(rt, self + 0x53Cu, 0u);
    const u32 list = self + 0x540u;
    put(rt, list + 4u, list);
    put(rt, self + 0x540u, list);  // the jal's delay slot: before func_08BC9A34 runs
    (void)call(rt, ctx, 0x08BC9A34u, {frame.at(8u), self, word(rt, self + 0x530u), word(rt, self + 0x534u), member, list});
    (void)call(rt, ctx, 0x08BC7ED8u, {word(rt, frame.at(8u))});
    ctx.gpr[16] = word(rt, frame.at(0xCu));
    release_shared(rt, ctx, ctx.gpr[16]);
    ctx.gpr[16] = frame.at(0x10u);
    const u32 text = call(rt, ctx, 0x089312DCu, {word(rt, self + 0x530u), word(rt, self + 0x534u)});
    (void)call(rt, ctx, 0x08B3767Cu, {frame.at(0x10u), 0x40u, 0x08CA0F4Cu, text});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    (void)call(rt, ctx, 0x08BC0808u, {self + 0x538u, source, frame.at(0x10u), member, 0x10u, frame.at(0u)});
    ctx.gpr[16] = word(rt, frame.at(4u));
    release_shared(rt, ctx, ctx.gpr[16]);
}
void func_088FCA30(Runtime &rt, AllegrexContext &ctx) { construct_holder(rt, ctx); }

// ---- 0x08AE5D60 ----
// owner = a0, self = a1, flag = a2. self->vtable[0x2C](self) answering bit 0x80 set re-reads the code byte through
// self->vtable[0x34](self) and stores it at self[0x54]; otherwise the byte at self[0x54] is the code. The high nibble
// picks the case, the low one is the argument: 0x80 and 0x90 call func_08AE577C(owner, self, low, 0 / 1); 0xA0 calls
// func_08AE5BA8(self, low); 0xB0 calls func_08AE5878(self, low) and, when it answers 0, restores self[0x48] to the word
// saved before the first call and clears self[0x4C] (answering 0); 0xC0 / 0xD0 / 0xE0 / 0xF0 call func_08AE5B50 /
// func_08AE5BDC / func_08AE5BFC / func_08AE5C60 with (self, low). Anything else: when the low bit of the debug word
// D_08CDFB3C is set it reports through func_08AD83B8(D_08CDFB40, 0x08C9145C, 0x9AA, 0x08C918EC, code); with flag set it
// stores 1 at self[0x55]; then self->vtable[0x34](self). Answers 1 (0 from the 0xB0 case that restored the object).
// The out-of-range path (the code outside [self[0x84], self[0x85]] x [self[0x86], self[0x87]]) repacks the code as
// (code << 16) | (slot0x30(self, 1) << 8) | slot0x30(self, 0) and passes it with the word at
// word(word(self[0x10])[0x10])[8] to func_08AE0CD8, then dispatches as usual.

// ---- 0x088E06E8 ----
// self = a0. func_088DAA84(self) answering 0 returns; a non-zero word at self[0x130] + 0x40 or + 0x44 returns (v0 keeps
// that pointer); and ((self[0x660] - self[0x65C]) >> 4) below func_088DAA8C(self) returns. Otherwise, when self[0x640] is
// non-zero and func_088E5218 accepts it, the entries of self[0xC0] (0x2F8 bytes apart) are walked: with
// func_088E86D0(entry, sp, sp + 4) non-zero, func_088DC180(self[0x130], index, sp[0], sp[1]) runs on it. Then the same
// 0x2F8-byte entries are walked again: for each whose word at +4 is 1 and which func_088E85E8 and func_088E8778(entry,
// signed byte self[0x130][index + 0x58], signed byte self[0x130][index + 0x54]) accept, three calls on self[0x14C]
// (func_088F8D58, func_088F8A84 with the +0x58 byte, func_088F8D58), then slot 0x60 of self[0x148] with (self[0x148],
// index, word(entry + 0x1C) == 1, the third answer, the +0x54 byte, entry[0x2C]); when that third answer is non-zero its
// kind (func_088E85C4) 4 or 5 picks slots 0x10/0x1C with 1, otherwise slot 0x10 with byte 9 of the first answer and slot
// 0x1C with 0, then its bytes at +0xC (1) and +0xB (0) are set and, with self[0x134] non-zero, its slot 0x18 runs with
// (self[0x134], index, the two signed bytes). v0 is the last call's answer.

// ---- 0x089DE324 ----
// self = a0, holder = a1 (a pointer to the object). The bit is (self[0x140] ^ 0x100) >> 8 & 1, i.e. the selector between
// two 3-word vector blocks at self + 0x100 + 12 * bit: begin at +4, end at +8, capacity at +0xC. The object (asserted
// non-null through func_08A5BB7C) counts itself through its slot 0x7C; when that is 0 the vector is emptied (its three
// words moved to sp + 0x18 / 0x1C / 0x20, cleared in place, func_08BF0BF0(old begin, old end, sp) runs and a non-null old
// begin is freed by func_08B35254). Otherwise the vector is resized to that count (func_08BF1080(vector, begin + 8 *
// count) when it shrinks, else func_08BF1768(vector, count - elements, sp + 0x10)) and for every index i < count:
// object->slot0x84(sp + 0xC, object, i) and the object it hands back (sp + 0xC) -> slot0x84(sp + 8, it, 0), its
// slot0x54()'s float goes to entry[0] and func_08A5B9EC(sp + 8) releases it; then (sp + 0xC) -> slot0x84(sp + 4, it, 1),
// that one's slot0x54() float goes to entry[1] and func_08A5B9EC(sp + 4) and func_08A5B9EC(sp + 0xC) release both.
// entry = word(vector) + 8 * i, re-read from the vector each time.

// ---- 0x0897CE9C ----
// self = a0, key = a1, request = a2, params = a3. The stack object at sp + 0x18 (vtable 0x08CCE018, built by
// func_08B1FEB8) and the word at sp + 0x10 (vtable 0x08CCE048, -1 at sp + 0x14) are the query records for the two
// singleton accessors func_08B200F0 / func_08B1F028, both asked through their slot 0x18 with (key, record). A non-zero
// first answer sets the request flags from the word at sp + 0x20 (0x20 unless bits 0x22 are clear, then 0x40 / 0x80 /
// 0x100 for bits 0x11 / 0x44 / 0x88). After the second answer, func_089AA544(request) answering 0 makes func_089AA5A0
// repair it; func_089AA910(request) answering 0, or its answer with bit 0x80 of params[0x138] clear, runs
// func_0897C460(self, key, request, 0, 0) whose non-zero answer is the state (1), anything else 0. Without the first
// answer the function returns that state (v0 = v1 = it). Otherwise func_089AA95C(request, sp + 8, sp + 0xC) fills the two
// floats, a non-zero word at sp + 0x28 is waited out by counting up to it, and while the count at sp + 0x12C is non-zero
// the loop runs: func_08B20078(sp + 0x18, i) whose answer goes to func_089D6378 as a3, a new 0x3C-byte object
// (func_08A5BC20(0x3C, 4)) handed to it as a0, request as a1, params as a2, the flags as t0, 0 as t1 and the two floats
// of sp + 8 / sp + 0xC in f12 / f13, that object's vtable word set to 0x08CC9888, func_089D5E8C(sp + 4, sp) with the
// object at sp + 0, func_0897783C(self, sp + 4) and func_08A5B9EC(sp + 4). The loop leaves 1 as the answer (v1) and
// self[0x17C] = 0xFFFF; v0 = v1 at the end.

} // namespace
} // namespace new_batch_main_218_f17
} // namespace gt::game

#define MAIN218(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_218_f17::name, gt::ReturnKind::kind)

MAIN218(0x088FCA30u, func_088FCA30, Void);
