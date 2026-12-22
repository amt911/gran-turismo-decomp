// shape_batch_26: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_26 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Registers the script methods and properties of one object class after building its base name.
void func_08A22E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_string, 0x08CAAA84u, frame.at(1u)});
    call_indirect(rt, ctx, base_setup, {self, name_string});
    const u32 data = word(rt, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    const u32 held = call(rt, ctx, 0x08A76A94u);
    if (held != 0u) call(rt, ctx, 0x08A5BA08u, {held});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, held);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A2240Cu});
    const auto method = [&](u32 name, u32 code) { call(rt, ctx, 0x08B878E8u, {self, name, code, code}); };
    const auto property = [&](u32 name, u32 code) { call(rt, ctx, 0x08B87108u, {self, name, code}); };
    method(0x08CAAADCu, 0x08A224C8u);
    method(0x08CAAAF0u, 0x08A225B0u);
    method(0x08CAAB08u, 0x08A22698u);
    method(0x08CAAB1Cu, 0x08A22210u);
    method(0x08CAAB30u, 0x08A22780u);
    method(0x08CAAB4Cu, 0x08A22868u);
    method(0x08CAAB5Cu, 0x08A22950u);
    method(0x08CAAB6Cu, 0x08A22A38u);
    method(0x08CAAB80u, 0x08A22B20u);
    method(0x08CAAB94u, 0x08A22C08u);
    property(0x08CAABA4u, 0x08A22090u);
    method(0x08CAABB8u, 0x08A235F8u);
    method(0x08CAABC8u, 0x08A22E28u);
    method(0x08CAABDCu, 0x08A22E18u);
    method(0x08CAABF0u, 0x08A22E08u);
    property(0x08CAAC04u, 0x08A233B0u);
    property(0x08CAAC1Cu, 0x08A23118u);
    property(0x08CAAC34u, 0x08A21ED4u);
    property(0x08CAAC3Cu, 0x08A21EDCu);
}

// Registers the script methods and properties of another object class.
void func_08836544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_string, 0x08C9B7B8u, frame.at(1u)});
    call_indirect(rt, ctx, base_setup, {self, name_string});
    const u32 data = word(rt, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    const u32 held = call(rt, ctx, 0x08A76A94u);
    if (held != 0u) call(rt, ctx, 0x08A5BA08u, {held});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, held);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08835DDCu});
    const auto method = [&](u32 name, u32 code) { call(rt, ctx, 0x08B878E8u, {self, name, code, code}); };
    const auto property = [&](u32 name, u32 code) { call(rt, ctx, 0x08B86FB0u, {self, name, code}); };
    property(0x08C9B810u, 0x088359E0u);
    property(0x08C9B82Cu, 0x0883728Cu);
    property(0x08C9B840u, 0x0883712Cu);
    method(0x08C9B854u, 0x08835C58u);
    method(0x08C9B85Cu, 0x08835E1Cu);
    method(0x08C9B86Cu, 0x08835F04u);
    method(0x08C9B87Cu, 0x08835F8Cu);
    method(0x08C9B88Cu, 0x08836014u);
    method(0x08C9B8A4u, 0x0883609Cu);
    method(0x08C9B8BCu, 0x088362A0u);
    method(0x08C9B8CCu, 0x08836538u);
    method(0x08C9B8DCu, 0x08836294u);
    method(0x08C9B8ECu, 0x0883652Cu);
    method(0x08C9B8FCu, 0x08837120u);
    method(0x08C9B90Cu, 0x08836288u);
    method(0x08C9B920u, 0x08836520u);
    method(0x08C9B934u, 0x0883627Cu);
    method(0x08C9B948u, 0x08836514u);
    method(0x08C9B95Cu, 0x08837114u);
    property(0x08C9B970u, 0x08836844u);
}

