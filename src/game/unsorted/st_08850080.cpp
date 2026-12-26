// Structured rewrites of functions from 08850080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850080 {

using namespace gt::game::structured;

namespace {

// Takes the temporary holder that 0x088547C4 builds from `source` in the slot `handle`, asks 0x08854678 about its object and
// destroys the holder.
static u32 member_of_source_306(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 source) {
    call(rt, ctx, 0x088547C4u, {handle, source});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 member = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    return member;
}

// The two 0x30-byte records from `records` on, each handed to 0x08897B8C.
static void visit_record_pair_306(Runtime &rt, AllegrexContext &ctx, u32 records) {
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08897B8Cu, {records + i * 0x30u});
}

} // namespace

} // namespace st_08850080
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08850080;

// Copies the 0x60-byte text at +0x1E8 of the object found from a1, converts the copy into a string held in `text` (a0),
// and increments the counter at 0x08CE2CEC, which it returns.
GT_FUNCTION(0x08850080u, adhoc_init_04B808_getSettingInfoRacingModify, Word, (Game &game, u32 text, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
    const u32 object = func_088A5D0C(game, member);
    const u32 buffer = func_08B2B5E0(game, 0x60u);
    u32 from = object + 0x1E8u;
    u32 to = buffer;
    const u32 end = object + 0x248u;
    do {
        const u32 first = word(game, from);
        const u32 second = word(game, from + 4u);
        const u32 third = word(game, from + 8u);
        const u32 fourth = word(game, from + 0xCu);
        put(game, to, first);
        put(game, to + 4u, second);
        put(game, to + 8u, third);
        put(game, to + 0xCu, fourth);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    func_08A52AB8(game, frame.at(0u), word(game, 0x08CE2D00u), buffer, 0xFFFFFFFFu, 0x0884F734u, 0u);
    const u32 line = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, line);
    gt_core_holder_destroy(game, frame.at(0u));
    const u32 counter = word(game, 0x08CE2CECu) + 1u;
    put(game, 0x08CE2CECu, counter);
    return counter;
}

// Accessor of the halfword at +0x118 of a block: with a2 > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
GT_FUNCTION(0x088536DCu, func_088536DC, Word, (Game &game, u32 text, u32 source, u32 a2, u32 holder)) {
    u32 result = 0u;
    const bool write = signed_of(a2) > 0;
    Frame frame(game, 0x20u);
    if (write) {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(8u), source);
        const u32 storage = CarParameter_selected_block_address(game, member);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0; result = value;
        put16(game, storage + 0x118u, value);
    } else {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
        const u32 storage = func_088A65E8(game, member);
        adhoc_new_integer_object(game, frame.at(0u), u16_at(game, storage + 0x118u));
        const u32 built = word(game, frame.at(0u));
        if (text != frame.at(0u)) gt_core_holder_reset(game, text, built);
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    return result;
}

// Accessor of the halfword at +0x11C of a block: with a2 > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
GT_FUNCTION(0x088538E4u, func_088538E4, Word, (Game &game, u32 text, u32 source, u32 a2, u32 holder)) {
    u32 result = 0u;
    const bool write = signed_of(a2) > 0;
    Frame frame(game, 0x20u);
    if (write) {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(8u), source);
        const u32 storage = CarParameter_selected_block_address(game, member);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0; result = value;
        put16(game, storage + 0x11Cu, value);
    } else {
        const u32 member = member_of_source_306(game.rt, game.ctx, frame.at(4u), source);
        const u32 storage = func_088A65E8(game, member);
        adhoc_new_integer_object(game, frame.at(0u), u16_at(game, storage + 0x11Cu));
        const u32 built = word(game, frame.at(0u));
        if (text != frame.at(0u)) gt_core_holder_reset(game, text, built);
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    return result;
}

// Puts into the holder a0 a new float object with the weight over power of the car parameter found from a1.
GT_FUNCTION(0x08856E5Cu, MCarParameter_getPWR, Word, (Game &game, u32 target, u32 source)) {
    Frame frame(game, 0x30u);
    func_088547C4(game, frame.at(4u), source);
    const u32 owner = word(game, frame.at(4u));
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_08854678(game, owner);
    const float power = CarParameter_pwr(game, object);
    gt_core_holder_destroy(game, frame.at(4u));
    adhoc_new_float_object(game, frame.at(0u), power);
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Constructor of the object a0: vtable 0x08CBD238, an 8-byte member at +0x14 built from a1 and the byte a2, and at +0x18
// the address of the static 0x08D751E8, which is initialised the first time.
GT_FUNCTION(0x08857E1Cu, func_08857E1C, Void, (Game &game, u32 self, u32 count, u32 a2)) {
    const u32 mode = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CBD238u);
    const u32 member = static_cast<u32>(func_08B62344(game, 8u));
    func_088A7B3C(game, member, count, mode);
    put(game, self + 0x14u, member);
    const s32 initialised = s8_at(game, 0x08D751E0u);
    if (initialised != 0) {
    } else if (static_cast<u32>(func_08B6441C(game, 0x08D751E0u)) != 0u) {
        put(game, 0x08D751E8u, 0x08CBF2D8u);
        func_08B64494(game, 0x08D751E0u);
    }
    put(game, self + 0x18u, 0x08D751E8u);
}

// Destructor of the object a0 (vtable 0x08CBD128): releases the member at +0x18 through its first virtual function, runs
// the base destructor and frees the block through 0x08A5BC54.
GT_FUNCTION(0x08858A54u, func_08858A54, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBD128u);
        const u32 member = word(game, self + 0x18u);
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, word(game, self + 0x14u)});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Stores a2 at +0x18 of record a1 (0x188 bytes each) of the table held by a0; returns the record.
GT_FUNCTION(0x0885C0E8u, RaceOperator_set_account_point, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 table = word(game, a0);
    const u32 record = word(game, table) + a1 * 0x188u;
    put(game, record + 0x18u, a2);
}

