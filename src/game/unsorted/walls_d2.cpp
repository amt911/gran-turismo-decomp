// Functions behind blocking imports (walls-d2), hand-written from `tools.disasm`.
//
// 0x088E2F80 / 0x088E379C (a0 = object): the same destructor body twice. It releases the members in a fixed order
// (delete helpers, a virtual +8 on +0x594, an array of 0x2F8-byte elements at +0xC0 with a count word in front, shared
// pointers released through ll/sc counters and virtuals +8 / +0xC, two vectors, the trailing subobjects).
//
// 0x08A76330 (a0 = object, a1 = pointer to a C string pointer): splits the text into tokens (identifiers, 'quoted'
// strings, a "::" that starts an empty list with "" at 0x08CF6FDC) into a vector of COW strings and hands it to
// 0x08A760B4(a0, &vector), then destroys the vector.
//
// 0x08B1A9E4: the shutdown walk. 0x08B75204 (a0 = table, a1 = state): clears bit 0 of a record word, or ends in the
// fatal 0x08B77B04. 0x088D351C (a0 = answer, a1 = holder, a2 / a3 = two points): sweeps the segment a2..a3 over the
// edges of a list and writes the first hit (point, unit direction, parameter) into the answer. v0 = a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_d2 {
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

// The same with f12 set.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments, float f12) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.fpr[12] = f12;
    const GuestResult result = call_guest(rt, ctx, address, arguments, {f12});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// ---------------------------------------------------------------------------------------------- 088E2F80 / 088E379C

constexpr u32 kDelete = 0x08B61FC0u;
constexpr u32 kFree = 0x08B64654u;

// if (word(self + offset)) { release(word); word = 0 }
void release_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 offset, u32 release) {
    const u32 pointer = word(rt, self + offset);
    if (pointer != 0u) {
        (void)call_full(rt, ctx, release, {pointer});
        put(rt, self + offset, 0u);
    }
}

// The object at word(self + offset): a destructor, then the free, then the word is cleared.
void destroy_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 offset, u32 destructor) {
    const u32 object = word(rt, self + offset);
    if (object != 0u) {
        (void)call_full(rt, ctx, destructor, {object});
        (void)call_full(rt, ctx, kFree, {object});
        put(rt, self + offset, 0u);
    }
}

