// How the C++ library throws: __cxa_throw, `throw;` and what happens when a function throws what its declaration does not allow (GCC 3.3, unwind-cxx).
// The exception's header is 0x50 bytes before the object that is thrown, and the part that the unwinder sees 0x20 before it.
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "game_exception.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kHeaderBytes = 0x50u, kSeenByUnwinder = 0x30u;  // from the header on: where the object is, and the unwinder's part
constexpr u32 kType = 0u, kDestructor = 4u, kUnexpectedHandler = 8u, kTerminateHandler = 0xCu, kHandlerCount = 0x14u;
constexpr u32 kHandlerSwitch = 0x18u, kExceptionTable = 0x20u, kTableBase = 0x24u, kLanguage = 0x30u, kCleanUp = 0x38u;
constexpr u32 kGnuLow = 0x432B2B00u, kGnuHigh = 0x474E5543u;  // "GNUCC++\0"

constexpr u32 kDeleteForeignException = 0x08B62450u, kDestroyBadException = 0x08B64134u;

} // namespace

// The program's last words, and its end whatever comes out of them (std::terminate with the function that the thrower had chosen).
GT_FUNCTION(0x08B64564u, end_program_after, Word, (Game &game, u32 last_words)) {
    GT_FRAME(0x10u);
    catching(game, [&] {
        call_pointer(game, last_words, {last_words});
        func_08B77B04(game);  // abort
    }, [&](u32 exception) {
        begin_catch(game, exception);
        func_08B77B04(game);
    });
    return 0u;
}

// __cxa_throw: comes back from nothing. When nobody catches, the exception counts as caught and the program ends.
GT_FUNCTION(0x08B62498u, throw_exception, Void, (Game &game, u32 object, u32 type, u32 destructor)) {
    Frame frame(game, 0x10u);
    put(game, frame.at(0u), game.ctx.gpr[16]);
    put(game, frame.at(4u), game.ctx.gpr[31]);
    const u32 header = object - kHeaderBytes, exception = header + kSeenByUnwinder;
    put(game, header + kCleanUp, kDeleteForeignException);
    put(game, header + kType, type);
    put(game, header + kDestructor, destructor);
    put(game, header + kUnexpectedHandler, methods_08CE0E08[0u]);
    put(game, header + kTerminateHandler, methods_08CE0E54[0u]);
    put(game, header + kLanguage, kGnuLow);
    put(game, header + kLanguage + 4u, kGnuHigh);
    // The unwinder takes the first one; the others are what the original has in those registers by then, which the gate compares.
    if (!exceptions_in_cpp) {
        game.ctx.gpr[16] = exception;
        return throw_call(frame, game.ctx, kUnwinderRaise, 0x08B624FCu, {exception, type, destructor, header, object});
    }
    raise(game, exception);
    begin_catch(game, exception);
    func_08B6459C(game);
}

// `throw;`: the exception that is being handled goes on. Without one the program ends.
GT_FUNCTION(0x08B6250Cu, throw_again, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    put(game, frame.at(0u), game.ctx.gpr[16]);
    put(game, frame.at(4u), game.ctx.gpr[31]);
    const u32 globals = get_exception_globals(game);
    const u32 header = word(game, globals);
    put(game, globals + 4u, word(game, globals + 4u) + 1u);
    if (header != 0u) {
        const bool is_ours = word(game, header + kLanguage) == kGnuLow && word(game, header + kLanguage + 4u) == kGnuHigh;
        if (is_ours) put(game, header + kHandlerCount, 0u - word(game, header + kHandlerCount));  // below 0: end_catch leaves the object alone
        else put(game, globals, 0u);
        const u32 exception = header + kSeenByUnwinder;
        if (!exceptions_in_cpp) {
            throw_call(frame, game.ctx, kUnwinderRaiseAgain, 0x08B6255Cu, {exception});
            return 0u;
        }
        raise(game, exception);
        begin_catch(game, exception);
    }
    func_08B6459C(game);
    return 0u;
}

// __cxa_call_unexpected: a function threw what it said that it would not. The handler for that may throw something else: when the function allows it, that goes on;
// when it allows std::bad_exception, one of those does; otherwise the program ends.
GT_FUNCTION(0x08B63AF8u, handle_unexpected_exception, DoubleWord, (Game &game, u32 exception)) {
    GT_FRAME(0x40u);
    const u32 header = exception - kSeenByUnwinder;
    begin_catch(game, exception);
    const u32 table = word(game, header + kExceptionTable), filter = word(game, header + kHandlerSwitch), terminate_handler = word(game, header + kTerminateHandler);
    put(game, frame.at(8u), word(game, header + kTableBase));
    const OnException first([&] { end_catch(game); });
    catching(game, [&] { func_08B645B4(game, word(game, header + kUnexpectedHandler)); }, [&](u32 other) {
        begin_catch(game, other);
        const OnException second([&] { end_catch(game); });
        const u32 thrown = word(game, get_buffer_if_flag_clear(game));
        const u32 parsed = frame.at(0u);
        parse_exception_table_header(game, 0u, table, parsed);
        if (is_allowed_by_exception_spec(game, parsed, word(game, thrown + kType), thrown + kHeaderBytes, filter) != 0u) throw_again(game);
        if (is_allowed_by_exception_spec(game, parsed, data_08CDC048, 0u, filter) != 0u) {
            const u32 bad_exception = allocate_exception(game, 4u);
            put(game, bad_exception, methods_08CDC088);
            throw_exception(game, bad_exception, data_08CDC048, kDestroyBadException);
        }
        end_program_after(game, terminate_handler);
    });
    return 0u;
}

} // namespace gt::game
