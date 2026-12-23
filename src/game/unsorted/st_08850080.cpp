// Structured rewrites of functions from 08850080 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Copies the 0x60-byte text at +0x1E8 of the object found from a1, converts the copy into a string held in `text` (a0),
// and increments the counter at 0x08CE2CEC, which it returns.
void func_08850080(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = member_of_source_306(rt, ctx, frame.at(4u), source);
    const u32 object = call(rt, ctx, 0x088A5D0Cu, {member});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {0x60u});
    u32 from = object + 0x1E8u;
    u32 to = buffer;
    const u32 end = object + 0x248u;
    do {
        const u32 first = word(rt, from);
        const u32 second = word(rt, from + 4u);
        const u32 third = word(rt, from + 8u);
        const u32 fourth = word(rt, from + 0xCu);
        put(rt, to, first);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put(rt, to + 0xCu, fourth);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    call(rt, ctx, 0x08A52AB8u, {frame.at(0u), word(rt, 0x08CE2D00u), buffer, 0xFFFFFFFFu, 0x0884F734u, 0u});
    const u32 line = word(rt, frame.at(0u));
    if (text != frame.at(0u)) call(rt, ctx, guest::holder_reset, {text, line});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    const u32 counter = word(rt, 0x08CE2CECu) + 1u;
    put(rt, 0x08CE2CECu, counter);
    give(ctx, counter);
}

// Accessor of the halfword at +0x118 of a block: with a2 > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
void func_088536DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const bool write = signed_of(argument(ctx, 2)) > 0;
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (write) {
        const u32 member = member_of_source_306(rt, ctx, frame.at(8u), source);
        const u32 storage = call(rt, ctx, guest::selected_block_address, {member});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put16(rt, storage + 0x118u, value);
    } else {
        const u32 member = member_of_source_306(rt, ctx, frame.at(4u), source);
        const u32 storage = call(rt, ctx, 0x088A65E8u, {member});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), u16_at(rt, storage + 0x118u)});
        const u32 built = word(rt, frame.at(0u));
        if (text != frame.at(0u)) call(rt, ctx, guest::holder_reset, {text, built});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Accessor of the halfword at +0x11C of a block: with a2 > 0 it is set from the virtual +0x3C of the object held at a3,
// otherwise it is boxed as an integer object into the holder a0. a1 is what the block is found from.
void func_088538E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const bool write = signed_of(argument(ctx, 2)) > 0;
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (write) {
        const u32 member = member_of_source_306(rt, ctx, frame.at(8u), source);
        const u32 storage = call(rt, ctx, guest::selected_block_address, {member});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put16(rt, storage + 0x11Cu, value);
    } else {
        const u32 member = member_of_source_306(rt, ctx, frame.at(4u), source);
        const u32 storage = call(rt, ctx, 0x088A65E8u, {member});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), u16_at(rt, storage + 0x11Cu)});
        const u32 built = word(rt, frame.at(0u));
        if (text != frame.at(0u)) call(rt, ctx, guest::holder_reset, {text, built});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Puts into the holder a0 a new float object with the weight over power of the car parameter found from a1.
void func_08856E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088547C4u, {frame.at(4u), source});
    const u32 owner = word(rt, frame.at(4u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 object = call(rt, ctx, 0x08854678u, {owner});
    const float power = call_float(rt, ctx, guest::pwr, {object});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {power});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Puts into the holder a0 a new two-element array whose elements are the two values 0x088A60A8 and 0x088A60C8 give for the
// object found from a1.
void func_08857798(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088547C4u, {frame.at(8u), source});
    const u32 owner = word(rt, frame.at(8u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 member = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0xCu), 2u});

    const u32 first_element = word(rt, word(rt, frame.at(0xCu)) + 0x14u);
    const u32 first_value = call(rt, ctx, 0x088A60A8u, {member});
    call(rt, ctx, guest::new_integer_object, {frame.at(4u), first_value});
    if (first_element != frame.at(4u)) call(rt, ctx, guest::holder_reset, {first_element, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

    const u32 second_element = word(rt, word(rt, frame.at(0xCu)) + 0x14u) + 4u;
    const u32 second_value = call(rt, ctx, 0x088A60C8u, {member});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), second_value});
    if (second_element != frame.at(0u)) call(rt, ctx, guest::holder_reset, {second_element, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});

    if (output != frame.at(0xCu)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(0xCu))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
}

// Constructor of the object a0: vtable 0x08CBD238, an 8-byte member at +0x14 built from a1 and the byte a2, and at +0x18
// the address of the static 0x08D751E8, which is initialised the first time.
void func_08857E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 mode = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBD238u);
    const u32 member = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x088A7B3Cu, {member, count, mode});
    put(rt, self + 0x14u, member);
    const s32 initialised = s8_at(rt, 0x08D751E0u);
    if (initialised != 0) {
        give(ctx, 0x08D70000u);
    } else if (call(rt, ctx, 0x08B6441Cu, {0x08D751E0u, 0u}) != 0u) {
        put(rt, 0x08D751E8u, 0x08CBF2D8u);
        give(ctx, 0x08CBF2D8u);
        call(rt, ctx, 0x08B64494u, {0x08D751E0u, 0x08D70000u});
    }
    put(rt, self + 0x18u, 0x08D751E8u);
}

