// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// select_relocated_request_base / select_base_plus_request_2 / select_base_plus_request_3 share one body: the compared cases of the three (88 + a dense run of select_relocated_request_base: 367 cases, 8 changed memory) take the request == 0 answer and a few of the others; the coverage run lists the compare arms (c < b; request < b / c) as not taken in the five routes (checked against the asm by hand: they are the sltu pairs at 0x08C401F4-0x08C40220).
// Shared by select_relocated_request_base / select_base_plus_request_2 / select_base_plus_request_3 (the same code three times; a0 = a block of four words and a size, a1 = &request): request = a1[0]; zero answers 0. Otherwise with b = a0[0xC] and c = a0[8]: when b == 0 and a0[4] == 0 the answer is a0[0] + request; else
// the answer is (c < b ? (request < b ? a0[0] : a0[4]) : (request < c ? a0[4] : a0[0])) + request (unsigned compares). a1[0] receives the answer, v0 = it.
void select_base_plus_request(Game &game, u32 block, u32 request_ref) {
    const u32 request = word(game, request_ref);
    u32 answer = 0u;
    if (request != 0u) {
        const u32 b = word(game, block + 0xCu);
        if (b == 0u && word(game, block + 4u) == 0u) {
            answer = word(game, block) + request;
        } else {
            const u32 c = word(game, block + 8u);
            u32 base;
            if (c < b) {
                base = request < b ? word(game, block) : word(game, block + 4u);
            } else {
                base = request < c ? word(game, block + 4u) : word(game, block);
            }
            answer = base + request;
        }
    }
    put(game, request_ref, answer);
}

} // namespace

GT_FUNCTION(0x08C401C4u, select_relocated_request_base, Void, (Game &game, Ptr<Object_08C401C4> block, u32 request_ref)) {
    select_base_plus_request(game, block, request_ref);
}

GT_FUNCTION(0x08C40FA4u, select_base_plus_request_2, Void, (Game &game, Ptr<Object_08C401C4> block, u32 request_ref)) {
    select_base_plus_request(game, block, request_ref);
}

GT_FUNCTION(0x08C413DCu, select_base_plus_request_3, Void, (Game &game, Ptr<Object_08C401C4> block, u32 request_ref)) {
    select_base_plus_request(game, block, request_ref);
}

} // namespace gt::game
