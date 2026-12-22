// Functions behind imports that block or have side effects (walls-e4, draft). Hand-written from `tools.disasm`.
//
// 0x08906A44 / 0x0890703C (a0 = a {object, control block} pair, a1 = a name, a3 = pointer to a lock-holding owner): two
// identical bodies. An object of 0x15C bytes and its control block are made, then a task object of 0x88 bytes, a counted
// block holding the task and the owner, three lock / count / unlock rounds, the owner's count dropped three times, and the
// task started (0x08BD4A8C) before 0x0890A78C is called with the object's +0x144.
//
// 0x089377C4 (a0 = a builder, a1 = a name or 0): the name (or a default) and a suffix are appended to the text at +0xC, then
// the size word +4 is summed over 0x2C indexed parts, one part per byte of the text at 0x08CDDEF0 up to its first ',' and
// three more parts.
//
// 0x0892FDA0 (a0, a1 = kind 0..31, a2): 0x0892F95C answers a pair of words; each kind reads one field of the record that
// 0x08936584 fills.
//
// 0x08990D6C (a0 = self, a1 = other): sums the signed bytes between two cursors and splits a float into a whole step count
// and a remainder.
//
// 0x089ABDCC (a0 = object, a1 = pointer to a holder word): moves a held pointer under a lock and releases the old one.
//
// 0x089B14F0 (a0 = object, a1 = vector, a2): copies a vector under a lock and walks it backwards, building one handler per
// entry in a local map.
//
// 0x089C3E4C (a0 = object, a1 = stream): compares the object's name with a literal and, when equal, reads a 3x3 matrix.
//
// 0x089C9F24 (a0 = self, a1 = holder, a2 = name, a3 = flag byte): builds a path, opens it and runs the holder's virtuals.
//
// 0x089B7574 (a0 = object, a1 = text): a per-frame update of a scrolling control.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, address, arguments).v0;
}

// The virtual at `slot` of the object's table.
u32 call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    return call_indirect(rt, ctx, word(rt, table + slot), arguments);
}

constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kGameGlobal = 0x08CF68E8u;

// A reference-counted string's release: `data` points at the characters, the count sits at data - 4.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    if (data - 0xCu == kEmptyStringRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, allocator});
    }
}

// ---- 0x08906A44 / 0x0890703C ----

// ---- 0x0892FDA0 ----
void func_0892FDA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    const GuestResult pair = call_full(rt, ctx, 0x0892F95Cu, {source, kind, third});
    const u32 low = pair.v0;
    const u32 high = pair.v1;
    ctx.gpr[3] = 0xFFFFFFFFu;
    if ((low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) || kind >= 0x20u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = 0x08C8B1DCu;
    // Fills the record at sp + 0; false leaves v0 = -1.
    const auto fill = [&]() {
        const u32 manager = call(rt, ctx, 0x089363FCu, {});
        if (call(rt, ctx, 0x08936584u, {manager, 0u, low, high, frame.at(0u)}) != 0u) return true;
        ctx.gpr[2] = 0xFFFFFFFFu;
        return false;
    };
    const auto half = [&](u32 offset) {
        if (fill()) ctx.gpr[2] = rt.memory().load16(frame.at(offset));
    };
    switch (kind) {
    case 3u:
    case 10u:
        half(0xCu);
        break;
    case 11u:
        half(0x20u);
        break;
    case 13u:
    case 14u:
        if (fill()) ctx.gpr[2] = word(rt, frame.at(0u));
        break;
    case 1u:
    case 2u:
    case 4u:
    case 5u:
    case 21u:
    case 22u:
    case 23u:
    case 24u:
        half(0u);
        break;
    case 25u:
        half(0x38u);
        break;
    case 8u:
    case 27u:
        half(2u);
        break;
    case 15u:
    case 16u:
    case 17u:
    case 18u:
    case 19u:
    case 20u:
    case 28u:
        half(4u);
        break;
    case 31u:
        ctx.gpr[2] = 0x7530u;
        break;
    default:
        ctx.gpr[2] = 0xFFFFFFFFu;
        break;
    }
}

// ---- 0x08990D6C ----
s32 trunc_w_s(float value) {  // Allegrex trunc.w.s: toward zero, NaN/out of range -> 0x7FFFFFFF
    if (std::isnan(value) || value >= 2147483648.0f || value < -2147483648.0f) return INT32_MAX;
    return static_cast<s32>(value);
}

