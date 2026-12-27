// Functions from 08858000 on, in address order.
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08858090(out, key, count, list): s5 = 0, or with count >= 2 the virtual slot 0x30 of list[1] (null: func_08A5BB7C(D_08C9E14C (0x08C9E14C)) first) answers it. The holder sp[0xC] = func_088547C4(sp + 0xC, key) (null: func_08A5BB7C(D_08C9E188 (0x08C9E188)) first) is given to func_08857FC4(sp[0xC], s5) and destroyed. With count <= 0 that is all (v0 = the destroy call's).
// Otherwise o = list[0]: null gives *out = func_08A97A6C(sp + 8, 0) (assigned with func_08A5BAD8 unless it is out, destroyed); else when func_08A76F20(o, func_0884C458()) answers zero func_08855990(out, key, count, list) ends, and otherwise t = func_0884C868(sp + 0x10, list), s1 = func_08854678(func_088547C4(sp + 4, key)'s object (null: D_08C9E188 first)) with sp + 4 destroyed,
// func_088A58A4(s1, _, sp[0x10][0x18], sp[0x10][0x1C]) (null: func_08A5BB7C(D_08C9E548 (0x08C9E548)) first) and func_088A599C(s1, halfword sp[0x10][0x20]), then *out = func_08A97A6C(sp, 1) (assigned unless it is out) and sp and sp + 0x10 are destroyed. v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (!(signed_of(count) < 2)) {`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});`; `if (first == 0u) {`; `if (out != made) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, made)});`; `if (call_set(rt, ctx, 0x08A76F20u, {first, scene}) == 0u) {`; `const u32 record = frame.at(0x10u), temporary = frame.at(4u);`; `if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E548u});`
GT_FUNCTION(0x08858090u, func_08858090, Void, (Game &game, u32 out, u32 key, u32 count, u32 list)) {
    Frame frame(game, 0x40u);
    u32 named = 0u;  // s5
    if (!(signed_of(count) < 2)) {
        const u32 object = word(game, list + 4u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        named = call_pointer(game, word(game, word(game, object) + 0x30u), {object}).v0;
    }
    const u32 holder = frame.at(0xCu);
    func_088547C4(game, holder, key);
    u32 object = word(game, frame.at(0xCu));
    if (object == 0u) (void)gt_core_null_object_check(game);
    func_08857FC4(game, object, named);
    gt_core_holder_destroy(game, holder);
    if (signed_of(count) <= 0) return;
    const u32 first = word(game, list);
    if (first == 0u) {
        const u32 made = frame.at(8u);
        adhoc_new_bool_object(game, made, 0u);
        if (out != made) (void)gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
        return;
    }
    const u32 scene = func_0884C458(game);
    if (gt_game_isInstanceOf(game, first, scene) == 0u) {
        MCarParameter_setCarCode(game, out, key, count, list);
        return;
    }
    const u32 record = frame.at(0x10u), temporary = frame.at(4u);
    func_0884C868(game, record, list);
    func_088547C4(game, temporary, key);
    object = word(game, temporary);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 target = func_08854678(game, object);
    gt_core_holder_destroy(game, temporary);  // s1 = target is the delay slot's
    u32 source = word(game, record);
    if (source == 0u) (void)gt_core_null_object_check(game);
    func_088A58A4(game, target, 0u, word(game, source + 0x18u), word(game, source + 0x1Cu));
    source = word(game, record);
    if (source == 0u) (void)gt_core_null_object_check(game);
    CarParameter_set_color(game, target, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, source + 0x20u)))));
    const u32 made = frame.at(0u);
    adhoc_new_bool_object(game, made, 1u);
    if (out != made) (void)gt_core_holder_reset(game, out, word(game, made));
    gt_core_holder_destroy(game, made);
    gt_core_holder_destroy(game, record);
}

