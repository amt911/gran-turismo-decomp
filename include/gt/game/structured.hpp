// The vocabulary of the structured rewrites (src/game/unsorted/st_*.cpp): guest memory access by width, calls that leave the
// result registers as the original does, the reference counts of the shared pointers, and the arguments and results of a
// guest function. With it a body reads as C: `ctx.gpr` appears only in here.
#pragma once

#include "decomp_registry.hpp"
#include "gt/fpu.hpp"
#include "gt/game/guest_symbols.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt {
struct Game;  // host/direct_call.hpp
}

namespace gt::game::structured {

using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s8 = std::int8_t;
using s16 = std::int16_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

// ---- Memory: u32 word / put and float_at / put_float, then the narrower widths (the loads extend as their type says).
using hot::float_at;
using hot::put;
using hot::put_float;
using hot::word;
inline u32 u8_at(Runtime &rt, u32 address) { return gt::detail::by_address(rt).load8(address); }
inline s32 s8_at(Runtime &rt, u32 address) { return static_cast<s8>(gt::detail::by_address(rt).load8(address)); }
inline u32 u16_at(Runtime &rt, u32 address) { return gt::detail::by_address(rt).load16(address); }
inline s32 s16_at(Runtime &rt, u32 address) { return static_cast<s16>(gt::detail::by_address(rt).load16(address)); }
inline s32 s32_at(Runtime &rt, u32 address) { return static_cast<s32>(word(rt, address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { gt::detail::by_address(rt).store8(address, static_cast<u8>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { gt::detail::by_address(rt).store16(address, static_cast<u16>(value)); }
// A word at any address (`lwl` / `lwr`, `swl` / `swr`).
inline u32 unaligned_word(Runtime &rt, u32 address) {
    return u8_at(rt, address) | u8_at(rt, address + 1u) << 8 | u8_at(rt, address + 2u) << 16 | u8_at(rt, address + 3u) << 24;
}
inline void put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0u; i < 4u; ++i) put8(rt, address + i, value >> (8u * i));
}

// ---- The arguments and results of the function itself. Argument n: a0-a3 are 0-3, t0-t3 are 4-7; float argument n is
// f12 + n.
inline u32 argument(const AllegrexContext &ctx, unsigned n) { return ctx.gpr[4u + n]; }
inline float float_argument(const AllegrexContext &ctx, unsigned n) { return ctx.fpr[12u + n]; }
inline void give(AllegrexContext &ctx, u32 value) { ctx.gpr[2] = value; }  // v0
inline void give_pair(AllegrexContext &ctx, u32 low, u32 high) {           // v0, v1
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
inline void give_float(AllegrexContext &ctx, float value) { ctx.fpr[0] = value; }  // f0

// The jump to another function in place of a return; this form also passes float arguments (f12 on).
using gt::tail_call;
inline void tail_call(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    unsigned number = 12u;
    for (const float value : floats) ctx.fpr[number++] = value;
    gt::tail_call(ctx, address, arguments);
}
inline u32 given(const AllegrexContext &ctx) { return ctx.gpr[2]; }                // v0 as it stands
inline u32 given_high(const AllegrexContext &ctx) { return ctx.gpr[3]; }           // v1: the high word after a call that returns 64 bits

// ---- Calls. v0, v1 and f0 stay in the context as the callee leaves them, so a function that ends with a call returns
// what that call returned without another line.
inline GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 function, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 value : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = value;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, function, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 call(Runtime &rt, AllegrexContext &ctx, u32 function, std::initializer_list<u32> arguments = {},
                std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, function, arguments, floats).v0;
}
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 function, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, function, arguments, floats).f0;
}
// A 64-bit result (v1:v0).
inline u64 call_wide(Runtime &rt, AllegrexContext &ctx, u32 function, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_full(rt, ctx, function, arguments);
    return static_cast<u64>(result.v1) << 32 | result.v0;
}
// A call through a function pointer: v0 holds the target when the callee starts, which an empty callee gives back.
inline u32 call_pointer(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments, floats);
}
// `object->vtable[slot / 4](arguments...)` with the table at +0 of the object (v1 holds the table). The object is not
// passed by itself: name it among the arguments.
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats = {}) {
    ctx.gpr[3] = word(rt, object);
    return call_pointer(rt, ctx, word(rt, ctx.gpr[3] + slot), arguments, floats);
}

// ---- Counters changed with `ll` / `sc` (v0 is 1 afterwards, the success of the `sc`).
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 counter) {
    put(rt, counter, word(rt, counter) + 1u);
    ctx.gpr[2] = 1u;
}
// True when this was the last use (the count was 1).
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 counter) {
    const u32 before = word(rt, counter);
    put(rt, counter, before - 1u);
    ctx.gpr[2] = 1u;
    return before == 1u;
}
// The control block of a shared pointer: uses at +4, weak uses at +8, virtual functions +8 (dispose) and +0xC (destroy).
// A null block is left alone.
inline void retain_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block != 0u) count_up(rt, ctx, block + 4u);
}
inline void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
    call_virtual(rt, ctx, block, 8u, {block});
    if (count_down(rt, ctx, block + 8u)) call_virtual(rt, ctx, block, 0xCu, {block});
}

