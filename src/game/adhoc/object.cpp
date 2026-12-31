// Object: the root class of Adhoc values (initializer 0x276614 registers isInstanceOf, getDeepCopy,
// toBool..toDouble, toString, defined, ...; config/symbol_addrs.txt). Its methods are natives
// method(result holder, self holder, argc, argument).
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Object: the root class of Adhoc values (initializer 0x276614 registers isInstanceOf, getDeepCopy,
// toBool..toDouble, toString, defined, ...; config/symbol_addrs.txt). Its methods are natives
// method(result holder, self holder, argc, argument).
using namespace gt::game::natives;

// Virtual function: symbol toSymbol(this), into a symbol in the caller's frame.
constexpr u32 kToSymbol = 0x5Cu;

} // namespace

// self.toInt(): a new integer with the value's integer conversion.
GT_FUNCTION(0x08A78EE0u, Object_toInt, Void, (Game &game, u32 out, Ptr<Object_08A78EE0_1> self_holder)) {
    GT_FRAME(0x20u);
    const u32 self = self_holder->f0;
    if (self == 0u) gt_core_null_object_check(game);
    return_integer(game, out, frame.at(0u), to_int(game, self));
}

// self.toFloat(): a new float with the value's float conversion.
GT_FUNCTION(0x08A791A0u, Object_toFloat, Void, (Game &game, u32 out, Ptr<Object_08A791A0_1> self_holder)) {
    GT_FRAME(0x20u);
    const u32 self = self_holder->self;
    if (self == 0u) gt_core_null_object_check(game);
    return_float(game, out, frame.at(0u), to_float(game, self));
}

// self.isInstanceOf(class): whether self is an instance of the class argv[0] (argc is not checked).
GT_FUNCTION(0x08A78C6Cu, Object_isInstanceOf, Void, (Game &game, u32 out, Ptr<Object_08A78C6C_1> self_holder, u32, u32 argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, class_holder, 4u);
    hClass_holder_from_2(game, address_of(class_holder), argv);
    const u32 self = self_holder->self;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 wanted = class_holder;
    if (wanted == 0u) gt_core_null_object_check(game);
    const u32 is = gt_game_isInstanceOf(game, self, wanted);
    return_bool(game, out, frame.at(0x0u), is);
    gt_core_holder_destroy(game, &class_holder);
}

// self.getObjectAttribute(name): *out = self's attribute `name` (argv[0] as a symbol; argc is not checked).
GT_FUNCTION(0x08A7758Cu, Object_getObjectAttribute, Void, (Game &game, u32 out, Ptr<Object_08A7758C_1> self_holder, u32, Ptr<Object_08A7758C_3> argv)) {
    GT_FRAME(0x20u);
    const u32 self = self_holder->self;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 name = argv->name;
    if (name == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, symbol, 0u);
    call_virtual(game, name, kToSymbol, {address_of(symbol), name});
    get_attribute_value(game, self, out, address_of(symbol));
    Symbol_release(game, &symbol);
}

// self.setObjectAttribute(name, value), with exactly two arguments.
GT_FUNCTION(0x08A7788Cu, Object_setObjectAttribute, Void, (Game &game, u32, Ptr<u32> self_holder, u32 argc, Ptr<Object_08A7788C_3> argv)) {
    GT_FRAME(0x30u);
    if (argc != 2u) return;
    GT_LOCAL(u32, symbol, 0u);
    GT_LOCAL(u32, holder, 4u);
    Holder_copy_3(game, address_of(holder), self_holder);
    const u32 self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 name = argv->name;
    if (name == 0u) gt_core_null_object_check(game);
    call_virtual(game, name, kToSymbol, {address_of(symbol), name});
    set_attribute_value(game, self, address_of(symbol), argv + 4u);
    Symbol_release(game, &symbol);
    gt_core_holder_destroy(game, &holder);
}

// self.toBool(): a new boolean with the value's truth.
GT_FUNCTION(0x08A78D84u, Object_toBool, Void, (Game &game, u32 out, Ptr<Object_08A78D84_1> self_holder)) {
    GT_FRAME(0x20u);
    const u32 self = self_holder->self;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 truth = call_virtual(game, self, kToBool, {self}).v0;
    return_bool(game, out, frame.at(0u), truth);
}

// self.toULong(): a new 64-bit integer.
GT_FUNCTION(0x08A79128u, Object_toULong, Void, (Game &game, u32 out, Ptr<Object_08A79128_1> self_holder)) {
    GT_FRAME(0x20u);
    const Ptr<u32> self = self_holder->self;
    if (self == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, made, 0u);
    high_word_before(game, *self);  // the table: a method that returns no high word leaves it
    const GuestResult value = call_virtual(game, self, kToULong, {self});
    adhoc_new_long_object(game, &made, value.a1, value.v0, value.v1);
    hand_back(game, out, address_of(made));
}

// self.defined(name): with exactly one argument, a new boolean telling whether `name` is defined on
// the value; otherwise the result is left alone.
GT_FUNCTION(0x08A79980u, Object_defined, Void, (Game &game, u32 out, Ptr<Object_08A79980_1> self_holder, u32 argc, u32 name)) {
    GT_FRAME(0x20u);
    if (argc != 1u) return;  // before reading self
    const u32 self = self_holder->f0;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 is_defined = call_virtual(game, self, kDefined, {self, name}).v0;
    return_bool(game, out, frame.at(0u), is_defined);
}

} // namespace gt::game
