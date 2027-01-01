// Structured rewrites of functions from 08B44F40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/types/08B4.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Dispatches the record at word(object + 0x10) for self: unless the entry from 0x08B47B28 belongs to another owner (virtual +0x90),
// calls the handler for the record's id +0x14. Then, with virtual +0xA0 nonzero and the entry live, finishes through 0x08B42A90 or 0x08B411D4.
GT_FUNCTION(0x08B456D0u, dispatch_message, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B456D0_1> object)) {
    u32 result = 0u;
    Ptr<Object_08B47B28> record = 0u;
    Ptr<Object_08B456D0_entry> entry = 0u;
    u32 next = 0u;
    {
        GT_FRAME(0x20u);
        record = object->f10;
        entry = func_08B47B28(game, record, 0u);
        bool dispatch = true;
        if (entry->f0 != 0u) {
            const u32 handle = entry->f4;
            if (handle != 0xFFFFFFFFu) dispatch = handle == call_virtual(game, self, 0x90u, {self}).v0;
        }
        if (dispatch) {
            u32 handler = 0u;
            bool lookup_only = false;
            switch (record->message_type) {
            case 1u: handler = 0x08B4135Cu; break;
            case 2u: handler = 0x08B42850u; break;
            case 3u: handler = 0x08B43FC8u; break;
            case 4u: handler = 0x08B40D30u; break;
            case 5u: handler = 0x08B4257Cu; break;
            case 6u: lookup_only = true; break;
            case 7u: handler = 0x08B4173Cu; break;
            case 8u: handler = 0x08B44E64u; break;
            case 9u: handler = 0x08B434D0u; break;
            case 0x0Au: handler = 0x08B4341Cu; break;
            case 0x2711u: lookup_only = true; break;
            case 0x2712u: handler = 0x08B413F0u; break;
            case 0x2713u: handler = 0x08B40C48u; break;
            case 0x2714u: handler = 0x08B40B7Cu; break;
            case 0x2715u: handler = 0x08B436DCu; break;
            case 0x4E21u: handler = 0x08B441C4u; break;
            case 0x4E22u: handler = 0x08B40C18u; break;
            case 0x4E23u: handler = 0x08B40D54u; break;
            case 0x4E24u: handler = 0x08B44C10u; break;
            case 0x4E25u: handler = 0x08B42060u; break;
            case 0x4E26u: handler = 0x08B41320u; break;
            case 0x4E27u: handler = 0x08B452ECu; break;
            case 0x4E28u: handler = 0x08B42100u; break;
            case 0x4E29u: handler = 0x08B41834u; break;
            case 0x4E2Au: handler = 0x08B416B0u; break;
            case 0x4E2Bu: handler = 0x08B40BE0u; break;
            case 0x4E2Cu: handler = 0x08B40BA8u; break;
            default: break;
            }
            if (handler != 0u) {
                const u32 context = object->context;
                const u32 found = func_08B47B28(game, record, 0u);
                // t1 is not set: it is passed on as it stands
                call_pointer(game, handler, {self, object, context, found, record->answer});
            } else if (lookup_only) {
                func_08B47B28(game, record, 0u);
            }
        }
        if ((result = call_virtual(game, self, 0xA0u, {self}).v0) == 0u) return result;
        if (entry->f0 == 0u) return 0xFFFFFFFFu;
        next = entry->f4;
        entry->f0 = 0u;
    }
    if (next != 0xFFFFFFFFu) {
        return send_to_entry_by_key(game, self, next, record->message_type, entry, record->answer, 1u);
    }
    return send_command_to_entries(game, self, record->message_type, address_of(entry->f0), record->answer, 0u, 1u, record->answered, record->tag);
}

// owner holds a function at +4 and its value at +8; a1/a2/a3 fill a block in the frame (a3 as a halfword at +8). With a function and a
// non-zero halfword: builds a buffer (0x08B47AB8, 0x08B47C00), calls the function with the block and the value, then 0x08B47ACC.
GT_FUNCTION(0x08B47F3Cu, invoke_callback_with_buffer, Void, (Game &game, Ptr<Object_08B47F3C> owner, u32 argument1, u32 argument2, u32 argument3)) {
    GT_FRAME(0x560u);
    const u32 function = owner->function;
    if (function == 0u) return;
    GT_LOCAL(Object_0880D054_2, buffer, 0x18u);
    put(game, frame.at(0xCu), argument1);
    put(game, frame.at(4u), argument2);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(0x10u), 0u);
    put16(game, frame.at(8u), argument3);
    if ((argument3 & 0xFFFFu) == 0u) return;
    func_08B47AB8(game, &buffer.buffer[0]);
    const u32 length = u16_at(game, frame.at(8u));
    if (load_from_bytes(game, &buffer, word(game, frame.at(4u)), length) != 0u) {
        const u32 value = owner->f8;
        const u32 target = owner->function;
        put(game, frame.at(0x10u), address_of(buffer));
        call_pointer(game, target, {frame.at(0u), value});
    }
    func_08B47ACC(game);
}

} // namespace gt::game
