// Main-session batch 1080: GT's inflate front end (gzip/custom header, stored/fixed/dynamic block setup), 0x08B25968.
// The object (a0) is a bit reader: +4 bit buffer, +8 input ptr, +0xC input end, +0x10 window, +0x18 output ptr, +0x1C output end,
// +0x20 s16 bit count (negative = missing bits), +0x22 u16 window position, +0x24 huffman table memory, +0x28 header flag byte;
// vtable slot 2 refills the input, slot 3 flushes the output. The asm keeps the reader in registers and spills it around each call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1080 {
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

constexpr u32 kBuildTable = 0x08B24DF8u;
constexpr u32 kDecodeBlock = 0x08B2531Cu;
constexpr u32 kOrderTable = 0x08CE0C50u;
constexpr u32 kLengthBase = 0x08CE0BD4u;
constexpr u32 kDistBase = 0x08CE0B5Cu;

struct Reader {
    Runtime &rt;
    AllegrexContext &ctx;
    u32 obj;
    u32 buf = 0, ptr = 0, end = 0, window = 0, out = 0, out_end = 0;
    s32 count = 0;
    u32 wpos = 0;

    u32 u16at(u32 a) { return rt.memory().load16(a); }
    void reload() {
        buf = word(rt, obj + 4u);
        ptr = word(rt, obj + 8u);
        end = word(rt, obj + 0xCu);
        window = word(rt, obj + 0x10u);
        out = word(rt, obj + 0x18u);
        out_end = word(rt, obj + 0x1Cu);
        count = static_cast<std::int16_t>(u16at(obj + 0x20u));
        wpos = u16at(obj + 0x22u);
    }
    void spill() {
        put(rt, obj + 4u, buf);
        put(rt, obj + 8u, ptr);
        put(rt, obj + 0xCu, end);
        put(rt, obj + 0x18u, out);
        put(rt, obj + 0x1Cu, out_end);
        rt.memory().store16(obj + 0x20u, static_cast<std::uint16_t>(count));
        rt.memory().store16(obj + 0x22u, static_cast<std::uint16_t>(wpos));
    }
    void call_slot(u32 slot) { call(rt, ctx, word(rt, word(rt, obj) + slot * 4u), {obj}); }
    // count was negative and has had 16 added: take the next halfword (asking the input to refill when it is used up).
    void top_up() {
        if (ptr == end) {
            spill();
            call_slot(2u);
            reload();
        }
        buf |= u16at(ptr) << (static_cast<u32>(count) & 31u);
        ptr += 2u;
    }
    void drop(u32 bits) {
        buf >>= (bits & 31u);
        count -= static_cast<s32>(bits);
        if (count < 0) {
            count += 16;
            top_up();
        }
    }
    void flush() {
        spill();
        call_slot(3u);
    }
};

} // namespace
} // namespace new_batch_main_1080
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1080::name, gt::ReturnKind::kind)