// ---- Arithmetic the compiler open-coded.
inline constexpr s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline constexpr u32 bits_of(float value) { return std::bit_cast<u32>(value); }
inline constexpr float float_of(u32 bits) { return std::bit_cast<float>(bits); }
inline u32 high_product(u32 a, u32 b) { return static_cast<u32>((static_cast<u64>(a) * b) >> 32); }
inline s32 high_product_signed(s32 a, s32 b) { return static_cast<s32>((static_cast<s64>(a) * b) >> 32); }
// `div` with the answers of the Allegrex for a zero divisor and for INT_MIN / -1.
inline s32 quotient(s32 a, s32 b) {
    if (b == 0) return a >= 0 ? -1 : 1;
    return b == -1 ? static_cast<s32>(0u - static_cast<u32>(a)) : a / b;
}
inline s32 remainder(s32 a, s32 b) { return b == 0 ? a : b == -1 ? 0 : a % b; }
// `ext` (`size` bits of the value from `position` on) and `ins` (those bits replaced by the low bits of `source`).
inline constexpr u32 bit_field(u32 value, unsigned position, unsigned size) {
    return (value >> position) & (size >= 32u ? 0xFFFFFFFFu : (1u << size) - 1u);
}
inline constexpr u32 with_bit_field(u32 value, u32 source, unsigned position, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : (1u << size) - 1u) << position;
    return (value & ~mask) | ((source << position) & mask);
}
// The s-registers and ra in the frame slots where the original's prologue stores them. The bodies here keep no value in them, but
// when a callee throws, the exception unwinder reads the caller's registers back from these slots.
class Saved {
public:
    template <typename AnyFrame>  // the emulated stack's, or this program's (gt/locals.hpp)
    Saved(Runtime &rt, AllegrexContext &ctx, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots) {
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    template <typename AnyFrame>
    inline Saved(Game &game, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots);  // typed.hpp
};
// As Saved, and the end of the scope reads the registers back from their slots, as the original's epilogue does: a callee that
// is handed a wild pointer can write over them. 32 + n is the floating register n.
class SavedAndReloaded {
  public:
    template <typename AnyFrame>
    SavedAndReloaded(Runtime &rt, AllegrexContext &ctx, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : rt_(rt), ctx_(ctx) {
        for (const auto &[reg, offset] : slots) {
            put(rt, frame.at(offset), reg < 32u ? ctx.gpr[reg] : std::bit_cast<u32>(ctx.fpr[reg - 32u]));
            slots_[count_++] = {reg, frame.at(offset)};
        }
    }
    template <typename AnyFrame>
    inline SavedAndReloaded(Game &game, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots);  // typed.hpp
    ~SavedAndReloaded() {
        for (unsigned n = 0u; n < count_; ++n) {
            const auto [reg, slot] = slots_[n];
            if (reg < 32u) ctx_.gpr[reg] = word(rt_, slot);
            else ctx_.fpr[reg - 32u] = std::bit_cast<float>(word(rt_, slot));
        }
    }
    SavedAndReloaded(const SavedAndReloaded &) = delete;
    SavedAndReloaded &operator=(const SavedAndReloaded &) = delete;

  private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    std::pair<unsigned, u32> slots_[12];
    unsigned count_ = 0u;
};
// The s-registers of the original where a callee can see them: a few callees keep their caller's s0-s8 in a frame that is read
// later. set(n, value) puts in sN (8: s8) what the original holds there; the end of the scope gives every one its value back.
class VisibleRegisters {
  public:
    explicit VisibleRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned n = 0u; n < 9u; ++n) callers_[n] = ctx.gpr[number(n)];
    }
    inline explicit VisibleRegisters(Game &game);  // typed.hpp
    ~VisibleRegisters() {
        if (left_by_throw_) return;
        for (unsigned n = 0u; n < 9u; ++n) ctx_.gpr[number(n)] = callers_[n];
    }
    VisibleRegisters(const VisibleRegisters &) = delete;
    VisibleRegisters &operator=(const VisibleRegisters &) = delete;
    void set(unsigned n, u32 value) { ctx_.gpr[number(n)] = value; }
    void leave_to_throw() { left_by_throw_ = !exceptions_in_cpp; }  // the original's unwinder starts from them

  private:
    static unsigned number(unsigned n) { return n < 8u ? 16u + n : 30u; }
    AllegrexContext &ctx_;
    u32 callers_[9];
    bool left_by_throw_ = false;
};

// The FPU multiply: infinity times zero is the PSP's NaN.
using hot::psp_mul;

} // namespace gt::game::structured