// func_08858298(out, key): s5 = func_088546F0(key), the holder sp[0x1C] = func_08A813F4(sp + 0x1C) (its object o: null: func_08A5BB7C(D_08C9E554 (0x08C9E554))) and two callbacks are run on o by their virtual slot 0xA0 (read before the call that builds their argument): first func_08A69B3C(sp + 8, D_08C9E55C (0x08C9E55C)) names a new 0x18-byte block (func_08A5BC20(0x18, 4), func_08A76ACC(block), block[0] = D_08CB6B88 (0x08CB6B88),
// func_08A6972C(block + 0x14, sp + 8), func_08A76AB4(sp + 0x18, sp + 0xC) with sp[0xC] = block) and slot 0xA0(o, sp + 0x18, sp + 0x14) runs with sp + 0x14 = func_08A85B1C(sp + 0x14, func_088A747C(s5)); then sp + 0x20 = func_08A950D0(sp + 0x20, 0, func_088A6C78(), 0x10) and func_088A6F74(s5, sp[0x20][0x14]) follow, and the same again with D_08C9E564 (0x08C9E564) on the holder re-read (null: the same
// handler): the slot 0xA0(o, sp + 0x10, sp + 0x20). Then func_08A76ABC(out, sp + 0x1C) and the holders sp + 0x10, sp + 0x20, sp + 0x1C are destroyed (func_08A5B9EC); v0 = out.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9E554u});`
GT_FUNCTION(0x08858298u, func_08858298, Word, (Game &game, u32 out, u32 key)) {
    Frame frame(game, 0x60u);
    const u32 kBlockVtable = 0x08CB6B88u;
    const u32 scene = func_088546F0(game, key);
    const u32 holder = frame.at(0x1Cu);
    func_08A813F4(game, holder);
    u32 target = word(game, frame.at(0x1Cu));
    if (target == 0u) (void)gt_core_null_object_check(game);
    u32 callback = word(game, word(game, target) + 0xA0u);
    func_08A69B3C(game, frame.at(8u), 0x08C9E55Cu);
    u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, block);
    put(game, block, kBlockVtable);
    func_08A6972C(game, block + 0x14u, frame.at(8u));
    put(game, frame.at(0xCu), block);  // the delay slot of the jal
    func_08A76AB4(game, frame.at(0x18u), frame.at(0xCu));
    func_08A69D68(game, frame.at(8u));
    const u32 found = func_088A747C(game, scene);
    adhoc_new_integer_object(game, frame.at(0x14u), found);
    call_address(game, callback, {target, frame.at(0x18u), frame.at(0x14u)});
    gt_core_holder_destroy(game, frame.at(0x14u));
    gt_core_holder_destroy(game, frame.at(0x18u));
    const u32 length = func_088A6C78(game);
    func_08A950D0(game, frame.at(0x20u), 0u, length, 0x10u);
    func_088A6F74(game, scene, word(game, word(game, frame.at(0x20u)) + 0x14u));
    target = word(game, frame.at(0x1Cu));
    if (target == 0u) (void)gt_core_null_object_check(game);
    callback = word(game, word(game, target) + 0xA0u);
    func_08A69B3C(game, frame.at(0u), 0x08C9E564u);
    block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, block);
    put(game, block, kBlockVtable);
    func_08A6972C(game, block + 0x14u, frame.at(0u));
    put(game, frame.at(4u), block);  // the delay slot of the jal
    func_08A76AB4(game, frame.at(0x10u), frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    call_address(game, callback, {target, frame.at(0x10u), frame.at(0x20u)});
    gt_core_holder_destroy(game, frame.at(0x10u));
    func_08A76ABC(game, out, holder);
    gt_core_holder_destroy(game, frame.at(0x20u));
    gt_core_holder_destroy(game, holder);
    return out;
}

