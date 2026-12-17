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

// 0x08BD1988: `data_slot` takes `data` and `ctrl_slot` takes `ctrl` through one extra local reference on `ctrl`, released
// at the end, so assigning the block already there leaves the counts unchanged.
inline void assign_pair(Runtime &rt, AllegrexContext &ctx, u32 data_slot, u32 data, u32 ctrl_slot, u32 ctrl) {
    if (ctrl != 0u) count_up(rt, ctx, ctrl + 4u);
    put(rt, data_slot, data);
    assign_control(rt, ctx, ctrl_slot, ctrl);
    release_shared(rt, ctx, ctrl);
}

// One 0x18-byte control block {vtable, 1, 1, value, data, ctrl} (0x08BD10A8 and 0x08BD13F4 do this twice): three
// temporary references are taken on `ctrl` and released again, `value` is left in `value_slot`, the block in
// `block_slot`; a failed allocation reports through report_empty(data, value) and 0x08B8E380 links the block.
void make_control_block(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 value, u32 data, u32 ctrl, u32 value_slot,
                        u32 block_slot, u32 report_empty) {
    if (ctrl != 0u) count_up(rt, ctx, ctrl + 4u);
    put(rt, value_slot, value);
    if (ctrl != 0u) {
        count_up(rt, ctx, ctrl + 4u);
        count_up(rt, ctx, ctrl + 4u);
    }
    const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, block, vtable);
    put(rt, block + 4u, 1u);
    put(rt, block + 8u, 1u);
    put(rt, block + 0xCu, value);
    put(rt, block + 0x10u, data);
    put(rt, block + 0x14u, ctrl);
    if (ctrl != 0u) count_up(rt, ctx, ctrl + 4u);
    put(rt, block_slot, block);
    release_shared(rt, ctx, ctrl);
    if (block == 0u) call(rt, ctx, report_empty, {data, value});
    release_shared(rt, ctx, ctrl);
    call(rt, ctx, 0x08B8E380u, {block_slot, value, value});
    release_shared(rt, ctx, ctrl);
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

// State 0 (0x08BD0D2C): the key 0x08CE1294 is looked up and stored into +0x7C / +0x80 / +0x84; an answer that is not
// empty (byte +0x7C set) reads the key once more into +0x88 / +0x8C, fills +0x3C and moves to state 0x69; an empty one
// with a pair at +0x80 moves it to +0x88 / +0x8C and waits, an empty one without a pair calls the vtable, moves to
// state 0x9C and registers func_08BD0C84 itself for the key.
void state_0x00(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x30u), word(rt, 0x08CE1294u), frame.at(0x10u)});
    call(rt, ctx, 0x08BC17C8u, {frame.at(0xB0u), lookup, frame.at(0x30u)});
    const u32 byte = byte_u(rt, frame.at(0xB0u));
    const u32 value = word(rt, frame.at(0xB4u));
    const u32 ctrl = word(rt, frame.at(0xB8u));
    put8(rt, self + 0x7Cu, byte);
    put(rt, self + 0x80u, value);
    assign_control(rt, ctx, self + 0x84u, ctrl);
    release_shared(rt, ctx, ctrl);
    release_string(rt, ctx, frame.at(0x30u), frame.at(7u));
    if (byte_u(rt, self + 0x7Cu) != 0u) {
        const u32 lookup2 = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
        call(rt, ctx, 0x08BC7744u, {frame.at(0x74u), lookup2, 0x08CE1294u});
        put(rt, self + 0x9Cu, word(rt, frame.at(0x74u)));
        call(rt, ctx, 0x08BAEF98u, {self + 0xA0u, frame.at(0x78u)});
        release_shared(rt, ctx, word(rt, frame.at(0x78u)));
        const u32 lookup3 = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
        call(rt, ctx, 0x08B93CD8u, {frame.at(0x2Cu), word(rt, 0x08CE1294u), frame.at(0xFu)});
        call(rt, ctx, 0x08BC7948u, {frame.at(0x6Cu), lookup3, frame.at(0x2Cu), frame.at(0xEu), 0x10u});
        put(rt, self + 0x88u, word(rt, frame.at(0x6Cu)));
        call(rt, ctx, 0x08BAEF98u, {self + 0x8Cu, frame.at(0x70u)});
        release_shared(rt, ctx, word(rt, frame.at(0x70u)));
        release_string(rt, ctx, frame.at(0x2Cu), frame.at(6u));
        call(rt, ctx, 0x08AC032Cu, {self, self + 0x3Cu, word(rt, self + 0x88u), 0x110u});
        put(rt, self + 4u, 0x69u);
        call(rt, ctx, 0x08AC0388u, {self, frame.at(0x7Cu)});
        return;
    }
    if (word(rt, self + 0x80u) != 0u) {
        assign_pair(rt, ctx, self + 0x88u, word(rt, self + 0x80u), self + 0x8Cu, word(rt, self + 0x84u));
        wait_path(rt, ctx, self, frame);
        return;
    }
    call_virtual_at(rt, ctx, self, 0xCu, {self, frame.at(0x7Cu)});
    put(rt, self + 4u, 0x9Cu);
    const u32 lookup2 = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x28u), word(rt, 0x08CE1294u), frame.at(0xDu)});
    put(rt, frame.at(0x5Cu), 0x08BD0C84u);
    put(rt, frame.at(0x60u), 0u);
    call(rt, ctx, 0x08BD0978u, {lookup2, frame.at(0x28u), frame.at(0x5Cu), self});
    release_string(rt, ctx, frame.at(0x28u), frame.at(5u));
}