// istream >> char*: reads one word into `out`, honouring the stream's width, and sets eof/fail bits.
void func_08C561C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    u32 out = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x30u);
    const auto ios = [&]() { return stream + word(rt, word(rt, stream) - 0xCu); };
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    u32 state = 0u;
    s32 count = 0;
    if (rt.memory().load8(frame.at(0u)) == 0u) {
        state = 4u;
    } else {
        const u32 base = ios();
        s32 width = static_cast<s32>(word(rt, base + 8u));
        if (width <= 0) width = 0x7FFFFFFF;
        const u32 locale = frame.at(4u);
        call(rt, ctx, 0x08B5C450u, {locale, base + 0x6Cu});
        const u32 ctype = call(rt, ctx, 0x08B64C80u, {locale});
        call(rt, ctx, 0x08B5D34Cu, {locale});
        const u32 buffer = word(rt, ios() + 0x78u);
        const auto peek = [&]() -> u32 {
            const u32 next = word(rt, buffer + 8u);
            if (next < word(rt, buffer + 0xCu)) return rt.memory().load8(next);
            return call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x24u), {buffer});
        };
        const auto is_space = [&](u32 character) {
            const u32 table = word(rt, ctype + 0x18u);
            return (rt.memory().load8(table + (character & 0xFFu)) & 0x8u) != 0u;
        };
        u32 character = peek();
        const s32 limit = width - 1;
        if (limit <= 0) {
            state = character == 0xFFFFFFFFu ? 2u : 0u;
        } else if (character == 0xFFFFFFFFu) {
            state = 2u;
        } else if (!is_space(character)) {
            s32 stored = 1;
            for (;;) {
                rt.memory().store8(out, static_cast<std::uint8_t>(character));
                count = stored;
                const u32 next = word(rt, buffer + 8u);
                const bool buffered = next < word(rt, buffer + 0xCu);
                ++out;
                u32 taken = 0u;
                if (buffered) {
                    taken = rt.memory().load8(next);
                    put(rt, buffer + 8u, next + 1u);
                } else {
                    taken = call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x28u), {buffer});
                }
                character = taken == 0xFFFFFFFFu ? 0xFFFFFFFFu : peek();
                if (!(stored < limit)) {
                    state = character == 0xFFFFFFFFu ? 2u : 0u;
                    break;
                }
                if (character == 0xFFFFFFFFu) {
                    state = 2u;
                    break;
                }
                ++stored;
                if (is_space(character)) break;
            }
        }
        rt.memory().store8(out, 0u);
        put(rt, ios() + 8u, 0u);
        if (count == 0) state |= 4u;
    }
    if (state != 0u) {
        const u32 target = ios();
        call(rt, ctx, 0x08C54CFCu, {target, word(rt, target + 0x14u) | state});
    }
    ctx.gpr[2] = stream;
}

