// The vocabulary of functions with real parameters (GT_FUNCTION, host/direct_call.hpp): that of the structured rewrites, with `game`
// where they pass the runtime, and calls whose target is an address held by the guest.
#pragma once

#include "direct_call.hpp"
#include "gt/game/structured.hpp"
#include "gt/locals.hpp"

namespace gt::game::structured {

// The FPU's conversions to a whole number: the nearest, towards zero, up, down. What does not fit gives the nearest end.
inline u32 whole_number(double value) {
    if (value <= -2147483648.0) return 0x80000000u;
    if (value < 2147483647.0) return static_cast<u32>(static_cast<s32>(value));
    return 0x7FFFFFFFu;  // and what is not a number
}
inline u32 nearest_word(float value) { return whole_number(std::floor(static_cast<double>(value) + 0.5)); }
inline u32 truncated_word(float value) { return whole_number(value); }
inline u32 ceiling_word(float value) { return whole_number(std::ceil(static_cast<double>(value))); }
inline u32 floor_word(float value) { return whole_number(std::floor(static_cast<double>(value))); }

inline u64 pair(u32 low, u32 high) { return static_cast<u64>(high) << 32 | low; }

// Calls the function at an address: a pointer read from guest memory, or a library of the console.
// The arguments stay in their registers, where a later callee finds the ones that nobody sets for it, and so does the result.
inline GuestResult call_address(Game &game, u32 function, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    unsigned place = 4u;
    for (const u32 value : arguments) {
        if (place <= 11u) game.ctx.gpr[place++] = value;
    }
    unsigned real = 12u;
    for (const float value : floats) {
        if (real <= 19u) game.ctx.fpr[real++] = value;
    }
    const GuestResult result = call_guest(game.rt, game.ctx, function, arguments, floats);
    leave_result(game, result);
    return result;
}
// Calls through a pointer. The original loads it into v0, which an empty callee gives back as its result.
inline GuestResult call_pointer(Game &game, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    game.ctx.gpr[2] = target;
    return call_address(game, target, arguments, floats);
}
// What v0 holds at the next call through a pointer, when it is not the pointer: the result of an empty callee.
inline void low_word_before(Game &game, u32 value) { game.ctx.gpr[2] = value; }
// What v1 holds at the next call through a pointer: a method that returns one word leaves it there, as the high word of its result.
inline void high_word_before(Game &game, u32 value) { game.ctx.gpr[3] = value; }
// What f0 holds at the next call through a pointer: the float result of an empty callee.
inline void float_before(Game &game, float value) { game.ctx.fpr[0] = value; }
// Calls through a table of functions at the start of `object`. The table itself stays in v1, as in the original.
inline GuestResult call_virtual(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    const u32 table = word(game, object);
    high_word_before(game, table);
    return call_pointer(game, word(game, table + slot), arguments, floats);
}

// The same call as many methods are reached, with the table in v0 and the function in v1: an empty method gives back the table.
inline GuestResult call_table(Game &game, u32 table, u32 slot, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    const u32 method = word(game, table + slot);
    low_word_before(game, table);
    high_word_before(game, method);
    return call_address(game, method, arguments, floats);
}
inline GuestResult call_slot(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    return call_table(game, word(game, object), slot, arguments, floats);
}

// ---- What a few functions see of the console's registers besides their parameters.
template <typename AnyFrame>
inline Saved::Saved(Game &game, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots) : Saved(game.rt, game.ctx, frame, slots) {}
template <typename AnyFrame>
inline SavedAndReloaded::SavedAndReloaded(Game &game, const AnyFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
    : SavedAndReloaded(game.rt, game.ctx, frame, slots) {}
inline VisibleRegisters::VisibleRegisters(Game &game) : VisibleRegisters(game.ctx) {}
// The float registers f20... of the caller in the frame slots where the original's prologue stores them: `count` of them from `offset` on.
template <typename AnyFrame>
inline void save_floats(Game &game, const AnyFrame &frame, u32 offset, unsigned count) {
    for (unsigned n = 0u; n < count; ++n) put_float(game, frame.at(offset + 4u * n), game.ctx.fpr[20u + n]);
}
// The same, and the end of the scope reads them back, as the original's epilogue does: a callee that is handed a wild pointer can write over them.
class SavedFloats {
  public:
    template <typename AnyFrame>
    SavedFloats(Game &game, const AnyFrame &frame, u32 offset, unsigned count) : game_(game), slots_(frame.at(offset)), count_(count) {
        save_floats(game, frame, offset, count);
    }
    ~SavedFloats() {
        for (unsigned n = 0u; n < count_; ++n) game_.ctx.fpr[20u + n] = float_at(game_, slots_ + 4u * n);
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

  private:
    Game &game_;
    u32 slots_;
    unsigned count_;
};
// The integer argument with this number (0: the first, at most 7) of a function that takes more than it names (`...`), or that passes on
// one its own caller never set. Read it before the first call: a call leaves its own arguments there.
inline u32 later_argument(Game &game, unsigned number) { return game.ctx.gpr[4u + number]; }
// What v0 holds at the start of a function that gives it back untouched, or after a call that returns nothing.
inline u32 low_word_left(Game &game) { return game.ctx.gpr[2]; }
// The control block of the running thread (k0).
inline u32 thread_block(Game &game) { return game.ctx.gpr[26]; }
// A frame of `bytes` with room below it that is only measured while the function runs (`alloca`): alloca_bytes(n, add, align_bits).
class VariableFrame : public GuestVarFrame {
  public:
    VariableFrame(Game &game, u32 bytes) : GuestVarFrame(game.ctx, bytes) {}
};

// ---- Counters changed with `ll` / `sc`.
inline void count_up(Game &game, u32 counter) { put(game, counter, word(game, counter) + 1u); }
// True when this was the last use (the count was 1).
inline bool count_down(Game &game, u32 counter) {
    const u32 before = word(game, counter);
    put(game, counter, before - 1u);
    return before == 1u;
}
// The control block of a shared pointer: uses at +4, weak uses at +8, virtual functions +8 (dispose) and +0xC (destroy).
// A null block is left alone.
inline void retain_block(Game &game, u32 block) {
    if (block != 0u) count_up(game, block + 4u);
}
inline void release_block(Game &game, u32 block) {
    if (block == 0u || !count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block});
    if (count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

} // namespace gt::game::structured
