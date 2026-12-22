// New batch main 235 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x0897C134, 0x08B19A8C, 0x08BF5120, 0x08839A44 (config/symbol_addrs.txt: MRaceSpec::getShuffleParams),
// 0x0887B40C, 0x088679D4. Skipped: 0x08A91AEC — a smart-pointer container walk (a std::map-like tree of intrusive
// reference-counted nodes, a virtual dispatch on the node's key, an insert through 0x08A9032C and a control-block
// release with a custom deleter at -0xC/-0x4 of the pointer); the argument registers of several calls there are set
// only by an earlier callee's leftovers and the destructor sequence's lifetime rules could not be pinned down by hand.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main235.txt (as requested for this
// batch); `config/synth_shapes.txt` takes one struct per address, so the exact register values some of these need
// (0x08B19A8C's a0 = 1 / a1 = 0xFFFF) are recorded there as corpus recipes instead.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_235_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// --- calls -------------------------------------------------------------------------------------------------------------------
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call that leaves v0/v1/f0 as the callee left them (several of these read the callee's v1 next).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// The same with float arguments in f12-f19 as well.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: both registers set like the original sets them before the call.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

// --- helpers -----------------------------------------------------------------------------------------------------------------
// A byte store of a signed byte constant (the original's `addiu v0, zero, -0x1E; sb`), without a narrowing constant
// conversion the host compiler would warn about.
void put_signed_byte(Runtime &rt, u32 address, s32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(static_cast<u32>(value)));
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// The `ll/sc` increment of a reference count (single-threaded here: the host never preempts inside one).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The `ll/sc` decrement: true when the old value was 1 (the last use).
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// Releases one use of an intrusive reference-counted object: use count (+4) down, and on the last use the virtual slot
// 8 runs; then the weak count (+8) down and on the last one slot 0xC (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    call_virtual_at(rt, ctx, object, 0xCu, {object});
}
// A shared-pointer member assignment: the new block's use count goes up, the old block is released, and the member
// then holds the new block (skipped when it already does).
void assign_shared(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    const u32 pointer = word(rt, source);
    const u32 block = word(rt, source + 4u);
    const u32 old = word(rt, destination + 4u);
    put(rt, destination, pointer);
    if (block == old) return;
    if (block != 0u) count_up(rt, ctx, block + 4u);
    if (old != 0u) release_shared(rt, ctx, old);
    put(rt, destination + 4u, block);
}

constexpr float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// --- 0x088679D4 --------------------------------------------------------------------------------------------------------------
// (self = a0, point = a1 a float[3], text = a2, out = a3, f12 = f29, f13 = f24, f14 = f26): transforms the point through
// self's two matrices at +0x4390 / +0x4290, sets the graphics state block (0x08CF68E8) up for a text run and walks the
// text, one byte per glyph, until the accumulated width passes 10.7; the four bytes -0x1E/-0x80/-0xA6/0 go where the run
// overflowed and the run is handed to 0x08A4DB50(self's state, the transformed point, f12 = the width).

// --- 0x08B19A8C -------------------------------------------------------------------------------------------------------------
// (a0 must be 1, a1 must be 0xFFFF; anything else returns v0 = 1 / v0 = 0xFFFF): clears the two registration lists at
// 0x08D688EC and 0x08D688FC and appends the instances of thirteen (factory, vtable) pairs to them through
// 0x08B18DFC. Each pair allocates two instances; the first gets the vtable at +8, a zero at +0x30 and +0x2C, and is
// registered. Three groups then follow whose object carries a vtable at +8, another instance at +4 (0x08CB5310 /
// 0x08CB531C) or at +0x2C (0x08CB5340, the last group), and the object the group's second call returns is registered;
// the last group registers it with a tail call.
void register_instance(Runtime &rt, AllegrexContext &ctx, u32 factory, u32 vtable) {
    const u32 object = call_set(rt, ctx, factory, {});
    put(rt, object + 8u, vtable);
    put(rt, object + 0x30u, 0u);
    put(rt, object + 0x2Cu, 0u);
    const u32 registered = call_set(rt, ctx, factory, {});
    call_set(rt, ctx, 0x08B18DFCu, {registered});
}