void func_08990D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const float saved_f20 = ctx.fpr[20];
    call(rt, ctx, 0x08990A1Cu, {self, other});
    const u32 count = call(rt, ctx, 0x089AD4B8u, {other});
    call(rt, ctx, 0x08983F74u, {self + 0x130u, other});
    u32 cursor = word(rt, self + 0x220u);
    u32 total = 0u;
    put(rt, frame.at(0u), cursor);
    if (cursor != word(rt, self + 0x224u)) {
        do {
            total += static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(cursor + self + 0x428u)));
            call(rt, ctx, 0x0898D9E8u, {self, frame.at(0u), 0x80u, 1u});
            cursor = word(rt, frame.at(0u));
        } while (cursor != word(rt, self + 0x224u));
    }
    put(rt, self + 0x4A8u, total);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    u32 global = word(rt, kGameGlobal);
    ctx.fpr[20] = 14.0f;
    const float divisor = psp_mul(float_at(rt, global + 0x68u) + 14.0f, float_at(rt, global + 0x24u));
    const s32 whole = trunc_w_s(float_at(rt, frame.at(0u)) / divisor);
    put(rt, self + 0x4ACu, static_cast<u32>(whole));
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    global = word(rt, kGameGlobal);
    const float steps = static_cast<float>(static_cast<s32>(word(rt, self + 0x4ACu)));
    const u32 mode = word(rt, self + 0x4B4u);
    const float factor = psp_mul(float_at(rt, global + 0x68u) + 14.0f, float_at(rt, global + 0x24u));
    put_float(rt, self + 0x4B0u, float_at(rt, frame.at(0u)) - psp_mul(steps, factor));
    if (mode == 0u) {
        call(rt, ctx, 0x0898DDB8u, {self});
    } else if (mode == 1u) {
        const u32 flag = rt.memory().load8(self + 0x4C0u);
        put_float(rt, self + 0x4B8u, float_at(rt, self + 0x4B8u) + static_cast<float>(static_cast<s32>(count)));
        if (flag != 0u) put(rt, self + 0x4BCu, count + word(rt, self + 0x4BCu));
        call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
        const float value = float_at(rt, frame.at(0u));
        ctx.fpr[12] = value;
        const GuestResult result = call_guest(rt, ctx, 0x0898DC1Cu, {self}, {value});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    call(rt, ctx, 0x08983440u, {self + 0x130u});
    call(rt, ctx, 0x089A8EB0u, {other});
    ctx.fpr[20] = saved_f20;
}

// ---- 0x089ABDCC ----
void func_089ABDCC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHeldLock = 0x08CF4ACCu;
    constexpr u32 kNullMessage = 0x08CA50ACu;
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 previous = frame.at(4u);
    const u32 slot = self + 0x68u;
    call(rt, ctx, 0x089A6A7Cu, {previous, holder});
    call(rt, ctx, kLock, {kHeldLock});
    if (previous != slot) call(rt, ctx, 0x08A5BAD8u, {previous, word(rt, self + 0x68u)});
    const u32 held = word(rt, frame.at(4u));
    if (held != 0u) rt.memory().store8(self + 0x6Cu, static_cast<std::uint8_t>(call(rt, ctx, 0x089A7120u, {held})));
    call(rt, ctx, 0x089A7644u, {frame.at(0u), 0u});
    if (slot != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, kUnlock, {kHeldLock});
    call(rt, ctx, 0x08B1C47Cu, {});
    u32 old = word(rt, frame.at(4u));
    if (old != 0u) {
        call(rt, ctx, 0x089A81C4u, {old, self});
        old = word(rt, frame.at(4u));
    }
    u32 next = word(rt, holder);
    if (next != 0u) {
        if (old == 0u) {
            call(rt, ctx, kAssert, {kNullMessage});
            next = word(rt, holder);
        }
        if (next == 0u) call(rt, ctx, kAssert, {kNullMessage});
        const u32 value = call(rt, ctx, 0x089A70D4u, {next});
        call(rt, ctx, 0x089A6C20u, {old, value});
    } else {
        if (old == 0u) call(rt, ctx, kAssert, {kNullMessage});
        call(rt, ctx, 0x089A6C20u, {old, 0u});
    }
    const u32 current = word(rt, frame.at(4u));
    if (current != 0u) call(rt, ctx, 0x089A71C8u, {current, self});
    call(rt, ctx, kLock, {kHeldLock});
    if (slot != previous) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(4u))});
    call(rt, ctx, kUnlock, {kHeldLock});
    call(rt, ctx, 0x08A5B9ECu, {previous});
}

