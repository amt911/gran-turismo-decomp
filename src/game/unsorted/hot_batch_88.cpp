// Hot batch 88: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off), the same selection as batches 85-87
// (main includes batch 87, 6,059 functions). Before reading any function its address was searched for in src/ (main and the open PR branches: none). Candidates without VFPU, without imports that the harness cannot replay (calls into the import
// stubs from 0x08C70000 on were left out), without endless loops, jump tables and multi-entry blobs (func_08B207A4 shares its bytes with three other entry points, func_08AC7EDC is a worker-thread loop); each of the 71 written was read by hand word by
// word with `tools/disasm.py` (branch targets and relocations resolved by the tool, every delay slot part of its branch's path).
//
//  - bit, range and table helpers (func_08B1CA60 a bit writer, func_08B2068C a wrapping or clamped position, func_08BB1A00 the sift-down of a heap, func_08BFA640 the recursion of a stable sort, func_08C4FF60 a stream cipher, func_08B71DC8 double to int with
//    saturation, func_08B8A8A8, func_08AD5CE8, func_08AE9F98, func_088E96F4, func_088F8BAC, func_088F9008, func_0887CCA8, func_089FB3A4, func_08BCF61C, func_0885CBCC, func_088D5028) and the vector reserve family (`vector_reserve<Shift>`: func_08B893E8,
//    func_08B894E4; func_08B904D8 with the other allocator; the range copy func_08B8AF08);
//  - constructors with guarded statics (func_088710DC, func_0887F4FC, func_0886F5FC, func_08BA3718), a type-key lookup (`type_key_cast`: func_08BB9C24, func_08BB9E4C) and a destructor (func_08B958E8);
//  - script natives of the Adhoc classes: getters, setters and registration tables over holders and string temporaries (func_0880CE2C, func_0880F470, func_0881EAD0, func_0881FDEC, func_088213BC, func_08A25FAC, func_08A213C0, func_088388BC, func_0883C4B4,
//    func_08855C68, func_08829CC4, func_0882B744, func_08835E1C, func_088381F8, func_08994994, func_0899EF08, func_089D30D4, func_089F01F4, func_08A9FA9C, func_08A3BD88 and the property wrappers `property_accessor`, `property_pair_b`, `bool_property_a`, `bool_property_b`).
//
// Written but not registered (the commented HOT88 lines and each function's comment say why): four whose every case stops on a held LwMutex (func_0897AEE4, func_08A4AE9C, func_08BCF9E4, func_08A8712C), two that reach an import the harness does not replay
// (func_08AB9B04 sceUtility, func_08A37510 sceIoRead), nine without a compared case that changed memory (func_088285AC, func_088286B8, func_08828C8C, func_088341EC, func_088941A0, func_088D7158, func_0883365C, func_08845BA8, func_0898BAB4: the getters
// were compared, the setters and the copy were not) and func_088A1A3C (no route called it in the fast gates).
// func_088710DC runs only inside the cases of its decompiled parent func_0887F4FC (the parent's single call per route swallows its compared calls: FINDINGS, batch 86), so it is registered NESTED (return contract audited: `tools.contract_audit` 0);
// the gate counts it as `nested in 6 equal / 0 mismatched cases`.
//
// Compared on their main path but with a side path read from the asm only (each comment lists what the cases did not take): the second round of func_08B1CA60, the wrap-around and clamp paths of func_08B2068C, the walk and recursion of func_08969F64 (flag 0 only),
// the main path of func_088A1BC8 (the virtual slot 0x7C always answered 0), the deeper walk of func_08BB1A00, the recursive halves of func_08BFA640 (func_08BFA07C only), the saturating cases of func_08B71DC8, the getter half of func_0880F470 / func_08835E1C /
// func_08828ABC (setter only) and of func_088342F4 / func_0884A5CC / func_0884A6DC (the other half), and func_08994994 / func_0899EF08 / func_089D30D4 (one mode each).
// Measured on a quiet host (load average 1-5): the usual route times, uncapped; func_08BFA640 with GT_DECOMP_DENSE (58 calls, 3 cases that changed memory).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest copies from ctx.
// Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's), and the callee-saved registers (s0-s7, fp) hold the original's values around the calls (`SavedRegs`
// restores the entry values on the way out, like the original's epilogue): a callee may store the caller's s0 (FINDINGS, batch 84). The delay slot of a `jal` runs BEFORE the call: a move from v0 there captures the
// PREVIOUS call's result (func_08C4FF60, func_0883365C and func_08BCF61C read it that way). v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the early returns; the other caller-saved
// registers (a0-a3, t0-t9) are set to the original's value where it is cheap and a callee could read them, not otherwise (the gate compares v0, s0-s7, sp, ra and RAM).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_88 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame and restores them before it returns or tail-calls.
class SavedRegs {
public:
    explicit SavedRegs(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
    std::uint32_t saved_fp_;
};

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08B1CA60(this, value (a2:a3), count (t0)): the bit writer of a stream object. this[4] = the output pointer, this[8] = the byte being filled, this[0xC] = the bits already in it (0-7). The `count` top bits of the 64-bit value (the value is first
// shifted left by 64 - count) are appended, most significant first, a byte at a time: each round takes min(8 - bits, count left) bits; a full byte is stored at the pointer and the pointer moves on. After the last round a partly filled byte is stored at the
// pointer without moving it, and the three fields are written back. v0 = the byte being filled (low 8 bits).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a count that outgrows the byte in progress (`room < left`: the byte is completed and stored, the pointer advances, 0x08B1CB14-0x08B1CB20, and a second round runs) never occurred: every compared call added its bits to the byte in one round and only the partly filled byte was stored.
void func_08B1CA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::int32_t count = signed_of(ctx.gpr[8]);
    std::uint32_t pending = byte_u(rt, self + 8u);
    std::uint32_t cursor = word(rt, self + 4u);
    std::uint32_t bits = word(rt, self + 0xCu);
    std::uint64_t value = (static_cast<std::uint64_t>(ctx.gpr[7]) << 32u | ctx.gpr[6]) << ((0x40u - ctx.gpr[8]) & 63u);
    std::int32_t left = count;
    if (left != 0) {
        do {
            const std::int32_t room = 8 - signed_of(bits);
            std::uint32_t chunk;
            if (room < left) {
                chunk = static_cast<std::uint32_t>(room);
                left -= room;
            } else {
                chunk = static_cast<std::uint32_t>(left);
                left = 0;
            }
            pending |= static_cast<std::uint32_t>(value >> ((bits + 0x38u) & 63u));
            bits += chunk;
            if (bits == 8u) {
                rt.memory().store8(cursor, static_cast<std::uint8_t>(pending));
                bits = 0u;
                ++cursor;
                pending = 0u;
            }
            value <<= (chunk & 63u);
        } while (left != 0);
    }
    ctx.gpr[2] = pending & 0xFFu;
    if (bits != 0u) rt.memory().store8(cursor, static_cast<std::uint8_t>(pending));
    put(rt, self + 0xCu, bits);
    put(rt, self + 4u, cursor);
    rt.memory().store8(self + 8u, static_cast<std::uint8_t>(ctx.gpr[2]));
}

// func_08B2068C(this, delta): a position this[0] moved by `delta` inside the range [this[4], this[8]) (empty range: nothing happens, v0 = 0). With this[0xC] set the position wraps around (this[0xD] = 1 when the new position was outside the range) by
// adding or subtracting the range length until it is inside; with this[0xC] clear it is clamped to this[4] .. this[8] - 1. v0 = 1 when the position changed, else 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the empty range (0x08B20694), the wrap-around mode (this[0xC] set: the outside flag at this[0xD], the add loop 0x08B206E8-0x08B206F8 and the subtract loop 0x08B2070C-0x08B20720) and both clamps (position below the low end 0x08B2072C, at or above the high end 0x08B20740) never ran, and the answer was always 0 (the position unchanged): the clamp mode was only compared with the position already inside the range -> the wrap and clamp paths are read from the asm only.
void func_08B2068C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::int32_t low = signed_of(word(rt, self + 4u)), high = signed_of(word(rt, self + 8u));
    ctx.gpr[7] = static_cast<std::uint32_t>(low);
    ctx.gpr[8] = static_cast<std::uint32_t>(high);
    if (low == high) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::int32_t old = signed_of(word(rt, self));
    std::int32_t position = static_cast<std::int32_t>(static_cast<std::uint32_t>(old) + ctx.gpr[5]);
    put(rt, self, static_cast<std::uint32_t>(position));
    if (byte_u(rt, self + 0xCu) != 0u) {
        rt.memory().store8(self + 0xDu, (position < low || position >= high) ? 1u : 0u);
        const std::uint32_t length = static_cast<std::uint32_t>(high) - static_cast<std::uint32_t>(low);
        if (position < low) {
            do {
                position = static_cast<std::int32_t>(static_cast<std::uint32_t>(position) + length);
                put(rt, self, static_cast<std::uint32_t>(position));
            } while (position < low);
        }
        if (position >= high) {
            position = static_cast<std::int32_t>(static_cast<std::uint32_t>(position) - length);
            while (position >= high) position = static_cast<std::int32_t>(static_cast<std::uint32_t>(position) - length);
            put(rt, self, static_cast<std::uint32_t>(position));
        }
    } else {
        if (position < low) {
            position = low;
            put(rt, self, static_cast<std::uint32_t>(low));
        }
        if (position >= high) {
            position = high - 1;
            put(rt, self, static_cast<std::uint32_t>(position));
        }
    }
    ctx.gpr[6] = static_cast<std::uint32_t>(position);
    ctx.gpr[2] = old != position ? 1u : 0u;
}