// State 0x9C (0x08BD17E8): the same key 0x08CE1294 read again; a non-empty answer turns the step over to the pair at
// +0x80 / +0x84, which then goes on into the wait path.
void state_0x9C(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x24u), word(rt, 0x08CE1294u), frame.at(0xCu)});
    call(rt, ctx, 0x08BC17C8u, {frame.at(0xA4u), lookup, frame.at(0x24u)});
    const u32 byte = byte_u(rt, frame.at(0xA4u));
    const u32 value = word(rt, frame.at(0xA8u));
    const u32 ctrl = word(rt, frame.at(0xACu));
    put8(rt, self + 0x7Cu, byte);
    put(rt, self + 0x80u, value);
    assign_control(rt, ctx, self + 0x84u, ctrl);
    release_shared(rt, ctx, ctrl);
    release_string(rt, ctx, frame.at(0x24u), frame.at(4u));
    ctx.gpr[2] = byte_u(rt, self + 0x7Cu);
    if (ctx.gpr[2] != 0u) return;
    if (word(rt, self + 0x80u) == 0u) return;
    assign_pair(rt, ctx, self + 0x88u, word(rt, self + 0x80u), self + 0x8Cu, word(rt, self + 0x84u));
    wait_path(rt, ctx, self, frame);
}

// State 0xBC (0x08BD1D34): with *(this + 8) -> +0xA8 clear, its word +0xB8 goes to +0x90 and the key 0x08CE1290 is
// looked up with it; the answer becomes the pair at +0x94 / +0x98, the state moves to 0xCD and func_08AC0448 runs.
void state_0xBC(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 other = word(rt, self + 8u);
    const u32 pending = word(rt, other + 0xA8u);
    ctx.gpr[2] = other + 0xA8u;  // the addiu in the branch's delay slot, which the epilogue returns
    if (pending != 0u) return;
    put(rt, self + 0x90u, word(rt, other + 0xB8u));
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x1Cu), word(rt, 0x08CE1290u), frame.at(0xAu)});
    call(rt, ctx, 0x08BC728Cu, {frame.at(0x44u), lookup, frame.at(0x1Cu), word(rt, self + 0x90u), 0x80u});
    put(rt, frame.at(0x4Cu), word(rt, frame.at(0x44u)));
    put(rt, frame.at(0x50u), word(rt, frame.at(0x48u)));
    const u32 ctrl = word(rt, frame.at(0x50u));
    if (ctrl != 0u) count_up(rt, ctx, ctrl + 4u);
    put(rt, self + 0x94u, word(rt, frame.at(0x4Cu)));
    call(rt, ctx, 0x08BAEF98u, {self + 0x98u, frame.at(0x50u)});
    release_shared(rt, ctx, word(rt, frame.at(0x50u)));
    release_shared(rt, ctx, word(rt, frame.at(0x48u)));
    release_string(rt, ctx, frame.at(0x1Cu), frame.at(2u));
    put(rt, self + 4u, 0xCDu);
    call(rt, ctx, 0x08AC0448u, {self, word(rt, self + 0x94u), word(rt, self + 0x90u), frame.at(0x7Cu)});
}

