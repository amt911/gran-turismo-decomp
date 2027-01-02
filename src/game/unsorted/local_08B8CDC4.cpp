// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct MemberTarget {
    u32 function;
    u32 object;
};

MemberTarget resolve_member(Game &game, u32 pointer, u32 base, u32 tag) {
    const u32 object = pointer + static_cast<u32>(static_cast<s32>(tag) >> 1);
    if ((tag & 1u) == 0u) return {base, object};
    return {word(game, word(game, object) + base), object};
}

u32 invoke_member(Game &game, u32 invoker, u32 index_source, u32 value_argument, u32 convert, bool float_value) {
    const u32 index = word(game, index_source);  // index_source points at the index the getter takes
    GT_FRAME(0x10u);
    const u32 getter_tag = word(game, invoker + 0x18u);
    const u32 getter_base = word(game, invoker + 0x14u);
    const MemberTarget getter = resolve_member(game, index, getter_base, getter_tag);
    ;  // v1 as the `andi` leaves it
    const u32 result = call_pointer(game, getter.function, {getter.object, index, getter_base, getter_tag}).v0;
    // The setter is resolved on the getter's result, before the conversion call (it reads memory the call may change).
    // The v0 / v1 the asm leaves here are not modelled: the conversion `jal` below overwrites both.
    const u32 setter_tag = word(game, invoker + 0x28u);
    const u32 setter_base = word(game, invoker + 0x24u);
    const MemberTarget setter = resolve_member(game, result, setter_base, setter_tag);
    if (float_value) {
        const float converted = call_address(game, convert, {value_argument}).f0;
        ;  // $t9, as the `jr $t9` correctness of the tail call expects
        const float setter_value = converted;
             // mov.s $f12, $f0
        frame.close();
        return call_address(game, setter.function, {setter.object}, {setter_value}).v0;
    } else {
        const u32 converted = call_address(game, convert, {value_argument}).v0;
        frame.close();
        return call_address(game, setter.function, {setter.object, converted}).v0;
    }
}

void invoke_member_void(Game &game, u32 invoker, u32 index_source, u32 value_argument, u32 convert, bool float_value) {
    const u32 index = word(game, index_source);  // index_source points at the index the getter takes
    GT_FRAME(0x10u);
    const u32 getter_tag = word(game, invoker + 0x18u);
    const u32 getter_base = word(game, invoker + 0x14u);
    const MemberTarget getter = resolve_member(game, index, getter_base, getter_tag);
    ;  // v1 as the `andi` leaves it
    const u32 result = call_pointer(game, getter.function, {getter.object, index, getter_base, getter_tag}).v0;
    // The setter is resolved on the getter's result, before the conversion call (it reads memory the call may change).
    // The v0 / v1 the asm leaves here are not modelled: the conversion `jal` below overwrites both.
    const u32 setter_tag = word(game, invoker + 0x28u);
    const u32 setter_base = word(game, invoker + 0x24u);
    const MemberTarget setter = resolve_member(game, result, setter_base, setter_tag);
    if (float_value) {
        const float converted = call_address(game, convert, {value_argument}).f0;
        ;  // $t9, as the `jr $t9` correctness of the tail call expects
        const float setter_value = converted;
             // mov.s $f12, $f0
        frame.close();
        call_address(game, setter.function, {setter.object}, {setter_value});
    } else {
        const u32 converted = call_address(game, convert, {value_argument}).v0;
        frame.close();
        call_address(game, setter.function, {setter.object, converted});
    }
}

} // namespace

GT_FUNCTION(0x08B8CDC4u, Class_08CBE938_invoke_member_function, Void, (Game &game, Ptr<Object_08B8CDC4> invoker, Ptr<Object_08B8CDC4_1> index_source, u32 value_argument)) {
    invoke_member_void(game, invoker, index_source, value_argument, 0x08B8C5D4u, true);
}

GT_FUNCTION(0x08BF2A78u, Class_08CCE330_invoke_member, Word, (Game &game, Ptr<Object_08BF2A78> invoker, Ptr<Object_08BF2A78_1> index_source, u32 value_argument)) {
    return invoke_member(game, invoker, index_source, value_argument, 0x08B8C590u, false);
}

} // namespace gt::game
