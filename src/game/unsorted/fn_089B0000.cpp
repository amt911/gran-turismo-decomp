// Functions from 089B0000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089B0284u, func_089B0284, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        {
            Ptr<Object_089B0284_slot> slot = self + 0x54u;
            u32 value = a1;
            gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->f0;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->f0 = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu);
}

// Handle plumbing selected by a2. Mode 0: a handle is taken from 0x089AB370 into sp+8 and passed to 0x089AA544 (a zero handle
// first reports 0x08CA50C4); its result goes to sp+0, and 0x08A76AAC(sp+4, sp) fills sp+4, which is released after the
// original a0 is set through 0x08A5BAD8 when it differs from sp+4; then sp+4 and sp+8 are released. Mode 1: 0x08969244(sp+0xC,
// a3) fills sp+0xC, and 0x089B0284(handle, sp+0xC) uses the handle from sp+8, then sp+0xC and sp+8 are released. Any other
// mode returns 1 with no calls. v0 is that of the last call.
GT_FUNCTION(0x089B04FCu, func_089B04FC, Word, (Game &game, u32 owner, u32 a1, u32 mode, Ptr<Object_0880B184_2> arg3)) {
    Frame frame(game, 0x20u);
    const u32 handle_slot = frame.at(0x8u);

    if (mode == 0u) {
        func_089AB370(game, handle_slot, a1);
        const Ptr<Object_08809BB0_1> handle = word(game, handle_slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 value = func_089AA544(game, handle);
        const u32 out_slot = frame.at(0x0u);
        const u32 temp_slot = frame.at(0x4u);
        put(game, out_slot, value);
        func_08A76AAC(game, temp_slot, out_slot);
        if (owner != temp_slot) gt_core_holder_reset(game, owner, word(game, temp_slot));
        gt_core_holder_destroy(game, temp_slot);
        return gt_core_holder_destroy(game, handle_slot);
    }
    if (mode == 1u) {
        const u32 scratch = frame.at(0xCu);
        func_089AB370(game, handle_slot, a1);
        func_08969244(game, scratch, arg3);
        const Ptr<Object_08809BB0_1> handle = word(game, handle_slot);
        if (handle == 0u) gt_core_null_object_check(game);
        func_089B0284(game, handle, word(game, scratch));
        gt_core_holder_destroy(game, scratch);
        return gt_core_holder_destroy(game, handle_slot);
    }
    return 1u;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089B06B0: rebuild the two records of an object under the library lock
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// If the lock 0x08CF4A04 cannot be taken (0x08B3453C answers 0) nothing happens and v0 = 0. Otherwise the two lookups of the
// object (0x089AA5A0 and 0x089AA5FC) are made, each released again through 0x08A5BA08 when it answered non-zero. A lookup counts
// as valid when it is non-zero and its word at +4 is non-zero. Only when the two valid ones DIFFER does the function publish: for
// each valid side a 0x24-byte record is allocated (0x08A5BC20), constructed with (object, side) (0x08965984), given the vtable
// (0x08CC99B8 for the first lookup, 0x08CC76D8 for the second) and published through 0x089FF120 (a handle built on the frame at
// sp + 4 / sp whose first word holds the record) whose address then goes to 0x0897783C together with word(self + 0x14) - the
// announcement, re-read before the second record because the first construction may have changed it. Then both lookups are
// released (0x08A5B930) and the lock is left (0x08B3457C); v0 is that last call's.
// The asm's second copy of the "valid" test (0x089B0884: s1 = 0, then a 0x24-byte record constructed with a null side) is
// unreachable - it retests the condition that just brought control there - so it is not reproduced.
GT_FUNCTION(0x089B06B0u, func_089B06B0, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    Frame frame(game, 0x30u);
    if (func_08B3453C(game, 0x08CF4A04u) == 0u) return;  // v0 = 0
    const u32 first = func_089AA5A0(game, self);
    if (first != 0u) (void)gt_core_object_retain_weak(game, first);
    const u32 second = func_089AA5FC(game, self);
    if (second != 0u) (void)gt_core_object_retain_weak(game, second);
    // An object whose count at +4 is zero is gone: read again each time, since the calls in between can release it.
    const auto alive = [&](Ptr<Object_089B06B0_object_alive> object) { return object != 0u && object->f4 != 0u ? object.address : 0u; };
    const u32 valid_first = alive(first);
    if (valid_first != alive(second)) {
        if (valid_first != 0u) {
            const Ptr<Object_089771F4> notify = self->f14;
            const Ptr<Object_089D4CE4> created = func_08A5BC20(game, 0x24u, 4u);
            func_08965984(game, pointer_cast<Object_08965984>(created), self, valid_first);
            created->f0 = 0x08CC99B8u;
            const u32 handle = frame.at(4u);
            put(game, handle, created);
            func_089FF120(game, frame.at(0xCu), handle);
            func_0897783C(game, notify, frame.at(0xCu));
            gt_core_holder_destroy(game, frame.at(0xCu));
        }
        func_089B05F8(game, self, alive(second));
        const u32 valid_second = alive(second);
        if (valid_second != 0u) {
            const Ptr<Object_089771F4> notify = self->f14;
            const Ptr<Object_089FDFC4> created = func_08A5BC20(game, 0x24u, 4u);
            func_08965984(game, pointer_cast<Object_08965984>(created), self, valid_second);
            created->f0 = 0x08CC76D8u;
            const u32 handle = frame.at(0u);
            put(game, handle, created);
            func_089FF120(game, frame.at(8u), handle);
            func_0897783C(game, notify, frame.at(8u));
            gt_core_holder_destroy(game, frame.at(8u));
        }
    }
    if (second != 0u) (void)gt_core_object_release_weak(game, second);
    if (first != 0u) (void)gt_core_object_release_weak(game, first);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4A04u);
}

GT_FUNCTION(0x089B08E4u, func_089B08E4, Word, (Game &game, Ptr<Object_08809BB0_1> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        {
            Ptr<Object_089B08E4_slot> slot = self + 0x48u;
            u32 value = a1;
            gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->f0;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->f0 = value;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu));
}

// func_089B0950(this): the record flags (bytes +0xFC set, +0xF8 and +0xF9 clear): func_089AB008(this, func_089AA5FC(this)), else func_089AB068 and
// func_089B08E4(this, .); then func_089B06B0(this) and func_089B00BC(this) (tail call).
GT_FUNCTION(0x089B0950u, func_089B0950, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        Frame frame(game, 0x10u);
        const bool fresh = self->fFC != 0u && self->fF8 == 0u && self->fF9 == 0u;
        if (fresh) {
            const Ptr<Object_08808D54> value = func_089AA5FC(game, self);
            (void)func_089AB008(game, self, value);
        } else {
            const u32 value = func_089AB068(game, self);
            (void)func_089B08E4(game, self, value);
        }
        (void)func_089B06B0(game, self);
    }
    func_089B00BC(game, self);
}