// Reads the attribute named at 0x08C9E55C of the object *a1; when its virtual slot 0x3C is 0x65 (func_088A57F4), the
// attribute named at 0x08C9E564 goes, through its virtual slot 0xDC(it, 0), to func_088A6DE4(func_08854678(self), ...).
// The object and the attributes report 0x08C9E14C through func_08A5BB7C when null.
GT_FUNCTION(0x088584A0u, func_088584A0, Word, (Game &game, u32 self, u32 holder)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    Frame frame(game, 0x50u);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const u32 first = frame.at(0x18u), second = frame.at(0x1Cu);
    {
        u32 object = checked(word(game, holder));
        u32 tmp = frame.at(8u);
        u32 holder = frame.at(0xCu);
        u32 key = frame.at(0x14u);
        const u32 method = word(game, word(game, object) + 0x9Cu);
        func_08A69B3C(game, tmp, 0x08C9E55Cu);
        const u32 node = func_08A5BC20(game, 0x18u, 4u);
        func_08A76ACC(game, node);
        put(game, node, 0x08CB6B88u);
        func_08A6972C(game, node + 0x14u, tmp);
        put(game, holder, node);
        func_08A76AB4(game, key, holder);
        func_08A69D68(game, tmp);
        call_address(game, method, {first, object, key});
        gt_core_holder_destroy(game, key);
    }
    const u32 value = checked(word(game, first));
    kept_v1 = word(game, value);
    answer = word(game, kept_v1 + 0x3Cu);
    const u32 kind = call_pointer(game, answer, {value}).v0;
    const u32 wanted = func_088A57F4(game);
    if (kind == wanted) {
        {
            u32 object = checked(word(game, holder));
            u32 tmp = frame.at(0u);
            u32 holder = frame.at(4u);
            u32 key = frame.at(0x10u);
            const u32 method = word(game, word(game, object) + 0x9Cu);
            func_08A69B3C(game, tmp, 0x08C9E564u);
            const u32 node = func_08A5BC20(game, 0x18u, 4u);
            func_08A76ACC(game, node);
            put(game, node, 0x08CB6B88u);
            func_08A6972C(game, node + 0x14u, tmp);
            put(game, holder, node);
            func_08A76AB4(game, key, holder);
            func_08A69D68(game, tmp);
            call_address(game, method, {second, object, key});
            gt_core_holder_destroy(game, key);
        }
        const u32 context = func_08854678(game, self);
        const u32 other = checked(word(game, second));
        kept_v1 = word(game, other);
        answer_2 = word(game, kept_v1 + 0xDCu);
        const u32 data = call_pointer(game, answer_2, {other, 0u}).v0;
        func_088A6DE4(game, context, data);
        gt_core_holder_destroy(game, second);
    }
    return gt_core_holder_destroy(game, first);
}

GT_FUNCTION(0x088586B4u, func_088586B4, Word, (Game &game)) {
    return word(game, 0x08CE2D3Cu);
}

// More function-local statics (func_08A9212C() stored in a word, static_init_store).
GT_FUNCTION(0x088586C0u, func_088586C0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2D3Cu, answer);
    return result;
}

GT_FUNCTION(0x088586E4u, func_088586E4, Word, (Game &game)) {
    put(game, 0x08CE2D3Cu, 0u);
    return ((0x08CE2D3Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x088586F0u, func_088586F0, Word, (Game &game)) {
    return func_088586B4(game);
}

GT_FUNCTION(0x088586F8u, func_088586F8, Void, (Game &)) {
}

GT_FUNCTION(0x08858700u, func_08858700, Void, (Game &)) {
}

GT_FUNCTION(0x08858708u, func_08858708, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2D28u, 0x08C9E578u, 0x1Cu, 0x088586C0u, 0x08858BD4u, 0x088586E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08858764u, func_08858764, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x0885876Cu, func_0885876C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08858774u, func_08858774, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x0885877Cu, func_0885877C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08858784u, func_08858784, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_088586F0(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08858870u, MCarObject_finalize, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        func_08858830(game, slot, a1);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x088588ACu, func_088588AC, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08858784(game, self, argument_value);
}

GT_FUNCTION(0x08858958u, MCarObject_initialize, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        func_08858830(game, slot, a1);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

// Constructor: a base, a new member and a pointer to a function-local static.
GT_FUNCTION(0x08858BE0u, func_08858BE0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self + 0x0u, 0x08CBD128u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x430u));
    func_088A4D18(game, member);
    put(game, self + 0x14u, member);
    if (u8_at(game, 0x08D751F0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D751F0u)) != 0) {
        put(game, 0x08D751F8u, 0x08CBF308u);
        func_08B64494(game, 0x08D751F0u);
    }
    put(game, self + 0x14u + 0x4u, 0x08D751F8u);
}

// Constructor: vtable 0x08CBD128u at +0; a member of 0x430u bytes from 0x08B62344, built by 0x088A4D18u, at +0x14u.
// Its function-local static at 0x08D751F8u (guard byte 0x08D751F0u; first use: 0x08B6441C takes the guard, then vtable 0x08CBF308u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08858C90u, func_08858C90, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, self);
    }
    put(game, self, 0x08CBD128u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x430u));
    func_088A4D18(game, member);
    put(game, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    const u32 guard = 0x08D751F0u;
    const u32 object = 0x08D751F8u;
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            put(game, object, 0x08CBF308u);
            func_08B64494(game, guard);
        }
    }
    put(game, handle + 4u, object);
}