// func_088D5028(this, dest): size = func_088D4808(this); when size > 0x60, memset(dest, 0, size); then the 0x60 bytes at *this are copied to dest (words, four at a time); v0 = dest + size.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a size above 0x60 (the memset of the whole destination, 0x088D5054-0x088D505C) never occurred: the size was always 0x60 or less.
void func_088D5028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = self;
    ctx.gpr[16] = destination;
    const std::uint32_t size = call_keep(rt, ctx, 0x088D4808u, {self});
    ctx.gpr[18] = size;
    ctx.gpr[2] = size - 0x60u;
    if (signed_of(size - 0x60u) > 0) {
        ctx.gpr[4] = destination;
        ctx.gpr[5] = 0u;
        (void)call_keep(rt, ctx, 0x08B36018u, {destination, 0u, size});
    }
    const std::uint32_t source = word(rt, self);
    for (std::uint32_t at = 0u; at < 0x60u; at += 0x10u) {
        const std::uint32_t w0 = word(rt, source + at), w1 = word(rt, source + at + 4u), w2 = word(rt, source + at + 8u), w3 = word(rt, source + at + 0xCu);
        put(rt, destination + at, w0);
        put(rt, destination + at + 4u, w1);
        put(rt, destination + at + 8u, w2);
        put(rt, destination + at + 0xCu, w3);
    }
    ctx.gpr[2] = destination + size;
}