// ---- 0x089C3E4C ----
void func_089C3E4C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kDefaults = 0x08C8CBDCu;
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x70u);
    const u32 name_at = frame.at(8u);
    const u32 literal_at = frame.at(4u);
    call(rt, ctx, 0x08B88F44u, {name_at, self + 4u});
    call(rt, ctx, 0x08B85EB8u, {literal_at, 0x08CA62FCu, frame.at(3u)});
    u32 name = word(rt, name_at);
    const u32 literal = word(rt, literal_at);
    const u32 name_length = word(rt, name - 0xCu);
    put(rt, frame.at(0xCu), name_length);
    const u32 literal_length = word(rt, literal - 0xCu);
    put(rt, frame.at(0x10u), literal_length);
    const u32 shortest = word(rt, literal_length < name_length ? frame.at(0x10u) : frame.at(0xCu));
    u32 difference = name_length - literal_length;
    const u32 order = call(rt, ctx, 0x08B36170u, {name, literal, shortest});
    if (order != 0u) difference = order;
    release_string(rt, ctx, literal, frame.at(2u));
    name = word(rt, name_at);
    release_string(rt, ctx, name, frame.at(1u));
    if (difference != 0u) return;

    const u32 token_at = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    put(rt, token_at, kEmptyStringRep + 0xCu);
    call(rt, ctx, 0x08987A74u, {stream, token_at});
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(rt, values + offset, word(rt, kDefaults + offset));
    u32 cursor = values;
    for (;;) {
        const u32 token = call(rt, ctx, 0x08987A74u, {stream, token_at});
        if (token == 0xFFFFFFFFu) {
            call(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
        if (token == '}') break;
        const GuestResult parsed = call_full(rt, ctx, 0x08B77BF4u, {word(rt, token_at)});
        call(rt, ctx, 0x08B71EC8u, {parsed.v0, parsed.v1});
        put(rt, cursor, std::bit_cast<u32>(ctx.fpr[0]));
        cursor += 4u;
        if (cursor == frame.at(0x3Cu)) {
            call(rt, ctx, 0x0898682Cu, {stream, 1u});
            break;
        }
    }
    // The nine values go transposed into the matrix the object points at (+0xC).
    u32 destination = 0u;
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            destination = word(rt, self + 0xCu) + row * 4u + column * 0xCu;
            put(rt, destination, word(rt, values + (row * 3u + column) * 4u));
        }
    }
    ctx.gpr[2] = destination;
    ctx.gpr[3] = frame.at(0x3Cu);
    release_string(rt, ctx, word(rt, token_at), frame.at(0u));
}

// ---- 0x089C9F24 ----
void func_089C9F24(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNoOwner = 0x08CA6384u;
    constexpr u32 kNoTarget = 0x08CA6378u;
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    // The holder's word, asserting when it is null.
    const auto target = [&]() {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, kAssert, {kNoTarget});
        return object;
    };
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA6680u, frame.at(2u)});
    call(rt, ctx, 0x089C8818u, {frame.at(8u), source, frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
    call(rt, ctx, 0x08B2E05Cu, {});
    u32 result = 0u;
    call(rt, ctx, 0x089C843Cu, {self});
    if (call(rt, ctx, 0x089C9CE4u, {frame.at(8u), holder}) != 0u) {
        const u32 owner = word(rt, self + 0x3Cu);
        if (owner == 0u) call(rt, ctx, kAssert, {kNoOwner});
        call(rt, ctx, 0x08A7CE50u, {owner, holder});
        call(rt, ctx, 0x089B47ECu, {target(), frame.at(8u)});
        u32 object = target();
        call_method(rt, ctx, object, 0x12Cu, {object});
        object = target();
        result = 1u;
        call_method(rt, ctx, object, 0x130u, {object});
        if (flag != 0u) {
            object = target();
            call_method(rt, ctx, object, 0x150u, {object, self});
        }
    }
    call(rt, ctx, 0x089C83A4u, {self});
    call(rt, ctx, 0x08B2E05Cu, {});
    release_string(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    ctx.gpr[2] = result;
}

}  // namespace
}  // namespace walls_e4
}  // namespace gt::game

GT_DECOMP(0x0892FDA0u, gt::game::walls_e4::func_0892FDA0, gt::ReturnKind::Word);
GT_DECOMP(0x08990D6Cu, gt::game::walls_e4::func_08990D6C, gt::ReturnKind::Word);
GT_DECOMP(0x089ABDCCu, gt::game::walls_e4::func_089ABDCC, gt::ReturnKind::Word);
GT_DECOMP(0x089C3E4Cu, gt::game::walls_e4::func_089C3E4C, gt::ReturnKind::Word);
GT_DECOMP(0x089C9F24u, gt::game::walls_e4::func_089C9F24, gt::ReturnKind::Word);
