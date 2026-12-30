// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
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
    constexpr u32 sentinel = data_shared_empty_cell;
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
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, header);
        } while (cursor != tail);
    }
    put(game, object, methods_08CBFB70);
}

} // namespace

// Destructor of `object` with the table 0x08CBFB30, then the base destructor.
GT_FUNCTION(0x08B978F0u, Class_08CBFB30_destroy_and_free, Void, (Game &game, Ptr<Object_08B974A0> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFB30);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CBFB30; no base destructor, returns the final table.
GT_FUNCTION(0x08B97A30u, Class_08CBFB30_destroy, Word, (Game &game, Ptr<Object_08B974A0> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFB30);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CBFC50, then the base destructor.
GT_FUNCTION(0x08B97B68u, Class_08CBFC50_destroy_and_free, Void, (Game &game, Ptr<Object_08B974F4> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFC50);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CBFC50; no base destructor, returns the final table.
GT_FUNCTION(0x08B97CA8u, Class_08CBFC50_destroy, Word, (Game &game, Ptr<Object_08B974F4> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFC50);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CBFC50; no base destructor, returns the final table.
GT_FUNCTION(0x08B982C8u, Class_08CBFC10_destroy, Word, (Game &game, Ptr<Object_08B97374> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFC50);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CBFC50, then the base destructor.
GT_FUNCTION(0x08B98400u, Class_08CBFC10_destroy_2, Void, (Game &game, Ptr<Object_08B97374> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFC50);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CBFB30; no base destructor, returns the final table.
GT_FUNCTION(0x08B98540u, Class_08CBFAF0_destroy, Word, (Game &game, Ptr<Object_08B973D0> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFB30);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CBFB30, then the base destructor.
GT_FUNCTION(0x08B98678u, Class_08CBFAF0_destroy_2, Void, (Game &game, Ptr<Object_08B973D0> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFB30);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CBFD38, then the base destructor.
GT_FUNCTION(0x08B99AF4u, Class_08CBFD38_destroy_and_free, Void, (Game &game, Ptr<Object_08B9953C> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFD38);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CBFD38; no base destructor, returns the final table.
GT_FUNCTION(0x08B99C34u, Class_08CBFD38_destroy, Word, (Game &game, Ptr<Object_08B9953C> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CBFD38);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CC0F88; no base destructor, returns the final table.
GT_FUNCTION(0x08BA3C74u, Class_08CC0F88_destroy, Word, (Game &game, Ptr<Object_08BA3B84> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC0F88);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CC0F88, then the base destructor.
GT_FUNCTION(0x08BA3DACu, Class_08CC0F88_destroy_and_free, Void, (Game &game, Ptr<Object_08BA3B84> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC0F88);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CC1800; no base destructor, returns the final table.
GT_FUNCTION(0x08BA6678u, Class_08CC1800_destroy, Word, (Game &game, Ptr<Object_08BA60DC> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC1800);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CC1800, then the base destructor.
GT_FUNCTION(0x08BA67B0u, Class_08CC1800_destroy_and_free, Void, (Game &game, Ptr<Object_08BA60DC> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC1800);
    operator_delete(game, object);
}

// Destructor of `object` with the table 0x08CC1800; no base destructor, returns the final table.
GT_FUNCTION(0x08BA716Cu, Class_08CC17C0_destroy, Word, (Game &game, Ptr<Object_08AF8590> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC1800);
    return methods_08CBFB70;
}

// Destructor of `object` with the table 0x08CC1800, then the base destructor.
GT_FUNCTION(0x08BA72A4u, Class_08CC17C0_destroy_and_free, Void, (Game &game, Ptr<Object_08AF8590> object)) {
    GT_FRAME(0x30u);
    teardown_members(game, object, methods_08CC1800);
    operator_delete(game, object);
}

} // namespace gt::game
