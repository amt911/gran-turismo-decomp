// Decompiled functions with real parameters (docs/superpowers/specs/2026-12-23-direct-calls-design.md).
//
//     // include/gt/functions/*.hpp, written by tools.signature_header from config/signatures.tsv
//     GT_DECLARE(0x08900200u, factorial, Word, (Game &game, u32 a0), (game, a0))
//
//     // src/
//     GT_FUNCTION(0x08900200u, factorial, Word, (Game &game, u32 n)) { return n < 2u ? 1u : n * factorial(game, n - 1u); }
//
// `factorial(game, 5u)` is a plain C++ call when the function may be called directly, and a call through the dispatcher
// (gt::call_guest) otherwise. The choice is one flag per function, off until the installer of `--decomp on` sets it: the
// differential gate never does, so its cases, GT_DECOMP_ONLY and sabotage see every call as before, and a function that a mod
// hooks goes back to the dispatcher, where the hook is.
#pragma once

#include "decomp_registry.hpp"
#include "gt/vector.hpp"
#include "guest_call.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <tuple>
#include <type_traits>
#include <utility>

namespace gt {

template <typename T>
struct Ptr;  // gt/memory.hpp

// What a decompiled function with real parameters gets of the console: the runtime (guest memory) and the registers of the running
// thread, of which it uses the stack pointer, the vector unit and, to pass on what it does not name, the argument registers.
struct Game {
    psprecomp::Runtime &rt;
    psprecomp::AllegrexContext &ctx;
    operator psprecomp::Runtime &() const { return rt; }  // the memory helpers take the runtime
};

// Room on the guest stack for as long as it lives, as GuestFrame.
class Frame : public GuestFrame {
public:
    Frame(Game &game, std::uint32_t bytes) : Frame(game, bytes, game.ctx.gpr[29]) {}
    // Gives the stack back before the body ends, as the original does before the jump of a tail call: the last calls run on it.
    void close() { ctx_.gpr[29] = entry_sp_; }

private:
    Frame(Game &game, std::uint32_t bytes, std::uint32_t entry_sp) : GuestFrame(game.ctx, bytes), ctx_(game.ctx), entry_sp_(entry_sp) {}
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t entry_sp_;
};

// gt::call_guest for argument lists built at run time (host/guest_call.cpp).
GuestResult call_guest_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                            std::span<const std::uint32_t> arguments, std::span<const float> float_arguments);

template <typename T>
inline constexpr bool kInteger = std::is_same_v<T, std::uint32_t> || std::is_same_v<T, std::int32_t>;
template <typename T>
inline constexpr bool kInteger<Ptr<T>> = true;  // an address of an object (gt/memory.hpp)

// A parameter may also be a vector or a matrix. The original's came in the vector unit's registers from C000 on, in order: one column for a vector, four for a
// matrix. They are written there only for a function that is called through the dispatcher.
template <typename T>
inline constexpr bool kVector = std::is_same_v<T, math::Vector>;
template <typename T>
inline constexpr bool kMatrix = std::is_same_v<T, math::Matrix>;
template <typename T>
inline constexpr bool kAsItIs = std::is_integral_v<T> || std::is_same_v<T, float> || kVector<T> || kMatrix<T>;  // no address of an object

inline void set_vector_register(psprecomp::AllegrexContext &ctx, unsigned column, const math::Vector &v) {
    float *const at = &ctx.vfpu[4u * column];
    at[0] = v.x, at[1] = v.y, at[2] = v.z, at[3] = v.w;
}
inline math::Vector vector_register(const psprecomp::AllegrexContext &ctx, unsigned column) {
    const float *const at = &ctx.vfpu[4u * column];
    return {at[0], at[1], at[2], at[3]};
}

// What goes in the register: calls that pass pointers use the same code as those that pass plain addresses.
template <typename T>
constexpr auto in_register(T value) {
    if constexpr (kInteger<T> && !std::is_integral_v<T>) return value.address;
    else return value;
}