// Builds a 0x120-byte object with its lists and tuning defaults, then initialises its handle.
void func_08B04D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    const u32 requested = ctx.gpr[5];
    const u32 first = ctx.gpr[6] != 0u ? ctx.gpr[6] : 0x40u;
    const u32 wanted = ctx.gpr[7];
    u32 chosen = 0u;
    {
        const GuestFrame frame(ctx, 0x40u);
        const u32 self = call(rt, ctx, 0x08B62344u, {0x120u});
        u32 bytes = 0x100u;
        u32 entries = 0x40u;
        if (wanted != 0u) {
            entries = wanted;
            bytes = wanted << 2;
        }
        const auto half = [&](u32 offset) { rt.memory().store16(self + offset, 0xFFFFu); };
        const auto set = [&](u32 offset, u32 value) { put(rt, self + offset, value); };
        half(0xCu);
        half(0x1Cu);
        set(0x0u, 0u);
        set(0x4u, 0u);
        set(0x8u, 0u);
        half(0xEu);
        set(0x14u, self);
        set(0x10u, 0u);
        half(0x1Eu);
        set(0x24u, self);
        set(0x20u, 0u);
        set(0x30u, 0u);
        set(0x34u, 0u);
        set(0x2Cu, 0u);
        set(0x38u, 0u);
        set(0x3Cu, 0u);
        set(0x40u, 0u);
        set(0x48u, 0u);
        set(0x4Cu, 0u);
        set(0x44u, 0u);
        half(0x50u);
        half(0x52u);
        set(0x58u, self + 0x44u);
        set(0x54u, 0u);
        set(0x64u, 0u);
        set(0x68u, 0u);
        set(0x60u, 0u);
        half(0x6Cu);
        half(0x6Eu);
        set(0x74u, self + 0x60u);
        set(0x70u, 0u);
        set(0x7Cu, 0u);
        set(0x80u, 0u);
        set(0x84u, 0u);
        half(0x8Au);
        set(0x90u, self + 0x7Cu);
        half(0x9Au);
        set(0x8Cu, 0u);
        set(0xA0u, self + 0x7Cu);
        half(0x88u);
        set(0x9Cu, 0u);
        half(0x98u);
        set(0xA8u, 0u);
        set(0xACu, 0u);
        set(0xB0u, 0u);
        call(rt, ctx, 0x08C4A6B0u, {self, first});
        call(rt, ctx, 0x08C4A4ACu, {self + 0x2Cu, first});
        call(rt, ctx, 0x08C4A3B8u, {self + 0xA8u, entries});
        call(rt, ctx, 0x08C4A2C4u, {self + 0x38u, 2u});
        call(rt, ctx, 0x08C4A8F8u, {self + 0x44u, 0x20u});
        call(rt, ctx, 0x08C4A7CCu, {self + 0x60u, bytes});
        call(rt, ctx, 0x08C4A594u, {self + 0x7Cu, first});
        set(0xB4u, 0u);
        set(0xB8u, 0xC11CCCCDu);
        set(0xBCu, 0u);
        set(0xC0u, 0u);
        rt.memory().store8(self + 0xC4u, 0u);
        set(0xC8u, 0u);
        set(0xCCu, 0u);
        set(0xD0u, 0u);
        set(0xDCu, 0u);
        set(0xD8u, 0u);
        set(0xD4u, 0u);
        set(0xE0u, 0u);
        set(0xE8u, 0u);
        set(0xE4u, 0u);
        set(0xF4u, 0u);
        set(0xECu, 0u);
        set(0xF0u, 0u);
        set(0x11Cu, 0x3F000000u);
        set(0x108u, 5u);
        set(0x10Cu, 0x37D1B717u);
        set(0x110u, 0x3A9FB50Fu);
        set(0x118u, 0x3DCCCCCDu);
        set(0xF8u, 0u);
        set(0x114u, 0x3DCCCCCDu);
        put(rt, handle, self);
        if (rt.memory().load8(0x08D77330u) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {0x08D77330u}) != 0u) {
                put(rt, 0x08D77338u, 0x08CD79B0u);
                call(rt, ctx, 0x08B64494u, {0x08D77330u});
            }
        }
        put(rt, handle + 4u, 0x08D77338u);
        chosen = requested != 0u ? requested : 0x60u;
    }
    gt::tail_call(ctx, 0x08B039F8u, {handle, chosen, 0x10u});
}
// func_08B04D98 with other constants:
void func_08B05084(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    const u32 requested = ctx.gpr[5];
    const u32 first = ctx.gpr[6] != 0u ? ctx.gpr[6] : 0x40u;
    const u32 wanted = ctx.gpr[7];
    u32 chosen = 0u;
    {
        const GuestFrame frame(ctx, 0x40u);
        const u32 self = call(rt, ctx, 0x08B62344u, {0x120u});
        u32 bytes = 0x100u;
        u32 entries = 0x40u;
        if (wanted != 0u) {
            entries = wanted;
            bytes = wanted << 2;
        }
        const auto half = [&](u32 offset) { rt.memory().store16(self + offset, 0xFFFFu); };
        const auto set = [&](u32 offset, u32 value) { put(rt, self + offset, value); };
        half(0xCu);
        half(0x1Cu);
        set(0x0u, 0u);
        set(0x4u, 0u);
        set(0x8u, 0u);
        half(0xEu);
        set(0x14u, self);
        set(0x10u, 0u);
        half(0x1Eu);
        set(0x24u, self);
        set(0x20u, 0u);
        set(0x30u, 0u);
        set(0x34u, 0u);
        set(0x2Cu, 0u);
        set(0x38u, 0u);
        set(0x3Cu, 0u);
        set(0x40u, 0u);
        set(0x48u, 0u);
        set(0x4Cu, 0u);
        set(0x44u, 0u);
        half(0x50u);
        half(0x52u);
        set(0x58u, self + 0x44u);
        set(0x54u, 0u);
        set(0x64u, 0u);
        set(0x68u, 0u);
        set(0x60u, 0u);
        half(0x6Cu);
        half(0x6Eu);
        set(0x74u, self + 0x60u);
        set(0x70u, 0u);
        set(0x7Cu, 0u);
        set(0x80u, 0u);
        set(0x84u, 0u);
        half(0x8Au);
        set(0x90u, self + 0x7Cu);
        half(0x9Au);
        set(0x8Cu, 0u);
        set(0xA0u, self + 0x7Cu);
        half(0x88u);
        set(0x9Cu, 0u);
        half(0x98u);
        set(0xA8u, 0u);
        set(0xACu, 0u);
        set(0xB0u, 0u);
        call(rt, ctx, 0x08C4A6B0u, {self, first});
        call(rt, ctx, 0x08C4A4ACu, {self + 0x2Cu, first});
        call(rt, ctx, 0x08C4A3B8u, {self + 0xA8u, entries});
        call(rt, ctx, 0x08C4A2C4u, {self + 0x38u, 2u});
        call(rt, ctx, 0x08C4A8F8u, {self + 0x44u, 0x20u});
        call(rt, ctx, 0x08C4A7CCu, {self + 0x60u, bytes});
        call(rt, ctx, 0x08C4A594u, {self + 0x7Cu, first});
        set(0xB4u, 0u);
        set(0xB8u, 0xC11CCCCDu);
        set(0xBCu, 0u);
        set(0xC0u, 0u);
        rt.memory().store8(self + 0xC4u, 0u);
        set(0xC8u, 0u);
        set(0xCCu, 0u);
        set(0xD0u, 0u);
        set(0xDCu, 0u);
        set(0xD8u, 0u);
        set(0xD4u, 0u);
        set(0xE0u, 0u);
        set(0xE8u, 0u);
        set(0xE4u, 0u);
        set(0xF4u, 0u);
        set(0xECu, 0u);
        set(0xF0u, 0u);
        set(0x11Cu, 0x3F000000u);
        set(0x108u, 5u);
        set(0x10Cu, 0x37D1B717u);
        set(0x110u, 0x3A9FB50Fu);
        set(0x118u, 0x3DCCCCCDu);
        set(0xF8u, 0u);
        set(0x114u, 0x3DCCCCCDu);
        put(rt, handle, self);
        if (rt.memory().load8(0x08D77330u) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {0x08D77330u}) != 0u) {
                put(rt, 0x08D77338u, 0x08CD79B0u);
                call(rt, ctx, 0x08B64494u, {0x08D77330u});
            }
        }
        put(rt, handle + 4u, 0x08D77338u);
        chosen = requested != 0u ? requested : 0x60u;
    }
    gt::tail_call(ctx, 0x08B039F8u, {handle, chosen, 0x10u});
}

