// Structured rewrites of functions from 0881F5CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F5CC_r319 {

using namespace gt::game::structured;

namespace {

// Puts the frame pointer ($fp = $sp) where callees save or read it, and gives the caller's back on the way out.
class FramePointer_r319 {
public:
    FramePointer_r319(AllegrexContext &ctx, u32 value) : ctx_(ctx), entry_(ctx.gpr[30]) { ctx.gpr[30] = value; }
    ~FramePointer_r319() { ctx_.gpr[30] = entry_; }

private:
    AllegrexContext &ctx_;
    u32 entry_;
};

// s0-s3 as the original holds them across its calls (callees spill them, and the spills can be copied out of the stack).
class CalleeSaved_r319 {
public:
    explicit CalleeSaved_r319(AllegrexContext &ctx) : ctx_(ctx) {
        for (u32 i = 0u; i < 4u; ++i) entry_[i] = ctx.gpr[16u + i];
    }
    ~CalleeSaved_r319() {
        for (u32 i = 0u; i < 4u; ++i) ctx_.gpr[16u + i] = entry_[i];
    }
    void set(u32 index, u32 value) { ctx_.gpr[16u + index] = value; }

private:
    AllegrexContext &ctx_;
    u32 entry_[4];
};

} // namespace

// Counts the cells of the table's rows (second argument: result array or 0) that pass the two name filters (third and
// fourth arguments); with a result, an entry is made for each such cell and the array of them is assigned to it.
void func_0881F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const bool want_named = (argument(ctx, 2) & 0xFFu) != 0u;
    const bool exclude_named = (argument(ctx, 3) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x60u);
    const u32 filler = frame.at(0u), array = frame.at(4u), entry = frame.at(8u);
    const u32 saved_result = frame.at(0x20u);
    const u32 capacity = word(rt, table + 8u);
    put(rt, saved_result, result);
    put(rt, frame.at(0x1Cu), capacity);
    put(rt, frame.at(0x24u), want_named ? 1u : 0u);
    call(rt, ctx, 0x08A98C1Cu, {array, capacity});
    const u32 rows = word(rt, table);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x14u), rows);
    if (signed_of(rows) > 0) {
        put(rt, frame.at(0x10u), 0u);
        for (s32 row = 0; row != s32_at(rt, frame.at(0x14u)); ++row) {
            const u32 row_offset = static_cast<u32>(row) * 0x22u;
            for (u32 column = 0u; column != 0x20u; ++column) {
                const u32 row_at = word(rt, table + 0x30u) + row_offset;
                const u32 kind = u8_at(rt, row_at + column + 2u) & 0xFu;
                if (kind == 0u) continue;
                const u32 id = u16_at(rt, row_at);
                bool pass = true;
                if (want_named) {
                    const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                    const u32 first_match = call(rt, ctx, 0x08937A60u, {0x08C98F20u, name});
                    const u32 second_match = call(rt, ctx, 0x08937A60u, {0x08C99284u, name});
                    pass = first_match != 0u && second_match == 0u;
                }
                if (exclude_named) {
                    const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                    if (call(rt, ctx, 0x08937A60u, {0x08C98F20u, name}) != 0u) continue;
                } else if (!pass) {
                    continue;
                }
                if (word(rt, saved_result) != 0u) {
                    call(rt, ctx, 0x0884CD28u, {entry, 0u, id, 0u, column, kind});
                    const s32 limit = s32_at(rt, frame.at(0x1Cu));
                    const s32 count = s32_at(rt, frame.at(0x18u));
                    const u32 holder = word(rt, array);
                    if (count < limit) {
                        const u32 slot = word(rt, word(rt, array) + 0x14u) + static_cast<u32>(count) * 4u;
                        if (slot != entry) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, entry)});
                    } else {
                        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
                        const u32 entries = holder + 0x14u;
                        const u32 finish = word(rt, entries + 4u);
                        if (finish == word(rt, entries + 8u)) {
                            call(rt, ctx, 0x08B8A03Cu, {entries, finish, entry});
                        } else if (finish != 0u) {
                            call(rt, ctx, 0x08A76ABCu, {finish, entry});
                            put(rt, entries + 4u, word(rt, entries + 4u) + 4u);
                        } else {
                            put(rt, entries + 4u, finish + 4u);
                        }
                    }
                    call(rt, ctx, guest::holder_destroy, {entry});
                }
                put(rt, frame.at(0x18u), word(rt, frame.at(0x18u)) + 1u);
            }
            put(rt, frame.at(0x10u), static_cast<u32>(row + 1));
        }
    }
    if (word(rt, saved_result) != 0u) {
        const u32 holder = word(rt, array);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 entries = holder + 0x14u;
        call(rt, ctx, 0x08A76AA0u, {filler});
        const u32 begin = word(rt, holder + 0x14u);
        const u32 finish = word(rt, entries + 4u);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 wanted = word(rt, frame.at(0x18u));
        if (wanted < size) {
            call(rt, ctx, 0x08B85798u, {entries, begin + wanted * 4u, finish});
        } else {
            call(rt, ctx, 0x08B85F30u, {entries, finish, wanted - size, filler});
        }
        call(rt, ctx, guest::holder_destroy, {filler});
        const u32 target = word(rt, saved_result);
        if (target != array) call(rt, ctx, guest::holder_reset, {target, word(rt, array)});
    }
    call(rt, ctx, guest::holder_destroy, {array});
    give(ctx, word(rt, frame.at(0x18u)));
}