// func_089B0EAC(this, a1): a constructor. func_08A76ACC(this); this[0] = D_08CBB598; this[0x14] = a1; the fields take the zeros, -1 (this[0x5C], this[0xB4]), 1 (the bytes this[0x60], 0x6E, 0xF8, 0xF9, 0x120, 0x138), 5 (this[0x70]), 2 (this[0x124]), floats (this[0xA8] / this[0xAC] = D_08CDE764 / D_08CDE760, this[0xD8] = this[0xDC] = 0.5f, this[0xE0] = -22.5f, this[0xE4] / this[0xE8] = those globals times 0.5f, this[0x110] = 0.0166667f,
// this[0x160] and the three words after it = 1.0f); this[0x17C] = this + 0x178 (and this[0x178] too); func_089A7644(this + 0x68, 0) and func_089B4108(this + 0xB8, ..) run in between, this[0x58] and this[0xB0] take two blocks from func_08B35840(0x10, 0x400) / func_08B35840(0x10, 0x1000). $f0-$f3 end as the original leaves them. v0 = the second block.
GT_FUNCTION(0x089B0EACu, func_089B0EAC, Void, (Game &game, Ptr<Object_089A8CA8> self, u32 argument)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBB598u;
    self->f14 = argument;
    self->f18.f8 = 0u;
    self->f18.f4 = 0u;
    self->f24.f8 = 0u;
    self->f24.f4 = 0u;
    self->f30.f8 = 0u;
    self->f30.f4 = 0u;
    self->f18.f0 = 0u;
    self->f5C = 0xFFFFFFFFu;
    self->f60 = 1u;
    self->f24.f0 = 0u;
    self->f30.f0 = 0u;
    self->f3C = 0u;
    for (const u32 offset : {0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u}) put(game, self + offset, 0u);
    self->f64 = 0u;  // the delay slot of the jal
    func_089A7644(game, address_of(self->f68), 0u);
    self->f68.f8 = 5u;
    put8(game, self + 0x6Eu, 1u);
    put8(game, self + 0x6Cu, 0u);
    put8(game, self + 0x6Du, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x8Cu, 0u);
    const float first_constant = float_at(game, 0x08CDE764u), second_constant = float_at(game, 0x08CDE760u);
    self->fA4 = 0u;
    self->fAC = second_constant;
    self->fA8 = first_constant;
    self->fA0 = 0u;
    self->fB4 = 0xFFFFFFFFu;
    self->fB0 = 0u;  // the delay slot of the jal
    func_089B4108(game, address_of(self->fB8));
    const float half = std::bit_cast<float>(0x3F000000u), one = std::bit_cast<float>(0x3F800000u);
    self->fB8.f0[1u] = 0u;
    self->fB8.f8 = 0u;
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xD4u, 0u);
    put(game, self + 0xCCu, 0u);
    put(game, self + 0xD0u, 0u);
    put_float(game, self + 0xD8u, half);
    put_float(game, self + 0xDCu, half);
    put_float(game, self + 0xE0u, std::bit_cast<float>(0xC1B40000u));
    put(game, self + 0xC8u, 0u);
    put_float(game, self + 0xE4u, hot::psp_mul(float_at(game, 0x08CDE764u), half));
    self->f110 = float_of(0x3C888889u);
    self->fE8 = hot::psp_mul(float_at(game, 0x08CDE760u), half);
    self->f108 = 0u;
    self->f10C = 0u;
    self->f124 = 2u;
    self->fF8 = 1u;
    self->fF9 = 1u;
    self->f120 = 1u;
    self->fEC = 0u;
    self->fF0 = 0u;
    self->fF4 = 0u;
    self->fFA = 0u;
    self->fFB = 0u;
    self->fFC = 0u;
    self->fFD = 0u;
    self->f114 = 0u;
    self->f118 = 0u;
    self->f11C = 0u;
    self->f12C.f8 = 0u;
    self->f12C.f4 = 0u;
    self->f12C.f0 = 0u;
    self->f138 = 1u;
    self->f13C = 0u;
    self->f140.f0 = 0u;
    self->f140.fC = 0u;
    self->f140.f4 = 0u;
    self->f140.f8 = 0u;
    self->f150 = 0u;
    self->f151 = 0u;
    self->f152 = 0u;
    self->f160.f4 = one;
    self->f160.fC = one;
    self->f160.f8 = one;
    self->f160.f0 = one;
    self->f170 = 0u;
    self->f174 = 0u;
    self->f178.f0 = address_of(self->f178);
    self->f178.f4 = address_of(self->f178);  // the delay slot of the jal
    const u32 first_block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x400u));
    self->f58 = first_block;
    const u32 second_block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x1000u));
    self->fB0 = second_block;
}