// shared_ptr release: the use count at +4, then (when it hits zero) the virtual +8 and the weak count at +8.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(rt, control + 4u);
    put(rt, control + 4u, uses - 1u);
    if (uses != 1u) return;
    u32 vtable = word(rt, control);
    ctx.gpr[3] = vtable;
    (void)call_indirect(rt, ctx, word(rt, vtable + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    if (weak != 1u) return;
    vtable = word(rt, control);
    ctx.gpr[3] = vtable;
    (void)call_indirect(rt, ctx, word(rt, vtable + 0xCu), {control});
}

void destroy_array(Runtime &rt, AllegrexContext &ctx, u32 self) {
    constexpr u32 kElement = 0x2F8u;
    constexpr u32 kElementVtable = 0x08CC1AA8u;
    u32 array = word(rt, self + 0xC0u);
    if (array == 0u) return;
    for (u32 offset = 0u; offset != 0xBE0u; offset += kElement) {
        const u32 base = word(rt, self + 0xC0u);
        (void)call_full(rt, ctx, 0x088E8184u, {base + offset, base});
    }
    array = word(rt, self + 0xC0u);
    if (array == 0u) return;
    u32 element = array + word(rt, array - 4u) * kElement;
    while (element != word(rt, self + 0xC0u)) {
        element -= kElement;
        const u32 job = word(rt, element + 0x2B0u);
        put(rt, element + 0x2E8u, kElementVtable);
        (void)call_full(rt, ctx, 0x08B34888u, {job});
        if (word(rt, job + 0x2Cu) == 0u) {
            (void)call_full(rt, ctx, 0x08B34B24u, {job});
            const u32 slot = job + 0x34u;
            const u32 helper = word(rt, slot + 4u);
            if (helper != 0u) {
                const u32 vtable = word(rt, helper);
                ctx.gpr[3] = vtable;
                (void)call_indirect(rt, ctx, word(rt, vtable), {helper, word(rt, job + 0x34u)});
                put(rt, slot + 4u, 0u);
                put(rt, job + 0x34u, 0u);
            }
            (void)call_full(rt, ctx, 0x08B28BE0u, {job});
            (void)call_full(rt, ctx, kFree, {job});
            continue;
        }
        u32 first = 0u;
        u32 second = 0u;
        put(rt, job + 0x2Cu, word(rt, job + 0x2Cu) - 1u);
        if (word(rt, job + 0x2Cu) == 0u) {
            const u32 held = word(rt, job + 0x34u);
            if (held != 0u) {
                second = word(rt, job + 0x38u);
                first = held;
                put(rt, job + 0x34u, 0u);
                put(rt, job + 0x38u, 0u);
            }
            if (rt.memory().load8(job + 0x30u) != 0u) (void)call_full(rt, ctx, 0x08B34C1Cu, {job});
        }
        (void)call_full(rt, ctx, 0x08B34B24u, {job});
        if (first != 0u) {
            const u32 vtable = word(rt, first);
            ctx.gpr[3] = vtable;
            (void)call_indirect(rt, ctx, word(rt, vtable + 8u), {first});
        }
        if (second != 0u) {
            const u32 vtable = word(rt, second);
            ctx.gpr[3] = vtable;
            (void)call_indirect(rt, ctx, word(rt, vtable), {second, first});
        }
    }
    (void)call_full(rt, ctx, kDelete, {word(rt, self + 0xC0u) - 8u});
    put(rt, self + 0xC0u, 0u);
}

void destroy_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    (void)call_full(rt, ctx, 0x088D9B1Cu, {self, 1u});
    (void)call_full(rt, ctx, 0x088D7214u, {self, 1u});
    release_member(rt, ctx, self, 0x77Cu, kDelete);
    release_member(rt, ctx, self, 0x780u, kDelete);
    release_member(rt, ctx, self, 0x61Cu, kFree);
    release_member(rt, ctx, self, 0x620u, kFree);
    const u32 owned = word(rt, self + 0x594u);
    if (owned != 0u) {
        const u32 vtable = word(rt, owned);
        ctx.gpr[3] = vtable;
        (void)call_indirect(rt, ctx, word(rt, vtable + 8u), {owned});
        put(rt, self + 0x594u, 0u);
    }
    release_member(rt, ctx, self, 0x13Cu, kDelete);
    release_member(rt, ctx, self, 0x138u, kDelete);
    release_member(rt, ctx, self, 0x140u, kDelete);
    release_member(rt, ctx, self, 0x130u, kFree);
    (void)call_full(rt, ctx, 0x088E4464u, {word(rt, self + 0x63Cu)});
    destroy_member(rt, ctx, self, 0x63Cu, 0x088E5A34u);
    release_member(rt, ctx, self, 0x12Cu, kDelete);
    destroy_array(rt, ctx, self);
    destroy_member(rt, ctx, self, 0x18u, 0x088FDFD8u);
    destroy_member(rt, ctx, self, 0x14u, 0x088FE99Cu);
    release_member(rt, ctx, self, 0x644u, kDelete);
    destroy_member(rt, ctx, self, 0x154u, 0x088F4A40u);
    release_member(rt, ctx, self, 0x598u, kFree);
    (void)call_full(rt, ctx, 0x08B19F60u, {self + 0x718u});
    release_member(rt, ctx, self, 0x62Cu, kFree);
    release_member(rt, ctx, self, 0x634u, kFree);
    (void)call_full(rt, ctx, 0x08B1A3F4u, {self + 0x718u});
    (void)call_full(rt, ctx, 0x08B28BE0u, {self + 0x6CCu});

    release_shared(rt, ctx, word(rt, self + 0x6B8u));
    release_shared(rt, ctx, word(rt, self + 0x6B0u));
    release_shared(rt, ctx, word(rt, self + 0x6A8u));
    (void)call_full(rt, ctx, 0x08B8FE44u, {word(rt, self + 0x698u), word(rt, self + 0x69Cu), frame.at(1u)});
    if (word(rt, self + 0x698u) != 0u) (void)call_full(rt, ctx, 0x08B35254u, {word(rt, self + 0x698u)});
    release_shared(rt, ctx, word(rt, self + 0x694u));
    release_shared(rt, ctx, word(rt, self + 0x68Cu));
    release_shared(rt, ctx, word(rt, self + 0x684u));
    release_shared(rt, ctx, word(rt, self + 0x67Cu));
    release_shared(rt, ctx, word(rt, self + 0x674u));
    release_shared(rt, ctx, word(rt, self + 0x66Cu));
    (void)call_full(rt, ctx, 0x08B8FE44u, {word(rt, self + 0x65Cu), word(rt, self + 0x660u), frame.at(0u)});
    if (word(rt, self + 0x65Cu) != 0u) (void)call_full(rt, ctx, 0x08B35254u, {word(rt, self + 0x65Cu)});

    const u32 holder = self + 0x610u;
    const u32 helper = word(rt, holder + 4u);
    if (helper != 0u) {
        const u32 vtable = word(rt, helper);
        ctx.gpr[3] = vtable;
        (void)call_indirect(rt, ctx, word(rt, vtable), {helper, word(rt, self + 0x610u)});
        put(rt, holder + 4u, 0u);
        put(rt, self + 0x610u, 0u);
    }
    (void)call_full(rt, ctx, 0x08B28DC4u, {self + 0x5E8u});
    put(rt, self + 0x5D8u, 0x08CC3728u);
    put(rt, self + 0x5E0u, 0x08CC3728u);
    (void)call_full(rt, ctx, 0x08AD0574u, {self + 0x158u});
    (void)call_full(rt, ctx, 0x08B28DC4u, {self + 0xF0u});
    (void)call_full(rt, ctx, 0x08B28DC4u, {self + 0xC8u});
    (void)call_full(rt, ctx, 0x088D5CF0u, {self + 0xCu});
    (void)call_full(rt, ctx, 0x088D5CF0u, {self + 4u});
}

