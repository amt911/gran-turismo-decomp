// STStructure: the scripts' typed record layouts (GT's save data and records are STStructure
// instances; names from GT's registrations, config/symbol_addrs.txt).
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

// STStructure: the scripts' typed record layouts (GT's save data and records are STStructure
// instances; names from GT's registrations, config/symbol_addrs.txt).

constexpr u32 kToSymbol = 0x5Cu;  // symbol toSymbol(this) (into a 16-byte symbol)

} // namespace

// STStructure.define(name, type) / define(name, type, count): adds a member (an array of `count`).
// `self` is the structure's holder, `argc` / `argv` the script's arguments.
GT_FUNCTION(0x08A53814u, STStructure_define, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_08A53814_3> argv)) {
    if (argc != 2u && argc != 3u) return;
    const bool array = argc == 3u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, type, 0x10u);
    const u32 structure_holder = frame.at(array ? 0x4u : 0xCu);
    const u32 symbol = frame.at(array ? 0x0u : 0x8u);
    stType_holder_from(game, address_of(type), argv + 4u);
    stStructure_holder_from(game, structure_holder, self);
    const Ptr<Object_0881B068> structure = word(game, structure_holder);
    if (structure == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 name = argv->name;
    if (name == 0u) gt_core_null_object_check(game);
    call_virtual(game, name, kToSymbol, {symbol, name});
    if (!array) {
        define_member_by_symbol(game, structure, symbol, address_of(type));
    } else {
        const u32 count_object = argv->f8;
        if (count_object == 0u) gt_core_null_object_check(game);
        const u32 count = call_virtual(game, count_object, natives::kToInt, {count_object}).v0;
        define_member(game, structure, symbol, &type, count, 0u);
    }
    Symbol_release(game, symbol);
    gt_core_holder_destroy(game, structure_holder);
    gt_core_holder_destroy(game, &type);
}

} // namespace gt::game
