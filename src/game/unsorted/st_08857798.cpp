// Structured rewrites of functions from 08857798 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08857798 {

using namespace gt::game::structured;

// Gives the output holder (a0) a two-element array holding the two strings (0x088A60A8, 0x088A60C8) of the member of the object
// that 0x088547C4 answers for a1.
void func_08857798(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 second_string = frame.at(0u);
    const u32 first_string = frame.at(4u);
    const u32 source = frame.at(8u);
    const u32 array = frame.at(0xCu);

    call(rt, ctx, 0x088547C4u, {source, argument(ctx, 1)});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 member = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, guest::holder_destroy, {source});
    call(rt, ctx, 0x08A98C1Cu, {array, 2u});

    const u32 first_element = word(rt, word(rt, array) + 0x14u);
    const u32 first_text = call(rt, ctx, 0x088A60A8u, {member});
    call(rt, ctx, guest::new_integer_object, {first_string, first_text});
    if (first_element != first_string) call(rt, ctx, guest::holder_reset, {first_element, word(rt, first_string)});
    call(rt, ctx, guest::holder_destroy, {first_string});

    const u32 second_element = word(rt, word(rt, array) + 0x14u) + 4u;
    const u32 second_text = call(rt, ctx, 0x088A60C8u, {member});
    call(rt, ctx, guest::new_integer_object, {second_string, second_text});
    if (second_element != second_string) call(rt, ctx, guest::holder_reset, {second_element, word(rt, second_string)});
    call(rt, ctx, guest::holder_destroy, {second_string});

    if (output != array) call(rt, ctx, guest::holder_reset, {output, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

} // namespace st_08857798
} // namespace gt::game

GT_DECOMP(0x08857798u, gt::game::st_08857798::func_08857798, gt::ReturnKind::Word);
