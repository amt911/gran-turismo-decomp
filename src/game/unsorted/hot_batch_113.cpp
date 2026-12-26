// Hot batch 113: functions of 141-185 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_113 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// A null check the way these functions spell it: func_08A5BB7C(message) runs when `object` is zero (it is used anyway).
inline std::uint32_t checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}

// func_088DEA1C(self, a, b, extra): nothing (returns 0) when self->+0x118 (a handler) is null. The handler is called with
// (-1, frame) over a request {0, self->+0x124, a, b, -1, 0, byte 0} unless a chain of checks (func_088DA4C8(self, 0),
// func_088D9F80 / func_088DA168 compared, func_088DE9CC -> func_088E5E60(self->+0x640, a, b, extra) which can finish the
// call with 1, func_088D4C9C(self + 4), func_088DE5F4) picks a slot index: then the 760-byte record `index` of the table at
// self->+0xC0 is filled by func_088E7E94 (with the same request shape using that slot index), its byte +0x13 cleared and
// +0x1FC set, extra->+0x10 passed to func_088E8A24, the previous slot marked -2 (and slot 2 marked -3 when
// func_088D4D9C(self + 4)), and the handler is called with (index, frame); returns 1 for that path, else 0.
void func_088DEA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5];
    const std::uint32_t b = ctx.gpr[6];
    const std::uint32_t extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t request = frame.at(0u);
    std::uint32_t handler = word(rt, self + 0x118u);
    if (handler == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t inner = self + 4u;
    bool reread = false;   // the paths that jump to the fallback through `j` reload the handler first
    do {
        if (call_set(rt, ctx, 0x088DA4C8u, {self, 0u}) == 0u) break;
        const std::uint32_t before = call_set(rt, ctx, 0x088D9F80u, {self});
        const std::uint32_t after = call_set(rt, ctx, 0x088DA168u, {self});
        if (!(signed_of(after) < signed_of(before))) break;
        if (call_set(rt, ctx, 0x088DE9CCu, {self}) != 0u) {
            if (call_set(rt, ctx, 0x088E5E60u, {word(rt, self + 0x640u), a, b, extra}) != 0u) {
                ctx.gpr[2] = 1u;
                return;
            }
            reread = true;
            break;
        }
        if (call_set(rt, ctx, 0x088D4C9Cu, {inner}) != 0u) {
            reread = true;
            break;
        }
        const std::uint32_t slot = call_set(rt, ctx, 0x088DE5F4u, {self});
        if (slot == 0xFFFFFFFFu) {
            reread = true;
            break;
        }
        std::uint32_t previous = 0xFFFFFFFFu;
        if (call_set(rt, ctx, 0x088D4D9Cu, {inner}) != 0u && slot == 0u) previous = call_set(rt, ctx, 0x088DE5F4u, {self});
        const std::uint32_t offset = slot * 760u;
        const std::uint32_t table = word(rt, self + 0xC0u);
        const std::uint32_t current = word(rt, self + 0x124u);
        put(rt, request, 0u);
        put(rt, request + 4u, current);
        put(rt, request + 8u, a);
        put(rt, request + 0xCu, b);
        put(rt, request + 0x14u, 0u);
        put(rt, request + 0x10u, previous);
        put8(rt, request + 0x18u, 0u);
        call_set(rt, ctx, 0x088E7E94u, {table + offset, a, b});
        std::uint32_t record = word(rt, self + 0xC0u) + offset;
        put8(rt, record + 0x13u, 0u);
        put(rt, record + 0x1FCu, previous);
        if (extra != 0u) {
            const std::uint32_t argument = word(rt, extra + 0x10u);
            call_set(rt, ctx, 0x088E8A24u, {word(rt, self + 0xC0u) + offset, argument});
        }
        if (previous != 0xFFFFFFFFu) {
            const std::uint32_t old_record = word(rt, self + 0xC0u) + previous * 760u;
            put(rt, old_record + 0x1FCu, 0xFFFFFFFEu);
            put8(rt, old_record + 0x13u, 0u);
        }
        if (call_set(rt, ctx, 0x088D4D9Cu, {inner}) != 0u && slot == 2u) {
            record = word(rt, self + 0xC0u) + offset;
            put(rt, record + 0x1FCu, 0xFFFFFFFDu);
            put8(rt, record + 0x13u, 0u);
        }
        handler = word(rt, self + 0x118u);
        ctx.gpr[2] = handler;
        call_set(rt, ctx, handler, {slot, request});
        ctx.gpr[2] = 1u;
        return;
    } while (false);
    if (reread) handler = word(rt, self + 0x118u);
    put(rt, request + 4u, word(rt, self + 0x124u));
    put(rt, request + 8u, a);
    put(rt, request + 0xCu, b);
    put(rt, request + 0x10u, 0xFFFFFFFFu);
    put(rt, request, 0u);
    put(rt, request + 0x14u, 0u);
    put8(rt, request + 0x18u, 0u);
    call_set(rt, ctx, handler, {0xFFFFFFFFu, request});
    ctx.gpr[2] = 0u;
}
// func_08A13BE0(self): a loop that runs until the byte self->+0x41 is set. Each pass: func_08A1369C(self, 0); under the
// lock at self + 0x10 (func_08B34888 / func_08B34B24) the byte +0x1F9 is the pass flag (0, then 1) and +0x40 cleared
// (func_08B28C04(lock)); func_08A13604(self, 0); func_08A19AE4(self + 0x178, self + 0x140); +0x1C0 / +0x1C4 and the three
// words at +0x60.. cleared and +0xC = 1; the byte at +0x18D is saved and cleared and a 0x80-byte frame buffer filled by
// func_08A19A9C. With the sink at self + 0x240 (func_08ACCCA0, func_08ACDEF0, then func_08ACCCA8 and
// func_08A1369C(self, 2) deciding) the work of one frame is done (func_08ACCD2C, func_08ACE9DC, func_08ACCDFC, the
// +0x784 handle calls func_08ACCC60 / func_08ACEB40 / func_08ACCC50, the float at +0x190 to func_08ACD174, func_08A13654 /
// func_08A13604 / func_08B28C44 / func_08ACE760); every pass ends with func_08A1369C(self, 3) and func_08ACDD14(sink).
void func_08A13BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xA0u);
    const std::uint32_t lock = self + 0x10u;
    const std::uint32_t block = self + 0x178u;
    const std::uint32_t sink = self + 0x240u;
    const std::uint32_t words = self + 0x5Cu;
    const std::uint32_t buffer = frame.at(0u);
    std::uint32_t flag = 0u;
    for (;;) {
        call_set(rt, ctx, 0x08A1369Cu, {self, 0u});
        call_set(rt, ctx, 0x08B34888u, {lock});
        put8(rt, self + 0x1F9u, flag);
        put8(rt, self + 0x40u, 0u);
        call_set(rt, ctx, 0x08B28C04u, {lock});
        put8(rt, self + 0x1F9u, 0u);
        call_set(rt, ctx, 0x08B34B24u, {lock});
        const std::uint32_t done = byte_u(rt, self + 0x41u);
        ctx.gpr[5] = 0u;
        if (done != 0u) {
            ctx.gpr[2] = done;
            return;
        }
        call_set(rt, ctx, 0x08A13604u, {self, 0u});
        call_set(rt, ctx, 0x08B34888u, {lock});
        call_set(rt, ctx, 0x08A19AE4u, {block, self + 0x140u});
        put(rt, self + 0x1C4u, 0u);
        put(rt, self + 0x1C0u, 0u);
        std::uint32_t source = self + 0x1A0u;
        put(rt, words + 4u, 0u);
        put(rt, words + 8u, 0u);
        put(rt, words + 0xCu, 0u);
        const std::uint32_t saved = byte_u(rt, block + 0x15u);
        put8(rt, block + 0x15u, 0u);
        put(rt, self + 0xCu, 1u);
        call_set(rt, ctx, 0x08B34B24u, {lock});
        call_set(rt, ctx, 0x08A19A9Cu, {block, buffer, 0x80u});
        if (word(rt, self + 0x1A0u) == 0u || word(rt, source + 4u) == 0u) source = 0u;
        call_set(rt, ctx, 0x08ACCCA0u, {sink, byte_u(rt, block + 0x16u)});
        call_set(rt, ctx, 0x08ACDEF0u, {sink, buffer, source});
        bool frame_work = call_set(rt, ctx, 0x08ACCCA8u, {sink}) != 0u;
        if (frame_work) frame_work = call_set(rt, ctx, 0x08A1369Cu, {self, 2u}) != 0u;
        if (frame_work) {
            call_set(rt, ctx, 0x08ACCD2Cu, {sink});
            call_set(rt, ctx, 0x08ACE9DCu, {sink, 0u, words, word(rt, self + 0x1BCu)});
            call_set(rt, ctx, 0x08ACCDFCu, {sink, 0u, word(rt, self + 0x48u), word(rt, self + 0x4Cu)});
            const std::uint32_t handle = word(rt, self + 0x784u);
            const std::uint32_t valid = call_set(rt, ctx, 0x08ACCC60u, {sink, handle});
            ctx.gpr[7] = 0x2000u;
            if (valid != 0u) {
                call_set(rt, ctx, 0x08ACEB40u, {sink, word(rt, self + 0x784u), self + 0xA0u, 0x2000u});
                call_set(rt, ctx, 0x08ACCC50u, {sink, word(rt, self + 0x784u), saved ^ 1u});
                const std::uint32_t state = call_set(rt, ctx, 0x08ACCC60u, {sink, word(rt, self + 0x784u)});
                put8(rt, block + 0x15u, state);
            }
            call_set(rt, ctx, 0x08B34888u, {lock});
            call_setf(rt, ctx, 0x08ACD174u, {sink}, {float_at(rt, block + 0x18u)});
            call_set(rt, ctx, 0x08A13654u, {self, 1u});
            call_set(rt, ctx, 0x08B34B24u, {lock});
            call_set(rt, ctx, 0x08A13604u, {self, 1u});
            call_set(rt, ctx, 0x08B28C44u, {self + 0x200u});
            call_set(rt, ctx, 0x08ACE760u, {sink});
            call_set(rt, ctx, 0x08A13654u, {self, 0u});
        }
        call_set(rt, ctx, 0x08A1369Cu, {self, 3u});
        call_set(rt, ctx, 0x08ACDD14u, {sink});
        flag = 1u;
    }
}
// func_0888BD14(self, a, ids, count, flag1, flag2): over the `count` halfwords `ids`. When func_088D4C50(self->+4 + 4) is
// zero, first each id is looked up (func_088DA588(self->+4, id)); a found object gets virtual slot 0x1C(obj, 1) and then
// slot 0x18(obj, 1, 0x50) when flag2 is set, else slot 0x1C(obj, 1) and slot 0x14(obj, 0). Then (and directly when that
// call was non-zero) the ids are walked until one of them takes the "hit" branch: func_088DA788 -> func_088D0918 ->
// func_088D6204(a, id) = 1, or = 0 with func_088DB2C8(self->+4, id) non-zero: func_08917AB0(self->+8), then
// func_088D6FD4(self->+4, func_088D5938(a), flag1 ^ 1, 0x22). Last, every id is sent: func_088DB2C8(self->+4, id) and a
// 0x12-byte request {0x25, -, id, 0x22, byte flag1, byte result} to func_088936A4(self->+0x18, request). Returns 0 /
// flag1 ^ 1 for an empty list, else the last call's result.
void func_0888BD14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5];
    const std::uint32_t ids = ctx.gpr[6];
    const std::uint32_t count = ctx.gpr[7];
    const std::uint32_t flag1 = ctx.gpr[8] & 0xFFu;
    const std::uint32_t flag2 = ctx.gpr[9] & 0xFFu;
    GuestFrame frame(ctx, 0xE0u);
    const std::uint32_t scratch = frame.at(0xA0u);
    if (call_set(rt, ctx, 0x088D4C50u, {word(rt, self + 4u) + 4u}) == 0u) {
        if (!(signed_of(count) > 0)) return;
        for (std::uint32_t index = 0u; index != count; ++index) {
            const std::uint32_t object = call_set(rt, ctx, 0x088DA588u, {word(rt, self + 4u), half_u(rt, ids + index * 2u)});
            if (object == 0u) continue;
            if (flag2 != 0u) {
                ctx.gpr[2] = word(rt, object);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x1Cu);
                call_set(rt, ctx, ctx.gpr[3], {object, 1u});
                ctx.gpr[6] = word(rt, object);
                ctx.gpr[2] = word(rt, ctx.gpr[6] + 0x18u);
                call_set(rt, ctx, ctx.gpr[2], {object, 1u, 0x50u});
            } else {
                ctx.gpr[3] = word(rt, object);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x1Cu);
                call_set(rt, ctx, ctx.gpr[2], {object, 1u});
                call_virtual_at(rt, ctx, object, 0x14u, {object, 0u});
            }
        }
    } else if (!(signed_of(count) > 0)) {
        ctx.gpr[2] = flag1 ^ 1u;
        return;
    }
    put(rt, scratch, flag1 ^ 1u);
    bool found = false;
    std::uint32_t seen = 0u;
    for (std::uint32_t index = 0u;; ) {
        const std::uint32_t id = half_u(rt, ids + index * 2u);
        ++index;
        const std::uint32_t entry = call_set(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        call_set(rt, ctx, 0x088D0918u, {entry});
        // a1 is not set before this call in the original: the callee's leftover goes through
        const std::uint32_t result = call_set(rt, ctx, 0x088D6204u, {a, ctx.gpr[5]});
        ctx.gpr[5] = id;
        bool hit = false;
        if (result == 0u) {
            hit = call_set(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id}) != 0u;
        } else {
            hit = result == 1u;
        }
        ++seen;
        if (hit) {
            found = true;
            call_set(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
            const std::uint32_t target = word(rt, self + 4u);
            const std::uint32_t chosen = call_set(rt, ctx, 0x088D5938u, {a});
            call_set(rt, ctx, 0x088D6FD4u, {target, chosen, word(rt, scratch) & 0xFFu, 0x22u});
        }
        if (seen == count || found) break;
    }
    for (std::uint32_t index = 0u; index != count; ++index) {
        const std::uint32_t id = half_u(rt, ids + index * 2u);
        put(rt, frame.at(0u), 0x25u);
        put(rt, frame.at(8u), id);
        put(rt, frame.at(0xCu), 0x22u);
        put8(rt, frame.at(0x10u), flag1);
        const std::uint32_t state = call_set(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id});
        put8(rt, frame.at(0x11u), state);
        call_set(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    }
}
// func_08A14D6C(a0): func_08B2E924(a0), then a tail jump to func_08A14B14(a0). (The disassembly of this address runs on into
// the next function, which starts at 0x08A14D94; that one is not part of this entry.)
void func_08A14D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B2E924u, {argument});
    tail_call(ctx, 0x08A14B14u, {argument});
}
// The pool's free step (the allocator of func_08BB6964, state 0x08D75F5C): block `bp` (size in units at +4) is put back
// into the address-ordered ring starting at the head (+0x14), merged with the next / previous block when they touch, the
// in-use counter (+0x20) lowered and the head moved to the block it was inserted after. Leaves the last v0 of the code.
inline void pool_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t bp) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    std::uint32_t at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const std::uint32_t next = word(rt, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, bp + 4u));
    const std::uint32_t size = word(rt, bp + 4u);
    const std::uint32_t after = word(rt, at);
    std::uint32_t v0 = bp + (size << 3);
    if (v0 != after) {
        put(rt, bp, after);
    } else {
        v0 = size + word(rt, after + 4u);
        put(rt, bp + 4u, v0);
        put(rt, bp, word(rt, after));
    }
    const std::uint32_t at_size = word(rt, at + 4u);
    v0 = (at_size << 3) + at;
    if (bp != v0) {
        put(rt, at, bp);
    } else {
        v0 = at_size + word(rt, bp + 4u);
        put(rt, at + 4u, v0);
        put(rt, at, word(rt, bp));
    }
    put(rt, state + 0x14u, at);
    ctx.gpr[2] = v0;
}

