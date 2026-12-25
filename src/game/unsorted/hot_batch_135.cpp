// Hot batch 135: functions only the routes that start from the user's finished save reach (spec
// docs/superpowers/specs/2026-10-23-savedata-routes-design.md), written by hand from `tools.disasm`; role words describe
// access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_135 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}

// Assigns the string `local` to *out (kAssign) unless out is the local itself, then destroys the local: the common
// ending of the string getters below.
void assign_and_destroy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t out, std::uint32_t local) {
    ctx.gpr[4] = out;
    if (out != local) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
}


// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep 0x08D74FD0, func_08B60804(&count, -1) steps the count
// and func_08B8542C(rep, frame) frees it when the old count was not positive. (As in hot_batch_128.)
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<std::int32_t>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, frame_base});
}

} // namespace

// A constant: 0x65.
void func_088A57F4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = 0x65u; }

// The object 8 bytes before the pointer.
void func_08B2A3B0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[4] - 8u; }

// A float constant from .rodata (0x08CF33CC); v0 keeps the address's high half, as the lui leaves it.
void func_08954AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.fpr[0] = float_at(rt, 0x08CF33CCu);
}

// Clears the word +0xEC and the byte +0xF0, then tail-jumps to func_08895AC4(self + 0xB4); v0 = self.
void func_0889605C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = self;
    put(rt, self + 0xECu, 0u);
    rt.memory().store8(self + 0xF0u, 0u);
    tail_call(ctx, 0x08895AC4u, {self + 0xB4u});
}

// func_08C24C48(a0, &local) and the local's first byte.
void func_08C24C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08C24C48u, {ctx.gpr[4], frame.at(0u)});
    ctx.gpr[2] = rt.memory().load8(frame.at(0u));
}

// func_08C3134C(a0, &local) and the local's word.
void func_08C31354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08C3134Cu, {ctx.gpr[4], frame.at(0u)});
    ctx.gpr[2] = word(rt, frame.at(0u));
}

// Reads 4 bytes through the stream's virtual slot 0x110 (self, &local, 4) and stores them in *a1 as a big-endian word
// (zero first, as the original). Two functions with this exact body: 0x08AA1B84 and 0x08AA1C2C.
void read_big_endian_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[6] = 4u;
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x110u);
    call_set(rt, ctx, ctx.gpr[2], {ctx.gpr[4], frame.at(0u), 4u});
    put(rt, out, 0u);
    std::uint32_t value = 0u;
    for (std::uint32_t i = 0; i < 4u; ++i) value = (value << 8u) | rt.memory().load8(frame.at(i));
    put(rt, out, value);
    ctx.gpr[2] = value;
    ctx.gpr[4] = value;
    ctx.gpr[3] = frame.at(4u);
    ctx.gpr[5] = frame.at(4u);
}

// The object at +4 (func_08A5BB7C reports 0x08CB30B0 when it is null), then a tail jump to `target`(object, a1).
void forward_checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t argument = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[4] = 0x08CB30B0u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    tail_call(ctx, target, {object, argument});
}
void func_08AA9288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C31344u); }
void func_08AA91F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3134Cu); }

// Constructor: vtable 0x08D74FDC, then func_08C313B4(a1, self); returns self.
void func_08C33360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, 0x08D74FDCu);
    call_set(rt, ctx, 0x08C313B4u, {ctx.gpr[5], self});
    ctx.gpr[2] = self;
}

// A string built by func_08A76AA0 into a local; assigned to *a2 (kAssign) unless a2 is that local, then destroyed.
void func_08C32874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    assign_and_destroy(rt, ctx, out, frame.at(0u));
}

// When the word +0x48 is set: func_08B2BB74(self), then a tail jump to func_08B2BB44(self).
void func_08B2BC5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x48u);
    if (ctx.gpr[2] == 0u) return;
    call_set(rt, ctx, 0x08B2BB74u, {self});
    tail_call(ctx, 0x08B2BB44u, {self});
}