// Destructor of the object a0 (vtable 0x08CBD128): releases the member at +0x18 through its first virtual function, runs
// the base destructor and frees the block through 0x08A5BC54.
void func_08858A54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBD128u);
        give(ctx, 0x08CBD128u);
        const u32 member = word(rt, self + 0x18u);
        if (member != 0u) {
            call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Stores a2 at +0x18 of record a1 (0x188 bytes each) of the table held by a0; returns the record.
void func_0885C0E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 record = word(rt, table) + argument(ctx, 1) * 0x188u;
    put(rt, record + 0x18u, argument(ctx, 2));
    give(ctx, record);
}

// Returns the word at +0x18 of record a1 (0x188 bytes each) of the table held by a0.
void func_0885C110(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 record = word(rt, table) + argument(ctx, 1) * 0x188u;
    give(ctx, word(rt, record + 0x18u));
}

// Dispatches record a1 of the table held by a0, with a2: to 0x0885DD1C when its word +0x1C is -1 or its byte +0x15 is set,
// otherwise to 0x0885EC8C (0x0885E4D0 answers 4 or 5) or 0x0885EC80.
void func_0885C978(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 table = 0u;
    u32 record = 0u;
    u32 key = 0u;
    bool direct = true;
    bool special = false;
    {
        GuestFrame frame(ctx, 0x10u);
        table = word(rt, holder);
        record = word(rt, table) + index * 0x188u;
        key = word(rt, record + 0x1Cu);
        if (key == 0xFFFFFFFFu) {
            give(ctx, 0xFFFFFFFFu);
        } else {
            const u32 busy = u8_at(rt, record + 0x15u);
            give(ctx, busy);
            if (busy == 0u) {
                direct = false;
                special = call(rt, ctx, 0x0885E4D0u, {word(rt, holder + 4u), key, value, table}) - 4u < 2u;
                give(ctx, special ? 1u : 0u);
            }
        }
    }
    if (direct) {
        tail_call(ctx, 0x0885DD1Cu, {record, value, value, table});
    } else if (special) {
        tail_call(ctx, 0x0885EC8Cu, {word(rt, holder + 4u), key, value});
    } else {
        tail_call(ctx, 0x0885EC80u, {word(rt, holder + 4u), key, value});
    }
}

// Walks the 0x188-byte records of the table held by a0 and finishes the pending ones, then waits (0x08B2E2B8) and hands the
// table's word +0x10 to 0x0885E6E0; returns what 0x088622CC answered.
void func_0885CF00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (s32_at(rt, word(rt, self) + 4u) > 0) {
        u32 index = 0u;
        do {
            const u32 record = word(rt, word(rt, self)) + index * 0x188u;
            if (u8_at(rt, record + 0x16u) != 0u && u8_at(rt, record + 0x17u) == 0u) {
                if (s8_at(rt, record + 4u) == 0) {
                    call(rt, ctx, guest::sprintf, {frame.at(0u), 0x08C9F57Cu, index});
                    call(rt, ctx, 0x0885D480u, {record, frame.at(0u)});
                }
                if (call(rt, ctx, 0x08862150u, {word(rt, self + 4u), index}) == 0u) call(rt, ctx, 0x0885D5E0u, {record});
            }
            ++index;
        } while (signed_of(index) < s32_at(rt, word(rt, self) + 4u));
    }
    call(rt, ctx, 0x08B2E2B8u, {0x000493E0u});
    const u32 answer = call(rt, ctx, 0x088622CCu, {word(rt, self + 4u)});
    const u32 table = word(rt, self);
    call(rt, ctx, 0x0885E6E0u, {word(rt, self + 4u), 0u, word(rt, table + 0x10u)});
    give(ctx, answer);
}

// Resets the block a0: clears +0x4C, resets the two members at +0x50 and +0x120 and visits their record pairs, then goes on
// to 0x0885D5E0.
void func_0885D720(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x4Cu, 0u);
        call(rt, ctx, 0x088A79ACu, {self + 0x50u, 0u});
        visit_record_pair_306(rt, ctx, self + 0x58u);
        visit_record_pair_306(rt, ctx, self + 0xB8u);
        call(rt, ctx, 0x088A79ACu, {self + 0x120u, 0u});
        visit_record_pair_306(rt, ctx, self + 0x128u);
    }
    tail_call(ctx, 0x0885D5E0u, {self});
}

} // namespace st_08850080
} // namespace gt::game

GT_DECOMP(0x08850080u, gt::game::st_08850080::func_08850080, gt::ReturnKind::Word);
GT_DECOMP(0x088536DCu, gt::game::st_08850080::func_088536DC, gt::ReturnKind::Word);
GT_DECOMP(0x088538E4u, gt::game::st_08850080::func_088538E4, gt::ReturnKind::Word);
GT_DECOMP(0x08856E5Cu, gt::game::st_08850080::func_08856E5C, gt::ReturnKind::Word);
GT_DECOMP(0x08857798u, gt::game::st_08850080::func_08857798, gt::ReturnKind::Word);
GT_DECOMP(0x08857E1Cu, gt::game::st_08850080::func_08857E1C, gt::ReturnKind::Word);
GT_DECOMP(0x08858A54u, gt::game::st_08850080::func_08858A54, gt::ReturnKind::Word);
GT_DECOMP(0x0885C0E8u, gt::game::st_08850080::func_0885C0E8, gt::ReturnKind::Word);
GT_DECOMP(0x0885C110u, gt::game::st_08850080::func_0885C110, gt::ReturnKind::Word);
GT_DECOMP(0x0885C978u, gt::game::st_08850080::func_0885C978, gt::ReturnKind::Word);
GT_DECOMP(0x0885CF00u, gt::game::st_08850080::func_0885CF00, gt::ReturnKind::Word);
GT_DECOMP(0x0885D720u, gt::game::st_08850080::func_0885D720, gt::ReturnKind::Word);