// Formats `count`'s time-like object into the string at `out` from three named parts of a source object.
void func_08818C38(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 holder = ctx.gpr[6];
    const GuestFrame frame(ctx, 0x70u);
    if (count <= 0) {
        const u32 empty = frame.at(8u);
        call(rt, ctx, 0x08A76AACu, {empty, 0x08CF6ED8u});
        if (out != empty) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, empty)});
        call(rt, ctx, 0x08A5B9ECu, {empty});
        return;
    }
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98D34u});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, source) + 0x3Cu), {source});
    const u32 result_string = frame.at(0x34u);
    const u32 packed = call(rt, ctx, 0x08B1B420u, {value});
    put(rt, frame.at(0x30u), packed);
    put(rt, frame.at(0x40u), packed);
    call(rt, ctx, 0x08A813F4u, {result_string});
    u32 target = word(rt, result_string);
    const auto append = [&](u32 name, u32 name_at, u32 text_at, u32 flag_at, u32 number_at, const auto &number, u32 release_at) {
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98E8Cu});
        const u32 table = word(rt, target);
        const u32 name_string = frame.at(name_at);
        const u32 text = frame.at(text_at);
        const u32 method = word(rt, table + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {name_string, name, frame.at(flag_at)});
        call(rt, ctx, 0x08A6D2D4u, {text, name_string});
        const u32 part = number();
        const u32 number_string = frame.at(number_at);
        call(rt, ctx, 0x08A85B1Cu, {number_string, part});
        call_indirect(rt, ctx, method, {target, text, number_string});
        call(rt, ctx, 0x08A5B9ECu, {number_string});
        call(rt, ctx, 0x08A5B9ECu, {text});
        const u32 data = word(rt, name_string);
        const u32 rep = data - 12u;
        if (rep != 0x08D74FD0u) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {rep, frame.at(release_at)});
            }
        }
    };
    append(0x08C98E94u, 0x28u, 0x2Cu, 5u, 0x24u,
           [&]() { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(frame.at(0x30u))))); }, 2u);
    target = word(rt, result_string);
    append(0x08C98E9Cu, 0x1Cu, 0x20u, 4u, 0x18u, [&]() { return static_cast<u32>(rt.memory().load8(frame.at(0x32u))); }, 1u);
    target = word(rt, result_string);
    append(0x08C98EA4u, 0x10u, 0x14u, 3u, 0xCu, [&]() { return static_cast<u32>(rt.memory().load8(frame.at(0x33u))); }, 0u);
    if (out != result_string) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, result_string)});
    call(rt, ctx, 0x08A5B9ECu, {result_string});
}