// State 0xCD (0x08BD1EF8): with *(this + 8) -> +0xA8 clear, func_0890153C(this->+0x94) runs, +0x9C / +0xA0 are cleared
// (the old control block released) and the record is written out.
void state_0xCD(Runtime &rt, AllegrexContext &ctx, u32 self) {
    ctx.gpr[2] = word(rt, self + 8u);
    if (word(rt, ctx.gpr[2] + 0xA8u) != 0u) return;
    call(rt, ctx, 0x0890153Cu, {word(rt, self + 0x94u)});
    const u32 ctrl = word(rt, self + 0xA0u);
    put(rt, self + 0x9Cu, 0u);
    put(rt, self + 0xA0u, 0u);
    release_shared(rt, ctx, ctrl);
    write_record(rt, ctx, self);
}

// State 0xE7 (0x08BD2034): the key 0x08CE1290 read into +0x7C / +0x80 / +0x84; the wait that follows takes the pending
// pair and writes the record, a non-empty answer ends the step.
void state_0xE7(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    call(rt, ctx, 0x08B93CD8u, {frame.at(0x14u), word(rt, 0x08CE1290u), frame.at(8u)});
    call(rt, ctx, 0x08BC17C8u, {frame.at(0x8Cu), lookup, frame.at(0x14u)});
    const u32 byte = byte_u(rt, frame.at(0x8Cu));
    const u32 value = word(rt, frame.at(0x90u));
    const u32 ctrl = word(rt, frame.at(0x94u));
    put8(rt, self + 0x7Cu, byte);
    put(rt, self + 0x80u, value);
    assign_control(rt, ctx, self + 0x84u, ctrl);
    release_shared(rt, ctx, ctrl);
    release_string(rt, ctx, frame.at(0x14u), frame.at(0u));
    ctx.gpr[2] = byte_u(rt, self + 0x7Cu);
    if (ctx.gpr[2] != 0u) return;
    if (word(rt, self + 0x80u) == 0u) return;
    take_pending_pair(rt, ctx, self, frame);
    write_record(rt, ctx, self);
}