// func_088F8BAC(this, out, max): walks the four 8-byte slots of this (slot i = this + 8 * i, skipping those whose bit i is set in the bit set at this + 0x2C); for each of the two object pointers at slot + 4 and slot + 8 that is set, the virtual slot 0x24 is called with
// (object); when it answers non-zero the counter n grows (the object is stored at out[n] when `out` is set and n < max, out advances either way). v0 = n.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a slot whose bit is set in the bit set at this + 0x2C (skipped, 0x088F8C14) never occurred, and the store into `out` was always taken (`out` set and n < max).
void func_088F8BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], limit = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    ctx.gpr[20] = self;
    ctx.gpr[30] = out;
    ctx.gpr[22] = 0u;
    ctx.gpr[19] = 0u;
    std::uint32_t count = 0u, slot = self, index = 0u;
    std::uint32_t out_cursor = 0u;
    do {
        const std::uint32_t bits = word(rt, self + 0x2Cu + ((index >> 5u) << 2u));
        ctx.gpr[3] = (bits >> (index & 31u)) & 1u;
        if (ctx.gpr[3] == 0u) {
            out_cursor = out + count * 4u;
            ctx.gpr[21] = out_cursor;
            ctx.gpr[18] = 0u;
            ctx.gpr[23] = 2u;
            std::uint32_t cursor = slot + 4u;
            std::uint32_t object = word(rt, cursor);
            for (std::uint32_t round = 1u; round <= 2u; ++round) {
                ctx.gpr[17] = cursor + 4u;
                ctx.gpr[18] = round;
                ctx.gpr[16] = object;
                cursor += 4u;
                if (object != 0u) {
                    const std::uint32_t vtable = word(rt, object);
                    const std::uint32_t function = word(rt, vtable + 0x24u);
                    ctx.gpr[4] = object;
                    ctx.gpr[3] = vtable;
                    ctx.gpr[2] = function;
                    if (call_keep(rt, ctx, function, {object}) != 0u) {
                        const bool below = signed_of(count) < signed_of(limit);
                        ctx.gpr[3] = limit;
                        ctx.gpr[2] = below ? 1u : 0u;
                        ++count;
                        ctx.gpr[22] = count;
                        if (out != 0u && below) put(rt, out_cursor, object);
                        out_cursor += 4u;
                        ctx.gpr[21] = out_cursor;
                    }
                }
                if (round != 2u) object = word(rt, cursor);
            }
        }
        ++index;
        ctx.gpr[19] = index;
        slot += 8u;
        ctx.gpr[20] = slot;
    } while (index != 4u);
    ctx.gpr[2] = count;
}

// func_08972AB0(this, ref): a string temporary at sp+4 (vtable D_08CCD9C0, data D_08D74FD0 + 0xC (the shared empty body), a -1 and the address sp+1) is filled by the virtual slot 8 of *ref called with (ref, sp+4); the temporary's vtable becomes D_08CCD990 and its body is released
// (unless it is the shared empty one: func_08B60804(data - 4, -1) and, when that answers <= 0, func_08B8542C(body, sp)); then func_08965DDC(this, byte at sp+1). v0 = that call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty body (0x08972B20) and a remaining reference (func_08B60804 answering > 0, which skips the free, 0x08972B34) never occurred: the body was always released and freed.
void func_08972AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = 0x08D74FD0u;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    const std::uint32_t vtable = word(rt, ref);
    const std::uint32_t function = word(rt, vtable + 8u);
    ctx.gpr[4] = ref;
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[6] = vtable;
    ctx.gpr[3] = frame.at(1u);
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {ref, frame.at(4u)});
    const std::uint32_t data = word(rt, frame.at(8u));
    const std::uint32_t body = data - 0xCu;
    ctx.gpr[3] = data;
    ctx.gpr[17] = body;
    ctx.gpr[5] = 0xFFFFFFFFu;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[2] = 0x08CCD990u;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D74FD0u) {
        const std::uint32_t references = call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (signed_of(references) <= 0) (void)call_keep(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    const std::uint32_t byte = byte_u(rt, frame.at(1u));
    ctx.gpr[5] = byte;
    ctx.gpr[4] = self;
    (void)call_keep(rt, ctx, 0x08965DDCu, {self, byte});
}

// func_08BB9C24 / func_08BB9E4C (a family: only the second guarded static differs): the pointer a0 (null: v0 = 0) holds an object o; its virtual slot 8 answers a type key (null o: the key is the holder D_08D75878, a guarded static zeroed on first use
// through func_08B6441C / func_08B64494 with the guard D_08D75290); a second guarded static `second_object` (guard `second_guard`) is zeroed the same way; v0 = *a0 + 4 when the key equals that second static, else 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null a0 (v0 = 0), a null first object (the guarded static holder D_08D75878, its acquire and zeroing, 0x08BB9C68-0x08BB9CA8), the first-use initialisation of the second guarded static (0x08BB9CC8-0x08BB9CE8) and a key different from the second static (v0 = 0, 0x08BB9CF0) never ran: the key was always the virtual answer and equal to the second static.
inline void type_key_cast(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t second_guard, std::uint32_t second_object) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    if (self == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t object = word(rt, self);
    ctx.gpr[4] = object;
    std::uint32_t key;
    if (object != 0u) {
        const std::uint32_t vtable = word(rt, object);
        const std::uint32_t function = word(rt, vtable + 8u);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        key = call_keep(rt, ctx, function, {object});
        ctx.gpr[17] = key;
    } else {
        const std::uint32_t guard = 0x08D75290u, holder = 0x08D75878u;
        ctx.gpr[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, guard)));
        ctx.gpr[17] = guard;
        key = holder;
        if (byte_at(rt, guard) == 0) {
            ctx.gpr[4] = guard;
            if (call_keep(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
                ctx.gpr[3] = 0x08D70000u;
                put(rt, holder + 4u, 0u);
                put(rt, holder + 8u, 0u);
                put(rt, holder, 0u);
                ctx.gpr[17] = holder;
                ctx.gpr[4] = guard;
                (void)call_keep(rt, ctx, 0x08B64494u, {guard});
            }
        }
        ctx.gpr[17] = holder;
    }
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, second_guard)));
    ctx.gpr[18] = second_guard;
    ctx.gpr[19] = 0x08D70000u;
    if (byte_at(rt, second_guard) == 0) {
        ctx.gpr[4] = second_guard;
        if (call_keep(rt, ctx, 0x08B6441Cu, {second_guard}) != 0u) {
            put(rt, second_object + 8u, 0u);
            put(rt, second_object + 4u, 0u);
            put(rt, second_object, 0u);
            ctx.gpr[4] = second_guard;
            (void)call_keep(rt, ctx, 0x08B64494u, {second_guard});
        }
    }
    ctx.gpr[2] = second_object;
    if (ctx.gpr[17] != second_object) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = word(rt, self) + 4u;
}
void func_08BB9C24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { type_key_cast(rt, ctx, 0x08D76050u, 0x08D76084u); }
void func_08BB9E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { type_key_cast(rt, ctx, 0x08D76048u, 0x08D76078u); }