// 0x089B1124 (a0 = object, a1 = flag word): zero-initialises the object's fields, sets the vtable 0x08CBB598 and
// the defaults, calls the sub-initialisers and two allocators (func_331840 = 0x08B35840). v0 = the last allocation.
GT_FUNCTION(0x089B1124u, func_089B1124, Word, (Game &game, Ptr<Object_089A8CA8> self, u32 arg)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBB598u;
    self->f14 = arg;
    self->f18.f8 = 0u;
    self->f18.f4 = 0u;
    self->f24.f8 = 0u;
    self->f24.f4 = 0u;
    self->f30.f8 = 0u;
    self->f30.f4 = 0u;
    self->f18.f0 = 0u;
    self->f5C = 0xFFFFFFFFu;
    self->f60 = 1u;
    self->f24.f0 = 0u;
    self->f30.f0 = 0u;
    self->f3C = 0u;
    for (u32 off = 0x40u; off <= 0x58u; off += 4u) put(game, self + off, 0u);
    self->f64 = 0u;
    func_089A7644(game, address_of(self->f68), 0u);

    self->f68.f8 = 5u;
    put8(game, self + 0x6Eu, 1u);
    put8(game, self + 0x6Cu, 0u);
    put8(game, self + 0x6Du, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x8Cu, 0u);

    const float f1 = float_at(game, 0x08CDE764u);
    const float f0 = float_at(game, 0x08CDE760u);
    self->fA4 = 0u;
    self->fAC = f0;
    self->fA8 = f1;
    self->fA0 = 0u;
    self->fB4 = 0xFFFFFFFFu;
    self->fB0 = 0u;
    func_089B4108(game, address_of(self->fB8));

    const float half = std::bit_cast<float>(0x3F000000u);
    const float neg22_5 = std::bit_cast<float>(0xC1B40000u);
    const float one = std::bit_cast<float>(0x3F800000u);
    self->fB8.f0[1u] = 0u;
    self->fB8.f8 = 0u;
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xD4u, 0u);
    put(game, self + 0xCCu, 0u);
    put(game, self + 0xD0u, 0u);

    put_float(game, self + 0xD8u, half);
    put_float(game, self + 0xDCu, half);
    put_float(game, self + 0xE0u, neg22_5);
    put(game, self + 0xC8u, 0u);
    put_float(game, self + 0xE4u, float_at(game, 0x08CDE764u) * half);
    self->f110 = std::bit_cast<float>(0x3C888889u);
    self->fE8 = float_at(game, 0x08CDE760u) * half;
    self->f108 = 0u;
    self->f10C = 0u;
    self->f124 = 2u;
    self->fF8 = 1u;
    self->fF9 = 1u;
    self->f120 = 1u;
    self->fEC = 0u;
    self->fF0 = 0u;
    self->fF4 = 0u;
    self->fFA = 0u;
    self->fFB = 0u;
    self->fFC = 0u;
    self->fFD = 0u;
    self->f114 = 0u;
    self->f118 = 0u;
    self->f11C = 0u;

    const Ptr<Object_089ABBB0_list> t0Block = address_of(self->f12C);
    t0Block->f8 = 0u;
    t0Block->f4 = 0u;
    t0Block->f0 = 0u;
    self->f138 = 1u;
    self->f13C = 0u;
    self->f140.f0 = 0u;

    const Ptr<Object_089B1124_v3Block> v3Block = address_of(self->f140);
    v3Block->fC = 0u;
    v3Block->f4 = 0u;
    v3Block->f8 = 0u;
    self->f150 = 0u;
    self->f151 = 0u;
    self->f152 = 0u;

    const Ptr<Object_089B1124_a2Block> a2Block = address_of(self->f160);
    a2Block->f4 = one;
    a2Block->fC = one;
    a2Block->f8 = one;
    self->f160.f0 = one;
    self->f170 = 0u;
    self->f174 = 0u;
    const Ptr<Object_08BF8B64> a3Block = address_of(self->f178);
    self->f178.f0 = a3Block;
    a3Block->f4 = a3Block;
    self->f58 = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x400u));
    self->fB0 = (result = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x1000u)));
    // v0 is the second allocation's result (no epilogue write).
    return result;
}

// ---- 0x089B14F0 ----
GT_FUNCTION(0x089B14F0u, func_089B14F0, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_088219F8> source, Ptr<Object_089AFA10_2> third)) {
    constexpr u32 kGameGlobal = 0x08CF68E8u;
    constexpr u32 kOuterLock = 0x08CF4A04u;
    constexpr u32 kCopyLock = 0x08CF4AA4u;
    constexpr u32 kVisitorTable = 0x08CCEA78u;
    constexpr u32 kBaseVisitorTable = 0x08CCFD88u;
    constexpr u32 kHandlerTable = 0x08CCEA88u;
    constexpr u32 kHandlerCallback = 0x08BF8A7Cu;
    Frame frame(game, 0x80u);
    const u32 vector = frame.at(0x10u);
    const u32 visitor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    const u32 key_at = frame.at(4u);

    gt_libc_page_heap_heap_lock(game, kOuterLock);
    put(game, vector, 0u);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    gt_libc_page_heap_heap_lock(game, kCopyLock);
    if (vector != source) func_08BFBB38(game, vector, pointer_cast<Object_089AFA10_2>(source));
    gt_libc_page_heap_heap_unlock(game, kCopyLock);

    const u32 last = word(game, frame.at(0x14u));
    for (Ptr<u32> cursor = word(game, vector); cursor != last; ++cursor) {
        gt_core_object_retain(game, *cursor);
        const Ptr<Object_089B14F0_entry> entry = *cursor;
        entry->f138 |= 0x200u;
    }

    put(game, frame.at(0x40u), func_089AA910(game, self));
    func_089AF5E8(game, self, 0u);
    func_089AFA10(game, self, source, third);

    Ptr<Object_089B14F0_cursor_v2> cursor = word(game, frame.at(0x14u));
    const u32 first = word(game, vector);
    while (cursor != first) {
        const u32 item = word(game, cursor - 4u);
        const Ptr<Object_089B14F0_cursor_v2> position = cursor - 4u;
        put(game, visitor, kBaseVisitorTable);
        put(game, frame.at(0x34u), 0u);
        put(game, header, 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), header);
        put(game, frame.at(0x30u), header);
        put(game, key_at, func_089B9E60(game));
        Ptr<Object_08B5F174> node = func_08BF9104(game, map, key_at);
        if (node == header || word(game, key_at) < node->f10.f0) {
            put(game, frame.at(8u), word(game, key_at));
            put(game, frame.at(0xCu), 0u);
            node = func_08BF99BC(game, map, node, frame.at(8u));
        }
        const Ptr<Object_08A5D460> handler = static_cast<u32>(func_08B62344(game, 0xCu));
        handler->f4.f0[0u] = kHandlerCallback;
        handler->f0 = kHandlerTable;
        handler->f4.f0[1u] = 0u;
        node->f10.f4 = handler;
        put(game, frame.at(0x38u), item);
        put(game, visitor, kVisitorTable);
        func_089A931C(game, self, visitor);
        const u32 object = position->f0;
        call_virtual(game, object, 0x164u, {object, self});
        func_089A9314(game, self, visitor);
        gt_core_object_release(game, position->f0);
        put(game, visitor, kVisitorTable);
        func_089FD82C(game, visitor);
        cursor = position;
    }

    func_08A5BC6C(game);
    func_08A4D2F8(game, word(game, kGameGlobal));
    u32 child = self->fBC;
    self->f108 = 0u;
    self->f10C = 0u;
    if (child != 0u) {
        call_virtual(game, child, 0x164u, {child, self});
        child = self->fBC;
        call_virtual(game, child, 0x160u, {child, self});
    }
    func_089AF5E8(game, self, word(game, frame.at(0x40u)));
    func_08BF8B48(game, word(game, vector), word(game, frame.at(0x14u)));
    const u32 storage = word(game, vector);
    if (storage != 0u) func_08A5BC54(game, storage);
    gt_libc_page_heap_heap_unlock(game, kOuterLock);
}