GT_FUNCTION(0x08858D40u, func_08858D40, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08858C90(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08858D90u, func_08858D90, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08858D40(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08858DD0u, func_08858DD0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08858C90(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// func_0885A6BC: same shape as walk_table_entries, but the slot at sp+4 gets the *allocated entry itself* (the
// allocator's v0, kept in $s0 at 0885A71C), not the constructor's v0 — that one is discarded (v0 is reloaded with
// the table address at 0885A738). Written out here so func_0885AEF0 / func_08A466C4 keep the helper they share.
GT_FUNCTION(0x0885A6BCu, func_0885A6BC, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0);
    func_08A69B3C(game, sp, 0x08C9EFD4u);
    const u32 entry = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, entry, sp);
    put(game, sp + 4u, entry);
    func_08A76AB4(game, sp + 0xCu, sp + 4u);
    func_08A69D68(game, sp);
    u32 cursor = 0x08CDCC80u;
    do {
        const u32 head = word(game, sp + 0xCu);
        if (head == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, cursor);
        const u32 argument_value = word(game, cursor + 4u);
        cursor += 8u;
        adhoc_new_integer_object(game, sp + 8u, argument_value);
        func_08B86E98(game, head, object, sp + 8u);
        gt_core_holder_destroy(game, sp + 8u);
    } while (cursor != 0x08CDCC98u);
    const u32 owned = word(game, owner);
    if (owned == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, owned, sp + 0xCu);
    return gt_core_holder_destroy(game, sp + 0xCu);
}

// func_0885AEF0: builds a 0x38-byte entry for the type name at 0x08C9F2E8, links it into the list at sp + 0xC,
// walks the three (object, callback) pairs at 0x08CDCEC8 until 0x08CDCEE8 (error text 0x08C9EFE8 on both null
// checks) and then releases the list from *a0. sp + 4 holds the allocation answer of func_08A5BC20: the original
// copies v0 into s0 in the delay slot of the jal to func_08A7E914, i.e. before that call, and stores s0 after it
// (func_08A7E914 answers s0 + 0x20, which is not what the frame slot gets).
GT_FUNCTION(0x0885AEF0u, func_0885AEF0, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0);
    func_08A69B3C(game, sp, 0x08C9F2E8u);
    const u32 entry = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, entry, sp);
    put(game, sp + 4u, entry);
    func_08A76AB4(game, sp + 0xCu, sp + 4u);
    func_08A69D68(game, sp);
    u32 cursor = 0x08CDCEC8u;
    do {
        const u32 head = word(game, sp + 0xCu);  // reloaded in the delay slot of the loop's bne
        if (head == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, cursor);
        const u32 argument_value = word(game, cursor + 4u);
        cursor += 8u;  // the delay slot of the jal to func_08A85B1C
        adhoc_new_integer_object(game, sp + 8u, argument_value);
        func_08B86E98(game, head, object, sp + 8u);
        gt_core_holder_destroy(game, sp + 8u);
    } while (cursor != 0x08CDCEE8u);
    const u32 owned = word(game, owner);
    if (owned == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, owned, sp + 0xCu);
    return gt_core_holder_destroy(game, sp + 0xCu);
}

// 0x0885BBB0 (a0 = holder, a1 = a word): v0 = *a0; the word goes to *(v0 + 0xC).
GT_FUNCTION(0x0885BBB0u, RaceOperator_set_window_max, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    put(game, object + 0xCu, a1);
    return object;
}