template <ReturnKind Kind>
using Result = std::conditional_t<Kind == ReturnKind::Void, void,
               std::conditional_t<Kind == ReturnKind::Word, std::uint32_t,
               std::conditional_t<Kind == ReturnKind::DoubleWord, std::uint64_t, float>>>;

// Lets the converted function at `address` be called directly (`--decomp on` installed it), or keeps its calls going through the
// dispatcher while something else is registered at the address (a mod's hook, a probe). In any order; an address that no
// GT_FUNCTION defines is ignored.
void allow_direct_calls(std::uint32_t address);
void hold_direct_calls(std::uint32_t address, bool hold);

struct DirectRegistrar {
    DirectRegistrar(std::uint32_t address, bool *flag);
};

// What the dispatcher does after a call: time advances, and when the scheduler gives the processor to another thread this one
// waits here (host/platform/scheduler.hpp). Without it the threads of the game would switch at other points than in the original.
void after_direct_call(Game &game);

// The arguments also go in their registers, as at the original's call: a function may pass on some that its body does not name (to a
// method behind a pointer, of which nobody knows how many it takes).
template <typename... Arguments>
    requires(!kAsItIs<Arguments> || ...)
[[gnu::always_inline]] inline void before_direct_call(Game &game, Arguments... arguments);
template <typename... Arguments>
inline void before_direct_call(Game &game, Arguments... arguments) {
    if (game.rt.stopped()) throw GuestStopped{};  // as call_guest
    [[maybe_unused]] unsigned integer = 4u, floating = 12u;
    [[maybe_unused]] const auto set = [&](auto value) {
        if constexpr (std::is_same_v<decltype(value), float>) {
            if (floating <= 19u) game.ctx.fpr[floating++] = value;
        } else if constexpr (std::is_integral_v<decltype(value)>) {
            if (integer <= 11u) game.ctx.gpr[integer++] = static_cast<std::uint32_t>(value);
        }
    };
    (set(arguments), ...);
}

template <typename... Arguments>
    requires(!kAsItIs<Arguments> || ...)
inline void before_direct_call(Game &game, Arguments... arguments) {
    before_direct_call(game, in_register(arguments)...);
}

// What a call returned stays in the registers as well, as on the console: a function whose original ends with a jump to another one
// (a method behind a pointer, most of the time) hands on whatever that one returned, also when it is declared without a result.
inline void leave_result(Game &game, const GuestResult &result) {
    game.ctx.gpr[2] = result.v0;
    game.ctx.gpr[3] = result.v1;
    game.ctx.fpr[0] = result.f0;
}
inline void leave_result(Game &game, std::uint32_t result) { game.ctx.gpr[2] = result; }
inline void leave_result(Game &game, std::uint64_t result) {
    game.ctx.gpr[2] = static_cast<std::uint32_t>(result);
    game.ctx.gpr[3] = static_cast<std::uint32_t>(result >> 32);
}
inline void leave_result(Game &game, float result) { game.ctx.fpr[0] = result; }

// The call through the dispatcher: integers in a0-a3, t0-t3 and floats in f12-f19, numbered apart (EABI).
template <ReturnKind Kind>
struct Through {
    std::uint32_t address;