// Services one step of a streaming job: waits, decodes or clears a buffer and presents it; returns 0.
void func_08AEBD10(Runtime &rt, AllegrexContext &ctx) {
    const u32 job = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D41AD0u + 0x4u) == 1u) {
        const u32 status = call(rt, ctx, 0x08C7AB88u, {word(rt, job + 0x10u)});
        if (status == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 0x4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C92044u});
        } else {
            if ((word(rt, 0x08CDFB3Cu) & 0x1u) != 0u) {
                const u32 log = word(rt, 0x08CDFB40u);
                call(rt, ctx, 0x08AD83B8u, {log, 0x08C91F50u, 0x476u, 0x08C92064u, status});
            }
            put(rt, 0x08D41AD0u + 0x4u, 0u);
        }
    }
    if (word(rt, 0x08D41AD0u + 0x4u) == 0u) {
        call(rt, ctx, 0x08B82E54u, {word(rt, job + 0x14u), word(rt, job + 0x10u)});
        call(rt, ctx, 0x08B82EC4u, {word(rt, job + 0x14u), 0x8000u, 0x8000u});
        call(rt, ctx, 0x08B831BCu, {word(rt, job + 0x14u), 0u});
        if ((word(rt, 0x08CDFB3Cu) & 0x4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C9202Cu});
    }
    if (word(rt, 0x08D41AD0u + 0x90u) != 0u) {
        u32 side = 0u;
        do {
            const u32 size = word(rt, job + 0x10u);
            const u32 buffer = word(rt, job + 0x24u) + ((size * side) << 2);
            u32 filled = 1u;
            if (word(rt, job + 0x18u) != 0u) {
                call(rt, ctx, 0x08C7AC10u, {word(rt, job + 0x18u)});
                call(rt, ctx, 0x08C7A988u, {word(rt, job + 0x1Cu)});
            }
            u32 kind = word(rt, job + 0x4u);
            if (kind == 0u || kind == 2u) {
                if (word(rt, 0x08D41AD0u + 0x468u) != 0u) filled = call(rt, ctx, 0x08AEDD28u, {buffer, word(rt, job + 0x10u), 1u});
                filled = call(rt, ctx, 0x08AEFFE0u, {buffer, word(rt, job + 0x10u), filled});
                kind = word(rt, job + 0x4u);
            }
            if (kind < 2u && word(rt, 0x08D41AD0u + 0x498u) != 0u) {
                call(rt, ctx, 0x08AEC210u, {buffer, filled});
                filled = 0u;
            }
            if (filled != 0u) call(rt, ctx, 0x08B36018u, {buffer, 0u, word(rt, job + 0x10u) << 2});
            const u32 callback = word(rt, 0x08D41AD0u + 0x98u);
            if (callback != 0u) call_indirect(rt, ctx, callback, {buffer, word(rt, job + 0x10u)});
            call(rt, ctx, 0x08C7AAE0u);
            if (word(rt, 0x08D41AD0u + 0x4u) != 0u) {
                call(rt, ctx, 0x08C7AB90u, {0x8000u, buffer});
            } else {
                call(rt, ctx, 0x08B82F94u, {word(rt, job + 0x14u), 0x8000u, 0x8000u, buffer});
            }
            side ^= 1u;
        } while (word(rt, 0x08D41AD0u + 0x90u) != 0u);
    }
    const u32 mode = word(rt, 0x08D41AD0u + 0x4u);
    if (mode == 0u) {
        call(rt, ctx, 0x08B82F94u, {word(rt, job + 0x14u), 0x8000u, 0x8000u, 0u});
    } else if (mode == 1u) {
        call(rt, ctx, 0x08C7AB90u, {0x8000u, 0u});
        call(rt, ctx, 0x08C7AB98u);
    }
    if ((word(rt, 0x08CDFB3Cu) & 0x4u) != 0u) {
        const u32 now = call(rt, ctx, 0x08C7AA28u, {0u});
        call(rt, ctx, 0x08AD8464u, {0x08C92014u, now, word(rt, 0x08D41AD0u + 0x94u)});
    }
    ctx.gpr[2] = 0u;
}