// func_08B893E8 / func_08B894E4 (a family: the element size 1 << Shift, the largest element count, the range copy and the range destroy differ): std::vector<T>::reserve(this, n) with an allocator (func_08A5BC20(bytes, 4) / func_08A5BC54(block, bytes, 4)).
// n above the largest count calls func_08B5ADDC(D_08C986E4) (the length_error throw: it does not return); when the capacity (this[2] - this[0]) >> Shift is below n: a new block of n elements is allocated, [this[0], this[1]) is copied into it by copy(begin, end, block, sp) and
// the old elements destroyed by destroy(this[0], this[1], sp + 1), the old block is freed when set, and this[0..2] = (block, block + size, block + n elements). v0 = the new end, or the capacity compare (0) when nothing had to grow.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length_error throw (n above the largest count, 0x08B89414), a request that fits the capacity (0x08B8943C) and a vector that already owned a block (the func_08A5BC54 free, 0x08B89494) never occurred: every call grew an empty vector.
template <unsigned Shift>
inline void vector_reserve(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t maximum, std::uint32_t copy, std::uint32_t destroy) {
    const std::uint32_t self = ctx.gpr[4], count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = self;
    ctx.gpr[2] = maximum < count ? 1u : 0u;
    if (maximum < count) {
        ctx.gpr[4] = 0x08C986E4u;
        (void)call_keep(rt, ctx, 0x08B5ADDCu, {0x08C986E4u});
        return;
    }
    const std::uint32_t begin = word(rt, self);
    ctx.gpr[18] = begin;
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - begin) >> Shift);
    ctx.gpr[2] = capacity < count ? 1u : 0u;
    if (!(capacity < count)) return;
    const std::uint32_t end = word(rt, self + 4u);
    ctx.gpr[16] = end;
    const std::uint32_t bytes = count << Shift;
    ctx.gpr[20] = bytes;
    ctx.gpr[2] = end - begin;
    ctx.gpr[19] = 0u;
    ctx.gpr[21] = static_cast<std::uint32_t>(signed_of(end - begin) >> Shift);
    ctx.gpr[4] = bytes;
    ctx.gpr[5] = 4u;
    const std::uint32_t block = call_keep(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    ctx.gpr[6] = block;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = end;
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[19] = block;
    (void)call_keep(rt, ctx, copy, {begin, end, block, frame.at(0u)});
    const std::uint32_t old_begin = word(rt, self), old_end = word(rt, self + 4u);
    ctx.gpr[4] = old_begin;
    ctx.gpr[5] = old_end;
    ctx.gpr[6] = frame.at(1u);
    (void)call_keep(rt, ctx, destroy, {old_begin, old_end, frame.at(1u)});
    const std::uint32_t old = word(rt, self);
    const std::uint32_t old_bytes = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - old) >> Shift) << Shift;
    ctx.gpr[4] = old;
    ctx.gpr[2] = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - old) >> Shift);
    if (old != 0u) {
        ctx.gpr[5] = old_bytes;
        ctx.gpr[6] = 4u;
        (void)call_keep(rt, ctx, 0x08A5BC54u, {old, old_bytes, 4u});
    }
    const std::uint32_t used = ctx.gpr[21] << Shift;
    ctx.gpr[2] = block + used;
    ctx.gpr[3] = block + bytes;
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + used);
    put(rt, self, block);
}
void func_08B893E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_reserve<5u>(rt, ctx, 0x07FFFFFFu, 0x08B89238u, 0x08B891ACu); }
void func_08B894E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_reserve<4u>(rt, ctx, 0x0FFFFFFFu, 0x08B891ECu, 0x08B891BCu); }