    template <typename... Arguments>
        requires(!kAsItIs<Arguments> || ...)
    [[gnu::always_inline]] Result<Kind> operator()(Game &game, Arguments... arguments) const {
        return (*this)(game, in_register(arguments)...);
    }
    template <typename... Arguments>
    Result<Kind> operator()(Game &game, Arguments... arguments) const {
        std::uint32_t integers[sizeof...(Arguments) + 1u];
        float floats[sizeof...(Arguments) + 1u];
        std::size_t integer_count = 0u, float_count = 0u;
        [[maybe_unused]] unsigned column = 0u;
        const auto pass = [&](auto value) {
            if constexpr (std::is_same_v<decltype(value), float>) {
                floats[float_count++] = value;
            } else if constexpr (kVector<decltype(value)>) {
                set_vector_register(game.ctx, column++, value);
            } else if constexpr (kMatrix<decltype(value)>) {
                for (const math::Vector &one : value.column) set_vector_register(game.ctx, column++, one);
            } else {
                static_assert(kInteger<decltype(value)>, "a parameter is a u32, an s32, a Ptr, a float, a Vector or a Matrix");
                integers[integer_count++] = static_cast<std::uint32_t>(value);
            }
        };
        (pass(arguments), ...);
        const GuestResult result = call_guest_with(game.rt, game.ctx, address, {integers, integer_count}, {floats, float_count});
        leave_result(game, result);
        if constexpr (Kind == ReturnKind::Word) return result.v0;
        if constexpr (Kind == ReturnKind::DoubleWord) return static_cast<std::uint64_t>(result.v1) << 32 | result.v0;
        if constexpr (Kind == ReturnKind::Float) return result.f0;
    }
};

// ---- The functions of the console: `platform::close(game, file)` (include/gt/platform/) calls the host's answer, `host::close(file)`, when calls may be
// direct. Otherwise it goes through the dispatcher to the program's import: in the gate, whose cases have answers of their own, and while something else
// is registered at any of the imports (a mod's hook, a probe). One flag for all of them.
inline bool system_calls_direct = false;
void allow_direct_system_calls(std::uint32_t first, std::uint32_t last);  // the first and the last import of the program

// Hears of each direct call before its answer, by the address of its import; the runtime's own observer hears of the others.
using SystemCallObserver = void (*)(std::uint32_t import);
void watch_system_calls(SystemCallObserver observer);
void note_system_call(std::uint32_t import);

template <typename Returned, typename... Parameters>
inline Returned system_call(Game &game, std::uint32_t import, Returned (*answer)(Parameters...), std::type_identity_t<Parameters>... arguments) {
    if (game.rt.stopped()) throw GuestStopped{};  // as call_guest
    // What the original leaves in the registers. A number of 64 bits starts in an even one, with nothing in the one before.
    [[maybe_unused]] unsigned place = 4u;
    [[maybe_unused]] const auto set = [&](auto value) {
        if constexpr (sizeof(value) == 8u) {
            if (place % 2u != 0u) game.ctx.gpr[place++] = 0u;
            game.ctx.gpr[place++] = static_cast<std::uint32_t>(value);
            game.ctx.gpr[place++] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(value) >> 32);
        } else {
            game.ctx.gpr[place++] = static_cast<std::uint32_t>(value);
        }
    };
    (set(arguments), ...);
    note_system_call(import);
    if constexpr (std::is_void_v<Returned>) {
        answer(arguments...);
        after_direct_call(game);
    } else {
        const Returned result = answer(arguments...);
        after_direct_call(game);
        leave_result(game, static_cast<std::conditional_t<sizeof(Returned) == 8u, std::uint64_t, std::uint32_t>>(result));
        return result;
    }
}

// The other way round, for callers that are not converted (recompiled code, tables, threads): reads the parameters from the
// registers, calls the function and stores its result.
template <typename Returned, typename... Parameters>
void enter(Returned (*function)(Game &, Parameters...), psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    [[maybe_unused]] unsigned integer = 4u, floating = 12u, column = 0u;
    [[maybe_unused]] const auto read = [&]<typename T>(std::type_identity<T>) -> T {
        static_assert(kInteger<T> || (kAsItIs<T> && !std::is_integral_v<T>), "a parameter is a u32, an s32, a Ptr, a float, a Vector or a Matrix");
        if constexpr (std::is_same_v<T, float>) return ctx.fpr[floating++];
        else if constexpr (kVector<T>) return vector_register(ctx, column++);
        else if constexpr (kMatrix<T>) {
            T matrix;
            for (math::Vector &one : matrix.column) one = vector_register(ctx, column++);
            return matrix;
        }
        else return static_cast<T>(ctx.gpr[integer++]);
    };
    Game game{rt, ctx};
    std::tuple<Game &, Parameters...> arguments{game, read(std::type_identity<Parameters>{})...};  // braces: read left to right
    if constexpr (std::is_void_v<Returned>) {
        std::apply(function, arguments);
    } else {
        const Returned result = std::apply(function, arguments);
        leave_result(game, result);
    }
}

