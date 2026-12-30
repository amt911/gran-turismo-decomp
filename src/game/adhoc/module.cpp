// Module: the Adhoc module system (initializer 0x27AF54: "Module"; load, defineModule, defineClass,
// import, removeStatic, clearStatic, ...).
#include "gt/types/shared.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Module: the Adhoc module system (initializer 0x27AF54: "Module"; load, defineModule, defineClass,
// import, removeStatic, clearStatic, ...).
constexpr u32 kToSymbolSlot = 0x5Cu;  // symbol toSymbol(this) (16 bytes)

void destroy(Game &game, u32 holder) { (void)call_address(game, gt_core_holder_destroy_address, {holder}); }
void check_object(Game &game, u32 object) {
    if (object == 0u) (void)call_address(game, gt_core_null_object_check_address, {});
}
void to_symbol(Game &game, u32 object, u32 out) { call_virtual(game, object, kToSymbolSlot, {out, object}); }

} // namespace

// Module.clearStatic(): clears the static members of the calling script's module.
GT_FUNCTION(0x08A7D3CCu, Module_clearStatic, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    hModule_holder_from(game, &holder, source);
    const Ptr<Object_089675A0> module = holder;
    check_object(game, module);
    clear_entries_and_evict_cache(game, module);
    destroy(game, address_of(holder));
}

// Module.removeStatic(name), with exactly one argument.
GT_FUNCTION(0x08A7E2B0u, Module_removeStatic, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7E2B0_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    hModule_holder_from(game, &holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = holder;
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        to_symbol(game, object, address_of(local_0));
        remove_registry_entry_by_key(game, module, address_of(local_0));
        (void)call_address(game, Symbol_release_address, {address_of(local_0)});
    }
    destroy(game, address_of(holder));
}

// Module.defineModule(module) / defineModule(name, module).
GT_FUNCTION(0x08A7CEC8u, Module_defineModule, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7CEC8_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 0xCu);
    hModule_holder_from(game, &holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = holder;
        check_object(game, module);
        GT_LOCAL(Object_08A7CE50_1, other, 8u);
        hModule_holder_from(game, pointer_cast<u32>(&other), argv);
        define_holder_by_name(game, module, &other);
        destroy(game, address_of(other));
    } else if (argc == 2u) {
        const Ptr<Object_08808D54> module = holder;
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        GT_LOCAL(u32, symbol, 4u);
        to_symbol(game, object, address_of(symbol));
        hModule_holder_from(game, &local_0, argv + 4u);
        set_named_value(game, module, address_of(symbol), address_of(local_0));
        destroy(game, address_of(local_0));
        (void)call_address(game, Symbol_release_address, {address_of(symbol)});
    }
    destroy(game, address_of(holder));
}

// Module.defineAttribute(name[, value = nil]).
GT_FUNCTION(0x08A7CFE8u, Module_defineAttribute, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7CFE8_3> argv)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, holder, 0x10u);
    hModule_holder_from(game, &holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = holder;
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        const u32 symbol = frame.at(0xCu);
        to_symbol(game, object, symbol);
        GT_LOCAL(u32, value, 8u);
        Holder_make_empty(game, address_of(value));
        create_and_add_from_source(game, module, symbol, &value);
        destroy(game, address_of(value));
        (void)call_address(game, Symbol_release_address, {symbol});
    } else if (argc == 2u) {
        const Ptr<Object_08808D54> module = holder;
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        const u32 symbol = frame.at(4u);
        to_symbol(game, object, symbol);
        GT_LOCAL(u32, value, 0u);
        Holder_copy_3(game, address_of(value), address_of(argv->f4));
        create_and_add_from_source(game, module, symbol, &value);
        destroy(game, address_of(value));
        (void)call_address(game, Symbol_release_address, {symbol});
    }
    destroy(game, address_of(holder));
}

} // namespace gt::game