// func_08B904D8(this, n): the same reserve for 16-byte elements with the other allocator (func_08B35DA0(bytes) allocates, func_08B35254(block) frees), the range copy func_08B9045C(begin, end, block, sp) and the destroy func_08B8FE44(this[0], this[1], sp + 1); n above 0x0FFFFFFF
// calls func_08B5ADDC(D_08C9F59C) (the length_error throw). A request of 0 elements allocates nothing (the block stays 0). v0 = the new end, or the capacity compare (0) when nothing had to grow.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length_error throw (0x08B90504), a request that fits the capacity (0x08B9052C), an empty request (no allocation, 0x08B90540) and a vector that already owned a block (the func_08B35254 free, 0x08B90580) never occurred: every call grew an empty vector.
void func_08B904D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    ctx.gpr[2] = 0x0FFFFFFFu < count ? 1u : 0u;
    if (0x0FFFFFFFu < count) {
        ctx.gpr[4] = 0x08C9F59Cu;
        (void)call_keep(rt, ctx, 0x08B5ADDCu, {0x08C9F59Cu});
        return;
    }
    const std::uint32_t begin = word(rt, self);
    ctx.gpr[17] = begin;
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - begin) >> 4u);
    ctx.gpr[2] = capacity < count ? 1u : 0u;
    ctx.gpr[19] = 0u;
    if (!(capacity < count)) return;
    const std::uint32_t end = word(rt, self + 4u);
    ctx.gpr[18] = end;
    ctx.gpr[20] = 0u;
    ctx.gpr[2] = end - begin;
    const std::uint32_t used = static_cast<std::uint32_t>(signed_of(end - begin) >> 4u);
    ctx.gpr[21] = used;
    std::uint32_t block = 0u, bytes = 0u;
    if (count != 0u) {
        bytes = count << 4u;
        ctx.gpr[20] = bytes;
        ctx.gpr[4] = bytes;
        block = call_keep(rt, ctx, 0x08B35DA0u, {bytes});
        ctx.gpr[19] = block;
    }
    ctx.gpr[4] = begin;
    ctx.gpr[5] = end;
    ctx.gpr[6] = block;
    ctx.gpr[7] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const std::uint32_t old_begin = word(rt, self), old_end = word(rt, self + 4u);
    ctx.gpr[4] = old_begin;
    ctx.gpr[5] = old_end;
    ctx.gpr[6] = frame.at(1u);
    (void)call_keep(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const std::uint32_t old = word(rt, self);
    ctx.gpr[4] = old;
    if (old != 0u) {
        ctx.gpr[2] = used << 4u;
        (void)call_keep(rt, ctx, 0x08B35254u, {old});
    }
    ctx.gpr[2] = used << 4u;
    ctx.gpr[3] = block + bytes;
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + (used << 4u));
    put(rt, self, block);
    ctx.gpr[2] = block + (used << 4u);
}

// func_08AE9F98(): builds a sorted copy of the table of (key, value) pairs at D_08CE08AC (terminated by a zero key): D_08D41AC4 = {1, block, n}; the block comes from func_08AD84B4(8 * n, 1) (0: func_08AEA0A4() and v0 = 0), the n pairs are copied into it and
// func_08B7A3BC(block, n, 8, D_08AE9F78) (a qsort with its compare function) sorts them. v0 = 1.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty table (0x08AE9FC8) and the allocation failing (func_08AEA0A4(), v0 = 0, 0x08AEA094) never occurred.
void func_08AE9F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t head = 0x08D41AC4u, table = 0x08CE08ACu;
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = 0x08D40000u;
    put(rt, head, 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = head;
    put(rt, head + 4u, 0u);
    put(rt, head + 8u, 0u);
    std::uint32_t count = 0u;
    if (word(rt, table) != 0u) {
        std::uint32_t entry = table;
        std::uint32_t key;
        do {
            entry += 8u;
            key = word(rt, entry);
            put(rt, head + 8u, word(rt, head + 8u) + 1u);
            ++count;
        } while (key != 0u);
    }
    const std::uint32_t bytes = count << 3u;
    ctx.gpr[7] = bytes;
    ctx.gpr[4] = bytes;
    ctx.gpr[5] = 1u;
    const std::uint32_t block = call_keep(rt, ctx, 0x08AD84B4u, {bytes, 1u});
    ctx.gpr[4] = head;
    put(rt, head + 4u, block);
    if (block == 0u) {
        (void)call_keep(rt, ctx, 0x08AEA0A4u, {});
        ctx.gpr[2] = 0u;
        return;
    }
    if (word(rt, table) != 0u) {
        std::uint32_t offset = 0u, copied = 0u;
        std::uint32_t key;
        do {
            const std::uint32_t destination = offset + word(rt, head + 4u);
            put(rt, destination, word(rt, table + offset));
            ++copied;
            put(rt, destination + 4u, word(rt, table + offset + 4u));
            offset = copied << 3u;
            key = word(rt, table + offset);
        } while (key != 0u);
    }
    ctx.gpr[5] = word(rt, head + 8u);
    ctx.gpr[4] = word(rt, head + 4u);
    ctx.gpr[7] = 0x08AE9F78u;
    ctx.gpr[6] = 8u;
    (void)call_keep(rt, ctx, 0x08B7A3BCu, {word(rt, head + 4u), word(rt, head + 8u), 8u, 0x08AE9F78u});
    ctx.gpr[2] = 1u;
}