// A function with plain addresses where it takes pointers to objects, for the tables and helpers that hold functions of several classes.
template <auto Function>
struct WithWords;
template <typename Returned, typename... Parameters, Returned (*Function)(Game &, Parameters...)>
struct WithWords<Function> {
    static Returned call(Game &game, decltype(in_register(std::declval<Parameters>()))... arguments) { return Function(game, arguments...); }
};
template <auto Function>
inline constexpr auto with_words = &WithWords<Function>::call;

} // namespace gt

// A converted function: its body lives in src/ (GT_FUNCTION). `parameters` starts with `Game &game`, `arguments` with `game`.
#define GT_DECLARE(address, name, kind, parameters, arguments)                     \
    inline constexpr std::uint32_t name##_address = (address);                     \
    extern bool name##_direct;                                                     \
    ::gt::Result<::gt::ReturnKind::kind> name##_body parameters;                   \
    inline ::gt::Result<::gt::ReturnKind::kind> name parameters {                  \
        if (name##_direct) [[likely]] {                                            \
            ::gt::before_direct_call arguments;                                    \
            GT_DIRECT_##kind(name##_body arguments)                                \
        }                                                                          \
        return ::gt::Through<::gt::ReturnKind::kind>{address} arguments;           \
    }
// One that takes more integers after its parameters (`...`), as many as each caller passes. The body has the named ones; the others are in
// their registers, a direct call too (gt::game::structured::later_argument).
#define GT_DECLARE_VARIADIC(address, name, kind, parameters, arguments, named_parameters, named_arguments) \
    inline constexpr std::uint32_t name##_address = (address);                     \
    extern bool name##_direct;                                                     \
    ::gt::Result<::gt::ReturnKind::kind> name##_body named_parameters;             \
    inline ::gt::Result<::gt::ReturnKind::kind> name parameters {                  \
        if (name##_direct) [[likely]] {                                            \
            ::gt::before_direct_call arguments;                                    \
            GT_DIRECT_##kind(name##_body named_arguments)                          \
        }                                                                          \
        return ::gt::Through<::gt::ReturnKind::kind>{address} arguments;           \
    }
#define GT_DIRECT_Void(call) call; ::gt::after_direct_call(game); return;
#define GT_DIRECT_Word(call) const auto direct_result = call; ::gt::after_direct_call(game); ::gt::leave_result(game, direct_result); return direct_result;
#define GT_DIRECT_DoubleWord(call) GT_DIRECT_Word(call)
#define GT_DIRECT_Float(call) GT_DIRECT_Word(call)

// One that is still recompiled or in the old form: always through the dispatcher.
#define GT_DECLARE_GUEST(address, name, kind, parameters, arguments)               \
    inline constexpr std::uint32_t name##_address = (address);                     \
    inline ::gt::Result<::gt::ReturnKind::kind> name parameters { return ::gt::Through<::gt::ReturnKind::kind>{address} arguments; }

// The definition, in the namespace of its declaration and followed by the body in braces. Parameters other than the declared ones
// do not link, another result does not compile.
#define GT_FUNCTION(address, name, kind, parameters)                                                              \
    static_assert(name##_address == (address), "the address of " #name " is not the declared one");               \
    bool name##_direct = false;                                                                                   \
    static const ::gt::DirectRegistrar name##_direct_registrar{(address), &name##_direct};                        \
    static void name##_entry(::psprecomp::Runtime &rt, ::psprecomp::AllegrexContext &ctx) { ::gt::enter(&name##_body, rt, ctx); } \
    static const ::gt::DecompRegistrar name##_registrar{(address), #name, &name##_entry, ::gt::ReturnKind::kind}; \
    ::gt::Result<::gt::ReturnKind::kind> name##_body parameters
