// Structured rewrites of functions from 08916D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08916D48 {

using namespace gt::game::structured;

} // namespace st_08916D48
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08916D48;

// (a0 = object): tail-calls the virtual slot +0x44 of the object's vtable with the same arguments.
GT_FUNCTION(0x089260C8u, func_089260C8, Word, (Game &game, Ptr<Object_089260C8> object)) {
    const Ptr<Object_089260C8_table> table = object->table_pointer;
    low_word_before(game, table);
    return call_address(game, table->call_target, {object}).v0;
}

// 0x089277B4() answers an object; tail-calls its virtual slot +8 with the object.
GT_FUNCTION(0x089277BCu, forward_to_object_method, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    const Ptr<Object_089277BC_answer> object = func_089277B4(game, self);
    const Ptr<Object_089277BC_table> table = object->method_table;
    const u32 target = table->method_address;
    frame.close();
    return call_pointer(game, target, {object}).v0;
}

// Prepares the object a0 for a1 bytes with parameter a2: 0x08939F4C runs first; when word(a0 + 0x10) is zero the offset
// (a1 - a1 % 8 + 0x18) is stored at +0xC and a buffer of offset * a2 bytes is allocated (0x08B35DA0) into +0x10, with
// a1 at +4 and a2 at +8. Then 0x08939F54 and the tail call to 0x0893A2AC.
GT_FUNCTION(0x0893A31Cu, allocate_entry_buffer, Void, (Game &game, Ptr<Object_08939F4C> object, s32 length, u32 param)) {
    {
        GT_FRAME(0x10u);
        func_08939F4C(game, object);
        const u32 offset = static_cast<u32>(length - length % 8 + 0x18);
        if (object->key_low == 0u) {
            object->entry_stride = offset;
            const u32 buffer = static_cast<u32>(gt_libc_malloc(game, offset * param));
            object->key_low = buffer;
            object->entry_size = static_cast<u32>(length);
            object->entry_count = param;
        }
        func_08939F54(game, object);
    }
    reset_entry_values(game, object);
}

} // namespace gt::game