// func_088710DC(this): func_0887E1E0(this), this[0] = D_08CBF948; a 0xC0-byte member m = operator new (func_08B62344) is set up (m[0x80] = m[0x84] = 0, m[0x88] = the shared empty string data D_08D75298 + 0xC, byte m[0x8C] = 0, m[0x90] = m[0x94] = 0, the string slots
// m[0xA0], m[0xAC], m[0xB8] = that data, the bytes m[0x98], m[0xA4], m[0xB0] = 0), func_08B4E648(m) and func_08B4E648(m + 0x40); this[0xC] = m; the guarded static D_08D75368 (guard D_08D75360, func_08B6441C / func_08B64494) gets D_08CBF970 once; this[0x10] = D_08D75368.
// v0 = hi(guard) when the guard byte was set or acquired by another caller, else the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the acquire answering 0 (0x0887119C: the holder is set without the construction) never occurred.
void func_088710DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx);
    const std::uint32_t guard = 0x08D75360u, holder = 0x08D75368u, empty = 0x08D75298u + 0xCu;
    ctx.gpr[16] = self;
    (void)call_keep(rt, ctx, 0x0887E1E0u, {self});
    ctx.gpr[2] = 0x08CBF948u;
    put(rt, self, 0x08CBF948u);
    ctx.gpr[4] = 0xC0u;
    const std::uint32_t member = call_keep(rt, ctx, 0x08B62344u, {0xC0u});
    ctx.gpr[17] = member;
    ctx.gpr[2] = empty;
    ctx.gpr[16] = self + 0xCu;
    put(rt, member + 0x80u, 0u);
    put(rt, member + 0x84u, 0u);
    put(rt, member + 0x88u, empty);
    rt.memory().store8(member + 0x8Cu, 0u);
    put(rt, member + 0x90u, 0u);
    put(rt, member + 0x94u, 0u);
    put(rt, member + 0xA0u, empty);
    put(rt, member + 0xACu, empty);
    put(rt, member + 0xB8u, empty);
    ctx.gpr[3] = member + 0xC4u;
    ctx.gpr[4] = 0xFFFFFFFFu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = member;
    (void)call_keep(rt, ctx, 0x08B4E648u, {member});
    ctx.gpr[4] = member + 0x40u;
    (void)call_keep(rt, ctx, 0x08B4E648u, {member + 0x40u});
    for (std::uint32_t i = 0u; i < 3u; ++i) rt.memory().store8(member + 0x98u + i * 0xCu, 0u);
    ctx.gpr[2] = member + 0x24u;
    ctx.gpr[3] = 3u;
    ctx.gpr[4] = 3u;
    put(rt, self + 0xCu, member);
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, guard)));
    ctx.gpr[17] = guard;
    ctx.gpr[18] = holder;
    if (byte_at(rt, guard) != 0) {
        ctx.gpr[2] = 0x08D70000u;
    } else {
        ctx.gpr[4] = guard;
        if (call_keep(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            ctx.gpr[3] = 0x08D70000u;
            put(rt, holder, 0x08CBF970u);
            ctx.gpr[4] = guard;
            (void)call_keep(rt, ctx, 0x08B64494u, {guard});
        } else {
            ctx.gpr[2] = 0x08D70000u;
        }
    }
    put(rt, self + 0x10u, holder);
}

// func_088213BC(this): registers five natives of a script class, each as func_08B86FB0(this[0], name, function) after the null check of this[0] (func_08A5BB7C(D_08C995F4) when it is null; this[0] is read again before each): D_08C995FC -> D_088214CC, D_08C9960C -> D_08821514,
// D_08C99620 -> D_088216C0, D_08C99638 -> D_08821C4C; the fifth, D_08C99650 -> D_0882160C, is a tail call.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null-object assertions (0x088213D0, 0x08821400, 0x08821430, 0x08821460, 0x08821490) never occurred.
void func_088213BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr std::uint32_t kName[5] = {0x08C995FCu, 0x08C9960Cu, 0x08C99620u, 0x08C99638u, 0x08C99650u};
    static constexpr std::uint32_t kFunction[5] = {0x088214CCu, 0x08821514u, 0x088216C0u, 0x08821C4Cu, 0x0882160Cu};
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t last_object;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        ctx.gpr[17] = self;
        std::uint32_t object = word(rt, self);
        ctx.gpr[16] = object;
        for (unsigned i = 0u; i < 5u; ++i) {
            if (object == 0u) {
                ctx.gpr[4] = 0x08C995F4u;
                (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C995F4u});
            }
            ctx.gpr[5] = kName[i];
            ctx.gpr[6] = kFunction[i];
            ctx.gpr[4] = object;
            if (i == 4u) break;
            (void)call_keep(rt, ctx, 0x08B86FB0u, {object, kName[i], kFunction[i]});
            object = word(rt, self);
            ctx.gpr[16] = object;
        }
        last_object = object;
    }
    tail_call(ctx, 0x08B86FB0u, {last_object, kName[4], kFunction[4]});
}