// --- 0x0897C134 -------------------------------------------------------------------------------------------------------------
// (self = a0, row = a1, column = a2, effect = a3): with both flag bytes at self+0x203 / +0x202 set and column == 1 it
// returns 0; otherwise it reads the two floats at sp+0x18 / +0x1C (0x089AA95C), gets the effect state 0x089AAC8C
// returns (0 when there is none, and then v0 = 0), picks the mesh width from the state's flags at +0x138 bit 0x20 (8 or
// 4), and asks 0x08977904 / 0x089773A8 for two mesh indices. A negative first index takes the "already built" path (a
// byte flag at self + 2*row + column + 0x14A); both non-negative creates a 0x3C-byte mesh through 0x089D6378 with the
// table entry 0x08CDE768[8*column + second] — when the two results differ — and sets that byte; the byte (after the
// insert) also creates the 0x40-byte render object with 0x08CDE768[8*column + first] whose +0x3C is (byte >= 2). Each new
// object is appended through 0x089D5E8C / 0x0897783C, destroyed from the frame temp, and the mesh index is stored with
// 0x089773BC; v0 = 1 when something was created, else 0.
u32 build_effect_object(Runtime &rt, AllegrexContext &ctx, u32 size, u32 table_index, u32 effect, u32 state, u32 flags,
                        float f12, float f13) {
    const u32 table_value = word(rt, 0x08CDE768u + table_index * 4u);
    const u32 allocation = call_set(rt, ctx, 0x08A5BC20u, {size, 4u});
    return call_setf(rt, ctx, 0x089D6378u, {allocation, effect, state, table_value, flags, 0u}, {f12, f13}).v0;
}
void append_effect_object(Runtime &rt, AllegrexContext &ctx, u32 self, u32 row, u32 column, u32 first_index, u32 object,
                          u32 holder, u32 value_slot) {
    put(rt, value_slot, object);
    call_set(rt, ctx, 0x089D5E8Cu, {holder, value_slot});
    call_set(rt, ctx, 0x0897783Cu, {self, holder});
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
    call_set(rt, ctx, 0x089773BCu, {self, row, column, first_index});
}

// --- 0x08BF5120 -------------------------------------------------------------------------------------------------------------
// (vector = a0 {begin +0, end +4, capacity +8}, position = a1, value = a2): the compiler's `vector<40-byte
// element>::insert(position, value)`. A copy of the last element is appended at the end slot, the elements from the
// position up are shifted one slot up (the last 8 bytes of each in a second copy), and the element built from `value` in
// the frame (vtable 0x08CCE6E0, its +4/+8 words and its seven floats) goes to the position; the frame temporary is then
// handed to 0x089D6684. With end == capacity the storage doubles (0x08A5BC20), 0x08BE6BD4 copies the two ranges around
// the new element, 0x08BE593C destroys the old ones and 0x08A5BC54 frees the old block.

// --- 0x08839A44 -------------------------------------------------------------------------------------------------------------
// config/symbol_addrs.txt: MRaceSpec::getShuffleParams (adhoc native). (a0 = destination string, a1 = the shuffling
// source object): builds a temporary through 0x08838FBC(a0 = sp+0x20, a1) and two key builders at sp+0x24 (4) and
// sp+0x28 (2) through 0x08A98C1C; the source 0x08838DC4's object answers eight string fields, each copied into the
// object the key builders made (0x08931724 / 0x08931754 / 0x08931730 / 0x08931760 / 0x0893173C / 0x0893176C /
// 0x08931748 / 0x08931778, with 0x08A85B1C as the copy and 0x08A5BAD8 the assignment), and the four even ones are then
// assigned from the sp+0x28 temporary (0x08A5BAD8 after the offset of the member at +0x14). Finally the sp+0x24
// temporary's first word goes to a0 (it is a string) and the temporaries are destroyed (0x08A5B9EC).
void copy_shuffle_field(Runtime &rt, AllegrexContext &ctx, u32 source, u32 built_slot, u32 member_offset, u32 getter,
                        u32 temporary) {
    // sp+0x28 holds the object the key builder made; its +0x14 is the member block, `member_offset` bytes into it.
    const u32 target = word(rt, word(rt, built_slot) + 0x14u) + member_offset;
    const u32 fetched = call_set(rt, ctx, getter, {source});
    call_set(rt, ctx, 0x08A85B1Cu, {temporary, fetched});
    if (target != temporary) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}
void assign_built_field(Runtime &rt, AllegrexContext &ctx, u32 container_slot, u32 member_offset, u32 temporary) {
    const u32 target = word(rt, word(rt, container_slot) + 0x14u) + member_offset;
    if (target != temporary) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}

