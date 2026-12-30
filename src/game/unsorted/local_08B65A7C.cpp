// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 standard_error(Game &game) {
    return word(game, libc_reent(game) + 0xCu);
}
void write_error_text(Game &game, u32 text, u32 count) {
    const u32 stream = standard_error(game);
    write_stream_blocks(game, text, 1u, count, stream);
}
void write_error_string(Game &game, u32 text) {
    const u32 stream = standard_error(game);
    write_string_to_stream_2(game, text, stream);
}

} // namespace

// The terminate handler: prints the demangled name of the exception being thrown (or that there is none, or that it was
// entered twice) to stderr and aborts. No arguments. The guard byte at 0x08D72BA8 marks that it has been entered.
GT_FUNCTION(0x08B65A7Cu, report_exception_and_abort, Word, (Game &game)) {
    constexpr u32 kTerminateCalled = &g_terminate_called_flag;
    GT_FRAME(0x20u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    VisibleRegisters visible(game);
    bool recursive = u8_at(game, kTerminateCalled) != 0u;
    if (!recursive) {
        put8(game, kTerminateCalled, 1u);
        const Ptr<Object_08B65C84_result> thrown = get_current_exception_type(game);  // __cxa_current_exception_type
        if (thrown != 0u) {
            const u32 name = thrown->f4;  // type_info's __type_name
            GT_LOCAL(u32, status, 0u);
            status = 0xFFFFFFFFu;
            low_word_before(game, 0xFFFFFFFFu);
            visible.set(0u, name);
            const u32 demangled = func_08804514(game);  // demangle(name, 0, 0, &status)
            visible.set(1u, demangled);
            write_error_text(game, text_08CB5DBC, 0x30u);  // "terminate called after throwing an instance of '"
            bool write_name = true;
            if (status == 0u) {
                write_error_string(game, demangled);
                write_error_text(game, text_08CB5DF0, 2u);  // "'\n"
                if (status != 0u) {
                    func_08B6250C(game);  // the original enters its status loop at the rethrow call
                } else {
                    write_name = false;
                }
            }
            if (write_name) {
                while (true) {
                    write_error_string(game, name);
                    write_error_text(game, text_08CB5DF0, 2u);
                    if (status == 0u) break;
                    func_08B6250C(game);
                }
            }
            gt_libc_free(game, demangled);
            func_08B6250C(game);  // the rethrow; falling out of it reaches the recursion message
            recursive = true;
        }
    }
    if (recursive) {
        write_error_text(game, text_08CB5D9C, 0x1Du);  // "terminate called recursively\n"
        func_08B77B04(game);                         // abort
    }
    write_error_text(game, text_08CB5E00, 0x2Du);  // "terminate called without an active exception\n"
    return static_cast<u32>(func_08B77B04(game));  // abort
}

} // namespace gt::game
