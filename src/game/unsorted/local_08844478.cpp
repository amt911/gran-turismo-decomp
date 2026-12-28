// Functions that share the helpers of this file.
#include "gt/types/0881.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};

constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};

constexpr StreamSlots kByteSlots{1u, 4u, 8u};

// `std::string(begin, end)` for a narrow range: the representation (length, capacity, refcount, then the text) comes from
// `allocate(length, 0)`; the empty range shares `empty_representation`. Returns the text pointer.
u32 construct_string(Game &game, u32 begin, u32 end, u32 empty_representation, u32 null_message, u32 allocate, u32 terminator_address) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    u32 text;
    if (begin == end) {
        text = empty_representation + 0xCu;
    } else {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) func_08B5AADC(game, null_message);
        const u32 representation = call_address(game, allocate, {length, 0u}).v0;
        text = representation + 0xCu;
        if (length == 1u) {
            answer = u8_at(game, begin);
            put8(game, representation + 0xCu, static_cast<u8>(answer));
        } else {
            gt_libc_memcpy(game, text, begin, length);
        }
        const u32 terminator = u8_at(game, terminator_address);
        put(game, representation, length);
        put(game, representation + 8u, 0u);
        put8(game, text + length, static_cast<u8>(terminator));
    }
    return text;
}

// Drops one reference on each object of the pointer table [begin, end) (pairs of 8 bytes, the object at +4): at the last strong
// reference (+4) the object's virtual +8 runs, then the same for the weak count (+8) with the virtual +0xC.
void release_range(Game &game, u32 node, u32 end, u32 a2) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    if (node == end) return;
    do {
        const u32 object = word(game, node + 4u);
        node += 8u;
        if (object == 0u) continue;
        u32 count = word(game, object + 4u);
        put(game, object + 4u, count - 1u);
        if (count != 1u) continue;
        u32 vtable = word(game, object);
        answer = word(game, vtable + 8u);
        call_pointer(game, answer, {object, end, a2});
        count = word(game, object + 8u);
        put(game, object + 8u, count - 1u);
        if (count != 1u) continue;
        vtable = word(game, object);
        answer_2 = word(game, vtable + 0xCu);
        call_pointer(game, answer_2, {object});
    } while (node != end);
}

u32 release_object(Game &game, u32 object) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 count = word(game, object + 4u);
    put(game, object + 4u, count - 1u);
    if (count != 1u) return 1u;
    u32 vtable = word(game, object);
    answer = word(game, vtable + 8u);
    call_pointer(game, answer, {object});
    count = word(game, object + 8u);
    put(game, object + 8u, count - 1u);
    if (count != 1u) return 1u;
    vtable = word(game, object);
    answer_2 = word(game, vtable + 0xCu);
    return call_pointer(game, answer_2, {object}).v0;
}

// A lazily created singleton: a0 (low byte) non-zero destroys it, zero creates it when it does not exist yet. `slot` holds the
// pointer, `size` is the allocation, `constructor` builds it; returns the pointer.
u32 manage_singleton(Game &game, u32 a0, u32 slot, u32 size, u32 constructor, u32 message, u32 self_address) {
    Frame frame(game, 0x20u);
    const u32 destroy = a0 & 0xFFu;
    const u32 existing = word(game, slot);
    if (destroy != 0u) {
        if (existing != 0u) gt_core_object_release(game, existing);
        put(game, slot, 0u);
    } else if (existing == 0u) {
        const u32 object = func_08A5BC20(game, size, 4u);
        call_address(game, constructor, {object});
        put(game, slot, object);
        gt_core_object_retain(game, object);
        func_08A9DD14(game, frame.at(0u));
        const u32 target = word(game, frame.at(0u));
        if (target == 0u) gt_core_null_object_check(game);
        func_08A9BACC(game, target, self_address);
        gt_core_holder_destroy(game, frame.at(0u));
    }
    return word(game, slot);
}

} // namespace