// State 0x69 (0x08BD1068): one reported step. The record at +0x18 says what it holds: its word +0x14 is the step
// (u16 +2 = 1 takes func_089625E0's answer into a counted block at +0x88 and pushes it into the holder's vector, any
// other mode allocates `item` under the owner's lock into +0x110 / +0x114). Without a record the store is restarted
// (func_08905D18, func_089061D0) and the wait path runs.
void state_0x69(Runtime &rt, AllegrexContext &ctx, u32 self, GuestFrame &frame) {
    const u32 report = word(rt, self + 0x18u);
    if (report == 0u) {
        ctx.gpr[2] = word(rt, self + 8u);
        if (word(rt, ctx.gpr[2] + 0xA8u) != 0u) return;
        call(rt, ctx, 0x08905D18u, {word(rt, self + 0x88u)});
        call(rt, ctx, 0x089061D0u, {word(rt, self + 0x88u)});
        const u32 ctrl = word(rt, self + 0xA0u);
        put(rt, self + 0x9Cu, 0u);
        put(rt, self + 0xA0u, 0u);
        release_shared(rt, ctx, ctrl);
        wait_path(rt, ctx, self, frame);
        return;
    }
    const u32 info = word(rt, report + 0x14u);
    if (static_cast<std::uint16_t>(rt.memory().load16(info + 2u)) == 1u) {
        const u32 entry = call(rt, ctx, 0x089624F4u, {word(rt, self + 0x38u) + 0x10u});
        const u32 first = word(rt, entry);
        if (first == 0u) {
            put(rt, frame.at(0x84u), 0u);
            put(rt, frame.at(0x88u), 0u);
        } else {
            const u32 step = word(rt, report + 0x14u);
            const u32 value = call(rt, ctx, 0x089625E0u, {first, word(rt, step + 0xCu), word(rt, step + 4u)});
            make_control_block(rt, ctx, 0x08CC2FA8u, value, word(rt, entry), word(rt, entry + 4u), frame.at(0x84u),
                               frame.at(0x88u), 0x0896264Cu);
        }
        const u32 link = word(rt, word(rt, report + 0x14u) + 8u);
        put(rt, link, word(rt, frame.at(0x84u)));
        const u32 holder = word(rt, self + 0x88u);
        const u32 vector = holder + 0x118u;
        const u32 end = word(rt, vector + 4u);
        if (end == word(rt, vector + 8u)) {
            call(rt, ctx, 0x08BC09ECu, {vector, word(rt, holder + 0x11Cu), frame.at(0x84u)});
        } else {
            if (end != 0u) {
                put(rt, end, word(rt, frame.at(0x84u)));
                const u32 pushed = word(rt, frame.at(0x88u));
                put(rt, end + 4u, pushed);
                if (pushed != 0u) count_up(rt, ctx, pushed + 4u);
            }
            put(rt, vector + 4u, end + 8u);
        }
        call(rt, ctx, 0x08AC0584u, {self, word(rt, word(rt, report + 0x14u) + 8u), 1u});
        release_shared(rt, ctx, word(rt, frame.at(0x88u)));
        call_virtual_at(rt, ctx, self, 0xCu, {self, frame.at(0x7Cu)});
        return;
    }
    const u32 holder = word(rt, self + 0x88u);
    const u32 lookup = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 0x10u});
    const u32 owner = word(rt, lookup);
    const u32 instruction = word(rt, info + 0xCu);
    if (owner == 0u) {
        put(rt, frame.at(0x64u), 0u);
        put(rt, frame.at(0x68u), 0u);
    } else {
        call(rt, ctx, 0x08B34888u, {owner + 0x6Cu});
        const u32 value = call(rt, ctx, 0x08B2CB18u, {owner + 8u, instruction, 0x80u});
        call(rt, ctx, 0x08B34B24u, {owner + 0x6Cu});
        make_control_block(rt, ctx, 0x08CC2F90u, value, word(rt, lookup), word(rt, lookup + 4u), frame.at(0x64u),
                           frame.at(0x68u), 0x08BBD3B4u);
    }
    put(rt, holder + 0x110u, word(rt, frame.at(0x64u)));
    call(rt, ctx, 0x08BAEF98u, {holder + 0x114u, frame.at(0x68u)});
    release_shared(rt, ctx, word(rt, frame.at(0x68u)));
    put(rt, word(rt, word(rt, report + 0x14u) + 8u), word(rt, word(rt, self + 0x88u) + 0x110u));
    call(rt, ctx, 0x08AC0584u, {self, word(rt, word(rt, word(rt, report + 0x14u) + 8u)), 0u});
    call_virtual_at(rt, ctx, self, 0xCu, {self, frame.at(0x7Cu)});
}

void func_08BD0C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xF0u);
    // 0x08BD0C84: {data at +0x7C, control at +0x80} = a counted pair from this + 0x20 / +0x24, then vtable slot 0xC.
    call(rt, ctx, 0x08BD0310u, {frame.at(0x7Cu), self});
    call_virtual_at(rt, ctx, self, 0xCu, {self, 0u});
    const u32 state = word(rt, self + 4u);
    switch (state) {
    case 0x00u: state_0x00(rt, ctx, self, frame); break;
    case 0x69u: state_0x69(rt, ctx, self, frame); break;
    case 0x9Cu: state_0x9C(rt, ctx, self, frame); break;
    case 0xBCu: state_0xBC(rt, ctx, self, frame); break;
    case 0xCDu: state_0xCD(rt, ctx, self); break;
    case 0xE7u: state_0xE7(rt, ctx, self, frame); break;
    default:
        // 0x08BD0CF8 / 0x08BD0D18: the constant the comparison chain left in v0 is what the epilogue returns (`slti`
        // at 0x08BD0CE4 is a signed comparison).
        ctx.gpr[2] = static_cast<std::int32_t>(state) < 0x9D ? 0x69u : 0xBCu;
        break;
    }
    release_shared(rt, ctx, word(rt, frame.at(0x80u)));
}
} // namespace
} // namespace new_batch_main_361
} // namespace gt::game

#define MAIN361(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_361::name, gt::ReturnKind::kind)
// MAIN361(0x08BD0C84u, func_08BD0C84, Word);  // dropped 2026-12-11: with every function installed the time-trial and
// race loading crashes inside it (store to guest 0x100; GT_DECOMP_ONLY with it alone crashes save_replay_tt too), and its
// only check was one synthetic case; back to the recompiled original until it is re-done against the asm