// A new 0x20-byte object (func_08A5BC20(0x20, 4), constructed by func_08A44460) handed to func_08A76AB4(self, &it).
void func_08A44CCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x20u, 4u}).v0;
    call_set(rt, ctx, 0x08A44460u, {object});
    put(rt, frame.at(0u), object);
    call_set(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Constructor: base func_08A719F0(self, a1), vtable 0x08CD3B28, a string at +0x1C (func_08A76AA0), func_08A94CE8 at
// +0x20, the word +0x24 cleared, then a tail jump to func_08A93CC8(self, a1).
void func_08A93D24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t argument = ctx.gpr[5];
    call_set(rt, ctx, 0x08A719F0u, {self});
    put(rt, self, 0x08CD3B28u);
    ctx.gpr[2] = 0x08CD3B28u;
    call_set(rt, ctx, 0x08A76AA0u, {self + 0x1Cu});
    call_set(rt, ctx, 0x08A94CE8u, {self + 0x20u});
    put(rt, self + 0x24u, 0u);
    tail_call(ctx, 0x08A93CC8u, {self, argument});
}

// A new 0x28-byte object (func_08A5BC20(0x28, 4), constructed by func_08A93D24(it, a1)) handed to
// func_08A71E10(self, &it).
void func_08A9411C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x28u, 4u}).v0;
    call_set(rt, ctx, 0x08A93D24u, {object, argument});
    put(rt, frame.at(0u), object);
    call_set(rt, ctx, 0x08A71E10u, {self, frame.at(0u)});
}


// func_08817EBC with other constants:
void func_0881BC1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[5];
    std::uint32_t first, second;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x0881B068u, {}).v0;
        const std::uint32_t object = word(rt, holder);
        ctx.gpr[4] = 0x08C98EFCu;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xDCu);
        second = call_set(rt, ctx, ctx.gpr[2], {object, 0u}).v0;
    }
    tail_call(ctx, 0x0881B40Cu, {first, second});
}

// n = func_08B2A680(a2, a3, t0, 0) with f12 = 0x3EA770CA, f13 = 0x3F5BC524 (bit patterns); n < 0 gives 0, otherwise
// func_08B79A88(self, a2 + 8, n) and 1.
void func_08B2A7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[6];
    ctx.fpr[12] = std::bit_cast<float>(0x3EA770CAu);
    ctx.fpr[13] = std::bit_cast<float>(0x3F5BC524u);
    const auto n = static_cast<std::int32_t>(
        call_set(rt, ctx, 0x08B2A680u, {source, ctx.gpr[7], ctx.gpr[8], 0u}, {ctx.fpr[12], ctx.fpr[13]}).v0);
    std::uint32_t result = 0u;
    if (n >= 0) {
        call_set(rt, ctx, 0x08B79A88u, {self, source + 8u, static_cast<std::uint32_t>(n)});
        result = 1u;
    } else {
        ctx.gpr[4] = self;
        ctx.gpr[5] = source + 8u;
        ctx.gpr[6] = static_cast<std::uint32_t>(n);
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// *a1 = the string func_08A97A6C makes from (self's word +0x14 differs from virtual slot 0x4C of the object *a3)
// (func_08A5BB7C reports 0x08CB00F8 when that object is null).
void func_08A60168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t mine = word(rt, ctx.gpr[4] + 0x14u);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = 0x08CB00F8u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB00F8u});
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x4Cu);
    const std::uint32_t theirs = call_set(rt, ctx, ctx.gpr[2], {object}).v0;
    call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), (mine ^ theirs) != 0u ? 1u : 0u});
    assign_and_destroy(rt, ctx, out, frame.at(0u));
}

// Locals at +4 (built by func_08A9411C(it, a1)), +0xC (func_08AA9960(it, &+4)) and +8 (a string from func_08A76AAC with
// self at +0); func_08AAB0B4(&+0xC, &+8), then the locals are torn down in reverse.
void func_08A773B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x80u);
    const std::uint32_t holder = frame.at(4u), text = frame.at(8u), list = frame.at(0xCu);
    call_set(rt, ctx, 0x08A9411Cu, {holder});
    call_set(rt, ctx, 0x08AA9960u, {list, holder});
    put(rt, frame.at(0u), self);
    call_set(rt, ctx, 0x08A76AACu, {text, frame.at(0u)});
    call_set(rt, ctx, 0x08AAB0B4u, {list, text});
    call_set(rt, ctx, 0x08A5B9ECu, {text});
    call_set(rt, ctx, 0x08AA96B4u, {list});
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
}