// Returns the word at +0x18 of record a1 (0x188 bytes each) of the table held by a0.
GT_FUNCTION(0x0885C110u, RaceOperator_get_account_point, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0);
    const u32 record = word(game, table) + a1 * 0x188u;
    return word(game, record + 0x18u);
}

// Dispatches record a1 of the table held by a0, with a2: to 0x0885DD1C when its word +0x1C is -1 or its byte +0x15 is set,
// otherwise to 0x0885EC8C (0x0885E4D0 answers 4 or 5) or 0x0885EC80.
GT_FUNCTION(0x0885C978u, func_0885C978, Void, (Game &game, u32 holder, u32 index, u32 value)) {
    u32 table = 0u;
    u32 record = 0u;
    u32 key = 0u;
    bool direct = true;
    bool special = false;
    {
        Frame frame(game, 0x10u);
        table = word(game, holder);
        record = word(game, table) + index * 0x188u;
        key = word(game, record + 0x1Cu);
        if (key == 0xFFFFFFFFu) {
        } else {
            const u32 busy = u8_at(game, record + 0x15u);
            if (busy == 0u) {
                direct = false;
                special = func_0885E4D0(game, word(game, holder + 4u), key) - 4u < 2u;
            }
        }
    }
    if (direct) {
        func_0885DD1C(game, record, value);
    } else if (special) {
        func_0885EC8C(game, word(game, holder + 4u), key, value);
    } else {
        func_0885EC80(game, word(game, holder + 4u), key, value);
    }
}

// Walks the 0x188-byte records of the table held by a0 and finishes the pending ones, then waits (0x08B2E2B8) and hands the
// table's word +0x10 to 0x0885E6E0; returns what 0x088622CC answered.
GT_FUNCTION(0x0885CF00u, func_0885CF00, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    if (s32_at(game, word(game, self) + 4u) > 0) {
        u32 index = 0u;
        do {
            const u32 record = word(game, word(game, self)) + index * 0x188u;
            if (u8_at(game, record + 0x16u) != 0u && u8_at(game, record + 0x17u) == 0u) {
                if (s8_at(game, record + 4u) == 0) {
                    gt_libc_sprintf(game, frame.at(0u), 0x08C9F57Cu, index);
                    func_0885D480(game, record, frame.at(0u));
                }
                if (func_08862150(game, word(game, self + 4u), index) == 0u) func_0885D5E0(game, record);
            }
            ++index;
        } while (signed_of(index) < s32_at(game, word(game, self) + 4u));
    }
    func_08B2E2B8(game, 0x000493E0u);
    const u32 answer = func_088622CC(game, word(game, self + 4u));
    const u32 table = word(game, self);
    func_0885E6E0(game, word(game, self + 4u), 0u, word(game, table + 0x10u));
    return answer;
}

// Resets the block a0: clears +0x4C, resets the two members at +0x50 and +0x120 and visits their record pairs, then goes on
// to 0x0885D5E0.
GT_FUNCTION(0x0885D720u, func_0885D720, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x4Cu, 0u);
        func_088A79AC(game, self + 0x50u, 0u);
        visit_record_pair_306(game.rt, game.ctx, self + 0x58u);
        visit_record_pair_306(game.rt, game.ctx, self + 0xB8u);
        func_088A79AC(game, self + 0x120u, 0u);
        visit_record_pair_306(game.rt, game.ctx, self + 0x128u);
    }
    func_0885D5E0(game, self);
}

} // namespace gt::game