// Draws every item of a list in a grid: measures the cell steps, then places and draws row by row.
void func_089CA94C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 painter = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x80u);
    if (call(rt, ctx, 0x089673F4u, {self}) == 0u) {
        call(rt, ctx, 0x08A01C30u, {self, painter});
        return;
    }
    const auto integer = [&](u32 offset) { return static_cast<float>(static_cast<s32>(word(rt, frame.at(offset)))); };
    const auto local = [&](u32 offset) { return float_at(rt, frame.at(offset)); };
    const auto set_local = [&](u32 offset, float value) { put_float(rt, frame.at(offset), value); };
    call(rt, ctx, 0x08A0D048u, {self, frame.at(0x20u), 0u, frame.at(0x24u), 0u});
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x08966DA4u, {self, frame.at(0x18u), frame.at(0x1Cu)});
    const s32 columns = static_cast<s32>(word(rt, self + 0x15Cu));
    float stretch_x = 0.0f;
    if (columns > 0) stretch_x = (local(0u) - local(0x18u)) / static_cast<float>(columns);
    const s32 rows = static_cast<s32>(word(rt, self + 0x160u));
    float stretch_y = 0.0f;
    if (rows > 0) stretch_y = (local(4u) - local(0x1Cu)) / static_cast<float>(rows);
    float x = integer(0x20u);
    float y = integer(0x24u);
    u32 item = word(rt, self + 0xF4u);
    const float gap_x = float_at(rt, self + 0x124u);
    const float gap_y = float_at(rt, self + 0x128u);
    if (item == 0u) {
        ctx.gpr[2] = static_cast<u32>(rows);
        return;
    }
    u32 column = 0u;
    u32 row = 0u;
    do {
        if (call(rt, ctx, 0x08A00448u, {self, item}) != 0u) {
            call(rt, ctx, 0x0896B7ACu, {item, frame.at(0u), frame.at(4u)});
            call(rt, ctx, 0x08966B20u, {item, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u)});
            float outer_x = integer(8u) + local(0u);
            float outer_y = integer(0x10u) + local(4u);
            outer_x += integer(0xCu);
            outer_y += integer(0x14u);
            set_local(0x18u, outer_x);
            set_local(0x1Cu, outer_y);
            call(rt, ctx, 0x08967380u, {item, frame.at(0x28u), frame.at(0x2Cu)});
            float width = float_at(rt, word(rt, self + 0x12Cu) + (column << 2));
            const std::uint8_t align_x = rt.memory().load8(word(rt, self + 0x144u) + column);
            float draw_x = x + integer(8u);
            if (align_x != 0u) {
                width += stretch_x;
                if (call(rt, ctx, 0x08966434u, {item}) != 0u) {
                    const u32 margin = word(rt, frame.at(8u)) + word(rt, frame.at(0xCu));
                    set_local(0u, width - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_x = x + psp_mul(width - local(0x18u), local(0x28u));
                }
            }
            const std::uint8_t align_y = rt.memory().load8(word(rt, self + 0x150u) + row);
            float height = float_at(rt, word(rt, self + 0x138u) + (row << 2));
            float draw_y = y + integer(0x10u);
            if (align_y != 0u) {
                height += stretch_y;
                if (call(rt, ctx, 0x08966370u, {item}) != 0u) {
                    const u32 margin = word(rt, frame.at(0x10u)) + word(rt, frame.at(0x14u));
                    set_local(4u, height - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_y = y + psp_mul(height - local(0x1Cu), local(0x2Cu));
                }
            }
            call_guest(rt, ctx, 0x08A0D124u, {self, item}, {draw_x, draw_y, local(0u), local(4u)});
            const float advance = width + gap_x;
            ++column;
            x += advance;
            if (column == word(rt, self + 0x120u)) {
                const float line = height + gap_y;
                ++row;
                column = 0u;
                y += line;
                x = integer(0x20u);
            }
        }
        call(rt, ctx, 0x08A01B7Cu, {self, painter, item});
        item = call(rt, ctx, 0x08968A38u, {item});
    } while (item != 0u);
    ctx.gpr[2] = 0u;
}