// key = `lookup`(a1, &key); with no object *a2 yet, *a2 gets the string `make`(&local, key) (kAssign unless a2 is the
// local); with one, its virtual slot 0xF4(object, &string) gets `make`(&string, key). Two functions, two pairs.
void string_from_key(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lookup, std::uint32_t make) {
    const std::uint32_t out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, lookup, {ctx.gpr[5], frame.at(8u)});
    const std::uint32_t object = word(rt, out);
    if (object == 0u) {
        call_set(rt, ctx, make, {frame.at(4u), word(rt, frame.at(8u))});
        assign_and_destroy(rt, ctx, out, frame.at(4u));
        return;
    }
    const std::uint32_t method = word(rt, word(rt, object) + 0xF4u);
    ctx.gpr[2] = word(rt, object);
    call_set(rt, ctx, make, {frame.at(0u), word(rt, frame.at(8u))});
    call_set(rt, ctx, method, {object, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_08C325E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { string_from_key(rt, ctx, 0x08C31A58u, 0x08BE9040u); }
void func_08C32350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { string_from_key(rt, ctx, 0x08C319D8u, 0x08BF3BD0u); }

// Writes `length` bytes from `source` at `offset` in the growable buffer (data +0x14, capacity +0x18): when
// offset + length passes the capacity, a new block of that size (func_08B2B5E0) gets the old bytes (func_08B79A88) and
// func_08A44598(buffer, block, length, 1) adopts it; then a tail jump to func_08B79A88(data + offset, source, length).
void func_08A44614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t buffer = ctx.gpr[4];
    const std::uint32_t offset = ctx.gpr[5];
    const std::uint32_t source = ctx.gpr[6];
    const std::uint32_t length = ctx.gpr[7];
    const std::uint32_t needed = offset + length;
    const std::uint32_t capacity = word(rt, buffer + 0x18u);
    ctx.gpr[3] = capacity;
    ctx.gpr[4] = needed;
    ctx.gpr[2] = capacity < needed ? 1u : 0u;
    if (capacity < needed) {
        const std::uint32_t block = call_set(rt, ctx, 0x08B2B5E0u, {needed}).v0;
        call_set(rt, ctx, 0x08B79A88u, {block, word(rt, buffer + 0x14u), word(rt, buffer + 0x18u)});
        call_set(rt, ctx, 0x08A44598u, {buffer, block, length, 1u});
    }
    tail_call(ctx, 0x08B79A88u, {word(rt, buffer + 0x14u) + offset, source, length});
}

// A key string (empty, then func_08C32AAC(a1, &key)); with no object *a2, *a2 gets func_08A6D2D4(&local, &key) (kAssign
// unless a2 is the local); with one, its virtual slot 0xF4(object, &string) gets func_08A6D2D4(&string, &key). The key
// is released.
void func_08C33268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t key = frame.at(0xCu);
    put(rt, key, 0x08D74FDCu);
    call_set(rt, ctx, 0x08C32AACu, {ctx.gpr[5], key});
    const std::uint32_t object = word(rt, out);
    if (object == 0u) {
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(8u), key});
        assign_and_destroy(rt, ctx, out, frame.at(8u));
    } else {
        const std::uint32_t method = word(rt, word(rt, object) + 0xF4u);
        call_set(rt, ctx, 0x08A6D2D4u, {frame.at(4u), key});
        call_set(rt, ctx, method, {object, frame.at(4u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    }
    ctx.gpr[2] = word(rt, key);
    release_string(rt, ctx, key, frame.at(0u));
}

// A script native over a 16-bit field of the current entry (result a0, argc a2, argv a3). The context comes from
// func_088547C4(&local) (its object, func_08A5BB7C reporting 0x08C9D3BC when null, passed to func_08854678 and the local
// released). With arguments it sets the field of func_088A6608(context) to virtual slot 0x3C of the first argument
// (0x08C9D394 reported when null); without, it returns the field of func_088A65E8(context) as a value
// (func_08A85B1C(&local, field), kAssign to the result unless that is the local, the local released).
void half_field_native(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset, bool is_signed) {
    const std::uint32_t result = ctx.gpr[4];
    const auto argc = static_cast<std::int32_t>(ctx.gpr[6]);
    const std::uint32_t argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const auto context_of = [&](std::uint32_t local) {
        call_set(rt, ctx, 0x088547C4u, {local});
        const std::uint32_t object = word(rt, local);
        ctx.gpr[4] = 0x08C9D3BCu;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const std::uint32_t context = call_set(rt, ctx, 0x08854678u, {object}).v0;
        call_set(rt, ctx, 0x08A5B9ECu, {local});
        return context;
    };
    if (argc > 0) {
        const std::uint32_t context = context_of(frame.at(8u));
        const std::uint32_t entry = call_set(rt, ctx, 0x088A6608u, {context}).v0;
        const std::uint32_t argument = word(rt, argv);
        if (argument == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        ctx.gpr[3] = word(rt, argument);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
        const std::uint32_t value = call_set(rt, ctx, ctx.gpr[2], {argument}).v0;
        rt.memory().store16(entry + offset, static_cast<std::uint16_t>(value));
        return;
    }
    const std::uint32_t context = context_of(frame.at(4u));
    const std::uint32_t entry = call_set(rt, ctx, 0x088A65E8u, {context}).v0;
    const std::uint16_t raw = rt.memory().load16(entry + offset);
    const std::uint32_t field = is_signed ? static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(raw))) : raw;
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), field});
    assign_and_destroy(rt, ctx, result, frame.at(0u));
}
void func_08851760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x15Au, true); }
void func_08851864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x158u, false); }

