// Verification replacement for host/direct_call.hpp: a call of a function with real parameters is always a call through the
// oracle, with the argument registers of the real gt::Through, and the function under proof is entered as the dispatcher does.
#pragma once
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game_memory.hpp"
#include <cstdint>
#include <type_traits>

namespace gt {

template <typename T>
struct Ptr;  // gt/memory.hpp

struct Game {
    psprecomp::Runtime &rt;
    psprecomp::AllegrexContext &ctx;
    operator psprecomp::Runtime &() const { return rt; }
};

class Frame : public GuestFrame {
public:
    Frame(Game &game, std::uint32_t bytes) : Frame(game, bytes, game.ctx.gpr[29]) {}
    void close() { own_ctx_.gpr[29] = entry_sp_; }

private:
    Frame(Game &game, std::uint32_t bytes, std::uint32_t entry_sp) : GuestFrame(game.ctx, bytes), own_ctx_(game.ctx), entry_sp_(entry_sp) {}
    psprecomp::AllegrexContext &own_ctx_;
    std::uint32_t entry_sp_;
};

template <typename T>
inline constexpr bool kInteger = std::is_same_v<T, std::uint32_t> || std::is_same_v<T, std::int32_t>;
template <typename T>
inline constexpr bool kInteger<Ptr<T>> = true;

template <ReturnKind Kind>
using Result = std::conditional_t<Kind == ReturnKind::Void, void,
               std::conditional_t<Kind == ReturnKind::Word, std::uint32_t,
               std::conditional_t<Kind == ReturnKind::DoubleWord, std::uint64_t, float>>>;

struct PassedArguments {
    psprecomp::AllegrexContext &ctx;
    unsigned integers = 0u, floats = 0u;
    void pass(std::uint32_t value) { ctx.gpr[4u + integers++] = value; }
    void pass(std::int32_t value) { ctx.gpr[4u + integers++] = static_cast<std::uint32_t>(value); }
    void pass(float value) { ctx.fpr[12u + floats++] = value; }
};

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

template <ReturnKind Kind>
struct Through {
    std::uint32_t address;

    template <typename... Arguments>
    Result<Kind> operator()(Game &game, Arguments... arguments) const {
        psprecomp::AllegrexContext ctx = game.ctx;
        PassedArguments passed{ctx};
        (passed.pass(arguments), ...);
        equiv_explicit_args = (1u << passed.integers) - 1u | 0x80000000u;  // and no other: the callee reads what it declares
        equiv_explicit_fargs = (1u << passed.floats) - 1u;
        const GuestResult result = equiv_decomp_call(game.rt, ctx, address);
        equiv_explicit_args = 0u;
        equiv_explicit_fargs = 0u;
        game.ctx.vfpu = ctx.vfpu;
        game.ctx.vfpu_ctrl = ctx.vfpu_ctrl;
        leave_result(game, result);
        if constexpr (Kind == ReturnKind::Word) return result.v0;
        if constexpr (Kind == ReturnKind::DoubleWord) return static_cast<std::uint64_t>(result.v1) << 32 | result.v0;
        if constexpr (Kind == ReturnKind::Float) return result.f0;
    }
};

struct ReadParameters {
    const psprecomp::AllegrexContext &ctx;
    unsigned integers = 0u, floats = 0u;
    template <typename T>
    T read() {
        static_assert(kInteger<T> || std::is_same_v<T, float>, "a parameter is a u32, an s32, a Ptr or a float");
        if constexpr (std::is_same_v<T, float>) return ctx.fpr[12u + floats++];
        else return static_cast<T>(ctx.gpr[4u + integers++]);
    }
};

template <typename Returned, typename... Read>
void leave(Returned (*function)(Game &, Read...), Game &game, Read... values) {
    if constexpr (std::is_void_v<Returned>) {
        function(game, values...);
    } else {
        const Returned result = function(game, values...);
        leave_result(game, result);
    }
}

// Reads one parameter after the other, in their order.
template <typename... Read>
struct Reader;

template <>
struct Reader<> {
    template <typename Returned, typename... All>
    static void run(Returned (*function)(Game &, All...), Game &game, ReadParameters &, All... values) {
        leave<Returned, All...>(function, game, values...);
    }
};

template <typename First, typename... Rest>
struct Reader<First, Rest...> {
    template <typename Returned, typename... All, typename... Done>
    static void run(Returned (*function)(Game &, All...), Game &game, ReadParameters &registers, Done... values) {
        const First next = registers.read<First>();
        Reader<Rest...>::run(function, game, registers, values..., next);
    }
};

template <typename Returned, typename... Parameters>
void enter(Returned (*function)(Game &, Parameters...), psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    gt::detail::memory = &rt.memory();  // the fields of the structs are read there
    const psprecomp::AllegrexContext entry = ctx;
    ReadParameters registers{entry};
    Game game{rt, ctx};
    Reader<Parameters...>::run(function, game, registers);
}

// The functions of the console (include/gt/platform/) always go through the oracle, as in the gate: their straight way to the host's answer is never taken.
inline constexpr bool system_calls_direct = false;
template <typename Returned, typename... Parameters>
inline Returned system_call(Game &, std::uint32_t, Returned (*)(Parameters...), std::type_identity_t<Parameters>...) { return Returned(); }

// A function with plain addresses where it takes pointers to objects (host/direct_call.hpp).
template <typename T>
struct InRegister { using type = T; };
template <typename T>
struct InRegister<Ptr<T>> { using type = std::uint32_t; };
template <auto Function>
struct WithWords;
template <typename Returned, typename... Parameters, Returned (*Function)(Game &, Parameters...)>
struct WithWords<Function> {
    static Returned call(Game &game, typename InRegister<Parameters>::type... arguments) { return Function(game, arguments...); }
};
template <auto Function>
inline constexpr auto with_words = &WithWords<Function>::call;

}  // namespace gt

#define GT_DECLARE(address, name, kind, parameters, arguments)                     \
    inline constexpr std::uint32_t name##_address = (address);                     \
    ::gt::Result<::gt::ReturnKind::kind> name##_body parameters;                   \
    inline ::gt::Result<::gt::ReturnKind::kind> name parameters { return ::gt::Through<::gt::ReturnKind::kind>{address} arguments; }
#define GT_DECLARE_GUEST(address, name, kind, parameters, arguments) GT_DECLARE(address, name, kind, parameters, arguments)
#define GT_DECLARE_VARIADIC(address, name, kind, parameters, arguments, named_parameters, named_arguments) \
    inline constexpr std::uint32_t name##_address = (address);                     \
    ::gt::Result<::gt::ReturnKind::kind> name##_body named_parameters;             \
    inline ::gt::Result<::gt::ReturnKind::kind> name parameters { return ::gt::Through<::gt::ReturnKind::kind>{address} arguments; }
#define GT_FUNCTION(address, name, kind, parameters)                                                              \
    static_assert(name##_address == (address), "the address of " #name " is not the declared one");               \
    static void name##_entry(::psprecomp::Runtime &rt, ::psprecomp::AllegrexContext &ctx) { ::gt::enter(&name##_body, rt, ctx); } \
    ::gt::Result<::gt::ReturnKind::kind> name##_body parameters
