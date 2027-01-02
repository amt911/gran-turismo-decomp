// Structured rewrites of functions from 08B439A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B439A4 {

using namespace gt::game::structured;

} // namespace st_08B439A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B439A4;

// Finds the id with the largest key in the list of the object's +0x8DC block; when virtual +0x90 returns that id, goes on to 0x08B437C0.
GT_FUNCTION(0x08B439A4u, refresh_handles_if_top_ranked, Void, (Game &game, Ptr<Object_08B08450> object)) {
    {
        GT_FRAME(0x10u);
        u32 best_id = 0u;
        u32 answer = 0u;
        Ptr<Object_08B439A4_node> node = func_08B3F3C8(game, address_of(object->slot_map));
        if (node == 0u) {
            answer = call_virtual(game, object, 0x90u, {object}).v0;
        } else {
            u32 best_key = 0u;
            u32 candidate = 0u;
            Ptr<Object_08B439A4_item> item = 0u;
            do {
                item = node->f0;
                const u32 key = item->key;
                node = node->next;
                if (best_key < key) {
                    candidate = item->candidate;
                    best_key = key;
                }
            } while (node != 0u);
            best_id = candidate;
            // The scan's registers are still the second to fourth arguments of the virtual.
            answer = call_virtual(game, object, 0x90u, {object, item, best_key, candidate}).v0;
        }
        if (answer != best_id) return;
    }
    refresh_registration_handles(game, object);
}

// Builds a request on the stack from a1-a3 and hands it, with a local address, to the virtual +0xB0 of the object a0.
GT_FUNCTION(0x08B48258u, send_request_with_blank_address, Void, (Game &game, Ptr<Object_08B48258> object, u32 first, Ptr<u8> second, u32 third)) {
    GT_FRAME(0x570u);
    GT_LOCAL(Object_08B3F7CC, address, 0u);
    const u32 request = frame.at(0x18u);
    func_08B47AB8(game, request);
    put(game, frame.at(0x2Cu), first);
    set_payload(game, request, second, third);
    reset_record_2(game, &address);
    const Ptr<Object_08B48258_table> table = object->f0;
    const u32 method = table->method;
    const u32 data = get_data_with_optional_size(game, request, 0u);
    const u32 size = func_08B47BB4(game, request);
    // v0 is still the size when the virtual starts, which an empty one gives back.
    call_address(game, method, {object, address_of(address), data, size});
    func_08B47ACC(game);
}

} // namespace gt::game