GT_FUNCTION(0x08844478u, func_08844478, Void, (Game &game, Ptr<Object_08843B00> self, Ptr<Object_08844478_1> argument_value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD898u;
    const Ptr<Object_088D43A8> member = static_cast<u32>(func_08B62344(game, 0x88u));
    func_088D4508(game, member, argument_value);
    self->f14.f0 = member;
    {
        const Ptr<u32> object = 0x08D75190u + 8u;
        const u32 guard_byte = sext(u8_at(game, 0x08D75190u), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(func_08B6441C(game, 0x08D75190u));
            if (answer != 0u) {
                *object = 0x08CBEC08u;
                func_08B64494(game, 0x08D75190u);
            }
        }
    }
    self->f14.f4 = 0x08D75190u + 8u;
}

GT_FUNCTION(0x08846374u, func_08846374, Void, (Game &game, Ptr<Object_08845A78> self, Ptr<Object_08846374_1> argument_value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD678u;
    const Ptr<Object_08894574> member = static_cast<u32>(func_08B62344(game, 0x8u));
    func_08894574(game, member, argument_value);
    self->f14.f0 = member;
    {
        const Ptr<u32> object = 0x08D751B0u + 8u;
        const u32 guard_byte = sext(u8_at(game, 0x08D751B0u), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(func_08B6441C(game, 0x08D751B0u));
            if (answer != 0u) {
                *object = 0x08CBED68u;
                func_08B64494(game, 0x08D751B0u);
            }
        }
    }
    self->f14.f4 = 0x08D751B0u + 8u;
}

GT_FUNCTION(0x08848D00u, func_08848D00, Void, (Game &game, Ptr<Object_08846E60> self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD568u;
    const Ptr<Object_08861CB0_1> member = static_cast<u32>(func_08B62344(game, 0x8u));
    func_088D671C(game, member, argument_value);
    self->f14.f0 = member;
    {
        const Ptr<Object_08B8DDF4> object = 0x08D751C0u + 8u;
        const u32 guard_byte = sext(u8_at(game, 0x08D751C0u), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(func_08B6441C(game, 0x08D751C0u));
            if (answer != 0u) {
                object->f0 = 0x08CBED98u;
                func_08B64494(game, 0x08D751C0u);
            }
        }
    }
    self->f14.f4 = 0x08D751C0u + 8u;
}

GT_FUNCTION(0x0884F5BCu, func_0884F5BC, Void, (Game &game, Ptr<Object_0884D3E0> self, Ptr<Object_0884F2C4_1> argument_value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBD018u;
    const Ptr<Object_08866510_4> member = static_cast<u32>(func_08B62344(game, 0x30u));
    func_08897D9C(game, member, argument_value);
    self->f14.f0 = member;
    {
        const Ptr<u32> object = 0x08D751D0u + 8u;
        const u32 guard_byte = sext(u8_at(game, 0x08D751D0u), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(func_08B6441C(game, 0x08D751D0u));
            if (answer != 0u) {
                *object = 0x08CBEDC8u;
                func_08B64494(game, 0x08D751D0u);
            }
        }
    }
    self->f14.f4 = 0x08D751D0u + 8u;
}

// Sets self's vtable to 0x08CBD238, makes an 8-byte object of 0x08B62344 with 0x088A79AC (arg byte) and stores it at self+0x14.
// Then a function-local static (guard 0x08D751E0, object 0x08D751E8 with vtable 0x08CBF2D8) is built on first use and
// stored at self+0x18.
GT_FUNCTION(0x08857BECu, func_08857BEC, Void, (Game &game, Ptr<Object_0881B068> self, u32 a1)) {
    const u32 arg = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0[0u].f0 = 0x08CBD238u;
        const Ptr<Object_0881AFA0_1> part = static_cast<u32>(func_08B62344(game, 8u));
        func_088A79AC(game, part, arg);
        self->f0[1u].f0 = pointer_cast<Object_08808608>(part);
        const Ptr<u8> guard = 0x08D751E0u;
        const Ptr<Object_08B859C4_1> object = 0x08D751E8u;
        if (sext(*guard, 8u) == 0u) {
            const u32 acquired = static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(guard)));
            if (acquired != 0u) {
                object->f0 = 0x08CBF2D8u;
                func_08B64494(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        self->f0[1u].f4 = object;
    }
}

GT_FUNCTION(0x08970E44u, func_08970E44, Word, (Game &game, Ptr<Object_08965ED4> self, Ptr<Object_08970E44_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_08970E44_1> stream = a1;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08970E44_vtable> vtable = stream->f0;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, 0x08CCD978u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return func_08965ED4(game, self, value);
}

GT_FUNCTION(0x089711DCu, func_089711DC, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089711DC_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_089711DC_1> stream = a1;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_089711DC_vtable> vtable = stream->f0;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, 0x08CCD978u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return func_08966610(game, self, value);
}

GT_FUNCTION(0x08971948u, func_08971948, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08971948_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_08971948_1> stream = a1;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08971948_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, 0x08CCD9C0u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return func_08966074(game, self, value);
}

// Reads a byte from the stream a1 (tag 0x08CCD9C0u) and calls 0x08966050u with self in a0 and that byte in a1.
GT_FUNCTION(0x08972650u, func_08972650, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08972650_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_08972650_1> stream = a1;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08972650_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, 0x08CCD9C0u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return func_08966050(game, self, value);
}

GT_FUNCTION(0x089A0558u, func_089A0558, Word, (Game &game, Ptr<Object_0899D050> self, Ptr<Object_089A0558_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_089A0558_1> stream = a1;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089A0558_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, 0x08CCD9C0u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return func_0899D050(game, self, value);
}

// Reads a word from the stream a1 (tag 0x08CCD978u) and calls 0x08A0D4D4u with self in a0 and that word in a1.
GT_FUNCTION(0x08A0E3F4u, func_08A0E3F4, Word, (Game &game, Ptr<Object_08976D14> self, Ptr<Object_08A0E3F4_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_08A0E3F4_1> stream = a1;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08A0E3F4_vtable> vtable = stream->f0;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, 0x08CCD978u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return func_08A0D4D4(game, self, value);
}

GT_FUNCTION(0x08A0E4ACu, func_08A0E4AC, Word, (Game &game, Ptr<Object_08976D14> self, Ptr<Object_08A0E4AC_1> a1)) {
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    {
        const Ptr<Object_08A0E4AC_1> stream = a1;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08A0E4AC_vtable> vtable = stream->f0;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, 0x08CCD978u);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, 0x08CCD990u);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return func_08A0D4B0(game, self, value);
}

GT_FUNCTION(0x08A2DC28u, func_08A2DC28, Void, (Game &game, Ptr<Object_08A2D540> self, Ptr<Object_088D45D8_1> argument_value)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBE6A0u;
    const Ptr<Object_088D4768_1> member = static_cast<u32>(func_08B62344(game, 0x28u));
    func_08B0A0CC(game, member, argument_value);
    self->f14.f0 = member;
    {
        const Ptr<u32> object = 0x08D77148u + 8u;
        const u32 guard_byte = sext(u8_at(game, 0x08D77148u), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(func_08B6441C(game, 0x08D77148u));
            if (answer != 0u) {
                *object = 0x08CD1E00u;
                func_08B64494(game, 0x08D77148u);
            }
        }
    }
    self->f14.f4 = 0x08D77148u + 8u;
}

// `std::string(begin, end)` for a narrow range with allocator 0x08B8543C and the terminator byte at 0x08CB7430 (same shape as
// 0x08B93C20, which has its own allocator).
GT_FUNCTION(0x08B8D8B4u, func_08B8D8B4, Word, (Game &game, Ptr<u8> begin, Ptr<Object_08B8D8B4_1> end)) {
    return construct_string(game, begin, end, 0x08D74FD0u, 0x08C9C3A0u, 0x08B8543Cu, 0x08CB7430u);
}

GT_FUNCTION(0x08B93C20u, func_08B93C20, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return construct_string(game, begin, end, 0x08D75298u, 0x08C9F688u, 0x08B93B20u, 0x08CBF760u);
}

GT_FUNCTION(0x08B946E4u, func_08B946E4, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return construct_string(game, begin, end, 0x08D75298u, 0x08C9F688u, 0x08B93B20u, 0x08CBF760u);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
GT_FUNCTION(0x08BA76B8u, func_08BA76B8, Void, (Game &game, Ptr<Object_08BA76B8> node, Ptr<Object_08BA76B8_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

GT_FUNCTION(0x08BA7C74u, func_08BA7C74, Void, (Game &game, Ptr<Object_08BA7C74> node, Ptr<Object_08BA76B8_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BA8D90u, func_08BA8D90, Void, (Game &game, Ptr<Object_08BA8D90> node, Ptr<Object_08BA8D90_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BC0750u, func_08BC0750, Void, (Game &game, u32 node, u32 end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BC08E4u, func_08BC08E4, Void, (Game &game, Ptr<Object_08BC08E4> node, Ptr<Object_08BC08E4_1> end, u32)) {
    Frame frame(game, 0x20u);
    while (node != end) {
        const Ptr<Object_08BC08E4_object> object = node->f4;
        if (object != 0u) release_object(game, object);
        ++node;
    }
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BDC0D0u, func_08BDC0D0, Void, (Game &game, Ptr<Object_08BDC0D0> node, u32 end, u32)) {
    Frame frame(game, 0x20u);
    while (node != end) {
        const Ptr<Object_08BC08E4_object> object = node->f4;
        if (object != 0u) release_object(game, object);
        ++node;
    }
}

GT_FUNCTION(0x08C01CE4u, func_08C01CE4, Word, (Game &game, u32 a0)) {
    return manage_singleton(game, a0, 0x08D76DA4u, 0x80u, 0x089C99DCu, 0x08CA6398u, 0x08C01CE4u);
}

GT_FUNCTION(0x08C1AA80u, func_08C1AA80, Word, (Game &game, u32 a0)) {
    return manage_singleton(game, a0, 0x08D77158u, 0x14u, 0x08A31D30u, 0x08CACB38u, 0x08C1AA80u);
}

GT_FUNCTION(0x08C1B2BCu, func_08C1B2BC, Word, (Game &game, u32 a0)) {
    return manage_singleton(game, a0, 0x08D7715Cu, 0x28u, 0x08A35594u, 0x08CACEFCu, 0x08C1B2BCu);
}

} // namespace gt::game