// func_08828ABC / func_08828C8C (a family: the accessor pair and the holder maker differ; the second normalises the written value to 0 / 1): a script property of the object o that func_088248E4(sp+4) fills in (null: func_08A5BB7C(D_08C99B4C) first), whose member o[0x14] is the
// property store p. With argc <= 0 it is a getter: make(sp, get(p)), copied to `out` by func_08A5BAD8 unless it is `out`, destroyed (v0 is that call's); otherwise a setter: the argument object *args (null: func_08A5BB7C(D_08C99B24) first) answers its virtual slot 0x3C and set(p, answer)
// stores it (v0 is the setter's).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null-object assertion (0x08828AF8) and the whole setter half (argc > 0, 0x08828B14-0x08828B54) never ran; `out` was never the result holder (0x08828B6C).
template <bool Normalise>
inline void property_accessor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t set, std::uint32_t get, std::uint32_t make) {
    const std::uint32_t out = ctx.gpr[4], argc = ctx.gpr[6], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t holder = frame.at(4u);
    ctx.gpr[19] = holder;
    ctx.gpr[20] = out;
    ctx.gpr[4] = holder;
    ctx.gpr[18] = args;
    ctx.gpr[17] = argc;
    (void)call_keep(rt, ctx, 0x088248E4u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const std::uint32_t store = word(rt, object + 0x14u);
    ctx.gpr[19] = store;
    ctx.gpr[4] = holder;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    if (signed_of(argc) > 0) {
        const std::uint32_t argument = word(rt, args);
        ctx.gpr[16] = argument;
        ctx.gpr[4] = 0x08C99B24u;
        if (argument == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const std::uint32_t vtable = word(rt, argument);
        const std::uint32_t function = word(rt, vtable + 0x3Cu);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        ctx.gpr[4] = argument;
        const std::uint32_t answer = call_keep(rt, ctx, function, {argument});
        const std::uint32_t value = Normalise ? (answer != 0u ? 1u : 0u) : answer;
        ctx.gpr[5] = value;
        ctx.gpr[4] = store;
        (void)call_keep(rt, ctx, set, {store, value});
        return;
    }
    ctx.gpr[4] = store;
    const std::uint32_t current = call_keep(rt, ctx, get, {store});
    const std::uint32_t result = frame.at(0u);
    ctx.gpr[5] = current;
    ctx.gpr[4] = result;
    (void)call_keep(rt, ctx, make, {result, current});
    ctx.gpr[5] = word(rt, result);
    ctx.gpr[4] = out;
    if (out != result) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
    ctx.gpr[4] = result;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {result});
}
void func_08828ABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { property_accessor<false>(rt, ctx, 0x0885BBB0u, 0x0885BBBCu, 0x08A85B1Cu); }

// func_088341EC / func_088342F4 (a family: the three accessors differ): a boolean script property of the object o that func_088297A8(sp+4) fills in (null: func_08A5BB7C(D_08C9A2F8) first), p = func_088294D0(o). With argc <= 0 a getter: func_08A85B1C(sp, get(p)), copied to
// `out` by func_08A5BAD8 unless it is `out`, destroyed. Otherwise the argument object *args (null: func_08A5BB7C(D_08C9A2B4) first) answers its virtual slot 0x3C and set_true(p) / set_false(p) runs for a non-zero / zero answer. v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the getter half (argc <= 0, 0x08834354), the null-object assertion and the null-argument assertion never ran: only the setter (a zero or non-zero answer) was compared.
inline void bool_property_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t set_true, std::uint32_t set_false, std::uint32_t get) {
    const std::uint32_t out = ctx.gpr[4], argc = ctx.gpr[6], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t holder = frame.at(4u);
    ctx.gpr[20] = holder;
    ctx.gpr[21] = out;
    ctx.gpr[4] = holder;
    ctx.gpr[19] = args;
    ctx.gpr[18] = argc;
    (void)call_keep(rt, ctx, 0x088297A8u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C9A2F8u;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    ctx.gpr[4] = object;
    const std::uint32_t store = call_keep(rt, ctx, 0x088294D0u, {object});
    ctx.gpr[4] = holder;
    ctx.gpr[17] = store;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    if (signed_of(argc) > 0) {
        const std::uint32_t argument = word(rt, args);
        ctx.gpr[16] = argument;
        ctx.gpr[4] = 0x08C9A2B4u;
        if (argument == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const std::uint32_t vtable = word(rt, argument);
        const std::uint32_t function = word(rt, vtable + 0x3Cu);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        ctx.gpr[4] = argument;
        const std::uint32_t answer = call_keep(rt, ctx, function, {argument});
        ctx.gpr[4] = store;
        (void)call_keep(rt, ctx, answer != 0u ? set_true : set_false, {store});
        return;
    }
    ctx.gpr[4] = store;
    const std::uint32_t current = call_keep(rt, ctx, get, {store});
    ctx.gpr[5] = current;
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), current});
    ctx.gpr[5] = word(rt, frame.at(0u));
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_088342F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool_property_a(rt, ctx, 0x0885EF50u, 0x0885EF44u, 0x0885EF24u); }

// func_0884A5CC / func_0884A6DC (a family: the two accessors differ): a boolean script property of o = func_08846E50(the object that func_08847008 fills in; null: func_08A5BB7C(D_08C9CBBC) first). With argc > 0 a setter: the argument object *args (null: func_08A5BB7C(D_08C9CB80)
// first) answers its virtual slot 0x3C and set(o, answer != 0) stores it; otherwise a getter: func_08A85B1C(sp, get(o)), copied to `out` by func_08A5BAD8 unless it is `out`, destroyed. v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the setter half (argc > 0, 0x0884A5E8 / 0x0884A6F8), the null-object assertion of the getter and `out` being the holder never ran: only the getter was compared.
inline void bool_property_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t set, std::uint32_t get) {
    const std::uint32_t out = ctx.gpr[4], argc = ctx.gpr[6], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = out;
    ctx.gpr[18] = args;
    if (signed_of(argc) > 0) {
        const std::uint32_t holder = frame.at(8u);
        ctx.gpr[19] = holder;
        ctx.gpr[4] = holder;
        (void)call_keep(rt, ctx, 0x08847008u, {holder});
        std::uint32_t object = word(rt, holder);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08C9CBBCu;
        if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        ctx.gpr[4] = object;
        const std::uint32_t target = call_keep(rt, ctx, 0x08846E50u, {object});
        ctx.gpr[4] = holder;
        ctx.gpr[17] = target;
        (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
        const std::uint32_t argument = word(rt, args);
        ctx.gpr[16] = argument;
        ctx.gpr[4] = 0x08C9CB80u;
        if (argument == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const std::uint32_t vtable = word(rt, argument);
        const std::uint32_t function = word(rt, vtable + 0x3Cu);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = function;
        ctx.gpr[4] = argument;
        const std::uint32_t answer = call_keep(rt, ctx, function, {argument});
        ctx.gpr[5] = answer != 0u ? 1u : 0u;
        ctx.gpr[4] = target;
        (void)call_keep(rt, ctx, set, {target, answer != 0u ? 1u : 0u});
        return;
    }
    const std::uint32_t holder = frame.at(4u);
    ctx.gpr[18] = holder;
    ctx.gpr[4] = holder;
    (void)call_keep(rt, ctx, 0x08847008u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C9CBBCu;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    ctx.gpr[4] = object;
    const std::uint32_t target = call_keep(rt, ctx, 0x08846E50u, {object});
    ctx.gpr[16] = target;
    ctx.gpr[4] = holder;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    ctx.gpr[4] = target;
    const std::uint32_t current = call_keep(rt, ctx, get, {target});
    ctx.gpr[5] = current;
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A85B1Cu, {frame.at(0u), current});
    ctx.gpr[5] = word(rt, frame.at(0u));
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_0884A5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool_property_b(rt, ctx, 0x088D4C60u, 0x088D4C50u); }
void func_0884A6DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool_property_b(rt, ctx, 0x088D4DACu, 0x088D4D9Cu); }

// func_089FB3A4(n): c = func_089F9BFC(n) (a vector of 12-byte elements: begin c[0], end c[1]); the range after the first n elements is erased by func_08C0EBC0(c, begin + 12 * n, end, sp+4) when n < size, else func_08C0E874(c, end, n - size, sp+4) grows it; the elements
// func_08BE5888([sp+4], [sp+8], sp) are destroyed and the block [sp+4] freed by func_08B35254 when set; then o = func_089F9E54(): func_08C0DD50(o, o[8]), o[0x10] = o[0xC] = o + 4, o[0x14] = o[8] = 0. v0 = o + 4.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): n below the current size (the erase path func_08C0EBC0, 0x089FB404-0x089FB410) and a non-null erased block (the func_08B35254 free, 0x089FB440) never occurred.
void func_089FB3A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t n = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = n;
    const std::uint32_t container = call_keep(rt, ctx, 0x089F9BFCu, {n});
    ctx.gpr[10] = container;
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    ctx.gpr[2] = 0xAAAAAAABu;
    const std::uint32_t end = word(rt, container + 4u), begin = word(rt, container);
    ctx.gpr[9] = end;
    ctx.gpr[8] = begin;
    ctx.gpr[7] = frame.at(4u);
    ctx.gpr[6] = end;
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;
    ctx.gpr[3] = size;
    ctx.gpr[5] = begin + n * 12u;
    ctx.gpr[4] = container;
    if (n < size) {
        (void)call_keep(rt, ctx, 0x08C0EBC0u, {container, begin + n * 12u, end, frame.at(4u)});
    } else {
        ctx.gpr[6] = n - size;
        ctx.gpr[5] = end;
        (void)call_keep(rt, ctx, 0x08C0E874u, {container, end, n - size, frame.at(4u)});
    }
    const std::uint32_t first = word(rt, frame.at(4u));
    ctx.gpr[4] = first;
    ctx.gpr[5] = word(rt, frame.at(8u));
    ctx.gpr[6] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08BE5888u, {first, word(rt, frame.at(8u)), frame.at(0u)});
    const std::uint32_t block = word(rt, frame.at(4u));
    ctx.gpr[2] = block;
    if (block != 0u) {
        ctx.gpr[4] = block;
        (void)call_keep(rt, ctx, 0x08B35254u, {block});
    }
    const std::uint32_t object = call_keep(rt, ctx, 0x089F9E54u, {});
    ctx.gpr[5] = word(rt, object + 8u);
    ctx.gpr[16] = object;
    ctx.gpr[4] = object;
    (void)call_keep(rt, ctx, 0x08C0DD50u, {object, word(rt, object + 8u)});
    ctx.gpr[2] = object + 4u;
    put(rt, object + 0x10u, object + 4u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0xCu, object + 4u);
    put(rt, object + 8u, 0u);
}


}  // namespace
}  // namespace hot_batch_88
}  // namespace gt::game