// The pool's first-use set-up behind the guard byte 0x08D75F50 (as in func_08BB6964).
inline void pool_setup(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t state = 0x08D75F5Cu;
    constexpr std::uint32_t guard = 0x08D75F50u;
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state, 0u);
    put(rt, state + 4u, 0u);
    put(rt, state + 8u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state + 0xCu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    call_set(rt, ctx, 0x08B64494u, {guard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
// +0x1C count goes down and the chain head (+0xC) takes the item.
inline void return_to_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key, std::uint32_t item, std::uint32_t key_slot) {
    const std::uint32_t context = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, key_slot, key);
    std::uint32_t record = word(rt, context + 0x34u);
    if (record == 0u || word(rt, record + 0x10u) != key) {
        const std::uint32_t found = call_set(rt, ctx, 0x08BB1D0Cu, {word(rt, context + 0x24u), word(rt, context + 0x28u), key_slot, 0x08BB1B40u});
        record = word(rt, found);
        put(rt, context + 0x34u, record);
    }
    if (item != 0u) {
        const std::uint32_t head = word(rt, record + 0xCu);
        put(rt, record + 0x1Cu, word(rt, record + 0x1Cu) - 1u);
        put(rt, item, head);
        put(rt, record + 0xCu, item);
    }
}

// func_08A1AC08(self): on first use (guard byte 0x08CF63E0) the eight words at 0x08CF63E8 are filled with the results of
// func_08A2A110, func_08A2379C, func_08A21E28, func_08A214C8, func_08A20814, func_08A1CAD0, func_08A1C0B0 and
// func_08A1B2DC. While the table words are non-zero, func_08A7CC30(self->+0, word) runs for each. Then eight times: a
// value object is built in the frame (func_08A2982C, func_08A29588, func_08A1AEDC, func_08A278B0, func_08A270AC,
// func_08A25498, func_08A26B98, func_08A20010 at frame +0x1C .. +0), handed to func_08A7CE50(self->+0, object) (the
// target checked against 0x08CA9E50) and destroyed. Last func_08A2A724, func_08A2A824, func_08A2A5F8, func_08A2A950 and
// func_08A1ED68 on self.
void func_08A1AC08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    constexpr std::uint32_t guard = 0x08CF63E0u;
    constexpr std::uint32_t table = 0x08CF63E8u;
    constexpr std::uint32_t message = 0x08CA9E50u;
    if (sext8(byte_u(rt, guard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        static constexpr std::uint32_t kBuilders[8] = {0x08A2A110u, 0x08A2379Cu, 0x08A21E28u, 0x08A214C8u,
                                                       0x08A20814u, 0x08A1CAD0u, 0x08A1C0B0u, 0x08A1B2DCu};
        for (std::uint32_t index = 0u; index < 8u; ++index) put(rt, table + index * 4u, call_set(rt, ctx, kBuilders[index], {}));
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    ctx.gpr[2] = word(rt, table);
    if (ctx.gpr[2] != 0u) {
        std::uint32_t entry = table;
        do {
            const std::uint32_t target = checked(rt, ctx, word(rt, self), message);
            call_set(rt, ctx, 0x08A7CC30u, {target, word(rt, entry)});
            entry += 4u;
        } while (word(rt, entry) != 0u);
    }
    static constexpr std::uint32_t kMakers[8] = {0x08A2982Cu, 0x08A29588u, 0x08A1AEDCu, 0x08A278B0u,
                                                 0x08A270ACu, 0x08A25498u, 0x08A26B98u, 0x08A20010u};
    for (std::uint32_t index = 0u; index < 8u; ++index) {
        const std::uint32_t temporary = frame.at(0x1Cu - index * 4u);
        const std::uint32_t target = checked(rt, ctx, word(rt, self), message);
        call_set(rt, ctx, kMakers[index], {temporary});
        call_set(rt, ctx, 0x08A7CE50u, {target, temporary});
        call_set(rt, ctx, kDestroy, {temporary});
    }
    call_set(rt, ctx, 0x08A2A724u, {self});
    call_set(rt, ctx, 0x08A2A824u, {self});
    call_set(rt, ctx, 0x08A2A5F8u, {self});
    call_set(rt, ctx, 0x08A2A950u, {self});
    call_set(rt, ctx, 0x08A1ED68u, {self});
}

// Copies one 32-byte element: the seven words at +0..+0x18 and the byte at +0x1C.
inline void copy_element(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source) {
    for (std::uint32_t offset = 0u; offset < 0x1Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    put8(rt, destination + 0x1Cu, byte_u(rt, source + 0x1Cu));
}

// func_08BAC714(vector, position, count, value): vector::insert(position, count, value) over 32-byte elements
// {begin +0, end +4, capacity end +8}. Nothing for count 0. With room (capacity - end >= count) the value is copied to
// a frame temporary (+0xC); when more than `count` elements follow the position the last `count` move up (func_08BAC354),
// the middle moves up backwards and func_08BAC3C0(position, position + count, temp) fills; otherwise func_08BAC688 fills
// the overflow, func_08BAC618 moves the tail and func_08BAC3C0 fills the rest. Without room a block of size + max(size,
// count) elements (func_08B5ADDC(0x08CA08A4) when over the maximum 0x7FFFFFF; func_08B35DA0 for the bytes) takes the
// prefix (func_08BAC53C), the new elements (func_08BAC5AC) and the suffix (func_08BAC53C); the old range is destroyed
// (func_08BAC238), freed (func_08B35254) and the three pointers replaced.
void func_08BAC714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t vector = ctx.gpr[4];
    const std::uint32_t position = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x30u), count);
    if (count == 0u) return;
    const std::uint32_t end = word(rt, vector + 4u);
    const std::uint32_t temporary = frame.at(0xCu);
    if (!((static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - end) >> 5)) < count)) {
        copy_element(rt, temporary, value);
        const std::uint32_t after = static_cast<std::uint32_t>(signed_of(end - position) >> 5);
        if (count < after) {
            call_set(rt, ctx, 0x08BAC354u, {end - (count << 5), end, end, frame.at(6u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + (count << 5));
            const std::uint32_t middle_end = end - (count << 5);
            const std::int32_t middle = signed_of(middle_end - position) >> 5;
            std::uint32_t source = middle_end;
            std::uint32_t destination = end;
            for (std::int32_t step = 0; step < middle; ++step) {
                source -= 0x20u;
                destination -= 0x20u;
                copy_element(rt, destination, source);
            }
            call_set(rt, ctx, 0x08BAC3C0u, {position, position + (count << 5), temporary});
            return;
        }
        call_set(rt, ctx, 0x08BAC688u, {end, count - after, temporary, frame.at(5u)});
        const std::uint32_t new_end = word(rt, vector + 4u) + ((count - after) << 5);
        put(rt, vector + 4u, new_end);
        call_set(rt, ctx, 0x08BAC618u, {position, end, new_end, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (after << 5));
        call_set(rt, ctx, 0x08BAC3C0u, {position, end, temporary});
        return;
    }
    const std::uint32_t begin = word(rt, vector);
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 5);
    put(rt, frame.at(8u), size);
    if (0x07FFFFFFu - size < count) call_set(rt, ctx, 0x08B5ADDCu, {0x08CA08A4u});
    const std::uint32_t larger = size < count ? count : size;
    const std::uint32_t capacity = size + larger;
    std::uint32_t bytes;
    std::uint32_t block = 0u;
    if (capacity < size) bytes = 0xFFFFFFE0u;
    else bytes = capacity == 0u ? 0u : capacity << 5;
    if (capacity >= size && capacity == 0u) {
        block = 0u;
    } else {
        block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
    }
    const std::uint32_t old_begin = word(rt, vector);
    std::uint32_t copied = call_set(rt, ctx, 0x08BAC53Cu, {old_begin, position, block, frame.at(3u)});
    const std::uint32_t filled = call_set(rt, ctx, 0x08BAC5ACu, {copied, word(rt, frame.at(0x30u)), value, frame.at(2u)});
    (void)filled;
    const std::uint32_t tail_target = (word(rt, frame.at(0x30u)) << 5) + copied;
    const std::uint32_t new_end = call_set(rt, ctx, 0x08BAC53Cu, {position, word(rt, vector + 4u), tail_target, frame.at(1u)});
    call_set(rt, ctx, 0x08BAC238u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    if (word(rt, vector) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, vector)});
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
}
// func_0889E258(self, source): source is a shared pointer {pointer +0, control block +4}. Its use count is raised twice
// (copies for the node and for the slot) and holder = self->+0x24 is locked (func_08B34888 / func_08B34B24). With
// holder->+0x2C zero func_0889DE18(self) runs; else a 16-byte node (func_08B62344(0x10): vtable 0x08CC2530, self, pointer,
// block; one more use count) replaces holder->+0x34 (the old object's virtual slot 0 first, then cleared) and holder->+0x38
// gets the static object at 0x08D75F10 (set up on first use behind the guard byte 0x08D75F08, vtable 0x08CC2560); the
// copy's use count is released. After the unlock the two remaining uses of the block are released, the very last
// weak release being a tail jump to the control block's virtual slot 0xC.
void func_0889E258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t block = word(rt, source + 4u);
    const std::uint32_t pointer = word(rt, source);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    const std::uint32_t holder = word(rt, self + 0x24u);
    if (block != 0u) count_up(rt, ctx, block + 4u);
    call_set(rt, ctx, 0x08B34888u, {holder});
    if (word(rt, holder + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x0889DE18u, {self});
    } else {
        const std::uint32_t slot = holder + 0x34u;
        if (block != 0u) count_up(rt, ctx, block + 4u);
        const std::uint32_t node = call_set(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, node, 0x08CC2530u);
        put(rt, node + 4u, self);
        put(rt, node + 8u, pointer);
        put(rt, node + 0xCu, block);
        if (block != 0u) count_up(rt, ctx, block + 4u);
        if (word(rt, slot) != node) {
            const std::uint32_t previous = word(rt, slot + 4u);
            if (previous == 0u) {
                put(rt, slot, node);
            } else {
                ctx.gpr[3] = word(rt, previous);
                ctx.gpr[2] = word(rt, ctx.gpr[3]);
                call_set(rt, ctx, ctx.gpr[2], {previous});
                put(rt, slot + 4u, 0u);
                put(rt, slot, 0u);
                put(rt, slot, node);
            }
            constexpr std::uint32_t guard = 0x08D75F08u;
            constexpr std::uint32_t object = 0x08D75F10u;
            if (sext8(byte_u(rt, guard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
                put(rt, object, 0x08CC2560u);
                call_set(rt, ctx, 0x08B64494u, {guard});
            }
            put(rt, slot + 4u, object);
        }
        if (block != 0u) release_shared(rt, ctx, block);
    }
    call_set(rt, ctx, 0x08B34B24u, {holder});
    if (block == 0u) return;
    if (count_down(rt, ctx, block + 4u)) {
        call_virtual_at(rt, ctx, block, 8u, {block});
        if (count_down(rt, ctx, block + 8u)) call_virtual_at(rt, ctx, block, 0xCu, {block});
    }
    if (!count_down(rt, ctx, block + 4u)) return;
    call_virtual_at(rt, ctx, block, 8u, {block});
    if (!count_down(rt, ctx, block + 8u)) return;
    ctx.gpr[2] = word(rt, block);
    ctx.gpr[25] = word(rt, ctx.gpr[2] + 0xCu);
    tail_call(ctx, ctx.gpr[25], {block});
}
// func_089348D0(self, a1, low, high): the kind k = func_0893656C(func_089363FC(self), a1, low, high) picks one case of a
// 32-entry table (0 and kinds of 32 and above do nothing; the others return the table slot address 0x08C8B268 + 4k, kinds of 32 and above 0): most store the (low, high) pair into two
// adjacent words of self (case 1 at +0x18, 2 at +0x20, 3 at +0x48, ... 28 at +0x100; offsets below), several then tail
// jump to an update function with self (cases 2, 3, 4, 5, 7, 10, 14, 24, 27 and 11 after func_089338C4(self)); case 31 sets
// the byte self->+0x15E and returns 1.
void func_089348D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t low = ctx.gpr[6];
    const std::uint32_t high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t handle = call_set(rt, ctx, 0x089363FCu, {self});
    const std::uint32_t kind = call_set(rt, ctx, 0x0893656Cu, {handle, ctx.gpr[5], low, high});
    struct Case {
        std::uint16_t first;
        std::uint16_t second;
        std::uint32_t tail;
    };
    static constexpr Case kCases[32] = {
        {0, 0, 0},           {0x18, 0x1C, 0},     {0x20, 0x24, 0x08933A64u}, {0x48, 0x4C, 0x08933C5Cu},
        {0xD8, 0xDC, 0x08933FB8u}, {0xE0, 0xE4, 0x08934090u}, {0x28, 0x2C, 0}, {0x78, 0x7C, 0x08933B0Cu},
        {0x70, 0x74, 0},     {0x68, 0x6C, 0},     {0x38, 0x3C, 0x089339D4u}, {0x40, 0x44, 0x0892ED70u},
        {0x30, 0x34, 0},     {0xA0, 0xA4, 0},     {0xA8, 0xAC, 0x08933BB4u}, {0x80, 0x84, 0},
        {0x88, 0x8C, 0},     {0x90, 0x94, 0},     {0x98, 0x9C, 0},     {0xD0, 0xD4, 0},
        {0xC8, 0xCC, 0},     {0xB8, 0xBC, 0},     {0xB0, 0xB4, 0},     {0xC0, 0xC4, 0},
        {0x50, 0x54, 0x08933EB0u}, {0x58, 0x5C, 0}, {0x60, 0x64, 0},   {0xF0, 0xF4, 0x089341A0u},
        {0x100, 0x104, 0},   {0xE8, 0xEC, 0},     {0xF8, 0xFC, 0},     {0, 0, 0}};
    ctx.gpr[2] = kind < 0x20u ? 0x08C8B268u + kind * 4u : 0u;
    if (kind >= 0x20u || kind == 0u) return;
    if (kind == 31u) {
        put8(rt, self + 0x15Eu, 1u);
        ctx.gpr[2] = 1u;
        return;
    }
    const Case &entry = kCases[kind];
    put(rt, self + entry.first, low);
    put(rt, self + entry.second, high);
    if (kind == 11u) call_set(rt, ctx, 0x089338C4u, {self});
    if (entry.tail != 0u) tail_call(ctx, entry.tail, {self});
}
// func_08A2C2B4(self): the same shape as func_08A1AC08 with another table: on first use (guard byte 0x08CF65A0) the 19
// words at 0x08CF65B8 are filled with the results of 19 builder functions (func_08A443E0 .. func_08A36D2C, in the order of
// the code); while the table words are non-zero func_08A7CC30(self->+0, word) runs for each; func_08AA3040(func_08A2C248(),
// self); func_08A4A3A0 / func_08A47388 / func_08A46DCC(self); four value objects (func_08A2C594, func_08A3D394,
// func_08A30AC8, func_08A2D068 at frame +0xC / +8 / +4 / +0) handed to func_08A7CE50(self->+0, object) (target checked
// against 0x08CAC0D0) and destroyed; then eighteen update functions on self (func_08A46340 .. func_08A4565C).
void func_08A2C2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    constexpr std::uint32_t guard = 0x08CF65A0u;
    constexpr std::uint32_t table = 0x08CF65B8u;
    constexpr std::uint32_t message = 0x08CAC0D0u;
    if (sext8(byte_u(rt, guard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        static constexpr std::uint32_t kBuilders[19] = {0x08A443E0u, 0x08A43C90u, 0x08A40AD0u, 0x08A40ADCu, 0x08A3E9A4u,
                                                        0x08A3D6CCu, 0x08A3A2CCu, 0x08A398B0u, 0x08A38A2Cu, 0x08A37D0Cu,
                                                        0x08A34D34u, 0x08A3309Cu, 0x08A32264u, 0x08A3CB38u, 0x08A34088u,
                                                        0x08A2DDA0u, 0x08A2D108u, 0x08A31CBCu, 0x08A36D2Cu};
        for (std::uint32_t index = 0u; index < 19u; ++index) put(rt, table + index * 4u, call_set(rt, ctx, kBuilders[index], {}));
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    ctx.gpr[2] = word(rt, table);
    if (ctx.gpr[2] != 0u) {
        std::uint32_t entry = table;
        do {
            const std::uint32_t target = checked(rt, ctx, word(rt, self), message);
            call_set(rt, ctx, 0x08A7CC30u, {target, word(rt, entry)});
            entry += 4u;
        } while (word(rt, entry) != 0u);
    }
    const std::uint32_t found = call_set(rt, ctx, 0x08A2C248u, {});
    call_set(rt, ctx, 0x08AA3040u, {found, self});
    call_set(rt, ctx, 0x08A4A3A0u, {self});
    call_set(rt, ctx, 0x08A47388u, {self});
    call_set(rt, ctx, 0x08A46DCCu, {self});
    static constexpr std::uint32_t kMakers[4] = {0x08A2C594u, 0x08A3D394u, 0x08A30AC8u, 0x08A2D068u};
    for (std::uint32_t index = 0u; index < 4u; ++index) {
        const std::uint32_t temporary = frame.at(0xCu - index * 4u);
        const std::uint32_t target = checked(rt, ctx, word(rt, self), message);
        call_set(rt, ctx, kMakers[index], {temporary});
        call_set(rt, ctx, 0x08A7CE50u, {target, temporary});
        call_set(rt, ctx, kDestroy, {temporary});
    }
    static constexpr std::uint32_t kUpdates[18] = {0x08A46340u, 0x08A46B74u, 0x08A4691Cu, 0x08A46A48u, 0x08A46CA0u, 0x08A459E0u,
                                                   0x08A45B0Cu, 0x08A45C38u, 0x08A45D64u, 0x08A45E90u, 0x08A45FBCu, 0x08A460E8u,
                                                   0x08A458B4u, 0x08A46214u, 0x08A45404u, 0x08A45788u, 0x08A45530u, 0x08A4565Cu};
    for (const std::uint32_t update : kUpdates) call_set(rt, ctx, update, {self});
}
// func_088D8CA8(self, source): the member-wise copy assignment of four shared-pointer pairs {pointer +0, control block +4}
// at source + 0 / 8 / 0x10 / 0x18 into self + 0x678 + the same offsets: the pointer is copied; when the control block
// differs from the target's (read before the pointer store) its use count goes up, the target's old block is released
// (use count; virtual slot 8, then weak count +8 and slot 0xC on the last) and the new block stored. The rest is a tail
// jump to func_08B90024(target + 0x20, source + 0x20).
void func_088D8CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t target = self + 0x678u;
    for (std::uint32_t offset = 0u; offset < 0x20u; offset += 8u) {
        const std::uint32_t pointer = word(rt, source + offset);
        const std::uint32_t earlier = word(rt, target + offset + 4u);
        put(rt, target + offset, pointer);
        const std::uint32_t block = word(rt, source + offset + 4u);
        if (block == earlier) continue;
        if (block != 0u) count_up(rt, ctx, block + 4u);
        const std::uint32_t old = word(rt, target + offset + 4u);
        if (old != 0u) release_shared(rt, ctx, old);
        put(rt, target + offset + 4u, block);
    }
    tail_call(ctx, 0x08B90024u, {target + 0x20u, source + 0x20u});
}
} // namespace hot_batch_113
} // namespace gt::game

#define HOT113(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_113::name, gt::ReturnKind::kind)

// HOT113(0x088DEA1Cu, func_088DEA1C, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A13BE0u, func_08A13BE0, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x0888BD14u, func_0888BD14, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A14D6Cu, func_08A14D6C, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08A1AC08u, func_08A1AC08, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x08BAC714u, func_08BAC714, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x0889E258u, func_0889E258, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT113(0x089348D0u, func_089348D0, Word);
// HOT113(0x08A2C2B4u, func_08A2C2B4, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT113(0x088D8CA8u, func_088D8CA8, Word);  // batch 113: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