// Fills the string at `out` from the arguments: type 2 looks a value up by name, above 2 reads a course entry.
void func_0897A244(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 type = static_cast<s32>(ctx.gpr[6]);
    const u32 arguments = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x50u);
    const auto release = [&](u32 string_at, u32 scratch) {
        const u32 data = word(rt, string_at);
        const u32 rep = data - 12u;
        if (rep == 0x08D74FD0u) return;
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    };
    if (type == 2) {
        const u32 holder = frame.at(0x20u);
        call(rt, ctx, 0x089A354Cu, {holder, arguments});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3254u});
        const u32 table = call(rt, ctx, 0x089BD608u, {object});
        const u32 named = word(rt, arguments + 4u);
        const u32 key = word(rt, holder);
        const u32 second = arguments + 4u;
        if (named == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
        const u32 text = frame.at(0x1Cu);
        call_indirect(rt, ctx, word(rt, word(rt, named) + 0xCu), {text, named});
        const u32 found = call(rt, ctx, 0x089B4754u, {table, key, text});
        release(text, frame.at(4u));
        if (found != 0u) {
            const u32 name_string = frame.at(0x14u);
            const u32 value = frame.at(0x18u);
            call(rt, ctx, 0x08B85EB8u, {name_string, found, frame.at(6u)});
            call(rt, ctx, 0x08A6D2D4u, {value, name_string});
            if (out != value) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, value)});
            call(rt, ctx, 0x08A5B9ECu, {value});
            release(name_string, frame.at(3u));
        } else if (out != second) {
            call(rt, ctx, 0x08A5BAD8u, {out, word(rt, second)});
        }
        call(rt, ctx, 0x08A5B9ECu, {holder});
    } else if (type < 3) {
        ctx.gpr[2] = 1u;
    } else {
        const u32 holder = frame.at(0x10u);
        call(rt, ctx, 0x08969244u, {holder, arguments});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3260u});
        const u32 table = call(rt, ctx, 0x089BD608u, {object});
        call(rt, ctx, 0x08A5B9ECu, {holder});
        const u32 first = word(rt, arguments + 4u);
        const u32 courses = table + 0x120u;
        if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
        const u32 first_text = frame.at(0x20u);
        const u32 second_slot = arguments + 8u;
        call_indirect(rt, ctx, word(rt, word(rt, first) + 0xCu), {first_text, first});
        const u32 second = word(rt, arguments + 8u);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
        const u32 second_text = frame.at(0x24u);
        call_indirect(rt, ctx, word(rt, word(rt, second) + 0xCu), {second_text, second});
        const u32 found = call(rt, ctx, 0x08B488BCu, {courses, word(rt, first_text), word(rt, second_text)});
        if (found != 0u) {
            const u32 name_string = frame.at(8u);
            const u32 value = frame.at(0xCu);
            call(rt, ctx, 0x08B85EB8u, {name_string, found, frame.at(5u)});
            call(rt, ctx, 0x08A6D2D4u, {value, name_string});
            if (out != value) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, value)});
            call(rt, ctx, 0x08A5B9ECu, {value});
            release(name_string, frame.at(2u));
        } else if (second_slot != out) {
            call(rt, ctx, 0x08A5BAD8u, {out, word(rt, arguments + 8u)});
        }
        release(second_text, frame.at(1u));
        release(first_text, frame.at(0u));
    }
}

