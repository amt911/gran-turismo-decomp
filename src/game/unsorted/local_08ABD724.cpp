// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the chain starting at head into the array at out; returns the count.
u32 copy_chain(Game &game, u32 out, u32 head) {
    u32 count = 0u;
    u32 node = word(game, head);
    if (s32_at(game, node + 8u) < 0) node = 0u;
    while (node != 0u) {
        put(game, out, node);
        count += 1u;
        out += 4u;
        node = word(game, node + 4u);
        if (s32_at(game, node + 8u) < 0) node = 0u;
    }
    return count;
}

// Calls base(self, a1), then stores a2 at self + offset and the vtable at self; returns the vtable.
u32 base_then_stores(Game &game, void (*base)(Game &, u32, u32), u32 vtable, u32 self, u32 other, u32 value, u32 offset) {
    GT_FRAME(0x10u);
    base(game, self, other);
    put(game, self + offset, value);
    put(game, self, vtable);
    return vtable;
}

} // namespace

// Calls 0x08ABD78C, then 0x08B0E9B8 (with a0 = 0). Returns the pair (v0, v1) of the smaller result: the second call's
// result replaces the first when its v1 is lower, or equal with a lower v0 (unsigned compares).
GT_FUNCTION(0x08ABD724u, get_lower_of_two_results, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    const u64 first = func_08ABD78C(game);
    const u64 second = func_08B0E9B8(game, 0u);
    u32 low = static_cast<u32>(first);
    u32 high = static_cast<u32>(first >> 32);
    const u32 otherLow = static_cast<u32>(second);
    const u32 otherHigh = static_cast<u32>(second >> 32);
    const bool keepFirst = otherHigh < high || (otherHigh == high && otherLow < low);
    if (!keepFirst) {
        low = otherLow;
        high = otherHigh;
    }
    return pair(low, high);
}

// Copies the chain at the global 0x08D40638 into the array at out; returns the count.
GT_FUNCTION(0x08ADB39Cu, copy_chain_to_array, Word, (Game &game, Ptr<u32> out)) {
    return copy_chain(game, out, table_08D40638);
}

// Copies the chain at the global 0x08D4067C into the array at out; returns the count.
GT_FUNCTION(0x08ADE268u, copy_chain_to_array_2, Word, (Game &game, Ptr<u32> out)) {
    return copy_chain(game, out, &g_record_chain_head);
}

// Calls 0x08B84BF4(self, a1), then stores a2 at self + 0x10 and 0x08CB6AF8 at self; returns the vtable.
GT_FUNCTION(0x08B84C84u, Class_08CB6AF8_construct, Word, (Game &game, u32 self, u32 other, u32 value)) {
    return base_then_stores(game, with_words<Class_08CB6B10_construct>, methods_08CB6AF8, self, other, value, 0x10u);
}

// Calls 0x08B84E14(self, a1), then stores a2 at self + 0x10 and 0x08CB6B28 at self; returns the vtable.
GT_FUNCTION(0x08B84E84u, Class_08CB6B28_construct, Word, (Game &game, u32 self, u32 other, u32 value)) {
    return base_then_stores(game, with_words<Class_08CB6B40_construct>, methods_08CB6B28, self, other, value, 0x10u);
}

// Calls 0x08B84E44(self, a1), then stores a2 at self + 0x10 and 0x08CB6B58 at self; returns the vtable.
GT_FUNCTION(0x08B84ED4u, Class_08CB6B58_construct, Word, (Game &game, u32 self, u32 other, u32 value)) {
    return base_then_stores(game, with_words<Class_08CB6B70_construct>, methods_08CB6B58, self, other, value, 0x10u);
}

// Calls 0x08B88C94(self, a1), then stores a2 at self + 0x10 and 0x08CBCD48 at self; returns the vtable.
GT_FUNCTION(0x08B88CD4u, Class_08CBCD48_construct, Word, (Game &game, u32 self, u32 other, u32 value)) {
    return base_then_stores(game, with_words<Class_08CBCD60_construct>, methods_08CBCD48, self, other, value, 0x10u);
}

} // namespace gt::game