// *result (built empty by func_08A76AA0) = func_08A57B54 over the entry the map at a1 + 0x38 finds for a3
// (func_08C1D1AC; the end is a1 + 0x3C, then nothing more): the entry's object +0x14 (func_08A5BB7C reports
// 0x08CAF594 when null), its word +0x10 plus a base (a2's word +0x1C, or else the word +0xC of the object at a2 + 0x18,
// 0x08CAF540 reported when null), and a2 + 0x18. Returns result.
void func_08A54A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t owner = ctx.gpr[5];
    const std::uint32_t source = ctx.gpr[6];
    const std::uint32_t key = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    call_set(rt, ctx, 0x08A76AA0u, {result});
    const std::uint32_t found = call_set(rt, ctx, 0x08C1D1ACu, {owner + 0x38u, key}).v0;
    if (found == owner + 0x3Cu) {
        ctx.gpr[2] = result;
        return;
    }
    const auto object_at = [&](std::uint32_t slot) {
        const std::uint32_t object = word(rt, slot);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
        return object;
    };
    const std::uint32_t offset = word(rt, object_at(found + 0x14u) + 0x10u);
    std::uint32_t base = word(rt, source + 0x1Cu);
    ctx.gpr[2] = base;
    if (base == 0u) {
        const std::uint32_t holder = word(rt, source + 0x18u);
        if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF540u});
        base = word(rt, holder + 0xCu);
        ctx.gpr[2] = base;
    }
    const std::uint32_t object = object_at(found + 0x14u);
    call_set(rt, ctx, 0x08A57B54u, {frame.at(0u), object + 0xCu, source + 0x18u, base + offset});
    assign_and_destroy(rt, ctx, result, frame.at(0u));
    ctx.gpr[2] = result;
}

// Seconds (a0:a1, 64-bit) to the date and time: t = seconds + 12 h; v0 = func_08B1B420(t / 86400) and
// v1 = func_08B1B6A8(t % 86400) (the 64-bit division routines func_08B6F518 and func_08B6FBA4). The original packs them
// through stack bytes field by field; every bit lands where it was.
void func_08B1B740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t low = ctx.gpr[4] + 0xA8C0u;
    const std::uint32_t high = ctx.gpr[5] + (low < ctx.gpr[4] ? 1u : 0u);
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t days = call_set(rt, ctx, 0x08B6F518u, {low, high, 0x15180u, 0u}).v0;
    const std::uint32_t date = call_set(rt, ctx, 0x08B1B420u, {days}).v0;
    const std::uint32_t seconds = call_set(rt, ctx, 0x08B6FBA4u, {low, high, 0x15180u, 0u}).v0;
    const std::uint32_t time = call_set(rt, ctx, 0x08B1B6A8u, {seconds}).v0;
    ctx.gpr[2] = date;
    ctx.gpr[3] = time;
}

// The object a source local holds after `fill`(&local) (func_08A5BB7C reports `report` when null), passed to `use`; the
// local is released. Shared by the script natives below.
std::uint32_t use_filled(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t local, std::uint32_t fill,
                         std::initializer_list<std::uint32_t> fill_arguments, std::uint32_t report, std::uint32_t use) {
    call_set(rt, ctx, fill, fill_arguments);
    const std::uint32_t object = word(rt, local);
    ctx.gpr[4] = report;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {report});
    const std::uint32_t value = call_set(rt, ctx, use, {object}).v0;
    call_set(rt, ctx, 0x08A5B9ECu, {local});
    return value;
}

