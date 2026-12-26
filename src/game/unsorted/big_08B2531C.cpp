// 0x08B2531C (a0 = stream object, a1 = literal/length table, a2 = distance table): a table-driven decoder (the "inflate codes"
// loop): literals go to the output (and the 32 KiB window), length/distance pairs copy from the window or from the output itself.
// Table entries are 4 bytes: halfword +0 value, signed byte +2 (> 0: sub-table with that many index bits, 0: literal or end of
// block, < 0: ~extra bits), byte +3 bits to drop. The stream object keeps its decoder state in registers in the original and writes
// it back around its two virtual calls: +8 refills the input (slot 2), +0xC flushes the output (slot 3). Field offsets of the object:
// +4 bit buffer, +8 input pointer, +0xC input end, +0x10 window base, +0x18 output pointer, +0x1C output end, +0x20 bit count (signed
// half), +0x22 window position. v0 = 1 at the end-of-block symbol, 0 on a bad code.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B2531C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The decoder state of 0x08B2531C: a stream object whose fields the original keeps in registers and writes back around its two
// virtual calls (+8: refill the input, +0xC: flush the output window). Field offsets of the object: +4 bit buffer, +8 input pointer,
// +0xC input end, +0x10 window base, +0x18 output pointer, +0x1C output end, +0x20 bit count (signed half), +0x22 window position.
struct Stream {
    Runtime &rt;
    AllegrexContext &ctx;
    u32 self;
    u32 bits = 0, input = 0, input_end = 0, window = 0, output = 0, output_end = 0;
    s32 count = 0;
    u32 position = 0;

    void load() {
        bits = word(rt, self + 4u);
        input = word(rt, self + 8u);
        input_end = word(rt, self + 0xCu);
        window = word(rt, self + 0x10u);
        output = word(rt, self + 0x18u);
        output_end = word(rt, self + 0x1Cu);
        count = signed_half(rt, self + 0x20u);
        position = half_at(rt, self + 0x22u);
    }
    // Writes the registers back, calls the virtual at `slot` of the object's table, and reads the fields again.
    void call_virtual(u32 slot, bool refill) {
        const u32 table = word(rt, self);
        put(rt, self + 4u, bits);
        if (refill) {
            put(rt, self + 0xCu, input_end);
            put(rt, self + 0x18u, output);
            put(rt, self + 0x1Cu, output_end);
            put_half(rt, self + 0x20u, static_cast<u32>(count));
            put_half(rt, self + 0x22u, position);
            put(rt, self + 8u, input_end);
        } else {
            put(rt, self + 8u, input);
            put(rt, self + 0xCu, input_end);
            put(rt, self + 0x1Cu, output_end);
            put_half(rt, self + 0x20u, static_cast<u32>(count));
            put_half(rt, self + 0x22u, position);
            put(rt, self + 0x18u, output_end);
        }
        call_indirect(rt, ctx, word(rt, table + slot), {self});
        load();
    }
    // Drops `n` bits and refills the buffer with the next input halfword when the count went negative.
    void drop(u32 n) {
        count -= static_cast<s32>(n);
        bits >>= (n & 31u);
        if (count < 0) {
            count += 16;
            if (input == input_end) call_virtual(8u, true);
            bits |= half_at(rt, input) << (static_cast<u32>(count) & 31u);
            input += 2u;
        }
    }
    void flush_if_full() {
        if (output == output_end) call_virtual(0xCu, false);
    }
    // The state the end-of-block exit leaves in the object.
    void store_final() {
        put_half(rt, self + 0x22u, position);
        put(rt, self + 4u, bits);
        put(rt, self + 8u, input);
        put(rt, self + 0xCu, input_end);
        put(rt, self + 0x18u, output);
        put(rt, self + 0x1Cu, output_end);
        put_half(rt, self + 0x20u, static_cast<u32>(count));
    }
};
} // namespace
} // namespace big_08B2531C
} // namespace gt::game