// 0x089B17AC: a2 = a0 + 0x18, a1 = a0 + 0x30; j 0x089B14F0 (a2 first, a1 in the delay slot; a0 unchanged).
GT_FUNCTION(0x089B17ACu, func_089B17AC, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    func_089B14F0(game, self, self + 0x30u, address_of(self->f18));
}

GT_FUNCTION(0x089B1820u, MRenderContext_clearPage, Void, (Game &game, u32, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    if (a2 == 0u) {
        func_089AB370(game, slot, a1);
        const Ptr<Object_08809BB0_1> object = word(game, slot);
        if (object == 0u) gt_core_null_object_check(game);
        func_089B17AC(game, object);
        gt_core_holder_destroy(game, slot);
    }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089B1874 (a0 = arg0, a1 = arg1, a2 = key, a3 = source): filters a pointer list and merges it with a second one. The local vector
// at sp+0x10 is reserved for the source's count (0x08BFB8DC(&vector, count)) and filled with the source pointers whose word at +0x60
// has bit 0x80 clear (the fast path stores at the end word and bumps it, a full one goes to 0x08BFB9D8(&vector, end, &source[i])).
// When nothing was kept the whole block is skipped. Otherwise the global lock 0x08CF4AA4 is taken (0x08B344E0 / 0x08B3457C), arg1 is
// copied into the local vector at sp+0x1C (0x08BFBB38(&copy, arg1)), an array of count pairs is allocated
// (0x08A5BC20(total * 8, 4)) and 0x08BF9240(base, total, &pair, &tag) builds it: first every copied element with its running index as
// the second word, except the one equal to `key`, which takes the index after a gap of the local vector's size (that gap index is
// remembered); then the local vector's elements fill the gap from there, keeping the same running index. 0x08BF933C(&temporary,
// base, end) ranges over the result and 08BFA640 / 08BFA8F8 close it. The local vector's elements are then offered the object at
// arg0 through their virtual word 0x160, the lock is taken again, arg1 is resized to `total` (0x08BF9B6C when it is bigger,
// 0x08BFB68C with the element tag at sp+4 when it is smaller) and the pairs' first words are copied into arg1's array as words, the
// lock released, and the three vectors destroyed (0x08BF8BC4 / 0x08BF8B48 and the deallocations 0x08A5BC54). v0 is that last
// deallocation's, or the capacity difference the original shifts into v0 when the local vector's begin is null.
GT_FUNCTION(0x089B1874u, func_089B1874, Void, (Game &game, Ptr<Object_08809BB0_1> a0, Ptr<Object_088219F8> a1, u32 a2, Ptr<Object_089B1874_3> a3)) {
    const Ptr<Object_08809BB0_1> arg0 = a0;  // s6
    const Ptr<Object_088219F8> arg1 = a1;  // s3
    const u32 key = a2;   // s4
    const Ptr<Object_089B1874_3> source = a3;  // s2
    Frame frame(game, 0x60u);
    const u32 kept = static_cast<u32>(static_cast<s32>((source->f4 - source->f0)) >> 2);  // s1
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x18u), 0u);
    func_08BFB8DC(game, frame.at(0x10u), kept);
    for (u32 i = 0; i != kept; ++i) {
        const Ptr<Object_08BFB9D8_2> address = source->f0 + (i << 2);
        const Ptr<Object_089B1874_element> element = address->f0;
        if ((element->f60 & 0x80u) != 0u) continue;
        const Ptr<Object_089B1874_end> end = word(game, frame.at(0x14u));
        if (end == word(game, frame.at(0x18u))) {
            func_08BFB9D8(game, frame.at(0x10u), end, address);
            continue;
        }
        if (end != 0u) end->f0 = element;
        put(game, frame.at(0x14u), end + 4u);
    }
    if (word(game, frame.at(0x10u)) != word(game, frame.at(0x14u))) {
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x24u), 0u);  // delay slot of the call
        gt_libc_page_heap_heap_lock(game, 0x08CF4AA4u);
        if (frame.at(0x1Cu) != arg1) (void)func_08BFBB38(game, frame.at(0x1Cu), pointer_cast<Object_089AFA10_2>(arg1));
        gt_libc_page_heap_heap_unlock(game, 0x08CF4AA4u);
        const u32 copied = static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2);
        const u32 local = static_cast<u32>(static_cast<s32>((word(game, frame.at(0x14u)) - word(game, frame.at(0x10u)))) >> 2);
        const u32 total = copied + local;  // s2
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), 0u);  // delay slot of the call
        const Ptr<Object_08BF9240> base0 = func_08A5BC20(game, total << 3, 4u);  // s1
        put(game, frame.at(0x30u), base0 + (total << 3));
        put(game, frame.at(0x28u), base0);
        put(game, frame.at(0x2Cu), base0);
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        func_08BF9240(game, base0, total, frame.at(8u));
        const Ptr<Object_08BF8FC0_1> base = word(game, frame.at(0x28u));  // s1, reloaded after the call
        const Ptr<Object_08BF8FC0_1> end = (total << 3) + base;         // s0
        put(game, frame.at(0x2Cu), end);
        // The original reloads the vector words and the pair base (s1) from the frame on every iteration.
        u32 index = 0u;  // a2
        u32 gap = static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2);  // t0
        for (u32 i = 0; i < static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2); ++i) {
            const u32 element = word(game, word(game, frame.at(0x1Cu)) + (i << 2));
            const Ptr<Object_089B1874_pair_base> pair_base = word(game, frame.at(0x28u));
            u32 slot = index;
            if (element == key) {
                gap = index;
                slot = index + static_cast<u32>(static_cast<s32>((word(game, frame.at(0x14u)) - word(game, frame.at(0x10u)))) >> 2);
            }
            pair_base[slot].f4 = slot;
            pair_base[slot].f0 = element;
            index = slot + 1u;
        }
        for (u32 i = 0; i < static_cast<u32>(static_cast<s32>((word(game, frame.at(0x14u)) - word(game, frame.at(0x10u)))) >> 2); ++i) {
            const u32 element = word(game, word(game, frame.at(0x10u)) + (i << 2));
            const Ptr<Object_089B1874_pair_base_v2> pair_base = word(game, frame.at(0x28u));
            pair_base[gap + i].f4 = gap + i;
            pair_base[gap + i].f0 = element;
        }
        func_08BF933C(game, frame.at(0x34u), base, end);
        if (word(game, frame.at(0x3Cu)) != 0u)
            func_08BFA640(game, base, end, word(game, frame.at(0x3Cu)), word(game, frame.at(0x38u)));
        else
            func_08BFA8F8(game, base, end);
        func_08BF8B58(game, word(game, frame.at(0x3Cu)));
        for (Ptr<u32> at = word(game, frame.at(0x10u)); at != word(game, frame.at(0x14u)); ++at) {
            const Ptr<Object_089B1874_element_v2> element = *at;
            call_pointer(game, element->f0->f160, {element, arg0});
        }
        gt_libc_page_heap_heap_lock(game, 0x08CF4AA4u);
        const u32 available = static_cast<u32>(static_cast<s32>((arg1->f4 - arg1->f0)) >> 2);
        put(game, frame.at(4u), 0u);
        if (total < available) {
            func_08BF9B6C(game, pointer_cast<Object_08BF9B6C>(arg1), arg1->f0 + (total << 2), arg1->f4);
        } else {
            func_08BFB68C(game, arg1, arg1->f4, total - available, frame.at(4u));
        }
        for (u32 i = 0; i != total; ++i) bits(arg1->f0->f0[i]) = word(game, base + (i << 3));
        gt_libc_page_heap_heap_unlock(game, 0x08CF4AA4u);
        func_08BF8BC4(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)));
        const u32 pairs = word(game, frame.at(0x28u));
        if (pairs != 0u) (void)func_08A5BC54(game, pairs);
        func_08BF8B48(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));
        const u32 copy = word(game, frame.at(0x1Cu));
        if (copy != 0u) (void)func_08A5BC54(game, copy);
    }
    func_08BF8B48(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
    const u32 kept_begin = word(game, frame.at(0x10u));
    if (kept_begin != 0u)
        func_08A5BC54(game, kept_begin);
    else
        {}
}

