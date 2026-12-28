// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys the shared pointers of the 8-byte slots at +0x14..+0x24 (last first), then drops the counted strings of the words
// from +0x10 down to +0xC, and leaves the final table 0x08CBFB70 in the object. `table` is the class's own table, stored first.
void teardown_members(Game &game, u32 object, u32 table) {
    constexpr u32 sentinel = 0x08D75298u;
    put(game, object, table);
    const u32 end = object + 0x14u;
    if (end != 0u) {
        for (u32 slot = object + 0x24u; slot != end;) {
            slot -= 8u;
            release_block(game, word(game, slot + 4u));
        }
    }
    const u32 tail = object + 0xCu;
    if (tail != 0u && end != tail) {
        u32 cursor = end;
        do {
            cursor -= 4u;
            const u32 text = word(game, cursor);
            const u32 header = text - 0xCu;
            if (header == sentinel) continue;
            if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, header);
        } while (cursor != tail);
    }
    put(game, object, 0x08CBFB70u);
}

} // namespace

// Destructor of `object` with the table 0x08CBFB30, then the base destructor.
GT_FUNCTION(0x08B978F0u, func_08B978F0, Void, (Game &game, Ptr<Object_08B974A0> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFB30u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CBFB30; no base destructor, returns the final table.
GT_FUNCTION(0x08B97A30u, func_08B97A30, Word, (Game &game, Ptr<Object_08B974A0> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFB30u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CBFC50, then the base destructor.
GT_FUNCTION(0x08B97B68u, func_08B97B68, Void, (Game &game, Ptr<Object_08B974F4> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFC50u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CBFC50; no base destructor, returns the final table.
GT_FUNCTION(0x08B97CA8u, func_08B97CA8, Word, (Game &game, Ptr<Object_08B974F4> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFC50u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CBFC50; no base destructor, returns the final table.
GT_FUNCTION(0x08B982C8u, func_08B982C8, Word, (Game &game, Ptr<Object_08B97374> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFC50u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CBFC50, then the base destructor.
GT_FUNCTION(0x08B98400u, func_08B98400, Void, (Game &game, Ptr<Object_08B97374> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFC50u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CBFB30; no base destructor, returns the final table.
GT_FUNCTION(0x08B98540u, func_08B98540, Word, (Game &game, Ptr<Object_08B973D0> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFB30u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CBFB30, then the base destructor.
GT_FUNCTION(0x08B98678u, func_08B98678, Void, (Game &game, Ptr<Object_08B973D0> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFB30u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CBFD38, then the base destructor.
GT_FUNCTION(0x08B99AF4u, func_08B99AF4, Void, (Game &game, Ptr<Object_08B9953C> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFD38u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CBFD38; no base destructor, returns the final table.
GT_FUNCTION(0x08B99C34u, func_08B99C34, Word, (Game &game, Ptr<Object_08B9953C> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CBFD38u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CC0F88; no base destructor, returns the final table.
GT_FUNCTION(0x08BA3C74u, func_08BA3C74, Word, (Game &game, Ptr<Object_08BA3B84> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC0F88u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CC0F88, then the base destructor.
GT_FUNCTION(0x08BA3DACu, func_08BA3DAC, Void, (Game &game, Ptr<Object_08BA3B84> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC0F88u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CC1800; no base destructor, returns the final table.
GT_FUNCTION(0x08BA6678u, func_08BA6678, Word, (Game &game, Ptr<Object_08BA60DC> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC1800u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CC1800, then the base destructor.
GT_FUNCTION(0x08BA67B0u, func_08BA67B0, Void, (Game &game, Ptr<Object_08BA60DC> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC1800u);
    func_08B64654(game, object);
}

// Destructor of `object` with the table 0x08CC1800; no base destructor, returns the final table.
GT_FUNCTION(0x08BA716Cu, func_08BA716C, Word, (Game &game, Ptr<Object_08AF8590> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC1800u);
    return 0x08CBFB70u;
}

// Destructor of `object` with the table 0x08CC1800, then the base destructor.
GT_FUNCTION(0x08BA72A4u, func_08BA72A4, Void, (Game &game, Ptr<Object_08AF8590> object)) {
    Frame frame(game, 0x30u);
    teardown_members(game, object, 0x08CC1800u);
    func_08B64654(game, object);
}

} // namespace gt::game