void func_088E2F80(Runtime &rt, AllegrexContext &ctx) { destroy_object(rt, ctx); }
void func_088E379C(Runtime &rt, AllegrexContext &ctx) { destroy_object(rt, ctx); }

// ------------------------------------------------------------------------------------------------------ 08A76330

constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kEmptyText = 0x08CF6FDCu;

bool is_letter(s32 c) { return static_cast<u32>(c - 'A') < 26u || static_cast<u32>(c - 'a') < 26u; }
bool is_space(s32 c) { return c == 0xC || c == 0x20 || c == 0xA || c == 0xD || c == 0x9 || c == 0xB; }
s32 char_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// string += c on the COW string whose data pointer lives at `slot`.
void append(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 c) {
    u32 data = word(rt, slot);
    const u32 length = word(rt, data - 0xCu);
    const u32 rep = data - 0xCu;
    const u32 grown = length + 1u;
    if (word(rt, rep + 4u) < grown || static_cast<s32>(word(rt, rep + 8u)) > 0) {
        (void)call_full(rt, ctx, 0x08B864ECu, {slot, grown, rep, data});
        data = word(rt, slot);
    }
    rt.memory().store8(data + word(rt, data - 0xCu), static_cast<std::uint8_t>(c));
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    rt.memory().store8(data + grown, 0u);
}

// The vector at `vector` = {begin, end, capacity} gets a copy of the string at `value`.
void push_string(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 value) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        (void)call_full(rt, ctx, 0x08C25730u, {vector, end, value});
        return;
    }
    if (end != 0u) (void)call_full(rt, ctx, 0x08A6972Cu, {end, value});
    put(rt, vector + 4u, (end != 0u ? word(rt, vector + 4u) : 0u) + 4u);
}