// 0x089B1CC8 (a0 = object, a1, a2): 0x089B1874(object, object + 0x30, a1, a2); tail 0x089AFA10(object, object + 0x30,
// object + 0x18).
GT_FUNCTION(0x089B1CC8u, func_089B1CC8, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 second, u32 third)) {
    const Ptr<Object_088219F8> block = self + 0x30u;
    {
        Frame frame(game, 0x10u);
        func_089B1874(game, self, block, second, third);
    }
    func_089AFA10(game, self, block, address_of(self->f18));
}

// 0x089B1FCC (a0 = object, a1): 0x089B1874(object, object + 0x30, 0, a1); the same tail call.
GT_FUNCTION(0x089B1FCCu, func_089B1FCC, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 second)) {
    const Ptr<Object_088219F8> block = self + 0x30u;
    {
        Frame frame(game, 0x10u);
        func_089B1874(game, self, block, 0u, second);
    }
    func_089AFA10(game, self, block, address_of(self->f18));
}

// Pushes a page of count elements from source onto the render context, taking the page argument and leaving a0 unused.
GT_FUNCTION(0x089B2014u, MRenderContext_pushPage, Void, (Game &game, u32, u32 argument, u32 count, Ptr<Object_0880B184_2> source)) {
    Frame frame(game, 0x60u);
    if (static_cast<s32>(count) <= 0) return;
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    u32 object = source->f0;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = source->f0;
    }
    if (call_virtual(game, object, 0x78u, {object}).v0 != 0u) {
        object = source->f0;
        if (object == 0u) {
            gt_core_null_object_check(game);
            object = source->f0;
        }
        count = call_virtual(game, object, 0x7Cu, {object}).v0;
        const Ptr<u8> end = word(game, frame.at(0x20u));
        const Ptr<u8> begin = word(game, frame.at(0x1Cu));
        const u32 capacity = (end - begin) >> 2;
        put(game, frame.at(0x08u), 0u);
        if (count < capacity) {
            func_08BF9B6C(game, frame.at(0x1Cu), begin + count * 4u, end);
        } else {
            func_08BFB68C(game, frame.at(0x1Cu), end, count - capacity, frame.at(0x08u));
        }
        for (u32 index = 0u; count != 0u;) {
            const u32 element = source->f0;
            const Ptr<u32> slot = word(game, frame.at(0x1Cu)) + index * 4u;
            if (element == 0u) gt_core_null_object_check(game);
            call_virtual(game, element, 0x84u, {frame.at(0x14u), element, index});
            func_089A354C(game, frame.at(0x18u), frame.at(0x14u));
            *slot = word(game, frame.at(0x18u));
            gt_core_holder_destroy(game, frame.at(0x18u));
            gt_core_holder_destroy(game, frame.at(0x14u));
            ++index;
            if (count == index) break;
        }
    } else {
        const Ptr<u8> end = word(game, frame.at(0x20u));
        const Ptr<u8> begin = word(game, frame.at(0x1Cu));
        const u32 capacity = (end - begin) >> 2;
        put(game, frame.at(0x04u), 0u);
        if (count < capacity) {
            func_08BF9B6C(game, frame.at(0x1Cu), begin + count * 4u, end);
        } else {
            func_08BFB68C(game, frame.at(0x1Cu), end, count - capacity, frame.at(0x04u));
        }
        Ptr<Object_0880B184_2> cursor = source;
        for (u32 index = 0u; count != 0u;) {
            const Ptr<u32> slot = word(game, frame.at(0x1Cu)) + index * 4u;
            func_089A354C(game, frame.at(0x10u), cursor);
            *slot = word(game, frame.at(0x10u));
            gt_core_holder_destroy(game, frame.at(0x10u));
            ++index;
            ++cursor;
            if (count == index) break;
        }
    }
    func_089AB370(game, frame.at(0x0Cu), argument);
    const Ptr<Object_08809BB0_1> container = word(game, frame.at(0x0Cu));
    if (container == 0u) gt_core_null_object_check(game);
    func_089B1FCC(game, container, frame.at(0x1Cu));
    gt_core_holder_destroy(game, frame.at(0x0Cu));
    func_08BF8B48(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));
    const u32 begin = word(game, frame.at(0x1Cu));
    if (begin != 0u) func_08A5BC54(game, begin);
}

