// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Starts the request once: stores the 64-bit handle at +0x28 and, unless it is -1, marks the object busy and tells the owner.
GT_FUNCTION(0x08880760u, func_08880760, Void, (Game &game, u32 object, u32 owner, u32 request)) {
    Frame frame(game, 0x10u);
    if (word(game, object) != 0u) return;
    const u64 handle = func_08931014(game, request);
    put(game, object + 0x28u, static_cast<u32>(handle));
    put(game, object + 0x2Cu, static_cast<u32>(handle >> 32));
    const u32 stored = word(game, object + 0x28u);
    if (stored == 0xFFFFFFFFu && word(game, object + 0x2Cu) == stored) return;
    put(game, object, 6u);
    func_0886BC14(game, owner);
    put(game, object + 0x38u, word(game, object + 0x38u) | 2u);
}

// Creates a 0x3C-byte object, wraps it in a holder and assigns that to the holder at `out`.
GT_FUNCTION(0x089D53BCu, func_089D53BC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x3Cu, 4u);
    func_089D6378(game, object, 0u, 0u, 0u, 0u, 0u, 0.0f, 0.0f);
    put(game, object, 0x08CC9888u);
    put(game, frame.at(0u), object);
    func_089D5E8C(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// Destructor: sets the class table, runs the base teardown, releases the holders at +0x34 and +0x30, then ends in func_08A780B0.
GT_FUNCTION(0x08A3AE60u, func_08A3AE60, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CBB9A0u);
        func_08A3A6FC(game, object);
        gt_core_holder_destroy(game, object + 0x34u);
        gt_core_holder_destroy(game, object + 0x30u);
    }
    return func_08A780B0(game, object);
}

// Destructor: sets the class table, runs the base teardown, releases the holders at +0x20 and +0x1C, then ends in func_08A72308.
GT_FUNCTION(0x08A9425Cu, func_08A9425C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD3B28u);
        func_08A93704(game, object);
        gt_core_holder_destroy(game, object + 0x20u);
        gt_core_holder_destroy(game, object + 0x1Cu);
    }
    return func_08A72308(game, object);
}

// Destructor: sets the class table, runs the base teardown and that of the member at +0x20, then ends in func_08B0C1D8.
GT_FUNCTION(0x08B0C844u, func_08B0C844, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD7B80u);
        func_08B0C778(game, object);
        func_08B0DDF0(game, object + 0x20u);
    }
    return func_08B0C1D8(game, object);
}

// Destructor: sets the class table, runs the base teardown and those of the members at +0x12C and +0xCC, then ends in func_08B08420.
GT_FUNCTION(0x08B447D4u, func_08B447D4, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDA9A0u);
        func_08B404C8(game, object);
        func_08B28DC4(game, object + 0x12Cu);
        func_08B2C3BC(game, object + 0xCCu);
    }
    return func_08B08420(game, object);
}

} // namespace gt::game