#define HOT88(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_88::name, gt::ReturnKind::kind)
#define HOT88N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_88::name, gt::ReturnKind::kind)
HOT88(0x08B1CA60u, func_08B1CA60, Word);
HOT88(0x08B2068Cu, func_08B2068C, Word);
// Not registered (no compared case changed memory): HOT88(0x088941A0u, func_088941A0, Word);
HOT88(0x088D5028u, func_088D5028, Word);
// Not registered (never reached by the routes (calls 0) in the fast gates): HOT88(0x088A1A3Cu, func_088A1A3C, Word);
// Not registered (no compared case changed memory): HOT88(0x088D7158u, func_088D7158, Word);
HOT88(0x088F8BACu, func_088F8BAC, Word);
HOT88(0x08972AB0u, func_08972AB0, Word);
// Not registered (every case reaches an import stub (not comparable: sceUtility)): HOT88(0x08AB9B04u, func_08AB9B04, Word);
HOT88(0x08BB9C24u, func_08BB9C24, Word);
HOT88(0x08BB9E4Cu, func_08BB9E4C, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT88(0x08BCF9E4u, func_08BCF9E4, Word);
HOT88(0x08B893E8u, func_08B893E8, Word);
HOT88(0x08B894E4u, func_08B894E4, Word);
HOT88(0x08B904D8u, func_08B904D8, Word);
HOT88(0x08AE9F98u, func_08AE9F98, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT88(0x0897AEE4u, func_0897AEE4, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT88(0x08A4AE9Cu, func_08A4AE9C, Word);
HOT88N(0x088710DCu, func_088710DC, Word);
HOT88(0x088213BCu, func_088213BC, Word);
HOT88(0x08828ABCu, func_08828ABC, Word);
// Not registered (no compared case changed memory): HOT88(0x08828C8Cu, func_08828C8C, Word);
// Not registered (no compared case changed memory): HOT88(0x088285ACu, func_088285AC, Word);
// Not registered (no compared case changed memory): HOT88(0x088286B8u, func_088286B8, Word);
// Not registered (no compared case changed memory): HOT88(0x088341ECu, func_088341EC, Word);
HOT88(0x088342F4u, func_088342F4, Word);
HOT88(0x0884A5CCu, func_0884A5CC, Word);
HOT88(0x0884A6DCu, func_0884A6DC, Word);
// Not registered (no compared case changed memory): HOT88(0x0883365Cu, func_0883365C, Word);
// Not registered (no compared case changed memory): HOT88(0x08845BA8u, func_08845BA8, Word);
// Not registered (no compared case changed memory): HOT88(0x0898BAB4u, func_0898BAB4, Word);
HOT88(0x089FB3A4u, func_089FB3A4, Word);
// Not registered (every case reaches an import stub (not comparable: sceIoRead)): HOT88(0x08A37510u, func_08A37510, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT88(0x08A8712Cu, func_08A8712C, Word);