void func_08A76330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u);     // the empty allocator 0x08C24F04 takes
    const u32 dispose = frame.at(1u);     // the empty allocator 0x08B8542C takes
    const u32 quoted = frame.at(4u);      // copy of a quoted token
    const u32 identifier = frame.at(8u);  // copy of an identifier token
    const u32 current = frame.at(0xCu);   // the token being built
    const u32 vector = frame.at(0x10u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    u32 text = word(rt, source);

    while (char_at(rt, text) != 0) {
        put(rt, current, kEmptyRep + 0xCu);
        s32 c = char_at(rt, text);
        while (is_space(c)) {
            ++text;
            c = char_at(rt, text);
        }
        if (is_letter(c) || c == '_') {
            u32 byte = static_cast<u32>(c);
            for (;;) {
                ++text;
                append(rt, ctx, current, byte);
                c = char_at(rt, text);
                if (c == 0 || !(static_cast<u32>(c - '0') < 10u || is_letter(c) || c == '_')) break;
                byte = static_cast<u32>(c);
            }
            (void)call_full(rt, ctx, 0x08A69654u, {identifier, current});
            push_string(rt, ctx, vector, identifier);
            (void)call_full(rt, ctx, 0x08A69D68u, {identifier});
        } else if (c == '\'') {
            ++text;
            c = char_at(rt, text);
            while (c != 0 && c != '\'') {
                if (c == '\\' && char_at(rt, text + 1u) == '\'') {
                    ++text;
                    c = char_at(rt, text);
                }
                if (c != 0) {
                    append(rt, ctx, current, static_cast<u32>(c));
                    ++text;
                }
                c = char_at(rt, text);
            }
            if (c == '\'') {
                (void)call_full(rt, ctx, 0x08A69654u, {quoted, current});
                ++text;
                push_string(rt, ctx, vector, quoted);
                (void)call_full(rt, ctx, 0x08A69D68u, {quoted});
            }
        } else if (c == ':') {
            if (char_at(rt, text + 1u) != ':') {
                ++text;
            } else {
                const u32 end = word(rt, vector + 4u);
                const u32 begin = word(rt, vector);
                text += 2u;
                if (begin == end) push_string(rt, ctx, vector, kEmptyText);
            }
        }
        // Any other character is left in place, as in the original.
        const u32 data = word(rt, current);
        const u32 rep = data - 0xCu;
        if (rep != kEmptyRep) {
            if (static_cast<s32>(call_full(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) <= 0) {
                (void)call_full(rt, ctx, 0x08B8542Cu, {rep, dispose});
            }
        }
    }

    (void)call_full(rt, ctx, 0x08A760B4u, {self, vector});
    (void)call_full(rt, ctx, 0x08C24F04u, {word(rt, vector), word(rt, vector + 4u), scratch});
    const u32 begin = word(rt, vector);
    const u32 words = static_cast<u32>(static_cast<s32>(word(rt, vector + 8u) - begin) >> 2);
    ctx.gpr[2] = words;
    if (begin != 0u) (void)call_full(rt, ctx, 0x08A5BC54u, {begin, words << 2, 4u});
}

// ------------------------------------------------------------------------------------------------------ 08B1A9E4

constexpr u32 kShutdownFlag = 0x08D689E0u;
constexpr u32 kWalkedFlag = 0x08D68A2Fu;
constexpr u32 kShutdownLock = 0x08D689E4u;
constexpr u32 kShutdownList = 0x08D773DCu;
constexpr u32 kFinalizer = 0x08D68A28u;
constexpr u32 kShutdownHigh = 0x08D70000u;  // the relocated `lui` left in v0

void func_08B1A9E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store8(kShutdownFlag, 1u);
    (void)call_full(rt, ctx, 0x08B344E0u, {kShutdownLock});
    const u32 walked = rt.memory().load8(kWalkedFlag);
    rt.memory().store8(kWalkedFlag, 1u);
    (void)call_full(rt, ctx, 0x08B3457Cu, {kShutdownLock});
    ctx.gpr[2] = kShutdownHigh;
    if (walked != 0u) return;
    for (u32 node = word(rt, kShutdownList); node != 0u; node = word(rt, node)) {
        const u32 entry = word(rt, node + 4u);
        const u32 callback = word(rt, entry + 8u);
        ctx.gpr[2] = entry + 8u;
        ctx.gpr[3] = callback;
        if (callback != 0u) {
            const u32 argument = word(rt, entry + 0xCu);
            ctx.gpr[4] = argument;
            const GuestResult result = call_guest(rt, ctx, callback, {argument}, {});
            ctx.gpr[3] = result.v1;
        }
    }
    ctx.gpr[2] = kShutdownHigh;
    const u32 finalizer = word(rt, kFinalizer);
    if (finalizer != 0u) tail_call(ctx, finalizer, {});
}

