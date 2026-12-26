// Main batch 361: func_08BD0C84, a 5,876-byte member function of the 0xA4-byte task object func_08BD25E4 (hot_batch_118)
// builds and stores at its word +0x30. Role words describe access shapes, none is a game name.
// Written from `tools/disasm`: the vtable's slot 0xC runs with (this, 0) after 0x08BD0310(this, &local) filled the local
// {data, control} pair at frame +0x7C / +0x80, then the word at +4 picks one of six states; every other value just
// releases that pair. Frame 0xF0; v0 is the last call's result (or 1 after a reference count step).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_361 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order);
// v0 comes back.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The `ll/sc` decrement of a reference count (single-threaded here): v1 = the address, a0 = the old value, v0 = 1 (the
// successful `sc`); true when the old value was 1.
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The `ll/sc` increment of a reference count: v1 = the address, v0 = 1.
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// One use released (the `beqz` before every one of them skips a null pointer): the strong count at +4 goes down; when that
// was the last use the virtual slot 8 runs, then the weak count at +8 goes down and when that was the last one slot 0xC runs.
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep, func_08B60804(&count, -1) steps the count and
// func_08B93554(rep, scratch) frees it when the old count was not positive.
inline void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 representation = text - 0xCu;
    if (representation == 0x08D75298u) return;
    if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {representation, scratch});
}

// The inlined shared-pointer assignment this function repeats at every store of a control block: the incoming block is
// counted up, the old one released and the store comes last; an unchanged pointer does nothing.
inline void assign_control(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 incoming) {
    const u32 current = word(rt, slot);
    if (incoming == current) return;
    if (incoming != 0u) count_up(rt, ctx, incoming + 4u);
    release_shared(rt, ctx, current);
    put(rt, slot, incoming);
}

// 0x08BD2290: the result record at *(this + 0x38) (0x28 bytes) takes the pair at +0x94 / +0x98 as words +0 / +4 / +8
// and +0xC (the word +0 is the holder's +0x48 -> +0x74 when the pair is empty), and the pair at +0x88 / +0x8C as
// words +0x20 / +0x24.
void write_record(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 holder = word(rt, self + 0x88u);
    const u32 pair = word(rt, self + 0x94u);
    const u32 out = word(rt, self + 0x38u);
    if (pair != 0u) {
        put(rt, out + 4u, pair);
        put(rt, out, 0u);
    } else {
        put(rt, out + 4u, 0u);
        put(rt, out, word(rt, word(rt, holder + 0x48u) + 0x74u));
    }
    put(rt, out + 8u, word(rt, self + 0x94u));
    call(rt, ctx, 0x08BAEF98u, {out + 0xCu, self + 0x98u});
    put(rt, out + 0x20u, word(rt, self + 0x88u));
    call(rt, ctx, 0x08BAEF98u, {out + 0x24u, self + 0x8Cu});
}

// 0x08BD21D4: the pair at +0x80 / +0x84 becomes the pair at +0x94 / +0x98 through one counted copy.
void take_pending_pair(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    put(rt, frame.at(0x34u), word(rt, self + 0x80u));
    put(rt, frame.at(0x38u), word(rt, self + 0x84u));
    const u32 ctrl = word(rt, frame.at(0x38u));
    if (ctrl != 0u) count_up(rt, ctx, ctrl + 4u);
    put(rt, self + 0x94u, word(rt, frame.at(0x34u)));
    call(rt, ctx, 0x08BAEF98u, {self + 0x98u, frame.at(0x38u)});
    release_shared(rt, ctx, word(rt, frame.at(0x38u)));
}

// Everything from 0x08BD1AA8 back to the switch: with holder->+0x48 -> +0x74 set the record is written out and the
// step ends. Otherwise the global key 0x08CE1290 is looked up and copied into the object's pair at +0x80 / +0x84; an
// answer whose byte +0 keeps the step waiting on the same pair, an answered one (byte +0 set) reads the key
// 0x08CE1290 once more into +0x9C / +0xA0, asks func_08AC04B4 to restart, moves to state 0xBC, hands the step back
// through vtable slot 0xC and calls the virtual slot 8 of *(this + 8). Forward declarations below keep the order of the
// original's blocks (the switch's entries share these tails).
void wait_path(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame);

// The `byte +0x7C == 0` answer of 0x08BD1F8C: a pending pair at +0x80 / +0x84 is taken, the step moves on.
void begin_next_state(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    call_virtual_at(rt, ctx, self, 0xCu, {self, frame.at(0x7Cu)});
    put(rt, self + 4u, 0xE7u);
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x18u), word(rt, 0x08CE1294u), frame.at(9u)});
    put(rt, frame.at(0x3Cu), 0x08BD0C84u);
    put(rt, frame.at(0x40u), 0u);
    call(rt, ctx, 0x08BD0978u, {lookup, frame.at(0x18u), frame.at(0x3Cu), self});
    release_string(rt, ctx, frame.at(0x18u), frame.at(1u));
}

void wait_path(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 holder = word(rt, self + 0x88u);
    if (word(rt, word(rt, holder + 0x48u) + 0x74u) != 0u) {
        write_record(rt, ctx, self);
        return;
    }
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x20u), word(rt, 0x08CE1290u), frame.at(0xBu)});
    call(rt, ctx, 0x08BC17C8u, {frame.at(0x98u), lookup, frame.at(0x20u)});
    const u32 byte = byte_u(rt, frame.at(0x98u));
    const u32 value = word(rt, frame.at(0x9Cu));
    const u32 ctrl = word(rt, frame.at(0xA0u));
    put8(rt, self + 0x7Cu, byte);
    put(rt, self + 0x80u, value);
    assign_control(rt, ctx, self + 0x84u, ctrl);
    release_shared(rt, ctx, ctrl);
    release_string(rt, ctx, frame.at(0x20u), frame.at(3u));
    if (byte_u(rt, self + 0x7Cu) == 0u) {
        if (word(rt, self + 0x80u) != 0u) {
            take_pending_pair(rt, ctx, self, frame);
            write_record(rt, ctx, self);
            return;
        }
        begin_next_state(rt, ctx, self, frame);
        return;
    }
    const u32 lookup2 = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08BC7744u, {frame.at(0x54u), lookup2, 0x08CE1290u});
    put(rt, self + 0x9Cu, word(rt, frame.at(0x54u)));
    call(rt, ctx, 0x08BAEF98u, {self + 0xA0u, frame.at(0x58u)});
    release_shared(rt, ctx, word(rt, frame.at(0x58u)));
    call(rt, ctx, 0x08AC04B4u, {self, 0u, self + 0x5Cu, 1u, 0u});
    put(rt, self + 4u, 0xBCu);
    call_virtual_at(rt, ctx, self, 0xCu, {self, frame.at(0x7Cu)});
    const u32 other = word(rt, self + 8u);
    call_virtual_at(rt, ctx, other, 8u, {other});
}

} // namespace
} // namespace new_batch_main_361
} // namespace gt::game

#define MAIN361(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_361::name, gt::ReturnKind::kind)
// MAIN361(0x08BD0C84u, func_08BD0C84, Word);  // dropped 2026-12-11: with every function installed the time-trial and
// race loading crashes inside it (store to guest 0x100; GT_DECOMP_ONLY with it alone crashes save_replay_tt too), and its
// only check was one synthetic case; back to the recompiled original until it is re-done against the asm