// 0x089B22A4 (a0 = object, a1 = value): 0x089AB800 on the object, then three calls on the pair (+0x30, +0x18) — the
// value goes into the second one as a3 with a2 = 0 — then 0x089AB8A8 on the object (a tail call).
GT_FUNCTION(0x089B22A4u, func_089B22A4, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 value)) {
    const Ptr<Object_089AFA10_2> second_area = address_of(self->f18);
    const Ptr<Object_088219F8> first_area = self + 0x30u;
    Frame frame(game, 0x20u);
    func_089AB800(game, self);
    func_089B14F0(game, self, first_area, second_area);
    func_089B1874(game, self, first_area, 0u, value);
    func_089AFA10(game, self, first_area, second_area);
    frame.close();
    func_089AB8A8(game, self);
}

// Script binding of `self`'s class: calls its virtual +0x108 for a temporary string, renews the weak reference at +0x38 with
// the object from 0x08A76A94, then registers every method and attribute (name, handler or 8-byte descriptor).
GT_FUNCTION(0x089B25B4u, func_089B25B4, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 virtual_method = self->f0->f108;
    func_08B85EB8(game, name_slot, 0x08CA50C4u, frame.at(1u));
    call_pointer(game, virtual_method, {self, name_slot});
    const u32 text = word(game, name_slot);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }

    const Ptr<Object_08808D54> created = func_08A76A94(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    const auto method = [&](Ptr<u8> name, u32 handler) { return func_08B87108(game, self, name, handler); };
    const auto attribute = [&](Ptr<u8> name, u32 handler) { func_08B878E8(game, self, name, handler, handler); };
    // Copies one 8-byte constant describing a property to the stack and gives the copy.
    const auto property = [&](u32 offset, Ptr<Object_089B25B4_source_property> source) {
        const u32 high = source->f4;
        const u32 low = source->f0;
        const u32 copy = frame.at(offset);
        put(game, copy, low);
        put(game, copy + 4u, high);
        return copy;
    };
    // The same with two constants (the copies are 8 bytes apart).
    const auto property_pair = [&](auto registrar, u32 name, u32 offset, Ptr<Object_089B25B4_first_source_property_pair> first_source, Ptr<Object_089B25B4_second_source_property_pair> second_source) {
        const u32 first_high = first_source->f4;
        const u32 second_high = second_source->f4;
        const u32 first_low = first_source->f0;
        const u32 second_low = second_source->f0;
        const u32 first = frame.at(offset);
        const u32 second = frame.at(offset - 8u);
        put(game, first, first_low);
        put(game, first + 4u, first_high);
        put(game, second, second_low);
        put(game, second + 4u, second_high);
        registrar(game, self, name, first, second);
    };

    method(0x08CA5200u, 0x089B2324u);
    method(0x08CA520Cu, 0x089B2014u);
    method(0x08CA5218u, 0x089B1D10u);
    method(0x08CA5224u, 0x089AFE00u);
    method(0x08CA5230u, 0x089B1820u);
    func_08BFB644(game, self, 0x08CA523Cu, property(0xE0u, 0x08C8C8D8u));
    func_08BFB644(game, self, 0x08CA524Cu, property(0xD8u, 0x08C8C8D0u));
    func_08BFD13C(game, self, 0x08CA525Cu, property(0xD0u, 0x08C8C8C8u));
    func_08BFD13C(game, self, 0x08CA526Cu, property(0xC8u, 0x08C8C8C0u));
    method(0x08CA527Cu, 0x089AB5D8u);
    method(0x08CA5284u, 0x089AEF20u);
    method(0x08CA528Cu, 0x089AECECu);
    method(0x08CA5298u, 0x089AEBE4u);
    method(0x08CA52A8u, 0x089A890Cu);
    method(0x08CA52B0u, 0x089A890Cu);
    method(0x08CA52B8u, 0x089AB54Cu);
    method(0x08CA52C4u, 0x089AB4F4u);
    method(0x08CA52D8u, 0x089AB49Cu);
    method(0x08CA52ECu, 0x089AB444u);
    method(0x08CA52FCu, 0x089AB3ECu);
    method(0x08CA530Cu, 0x089AF064u);
    method(0x08CA5318u, 0x089AF1CCu);
    func_08BFCC68(game, self, 0x08CA5324u, property(0xC0u, 0x08C8C8B8u));
    func_08BFCC68(game, self, 0x08CA5334u, property(0xB8u, 0x08C8C8B0u));
    method(0x08CA5344u, 0x089AEB0Cu);
    method(0x08CA5350u, 0x089AD804u);
    func_08B8D51C(game, self, 0x08CA5364u, 0x089AD804u, 0u);
    method(0x08CA536Cu, 0x089AE690u);
    method(0x08CA5378u, 0x089AE57Cu);
    method(0x08CA5388u, 0x089AD88Cu);
    method(0x08CA5398u, 0x089AB3B0u);
    method(0x08CA53A8u, 0x089AD9FCu);
    method(0x08CA53BCu, 0x089ADA98u);
    method(0x08CA53D0u, 0x089ABA7Cu);
    property_pair(func_08BFB06C, 0x08CA53E8u, 0xB0u, 0x08C8C8A8u, 0x08C8C8A0u);
    property_pair(func_08BFB4E0, 0x08CA53F0u, 0xA0u, 0x08C8C898u, 0x08C8C890u);
    attribute(0x08CA53FCu, 0x089ADB38u);
    property_pair(func_08BFB06C, 0x08CA5404u, 0x90u, 0x08C8C888u, 0x08C8C880u);
    attribute(0x08CA540Cu, 0x089ADC30u);
    attribute(0x08CA541Cu, 0x089A8918u);
    attribute(0x08CA5428u, 0x089ADD40u);
    property_pair(func_08BFB364, 0x08CA5440u, 0x80u, 0x08C8C878u, 0x08C8C870u);
    property_pair(func_08BFB1E8, 0x08CA5448u, 0x70u, 0x08C8C868u, 0x08C8C860u);
    property_pair(func_08BFB06C, 0x08CA5450u, 0x60u, 0x08C8C858u, 0x08C8C850u);
    attribute(0x08CA5460u, 0x089ADE38u);
    attribute(0x08CA5474u, 0x089B04FCu);
    func_08BEEBB4(game, self, 0x08CA5480u, 0u, 0x089AB9FCu);
    func_08BEEBB4(game, self, 0x08CA5490u, 0u, 0x089AFF8Cu);
    func_08B8D51C(game, self, 0x08CA54A0u, 0x089ADF28u, 0u);
    method(0x08CA54ACu, 0x089ADF70u);
    func_08BFCFA0(game, self, 0x08CA54C0u, property(0x50u, 0x08C8C848u));
    property_pair(func_08BFB06C, 0x08CA54D4u, 0x48u, 0x08C8C840u, 0x08C8C838u);
    property_pair(func_08BFB06C, 0x08CA54E4u, 0x38u, 0x08C8C830u, 0x08C8C828u);
    func_08BFCE04(game, self, 0x08CA54F4u, property(0x28u, 0x08C8C820u));
    func_08BFCC68(game, self, 0x08CA5504u, property(0x20u, 0x08C8C818u));
    func_08BFCC68(game, self, 0x08CA551Cu, property(0x18u, 0x08C8C810u));
    func_08BFCC68(game, self, 0x08CA5534u, property(0x10u, 0x08C8C808u));
    func_08BFCC68(game, self, 0x08CA554Cu, property(0x08u, 0x08C8C800u));
    return method(0x08CA5564u, 0x089AC020u);
}