// Tests a moving point against the eight-sided outline: records the earliest edge crossing in the
// eight segments and, when the body asks for it, in the eight corner slots.
void func_088ABD7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 body = ctx.gpr[4];
    const u32 outline = ctx.gpr[5];
    const s32 link = static_cast<std::int16_t>(rt.memory().load16(body + 0xCu));
    u32 previous = body + 0x10u;
    if (link < 0) previous += static_cast<u32>(link) << 4;
    const float old_y = float_at(rt, previous + 8u);
    const float new_y = float_at(rt, body + 8u);
    const float old_x = float_at(rt, previous);
    const float from_y = -old_y;
    const float to_y = -new_y;
    const float to_x = float_at(rt, body);
    const float move_x = old_x - to_x;
    const float move_y = from_y - to_y;
    const float length = std::sqrt(psp_mul(move_x, move_x) + psp_mul(move_y, move_y));
    u32 segment = outline + 0x64u;
    for (u32 index = 0u; index < 8u; ++index, segment += 0x44u) {
        if (word(rt, segment + 0x20u) != 0u) continue;
        const float bx = float_at(rt, segment + 0x18u);
        const float by = float_at(rt, segment + 0x1Cu);
        const float side_end = psp_mul(move_x, by - to_y) - psp_mul(move_y, bx - to_x);
        if (0.0f <= side_end) continue;
        const float ax = float_at(rt, segment + 0x10u);
        const float ay = float_at(rt, segment + 0x14u);
        const float rel_x = ax - to_x;
        const float rel_y = ay - to_y;
        const float side_start = psp_mul(move_x, rel_y) - psp_mul(move_y, rel_x);
        if (side_start <= 0.0f) continue;
        const float edge_x = bx - ax;
        const float edge_y = by - ay;
        if (psp_mul(rel_y, edge_x) - psp_mul(rel_x, edge_y) < 0.0f) continue;
        const float at_old = psp_mul(edge_x, ay - from_y) - psp_mul(edge_y, ax - old_x);
        if (0.0f < at_old) continue;
        const float span = side_start - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_start / span;
        if (!(fraction < float_at(rt, segment + 0x28u))) continue;
        put_float(rt, segment + 0x28u, fraction);
        rt.memory().store8(segment + 0x24u, 1u);
        put(rt, segment + 0x34u, body);
        if (length == 0.0f) {
            put_float(rt, segment + 0x30u, 0.0f);
            put_float(rt, segment + 0x2Cu, 1.0f);
        } else {
            put_float(rt, segment + 0x2Cu, move_x / length);
            put_float(rt, segment + 0x30u, move_y / length);
        }
    }
    if ((rt.memory().load16(body + 0xEu) & 1u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 corner = outline + 0x64u;
    u32 last = outline + 0x240u;
    for (u32 index = 7u; index != 15u; ++index, last = corner, corner += 0x44u) {
        const float px = float_at(rt, last + 0x18u);
        const float py = float_at(rt, last + 0x1Cu);
        const float cx = float_at(rt, corner + 0x18u);
        const float cy = float_at(rt, corner + 0x1Cu);
        const float side_end = psp_mul(cx - px, to_y - py) - psp_mul(cy - py, to_x - px);
        if (side_end <= 0.0f) continue;
        const float qy = float_at(rt, last + 0x14u);
        const float qx = float_at(rt, last + 0x10u);
        const float dx = float_at(rt, corner + 0x10u);
        const float dy = float_at(rt, corner + 0x14u);
        const float point_x = to_x - qx;
        const float far_x = dx - qx;
        const float far_y = dy - qy;
        const float point_y = to_y - qy;
        const float side_far = psp_mul(far_x, point_y) - psp_mul(far_y, point_x);
        if (0.0f <= side_far) continue;
        const float near_x = px - qx;
        const float near_y = py - qy;
        const float top_x = cx - dx;
        const float top_y = cy - dy;
        const float first = psp_mul(far_y, near_x) - psp_mul(far_x, near_y);
        const float side_left = psp_mul(point_y, near_x) - psp_mul(point_x, near_y);
        const float side_right = psp_mul(top_x, to_y - dy) - psp_mul(top_y, to_x - dx);
        if (first < 0.0f) {
            if (0.0f < side_left) continue;
            if (0.0f < side_right) continue;
        }
        const float turn = psp_mul(far_y, top_x) - psp_mul(far_x, top_y);
        if (turn < 0.0f) {
            if (side_left < 0.0f) continue;
            if (side_right < 0.0f) continue;
        } else if (side_left < 0.0f) {
            continue;
        }
        if (0.0f < side_right) continue;
        const float span = side_far - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_far / span;
        const u32 slot = outline + 0x284u + (index & 7u) * 40u;
        if (fraction < float_at(rt, slot + 0x20u)) {
            put_float(rt, slot + 0x20u, fraction);
            put(rt, slot + 0x24u, body);
            rt.memory().store8(slot + 0x1Du, 1u);
        }
    }
    // The loop leaves the pointer to the last segment it looked at.
    ctx.gpr[2] = outline + 0x64u + 7u * 0x44u;
}

} // namespace shape_batch_26
} // namespace gt::game

#define SHAPE26(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_26::name, gt::ReturnKind::kind)
SHAPE26(0x08A22E38u, func_08A22E38, Void);
SHAPE26(0x08C561C8u, func_08C561C8, Word);
SHAPE26(0x08B04D98u, func_08B04D98, Word);
SHAPE26(0x08B05084u, func_08B05084, Word);
SHAPE26(0x08818C38u, func_08818C38, Void);
SHAPE26(0x08836544u, func_08836544, Void);
SHAPE26(0x08AEBD10u, func_08AEBD10, Word);
SHAPE26(0x089CA94Cu, func_089CA94C, Void);
SHAPE26(0x0897A244u, func_0897A244, Void);
SHAPE26(0x088ABD7Cu, func_088ABD7C, Void);
