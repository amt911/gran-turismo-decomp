// Structured rewrites of functions from 08924690 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08924690 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (callees store them and later read that stale
// stack); restored on exit.
struct KeptRegisters_r18 {
    AllegrexContext &ctx;
    u32 before[5];
    explicit KeptRegisters_r18(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 5u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r18() {
        for (unsigned i = 0u; i < 5u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r18(const KeptRegisters_r18 &) = delete;
    KeptRegisters_r18 &operator=(const KeptRegisters_r18 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

} // namespace st_08924690
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08924690;

// Returns the value paired with the key in argument 1 in the table of (key, value) pairs at 0x08CDDDAC (key -1 ends it);
// when the key is not there, the first pair's value.
GT_FUNCTION(0x0893641Cu, find_table_value_with_fallback, Word, (Game &game, u32, u32 key)) {
    const Ptr<Object_0893641C_table> table = &g_lookup_table_with_fallback;
    const u32 first_key = table->first_key;
    const u32 fallback = table->f4;
    if (first_key == 0xFFFFFFFFu) {
        return fallback;
    }
    u32 index = 0u;
    for (u32 entry_key = first_key; entry_key != key;) {
        ++index;
        entry_key = table[index].first_key;
        if (entry_key == 0xFFFFFFFFu) {
            return fallback;
        }
    }
    return table[index].f4;
}

} // namespace gt::game

