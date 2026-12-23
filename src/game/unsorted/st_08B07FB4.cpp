// Structured rewrites of functions from 08B07FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07FB4 {

using namespace gt::game::structured;

// Debug dump of `count` records of 0x70 bytes at `records` (a1): prints the header lines, the pairwise sums of matching id
// fields (low 10 bits at +0x6C for rows, the top 10 bits for columns, each compared with the opposite field) formatted by
// 0x08B70F28, then the float at each record+0x64; the strings come from 0x08CB4B14..0x08CB4B34.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const s32 count = static_cast<s32>(argument(ctx, 1));
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), records);
    call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
    if (count > 0) {
        u32 row = word(rt, frame.at(0u));
        for (s32 rows = 0; rows != count; ++rows) {
            call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
            u32 column = word(rt, frame.at(0u));
            for (s32 columns = 0; columns != count; ++columns) {
                u32 own = word(rt, row + 0x6Cu);
                u32 other = word(rt, column + 0x6Cu);
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = part + total;
                }
                if ((own >> 12) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0x24u});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == (other >> 12)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0xCu});
                    total = total + part;
                }
                if ((word(rt, row + 0x6Cu) >> 22) == (word(rt, column + 0x6Cu) >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0x24u});
                    total = total + part;
                }
                const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {total});
                column += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
            }
            call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
            row += 0x70u;
        }
    }
    call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
    if (count > 0) {
        u32 record = word(rt, frame.at(0u));
        for (s32 index = 0; index != count; ++index) {
            const float value = float_at(rt, record + 0x64u);
            const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {value});
            record += 0x70u;
            call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+4 and `second` (a2) at object+8,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
void func_08B08544(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, object, 0xD4u, {object});
    const u32 vtable = word(rt, object);
    put(rt, object + 4u, first);
    put(rt, object + 8u, second);
    tail_call(ctx, word(rt, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0xC and `second` (a2) at object+0x10,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
void func_08B0859C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, object, 0xD4u, {object});
    const u32 vtable = word(rt, object);
    put(rt, object + 0xCu, first);
    put(rt, object + 0x10u, second);
    tail_call(ctx, word(rt, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x14 and `second` (a2) at object+0x18,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
void func_08B085F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, object, 0xD4u, {object});
    const u32 vtable = word(rt, object);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x18u, second);
    tail_call(ctx, word(rt, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x1C and `second` (a2) at object+0x20,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
void func_08B0864C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, object, 0xD4u, {object});
    const u32 vtable = word(rt, object);
    put(rt, object + 0x1Cu, first);
    put(rt, object + 0x20u, second);
    tail_call(ctx, word(rt, vtable + 0xD8u), {object});
}

// Calls the virtual at vtable+0xD4 of `object` (a0), stores `first` (a1) at object+0x24 and `second` (a2) at object+0x28,
// then tail-calls the virtual at vtable+0xD8 with a0 = the object.
void func_08B086A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, object, 0xD4u, {object});
    const u32 vtable = word(rt, object);
    put(rt, object + 0x24u, first);
    put(rt, object + 0x28u, second);
    tail_call(ctx, word(rt, vtable + 0xD8u), {object});
}

// Allocates 0x1AC bytes with 0x08B62344, constructs the result's +0x10 part with 0x08B09F98, stores the result in the
// out pointer `out` (a0), then tail-calls 0x08B08AE0(out).
void func_08B08B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x1ACu});
    call(rt, ctx, 0x08B09F98u, {block + 0x10u});
    put(rt, out, block);
    tail_call(ctx, 0x08B08AE0u, {out});
}

// Calls 0x08B31AB4 with 0x08D69170 and stores whether it answered non-zero as the byte at self (a0)+0x11D.
void func_08B09360(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B31AB4u, {0x08D69170u});
    put8(rt, self + 0x11Du, result != 0u ? 1u : 0u);
}

// Clears 0x10 bytes at `self` (a0) with memset, then tail-calls 0x08B7C830(self, argument, 0x10) where argument is a1.
void func_08B09660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memset, {self, 0u, 0x10u});
    tail_call(ctx, 0x08B7C830u, {self, second, 0x10u});
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when its byte +0x29 is set and 0x08B09530(record)
// equals a1 (key), runs 0x08B09298(a2, record) and answers 1; otherwise (or after) releases the lock and answers 0.
void func_08B09B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08D473C0u});
    const u32 record = word(rt, object) + 0xD4u;
    if (u8_at(rt, record + 0x29u) != 0u) {
        const u32 answered = call(rt, ctx, 0x08B09530u, {record});
        if (answered == key) {
            call(rt, ctx, 0x08B09298u, {extra, record});
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            give(ctx, 1u);
            return;
        }
    }
    call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
    give(ctx, 0u);
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1); if both answer the same, clears byte +0x28, unlocks and answers 1, else unlocks and answers 0. When byte
// +0x29 is clear, runs 0x08B09298(record, a1), sets +0x29 = 1, clears +0x28, unlocks and answers 1.
void func_08B09C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08D473C0u});
    const u32 record = word(rt, self) + 0xD4u;
    if (u8_at(rt, record + 0x29u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B09530u, {record});
        const u32 second = call(rt, ctx, 0x08B09530u, {key});
        if (first == second) {
            put8(rt, record + 0x28u, 0u);
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            give(ctx, 1u);
        } else {
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            give(ctx, 0u);
        }
        return;
    }
    call(rt, ctx, 0x08B09298u, {record, key});
    put8(rt, record + 0x29u, 1u);
    put8(rt, record + 0x28u, 0u);
    call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
    give(ctx, 1u);
}

} // namespace st_08B07FB4
} // namespace gt::game

GT_DECOMP(0x08B07FB4u, gt::game::st_08B07FB4::func_08B07FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B08544u, gt::game::st_08B07FB4::func_08B08544, gt::ReturnKind::Word);
GT_DECOMP(0x08B0859Cu, gt::game::st_08B07FB4::func_08B0859C, gt::ReturnKind::Word);
GT_DECOMP(0x08B085F4u, gt::game::st_08B07FB4::func_08B085F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0864Cu, gt::game::st_08B07FB4::func_08B0864C, gt::ReturnKind::Word);
GT_DECOMP(0x08B086A4u, gt::game::st_08B07FB4::func_08B086A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B08B1Cu, gt::game::st_08B07FB4::func_08B08B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B09360u, gt::game::st_08B07FB4::func_08B09360, gt::ReturnKind::Word);
GT_DECOMP(0x08B09660u, gt::game::st_08B07FB4::func_08B09660, gt::ReturnKind::Word);
GT_DECOMP(0x08B09B5Cu, gt::game::st_08B07FB4::func_08B09B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08B09C78u, gt::game::st_08B07FB4::func_08B09C78, gt::ReturnKind::Word);