// Writes at a0 the point at a1 plus (1 - t) * pair / 2, with pair = (a1+8, a1+0xC) and t = f12, and t * pair at a0+8
// and a0+0xC. Returns a0. All loads happen before the stores, as in the original.
GT_FUNCTION(0x089B30A8u, func_089B30A8, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector4> base, float t)) {
    const float pair_x = base->z;
    const float pair_y = base->w;
    const float point_x = base->x;
    const float point_y = base->y;
    const float half = std::bit_cast<float>(0x3F000000u);
    const float scaled_x = hot::psp_mul(pair_x, t);
    const float scaled_y = hot::psp_mul(pair_y, t);
    const float out_x = hot::psp_mul(pair_x - scaled_x, half) + point_x;
    const float out_y = hot::psp_mul(pair_y - scaled_y, half) + point_y;
    out->z = scaled_x;
    out->w = scaled_y;
    out->x = out_x;
    out->y = out_y;
}

GT_FUNCTION(0x089B3404u, func_089B3404, Word, (Game &game)) {
    return word(game, 0x08CF4B8Cu);
}

GT_FUNCTION(0x089B3410u, func_089B3410, Word, (Game &game)) {
    return func_089B3404(game);
}

GT_FUNCTION(0x089B3418u, func_089B3418, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4B8Cu, answer);
    return result;
}