// Constructor of the object `self`: base constructor, vtable, a 0x10-byte member at +0x18 (with a one-time global
// record at +0x1C) and its handle at +0x14.
void func_0882D758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}});
    CalleeSaved_r319 kept(ctx);
    kept.set(1u, 0x08CF0000u);
    kept.set(2u, self);
    call(rt, ctx, 0x08A2A154u, {self});
    put(rt, self, 0x08CBBBC0u);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x10u});
    kept.set(0u, member);
    call(rt, ctx, 0x08865D1Cu, {member});
    call(rt, ctx, 0x08A21F8Cu, {member + 8u, 0x08CF6ED8u});
    call(rt, ctx, 0x08835AA8u, {member + 0xCu, 0x08CF6ED8u});
    put(rt, self + 0x18u, member);
    const u32 guard = 0x08D75160u;
    const u32 record = 0x08D75168u;
    const s32 initialised = s8_at(rt, guard);
    kept.set(0u, self + 0x18u);
    kept.set(1u, guard);
    kept.set(3u, record);
    if (initialised == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard, 0u}) != 0u) {
            give(ctx, 0x08CBE908u);
            put(rt, record, 0x08CBE908u);
            call(rt, ctx, 0x08B64494u, {guard, 0u});
        }
    }
    const u32 block = word(rt, self + 0x18u);
    put(rt, self + 0x1Cu, record);
    const u32 handle = call(rt, ctx, 0x08860050u, {block});
    put(rt, self + 0x14u, handle);
}

// a0 = unused, a2 = count, a3 = pointer to a pair of object pointers. Does nothing when count < 2; otherwise queries
// virtual slot 0x3C on both objects and passes the two values, with a skill id fetched through a temporary holder,
// to guest::set_ai_skill.
void func_0884D6A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 2) return;
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x0884D660u, {slot, argument(ctx, 1), 0u});
    const u32 handle = word(rt, slot);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D198u});
    const u32 skill = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, guest::holder_destroy, {slot});
    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
    const u32 first_value = call_virtual(rt, ctx, first, 0x3Cu, {first});
    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
    const u32 second_value = call_virtual(rt, ctx, second, 0x3Cu, {second});
    call(rt, ctx, guest::set_ai_skill, {skill, first_value, second_value});
}

// a0 = text holder, a2 = direction (> 0 writes), a3 = object holder. Reads or writes the u16 at +0x136 of the
// object returned by 0x088A6608 (write) or 0x088A65E8 (read) through a virtual slot-0x3C value or an integer object.
void func_08851A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, guest::holder_destroy, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put16(rt, object + 0x136u, value);
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = u16_at(rt, object + 0x136u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {buffer, value});
    const u32 temporary = word(rt, buffer);
    if (text != buffer) call(rt, ctx, guest::holder_reset, {text, temporary});
    call(rt, ctx, guest::holder_destroy, {buffer});
}

} // namespace st_0881F5CC_r319
} // namespace gt::game

GT_DECOMP(0x0881F5CCu, gt::game::st_0881F5CC_r319::func_0881F5CC, gt::ReturnKind::Word);
GT_DECOMP(0x0882D758u, gt::game::st_0881F5CC_r319::func_0882D758, gt::ReturnKind::Word);
GT_DECOMP(0x0884D6A0u, gt::game::st_0881F5CC_r319::func_0884D6A0, gt::ReturnKind::Word);
GT_DECOMP(0x08851A6Cu, gt::game::st_0881F5CC_r319::func_08851A6C, gt::ReturnKind::Word);