// x = (float +8) * 6: func_08B53844 gets its fraction (x minus its truncation) in f12, and the truncation is returned.
void func_0889A57C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const float six = std::bit_cast<float>(0x40C00000u);
    const float scaled = psp_mul(float_at(rt, ctx.gpr[4] + 8u), six);
    const std::uint32_t whole = ctx.fpu_float_to_word(scaled, 1u);
    const float fraction = scaled - static_cast<float>(static_cast<std::int32_t>(whole));
    ctx.fpr[12] = fraction;
    call_set(rt, ctx, 0x08B53844u, {}, {fraction});
    ctx.gpr[2] = whole;
}

// out = virtual slot 0x9C(out, object, &key) of `object`, the key a new 0x18-byte node (func_08A5BC20(0x18, 4),
// func_08A76ACC, vtable 0x08CB6B88, a copy of the name at +0x14 via func_08A6972C) held by func_08A76AB4(&key, &node);
// the name is a temporary func_08A69B3C(&tmp, text) destroyed with func_08A69D68. tmp, holder and key are stack slots.
void attribute_by_name(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t text,
                       std::uint32_t out, std::uint32_t tmp, std::uint32_t holder, std::uint32_t key) {
    const std::uint32_t method = word(rt, word(rt, object) + 0x9Cu);
    call_set(rt, ctx, 0x08A69B3Cu, {tmp, text});
    const std::uint32_t node = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
    call_set(rt, ctx, 0x08A76ACCu, {node});
    put(rt, node, 0x08CB6B88u);
    call_set(rt, ctx, 0x08A6972Cu, {node + 0x14u, tmp});
    put(rt, holder, node);
    call_set(rt, ctx, 0x08A76AB4u, {key, holder});
    call_set(rt, ctx, 0x08A69D68u, {tmp});
    call_set(rt, ctx, method, {out, object, key});
    call_set(rt, ctx, 0x08A5B9ECu, {key});
}

// Reads the attribute named at 0x08C9E55C of the object *a1; when its virtual slot 0x3C is 0x65 (func_088A57F4), the
// attribute named at 0x08C9E564 goes, through its virtual slot 0xDC(it, 0), to func_088A6DE4(func_08854678(self), ...).
// The object and the attributes report 0x08C9E14C through func_08A5BB7C when null.
void func_088584A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const auto checked = [&](std::uint32_t object) {
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        return object;
    };
    const std::uint32_t first = frame.at(0x18u), second = frame.at(0x1Cu);
    attribute_by_name(rt, ctx, checked(word(rt, holder)), 0x08C9E55Cu, first, frame.at(8u), frame.at(0xCu), frame.at(0x14u));
    const std::uint32_t value = checked(word(rt, first));
    ctx.gpr[3] = word(rt, value);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    const std::uint32_t kind = call_set(rt, ctx, ctx.gpr[2], {value}).v0;
    const std::uint32_t wanted = call_set(rt, ctx, 0x088A57F4u, {}).v0;
    if (kind == wanted) {
        attribute_by_name(rt, ctx, checked(word(rt, holder)), 0x08C9E564u, second, frame.at(0u), frame.at(4u), frame.at(0x10u));
        const std::uint32_t context = call_set(rt, ctx, 0x08854678u, {self}).v0;
        const std::uint32_t other = checked(word(rt, second));
        ctx.gpr[3] = word(rt, other);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xDCu);
        const std::uint32_t data = call_set(rt, ctx, ctx.gpr[2], {other, 0u}).v0;
        call_set(rt, ctx, 0x088A6DE4u, {context, data});
        call_set(rt, ctx, 0x08A5B9ECu, {second});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {first});
}

// Batch 158: more members of the 0x08AA91F8 family (tools.family_rows), verified by synthetic cases.
void func_08AA8F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C313ACu); }
void func_08AA9028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3139Cu); }
void func_08AA90B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3138Cu); }
void func_08AA9158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3137Cu); }
void func_08AA9318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C31334u); }
void func_08AA93A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C31324u); }
void func_08AA9438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C24C48u); }
void func_08AA94C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3130Cu); }
void func_08AA9558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C312FCu); }
// Batch 160: more members of the 0x08851864 family (tools.family_rows), verified by synthetic cases.
void func_08851968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x134u, false); }
void func_08851A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x136u, false); }
void func_08852EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x108u, false); }
void func_08852FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Au, false); }
void func_088530C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Cu, false); }
void func_088531C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Eu, false); }
void func_088532CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x110u, false); }
void func_088533D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x112u, false); }
void func_088534D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x114u, false); }
void func_088535D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x116u, false); }
void func_088536DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x118u, false); }
void func_088537E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Au, false); }
void func_088538E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Cu, false); }
void func_088539E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Eu, false); }
void func_08853AEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x120u, false); }
} // namespace hot_batch_135
} // namespace gt::game

