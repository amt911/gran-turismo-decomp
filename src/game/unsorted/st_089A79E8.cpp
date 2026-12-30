// Structured rewrites of functions from 089A79E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08BFF624(self); when the object it returns has no word at +0x14, tail-calls 0x0897D66C with self + 0x38.
// v0 stays the object the first call answered on both paths.
GT_FUNCTION(0x089BCC58u, mNode_property_map, Word, (Game &game, Ptr<mNode> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089BCC58_answer> answer = get_mnode_property_map(game);
        if (answer->f14 != 0u) return answer;  // v0 stays the object the call answered
    }
    return func_0897D66C(game);
}

// Calls 0x08BFFCE4(self); when the object it returns has no word at +0x14, tail-calls 0x089E2EE4(self).
// v0 stays the object the first call answered on both paths.
GT_FUNCTION(0x089C063Cu, mMovieFace_property_map, Word, (Game &game, Ptr<Object_089BE884> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089C063C_answer> answer = get_movie_face_property_map(game);
        if (answer->f14 != 0u) return answer;  // v0 stays the object the call answered
    }
    return mImageFace_property_map(game, pointer_cast<Object_089E1F4C>(self));
}

} // namespace gt::game
