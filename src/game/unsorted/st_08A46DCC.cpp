// Structured rewrites of functions from 08A46DCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A46DCC {

using namespace gt::game::structured;

// Registers five script callbacks on the holder stored in *this: builds a 0x38-byte object, a holder at frame+8 and
// adds (name, callback) entries through 0x08B86FB0; finally calls 0x08A7CE50(this->object, holder) and destroys the holder.
void func_08A46DCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAEAA4u});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {object, frame.at(0u)});
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08A76AB4u, {frame.at(8u), frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    struct Binding {
        u32 name, callback;
    };
    static constexpr Binding bindings[] = {
        {0x08CAEABCu, 0x08A47294u}, {0x08CAEAC4u, 0x08A471A0u}, {0x08CAEAD0u, 0x08A470A8u},
        {0x08CAEADCu, 0x08A46F64u}, {0x08CAEAECu, 0x08A46F64u},
    };
    for (const Binding &binding : bindings) {
        const u32 holder = word(rt, frame.at(8u));
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAEAB4u});
        call(rt, ctx, 0x08B86FB0u, {holder, binding.name, binding.callback});
    }
    const u32 target = word(rt, self);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAEAB4u});
    call(rt, ctx, 0x08A7CE50u, {target, frame.at(8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}

// Callback (list, count, holder pointer): for a positive count it fills a temporary through the holder's virtual +0xC,
// converts the record 0x08B1E528 returns via 0x08B7DF7C (or makes an empty entry 0x08A76AA0), puts it into the list
// with 0x08A5BAD8 when it is not the temporary, destroys the temporary and handles the list node through 0x08B60804/0x08B8542C.
void func_08A470A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 holder = word(rt, argument(ctx, 2));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    call_virtual(rt, ctx, holder, 0xCu, {frame.at(0xCu), holder});
    const u32 record = call(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    u32 slot;
    if (record != 0u) {
        const u32 value = call(rt, ctx, 0x08B7DF7Cu, {record, 0u, 0xAu});
        slot = frame.at(8u);
        call(rt, ctx, 0x08A85B1Cu, {slot, value});
    } else {
        slot = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {slot});
    }
    if (list != slot) call(rt, ctx, 0x08A5BAD8u, {list, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 cell = word(rt, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
}

// Same callback as 0x08A470A8 but for floats: the record goes through 0x08B7DC58 (giving f0) and 0x08A87EEC creates the
// float object in the holder; otherwise 0x08A76AA0 makes an empty one.
void func_08A471A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 holder = word(rt, argument(ctx, 2));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    call_virtual(rt, ctx, holder, 0xCu, {frame.at(0xCu), holder});
    const u32 record = call(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    u32 slot;
    if (record != 0u) {
        const float value = call_float(rt, ctx, 0x08B7DC58u, {record, 0u});
        slot = frame.at(8u);
        call(rt, ctx, 0x08A87EECu, {slot}, {value});
    } else {
        slot = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {slot});
    }
    if (list != slot) call(rt, ctx, 0x08A5BAD8u, {list, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 cell = word(rt, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
}

// Same callback as 0x08A470A8 but for booleans: the record goes through 0x08B1E390 and 0x08A97A6C creates the boolean
// object in the holder; otherwise 0x08A76AA0 makes an empty one.
void func_08A47294(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 holder = word(rt, argument(ctx, 2));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    call_virtual(rt, ctx, holder, 0xCu, {frame.at(0xCu), holder});
    const u32 record = call(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    u32 slot;
    if (record != 0u) {
        const u32 value = call(rt, ctx, 0x08B1E390u, {record, 0u});
        slot = frame.at(8u);
        call(rt, ctx, 0x08A97A6Cu, {slot, value});
    } else {
        slot = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {slot});
    }
    if (list != slot) call(rt, ctx, 0x08A5BAD8u, {list, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 cell = word(rt, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
}

// Stores the opposite of the top bit of 0x08B3412C() into the boolean holder at frame+0, hands the value to the list
// (a0) when the holder is not the list itself and destroys the holder.
void func_08A4C88C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = call(rt, ctx, 0x08B3412Cu);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), (~value) >> 31});
    if (list != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {list, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Sets the object's +0x34 to the pending float at +0x30 (when it is above zero: +0x30 is cleared, else +0x28 is cleared
// and 0x08A4CFCC is called with a flag 1 and the float is re-read), computes +0x28 from the kind in +0x58 & 3; when t0's
// low byte is clear calls 0x08A4CFCC again with flag 0, then tail-calls 0x08A4CF24(object) with f12 = the incoming float.
void func_08A4CFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3) & 0xFFu;
    const u32 choose = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    float held = float_at(rt, self + 0x30u);
    put_float(rt, self + 0x28u, 0.0f);
    if (held <= 0.0f) {
        call(rt, ctx, 0x08A4CFCCu, {self, first, second, third, 1u});
        held = float_at(rt, self + 0x28u);
    } else {
        put_float(rt, self + 0x30u, 0.0f);
    }
    const u32 kind = u8_at(rt, self + 0x58u) & 3u;
    const float span = float_at(rt, self + 0x50u) - float_at(rt, self + 0x48u);
    put_float(rt, self + 0x34u, held);
    if (kind == 1u) put_float(rt, self + 0x28u, (span - held) * 0.5f);
    else if (kind == 2u) put_float(rt, self + 0x28u, span - held);
    if (choose == 0u) call(rt, ctx, 0x08A4CFCCu, {self, first, second, third, 0u});
    tail_call(ctx, 0x08A4CF24u, {self});
}

// Variadic wrapper: spills a2..t3 to the stack argument block and calls 0x08A4D79C(a0, a1, block, 1, 0, t1, t2, t3).
void func_08A4DB60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 block = frame.at(0x28u);
    put(rt, block, argument(ctx, 2));
    put(rt, block + 4u, argument(ctx, 3));
    put(rt, block + 8u, argument(ctx, 4));
    put(rt, block + 12u, argument(ctx, 5));
    put(rt, block + 16u, argument(ctx, 6));
    put(rt, block + 20u, argument(ctx, 7));
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A4D79Cu,
         {argument(ctx, 0), argument(ctx, 1), block, 1u, 0u, argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
}

// With a positive count: walks the entries from `first` through 0x08A4DF6C, putting each next entry into object->+0x20's
// +0x70, summing the sizes, packing 0x08A4F5C0's word into frame+0xC/+0x20 and its low half into frame+0x10, and handing
// object->+0x20, frame+0xC and object->+0x24 to 0x08A4F3CC (nonzero returns -1 at once); clears the +0x70 at the end.
// Returns the size sum, or -1 on failure.
void func_08A4E084(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x50u);
    if (count <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 cursor = frame.at(0u);
    put(rt, cursor, first);
    u32 current = call(rt, ctx, 0x08A4DF6Cu, {cursor, cursor + 4u});
    u32 total = word(rt, cursor + 4u);
    while (current != 0u) {
        const u32 next = call(rt, ctx, 0x08A4DF6Cu, {cursor, cursor + 8u});
        const u32 size = word(rt, cursor + 8u);
        put(rt, word(rt, self + 0x20u) + 0x70u, next);
        total += size;
        const u32 packed = call(rt, ctx, 0x08A4F5C0u, {current});
        const u32 owner = word(rt, self + 0x20u);
        put16(rt, cursor + 0x24u, size);
        put(rt, cursor + 0xCu, packed);
        put16(rt, cursor + 0x10u, u16_at(rt, cursor + 0x24u));
        put(rt, cursor + 0x20u, packed);
        const u32 stop = call(rt, ctx, 0x08A4F3CCu,
                              {owner, cursor + 0xCu, u8_at(rt, self + 0x24u), packed});
        if (stop != 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        current = next;
        put(rt, cursor + 4u, current);
    }
    put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
    give(ctx, total);
}

// Calls 0x08A4F6EC(self), then the node is *(self) - 0xC: the sentinel 0x08D75298 ends with v0 = sentinel; else
// 0x08B60804(head - 4, -1) and when its answer is not positive 0x08B93554(node, sp).
void func_08A4FD54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A4F6ECu, {self});
    const u32 head = word(rt, self);
    const u32 node = head - 0xCu;
    if (node == 0x08D75298u) {
        give(ctx, 0x08D75298u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {node, frame.at(0u)});
}

// Allocates a 0x118-byte object with 0x08B62344, initialises it with 0x08B0CC04 and 0x08B0C99C(object, owner, 0, 0). On a
// non-negative result stores 0 to *out and returns the object; otherwise *out = 0x80460005, calls the object's virtual
// +4 if non-null and returns 0.
void func_08A50104(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x118u});
    call(rt, ctx, 0x08B0CC04u, {object});
    if (signed_of(call(rt, ctx, 0x08B0C99Cu, {object, owner, 0u, 0u})) >= 0) {
        put(rt, out, 0u);
        give(ctx, object);
        return;
    }
    put(rt, out, 0x80460005u);
    if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
    give(ctx, 0u);
}

} // namespace st_08A46DCC
} // namespace gt::game

GT_DECOMP(0x08A46DCCu, gt::game::st_08A46DCC::func_08A46DCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A470A8u, gt::game::st_08A46DCC::func_08A470A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A471A0u, gt::game::st_08A46DCC::func_08A471A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A47294u, gt::game::st_08A46DCC::func_08A47294, gt::ReturnKind::Word);
GT_DECOMP(0x08A4C88Cu, gt::game::st_08A46DCC::func_08A4C88C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4CFECu, gt::game::st_08A46DCC::func_08A4CFEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4DB60u, gt::game::st_08A46DCC::func_08A4DB60, gt::ReturnKind::Word);
GT_DECOMP(0x08A4E084u, gt::game::st_08A46DCC::func_08A4E084, gt::ReturnKind::Word);
GT_DECOMP(0x08A4FD54u, gt::game::st_08A46DCC::func_08A4FD54, gt::ReturnKind::Word);
GT_DECOMP(0x08A50104u, gt::game::st_08A46DCC::func_08A50104, gt::ReturnKind::Word);