#define HOT135(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_135::name, gt::ReturnKind::kind)
HOT135(0x088A57F4u, func_088A57F4, Word);
HOT135(0x08B2A3B0u, func_08B2A3B0, Word);
HOT135(0x08954AE0u, func_08954AE0, Float);
HOT135(0x0889605Cu, func_0889605C, Word);
HOT135(0x08C24C50u, func_08C24C50, Word);
HOT135(0x08C31354u, func_08C31354, Word);
HOT135(0x08AA1B84u, read_big_endian_word, Word);
HOT135(0x08AA9288u, func_08AA9288, Void);
HOT135(0x08AA91F8u, func_08AA91F8, Void);
HOT135(0x08C33360u, func_08C33360, Word);
HOT135(0x08C32874u, func_08C32874, Void);
HOT135(0x08B2BC5Cu, func_08B2BC5C, Word);
HOT135(0x08A44CCCu, func_08A44CCC, Word);
HOT135(0x08A93D24u, func_08A93D24, Word);
HOT135(0x08A9411Cu, func_08A9411C, Word);
HOT135(0x0881BC1Cu, func_0881BC1C, Word);
HOT135(0x08B2A7ECu, func_08B2A7EC, Word);
HOT135(0x08A60168u, func_08A60168, Word);
HOT135(0x08A773B8u, func_08A773B8, Word);
HOT135(0x08C325E0u, func_08C325E0, Word);
HOT135(0x08C32350u, func_08C32350, Word);
HOT135(0x08A44614u, func_08A44614, Word);
HOT135(0x08C33268u, func_08C33268, Word);
HOT135(0x08851760u, func_08851760, Void);
HOT135(0x08851864u, func_08851864, Void);
HOT135(0x08A54A58u, func_08A54A58, Word);
HOT135(0x08B1B740u, func_08B1B740, DoubleWord);
HOT135(0x0889A57Cu, func_0889A57C, Word);
// HOT135(0x08AA8F88u, func_08AA8F88, Void);  // no comparable synthetic case yet
// HOT135(0x08AA9028u, func_08AA9028, Void);  // no comparable synthetic case yet
// HOT135(0x08AA90B8u, func_08AA90B8, Void);  // no comparable synthetic case yet
HOT135(0x088584A0u, func_088584A0, Word);
HOT135(0x08AA9158u, func_08AA9158, Void);
HOT135(0x08AA9318u, func_08AA9318, Void);
// HOT135(0x08AA93A8u, func_08AA93A8, Void);  // no comparable synthetic case yet
// HOT135(0x08AA9438u, func_08AA9438, Void);  // no comparable synthetic case yet
HOT135(0x08AA94C8u, func_08AA94C8, Void);
// HOT135(0x08AA9558u, func_08AA9558, Void);  // no comparable synthetic case yet
// HOT135(0x08851968u, func_08851968, Void);  // no comparable synthetic case yet
// HOT135(0x08851A6Cu, func_08851A6C, Void);  // no comparable synthetic case yet
// HOT135(0x08852EBCu, func_08852EBC, Void);  // no comparable synthetic case yet
// HOT135(0x08852FC0u, func_08852FC0, Void);  // no comparable synthetic case yet
// HOT135(0x088530C4u, func_088530C4, Void);  // no comparable synthetic case yet
// HOT135(0x088531C8u, func_088531C8, Void);  // no comparable synthetic case yet
// HOT135(0x088532CCu, func_088532CC, Void);  // no comparable synthetic case yet
// HOT135(0x088533D0u, func_088533D0, Void);  // no comparable synthetic case yet
// HOT135(0x088534D4u, func_088534D4, Void);  // no comparable synthetic case yet
// HOT135(0x088535D8u, func_088535D8, Void);  // no comparable synthetic case yet
// HOT135(0x088536DCu, func_088536DC, Void);  // no comparable synthetic case yet
// HOT135(0x088537E0u, func_088537E0, Void);  // no comparable synthetic case yet
// HOT135(0x088538E4u, func_088538E4, Void);  // no comparable synthetic case yet
// HOT135(0x088539E8u, func_088539E8, Void);  // no comparable synthetic case yet
// HOT135(0x08853AECu, func_08853AEC, Void);  // no comparable synthetic case yet