// --- 0x0887B40C -------------------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): builds a two-position element from self (0x089626C8's v0/v1 minus first /
// second) through 0x08962AC0, appends it to the 16-byte-element vector built at sp+0x3C (0x08B904D8(…, 1); a full
// vector goes through 0x08B8F81C with a1 = end) with both shared members' use counts raised, destroys the temporary,
// builds the second element and moves it into the frame element at sp+0x48 with 0x08B8F81C-free reference counting
// (up on the new block, 0x08B8ED98-style release with the virtual slots 8/0xC on the old), then hands the vector to
// self+0x10 (0x08B9A958), destroys the frame element and releases the vector (0x08B8FE44, 0x08B35254).
void func_0887B40C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 across_with = self + 0x10u;
    call_set(rt, ctx, 0x08B9AB4Cu, {frame.at(0x58u)});
    call_set(rt, ctx, 0x08B9A958u, {across_with, frame.at(0x58u)});
    call_set(rt, ctx, 0x08B8ED98u, {frame.at(0x64u)});
    call_set(rt, ctx, 0x08B8FE44u, {word(rt, frame.at(0x58u)), word(rt, frame.at(0x5Cu)), frame.at(1u)});
    if (word(rt, frame.at(0x58u)) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, frame.at(0x58u))});
    const GuestResult position = call_keep(rt, ctx, 0x089626C8u, {self});
    put(rt, frame.at(0x80u), position.v0);
    put(rt, frame.at(0x14u), position.v0);
    put(rt, frame.at(0x10u), position.v1 - second);
    put(rt, frame.at(0xCu), position.v0 - first);
    put(rt, frame.at(0x84u), position.v1);
    put(rt, frame.at(0x18u), position.v1);
    for (u32 offset = 0x3Cu; offset <= 0x54u; offset += 4u) put(rt, frame.at(offset), 0u);
    call_set(rt, ctx, 0x08B904D8u, {frame.at(0x3Cu), 1u});
    call_set(rt, ctx, 0x08962AC0u, {frame.at(0x2Cu), self, frame.at(0xCu)});
    u32 end = word(rt, frame.at(0x40u));
    if (end == word(rt, frame.at(0x44u))) {
        call_set(rt, ctx, 0x08B8F81Cu, {frame.at(0x3Cu), end, frame.at(0x2Cu)});
    } else {
        if (end != 0u) {
            put(rt, end, word(rt, frame.at(0x2Cu)));
            const u32 first_block = word(rt, frame.at(0x30u));
            put(rt, end + 4u, first_block);
            if (first_block != 0u) count_up(rt, ctx, first_block + 4u);
            put(rt, end + 8u, word(rt, frame.at(0x34u)));
            const u32 second_block = word(rt, frame.at(0x38u));
            put(rt, end + 0xCu, second_block);
            if (second_block != 0u) count_up(rt, ctx, second_block + 4u);
        }
        end += 0x10u;
        put(rt, frame.at(0x40u), end);
    }
    call_set(rt, ctx, 0x08B8ED98u, {frame.at(0x2Cu)});
    const GuestResult second_position = call_keep(rt, ctx, 0x089626C8u, {self});
    put(rt, frame.at(4u), second_position.v0);
    put(rt, frame.at(0x80u), second_position.v0);
    put(rt, frame.at(8u), second_position.v1);
    put(rt, frame.at(0x84u), second_position.v1);
    call_set(rt, ctx, 0x08962AC0u, {frame.at(0x1Cu), self, frame.at(4u)});
    assign_shared(rt, ctx, frame.at(0x48u), frame.at(0x1Cu));
    assign_shared(rt, ctx, frame.at(0x50u), frame.at(0x24u));
    call_set(rt, ctx, 0x08B8ED98u, {frame.at(0x1Cu)});
    call_set(rt, ctx, 0x08B9A958u, {across_with, frame.at(0x3Cu)});
    call_set(rt, ctx, 0x08B8ED98u, {frame.at(0x48u)});
    call_set(rt, ctx, 0x08B8FE44u, {word(rt, frame.at(0x3Cu)), word(rt, frame.at(0x40u)), frame.at(0u)});
    if (word(rt, frame.at(0x3Cu)) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, frame.at(0x3Cu))});
}

} // namespace
} // namespace new_batch_main_235_f1
} // namespace gt::game

#define NEWMAIN235(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_235_f1::name, gt::ReturnKind::kind)
NEWMAIN235(0x0887B40Cu, func_0887B40C, Word);
