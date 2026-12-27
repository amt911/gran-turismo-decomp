// Module: the Adhoc module system (initializer 0x27AF54: "Module"; load, defineModule, defineClass,
// import, removeStatic, clearStatic, ...).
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
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    func_08A7C3A4(game, holder, source);
    const Ptr<Object_089675A0> module = word(game, holder);
    check_object(game, module);
    func_08A7D24C(game, module);
    destroy(game, holder);
}

// Module.removeStatic(name), with exactly one argument.
GT_FUNCTION(0x08A7E2B0u, Module_removeStatic, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7E2B0_3> argv)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    func_08A7C3A4(game, holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = word(game, holder);
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        to_symbol(game, object, frame.at(0u));
        func_08A7DE18(game, module, frame.at(0u));
        (void)call_address(game, func_08A69D68_address, {frame.at(0u)});
    }
    destroy(game, holder);
}

// Module.defineModule(module) / defineModule(name, module).
GT_FUNCTION(0x08A7CEC8u, Module_defineModule, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7CEC8_3> argv)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0xCu);
    func_08A7C3A4(game, holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = word(game, holder);
        check_object(game, module);
        const u32 other = frame.at(8u);
        func_08A7C3A4(game, other, argv);
        func_08A7CE50(game, module, other);
        destroy(game, other);
    } else if (argc == 2u) {
        const Ptr<Object_08808D54> module = word(game, holder);
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        const u32 symbol = frame.at(4u);
        to_symbol(game, object, symbol);
        func_08A7C3A4(game, frame.at(0u), argv + 4u);
        func_08A7CBA8(game, module, symbol, frame.at(0u));
        destroy(game, frame.at(0u));
        (void)call_address(game, func_08A69D68_address, {symbol});
    }
    destroy(game, holder);
}

// Module.defineAttribute(name[, value = nil]).
GT_FUNCTION(0x08A7CFE8u, Module_defineAttribute, Void, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A7CFE8_3> argv)) {
    Frame frame(game, 0x40u);
    const u32 holder = frame.at(0x10u);
    func_08A7C3A4(game, holder, source);
    if (argc == 1u) {
        const Ptr<Object_08808D54> module = word(game, holder);
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        const u32 symbol = frame.at(0xCu);
        to_symbol(game, object, symbol);
        const u32 value = frame.at(8u);
        func_08A76AA0(game, value);
        func_08C203C8(game, module, symbol, value);
        destroy(game, value);
        (void)call_address(game, func_08A69D68_address, {symbol});
    } else if (argc == 2u) {
        const Ptr<Object_08808D54> module = word(game, holder);
        check_object(game, module);
        const u32 object = argv->f0;
        check_object(game, object);
        const u32 symbol = frame.at(4u);
        to_symbol(game, object, symbol);
        const u32 value = frame.at(0u);
        func_08A76ABC(game, value, address_of(argv->f4));
        func_08C203C8(game, module, symbol, value);
        destroy(game, value);
        (void)call_address(game, func_08A69D68_address, {symbol});
    }
    destroy(game, holder);
}

} // namespace gt::game
