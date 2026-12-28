// Functions that share the helpers of this file.
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kEmptyString = 0x08D74FDCu;
constexpr u32 kPropertyBase = 0x08CCD990u;

// Releases the string data at `data` unless it is the shared empty one.
void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
}

// Builds a string property at `descriptor` from `text`, calling virtual +8 of `visitor`.
void visit_string(Game &game, u32 visitor, u32 text, u32 descriptor, bool vtable_in_a3 = false) {
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, text, kEmptyString);
    put(game, descriptor, 0x08CCD9D8u);
    put(game, descriptor + 0xCu, text);
    const u32 target = word(game, word(game, visitor) + 0x8u);
    if (vtable_in_a3) {
        call_pointer(game, target, {visitor, descriptor, kEmptyString, word(game, visitor)});
    } else {
        high_word_before(game, kEmptyString);
        call_pointer(game, target, {visitor, descriptor, word(game, visitor)});
    }
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
}

} // namespace

// func_089859B8: a string property into the name +0x30, flag +0xC4 set.
GT_FUNCTION(0x089859B8u, func_089859B8, Void, (Game &game, Ptr<Object_089859B8> self, u32 visitor)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(4u);
    visit_string(game, visitor, text, frame.at(8u));
    func_08B855E0(game, address_of(self->f30), text);
    self->fC4 = 1u;
    release_string(game, word(game, text));
}

// func_089A5F94(this, visitor): a string property looked up (func_08B20A54) in a table built from
// 0x08C8C55C (func_08B20920); the result goes to +0x120.
GT_FUNCTION(0x089A5F94u, func_089A5F94, Void, (Game &game, Ptr<Object_089A5F94> self, u32 visitor)) {
    Frame frame(game, 0x40u);
    visit_string(game, visitor, frame.at(4u), frame.at(16u), true);
    func_08B20920(game, frame.at(8u), 0x08C8C55Cu);
    const u32 found = func_08B20A54(game, frame.at(8u), word(game, frame.at(4u)), 0u);
    self->f120 = found;
    release_string(game, word(game, frame.at(4u)));
}

// func_089BDF98(this, visitor): a string property made a value (func_08A69654) stored at +0x58
// (func_08A6A23C).
GT_FUNCTION(0x089BDF98u, func_089BDF98, Void, (Game &game, Ptr<Object_089BDF98> self, u32 visitor)) {
    Frame frame(game, 0x40u);
    visit_string(game, visitor, frame.at(8u), frame.at(12u));
    func_08A69654(game, frame.at(4u), frame.at(8u));
    func_08A6A23C(game, address_of(self->f58), frame.at(4u));
    func_08A69D68(game, frame.at(4u));
    release_string(game, word(game, frame.at(8u)));
}

// func_089F4E00(this, visitor): a string property (visit_string) made a path (func_089ECF44) and handed to
// func_089F2F68(this, &path).
GT_FUNCTION(0x089F4E00u, func_089F4E00, Void, (Game &game, Ptr<Object_089F2F68> self, u32 visitor)) {
    Frame frame(game, 0x40u);
    visit_string(game, visitor, frame.at(8u), frame.at(12u));
    func_089ECF44(game, frame.at(4u), visitor, frame.at(8u));
    func_089F2F68(game, self, frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
    release_string(game, word(game, frame.at(8u)));
}

} // namespace gt::game
