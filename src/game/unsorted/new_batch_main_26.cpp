// New batch (main-session batch 26): functions the extra seeds made emittable, written as structured C from `tools.disasm`.
// Draft only — not yet through the differential gate. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_26 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// s0-s7 are callee-saved: the original keeps values in them and restores the caller's on every exit.
struct SavedCallee {
    AllegrexContext &ctx;
    std::array<u32, 8> saved;
    explicit SavedCallee(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCallee() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedCallee(const SavedCallee &) = delete;
    SavedCallee &operator=(const SavedCallee &) = delete;
};

u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u16 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// 0x08A511E0 (a0 = object, a1 = a handle/name argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (or, when the value is null, the node erased and freed); a missing key
// gets a node built from the key and inserted at the lower bound, creating the tree header when the map is empty.

// 0x08876850 (a0 = owner object whose slot table sits at +0x82C, a1 = text): splits the text at its last ':' and '%', and
// when the head is the marker string at 0x08CA0010 builds the two label buffers and fills the current slot's entry with them.
// v0 = 1 on the filled path, 0 when the slot table is full, the entry is flagged, or the head is another string.
void func_08876850(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    SavedCallee saved(ctx);
    GuestFrame frame(ctx, 0x230u);
    const u32 state = self + 0x82Cu;
    const u32 index = word(rt, state);
    if (index == 5u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 object = word(rt, state + index * 8u + 4u);
    if ((half_at(rt, object + 0x26u) & 1u) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 head = frame.at(0x00u);
    const u32 tail = frame.at(0x20u);
    const u32 middle = frame.at(0x40u);
    put_byte(rt, middle, 0u);
    put_byte(rt, tail, 0u);
    put_byte(rt, head, 0u);
    u32 middle_len = 0u;
    u32 after_colon = 0u;
    u32 length = 0u;
    s32 colon = -1;
    s32 percent = -1;
    u32 start = 0u;
    std::int8_t c = static_cast<std::int8_t>(byte_at(rt, text));
    if (c != 0) {
        colon = -1;
        percent = -1;
        length = 0u;
        for (;;) {
            if (c == 0x3A) {
                colon = static_cast<s32>(length);
            } else if (c == 0x25) {
                percent = static_cast<s32>(length);
            }
            length += 1u;
            c = static_cast<std::int8_t>(byte_at(rt, text + length));
            if (c == 0) break;
        }
        if (colon >= 0) {
            call(rt, ctx, 0x08B79A88u, {head, text, static_cast<u32>(colon)});
            after_colon = static_cast<u32>(colon) + 1u;
            put_byte(rt, head + static_cast<u32>(colon), 0u);
            start = after_colon;
        }
        middle_len = length - start;
        if (percent >= 0) {
            const u32 tail_len = length - static_cast<u32>(percent) - 1u;
            call(rt, ctx, 0x08B79A88u, {tail, text + static_cast<u32>(percent) + 1u, tail_len});
            put_byte(rt, tail + tail_len, 0u);
            middle_len = static_cast<u32>(percent) - start;
        }
    }
    call(rt, ctx, 0x08B79A88u, {middle, text + after_colon, middle_len});
    put_byte(rt, middle + middle_len, 0u);
    u32 second = 0u;
    u32 label = text; // s2: the whole text, unless the head is the one 0x08CA0010 names
    if (call(rt, ctx, 0x08B35FD8u, {head, 0x08CA0010u}) == 0u) {
        const u32 first_buffer = frame.at(0x100u);
        call(rt, ctx, 0x08B37640u, {first_buffer, 0x08CA0018u, middle});
        label = first_buffer;
        if (call(rt, ctx, 0x0886AF64u, {word(rt, self)}) != 0u) {
            const u32 second_buffer = frame.at(0x180u);
            call(rt, ctx, 0x08B37640u, {second_buffer, 0x08CA002Cu, middle});
            second = second_buffer;
        }
    }
    const u32 slot_index = word(rt, state);
    const u32 entry = state + slot_index * 8u;
    const u32 first_target = word(rt, entry + 4u);  // the entry is read again after each call
    put(rt, first_target + 0x24u, word(rt, first_target + 0x24u) | 0x10000u);
    const u32 owner = word(rt, self);
    const u32 second_target = word(rt, entry + 4u);
    put(rt, second_target + 0x08u, call(rt, ctx, 0x0886B0A4u, {owner}));
    const u32 owner_again = word(rt, self);
    const u32 third_target = word(rt, entry + 4u);
    put(rt, third_target + 0x04u, call(rt, ctx, 0x0886B0C8u, {owner_again, 0u}));
    const u32 target = word(rt, entry + 4u);
    if (second != 0u) {
        put_byte(rt, target + 0x24u, 2u);
        const u32 second_len = call(rt, ctx, 0x08B35F60u, {second});
        call(rt, ctx, 0x08B945C4u, {target + 0x0Cu, second, second_len});
        const u32 label_len = call(rt, ctx, 0x08B35F60u, {label});
        call(rt, ctx, 0x08B945C4u, {target + 0x10u, label, label_len});
    } else {
        put_byte(rt, target + 0x24u, 1u);
        const u32 label_len = call(rt, ctx, 0x08B35F60u, {label});
        call(rt, ctx, 0x08B945C4u, {target + 0x0Cu, label, label_len});
    }
    put(rt, word(rt, entry + 4u) + 0x34u, word(rt, self + 4u));
    const u32 text_len = call(rt, ctx, 0x08B35F60u, {label});
    call(rt, ctx, 0x08B945C4u, {word(rt, entry + 4u) + 0x30u, label, text_len});
    const u32 slash = call(rt, ctx, 0x08B99550u, {word(rt, entry + 4u) + 0x30u, 0x2Fu, 0xFFFFFFFFu});
    if (slash != 0xFFFFFFFFu) call(rt, ctx, 0x08B99E48u, {word(rt, entry + 4u) + 0x30u, slash + 1u, 0u});
    call(rt, ctx, 0x08B9A258u, {entry + 4u});
    call(rt, ctx, 0x0886BC38u, {word(rt, self)});
    call(rt, ctx, 0x0886BC14u, {word(rt, self)});
    ctx.gpr[2] = 1u;
}

// 0x088C58F0 (a0 = object, a1 = a float output, a2 = a float output, a3 = a third float output, t0/t1/t2 = word outputs,
// the two words at the caller's stack top, $f12-$f15 = four floats): asks the object's virtual at +8 whether the point is
// inside, then resolves the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the
// point was hit, 0 otherwise.

// 0x08B7E014 (a0 = an errno word to set, a1 = text, a2 = an end pointer or null, a3 = base): the 64-bit text-to-number
// parser: it skips the class-8 (space) characters, takes a sign, resolves base 0 / 16 from a "0x" prefix, accumulates the
// digits the class table at 0x08C96BD9 accepts, and clamps on overflow (errno = 0x22, the extreme pair). v0:v1 = the value.

// 0x08C78E68 (a0 = a stream buffer object, a1 = a container the lookup index comes from): the buffer's underflow: looks the
// index up twice in the container, then either takes the object's virtual at +0x14 to grow, or sets the read area up through
// the virtuals at +0x18 / +0x10, or resets the area when no stream object is left. The element goes to +0x90.

// 0x0886473C (a0 = the owner object): the destruction of the sub-container at +0x4490 / +0x44A0: its parts are moved into a
// stack temporary, the recorded values at +0x44AC / +0x44B4 and the two holders at +0x44B0 / +0x44B8 take what the temporary
// carries, and the temporary is released.

// 0x08A79DD4 (a0 = map holder with its tree at +0x10, a1 = the value holder, a2 = the key, a3 = a pointer to the object the
// key maps to): an existing key copies the node's object into the holder — through the object's virtual at +0x60 when its
// +0x28 check answers, else by a plain holder assignment — and resets the holder to empty otherwise; a missing key inserts
// the value the object supplies at +0xCC / +0x60 once the holder is empty. Only an empty holder (word 0) reaches the insert.

// 0x08B518F4 (a0 = a command record: a format text at +0x20, lengths at +0x1C / +0x14, a kind at +0x18, a context at +0x10
// and the two callbacks at +4 / +8): tokenises the command text with the library's tokenizer (0x08B52238 / 0x08B51F38), which
// tracks the quotes and the '=' separator, builds the argument table out of the tokens on the stack, and hands the table to
// the callback the kind selects (1: the +4 callback with the table, 2: the +8 callback, 3: both). v0 = 0 for no kind.

// 0x0893D6A4 (a0 = a curve block with the piecewise breakpoints at +0x18..+0x34, a1 = a table index, f12 = x): maps x through
// the block's curve. The byte at 0x08CDE655 selects the plain piecewise form; otherwise the shape is eased through the curve
// at 0x08B49D7C and blended with the weights in the tables at 0x08CF2A28..0x08CF2A40 when the byte at 0x08CF2A48 is set.
// v0 = f0 = the mapped value.

// 0x08977B14 (a0 = an object with its mode at +0x178, a1 = a second object, a2 / a3 = the two float outputs): the steering
// factor: the two axle angles from 0x08977290 / 0x089771F1, the magnitude's cubed falloff against the weight at 0x08CDE764,
// the per-mode adjustment (0: a decay of the value at 0x08CF4078, 1: the maximum at 0x08CF4074 and the flag byte at
// 0x08CDE7B8, 2: dropped when the axes did not move, 3: kept unless bit 0x400), then the clamped, normalised pair.
void func_08977B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 out_a = ctx.gpr[6];
    const u32 out_b = ctx.gpr[7];
    SavedCallee saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const auto measure = [&](u32 target, u32 which) { return call_float(rt, ctx, target, {self, other, which}, {}); };
    const float previous_a = measure(0x08977290u, 2u);
    const float previous_b = measure(0x08977290u, 3u);
    const float axle_a = measure(0x089771F4u, 2u);
    const float axle_b = measure(0x089771F4u, 3u);
    const u32 flags = call(rt, ctx, 0x08977270u, {self, other});
    const float magnitude = std::sqrt(psp_mul(axle_a, axle_a) + psp_mul(axle_b, axle_b));
    const float weight = psp_mul(float_at(rt, 0x08CDE764u), 5.0f) / 640.0f;
    float factor = psp_mul(psp_mul(magnitude, psp_mul(magnitude, magnitude)), weight - 1.0f) + 1.0f;
    const float low = -0.2890625f;
    if (low < axle_a && axle_a < 0.2890625f && low < axle_b && axle_b < 0.2890625f) {
        const u32 mode = word(rt, self + 0x178u);
        const float moved_a = std::fabs(axle_a - previous_a);
        const float moved_b = std::fabs(axle_b - previous_b);
        if (mode == 0u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                put_float(rt, 0x08CF4078u, 1.0f);
            } else {
                put_float(rt, 0x08CF4078u, float_at(rt, 0x08CF4078u) - 0.1f);
            }
            const float decay = float_at(rt, 0x08CF4078u);
            if (decay < 0.0f) {
                put_float(rt, 0x08CF4078u, 0.0f);
                factor = psp_mul(factor, 0.0f);
            } else {
                factor = psp_mul(factor, decay);
            }
        } else if (mode == 1u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                const float top = float_at(rt, 0x08CF4074u);
                if (magnitude < top) {
                    put_byte(rt, 0x08CDE7B8u, 1u);
                } else if (top < magnitude) {
                    put_byte(rt, 0x08CDE7B8u, 0u);
                }
                put_float(rt, 0x08CF4074u, magnitude);
            }
            if (byte_at(rt, 0x08CDE7B8u) != 0u) factor = 0.0f;
        } else if (mode == 2u) {
            if (moved_a < 0.015625f && moved_b < 0.015625f) factor = 0.0f;
        } else if (mode == 3u) {
            if ((flags & 0x400u) == 0u) factor = 0.0f;
        }
    }
    if (factor < 0.0f) factor = 0.0f;
    if (weight < factor) factor = weight;
    float x = axle_a;
    float y = axle_b;
    if (0.0f < magnitude) {
        y = axle_b / magnitude;
        x = axle_a / magnitude;
    }
    put_float(rt, out_a, psp_mul(x, factor));
    put_float(rt, out_b, psp_mul(y, factor));
}

} // namespace
} // namespace new_batch_main_26
} // namespace gt::game

#define NEW26(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_26::name, gt::ReturnKind::kind)
NEW26(0x08876850u, func_08876850, Word);
NEW26(0x08977B14u, func_08977B14, Void);
