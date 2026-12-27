// Structured rewrites of functions from 089FEC18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08A0E050(object) unless the word at +0x14 of what 0x08C0EEA8 returns is set (then returns that pointer).
GT_FUNCTION(0x089FEC18u, func_089FEC18, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089FEC18_state> state = func_08C0EEA8(game);
        if (state->f14 != 0u) return state;
    }
    return func_08A0E050(game, object);
}

// Tail call of 0x089FEE40(1, 0xFFFF).
GT_FUNCTION(0x089FEE90u, func_089FEE90, Word, (Game &game)) {
    return func_089FEE40(game, 1u, 0xFFFFu);
}

// Passes the word at 0x08CF5C44 to 0x089FEE9C.
GT_FUNCTION(0x089FEF64u, func_089FEF64, Word, (Game &game)) {
    return func_089FEE9C(game, word(game, 0x08CF5C44u));
}

// Tail call of 0x089FF260(1, 0xFFFF).
GT_FUNCTION(0x089FF388u, func_089FF388, Word, (Game &game)) {
    return func_089FF260(game, 1u, 0xFFFFu);
}

// Teardown of an object: sets its two vtables (+0 and +0x38), runs 0x089B8884 on the member at +0x78, then 0x08A101F8.
GT_FUNCTION(0x089FFDA0u, func_089FFDA0, Word, (Game &game, Ptr<Object_089FF16C> object)) {
    {
        Frame frame(game, 0x10u);
        object->f0 = 0x08CC73A8u;
        object->f38 = 0x08CC7588u;
        func_089B8884(game, address_of(object->f78));
    }
    return func_08A101F8(game, pointer_cast<Object_089FF574>(object));
}

// Calls 0x08A10154(object) unless the word at +0x14 of what 0x08C0F084 returns is set (then returns that pointer).
GT_FUNCTION(0x089FFF6Cu, func_089FFF6C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089FFF6C_state> state = func_08C0F084(game);
        if (state->f14 != 0u) return state;
    }
    return func_08A10154(game, object);
}

// Passes the word at 0x08CF5C70 to 0x08A00010.
GT_FUNCTION(0x08A001C8u, func_08A001C8, Word, (Game &game)) {
    return func_08A00010(game, word(game, 0x08CF5C70u));
}

// Tail call of 0x08A00648(1, 0xFFFF).
GT_FUNCTION(0x08A00844u, func_08A00844, Word, (Game &game)) {
    return func_08A00648(game, 1u, 0xFFFFu);
}

// Tail call of 0x08A00648(0, 0xFFFF).
GT_FUNCTION(0x08A00850u, func_08A00850, Word, (Game &game)) {
    return func_08A00648(game, 0u, 0xFFFFu);
}

// Script call on virtual slot +0x23C of the object 0x08A01338 returns; a2 = mode, a3 = the argument values.
// Mode 2 calls it with (object, 0, args[0], args[1]), mode 3 with (object, args[0] by 0x089AB370, args[1], args[2]).
GT_FUNCTION(0x08A01A24u, MComposite_replaceChild, Word, (Game &game, u32, u32 a1, u32 mode, Ptr<Object_08A01A24_3> args)) {
    Frame frame(game, 0x30u);
    if (mode == 2u) {
        func_08A01338(game, frame.at(8u), a1);
        func_08969244(game, frame.at(4u), address_of(args->f0));
        func_08969244(game, frame.at(0u), address_of(args->f4));
        const Ptr<Object_08A01A24_object> object = word(game, frame.at(8u));
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A01A24_table> table = object->f0;
        const u32 first = word(game, frame.at(4u));
        const u32 second = word(game, frame.at(0u));
        low_word_before(game, table);
        call_address(game, table->f23C, {object, 0u, first, second});
        gt_core_holder_destroy(game, frame.at(0u));
        gt_core_holder_destroy(game, frame.at(4u));
        return gt_core_holder_destroy(game, frame.at(8u));
    }
    if (mode != 3u) return 3u;
    func_08A01338(game, frame.at(0u), a1);
    func_089AB370(game, frame.at(4u), pointer_cast<Object_089AB2C4_1>(args));
    func_08969244(game, frame.at(8u), address_of(args->f4));
    func_08969244(game, frame.at(0xCu), address_of(args->f8));
    const Ptr<Object_08A01A24_object_v2> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A01A24_table_v2> table = object->f0;
    const u32 first = word(game, frame.at(4u));
    const u32 second = word(game, frame.at(8u));
    const u32 third = word(game, frame.at(0xCu));
    low_word_before(game, table);
    call_address(game, table->f23C, {object, first, second, third});
    gt_core_holder_destroy(game, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Calls 0x0896BA38(object) unless the word at +0x14 of what 0x08C0FAF0 returns is set (then returns that pointer).
GT_FUNCTION(0x08A027C8u, func_08A027C8, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08A027C8_state> state = func_08C0FAF0(game);
        if (state->f14 != 0u) return state;
    }
    return func_0896BA38(game, object);
}

// Passes the word at 0x08CF5CCC to 0x08A02D70.
GT_FUNCTION(0x08A03070u, func_08A03070, Word, (Game &game)) {
    return func_08A02D70(game, word(game, 0x08CF5CCCu));
}

} // namespace gt::game