GT_FUNCTION(0x089B343Cu, func_089B343C, Word, (Game &game)) {
    put(game, 0x08CF4B8Cu, 0u);
    return ((0x08CF4B8Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B3448u, func_089B3448, Word, (Game &game, Ptr<Object_089B3448> self, Ptr<Object_089B3448_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089B3448_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089B3448_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089B3484u, func_089B3484, Void, (Game &game, u32 self, Ptr<Object_089B3448> a1)) {
    Frame frame(game, 0x10u);
    func_08A037A4(game, self, a1 + 0x11Cu);
}

// Walks self+0xF4 through func_08968E68 until a node has bit 0x10 of its word +0x60; answers 1 then, 0 when the walk ends.
GT_FUNCTION(0x089B34F8u, func_089B34F8, Word, (Game &game, Ptr<Object_089B34F8> self)) {
    Frame frame(game, 0x10u);
    Ptr<Object_08808D54> node = self->fF4;
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        if ((node->f58.f8 & 0x10u) != 0u) {
            return 1u;
        }
        const Ptr<Object_08808D54> next = func_08968E68(game, node);
        if (next == 0u) {
            return 0u;
        }
        node = next;
    }
}

// func_08AB5500 with other constants:
GT_FUNCTION(0x089B3558u, func_089B3558, Void, (Game &game, Ptr<Object_089B34B0> a0, u32 a1)) {
    func_089B34B0(game, a0, a1 & 0xFFu);
}

// func_089B3560(this, x) -> this, after func_08AA4748(this, x + 0x118).
GT_FUNCTION(0x089B3560u, func_089B3560, Void, (Game &game, u32 self, Ptr<Object_089B3560_1> a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AA4748(game, self, address_of(a1->f118));
    }
}

GT_FUNCTION(0x089B358Cu, func_089B358C, Void, (Game &game, Ptr<Object_089B3448> a0)) {
    func_08B487B8(game, a0 + 0x120u);
}

// func_089B45EC with other constants:
GT_FUNCTION(0x089B3594u, func_089B3594, Void, (Game &game, Ptr<Object_089B3448> self)) {
    {
        Frame frame(game, 0x10u);
        func_089BA5D4(game, pointer_cast<Object_08969B48>(self));
    }
    func_089B358C(game, self);
}

// func_089B3688(this, p, q) -> func_08B488BC(this + 0x120, *p, *q).
GT_FUNCTION(0x089B3688u, func_089B3688, Word, (Game &game, Ptr<Object_089B3448> a0, Ptr<Object_08808608> a1, Ptr<Object_089B3688_2> a2)) {
    return func_08B488BC(game, a0 + 0x120u, a1->f0[0u], a2->f0);
}

GT_FUNCTION(0x089B3698u, func_089B3698, Word, (Game &game, u32 out, Ptr<Object_089B3698_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_089B3410(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// func_089B3704(this): the virtual +0x130 of the object at +0x11C when set, then func_089BCB40(this).
GT_FUNCTION(0x089B3704u, func_089B3704, Void, (Game &game, Ptr<Object_089B3448> self)) {
    const u32 object = self->f118.f0[1u];
    if (object != 0u) {
        Frame frame(game, 0x10u);
        call_slot(game, object, 0x130u, {object});
    }
    func_089BCB40(game, self);
}

GT_FUNCTION(0x089B3744u, func_089B3744, Word, (Game &game, u32 out, Ptr<Object_089B3744_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089B3410(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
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

// func_089B37F0(this): func_08A004D0, then +0x11C = func_08A03794's null value.
GT_FUNCTION(0x089B37F0u, func_089B37F0, Void, (Game &game, Ptr<Object_089B3448> self)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    {
        Frame frame(game, 0x20u);
        (void)func_08A004D0(game, self);
    }
    {
        Ptr<Object_08808608> out = self + 284u;
        Frame frame(game, 0x20u);
        (void)func_08A03794(game, frame.at(0u), kNullValue);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

GT_FUNCTION(0x089B3840u, func_089B3840, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089B3744(game, out, source);
}

GT_FUNCTION(0x089B390Cu, func_089B390C, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08A013D0(game, self, 0x08CF6ED8u);
    }
    return func_089B3744(game, self, name);
}

GT_FUNCTION(0x089B394Cu, func_089B394C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013C0(game, a0, a1);
}

GT_FUNCTION(0x089B3954u, func_089B3954, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013C0(game, a0, a1);
}

GT_FUNCTION(0x089B395Cu, func_089B395C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A013D0(game, a0, a1);
}

GT_FUNCTION(0x089B3964u, func_089B3964, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A013D0(game, a0, a1);
}

// func_089B396C(this, const holder *h): the holder +0x11C takes h; with an object, func_089BA6CC(it, +0xE8)
// and func_08A7CE50(this, +0x11C).
GT_FUNCTION(0x089B396Cu, func_089B396C, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089B396C_1> h)) {
    {
        Frame frame(game, 0x10u);
        if (self + 284u != h) (void)gt_core_holder_reset(game, self + 284u, h->f0);
        const Ptr<Object_08808D54> object = self->f11C.f0;
        if (object == 0u) return;
        (void)func_089BA6CC(game, object, address_of(self->fE8));
    }
    func_08A7CE50(game, self, address_of(self->f11C));
}

GT_FUNCTION(0x089B39DCu, func_089B39DC, Void, (Game &game, u32 self, Ptr<Object_089B3448> a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B88F44(game, self, address_of(a1->f118));
    }
}

GT_FUNCTION(0x089B3A08u, func_089B3A08, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76CC4u + 0x8u);
    func_08BE9B60(game, 0x08D76CC4u, argument_value);
}

GT_FUNCTION(0x089B3A58u, func_089B3A58, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BFD278(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

// func_089C0EA8 with other constants:
GT_FUNCTION(0x089B3CE4u, MProject_getDir, Word, (Game &game, u32 out, u32 incoming_a1)) {
    Frame frame(game, 0x30u);
    func_089B3840(game, frame.at(0x4u), incoming_a1);
    const Ptr<Object_089B3560_1> object = word(game, frame.at(0x4u));
    if (object == 0u) gt_core_null_object_check(game);
    func_089B3560(game, frame.at(8u), object);
    func_08A6D2D4(game, frame.at(12u), frame.at(8u));
    u32 release_arg = frame.at(8u);
    if (out != frame.at(12u)) {
        release_arg = word(game, frame.at(12u));
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, frame.at(12u));
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    return gt_core_holder_destroy(game, frame.at(0x4u));
}

// 0x089B3F78 (a0 = the object, a destructor): the vtables 0x08CBB320 at *this and 0x08CBB578 at +0x38, 0x08B48804(this
// + 0x120) and 0x08A5B9EC(this + 0x11C), then the block at +0x118 released like 0x08B87CAC does, and 0x08A0298C(this).
GT_FUNCTION(0x089B3F78u, func_089B3F78, Word, (Game &game, Ptr<Object_089B3448> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CBB320u;
    self->f38 = 0x08CBB578u;
    func_08B48804(game, self + 0x120u);
    gt_core_holder_destroy(game, self + 0x11Cu);
    const u32 block = self->f118.f0[0u];
    const u32 inner = block - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 reference = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(reference) <= 0) func_08B8542C(game, inner);
    }
    return func_08A0298C(game, pointer_cast<Object_08970758>(self));
}

} // namespace gt::game