// 0x0885BBC8 (a0 = object, a2, a3): v0 = the word at +0; stores a2 at +0x28 and a3 at +0x2C of it.
GT_FUNCTION(0x0885BBC8u, RaceOperator_set_personal_id, Word, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    const u32 holder = word(game, a0);
    put(game, holder + 0x28u, a2);
    put(game, holder + 0x2Cu, a3);
    return holder;
}

GT_FUNCTION(0x0885BBE8u, func_0885BBE8, Void, (Game &game, u32 self)) {
    func_0885E414(game, word(game, self + 0x00000004u));
}

// Templates of their families (pending members; the other members are the batch 152 rows below).
GT_FUNCTION(0x0885BC9Cu, RaceOperator_with_ghost, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 24u);
}

// 0x0885BCC0 (a0 = a holder; v0 = 1 when an entry was taken, else 0): the holder's base (a0's word +0) has a count at +0x30 and a cursor at
// +0x34; while the count is not zero and the cursor is below it (signed), the cursor is incremented and the entry at base + 8 * cursor passes its
// words +0x38 and +0x3C to 0x0885EBC4(holder's word +4, count, those two), answering 1.
GT_FUNCTION(0x0885BCC0u, func_0885BCC0, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, holder);
    const u32 count = word(game, base + 0x30u), current = word(game, base + 0x34u);
    u32 answer = 0u;
    if (count != 0u && static_cast<s32>(current) < static_cast<s32>(count)) {
        put(game, base + 0x34u, current + 0x1u);
        const u32 reloaded = word(game, holder);
        const u32 entry = (word(game, reloaded + 0x34u) << 3) + reloaded;
        func_0885EBC4(game, word(game, holder + 0x4u), count, word(game, entry + 0x38u), word(game, entry + 0x3Cu));
        answer = 1u;
    }
    return answer;
}

GT_FUNCTION(0x0885BD24u, RaceOperator_get_current_series_race_number, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 52u);
}

GT_FUNCTION(0x0885BD30u, RaceOperator_get_max_series_race, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 48u);
}

GT_FUNCTION(0x0885BEA4u, RaceOperator_game_condition, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 128u);
}

GT_FUNCTION(0x0885BEB0u, func_0885BEB0, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 128u);
}

GT_FUNCTION(0x0885BEC8u, RaceOperator_gadget_condition, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 132u);
}

GT_FUNCTION(0x0885BED4u, func_0885BED4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 132u);
}

// With a1 null: clears the byte at word(a0)+0x19 and returns word(a0) in v0. Otherwise copies the 0x80 bytes at a1 in groups of four words
// into word(word(a0)+0x88), then stores the two words at a1+0x80 as the destination's first two words, and sets the byte at word(a0)+0x19 to 1
// (v0 = 1). Leaves v1 = the word at a1+0x80.
GT_FUNCTION(0x0885BEE0u, RaceOperator_set_race_build_parameter, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
const u32 object = a0;
const u32 source = a1;
if (source == 0u) {
    answer = word(game, object); result = answer;
    put8(game, answer + 0x19u, 0u);
    return result;
}
const u32 header = word(game, object);
const u32 end = source + 0x80u;
u32 from = source;
u32 to = word(game, header + 0x88u);
do {
    const u32 w0 = word(game, from);
    const u32 w1 = word(game, from + 4u);
    const u32 w2 = word(game, from + 8u);
    const u32 w3 = word(game, from + 0xCu);
    put(game, to, w0);
    from += 0x10u;
    to += 0x10u;
    put(game, to - 0xCu, w1);
    put(game, to - 8u, w2);
    put(game, to - 4u, w3);
} while (from != end);
const u32 last_lo = word(game, end);
const u32 last_hi = word(game, end + 4u);
put(game, to + 4u, last_hi);
put(game, to, last_lo);
put8(game, word(game, object) + 0x19u, 1u);  // word(a0) again: the copy can have written over it
    return 1u;
}

GT_FUNCTION(0x0885BF50u, RaceOperator_race_build_parameter, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 136u);
}

} // namespace gt::game
