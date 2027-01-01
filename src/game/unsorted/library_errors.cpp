// What the C++ library calls to throw one of its own exceptions (libstdc++ of GCC 3.3, functexcept.cc): std::__throw_bad_cast, std::__throw_out_of_range...
// None of them comes back.
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "game_exception.hpp"

namespace gt::game {

using namespace structured;

namespace {

// An exception that holds nothing but its method table. `return_address` is where the original would go on, for its unwinder.
void throw_plain(Game &game, u32 methods, u32 type, u32 destroy, u32 return_address) {
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{31u, 0u}});
    const u32 exception = allocate_exception(game, 4u);
    put(game, exception, methods);
    leave_through(game, frame, throw_exception_address, return_address, {exception, type, destroy});
}

// The frame of those that carry a text.
struct TextFrame {
    TextFrame(Game &game, bool keeps_s2) : frame(game, 0x20u) {
        if (keeps_s2) const Saved callers(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
        else const Saved callers(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    }
    Frame frame;
};

// An exception with a text: made from a string, that is given back before the throw.
template <typename Construct>
void throw_with_text(Game &game, TextFrame &&held, u32 text, Construct construct, u32 type, u32 destroy, u32 return_address) {
    Frame &frame = held.frame;
    VisibleRegisters registers(game);
    const u32 string = frame.at(4u);
    construct_string_from_c_string_2(game, string, text, frame.at(1u));
    const u32 exception = allocate_exception(game, 8u);
    registers.set(0, string);
    registers.set(1, exception);
    construct(game, exception, string);
    const u32 characters = word(game, string), block = characters - 0xCu;
    registers.set(0, block);
    if (block != &g_empty_string_rep && signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, block);
    registers.leave_to_throw();
    leave_through(game, frame, throw_exception_address, return_address, {exception, type, destroy});
}

} // namespace

GT_FUNCTION(0x08B5A960u, throw_bad_typeid, Void, (Game &game)) { throw_plain(game, methods_08CDBF90, data_08CDBE98, BadTypeid_destroy_address, 0x08B5A994u); }
GT_FUNCTION(0x08B5A994u, throw_bad_exception, Void, (Game &game)) { throw_plain(game, methods_08CDC088, data_08CDC048, BadException_destroy_address, 0x08B5A9C8u); }
GT_FUNCTION(0x08B5A9C8u, throw_bad_alloc, Void, (Game &game)) { throw_plain(game, methods_08CDBE58, data_08CDBE34, BadAlloc_destroy_address, 0x08B5A9FCu); }
GT_FUNCTION(0x08B5A9FCu, throw_bad_cast, Void, (Game &game)) { throw_plain(game, methods_08CDBF78, data_08CDBE80, BadCast_destroy_address, 0x08B5AA30u); }

GT_FUNCTION(0x08B5AA30u, throw_ios_failure, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, false), text, IosFailure_construct_2, data_08CDAE10, IosFailure_destroy_address, 0x08B5AA9Cu);
}
GT_FUNCTION(0x08B5AADCu, throw_logic_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, LogicError_construct, data_08CDAE80, LogicError_destroy_address, 0x08B5AB4Cu);
}
GT_FUNCTION(0x08B5ABDCu, throw_domain_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, DomainError_construct, data_08CDADD8, DomainError_destroy_address, 0x08B5AC4Cu);
}
GT_FUNCTION(0x08B5ACDCu, throw_invalid_argument, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, InvalidArgument_construct, data_08CDAD98, InvalidArgument_destroy_address, 0x08B5AD4Cu);
}
GT_FUNCTION(0x08B5ADDCu, throw_length_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, LengthError_construct, data_08CDAD60, LengthError_destroy_address, 0x08B5AE4Cu);
}
GT_FUNCTION(0x08B5AEDCu, throw_out_of_range, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, OutOfRange_construct, data_08CDAD28, OutOfRange_destroy_address, 0x08B5AF4Cu);
}
GT_FUNCTION(0x08B5AFDCu, throw_runtime_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, RuntimeError_construct_2, data_08CDAE9C, RuntimeError_destroy_address, 0x08B5B04Cu);
}
GT_FUNCTION(0x08B5B0DCu, throw_range_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, RangeError_construct, data_08CDACF0, RangeError_destroy_address, 0x08B5B14Cu);
}
GT_FUNCTION(0x08B5B1DCu, throw_overflow_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, OverflowError_construct, data_08CDACB8, OverflowError_destroy_address, 0x08B5B24Cu);
}
GT_FUNCTION(0x08B5B2DCu, throw_underflow_error, Void, (Game &game, u32 text)) {
    throw_with_text(game, TextFrame(game, true), text, UnderflowError_construct, data_08CDAC80, UnderflowError_destroy_address, 0x08B5B34Cu);
}

} // namespace gt::game