// ------------------------------------------------------------------------------------------------------ 08B75204

constexpr u32 kKindTable = 0x08D72BB4u;

void func_08B75204(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    (void)call_full(rt, ctx, 0x08B7450Cu, {table, state});
    const s32 index = static_cast<s32>(word(rt, state + 0x9BCu));
    if (index < 0x133) {
        const u32 kind = rt.memory().load8(kKindTable + static_cast<u32>(index));
        const u32 record = word(rt, table + (static_cast<u32>(index) << 2));
        if (kind == 4u) {
            const u32 value = word(rt, record) & ~1u;
            put(rt, table + 0x4D0u, value);
            put(rt, record, value);
            ctx.gpr[2] = value;
            ctx.gpr[3] = record;
            return;
        }
    }
    (void)call_full(rt, ctx, 0x08B77B04u, {});
}

// ------------------------------------------------------------------------------------------------------ 088D351C

void copy_vector(Runtime &rt, u32 destination, u32 source) {
    const u32 x = word(rt, source);
    const u32 y = word(rt, source + 4u);
    const u32 z = word(rt, source + 8u);
    put(rt, destination, x);
    put(rt, destination + 4u, y);
    put(rt, destination + 8u, z);
}

void func_088D351C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kResolve = 0x088DB5C4u;
    constexpr u32 kScale = 0x08B4A5E8u;
    constexpr u32 kCross = 0x08B4ABECu;
    constexpr u32 kLengthSquared = 0x08B4A720u;
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 from = ctx.gpr[6];
    const u32 to = ctx.gpr[7];
    const u32 side = self + 0xCu;
    GuestFrame frame(ctx, 0x110u);
    const u32 relative = frame.at(0u);    // 2D: edge start - from
    const u32 sweep = frame.at(8u);       // 2D: to - from
    const u32 edge = frame.at(0x10u);     // 2D: edge end - edge start
    const u32 normal2 = frame.at(0x18u);  // the unit normal, projected
    const u32 offset = frame.at(0x24u);
    const u32 sum = frame.at(0x30u);
    const u32 middle = frame.at(0x3Cu);
    const u32 list = frame.at(0x48u);
    const u32 normal = frame.at(0x54u);
    const u32 ground = frame.at(0x60u);
    const u32 query = frame.at(0x90u);
    const u32 found = frame.at(0xA0u);
    const u32 direction_slot = frame.at(0xB0u);

    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, side + 4u, 0u);
    put(rt, side + 8u, 0u);
    rt.memory().store8(self + 0x2Cu, 0u);
    u32 resolved = call_full(rt, ctx, kResolve, {word(rt, holder), holder, from, to}).v0;
    if (resolved == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    copy_vector(rt, sum, from);
    put(rt, query + 4u, 0xFFFFFFFFu);
    put(rt, query, 0u);
    (void)call_full(rt, ctx, 0x08B4AA34u, {sum, sum, to});
    copy_vector(rt, middle, sum);
    (void)call_float(rt, ctx, kScale, {middle}, 0.5f);
    put_float(rt, middle + 4u, float_at(rt, middle + 4u) + 2.0f);
    resolved = call_full(rt, ctx, kResolve, {word(rt, holder)}).v0;
    if (call_full(rt, ctx, 0x088FAB84u, {resolved, ground, middle}).v0 == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    resolved = call_full(rt, ctx, kResolve, {word(rt, holder)}).v0;
    (void)call_full(rt, ctx, 0x088FAD1Cu, {found, resolved, query});
    u32 cursor = word(rt, found + 4u);
    const u32 vertices = word(rt, found);
    const u32 end = word(rt, found + 8u);
    put(rt, direction_slot, self + 0x18u);
    put(rt, list, vertices);
    put(rt, list + 4u, cursor);
    put(rt, list + 8u, end);
    ctx.gpr[3] = self + 0x18u;

    while (cursor < end && vertices != 0u) {
        const s32 first = static_cast<std::int16_t>(rt.memory().load16(cursor));
        cursor += 2u;
        const u32 vertex = vertices + (static_cast<u32>(first) << 4);
        const s32 link = static_cast<std::int16_t>(rt.memory().load16(vertex + 0xCu));
        u32 next = vertex + 0x10u;
        if (link < 0) next += static_cast<u32>(link) << 4;

        put_float(rt, sweep, float_at(rt, to) - float_at(rt, from));
        put_float(rt, sweep + 4u, float_at(rt, to + 8u) - float_at(rt, from + 8u));
        put_float(rt, edge, float_at(rt, next) - float_at(rt, vertex));
        put_float(rt, edge + 4u, float_at(rt, next + 8u) - float_at(rt, vertex + 8u));
        const float denominator = call_full(rt, ctx, kCross, {sweep, edge}).f0;
        if (denominator == 0.0f) continue;
        put_float(rt, relative, float_at(rt, vertex) - float_at(rt, from));
        put_float(rt, relative + 4u, float_at(rt, vertex + 8u) - float_at(rt, from + 8u));
        const float along_sweep = call_full(rt, ctx, kCross, {relative, sweep}).f0;
        const float along_edge = call_full(rt, ctx, kCross, {relative, edge}).f0;
        const float t = along_edge / denominator;
        if (t <= 0.0f) continue;
        const float u = along_sweep / denominator;
        if (1.0f <= t) continue;
        if (u <= 0.0f) continue;
        if (1.0f <= u) continue;

        rt.memory().store8(self + 0x2Cu, 1u);
        copy_vector(rt, offset, to);
        (void)call_full(rt, ctx, 0x08B4AA68u, {offset, offset, from});
        copy_vector(rt, self, offset);
        (void)call_float(rt, ctx, kScale, {self}, t);
        put_float(rt, self + 0x28u, t);
        const float length = std::sqrt(call_full(rt, ctx, kLengthSquared, {self}).f0);
        put_float(rt, self + 0x24u, length);
        (void)call_full(rt, ctx, 0x08B4AA34u, {self, self, from});

        const float edge_z = float_at(rt, edge + 4u);
        const float edge_x = float_at(rt, edge);
        put_float(rt, side + 4u, 0.0f);
        put_float(rt, side + 8u, edge_x);
        put_float(rt, side, -edge_z);
        const float side_length = std::sqrt(call_full(rt, ctx, kLengthSquared, {side}).f0);
        (void)call_float(rt, ctx, kScale, {side}, 1.0f / side_length);
        copy_vector(rt, normal, side);
        (void)call_float(rt, ctx, 0x08B4A560u, {sweep}, t - 1.0f);

        const float dot_x = psp_mul(float_at(rt, normal), float_at(rt, sweep));
        const float dot_z = psp_mul(float_at(rt, normal + 8u), float_at(rt, sweep + 4u));
        copy_vector(rt, normal2, side);
        (void)call_float(rt, ctx, kScale, {normal2}, dot_x + dot_z);
        const float x = float_at(rt, normal2);
        const float y = float_at(rt, normal2 + 4u);
        const float z = float_at(rt, normal2 + 8u);
        put_float(rt, normal, x);
        put_float(rt, self + 0x18u, -x);
        const u32 direction = word(rt, direction_slot);
        put_float(rt, direction + 8u, -z);
        put_float(rt, direction + 4u, -y);
        put_float(rt, normal + 4u, y);
        put_float(rt, normal + 8u, z);
        break;
    }
    ctx.gpr[2] = self;
}

}  // namespace
}  // namespace walls_d2
}  // namespace gt::game

GT_DECOMP(0x088E2F80u, gt::game::walls_d2::func_088E2F80, gt::ReturnKind::Word);
GT_DECOMP(0x088E379Cu, gt::game::walls_d2::func_088E379C, gt::ReturnKind::Word);
GT_DECOMP(0x08A76330u, gt::game::walls_d2::func_08A76330, gt::ReturnKind::Word);
GT_DECOMP(0x08B1A9E4u, gt::game::walls_d2::func_08B1A9E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B75204u, gt::game::walls_d2::func_08B75204, gt::ReturnKind::Word);
GT_DECOMP(0x088D351Cu, gt::game::walls_d2::func_088D351C, gt::ReturnKind::Word);
