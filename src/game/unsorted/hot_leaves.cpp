// Small leaf functions the race path calls hundreds of thousands of times, picked with a call probe
// (GT_PROBE_SYMBOLS over every undone function). Their classes and subsystems aren't known yet, so
// they keep their addresses as names; each comment says what the code does. Written from the asm.

#include "gt/fpu.hpp"
#include "gt/vfpu.hpp"
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace {

// s0-s7: the original saves and restores them, so a body may set them for a callee that spills them.
class SavedS {
public:
    explicit SavedS(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedS() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedS(const SavedS &) = delete;
    SavedS &operator=(const SavedS &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
};
// The values the original holds in s0, s1, ... while it calls (in that order), given back at the end of the block. A callee that saves those
// registers leaves them on the stack, and some routine later reads that memory as a structure it never cleared.
class HeldValues {
public:
    HeldValues(psprecomp::AllegrexContext &ctx, std::initializer_list<std::uint32_t> values) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        unsigned reg = 16u;
        for (const std::uint32_t value : values) ctx.gpr[reg++] = value;
    }
    ~HeldValues() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    HeldValues(const HeldValues &) = delete;
    HeldValues &operator=(const HeldValues &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
};


constexpr std::uint32_t kNestedLockCount = 0x08CF4C54u;  // the nesting depth of func_089B8980
constexpr std::uint32_t kNestedLockMutex = 0x08CF4C2Cu;  // the lock it takes on the first entry
constexpr std::uint32_t kHeapLock = 0x08B344E0u;         // gt::libc::page_heap::heap_lock (mutex *)
constexpr std::uint32_t kHeapUnlock = 0x08B3457Cu;       // gt::libc::page_heap::heap_unlock (mutex *)
constexpr std::uint32_t kAllocateAligned = 0x08B2B4D8u;  // (alignment, size)

std::uint32_t word(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load32(address); }
float float_at(psprecomp::Runtime &rt, std::uint32_t address) { return std::bit_cast<float>(rt.memory().load32(address)); }

} // namespace

// --- element addresses: this->array + index * stride (+ offset) ---

// The current-entry accessors of one class: entries (0x40 bytes) at +0xB0, the current index at +0xB4.
std::uint32_t current_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return word(rt, ctx.gpr[4] + 0xB0u) + (word(rt, ctx.gpr[4] + 0xB4u) << 6);
}
// --- flags ---

// --- stores ---

// --- text and memory ---

// --- a nesting lock ---

} // namespace gt::game


// --- batch 2 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kSlotCount = 0x088D9F80u;       // (this) -> how many 0x2F8-byte slots are in use
constexpr std::uint32_t kSlotLink = 0x088E70B0u;        // func_088E70B0 below
constexpr std::uint32_t kByteAt70 = 0x08899E34u;        // func_08899E34 below
constexpr std::uint32_t kKindTable = 0x08CDE148u;       // u8[256], indexed by the byte at +0x2D
constexpr std::uint32_t kBigRecords = 0x08CE6E10u;      // 0xB60-byte records
constexpr std::uint32_t kEmptyListVtable = 0x08CD2318u;

std::uint32_t slot(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t i) {
    return word(rt, self + 0xC0u) + i * 0x2F8u;
}

} // namespace

// func_088CB360(i) -> &records[i] (0xB60 bytes each; a madd, so HI changes too).
void func_088CB360(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32) | kBigRecords;
    const auto product = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[4])) * 0xB60);
    const std::uint64_t sum = accumulator + product;
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(sum >> 32);
    ctx.gpr[2] = ctx.lo;
}

} // namespace gt::game

GT_DECOMP(0x088CB360u, gt::game::func_088CB360, gt::ReturnKind::Word);

// --- batch 3 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kEntryAt = 0x0893C780u;          // func_0893C780 (this, i) -> &this->array10[i]
constexpr std::uint32_t kKindOf = 0x08954670u;           // func_08954670 above
constexpr std::uint32_t kKindTable2 = 0x08CDE130u;       // u8[], the table just before kKindTable
constexpr std::uint32_t kListInit = 0x08A5B828u;         // func_08A5B828 above
constexpr std::uint32_t kListVtable2 = 0x08CD3C58u;
constexpr std::uint32_t kLookup = 0x08AE655Cu;           // (key, 0) -> record or NULL
constexpr std::uint32_t kStride2100Entry = 0x0894CF40u;  // func_0894CF40 above
constexpr std::uint32_t kStreamRead = 0x08AA634Cu;
constexpr std::uint32_t kSharedFind = 0x088884C4u;       // (a, b) -> const shared pointer *
constexpr std::uint32_t kVec3Of = 0x089279B4u;           // (object, vec3 *out)
constexpr std::uint32_t kCrcTable = 0x08CDA288u;         // the IEEE CRC-32 table (0, 0x77073096, ...)

} // namespace

// crc32(crc, buffer, length) -> zlib's CRC-32 (IEEE table at 0x08CDA288, ~crc in and out).
// Name evidence: the standard table (0, 0x77073096, 0xEE0E612C, ...) and zlib's signature; GT links
// zlib for pdistd.Deflate/Inflate.
void crc32(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t crc = ~ctx.gpr[4];
    std::uint32_t p = ctx.gpr[5];
    const std::uint32_t end = p + ctx.gpr[6];
    if (ctx.gpr[6] != 0u) {
        do {
            const std::uint32_t byte = rt.memory().load8(p);
            ++p;
            crc = word(rt, kCrcTable + ((byte ^ crc) & 0xFFu) * 4u) ^ (crc >> 8);
        } while (end != p);
    }
    ctx.gpr[2] = ~crc;
}

} // namespace gt::game

GT_DECOMP(0x08B29E88u, gt::game::crc32, gt::ReturnKind::Word);

// --- batch 4 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kElement118 = 0x08955300u;     // func_08955300 (this, i) -> &this->array8[i].member70
constexpr std::uint32_t kCurrentHook = 0x089A8D3Cu;    // (this, other)
constexpr std::uint32_t kSharedRoot = 0x08CFF0E0u;     // a global object pointer
constexpr std::uint32_t kRetain = 0x08A69638u;         // (object)
constexpr std::uint32_t kBufferGrow = 0x08A947F0u;     // (buffer, capacity)
constexpr std::uint32_t kMemcpyGame = 0x08B79A88u;     // gt::libc::memcpy
constexpr std::uint32_t kHolderResetGame = 0x08A5BAD8u; // src/core/refcount.cpp
constexpr std::uint32_t kKeyCopy = 0x08A6A23Cu;        // (key slot *, const key *)
constexpr std::uint32_t kFindCurrent = 0x088A9A0Cu;    // (this) -> object or NULL
constexpr std::uint32_t kSlotCount2 = 0x088D9F80u;     // (this) -> slot count

// Calls func_08955300(owner, i) and returns the element's address.
std::uint32_t element118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner, std::uint32_t i) {
    return call_guest(rt, ctx, kElement118, {owner, i});
}

// The 2048-slot cache at `table`: slots of {key, key's +0x14 word, stamp, holder}.
std::uint32_t cache_slot(psprecomp::Runtime &rt, std::uint32_t table, std::uint32_t key, std::uint32_t stamp_at) {
    const std::uint32_t stamp = word(rt, stamp_at);
    const std::uint32_t hash = (static_cast<std::uint32_t>(static_cast<std::int32_t>(key) >> 3) ^ (stamp >> 4)) & 0x7FFu;
    return table + (hash << 4);
}

} // namespace

} // namespace gt::game


// --- batch 5 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kComputeState = 0x089868A8u;     // (this) -> word stored at +0x34
constexpr std::uint32_t kGlobalVec3 = 0x08D47204u;       // a float[3]
constexpr std::uint32_t kCurrentObject = 0x08D471B8u;    // a global object pointer
constexpr std::uint32_t kObjectUpdate = 0x08AF8434u;     // (object's first word)
constexpr std::uint32_t kAvailable = 0x089588F0u;        // (this) -> bool
constexpr std::uint32_t kDirtyNotify = 0x08AF8EB4u;      // (owner)
constexpr std::uint32_t kBase2174 = 0x08917940u;         // (object) -> base address
constexpr std::uint32_t kSlotValue = 0x088DB5D4u;        // (slots, index) -> word
constexpr std::uint32_t kAngle = 0x0893C54Cu;            // (object) -> angle in radians ($f0)
constexpr std::uint32_t kInit20 = 0x08897788u;           // (member at +0x20)

// The two 8-byte-point vectors of one class (at +0xEC / +0x104, each doubled by bit 7 / 8 of the
// word at +0x140): the vector's data pointer.
std::uint32_t point_data(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t bit, std::uint32_t base) {
    const std::uint32_t which = (word(rt, self + 0x140u) >> bit) & 1u;
    return word(rt, self + which * 12u + base);
}

} // namespace

// func_089DB0EC / func_089DAF14(this, i, p0 = ($f12, $f13), p1 = ($f14, $f15)): points i and i + 1 of
// the +0x104 / +0xEC vector = p0, p1.
void store_point_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t bit, std::uint32_t base) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t first = point_data(rt, self, bit, base) + (ctx.gpr[5] << 3);
    rt.memory().store32(first + 0x4u, std::bit_cast<std::uint32_t>(ctx.fpr[13]));
    rt.memory().store32(first, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    const std::uint32_t second = point_data(rt, self, bit, base) + ((ctx.gpr[5] + 1u) << 3);
    rt.memory().store32(second + 0x4u, std::bit_cast<std::uint32_t>(ctx.fpr[15]));
    rt.memory().store32(second, std::bit_cast<std::uint32_t>(ctx.fpr[14]));
    ctx.gpr[2] = second;
}
} // namespace gt::game


// --- batch 6 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kEnterHook = 0x08D41B04u;        // a function pointer: called by func_08AEB808
constexpr std::uint32_t kLeaveHook = 0x08D41B08u;        // a function pointer: called by func_08AEB82C
constexpr std::uint32_t kEnterSound = 0x08AEB808u;
constexpr std::uint32_t kLeaveSound = 0x08AEB82Cu;
constexpr std::uint32_t kSlotFlag = 0x088E85E8u;         // func_088E85E8 (slot) -> flag
constexpr std::uint32_t kPairLock = 0x08CF4A2Cu;         // mutex guarding func_089AA95C's pair
constexpr std::uint32_t kStackLock = 0x08CF4A54u;        // mutex guarding func_089AAC8C's stack
constexpr std::uint32_t kCopyLock = 0x08CF55FCu;         // mutex guarding func_089E0570's copy
constexpr std::uint32_t kCopyFrom = 0x089E4C24u;         // (out, source)
constexpr std::uint32_t kPendingObject = 0x08D471B8u;    // same global as kCurrentObject
constexpr std::uint32_t kStopTarget = 0x08B537DCu;       // (handle)
constexpr std::uint32_t kResetState = 0x08AFBCC8u;       // (state, 0)
constexpr std::uint32_t kResetStateArg = 0x08D472ACu;
constexpr std::uint32_t kHasThing = 0x088C541Cu;         // (object) -> word
constexpr std::uint32_t kFindActive = 0x08AF26E4u;       // () -> object or NULL
constexpr std::uint32_t kActiveValue = 0x08AF1430u;      // (object) -> word

} // namespace

// func_08AF2570(list, arg): calls every element's virtual at +8 with `arg` (a vector of pointers at
// +4..+8).
void func_08AF2570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t arg = ctx.gpr[5];
    const std::uint32_t end = word(rt, ctx.gpr[4] + 0x8u);
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t p = word(rt, ctx.gpr[4] + 0x4u); p != end; p += 4u) {
        const std::uint32_t element = word(rt, p);
        (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, element) + 0x8u), {element, arg});
    }
}

} // namespace gt::game

GT_DECOMP(0x08AF2570u, gt::game::func_08AF2570, gt::ReturnKind::Void);

// --- batch 7 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kDistanceOf = 0x088C3808u;       // (this, other) -> distance ($f0)
constexpr std::uint32_t kVtable72F8 = 0x08CD72F8u;
constexpr std::uint32_t kRecordOf = 0x089277B4u;         // (object) -> record
constexpr std::uint32_t kDrawWith = 0x08A4D79Cu;         // (renderer, a, 0, 0, 0)
constexpr std::uint32_t kRenderer = 0x08CF68E8u;         // a global renderer object pointer
constexpr std::uint32_t kDrawWithExtra = 0x08A4DB18u;    // func_08A4DB18 below
constexpr std::uint32_t kEntryPlus10 = 0x089A8B20u;      // func_089A8B20 (this) -> &current entry + 0x10
constexpr std::uint32_t kCanPop = 0x089A8EA8u;           // (this) -> bool
constexpr std::uint32_t kSmallTable = 0x08C8E8A4u;       // word[9]
constexpr std::uint32_t kChildBusy = 0x088E77B4u;        // (child) -> word
constexpr std::uint32_t kSelfBusy = 0x088D9CC4u;         // (this) -> word
constexpr std::uint32_t kStaticObject = 0x08D689D0u;
constexpr std::uint32_t kStaticInit = 0x08C19DFCu;       // (object)

} // namespace

} // namespace gt::game


// --- batch 8 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kStateLock = 0x08CF4ACCu;        // mutex guarding func_089AB0C8 / func_089AA910's reads
constexpr std::uint32_t kSlotKind = 0x088E7F14u;         // (slot) -> kind
constexpr std::uint32_t kSlotFlagAt = 0x088DA424u;       // func_088DA424 below
constexpr std::uint32_t kGroupCount = 0x08AF6E90u;       // (group) -> count

} // namespace

} // namespace gt::game


// --- batch 9 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kStride2000 = 0x0894D018u;       // func_0894D018 below
constexpr std::uint32_t kKindCheck = 0x088A5984u;        // (object) -> kind
constexpr std::uint32_t kApplyEntry = 0x0895F174u;       // (this, entry)
constexpr std::uint32_t kCounterOwner = 0x08959180u;     // (this) -> object with a countdown at +0x78
constexpr std::uint32_t kIsActive = 0x08948170u;         // (this) -> bool
constexpr std::uint32_t kCountMatching = 0x089444F8u;    // (this, 4, 0, 0) -> count

} // namespace

} // namespace gt::game


// --- batch 10 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kPartnerUpdate = 0x088B75D0u;    // (a, b)
constexpr std::uint32_t kStateReset = 0x088C36E4u;       // (state)
constexpr std::uint32_t kStateRelease = 0x088B5D9Cu;     // (object)
constexpr std::uint32_t kHasSpecial = 0x088A4218u;       // (this) -> bool
constexpr std::uint32_t kFlagAtF = 0x08955380u;          // func_08955380 (owner) -> bool
constexpr std::uint32_t kPickWord = 0x088F8D58u;         // func_088F8D58 (this, i) -> word
constexpr std::uint32_t kInit20b = 0x08896FB8u;          // (member at +0x20)
constexpr std::uint32_t kCopyBytes = 0x08B7C830u;        // (dst, src, n)
constexpr std::uint32_t kBitOf = 0x088D1F88u;            // func_088D1F88 below
constexpr std::uint32_t kSlotState = 0x088E85C4u;        // (slot) -> state
constexpr std::uint32_t kSwapped = 0x0896D850u;          // (b, a)
constexpr std::uint32_t kHolderFrom = 0x08A6972Cu;       // (holder *out, const holder *)
constexpr std::uint32_t kLinkLock = 0x08CF4950u;         // mutex guarding func_089A3130
constexpr std::uint32_t kWorldReady = 0x0895B59Cu;       // (this) -> bool
constexpr std::uint32_t kWorldFlag = 0x08CF35A0u;        // a global flag word

} // namespace

// isInstanceOf(object, class) -> whether the object's class (its virtual at +0x24) is `class` or
// derives from it: the chain of parents at +0x38, each with a non-zero +4.
// Name evidence: as_class.cpp / try_cast.cpp call it before every cast (kIsInstanceOf).
void isInstanceOf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t cls = ctx.gpr[5];
    std::uint32_t current;
    {
        GuestFrame frame(ctx, 0x10u);
        current = call_guest(rt, ctx, word(rt, word(rt, object) + 0x24u), {object});
    }
    std::uint32_t result = 0u;
    if (current != 0u) {
        if (current == cls) {
            result = 1u;
        } else {
            for (std::uint32_t parent = word(rt, current + 0x38u); parent != 0u; parent = word(rt, parent + 0x38u)) {
                if (word(rt, parent + 0x4u) == 0u) break;
                if (parent == cls) {
                    result = 1u;
                    break;
                }
            }
        }
    }
    ctx.gpr[2] = result;
}

} // namespace gt::game

GT_DECOMP(0x08A76F20u, gt::game::isInstanceOf, gt::ReturnKind::Word);

// --- batch 11 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kRawPercent = 0x088C49FCu;       // () -> value
constexpr std::uint32_t kPresenceTable = 0x08CDD20Cu;    // word[]
constexpr std::uint32_t kMemberOf = 0x088AA6D8u;         // func_088AA6D8 above
constexpr std::uint32_t kIsTracked = 0x08966168u;        // (this) -> bool
constexpr std::uint32_t kIsVisible = 0x08965CE8u;        // (a, b) -> bool
constexpr std::uint32_t kTrackedFlags = 0x08968D94u;     // func_08968D94 below
constexpr std::uint32_t kAttachLock = 0x08CFF450u;       // mutex guarding func_08A7BE18
constexpr std::uint32_t kRetainRef = 0x08A5BA08u;        // (object)
constexpr std::uint32_t kReleaseRef = 0x08A5B930u;       // (object)
constexpr std::uint32_t kFindActive2 = 0x08AF27B4u;      // () -> object or NULL
constexpr std::uint32_t kActiveValue2 = 0x08AF1298u;     // (object) -> word
constexpr std::uint32_t kGuSetup = 0x08B56790u;          // (0, value, 0, 0)
constexpr std::uint32_t kAllocate = 0x08A5BC14u;         // (size) -> memory
constexpr std::uint32_t kConstruct18 = 0x08A670C0u;      // (object, arg)

} // namespace

// func_089AA4E8 / func_089AA5A0(this) -> this->ptr50 / ptr44 when it and its +4 word are set, else
// NULL; under the lock at 0x08CF4ACC.
void linked_under_lock(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, kHeapLock, {kStateLock});
    const std::uint32_t link = word(rt, self + offset);
    const std::uint32_t result = (link != 0u && word(rt, link + 0x4u) != 0u) ? link : 0u;
    (void)call_guest(rt, ctx, kHeapUnlock, {kStateLock});
    ctx.gpr[2] = result;
}
// func_08893788(holder) -> &object[object->signed byte 1] + 0xFD8 (records of 0x26D0 bytes; a madd,
// so HI changes too).
void func_08893788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    const auto index = static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(object + 0x1u)));
    const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32) | object;
    const std::uint64_t sum = accumulator + static_cast<std::uint64_t>(static_cast<std::int64_t>(index) * 0x26D0);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(sum >> 32);
    ctx.gpr[2] = ctx.lo + 0xFD8u;
}

// func_089DAF74 / func_089DAD9C(this, i, x, y): point i of the +0x104 / +0xEC vector = (x, y).
void store_point(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t bit, std::uint32_t base) {
    const std::uint32_t point = point_data(rt, ctx.gpr[4], bit, base) + (ctx.gpr[5] << 3);
    rt.memory().store32(point + 0x4u, std::bit_cast<std::uint32_t>(ctx.fpr[13]));
    rt.memory().store32(point, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.gpr[2] = point;
}
} // namespace gt::game

GT_DECOMP(0x08893788u, gt::game::func_08893788, gt::ReturnKind::Word);

// --- batch 12 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kOwnerLock = 0x08CF4994u;        // mutex guarding func_089A717C's read
constexpr std::uint32_t kCopyOut = 0x089A6A68u;          // (out, source)
constexpr std::uint32_t kNotifyDisabled = 0x08CFFB70u;   // a global flag byte: notifications off
constexpr std::uint32_t kForEachLocked = 0x08ABFF20u;    // (list, callback)
constexpr std::uint32_t kForEachLocked2 = 0x08ABFFA0u;   // (list, callback)
constexpr std::uint32_t kQueuePost = 0x08B1C820u;        // (queue, item, -1, -1)
constexpr std::uint32_t kSwapGlobal = 0x08D405D8u;       // a global word swapped by func_08AD9784
constexpr std::uint32_t kSetMode = 0x08AD95ECu;          // (mode)
constexpr std::uint32_t kListHeadA = 0x08CFF9C0u, kListLockA = 0x08CFF9C8u;
constexpr std::uint32_t kListHeadB = 0x08CFF98Cu, kListLockB = 0x08CFF994u;
constexpr std::uint32_t kListHeadC = 0x08D4059Cu, kListLockC = 0x08D405A4u;
constexpr std::uint32_t kListHeadD = 0x08D77188u;
constexpr std::uint32_t kListHeadE = 0x08D7717Cu;
constexpr std::uint32_t kDetach = 0x089A7414u;           // (target, this)
constexpr std::uint32_t kOwnerOf = 0x089A717Cu;          // func_089A717C below
constexpr std::uint32_t kAttachTo = 0x089A89A0u;         // (b, owner)
constexpr std::uint32_t kClock = 0x08B1C490u;            // func_08B1C490 below
constexpr std::uint32_t kClockValue = 0x08D68A80u;       // u64

void for_each_callback(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t head, std::uint32_t lock) {
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, kHeapLock, {lock});
    for (std::uint32_t node = word(rt, head); node != 0u;) {
        const std::uint32_t entry = word(rt, node);
        const std::uint32_t next = word(rt, node + 0x8u);
        const std::uint32_t function = word(rt, entry);
        if (function != 0u) (void)call_guest(rt, ctx, function, {word(rt, entry + 0x4u)});
        node = next;
    }
}

} // namespace

// func_08ABF9B4 / ..990 / ..96C / ..948 / ..924(list): unless notifications are off (0x08CFFB70),
// runs the list with one of five callbacks (through func_08ABFF20 or func_08ABFFA0).
void notify(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t walk, std::uint32_t callback) {
    if (rt.memory().load8(kNotifyDisabled) != 0u) return;
    tail_call(ctx, walk, {ctx.gpr[4], callback});
}
// func_08AD96A0(): func_08AD95EC(0).
void func_08AD96A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, kSetMode, {0u});
}

// func_088937A8(holder, i) -> &object->records[object->signed byte 1][i] + 0x38 (rows of 0x14C bytes,
// i of 1000 bytes; a madd, so HI changes too).
void func_088937A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    const auto row = static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(object + 0x1u)));
    const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32) | (ctx.gpr[5] * 1000u);
    const std::uint64_t sum = accumulator + static_cast<std::uint64_t>(static_cast<std::int64_t>(row) * 0x14C);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(sum >> 32);
    ctx.gpr[2] = ctx.lo + object + 0x38u;
}

} // namespace gt::game

// Never reached on the three routes: written, registered once one does.
// func_08AD96A0 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AD96A0u, gt::game::func_08AD96A0, gt::ReturnKind::Void);
GT_DECOMP(0x088937A8u, gt::game::func_088937A8, gt::ReturnKind::Word);

// --- batch 13 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kSetLights = 0x08AD10F4u;        // (block, value)
constexpr std::uint32_t kRecordOf2 = 0x089277B4u;        // (object) -> record
constexpr std::uint32_t kCountOf = 0x089445D8u;          // (owner) -> count
constexpr std::uint32_t kBusyMember = 0x0889717Cu;       // (member) -> bool
constexpr std::uint32_t kVec4Assign = 0x089641C4u;       // (vec4 *to, const vec4 *from)
constexpr std::uint32_t kApplyMasked = 0x08AF1C40u;      // (state, a, mask)
constexpr std::uint32_t kHasSlots = 0x088D9E58u;         // (owner) -> bool
constexpr std::uint32_t kCurrentCar = 0x088A3DB8u;       // () -> car or NULL
constexpr std::uint32_t kGridValue = 0x0894C178u;        // (this, x, y) -> float

} // namespace

// func_08AB8A28 / func_08AB8A04(holder, -, const vec3 *v): copies v to +0x210 / +0x234 of the object.
void copy_vec3_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    const std::uint32_t v = ctx.gpr[6];
    for (std::uint32_t k = 0u; k < 3u; ++k) rt.memory().store32(object + offset + k * 4u, word(rt, v + k * 4u));
    ctx.gpr[2] = object;
}
} // namespace gt::game


// --- batch 14 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kNetMode = 0x08D69168u;          // a global mode word
constexpr std::uint32_t kVtableE0F8 = 0x08CCE0F8u;
constexpr std::uint32_t kVtableEF10 = 0x08CCEF10u;
constexpr std::uint32_t kVtable2578 = 0x08CD2578u;
constexpr std::uint32_t kFlagsLock = 0x08CF3F18u;        // mutex guarding func_08969330's read
constexpr std::uint32_t kStringAssign = 0x08B88F44u;     // (out, const std::string *)
constexpr std::uint32_t kBaseReset = 0x08A5B8B8u;        // (object)
constexpr std::uint32_t kRetainedRelease = 0x08A69D68u;  // (holder *)
constexpr std::uint32_t kBaseDestroy = 0x08A5BB5Cu;      // func_08A5BB5C
constexpr std::uint32_t kKeyCopy2 = 0x08A6A23Cu;         // (key slot *, const key *)
constexpr std::uint32_t kEmptyKey = 0x08CF6FDCu;         // a global empty key
constexpr std::uint32_t kBlend = 0x08B28FCCu;            // (current, a, b in $f12..$f14) -> float
constexpr std::uint32_t kSlotBehind = 0x088DD0E4u;       // func_088DD0E4 below
constexpr std::uint32_t kPositive538 = 0x08955990u;      // func_08955990 below
constexpr std::uint32_t kIsLive = 0x08A5D4F4u;           // (object) -> bool

} // namespace

} // namespace gt::game


// --- batch 15 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kSlotBody = 0x088DF13Cu;         // func_088DF13C (owner, i) -> &slot[i] + 0x30
constexpr std::uint32_t kNew14 = 0x08A66F3Cu;            // (object, arg): constructor of a 0x14-byte object
constexpr std::uint32_t kEntryValue = 0x088F0F68u;       // (entry) -> word
constexpr std::uint32_t kByte4C = 0x088D4C9Cu;           // func_088D4C9C
constexpr std::uint32_t kRecords = 0x088CB360u;          // func_088CB360 (i) -> &records[i]

// The slot body a link points to: func_088DF13C(link->owner (+8), link->index (+4)).
std::uint32_t link_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t link) {
    return call_guest(rt, ctx, kSlotBody, {word(rt, link + 0x8u), word(rt, link + 0x4u)});
}

} // namespace

// Reads through a link (owner at +8, index at +4) into its slot body; 0 without an owner:
// func_088E7568 / func_088E7468 -> the byte at +0x26 / +0x3C, func_088E71B0 / func_088E7178 -> the word
// at +0x74 / +0x14, func_088E73BC / func_088E7380 -> whether the byte at +0x199 / +0x198 is set.
void link_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t link = ctx.gpr[4];
    std::uint32_t value = 0u;
    if (word(rt, link + 0x8u) != 0u) {
        GuestFrame frame(ctx, 0x10u);
        value = rt.memory().load8(link_slot(rt, ctx, link) + offset);
    }
    ctx.gpr[2] = value;
}
void link_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t link = ctx.gpr[4];
    std::uint32_t value = 0u;
    if (word(rt, link + 0x8u) != 0u) {
        GuestFrame frame(ctx, 0x10u);
        value = word(rt, link_slot(rt, ctx, link) + offset);
    }
    ctx.gpr[2] = value;
}
void link_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    link_byte(rt, ctx, offset);
    ctx.gpr[2] = ctx.gpr[2] != 0u ? 1u : 0u;
}
} // namespace gt::game


// --- batch 16 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kListItemAt = 0x089F9B54u;      // gt::game::func_089F9B54 (vector, i) -> &item[i]
constexpr std::uint32_t kListCount = 0x089FA8A0u;       // gt::game::func_089FA8A0 (vector) -> count
constexpr std::uint32_t kDrawEntry = 0x08B537CCu;       // (target, entry, 0, f12 = 0.0)
constexpr std::uint32_t kDrawFallback = 0x08AF8500u;    // (self, i, 0, 0, 0, f12 = 0.0)
constexpr std::uint32_t kRefreshFlags = 0x0896AD58u;    // (self)
constexpr std::uint32_t kDefaultVec4 = 0x08C8B5A4u;     // a 16-byte default value
constexpr std::uint32_t kChainNext = 0x08A69D3Cu;       // (node)
constexpr std::uint32_t kCurrentWidth = 0x089A8BF4u;    // gt::game::func_089A8BF4 -> f0
constexpr std::uint32_t kPackColor = 0x08964254u;       // (const float rgba[4], f12 scale) -> packed RGBA8
constexpr std::uint32_t kApplyColor = 0x08B57DE8u;      // (packed)
constexpr std::uint32_t kQueryInto = 0x08AD15FCu;       // (source, out, arg)

void copy_words(psprecomp::Runtime &rt, std::uint32_t to, std::uint32_t from) {
    const std::uint32_t a = word(rt, from), b = word(rt, from + 0x4u), c = word(rt, from + 0x8u), d = word(rt, from + 0xCu);
    rt.memory().store32(to, a);
    rt.memory().store32(to + 0x4u, b);
    rt.memory().store32(to + 0x8u, c);
    rt.memory().store32(to + 0xCu, d);
}

// Forwards (owner, self, arg) to the virtual at `slot` of the delegate at self+`field`; with no
// delegate returns self (the original leaves it in v0).
void forward_to_delegate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field, std::uint32_t slot) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t delegate = word(rt, self + field);
    ctx.gpr[2] = self;
    ctx.gpr[3] = delegate;
    if (delegate == 0u) return;
    // v0 holds the delegate's vtable at the jump (`lw v0, 0(v1)`): an empty virtual returns it, not self.
    ctx.gpr[2] = word(rt, delegate);
    ctx.gpr[25] = word(rt, ctx.gpr[2] + slot);
    tail_call(ctx, ctx.gpr[25], {delegate, self, ctx.gpr[5]});
}

} // namespace

} // namespace gt::game


// --- batch 17 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kRetainNode = 0x08A69638u;      // (node): takes a reference
constexpr std::uint32_t kReleaseNode = 0x08A69D3Cu;     // (node): drops a reference
constexpr std::uint32_t kScaleBy = 0x08D47204u;         // float[3] the scale func_08AF7E0C applies
constexpr std::uint32_t kApplyScaled = 0x08B57D6Cu;     // (f12, f13, f14)
constexpr std::uint32_t kByteTable = 0x08CDA288u;       // 256 words, indexed by a byte
constexpr std::uint32_t kBlendOffset = 0x089559C4u;     // (this) -> f0
constexpr std::uint32_t kBlendKeys = 0x089551B0u;       // (this) -> the key block
constexpr std::uint32_t kNextSibling = 0x08968A38u;     // (node) -> the next node or 0

// The FPU's multiply: inf * 0 is the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000).
float psp_mul(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    return a * b;
}

// The blends of one class: t = func_089559C4(this) + bias; keys = func_089551B0(this). Returns
// t * keys[late] + base * (1 - t), with `base` read by `base_of` after the keys.
template <typename Base>
float blend(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t late, Base base_of) {
    const std::uint32_t self = ctx.gpr[4];
    const float bias = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const float t = call_guest(rt, ctx, kBlendOffset, {self}, {}).f0 + bias;
    const std::uint32_t keys = call_guest(rt, ctx, kBlendKeys, {self});
    const float scaled = psp_mul(t, float_at(rt, keys + late));
    return scaled + psp_mul(base_of(keys), 1.0f - t);
}

// Calls `visit(this, arg, node)` for every node of the child list at +0xF4.
void for_each_child(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t visit) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t arg = ctx.gpr[5];
    std::uint32_t node = word(rt, self + 0xF4u);
    if (node == 0u) return;  // v0 untouched, as in the original
    GuestFrame frame(ctx, 0x10u);
    while (node != 0u) {
        (void)call_guest(rt, ctx, visit, {self, arg, node});
        node = call_guest(rt, ctx, kNextSibling, {node});
    }
    ctx.gpr[2] = 0u;
}

} // namespace

// func_08956184 / func_08956098 / func_0895601C(this, bias): component x / y / z of the blend
// between the key block's two vectors (+0x0 and +0x1C); the base is read from a second
// func_089551B0 call, as the original does.
void func_08956184(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x1Cu, [&](std::uint32_t) { return float_at(rt, call_guest(rt, ctx, kBlendKeys, {self})); });
}
void func_08956098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x20u, [&](std::uint32_t) { return float_at(rt, call_guest(rt, ctx, kBlendKeys, {self}) + 0x4u); });
}
void func_0895601C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x24u, [&](std::uint32_t) { return float_at(rt, call_guest(rt, ctx, kBlendKeys, {self}) + 0x8u); });
}

// func_089562D0 / func_08956268 / func_08956200(this, bias): the same blend from the base vector in
// the object at +0x8 (+0x704 / +0x700 / +0x6FC) to the key block's +0x3C / +0x38 / +0x34.
void func_089562D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x3Cu, [&](std::uint32_t) { return float_at(rt, word(rt, self + 0x8u) + 0x704u); });
}
void func_08956268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x38u, [&](std::uint32_t) { return float_at(rt, word(rt, self + 0x8u) + 0x700u); });
}
void func_08956200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[0] = blend(rt, ctx, 0x34u, [&](std::uint32_t) { return float_at(rt, word(rt, self + 0x8u) + 0x6FCu); });
}

} // namespace gt::game

GT_DECOMP(0x08956184u, gt::game::func_08956184, gt::ReturnKind::Float);
GT_DECOMP(0x08956098u, gt::game::func_08956098, gt::ReturnKind::Float);
GT_DECOMP(0x0895601Cu, gt::game::func_0895601C, gt::ReturnKind::Float);
GT_DECOMP(0x089562D0u, gt::game::func_089562D0, gt::ReturnKind::Float);
GT_DECOMP(0x08956268u, gt::game::func_08956268, gt::ReturnKind::Float);
GT_DECOMP(0x08956200u, gt::game::func_08956200, gt::ReturnKind::Float);

// --- batch 18 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kByteHash = 0x08B29E40u;        // gt::game::func_08B29E40 (value) -> hash
constexpr std::uint32_t kLookupIn = 0x08A5BAB8u;        // (key, table)
constexpr std::uint32_t kLookupTable = 0x08CF6ED8u;
constexpr std::uint32_t kSetRange = 0x08B52CDCu;        // (range, begin, end)
constexpr std::uint32_t kFindIn = 0x08B52CECu;          // (range, key, 0) -> count
constexpr std::uint32_t kSlotBase = 0x08955300u;        // gt::game::func_08955300 (this, i) -> &slot[i] + 0x70
constexpr std::uint32_t kApplyPair = 0x08960FA4u;       // (target, i, f12, f13)
constexpr std::uint32_t kWaveOf = 0x08AE0244u;          // (f12) -> f0

} // namespace

// func_08AC88A0(x) -> func_08AE0244(x folded into [-0.25, 0.25]: -0.5 - x below -0.25, 0.5 - x above
// 0.25).
void func_08AC88A0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    float x = ctx.fpr[12];
    if (x < -0.25f) {
        ctx.fpr[0] = -0.5f;
        x = -0.5f - x;
    } else {
        ctx.fpr[0] = 0.25f;
        if (0.25f < x) {
            ctx.fpr[0] = 0.5f;
            x = 0.5f - x;
        }
    }
    ctx.fpr[12] = x;
    tail_call(ctx, kWaveOf, {});
}

} // namespace gt::game

GT_DECOMP(0x08AC88A0u, gt::game::func_08AC88A0, gt::ReturnKind::Float);

// --- batch 19 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kImportAA88 = 0x08C7AA88u;  // an import stub (NID not resolved here) -> a value
constexpr std::uint32_t kImportAA50 = 0x08C7AA50u;  // an import stub (0, value)

// The pair holders of one class: `second` (+0x4) wins over `first` (+0x0); both empty -> 0.
// Tail-calls `on_second` / `on_first` with the chosen object.
void pair_dispatch(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t on_second, std::uint32_t on_first) {
    const std::uint32_t self = ctx.gpr[4];
    if (const std::uint32_t second = word(rt, self + 0x4u); second != 0u) {
        ctx.gpr[2] = second;
        tail_call(ctx, on_second, {second});
        return;
    }
    const std::uint32_t first = word(rt, self);
    ctx.gpr[2] = first;
    ctx.gpr[4] = first;
    if (first != 0u) tail_call(ctx, on_first, {first});
}

// Calls the virtual at `slot` of *holder with (object, holder, arg) when both are set.
void holder_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t holder = ctx.gpr[4];
    if (holder == 0u) return;  // v0 untouched, as in the original
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[2] = object;
    if (object == 0u) return;
    ctx.gpr[2] = word(rt, object);
    tail_call(ctx, word(rt, word(rt, object) + slot), {object, holder, ctx.gpr[5]});
}

} // namespace

// func_088FB0C8(this) -> func_0890103C(second) or func_08903504(first) (a float; 0.0 with neither).
void func_088FB0C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (word(rt, ctx.gpr[4] + 0x4u) == 0u) ctx.fpr[0] = 0.0f;
    pair_dispatch(rt, ctx, 0x0890103Cu, 0x08903504u);
}

} // namespace gt::game

GT_DECOMP(0x088FB0C8u, gt::game::func_088FB0C8, gt::ReturnKind::Float);

// --- batch 20 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kImportA988 = 0x08C7A988u;  // import stubs (NIDs not resolved here)
constexpr std::uint32_t kImportAA08 = 0x08C7AA08u;
constexpr std::uint32_t kImportAA20 = 0x08C7AA20u;

// The float at `offset` of the object at +0x8 (which the original leaves in v0).
void object8_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = object;
    ctx.fpr[0] = float_at(rt, object + offset);
}

// Stores the byte `value` at `offset` of the object at +0x0.
void object0_store_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object;
    rt.memory().store8(object + offset, static_cast<std::uint8_t>(ctx.gpr[5]));
}

} // namespace

void func_08B2E2B8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, kImportA988, {}); }

// func_08AEB930(handle *h): the import at 0x08C7AA08 (*h, 1) when h is set; func_08AEB908(handle *h):
// the import at 0x08C7AA20 (*h, 1, 0) when h is set.
void func_08AEB930(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[4] == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, kImportAA08, {word(rt, ctx.gpr[4]), 1u});
}
void func_08AEB908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[4] == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, kImportAA20, {word(rt, ctx.gpr[4]), 1u, 0u});
}

} // namespace gt::game

// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// func_08B2E2B8 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2E2B8u, gt::game::func_08B2E2B8, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// func_08AEB930 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB930u, gt::game::func_08AEB930, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// func_08AEB908 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB908u, gt::game::func_08AEB908, gt::ReturnKind::Word);

// --- batch 21 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kImportA9E8 = 0x08C7A9E8u;     // an import stub (NID not resolved here)
constexpr std::uint32_t kByteSlots = 0x08CF205Cu;      // a byte table indexed by func_089161A0
constexpr std::uint32_t kVtable2EE8 = 0x08CC2EE8u;     // a vtable func_088AFAF0 installs
constexpr std::uint32_t kVtable2158 = 0x08CC2158u;     // a vtable func_088AFB14 installs
constexpr float kRefreshRate = std::bit_cast<float>(0x426FC29Fu);   // 59.94 (the PSP's refresh rate)
constexpr float kRefreshPeriod = std::bit_cast<float>(0x3C88AB7Cu); // 0.01668 (1 / 59.94 s)

// The float at `offset` of the object at +0xC (which the original leaves in v0).
void object12_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = object;
    ctx.fpr[0] = float_at(rt, object + offset);
}

// func_08B28C74 / func_08B28C44: `body(this)` between func_08B34888(this) and func_08B34B24(this).
void bracketed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t body) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B34888u, {self});
        (void)call_guest(rt, ctx, body, {self});
    }
    tail_call(ctx, 0x08B34B24u, {self});
}

} // namespace

// func_088C57DC / func_088C57BC / func_088C577C(this, arg) -> func_088C55A0 (object, arg, 0) / (object,
// arg, -1) / func_088C557C(object, arg, 0), for the object at +0x4.
void forward_object4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t third) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + 0x4u);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, target, {object, ctx.gpr[5], third});
}
} // namespace gt::game


// --- batch 22 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kGlobal72A0 = 0x08D472A0u;  // globals the setters below write
constexpr std::uint32_t kGlobal72A4 = 0x08D472A4u;
constexpr std::uint32_t kGlobal71BC = 0x08D471BCu;
constexpr std::uint32_t kFlagByte = 0x08CE2FA4u;    // the byte func_08892C1C reads
constexpr std::uint32_t kContext9138 = 0x08D69138u; // the object func_08B2EFDC passes first

// Stores a0 into a global; the original leaves the global's high half in v0.
void store_global(psprecomp::AllegrexContext &ctx, psprecomp::Runtime &rt, std::uint32_t address) {
    ctx.gpr[2] = address & 0xFFFF0000u;
    rt.memory().store32(address, ctx.gpr[4]);
}

// Stores a1 at `offset` of the object at `field` (the original leaves the object in v0).
void store_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + field);
    ctx.gpr[2] = object;
    rt.memory().store32(object + offset, ctx.gpr[5]);
}

// `body(this)` between `enter(this)` and the tail call `leave(this)`.
void bracketed_by(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t enter, std::uint32_t body,
                  std::uint32_t leave) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, enter, {self});
        (void)call_guest(rt, ctx, body, {self});
    }
    tail_call(ctx, leave, {self});
}

} // namespace

// Global setters: func_08AFAA10 / func_08AFA9F8 / func_08AF7DE8(value).
void func_08AFAA10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_global(ctx, rt, kGlobal72A0); }
void func_08AFA9F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_global(ctx, rt, kGlobal72A4); }
void func_08AF7DE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_global(ctx, rt, kGlobal71BC); }

// func_08B2EFF0(-, x) -> func_08B599E0(1, x); func_08B2EFDC(a, b) -> func_08B1C590(the object at
// 0x08D69138, b, a, b); func_08B2DBE0() -> func_08B2DBD8(0).
void func_08B2EFF0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B599E0u, {1u}); }
void func_08B2EFDC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {kContext9138, ctx.gpr[5], ctx.gpr[4], ctx.gpr[5]});
}
// func_08B28CD4 / func_08B28D04(this): func_08B28C04 / func_08B28BE8 between func_08B34880 and
// func_08B34B1C (the other lock pair of func_08B28C74).
void func_08B28CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bracketed_by(rt, ctx, 0x08B34880u, 0x08B28C04u, 0x08B34B1Cu); }
} // namespace gt::game

GT_DECOMP(0x08AFAA10u, gt::game::func_08AFAA10, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA9F8u, gt::game::func_08AFA9F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF7DE8u, gt::game::func_08AF7DE8, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// func_08B2EFF0 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2EFF0u, gt::game::func_08B2EFF0, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// func_08B2EFDC was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2EFDCu, gt::game::func_08B2EFDC, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// func_08B28CD4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B28CD4u, gt::game::func_08B28CD4, gt::ReturnKind::Word);

// --- batch 23 ---

namespace gt::game {
namespace {

// The byte at `offset` of the object at +0x8 (v1 keeps the object, as in the original).
std::uint32_t object8_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[3] = object;
    return rt.memory().load8(object + offset);
}

// The queries of one class on its source at +0xC: `query(source)`, or `absent` without a source.
enum class SourceResult { Value, NonZero, IsTwo };
void source_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t query, std::uint32_t absent,
                  SourceResult shape) {
    const std::uint32_t source = word(rt, ctx.gpr[4] + 0xCu);
    std::uint32_t result = absent;
    if (source != 0u) {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t value = call_guest(rt, ctx, query, {source});
        switch (shape) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    ctx.gpr[2] = result;
}

} // namespace

} // namespace gt::game


// --- batch 24 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kGlobal71C0 = 0x08D471C0u;     // the global func_08AF7CB8 sets
constexpr std::uint32_t kGuard6DE0 = 0x08CE6DE0u;      // func_088CA28C runs only when this word is set
constexpr std::uint32_t kTarget3BD0 = 0x08CE3BD0u;     // ... on this object
constexpr std::uint32_t kGuardD208 = 0x08CDD208u;      // func_088C85C0 runs only when this word is set
constexpr std::uint32_t kTarget30D4 = 0x08CE30D4u;     // ... on this object
constexpr std::uint32_t kFiveFloats = 0x08CE2DF4u;     // the five floats func_088669B4 stores

std::uint32_t bswap32(std::uint32_t value) {
    return ((value & 0xFFu) << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

// Runs `target(object)` when the guard word is set (both are globals).
void guarded_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                    std::uint32_t target) {
    ctx.gpr[2] = object & 0xFFFF0000u;  // the original's lui, shared by both addresses
    ctx.gpr[3] = word(rt, guard);
    ctx.gpr[4] = object;
    if (ctx.gpr[3] != 0u) tail_call(ctx, target, {object});
}

// Stores x at `offset` and sets bit 20 of the flags at +0xE0.
void store_and_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flags = word(rt, self + 0xE0u) | 0x100000u;
    rt.memory().store32(self + offset, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    rt.memory().store32(self + 0xE0u, flags);
    ctx.gpr[2] = flags;
    ctx.gpr[3] = 0x100000u;
}

} // namespace

// func_08AF7CB8(value): the global at 0x08D471C0.
void func_08AF7CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_global(ctx, rt, kGlobal71C0); }

// func_088669B4(a, b, c, d, e): stores the five floats at 0x08CE2DF4.
void func_088669B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (std::uint32_t i = 0; i < 5u; ++i)
        rt.memory().store32(kFiveFloats + i * 4u, std::bit_cast<std::uint32_t>(ctx.fpr[12 + i]));
    ctx.gpr[2] = kFiveFloats;
    ctx.gpr[3] = kFiveFloats & 0xFFFF0000u;
}

// func_08A17C48(this) -> func_08A17B28(this), after which the words at +0x4..+0x14 are cleared.
void func_08A17C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_guest(rt, ctx, 0x08A17B28u, {self});
    }
    for (const std::uint32_t offset : {0x14u, 0x4u, 0x8u, 0xCu, 0x10u}) rt.memory().store32(self + offset, 0u);
    ctx.gpr[2] = result;
}

} // namespace gt::game

GT_DECOMP(0x08AF7CB8u, gt::game::func_08AF7CB8, gt::ReturnKind::Word);
GT_DECOMP(0x088669B4u, gt::game::func_088669B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A17C48u, gt::game::func_08A17C48, gt::ReturnKind::Word);

// --- batch 25 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kFlags8D5C = 0x08D68D5Cu;    // the word func_08B2DE00 tests
constexpr std::uint32_t kFallbackA87C = 0x08C8A87Cu; // the word func_0891C6F4 falls back to
constexpr std::uint32_t kTable0E58 = 0x08C90E58u;    // the table func_08ADBD58 searches
constexpr std::uint32_t kEntries1B6C = 0x08D41B6Cu;  // the entry array (0x38 bytes each) of func_08AEF1A8

// The style bits of one class: 0 or 1 without func_08966174(this), else bits of the word at +0x30 of
// the object at +0x80.
void style_bits(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t without, unsigned shift, std::uint32_t mask) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t has;
    {
        GuestFrame frame(ctx, 0x10u);
        has = call_guest(rt, ctx, 0x08966174u, {self});
    }
    std::uint32_t result = without;
    if (has != 0u) result = (word(rt, word(rt, self + 0x80u) + 0x30u) >> shift) & mask;
    ctx.gpr[2] = result;
}

// Sets the low two bits of +0x60 to `mode` when func_08A76E88(this) is 0 (as func_089BA59C).
void set_mode(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t mode) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_guest(rt, ctx, 0x08A76E88u, {self});
    }
    ctx.gpr[3] = mode;
    if (result == 0u) {
        result = (word(rt, self + 0x60u) & ~3u) | mode;
        rt.memory().store32(self + 0x60u, result);
    }
    ctx.gpr[2] = result;
}

// func_08A7805C(this) when the low two bits of +0x60 are `mode`.
void when_mode(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t mode) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x60u) & 3u;
    ctx.gpr[3] = mode;
    if (ctx.gpr[2] == mode) tail_call(ctx, 0x08A7805Cu, {ctx.gpr[4]});
}

// func_08AA634C(this, out) stored at *out; returns this.
void store_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store32(out, call_guest(rt, ctx, 0x08AA634Cu, {self, out}));
    ctx.gpr[2] = self;
}

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.

// --- batch 26 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kVtableAA88 = 0x08CBAA88u;  // the vtables the constructors below install
constexpr std::uint32_t kVtableA830 = 0x08CBA830u;
constexpr std::uint32_t kVtable2318 = 0x08CD2318u;
constexpr std::uint32_t kVtableF440 = 0x08CCF440u;
constexpr std::uint32_t kVtable28E0 = 0x08CD28E0u;

// Releases the handle at +0x98 (via `release`) when it is valid (>= 0) and marks it -1.
void release_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t release) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t handle = word(rt, self + 0x98u);
    ctx.gpr[2] = handle;
    if (static_cast<std::int32_t>(handle) < 0) return;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, release, {handle});
    }
    rt.memory().store32(self + 0x98u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

} // namespace

// func_08A17B68(holder, target, a, b): func_08966CF0(target, a, b), with a and b swapped when **holder
// is set.
void func_08A17B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    const std::uint32_t inner = word(rt, object);
    const float a = ctx.fpr[12];
    ctx.fpr[1] = a;
    ctx.gpr[2] = object;
    ctx.gpr[3] = inner;
    if (inner != 0u) {
        ctx.fpr[12] = ctx.fpr[13];
        ctx.fpr[13] = a;
    }
    tail_call(ctx, 0x08966CF0u, {ctx.gpr[5]});
}

} // namespace gt::game

GT_DECOMP(0x08A17B68u, gt::game::func_08A17B68, gt::ReturnKind::Word);
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.

// --- batch 27 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kPool2B80 = 0x08D62B80u;      // the object func_08B17AA8 / func_08B17A98 pass first
constexpr std::uint32_t kVtable8738 = 0x08CC8738u;    // vtables the constructors below install
constexpr std::uint32_t kVtable84E0 = 0x08CC84E0u;
constexpr std::uint32_t kVtable2CF0 = 0x08CD2CF0u;
constexpr std::uint32_t kVtable03E0 = 0x08CD03E0u;
constexpr std::uint32_t kContext04CC = 0x08D404CCu;   // the context func_08AD3CB0 / func_08AD3C38 use

// func_089D8EB8(this) unless the record `query(this)` returns has its word at +0x14 set (as func_089A1628).
void record_gate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t query) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call_guest(rt, ctx, query, {self});
    }
    ctx.gpr[2] = record;
    ctx.gpr[4] = self;
    if (word(rt, record + 0x14u) == 0u) tail_call(ctx, 0x089D8EB8u, {self});
}

// A temporary built by `build(&local)`, handed to `use(this, &local)`, then destroyed; returns `result`.
void with_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t build, std::uint32_t use,
                    bool return_self) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, build, {frame.at(0u)});
    (void)call_guest(rt, ctx, use, {self, frame.at(0u)});
    const std::uint32_t destroyed = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = return_self ? self : destroyed;
}

// The constructor shape of func_08A64AEC: vtable, func_08A64554(this), then func_08A5BB84(this, 12).
void construct_64554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08A64554u, {self});
    }
    tail_call(ctx, 0x08A5BB84u, {self, 12u});
}

// `target(the word at `field`)`, returned.
void call_on_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field, std::uint32_t target) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + field);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, target, {object});
}

} // namespace

void func_089C4558(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B599E0u, {}); }
} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 30 cases), so the gate can't check it.
// func_089C4558 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089C4558u, gt::game::func_089C4558, gt::ReturnKind::Word);

// --- batch 28 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kCallback7AC8 = 0x08B17AC8u;  // the function func_08B17AE4 installs at +0x48
constexpr std::uint32_t kVtable8D28 = 0x08CB8D28u;    // vtables the constructors below install
constexpr std::uint32_t kVtableC990 = 0x08CBC990u;
constexpr std::uint32_t kVtableAD00 = 0x08CBAD00u;
constexpr std::uint32_t kVtableAAA8 = 0x08CBAAA8u;
constexpr std::uint32_t kVtable4918 = 0x08CD4918u;
constexpr std::uint32_t kVtable7B80 = 0x08CD7B80u;
constexpr std::uint32_t kCrcTableMsb = 0x08CD9E88u;      // 256 words, most significant byte first
constexpr std::uint32_t kSingleton112C = 0x08D6112Cu; // the object func_08B1753C hands out

// r = first(this); then the tail call `next(r, this, extra...)`.
void pass_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t next,
                 std::initializer_list<std::uint32_t> extra) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_guest(rt, ctx, first, {self});
    }
    ctx.gpr[4] = result;
    ctx.gpr[5] = self;
    unsigned reg = 6u;
    for (const std::uint32_t value : extra) ctx.gpr[reg++] = value;
    tail_call(ctx, next, {});
}

void store_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    rt.memory().store32(ctx.gpr[4], vtable);
    ctx.gpr[2] = vtable;
}

} // namespace

// func_08931014(this) -> func_089364AC(func_089363FC(this), this, 34); func_08A5CC14(this) ->
// func_08AA3F44(func_08A5CB28(this), this).
void func_08931014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { pass_result(rt, ctx, 0x089363FCu, 0x089364ACu, {34u}); }
void func_08A5CC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { pass_result(rt, ctx, 0x08A5CB28u, 0x08AA3F44u, {}); }

} // namespace gt::game

GT_DECOMP(0x08931014u, gt::game::func_08931014, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A5CC14u, gt::game::func_08A5CC14, gt::ReturnKind::Word);

// --- batch 29 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kMemalign5840 = 0x08B35840u;  // (alignment, size): the other allocator of func_08B15490
constexpr std::uint32_t kContext8A70 = 0x08D68A70u;   // the object func_08B1C47C passes first
constexpr std::uint32_t kVtable4FDC = 0x08D74FDCu;    // vtables the constructors below install
constexpr std::uint32_t kVtable7C08 = 0x08CD7C08u;
constexpr std::uint32_t kVtableD618 = 0x08CCD618u;

// The virtual at `slot` of *holder (object, holder, a, b), 0 when either is null.
void holder_call4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t holder = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5];
    const std::uint32_t b = ctx.gpr[6];
    ctx.gpr[3] = a;
    ctx.gpr[7] = b;
    const std::uint32_t object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        if (holder != 0u) {
            ctx.gpr[4] = 0u;
            ctx.gpr[5] = holder;
            ctx.gpr[6] = a;
        }
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = word(rt, object);
    tail_call(ctx, word(rt, word(rt, object) + slot), {object, holder, a, b});
}

// The word at `offset` of the record func_08ABA410(x, y) finds, 0 when none.
void record_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t record = call_guest(rt, ctx, 0x08ABA410u, {ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = record != 0u ? word(rt, record + offset) : 0u;
}

// Stores the bytes at `offset` and `offset + 1` into *a and *b.
void byte_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + offset);
    rt.memory().store32(ctx.gpr[5], ctx.gpr[2]);
    ctx.gpr[3] = rt.memory().load8(ctx.gpr[4] + offset + 1u);
    rt.memory().store32(ctx.gpr[6], ctx.gpr[3]);
}

} // namespace

// Forwarders: func_08B1C47C(-, x) -> func_08B1C590(the object at 0x08D68A70, x, -5, -1);
// func_08992A4C(this): func_08A009BC(this), then func_089928A0(this, 0); func_08936578(-, -, a, b) ->
// func_089304C8(a, b); func_089E4BB8(key) -> func_089FE2D8(key, the table at 0x08CF6ED8).
void func_08B1C47C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {kContext8A70, ctx.gpr[5], 0xFFFFFFFBu, 0xFFFFFFFFu});
}
} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 23 cases), so the gate can't check it.
// func_08B1C47C was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B1C47Cu, gt::game::func_08B1C47C, gt::ReturnKind::Word);

// --- batch 30 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kDefaultA46C = 0x08C8A46Cu;   // what func_088FAF9C returns with no object
constexpr std::uint32_t kVtable3000 = 0x08CC3000u;    // vtables the constructors below install
constexpr std::uint32_t kVtable6110 = 0x08CC6110u;
constexpr std::uint32_t kVtable9D40 = 0x08CC9D40u;
constexpr std::uint32_t kVtable9AE8 = 0x08CC9AE8u;
constexpr std::uint32_t kListHead8ADC = 0x08D68ADCu;  // the head of the list func_08B1DDEC pushes onto
constexpr std::uint32_t kLockF450 = 0x08CFF450u;      // the lock func_08A7BE84 holds
constexpr std::uint32_t kObject705C = 0x08CF705Cu;    // ... around func_08AAD7A0 on this object

// The virtual at `slot` of *holder (object, holder, x), 0 when either is null (as func_08ABBE00).
void holder_call_or0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t holder = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    ctx.gpr[6] = x;
    const std::uint32_t object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        if (holder != 0u) {
            ctx.gpr[4] = 0u;
            ctx.gpr[5] = holder;
        }
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = word(rt, object);
    tail_call(ctx, word(rt, word(rt, object) + slot), {object, holder, x});
}

} // namespace

// func_088FB17C(this) -> func_089010EC(second) or func_089035B4(first) (a float; 0.0 with neither).
void func_088FB17C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (word(rt, ctx.gpr[4] + 0x4u) == 0u) ctx.fpr[0] = 0.0f;
    pair_dispatch(rt, ctx, 0x089010ECu, 0x089035B4u);
}

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.
GT_DECOMP(0x088FB17Cu, gt::game::func_088FB17C, gt::ReturnKind::Float);

// --- batch 31 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kVtable9498 = 0x08CD9498u;    // vtables the constructors below install
constexpr std::uint32_t kVtable9360 = 0x08CD9360u;
constexpr std::uint32_t kContext88A0 = 0x08D688A0u;   // the object func_08B18A28 passes first
constexpr std::uint32_t kListHead73E4 = 0x08D773E4u;  // the head of the list func_08B1E364 pushes onto
constexpr std::uint32_t kFallback290C = 0x08CF290Cu;  // what func_0892A07C returns for null

// r = func_0892FFE0(a, b, &buffer[128], 128); then func_089300CC(kind, buffer), or -1 when r is 0.
void buffer_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t kind) {
    GuestFrame frame(ctx, 0x90u);
    const std::uint32_t found = call_guest(rt, ctx, 0x0892FFE0u, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), 128u});
    ctx.gpr[2] = found != 0u ? call_guest(rt, ctx, 0x089300CCu, {kind, frame.at(0u)}) : 0xFFFFFFFFu;
}

// Stores the byte value at `offset` unless the byte at +0xA is set.
void store_unless_locked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[5] &= 0xFFu;
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0xAu);
    if (ctx.gpr[2] == 0u) rt.memory().store8(ctx.gpr[4] + offset, static_cast<std::uint8_t>(ctx.gpr[5]));
}

} // namespace

// Field forwarders: func_08A4D2D4(this) -> func_08A50758(the object at +0x78); func_08A4D2F8(this) ->
// func_08A503C8(the same object); func_089F0AF4(this) -> func_08B0B8CC(this + 0xC);
// func_08B18A28(x) -> func_08B20968(the object at 0x08D688A0, x); func_0893273C(pair) ->
// func_08930290(pair[0], pair[1]).
void func_08A4D2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_on_field(rt, ctx, 0x78u, 0x08A50758u); }
void func_08A4D2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A503C8u, {word(rt, ctx.gpr[4] + 0x78u)}); }
void func_089F0AF4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B0B8CCu, {ctx.gpr[4] + 0xCu}); }
// func_088FAE64(this) -> func_08900E14(second) or func_0890337C(first) (a float; 0.0 with neither).
void func_088FAE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (word(rt, ctx.gpr[4] + 0x4u) == 0u) ctx.fpr[0] = 0.0f;
    pair_dispatch(rt, ctx, 0x08900E14u, 0x0890337Cu);
}

} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 18 cases), so the gate can't check it.
// func_08A4D2D4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08A4D2D4u, gt::game::func_08A4D2D4, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 17 cases), so the gate can't check it.
// func_08A4D2F8 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08A4D2F8u, gt::game::func_08A4D2F8, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 17 cases), so the gate can't check it.
// func_089F0AF4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089F0AF4u, gt::game::func_089F0AF4, gt::ReturnKind::Word);
GT_DECOMP(0x088FAE64u, gt::game::func_088FAE64, gt::ReturnKind::Float);

// --- batch 32 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kFlag8AE0 = 0x08D68AE0u;      // the byte func_08B1E1C0 checks
constexpr std::uint32_t kList88EC = 0x08D688ECu;      // the list func_08B18E40 appends to (head, tail, count)
constexpr std::uint32_t kVtable7C38 = 0x08CD7C38u;    // vtables the constructors below install
constexpr std::uint32_t kVtable60B8 = 0x08CC60B8u;
constexpr std::uint32_t kVtable9620 = 0x08CD9620u;
constexpr std::uint32_t kHookFB38 = 0x08CDFB38u;      // the function pointer func_08AD85C8 calls
constexpr std::uint32_t kFarValue = 0x481907FFu;      // the float func_088D07C0 fills with (156703.98)

} // namespace

// func_0895EDA0(this, float out[2]): the two floats at +0x13D0 divided by 19.6.
void func_0895EDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float divisor = std::bit_cast<float>(0x419CCCCDu);
    for (std::uint32_t i = 0; i < 2u; ++i) {
        ctx.fpr[0] = float_at(rt, ctx.gpr[4] + 0x13D0u) / divisor;
        rt.memory().store32(ctx.gpr[5], std::bit_cast<std::uint32_t>(ctx.fpr[0]));
        ctx.gpr[4] += 4u;
        ctx.gpr[5] += 4u;
    }
    ctx.fpr[1] = divisor;
    ctx.gpr[2] = 2u;
    ctx.gpr[3] = 2u;
}

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.
GT_DECOMP(0x0895EDA0u, gt::game::func_0895EDA0, gt::ReturnKind::Word);

// --- batch 33 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kVtable6D38 = 0x08CD6D38u;  // vtables the constructors below install
constexpr std::uint32_t kVtable5F38 = 0x08CD5F38u;
constexpr std::uint32_t kVtable7C18 = 0x08CC7C18u;
constexpr std::uint32_t kVtable79C0 = 0x08CC79C0u;

// The byte at `offset` of the object at +0x4 (v1 keeps it).
void object4_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[3] = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[3] + offset);
}

// `query(...)` (arguments passed through) plus `add`.
void offset_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t query, std::uint32_t add) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, query, {}) + add;
}

// `target(&entry i, flag)` for entry i (0x2F8 bytes) of the table at +0xC0.
void entry_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t flag) {
    const std::uint32_t i = ctx.gpr[5];
    ctx.gpr[3] = i << 5;
    ctx.gpr[2] = i * 0x2F8u;
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + 0xC0u) + i * 0x2F8u, flag});
}

} // namespace

void func_089B45EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x089BA59Cu, {self});
    }
    tail_call(ctx, 0x089B44E4u, {self});
}
} // namespace gt::game

// func_089FB918 is reached only from inside its generated unit (the harness saw no call), so the gate
// can't check it.
// func_089B45EC reaches kernel imports the isolated run can't replay (not comparable in all 12 cases), so
// the gate can't check it.
// func_089B45EC was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089B45ECu, gt::game::func_089B45EC, gt::ReturnKind::Word);

// --- batch 34 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kVtable9488 = 0x08CD9488u;  // vtables the constructors below install
constexpr std::uint32_t kVtable9370 = 0x08CD9370u;
constexpr std::uint32_t kVtableA6F0 = 0x08CDA6F0u;
constexpr std::uint32_t kVtable77F0 = 0x08CD77F0u;
constexpr std::uint32_t kVtable9390 = 0x08CC9390u;
constexpr std::uint32_t kVtable9138 = 0x08CC9138u;
constexpr std::uint32_t kVtable6798 = 0x08CC6798u;
constexpr std::uint32_t kVtable3E60 = 0x08CC3E60u;
constexpr std::uint32_t kRegistry73E8 = 0x08D773E8u;  // the head of the list func_08B1E334 / func_08B1E2D4 push onto
constexpr std::uint32_t kGlobalF428 = 0x08CFF428u;    // the word func_08A7AD8C returns

// The address of entry i (1088 bytes) of the table at +0x10 (v0 = i << 10, as the original leaves it).
std::uint32_t entry_1088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t i = ctx.gpr[5];
    ctx.gpr[5] = i * 1088u;
    return word(rt, ctx.gpr[4] + 0x10u) + i * 1088u;
}

// The virtual at `slot` of *holder (object, holder, a, b, c); nothing (or 0, `zero_on_null`) when
// either is null. `c_mask` is applied to c first (0xFF for a bool argument).
void holder_call5(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t c_mask,
                  bool zero_on_null) {
    const std::uint32_t holder = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5];
    const std::uint32_t b = ctx.gpr[6];
    const std::uint32_t c = ctx.gpr[7] & c_mask;
    ctx.gpr[3] = a;
    ctx.gpr[9] = b;
    ctx.gpr[8] = c;
    const std::uint32_t object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        if (holder != 0u) {
            ctx.gpr[4] = 0u;
            ctx.gpr[5] = holder;
            ctx.gpr[6] = a;
            ctx.gpr[7] = b;
            ctx.gpr[2] = 0u;
        }
        if (zero_on_null) ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = word(rt, object);
    tail_call(ctx, word(rt, word(rt, object) + slot), {object, holder, a, b, c});
}

// `base(this)`, the vtable, then the tail call `next(this + offset)`.
void base_vtable_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t vtable,
                      std::uint32_t offset, std::uint32_t next) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, base, {self});
    }
    rt.memory().store32(self, vtable);
    ctx.gpr[2] = vtable;
    tail_call(ctx, next, {self + offset});
}

// `target(&field)` twice in a row (start, then the matching step) on the member at +0x4C; returns
// this + `result`.
void member_76_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t result) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B344E0u, {self + 0x4Cu});
        (void)call_guest(rt, ctx, 0x08B3457Cu, {self + 0x4Cu});
    }
    ctx.gpr[2] = self + result;
}

// r = first(a0, a1); then the tail call `next(r, a2, extra...)`.
void result_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t next,
                 std::initializer_list<std::uint32_t> extra) {
    const std::uint32_t kept = ctx.gpr[6];
    std::uint32_t result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_guest(rt, ctx, first, {ctx.gpr[4], ctx.gpr[5]});
    }
    ctx.gpr[2] = result;
    ctx.gpr[4] = result;
    ctx.gpr[5] = kept;
    unsigned reg = 6u;
    for (const std::uint32_t value : extra) ctx.gpr[reg++] = value;
    tail_call(ctx, next, {});
}

// Mirrors a value into the object at +0x2E4 when +0x1C is clear (as func_088E8A44).
std::uint32_t mirror_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t mirror = word(rt, ctx.gpr[4] + 0x2E4u);
    ctx.gpr[3] = mirror;
    if (mirror == 0u) return 0u;
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x1Cu);
    return ctx.gpr[2] == 0u ? mirror : 0u;
}

// A constructor that clears its five words after the vtable (+0x14 = `first`).
void construct_cleared6(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, kVtable9620);
    rt.memory().store32(self + 0x14u, first);
    rt.memory().store32(self + 0x18u, 0u);
    rt.memory().store32(self + 0x4u, 0u);
    rt.memory().store32(self + 0x8u, 0u);
    rt.memory().store32(self + 0xCu, 0u);
    rt.memory().store32(self + 0x10u, 0u);
    ctx.gpr[2] = kVtable9620;
}

} // namespace

void func_08ABC9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_call5(rt, ctx, 0x30u, 0xFFu, true); }
// func_08961058(this, first, slots, count): a table of `count` slots pointing at 48-byte records.
void func_08961058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t slots = ctx.gpr[6];
    const auto count = static_cast<std::int32_t>(ctx.gpr[7]);
    rt.memory().store32(self + 0xCu, 0u);
    rt.memory().store32(self, slots);
    rt.memory().store32(self + 0x4u, ctx.gpr[7]);
    rt.memory().store32(self + 0x8u, 0u);
    if (count <= 0) return;
    for (std::int32_t i = 0; i < count; ++i) {
        rt.memory().store32(ctx.gpr[6], ctx.gpr[5]);
        ctx.gpr[6] += 4u;
        ctx.gpr[5] += 48u;
    }
    ctx.gpr[2] = static_cast<std::uint32_t>(count);
}
// func_08961058 with other constants:
void func_08961024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t slots = ctx.gpr[6];
    const auto count = static_cast<std::int32_t>(ctx.gpr[7]);
    rt.memory().store32(self + 0xCu, 0u);
    rt.memory().store32(self, slots);
    rt.memory().store32(self + 0x4u, ctx.gpr[7]);
    rt.memory().store32(self + 0x8u, 0u);
    if (count <= 0) return;
    for (std::int32_t i = 0; i < count; ++i) {
        rt.memory().store32(ctx.gpr[6], ctx.gpr[5]);
        ctx.gpr[6] += 4u;
        ctx.gpr[5] += 48u;
    }
    ctx.gpr[2] = static_cast<std::uint32_t>(count);
}

// Results passed on: func_0894D9A0(a, b, c) -> func_0894F1C8(func_0894CF78(a, b), c, 1);
// func_088DF1F4(a, b, c) -> func_088D176C(func_088DF13C(a, b), c).
void func_0894D9A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { result_then(rt, ctx, 0x0894CF78u, 0x0894F1C8u, {1u}); }
void func_088DF1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { result_then(rt, ctx, 0x088DF13Cu, 0x088D176Cu, {}); }

} // namespace gt::game

// func_08ABC9D0 reaches kernel imports through its virtual (not comparable in all 10 cases), so the gate can't check it.
// GT_DECOMP(0x08ABC9D0u, gt::game::func_08ABC9D0, gt::ReturnKind::Word);
GT_DECOMP(0x08961058u, gt::game::func_08961058, gt::ReturnKind::Void);
GT_DECOMP(0x08961024u, gt::game::func_08961024, gt::ReturnKind::Void);
GT_DECOMP(0x0894D9A0u, gt::game::func_0894D9A0, gt::ReturnKind::Word);
GT_DECOMP(0x088DF1F4u, gt::game::func_088DF1F4, gt::ReturnKind::Word);

// --- batch 35 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kScriptValueBase = 0x08CD3638u;  // the base vtable script values fall back to when destroyed
constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu;     // destroys a temporary (as with_temporary)
constexpr std::uint32_t kAssignValue = 0x08A76ABCu;      // (this, &temporary): assigns a built value
constexpr std::uint32_t kFree = 0x08A5BB84u;             // (object, size)
constexpr std::uint32_t kFreeAligned = 0x08A5BC54u;      // (object, size, alignment)

// `new` of a script value: memory for `size` bytes, then `construct(object, x)` (x = a0 & mask).
void make_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
                 std::uint32_t mask = 0xFFFFFFFFu) {
    const std::uint32_t x = ctx.gpr[4] & mask;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocate, {size});
    (void)call_guest(rt, ctx, construct, {object, x});
    ctx.gpr[2] = object;
}

// The deleting destructor of a script value: its vtable, `member_dtor(this + 8)`, the base vtable, then
// the memory freed (`size` bytes).
void delete_script_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable,
                         std::uint32_t member_dtor, std::uint32_t size) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, member_dtor, {self + 0x8u});
    }
    rt.memory().store32(self, kScriptValueBase);
    ctx.gpr[2] = kScriptValueBase;
    tail_call(ctx, kFree, {self, size});
}

// A deleting destructor: its vtable, the member at `member` released, `base_dtor(this)`, then the
// memory freed — (this, 24, 4) aligned, or (this, 16) for `aligned` false.
void delete_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t member,
                   std::uint32_t base_dtor, bool aligned) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    ctx.gpr[2] = vtable;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kReleaseLocal, {self + member});
        ctx.gpr[2] = call_guest(rt, ctx, base_dtor, {self});
    }
    if (aligned) tail_call(ctx, kFreeAligned, {self, 24u, 4u});
    else tail_call(ctx, kFree, {self, 16u});
}

// `this = value built by build(&local, args...)`: built, assigned (kAssignValue), released; returns this.
void assign_built(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t build,
                  std::initializer_list<std::uint32_t> args, std::initializer_list<float> floats = {}) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    psprecomp::AllegrexContext call = ctx;
    unsigned reg = 5u;
    for (const std::uint32_t value : args) call.gpr[reg++] = value;
    (void)call_guest(rt, call, build, {frame.at(0u)}, floats);
    (void)call_guest(rt, ctx, kAssignValue, {self, frame.at(0u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    ctx.gpr[2] = self;
}

// Four optional outputs (signed halfwords from `offset` on); null pointers are skipped.
void halfword_outputs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    for (unsigned i = 0; i < 4u; ++i) {
        const std::uint32_t out = ctx.gpr[5u + i];
        if (out == 0u) continue;
        ctx.gpr[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(ctx.gpr[4] + offset + 2u * i))));
        rt.memory().store32(out, ctx.gpr[2]);
    }
}

// Three virtuals in a row on this: +0x1B8, +0x19C, then the tail call through `last`.
void three_virtuals(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t last) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, word(rt, word(rt, self) + 0x1B8u), {self});
        ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, self) + 0x19Cu), {self});
    }
    ctx.gpr[3] = word(rt, self);
    tail_call(ctx, word(rt, ctx.gpr[3] + last), {self});
}

// The object behind a smart pointer (func_08A5BB7C(the message at 0x08CB2B50) when it is null).
std::uint32_t checked_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    if (object == 0u) {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    }
    return object;
}

} // namespace

// Assignments through a built temporary (returning this): func_08A5DFD0(this, src) builds with
// func_08A5DEE8(&t, src, +0x18, +0x1C); func_08A85BF0 with func_08A85B1C(&t, +0x14); func_08A6D334 with
// func_08A6D2D4(&t, src + 0x14); func_08A87FC0 with func_08A87EEC(&t, the float at +0x14);
// func_08A97B40 with func_08A97A6C(&t, whether the byte at +0x14 is set).
void func_08A5DFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t src = ctx.gpr[5];
    assign_built(rt, ctx, 0x08A5DEE8u, {src, word(rt, src + 0x18u), word(rt, src + 0x1Cu)});
}
void func_08A85BF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_built(rt, ctx, 0x08A85B1Cu, {word(rt, ctx.gpr[5] + 0x14u)});
}
void func_08A6D334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_built(rt, ctx, 0x08A6D2D4u, {ctx.gpr[5] + 0x14u});
}
void func_08A87FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_built(rt, ctx, 0x08A87EECu, {ctx.gpr[5]}, {float_at(rt, ctx.gpr[5] + 0x14u)});
}
void func_08A97B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_built(rt, ctx, 0x08A97A6Cu, {rt.memory().load8(ctx.gpr[5] + 0x14u) != 0u ? 1u : 0u});
}

// Optional halfword outputs: func_08A0D048 (from +0x118), func_0899A9E4 (from +0x120).
void func_08A0D048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { halfword_outputs(rt, ctx, 0x118u); }
void func_0899A9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { halfword_outputs(rt, ctx, 0x120u); }

// func_08B17308(this): when the flag at +0x19DD is set: clears +0x19EC / +0x19F0, func_08B28C74(this +
// 0x1984), func_08B28C44(this + 0x1900), and clears the flag.
void func_08B17308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = rt.memory().load8(self + 0x19DDu);
    ctx.gpr[4] = self + 0x1984u;
    if (ctx.gpr[2] == 0u) return;
    rt.memory().store32(self + 0x19F0u, 0u);
    rt.memory().store32(self + 0x19ECu, 0u);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B28C74u, {self + 0x1984u});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C44u, {self + 0x1900u});
    }
    rt.memory().store8(self + 0x19DDu, 0u);
}

} // namespace gt::game

GT_DECOMP(0x08A0D048u, gt::game::func_08A0D048, gt::ReturnKind::Void);
GT_DECOMP(0x08A85BF0u, gt::game::func_08A85BF0, gt::ReturnKind::Word);
GT_DECOMP(0x0899A9E4u, gt::game::func_0899A9E4, gt::ReturnKind::Void);
GT_DECOMP(0x08A5DFD0u, gt::game::func_08A5DFD0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6D334u, gt::game::func_08A6D334, gt::ReturnKind::Word);
GT_DECOMP(0x08A87FC0u, gt::game::func_08A87FC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A97B40u, gt::game::func_08A97B40, gt::ReturnKind::Word);
// func_08B17308 reaches kernel imports the isolated run can't replay (not comparable in all 28 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17308u, gt::game::func_08B17308, gt::ReturnKind::Void);

// --- batch 36 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kLock = 0x08B344E0u;        // (mutex): lock (as member_76_pair)
constexpr std::uint32_t kUnlock = 0x08B3457Cu;      // (mutex): unlock
constexpr std::uint32_t kListeners = 0x08D7717Cu;   // the listener list func_08AB9CB0 / func_08AB9CFC walk
constexpr std::uint32_t kGlobalLock4470 = 0x08CF4470u;  // the mutex around the reads of func_089948A8 / func_08994810
constexpr std::uint32_t kRegistry0598 = 0x08D40598u;    // what func_08AD5DFC / func_08AD5940 register with
constexpr std::uint32_t kAssignSmart = 0x08A5BAD8u;     // (dst, value): smart-pointer assignment

// `virtual at slot` of each listener (node +0x4) on the list at kListeners (next at +0x0).
void notify_listeners(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    ctx.gpr[2] = 0x08D70000u;
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t node = word(rt, kListeners); node != 0u; node = word(rt, node)) {
        const std::uint32_t listener = word(rt, node + 0x4u);
        ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, listener) + slot), {listener});
    }
}

// `virtual at slot` of each object in the sibling chain from the word at `first` (next at +0x54).
void for_each_sibling(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t slot) {
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t child = word(rt, ctx.gpr[4] + first); child != 0u; child = word(rt, child + 0x54u))
        ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, child) + slot), {child});
}

// Resets the member at `offset` to a fresh value: `base(this)`, then build(&t, the table at
// kLookupTable), assigned with kAssignSmart and released.
void reset_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t build,
                  std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, base, {self});
    (void)call_guest(rt, ctx, build, {frame.at(0u), kLookupTable});
    if (self + offset != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {self + offset, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// `out = value built by build(&t, x)` (x computed by the caller), skipped when out is &t itself.
void store_built(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t build, std::uint32_t x) {
    const std::uint32_t out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, build, {frame.at(0u), x});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// `base(this)`, then the object at +0x14 (func_08A5BB7C(message) when null) handed to
// func_08A7BE18(object, x).
void forward_member20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5D4A0u, {self, x});
    const std::uint32_t object = word(rt, self + 0x14u);
    if (object == 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BB7Cu, {message});
    tail_call(ctx, 0x08A7BE18u, {object, x});
}

// A deleting destructor that releases two members (+0x1C and +0x18), runs func_08A5D354, frees 32
// bytes aligned to 4.
void delete_two_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kReleaseLocal, {self + 0x1Cu});
        (void)call_guest(rt, ctx, kReleaseLocal, {self + 0x18u});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5D354u, {self});
    }
    tail_call(ctx, kFreeAligned, {self, 32u, 4u});
}

// `call(this, x)` between kLock / kUnlock of the mutex at this + `mutex` (`target` gets this + `arg`).
void locked_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t mutex, std::uint32_t call,
                 std::uint32_t arg) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kLock, {self + mutex});
        ctx.gpr[2] = call_guest(rt, ctx, call, {self + arg, ctx.gpr[5]});
    }
    tail_call(ctx, kUnlock, {self + mutex});
}

// The word at `offset`, read under the mutex at kGlobalLock4470.
void locked_read(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, kLock, {kGlobalLock4470});
    const std::uint32_t value = word(rt, self + offset);
    (void)call_guest(rt, ctx, kUnlock, {kGlobalLock4470});
    ctx.gpr[2] = value;
}

// The byte at `offset` returned and cleared, inside func_08B34888 / func_08B34B24 on this + 0x10.
void take_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08B34888u, {self + 0x10u});
    const std::uint32_t flag = rt.memory().load8(self + offset);
    rt.memory().store8(self + offset, 0u);
    (void)call_guest(rt, ctx, 0x08B34B24u, {self + 0x10u});
    ctx.gpr[2] = flag;
}

// func_0898A188 / func_0898A1D4: `first(this)`, then func_0898A0CC(this, the table at 0x08C8C0C4) when
// the state byte at +0x1E8 is `state`.
void when_state(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t state) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, first, {self});
    }
    ctx.gpr[3] = rt.memory().load8(self + 0x1E8u);
    ctx.gpr[2] = state;
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x08C8C0C4u;
    if (ctx.gpr[3] == state) tail_call(ctx, 0x0898A0CCu, {});
}

// Bit 19 of the flags at +0x60 set to `on`; unless bit 18 was set, sets it too and calls
// func_08A10820(this, the object at +0x74 if its +0x4 is set, else 0).
void update_flags(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool on) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flags = on ? word(rt, self + 0x60u) | 0x80000u : word(rt, self + 0x60u) & ~0x80000u;
    ctx.gpr[6] = self;
    rt.memory().store32(self + 0x60u, flags);
    ctx.gpr[2] = on ? flags & 0x40000u : flags;
    ctx.gpr[3] = on ? flags | 0x40000u : flags & 0x40000u;
    if ((flags & 0x40000u) != 0u) return;
    if (!on) ctx.gpr[7] = flags | 0x40000u;
    rt.memory().store32(self + 0x60u, flags | 0x40000u);
    std::uint32_t object = word(rt, self + 0x74u);
    if (object != 0u) {
        ctx.gpr[2] = word(rt, object + 0x4u);
        if (ctx.gpr[2] == 0u) object = 0u;
    }
    tail_call(ctx, 0x08A10820u, {self, object});
}

// Stores x into the float at `offset` of the object at +0x80 when func_08966174(this) allows it, and
// marks the flags at +0xE4 (bit 2).
void store_if_allowed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08966174u, {self});
    }
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[3] = word(rt, self + 0x80u);
    rt.memory().store32(ctx.gpr[3] + offset, std::bit_cast<std::uint32_t>(x));
    ctx.gpr[2] = word(rt, self + 0xE4u) | 4u;
    rt.memory().store32(self + 0xE4u, ctx.gpr[2]);
}

} // namespace

} // namespace gt::game


// --- batch 37 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kLock4ACC = 0x08CF4ACCu;  // the mutex func_089AB068 / func_089AA5FC hold
constexpr std::uint32_t kLock49DC = 0x08CF49DCu;  // the mutex func_089A9570 holds

// The object at `offset` when it is live (its +0x4 set), else 0, read under `lock`.
void locked_live(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lock, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, kLock, {lock});
    std::uint32_t object = word(rt, self + offset);
    if (object != 0u && word(rt, object + 0x4u) == 0u) object = 0u;
    (void)call_guest(rt, ctx, kUnlock, {lock});
    ctx.gpr[2] = object;
}

// `new` of 16 bytes constructed by `construct(object, a, b)`.
void make_object2(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t construct) {
    const std::uint32_t a = ctx.gpr[4];
    const std::uint32_t b = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocate, {16u});
    (void)call_guest(rt, ctx, construct, {object, a, b});
    ctx.gpr[2] = object;
}

// When func_08966174(this) allows it: sets bit `bit` of the flags at +0x30 of the object at +0x80 to
// the bool argument, and marks +0xE4 (bit 2).
void allowed_bit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned bit) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t on = ctx.gpr[5] & 0xFFu;
    std::uint32_t allowed = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        allowed = call_guest(rt, ctx, 0x08966174u, {self});
    }
    if (allowed == 0u) {
        ctx.gpr[2] = allowed;
        return;
    }
    const std::uint32_t object = word(rt, self + 0x80u);
    const std::uint32_t flags = (word(rt, object + 0x30u) & ~(1u << bit)) | ((on & 1u) << bit);
    rt.memory().store32(object + 0x30u, flags);
    const std::uint32_t marks = word(rt, self + 0xE4u) | 4u;
    rt.memory().store32(self + 0xE4u, marks);
    ctx.gpr[2] = object;
    ctx.gpr[3] = flags;
    ctx.gpr[4] = marks;
}

// When func_08966174(this) allows it and it changes: the signed halfword at `offset` of the object at
// +0x80 = value, and marks +0xE4 (bit 2).
void allowed_half(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = ctx.gpr[5];
    std::uint32_t allowed = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        allowed = call_guest(rt, ctx, 0x08966174u, {self});
    }
    if (allowed == 0u) {
        ctx.gpr[2] = allowed;
        return;
    }
    const std::uint32_t object = word(rt, self + 0x80u);
    const auto old = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(object + offset))));
    ctx.gpr[3] = object;
    if (old == value) {
        ctx.gpr[2] = old;
        return;
    }
    rt.memory().store16(object + offset, static_cast<std::uint16_t>(value));
    const std::uint32_t marks = word(rt, self + 0xE4u) | 4u;
    rt.memory().store32(self + 0xE4u, marks);
    ctx.gpr[2] = marks;
}

// Two optional outputs filled by `first(this)` / `second(this)` (bytes or float words).
void two_outputs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second, bool floats) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out1 = ctx.gpr[5];
    const std::uint32_t out2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    for (const auto [out, getter] : {std::pair{out1, first}, std::pair{out2, second}}) {
        if (out == 0u) continue;
        const GuestResult result = call_guest(rt, ctx, getter, {self}, {});
        ctx.gpr[2] = result.v0;
        if (floats) rt.memory().store32(out, std::bit_cast<std::uint32_t>(result.f0));
        else rt.memory().store8(out, static_cast<std::uint8_t>(result.v0));
    }
}

// `push_back(x)` on the word vector at `vector` (begin, end, capacity); `grow(vector, end, &x)` when full.
void push_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vector, std::uint32_t grow) {
    const std::uint32_t vec = ctx.gpr[4] + vector;
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store32(frame.at(0u), x);
    std::uint32_t end = word(rt, vec + 0x4u);
    ctx.gpr[2] = word(rt, vec + 0x8u);
    if (end == ctx.gpr[2]) {
        ctx.gpr[2] = call_guest(rt, ctx, grow, {vec, end, frame.at(0u)});
        return;
    }
    if (end != 0u) {
        rt.memory().store32(end, x);
        end = word(rt, vec + 0x4u);
    }
    rt.memory().store32(vec + 0x4u, end + 4u);
}

// The member at +0xA8 assigned from other's (`assign(this's, other's)` after func_089D8974(this));
// returns other + 0xA8.
void assign_member168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t assign) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x089D8974u, {self, other});
    }
    ctx.gpr[2] = other + 0xA8u;
    if (other == 0u || self + 0xA8u == other + 0xA8u) return;
    tail_call(ctx, assign, {self + 0xA8u, other + 0xA8u});
}

} // namespace

// func_088D9C70(this): func_088E43A8(the object at +0x640, the byte at +0x5B5, 3, 0), or without it
// func_08B702B4(the 64-bit +0x98 * 50, 3, 0).
void func_088D9C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[3] = self;
    const std::uint32_t object = word(rt, self + 0x640u);
    ctx.gpr[2] = object;
    if (object != 0u) {
        tail_call(ctx, 0x088E43A8u, {object, rt.memory().load8(self + 0x5B5u), 3u, 0u});
        return;
    }
    const std::uint64_t product = static_cast<std::uint64_t>(word(rt, self + 0x98u)) * 50u;
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B702B4u, {static_cast<std::uint32_t>(product), static_cast<std::uint32_t>(product >> 32), 3u, 0u}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;  // a 64-bit result: callers read v1
}

// func_08866DA4(this, x) -> func_08866CD0(this, x), with x = 0.0 when the owner's byte +0x5B6 is set or
// func_08866960(this) holds.
void func_08866DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    float x = ctx.fpr[12];
    ctx.gpr[3] = word(rt, self + 0x5ACu);
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[3] + 0x5B6u);
    if (ctx.gpr[2] != 0u) x = 0.0f;
    else {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08866960u, {self});
        if (ctx.gpr[2] != 0u) x = 0.0f;
    }
    ctx.fpr[12] = x;
    tail_call(ctx, 0x08866CD0u, {self});
}

} // namespace gt::game

GT_DECOMP(0x088D9C70u, gt::game::func_088D9C70, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08866DA4u, gt::game::func_08866DA4, gt::ReturnKind::Word);

// --- batch 38 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kLock4AA4 = 0x08CF4AA4u;      // the mutex func_089AA6B0 holds
constexpr std::uint32_t kLock61B0 = 0x08CF61B0u;      // the mutex func_08A10718 holds
constexpr std::uint32_t kListeners7188 = 0x08D77188u; // the second listener list (func_08ABB924)
constexpr std::uint32_t kAllocateAligned4 = 0x08A5BC20u;  // (size, alignment) -> memory

// The 576-byte block at +0x10 released (func_08C25BFC, then freed) and forgotten, as func_08A7805C.
void release_block576(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self) {
    const std::uint32_t block = word(rt, self + 0x10u);
    if (block == 0u) return;
    rt.memory().store32(self + 0x10u, 0u);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08C25BFCu, {block, word(rt, block + 0x8u)});
    }
    tail_call(ctx, kFreeAligned, {block, 576u, 4u});
}

// `wrap(this, &object)` for a new `size`-byte object (aligned to 4) built by `construct(object, x)`.
void wrap_new(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
              std::uint32_t wrap, bool signed_byte = false) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = signed_byte ? static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(ctx.gpr[5]))) : ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object, x});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, wrap, {self, frame.at(0u)});
}

// `new` of `size` bytes built by `construct(object, args...)`.
void make_object_n(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
                   std::initializer_list<std::uint32_t> args) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocate, {size});
    std::uint32_t regs[4]{object, 0u, 0u, 0u};
    unsigned n = 1u;
    for (const std::uint32_t value : args) regs[n++] = value;
    (void)call_guest(rt, ctx, construct, {regs[0], regs[1], regs[2], regs[3]});
    ctx.gpr[2] = object;
}

// When func_08966174(this) allows it: a field (`mask` at `shift`) of the flags at +0x30 of the object at
// +0x80 set to `value`, marking +0xE4 (bit 2) — only when it changes, for `if_changed`.
void allowed_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned shift, std::uint32_t mask, bool if_changed) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = ctx.gpr[5] & (if_changed && mask == 3u ? 0xFFFFFFFFu : 0xFFu);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08966174u, {self});
    }
    if (ctx.gpr[2] == 0u) return;
    const std::uint32_t object = word(rt, self + 0x80u);
    const std::uint32_t flags = word(rt, object + 0x30u);
    ctx.gpr[4] = object;
    ctx.gpr[2] = (flags >> shift) & mask;
    ctx.gpr[3] = (flags & ~(mask << shift)) | ((value & mask) << shift);
    if (if_changed && ctx.gpr[2] == value) return;
    rt.memory().store32(object + 0x30u, ctx.gpr[3]);
    ctx.gpr[2] = word(rt, self + 0xE4u) | 4u;
    rt.memory().store32(self + 0xE4u, ctx.gpr[2]);
}

// A deleting destructor of a 28-byte script value: vtable, members released (+0x18 with kReleaseLocal
// / func_08A69D68, then the rest), the base vtable, freed.
void delete_value28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable,
                    std::initializer_list<std::pair<std::uint32_t, std::uint32_t>> members) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        for (const auto &[offset, release] : members) ctx.gpr[2] = call_guest(rt, ctx, release, {self + offset});
    }
    rt.memory().store32(self, kScriptValueBase);
    ctx.gpr[2] = kScriptValueBase;
    tail_call(ctx, kFree, {self, 28u});
}

// The virtual at `slot` of every child in the chain from +0x84 (next at +0x54), with (child, the byte
// at +0x98).
void for_each_child_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t child = word(rt, self + 0x84u); child != 0u; child = word(rt, child + 0x54u))
        ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, child) + slot), {child, rt.memory().load8(self + 0x98u)});
}

} // namespace

// func_08B177E4(this, keep): func_08B28C44(this + 0x1958); unless keep or +0x19F8 is non-negative:
// func_08B28C74(this + 0x19B0), the byte +0x15 of +0x19E0 set, func_08B7B34C(this + 0x1878, 2).
void func_08B177E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t keep = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C44u, {self + 0x1958u});
    if (keep != 0u) return;
    ctx.gpr[2] = word(rt, self + 0x19F8u);
    if (static_cast<std::int32_t>(ctx.gpr[2]) >= 0) return;
    (void)call_guest(rt, ctx, 0x08B28C74u, {self + 0x19B0u});
    rt.memory().store8(word(rt, self + 0x19E0u) + 0x15u, 1u);
    throw_call(frame, ctx, 0x08B7B34Cu, 0x08B17838u, {self + 0x1878u, 2u});  // longjmp: never back, so no host frame of this call is left
}

// func_08B0C6B8(a, b) -> the virtual +0x80 (r, a, b) of r = func_08B0C43C(a, b), -1 without one.
void func_08B0C6B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    std::uint32_t r;
    {
        GuestFrame frame(ctx, 0x10u);
        r = call_guest(rt, ctx, 0x08B0C43Cu, {a, b});
    }
    if (r == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = word(rt, r);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x80u);
    tail_call(ctx, ctx.gpr[2], {r, a, b});
}

void func_08AA20B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_built(rt, ctx, 0x08A97A6Cu, {ctx.gpr[5] & 0xFFu});
}

void func_08A654E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    delete_value28(rt, ctx, 0x08CD29A8u, {{0x18u, kReleaseLocal}, {0xCu, 0x08A75A88u}, {0x8u, 0x08A69D68u}});
}
void func_08A658E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    delete_value28(rt, ctx, 0x08CD2A48u, {{0x18u, 0x08A69D68u}, {0x14u, 0x08A69D68u}, {0x8u, 0x08A75A88u}});
}

// func_088A7548(this): when the owner's byte +0x4CC is set, clears it and calls CarParameter::end_info(this) (0x088A5A0C);
// then the virtual +0x0 of +0x4 (object, +0x0) and both cleared (as func_088978B4).
void func_088A7548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = word(rt, self);
    GuestFrame frame(ctx, 0x10u);
    if (rt.memory().load8(owner + 0x4CCu) != 0u) {
        rt.memory().store8(owner + 0x4CCu, 0u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x088A5A0Cu, {self});
    }
    const std::uint32_t object = word(rt, self + 0x4u);
    if (object == 0u) return;
    ctx.gpr[2] = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object)), {object, word(rt, self)});
    rt.memory().store32(self, 0u);
    rt.memory().store32(self + 0x4u, 0u);
}

} // namespace gt::game

GT_DECOMP(0x08B177E4u, gt::game::func_08B177E4, gt::ReturnKind::Void);
// func_08B0C6B8 reaches kernel imports the isolated run can't replay (not comparable in all 36 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C6B8u, gt::game::func_08B0C6B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA20B0u, gt::game::func_08AA20B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A654E4u, gt::game::func_08A654E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A658E4u, gt::game::func_08A658E4, gt::ReturnKind::Word);
GT_DECOMP(0x088A7548u, gt::game::func_088A7548, gt::ReturnKind::Void);

// --- batch 39 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kGuardAcquire = 0x08B6441Cu;  // (guard) -> whether this caller must construct (C++ static locals)
constexpr std::uint32_t kGuardRelease = 0x08B64494u;  // (guard)
constexpr std::uint32_t kAtExit = 0x08B77B1Cu;        // (function): registers a destructor for exit

// The function-local static at `object`: constructed once by `construct(object)` under `guard`, its
// destructor `dtor` registered at exit; returns &object.
void static_instance(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                     std::uint32_t construct, std::uint32_t dtor) {
    ctx.gpr[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(guard))));
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        GuestFrame frame(ctx, 0x10u);
        if (call_guest(rt, ctx, kGuardAcquire, {guard}) != 0u) {
            (void)call_guest(rt, ctx, construct, {object});
            (void)call_guest(rt, ctx, kGuardRelease, {guard});
            (void)call_guest(rt, ctx, kAtExit, {dtor});
        }
    }
    ctx.gpr[2] = object;
}

// `wrap(this, &object)` for a new `size`-byte object (aligned to 4) built by `construct(object, x, y)`.
void wrap_new2(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
               std::uint32_t wrap) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    const std::uint32_t y = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object, x, y});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, wrap, {self, frame.at(0u)});
}

// t = func_089559C4(this) + x (x in f12); returns t * the float at `far` of record func_089551B0(this) +
// (1 - t) * `near_value` (PSP float products).
float blend_by_progress(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t far, std::uint32_t near,
                        bool near_in_record) {
    const std::uint32_t self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const float t = call_guest(rt, ctx, 0x089559C4u, {self}, {}).f0 + x;
    const std::uint32_t record = call_guest(rt, ctx, 0x089551B0u, {self});
    const float far_value = float_at(rt, record + far);
    float near_value;
    if (near_in_record) near_value = float_at(rt, call_guest(rt, ctx, 0x089551B0u, {self}) + near);
    else near_value = float_at(rt, word(rt, self + 0x8u) + near);
    return psp_mul(t, far_value) + psp_mul(near_value, 1.0f - t);
}

// The virtual +0x1C of the object at +0x40 of the record at +0xC (with a1 passed on), when both exist.
std::uint32_t object64_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, word(rt, ctx.gpr[4] + 0xCu) + 0x40u);
    if (object == 0u) return 0u;
    return call_guest(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, ctx.gpr[5]});
}

// The x range check of func_08AF7684: whether x (+0x0..+0x4, or +0xC set) is a non-empty range.
bool range_nonempty(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t x) {
    ctx.gpr[2] = word(rt, x + 0xCu);
    ctx.gpr[3] = word(rt, x + 0x4u);
    if (ctx.gpr[2] == 0u && ctx.gpr[3] == 0u) return false;
    ctx.gpr[2] = word(rt, x);
    return ctx.gpr[2] != ctx.gpr[3];
}

} // namespace

// func_08B0C650(a, b) -> the virtual +0x84 (r, a, b, 1) of r = func_08B0C43C(a, b), -1 without one.
void func_08B0C650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    std::uint32_t r;
    {
        GuestFrame frame(ctx, 0x10u);
        r = call_guest(rt, ctx, 0x08B0C43Cu, {a, b});
    }
    if (r == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = word(rt, r);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x84u);
    tail_call(ctx, ctx.gpr[2], {r, a, b, 1u});
}

// func_08B180F4(this): the virtual +0x1C (this, 0), func_08B24D84(this, the pair at +0x1860 + 8 * side),
// flips the side (+0x1874), then the virtual +0x18.
void func_08B180F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, word(rt, word(rt, self) + 0x1Cu), {self, 0u});
        const std::uint32_t pair = self + 0x1860u + (word(rt, self + 0x1874u) << 3);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B24D84u, {self, word(rt, pair + 0x4u), word(rt, pair + 0x8u)});
    }
    rt.memory().store32(self + 0x1874u, word(rt, self + 0x1874u) ^ 1u);
    ctx.gpr[3] = word(rt, self);
    tail_call(ctx, word(rt, ctx.gpr[3] + 0x18u), {self});
}

} // namespace gt::game

// func_08B0C650 reaches kernel imports the isolated run can't replay (not comparable in all 42 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C650u, gt::game::func_08B0C650, gt::ReturnKind::Word);
// func_08B180F4 reaches kernel imports the isolated run can't replay (not comparable in all 33 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B180F4u, gt::game::func_08B180F4, gt::ReturnKind::Word);

// --- batch 40 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kEmptyString = 0x08D74FDCu;  // the shared empty representation strings start from

// A function-local static whose constructor is inline: the vtable at +0x0 and the word (or byte, for
// `byte_flag`) at +0x4 = `field`; its destructor `dtor` registered at exit; returns &object.
void static_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                  std::uint32_t vtable, std::uint32_t field, bool byte_flag, std::uint32_t dtor) {
    ctx.gpr[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(guard))));
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        GuestFrame frame(ctx, 0x10u);
        if (call_guest(rt, ctx, kGuardAcquire, {guard}) != 0u) {
            if (byte_flag) rt.memory().store8(object + 0x4u, static_cast<std::uint8_t>(field));
            else rt.memory().store32(object + 0x4u, field);
            rt.memory().store32(object, vtable);
            (void)call_guest(rt, ctx, kGuardRelease, {guard});
            (void)call_guest(rt, ctx, kAtExit, {dtor});
        }
    }
    ctx.gpr[2] = object;
}

// `wrap(this, &object)` for a new `size`-byte object (aligned to 4) built by `construct(object, x, y, z)`.
void wrap_new3(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
               std::uint32_t wrap) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5], y = ctx.gpr[6], z = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object, x, y, z});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, wrap, {self, frame.at(0u)});
}

// out = a value `wrap(&t, &object)` builds around a new `size`-byte object `construct(object, arg)` made.
void store_new(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t out, std::uint32_t size,
               std::uint32_t construct, std::uint32_t arg, std::uint32_t wrap) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object, arg});
    rt.memory().store32(frame.at(0u), object);
    (void)call_guest(rt, ctx, wrap, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(4u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
}

// func_08B55AAC(5, the signed byte +0x150 is 0) and (6, +0x151 is 0), unless both are 0.
void apply_two_flags(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    const auto first = static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(object + 0x150u)));
    const auto second = static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(object + 0x151u)));
    if ((first | second) == 0) return;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B55AACu, {5u, first == 0 ? 1u : 0u});
    }
    tail_call(ctx, 0x08B55AACu, {6u, second == 0 ? 1u : 0u});
}

} // namespace

} // namespace gt::game


// --- batch 41 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kEmptyStringRep = 0x08D74FD0u;  // the shared empty string representation (data at +0xC)

// Releases the string whose data pointer is `data` (reference count at -4, representation at -12):
// func_08B60804(&count, -1) and, on the last reference, func_08B8542C(rep, &scratch).
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data) {
    const std::uint32_t rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<std::int32_t>(call_guest(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        (void)call_guest(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

// As release_string, leaving v0 as the original's inline code does: the data pointer, then the count call's result,
// then the free call's.
void release_string_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, bool data_in_v0 = true) {
    if (data_in_v0) ctx.gpr[2] = data;
    const std::uint32_t rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) ctx.gpr[2] = call_guest(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

// As blend_by_progress, with the far value indexed (+ 4 * i) and the near value from `near_fn(this, i)`.
float blend_indexed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t far, std::uint32_t near_fn,
                    std::uint32_t near) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t i = ctx.gpr[5];
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const float t = call_guest(rt, ctx, 0x089559C4u, {self, i}, {}).f0 + x;
    const std::uint32_t record = call_guest(rt, ctx, 0x089551B0u, {self, i});
    const float far_value = float_at(rt, record + (i << 2) + far);
    const float near_value = float_at(rt, call_guest(rt, ctx, near_fn, {self, i}) + near);
    return psp_mul(t, far_value) + psp_mul(near_value, 1.0f - t);
}

// func_08AF7148-style walkers: `visit(entry)` for each 28-byte entry at +0x38 (count +0x34) whose kind
// byte is `kind` (all of them for a negative kind).
void for_each_entry_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t visit) {
    const std::uint32_t self = ctx.gpr[4];
    const auto kind = static_cast<std::int32_t>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(rt.memory().load16(self + 0x34u)); ++i) {
        const std::uint32_t entry = word(rt, self + 0x38u) + static_cast<std::uint32_t>(i) * 28u;
        if (kind < 0 || rt.memory().load8(entry) == static_cast<std::uint32_t>(kind)) ctx.gpr[2] = call_guest(rt, ctx, visit, {entry});
    }
}

// The handle refresh of func_08AF72A4: func_08B527B4 (marking bit 7 of `flags`) or func_08B52814, with
// (0x88EB, size, data); the result goes to `out`.
void refresh_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool first, std::uint32_t size,
                    std::uint32_t data, std::uint32_t out, std::uint32_t flags) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, first ? 0x08B527B4u : 0x08B52814u, {0x88EBu, size, data});
    rt.memory().store32(out, ctx.gpr[2]);
    if (first) rt.memory().store8(flags, static_cast<std::uint8_t>(rt.memory().load8(flags) | 0x80u));
}

} // namespace

// func_08AF2864(this): the source object's virtual +0x18 (or func_08B55098(0) without one, when +0x4 is
// set), then the virtual +0x1C of its +0x4 object.
void func_08AF2864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t pair = word(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        if (const std::uint32_t first = word(rt, pair); first != 0u) (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, first) + 0x18u), {first});
        else if (word(rt, pair + 0x4u) != 0u) (void)call_guest(rt, ctx, 0x08B55098u, {0u});
        else return;
    }
    const std::uint32_t second = word(rt, word(rt, self) + 0x4u);
    ctx.gpr[2] = second;
    if (second == 0u) return;
    tail_call(ctx, word(rt, word(rt, second) + 0x1Cu), {second});
}

// func_0890640C(this, x): when func_08906398(this): func_08906038(engine, +0x154 of *this) if positive,
// then func_089061F4(engine, x's +0x1C) — engine = +0x48 of *this's +0x14; else 0.0.
void func_0890640C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    float second = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        if (call_guest(rt, ctx, 0x08906398u, {self}) == 0u) {
            ctx.fpr[0] = 0.0f;
            return;
        }
        const float first = float_at(rt, word(rt, self) + 0x154u);
        second = float_at(rt, x + 0x1Cu);  // read before the first call
        if (0.0f < first) (void)call_guest(rt, ctx, 0x08906038u, {word(rt, word(rt, word(rt, self) + 0x14u) + 0x48u)}, {first});
    }
    ctx.fpr[12] = second;
    tail_call(ctx, 0x089061F4u, {word(rt, word(rt, word(rt, self) + 0x14u) + 0x48u)});
}

} // namespace gt::game

GT_DECOMP(0x08AF2864u, gt::game::func_08AF2864, gt::ReturnKind::Void);
GT_DECOMP(0x0890640Cu, gt::game::func_0890640C, gt::ReturnKind::Float);

// --- batch 42 ---

namespace gt::game {
namespace {

// A setting clamped into [low, high], scaled and truncated, handed to func_08AD8CB0(record + 0x3C, id,
// value) for the record func_08ADDCD4(this, name) finds.
void store_scaled_setting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t name, float low,
                          std::uint32_t high, std::uint32_t scale, std::uint32_t id) {
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t record = call_guest(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], name});
    ctx.gpr[2] = record;
    if (record == 0u) return;
    const float hi = float_at(rt, high);
    float value;
    if (!(x < hi)) value = hi;
    else if (x < low) value = low;
    else value = x;
    const float scaled = psp_mul(value, float_at(rt, scale));
    ctx.gpr[2] = call_guest(rt, ctx, 0x08AD8CB0u, {record + 0x3Cu, id, static_cast<std::uint32_t>(gt::trunc_word(scaled))});
}

// The status refresh of func_08AE2B7C / func_08AE28E0 (inside func_08AEB808 / func_08AEB82C).
void refresh_status(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t query, std::uint32_t keep_mask,
                    bool flag6_gate) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t handle = word(rt, self + 0x98u);
    if (static_cast<std::int32_t>(handle) < 0) return;
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08AEB808u, {self});
    std::uint32_t status = word(rt, self + 0xCu);
    const std::uint32_t bits = call_guest(rt, ctx, query, {handle});
    status = (status & ~keep_mask) | (bits & keep_mask);
    if (flag6_gate) status = (bits & 64u) != 0u ? status | 2u : status & ~2u;
    else status |= 32u;
    if ((bits & 4u) != 0u) status &= ~0x42u;
    if ((bits & 2u) == 0u) status = (status & ~2u) | 16u;
    rt.memory().store32(self + 0xCu, status);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08AEB82Cu, {handle});
}

// A camera-like matrix: identity rotation, translation (x, y, z), then func_08B4E9D4(object, &m).
void set_identity_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t at,
                     float x, float y, float z) {
    for (std::uint32_t i = 0; i < 16u; ++i) rt.memory().store32(at + 4u * i, 0u);
    const std::uint32_t one = std::bit_cast<std::uint32_t>(1.0f);
    rt.memory().store32(at + 0x0u, one);
    rt.memory().store32(at + 0x14u, one);
    rt.memory().store32(at + 0x28u, one);
    rt.memory().store32(at + 0x3Cu, one);
    rt.memory().store32(at + 0x30u, std::bit_cast<std::uint32_t>(x));
    rt.memory().store32(at + 0x34u, std::bit_cast<std::uint32_t>(y));
    rt.memory().store32(at + 0x38u, std::bit_cast<std::uint32_t>(z));
    (void)call_guest(rt, ctx, 0x08B4E9D4u, {object, at});
}

} // namespace

// func_08956650(this, i, x): func_08960FD4(+0xC, i) with (the owner's +0x520, a progress blend of +0x48 /
// func_08955300's +0xCC).
void func_08956650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t i = ctx.gpr[5];
    const float x = ctx.fpr[12];
    const std::uint32_t target = word(rt, self + 0xCu);
    float blended;
    {
        GuestFrame frame(ctx, 0x20u);
        const float t = call_guest(rt, ctx, 0x089559C4u, {self, i}, {}).f0 + x;
        const std::uint32_t record = call_guest(rt, ctx, 0x089551B0u, {self, i});
        const float far_value = float_at(rt, record + (i << 2) + 0x48u);
        const float near_value = float_at(rt, call_guest(rt, ctx, 0x08955300u, {self, i}) + 0xCCu);
        blended = psp_mul(t, far_value) + psp_mul(near_value, 1.0f - t);
    }
    ctx.fpr[12] = float_at(rt, word(rt, self + 0x8u) + 0x520u);
    ctx.fpr[13] = blended;
    tail_call(ctx, 0x08960FD4u, {target, i});
}

// func_0894DAD0(this): func_08958C18 when +0x20 is set, then for each item i (count +0x8) whose
// func_0894CF40 record has +0x8 set: func_089567C0 and func_08946D80 on func_0894CFF8(this, i).
void func_0894DAD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x20u) != 0u) (void)call_guest(rt, ctx, 0x08958C18u, {self});
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(word(rt, self + 0x8u)); ++i) {
        const std::uint32_t record = call_guest(rt, ctx, 0x0894CF40u, {self, static_cast<std::uint32_t>(i)});
        if (word(rt, record + 0x8u) == 0u) continue;
        const std::uint32_t item = call_guest(rt, ctx, 0x0894CFF8u, {self, static_cast<std::uint32_t>(i)});
        (void)call_guest(rt, ctx, 0x089567C0u, {item});
        (void)call_guest(rt, ctx, 0x08946D80u, {item});
    }
}

} // namespace gt::game

GT_DECOMP(0x08956650u, gt::game::func_08956650, gt::ReturnKind::Word);
GT_DECOMP(0x0894DAD0u, gt::game::func_0894DAD0, gt::ReturnKind::Void);

namespace gt::game {
namespace {

constexpr std::uint32_t kPropertyBase = 0x08CCD990u;  // the base vtable property descriptors revert to

// Hands the property at this + `offset` to visitor's virtual +0x8 through a stack descriptor {vtable,
// empty name, -1, &field}; the descriptor's name string is released afterwards.
void visit_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t visitor = ctx.gpr[5];
    std::uint32_t name;
    {
        GuestFrame frame(ctx, 0x30u);
        rt.memory().store32(frame.at(8u), kEmptyString);
        rt.memory().store32(frame.at(12u), 0xFFFFFFFFu);
        rt.memory().store32(frame.at(4u), vtable);
        rt.memory().store32(frame.at(16u), self + offset);
        // `addiu a2, a0, offset; lw a3, 0(a1); lw v0, 8(a3); jalr v0` (all 119 users): the visitor's slot runs with
        // a2 = the field, a3 = its own vtable, v1 = -1 and v0 = itself.
        ctx.gpr[6] = self + offset;
        ctx.gpr[7] = word(rt, visitor);
        ctx.gpr[3] = 0xFFFFFFFFu;
        (void)gt::game::hot::call_indirect(rt, ctx, word(rt, ctx.gpr[7] + 0x8u), {visitor, frame.at(4u)});
        name = word(rt, frame.at(8u));
        rt.memory().store32(frame.at(4u), kPropertyBase);
    }
    release_string(rt, ctx, name);
}

// A function-local static holding only a vtable, then `use(this, arg's +0x1C)` and func_08AF1DC8(arg's +0x4,
// &static, 0x10000).
void static_vtable_use(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                       std::uint32_t vtable, std::uint32_t dtor, std::uint32_t use) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        if (static_cast<std::int8_t>(rt.memory().load8(guard)) == 0 && call_guest(rt, ctx, kGuardAcquire, {guard}) != 0u) {
            rt.memory().store32(object, vtable);
            (void)call_guest(rt, ctx, kGuardRelease, {guard});
            (void)call_guest(rt, ctx, kAtExit, {dtor});
        }
        ctx.gpr[2] = call_guest(rt, ctx, use, {self, word(rt, arg + 0x1Cu)});
    }
    tail_call(ctx, 0x08AF1DC8u, {word(rt, arg + 0x4u), object, 0x10000u});
}

// When func_08966174 allows: bits `a` and `b` of the +0x80 object's flags set, or bit `b` cleared; marks +0xE4.
void allowed_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t a, std::uint32_t b) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t on = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08966174u, {self});
    }
    if (ctx.gpr[2] == 0u) return;
    const std::uint32_t object = word(rt, self + 0x80u);
    if (on != 0u) {
        rt.memory().store32(object + 0x30u, word(rt, object + 0x30u) | a);
        const std::uint32_t again = word(rt, self + 0x80u);
        rt.memory().store32(again + 0x30u, word(rt, again + 0x30u) | b);
    } else {
        rt.memory().store32(object + 0x30u, word(rt, object + 0x30u) & ~b);
    }
    ctx.gpr[2] = word(rt, self + 0xE4u) | 4u;
    rt.memory().store32(self + 0xE4u, ctx.gpr[2]);
}

// The deleting destructor tail of the display nodes with a vector at +0xA8: `destroy(begin, end, &t)`,
// the storage freed (elements of 1 << shift bytes), func_089D8D30, then 184 bytes freed.
void delete_node_with_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vt0, std::uint32_t vt56,
                             std::uint32_t destroy, unsigned shift, bool release_first) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vt0);
    rt.memory().store32(self + 0x38u, vt56);
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, destroy, {word(rt, self + 0xA8u), word(rt, self + 0xACu), frame.at(0u)});
    if (const std::uint32_t data = word(rt, self + 0xA8u); data != 0u) {
        if (release_first) (void)call_guest(rt, ctx, 0x08B35254u, {data});
        else {
            const auto bytes = static_cast<std::uint32_t>((static_cast<std::int32_t>(word(rt, self + 0xB0u) - data) >> shift) << shift);
            (void)call_guest(rt, ctx, kFreeAligned, {data, bytes, 4u});
        }
    }
    (void)call_guest(rt, ctx, 0x089D8D30u, {self});
    ctx.gpr[2] = call_guest(rt, ctx, kFreeAligned, {self, 184u, 4u});
}

// Resets the value at this + `offset` to a fresh func_089E4C14(&t, kLookupTable).
void reset_value_e4c14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t offset,
                       std::uint32_t local) {
    (void)call_guest(rt, ctx, 0x089E4C14u, {local, kLookupTable});
    if (self + offset != local) (void)call_guest(rt, ctx, kAssignSmart, {self + offset, word(rt, local)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {local});
}

} // namespace

} // namespace gt::game


// --- batch 43 ---

namespace gt::game {
namespace {

// func_08A5BB7C(message) when `object` is null (the original's null-object assert).
void null_check(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {message});
}

// out = the shared object at `global` (func_08A76AB4), created on first use: `size` bytes built by
// `construct`, retained (func_08A5BA28) and registered under `name` (func_08A9BACC) with the registry
// func_08A9DD14 gives (`message` when it is missing).
void shared_singleton(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t global, std::uint32_t size,
                      std::uint32_t construct, std::uint32_t message, std::uint32_t name) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, global) == 0u) {
        const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
        (void)call_guest(rt, ctx, construct, {object});
        rt.memory().store32(global, object);
        (void)call_guest(rt, ctx, 0x08A5BA28u, {object});
        (void)call_guest(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const std::uint32_t registry = word(rt, frame.at(0u));
        null_check(rt, ctx, registry, message);
        (void)call_guest(rt, ctx, 0x08A9BACCu, {registry, name});
        (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    }
    rt.memory().store32(frame.at(4u), word(rt, global));
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A76AB4u, {out, frame.at(4u)});
}

// func_08A62468 and its twins: the key at this + 8 = func_08A69654 of a string func_08AA69A0(stream, &s)
// reads; the string is released afterwards.
void read_string_key(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    rt.memory().store32(frame.at(8u), kEmptyString);
    (void)call_guest(rt, ctx, 0x08AA69A0u, {stream, frame.at(8u)});
    (void)call_guest(rt, ctx, 0x08A69654u, {frame.at(4u), frame.at(8u)});
    (void)call_guest(rt, ctx, kKeyCopy, {self + 0x8u, frame.at(4u)});
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A69D68u, {frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(8u)));
}

// A value from this's virtual +0x38(&t, x, y[, z]) handed to func_08A61584(*holder, &t).
void holder_virtual56(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, bool three) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5];
    const std::uint32_t x = ctx.gpr[6], y = ctx.gpr[7], z = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const std::uint32_t build = word(rt, word(rt, self) + 0x38u);
    if (three) (void)call_guest(rt, ctx, build, {self, frame.at(0u), x, y, z});
    else (void)call_guest(rt, ctx, build, {self, frame.at(0u), x, y});
    const std::uint32_t target = word(rt, holder);
    null_check(rt, ctx, target, message);
    (void)call_guest(rt, ctx, 0x08A61584u, {target, frame.at(0u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// out = a bool value (func_08A97A6C) comparing the 64-bit this +0x18 with what *holder's virtual +0x50
// returns: (unsigned) less for 'l', equal for '=', not equal for '!'.
void compare_u64_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, char mode) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    const std::uint32_t low = word(rt, self + 0x18u), high = word(rt, self + 0x1Cu);
    GuestFrame frame(ctx, 0x30u);
    null_check(rt, ctx, object, 0x08CB0080u);
    ctx.gpr[3] = word(rt, object);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_guest(rt, ctx, word(rt, word(rt, object) + 0x50u), {object}, {});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)call_guest(rt, ctx, 0x08A97A6Cu, {frame.at(0u), flag ? 1u : 0u});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// out = a float value (func_08A87EEC) of this +0x14 combined (`op`: '*', '+' or '-') with what
// *holder's virtual +0x54 returns.
void float_value_op(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, char op) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    const float mine = float_at(rt, self + 0x14u);
    GuestFrame frame(ctx, 0x30u);
    null_check(rt, ctx, object, 0x08CB195Cu);
    const float other = call_guest(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}, {}).f0;
    const float result = op == '*' ? psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)call_guest(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {result});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// out = an int value (func_08A85B1C) from this +0x14 (mine) and what *holder's virtual `slot` returns
// (other): `op` '*', '+', '-', '&' or '|' combines them; 'g' (other >= mine), 'l' (other < mine), 'L'
// (other <= mine) and 'n' (other != mine) compare them (signed).
void int_value_op(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, char op, std::uint32_t slot = 0x3Cu) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    const std::uint32_t mine = word(rt, self + 0x14u);
    GuestFrame frame(ctx, 0x20u);
    null_check(rt, ctx, object, 0x08CB181Cu);
    const std::uint32_t other = call_guest(rt, ctx, word(rt, word(rt, object) + slot), {object});
    const auto m = static_cast<std::int32_t>(mine), o = static_cast<std::int32_t>(other);
    std::uint32_t value = 0u;
    switch (op) {
    case '*': value = mine * other; break;
    case '+': value = mine + other; break;
    case '-': value = mine - other; break;
    case '&': value = mine & other; break;
    case '|': value = mine | other; break;
    case 'n': value = mine != other ? 1u : 0u; break;
    case 'g': value = o < m ? 0u : 1u; break;
    case 'l': value = o < m ? 1u : 0u; break;
    case 'L': value = m < o ? 0u : 1u; break;
    }
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

} // namespace

// func_08B10D34(this): when the queue head (+0x5C's first) is ready (func_08B0DD88), it is handed to
// virtual +0x6C, removed (func_08B10CC4), func_08B10A40 / func_08B0E31C run on it and its virtual +0x24.
void func_08B10D34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t item = word(rt, word(rt, self + 0x5Cu));
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B0DD88u, {item});
        if (ctx.gpr[2] == 0u) return;
        (void)call_guest(rt, ctx, word(rt, word(rt, self) + 0x6Cu), {self, item});
        (void)call_guest(rt, ctx, 0x08B10CC4u, {self, item});
        (void)call_guest(rt, ctx, 0x08B10A40u, {item});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B0E31Cu, {item});
    }
    tail_call(ctx, word(rt, word(rt, item) + 0x24u), {item});
}

} // namespace gt::game

// func_08AF4F90 reaches kernel imports the isolated run can't replay (not comparable in all 58 cases),
// so the gate can't check it.
// func_08B10D34 reaches kernel imports the isolated run can't replay (not comparable in all 26 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10D34u, gt::game::func_08B10D34, gt::ReturnKind::Void);

// --- batch 44 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kByteProperty = 0x08CCD9C0u;   // descriptor vtables of byte, float and int properties
constexpr std::uint32_t kFloatProperty = 0x08CCD9F0u;
constexpr std::uint32_t kIntProperty = 0x08CCD978u;

// Allegrex trunc.w.s: toward zero, saturating; NaN and +inf give INT32_MAX, -inf INT32_MIN.
std::int32_t trunc_word(float value) {
    constexpr std::int32_t kMin = -2147483647 - 1, kMax = 2147483647;
    if (!std::isfinite(value)) return std::isinf(value) && std::signbit(value) ? kMin : kMax;
    const double input = value;
    if (input <= -2147483648.0) return kMin;
    if (input >= 2147483647.0) return kMax;
    return gt::trunc_word(input);
}

// Reads a property through visitor's virtual +0x8 into a local — the inverse of visit_property: a stack
// descriptor {vtable, empty name, -1, &value} whose name is released afterwards. Returns the value (a byte
// for `byte_value`, else a word).
std::uint32_t read_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, bool byte_value,
                            std::uint32_t frame_bytes = 0x30u) {
    const std::uint32_t visitor = ctx.gpr[5];
    GuestFrame frame(ctx, frame_bytes);  // the original's: the visitor can keep the descriptor's address
    const std::uint32_t descriptor = frame.at(byte_value ? 4u : 8u);
    const std::uint32_t value = frame.at(byte_value ? 1u : 4u);
    rt.memory().store32(descriptor + 0x4u, kEmptyString);
    rt.memory().store32(descriptor + 0x8u, 0xFFFFFFFFu);
    rt.memory().store32(descriptor + 0xCu, value);
    rt.memory().store32(descriptor, vtable);
    // `lw a2, 0(a1); lw v0, 8(a2); jalr v0`: the visitor's slot runs with a2 = its own vtable and v0 = itself (every
    // one of the 73 users has that prologue).
    ctx.gpr[6] = word(rt, visitor);
    ctx.gpr[3] = value;
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, ctx.gpr[6] + 0x8u), {visitor, descriptor});
    rt.memory().store32(descriptor, kPropertyBase);
    release_string(rt, ctx, word(rt, descriptor + 0x4u));
    return byte_value ? rt.memory().load8(value) : word(rt, value);
}

// A property read (read_property) handed to `apply(this, value)`.
void read_property_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, bool byte_value,
                        std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = read_property(rt, ctx, vtable, byte_value);
    GuestFrame frame(ctx, 0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    const std::uint32_t saved_s2 = ctx.gpr[18];
    ctx.gpr[18] = self;
    ctx.gpr[2] = call_guest(rt, ctx, apply, {self, value});
    ctx.gpr[18] = saved_s2;
}

// A float property handed to `apply(this, value)` in $f12.
void read_float_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = read_property(rt, ctx, kFloatProperty, false);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[2] = call_guest(rt, ctx, apply, {self}, {std::bit_cast<float>(value)}).v0;
}

// A property read into the bits (mask << shift) of the word at `offset`.
void read_property_bits(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, bool byte_value,
                        std::uint32_t offset, unsigned shift, std::uint32_t mask) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = read_property(rt, ctx, vtable, byte_value);
    const std::uint32_t flags = word(rt, self + offset);
    rt.memory().store32(self + offset, (flags & ~(mask << shift)) | ((value & mask) << shift));
}

} // namespace

} // namespace gt::game


// --- batch 45 ---

namespace gt::game {
namespace {

// out = a bool value (func_08A97A6C) comparing this +0x14 (mine) with what *holder's virtual +0x54 returns
// (other): other < mine for 'l', mine < other for 'g', equal for '='.
void float_compare_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, char mode) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    const float mine = float_at(rt, self + 0x14u);
    GuestFrame frame(ctx, 0x30u);
    null_check(rt, ctx, object, 0x08CB195Cu);
    const float other = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}, {}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)call_guest(rt, ctx, 0x08A97A6Cu, {frame.at(0u), flag ? 1u : 0u});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Copies a float[4] into the 44-byte transform at +0xD0 (created by func_08968FE4 when missing) at
// `offset`, then sets `flag` in its +0x28.
void set_transform_part(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset, std::uint32_t flag) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    std::uint32_t transform = word(rt, self + 0xD0u);
    if (transform == 0u) {
        GuestFrame frame(ctx, 0x10u);
        transform = call_guest(rt, ctx, 0x08968FE4u, {self});
        rt.memory().store32(self + 0xD0u, transform);
    }
    const std::uint32_t at = transform + offset;
    if (at != source) {
        const std::uint32_t w = word(rt, source + 0xCu), x = word(rt, source), y = word(rt, source + 0x4u), z = word(rt, source + 0x8u);
        rt.memory().store32(at + 0xCu, w);
        rt.memory().store32(at + 0x0u, x);
        rt.memory().store32(at + 0x4u, y);
        rt.memory().store32(at + 0x8u, z);
        transform = word(rt, self + 0xD0u);
    }
    ctx.gpr[2] = word(rt, transform + 0x28u) | flag;
    rt.memory().store32(transform + 0x28u, ctx.gpr[2]);
}

// `apply(o, flag)` for obj and each object after it (func_08965CE0), under the mutex at `lock`.
void apply_to_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lock, std::uint32_t apply) {
    std::uint32_t object = ctx.gpr[4];
    const std::uint32_t flag = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kLock, {lock});
        for (; object != 0u; object = call_guest(rt, ctx, 0x08965CE0u, {object})) (void)call_guest(rt, ctx, apply, {object, flag});
    }
    tail_call(ctx, kUnlock, {lock});
}

// The first ancestor (`up(x)`, repeatedly) without bit 12 of +0xE0; 0 when there is none.
void first_ancestor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t up) {
    GuestFrame frame(ctx, 0x10u);
    std::uint32_t object = call_guest(rt, ctx, up, {ctx.gpr[4]});
    while (object != 0u && (word(rt, object + 0xE0u) & 0x1000u) != 0u) object = call_guest(rt, ctx, up, {object});
    ctx.gpr[2] = object;
}

// out = an int value func_08A85B1C builds from `read(object)` for the object `make(&t)` gives (`message`
// when it is missing).
void int_value_from(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t make, std::uint32_t message,
                    std::uint32_t offset) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, make, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    null_check(rt, ctx, object, message);
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(4u), word(rt, object + offset)});
    if (out != frame.at(4u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(4u))});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Copies 60 bytes (three 16-byte blocks and 12 more) from `source` to `dest`.
void copy60(psprecomp::Runtime &rt, std::uint32_t dest, std::uint32_t source) {
    for (std::uint32_t i = 0; i < 60u; i += 4u) rt.memory().store32(dest + i, word(rt, source + i));
}

// out = an int value of this +0x14 divided by what the held object's virtual +0x3C returns (asked twice):
// the quotient, or the remainder — MIPS division, so a zero divisor gives -1 / 1 and leaves the dividend
// as the remainder, and INT_MIN / -1 stays INT_MIN.
void int_value_div(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool remainder) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t object = word(rt, holder);
    null_check(rt, ctx, object, 0x08CB181Cu);
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    object = word(rt, holder);
    const auto mine = static_cast<std::int32_t>(word(rt, self + 0x14u));
    null_check(rt, ctx, object, 0x08CB181Cu);
    const auto other = static_cast<std::int32_t>(gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object}));
    std::uint32_t quotient, rest;
    if (other == 0) {
        quotient = mine >= 0 ? 0xFFFFFFFFu : 1u;
        rest = static_cast<std::uint32_t>(mine);
    } else if (mine == -2147483647 - 1 && other == -1) {
        quotient = 0x80000000u;
        rest = 0u;
    } else {
        quotient = static_cast<std::uint32_t>(mine / other);
        rest = static_cast<std::uint32_t>(mine % other);
    }
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(0u), remainder ? rest : quotient});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// out = func_08A76AAC of the member at `offset` of the object `make(&t)` gives (`message` when missing).
void holder_from_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t make, std::uint32_t message,
                        std::uint32_t offset) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, make, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    null_check(rt, ctx, object, message);
    rt.memory().store32(frame.at(4u), word(rt, object + offset));
    (void)call_guest(rt, ctx, 0x08A76AACu, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(8u))});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(8u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// `wrap(this, &object)` for a new `size`-byte object (aligned to 4) built by `construct(object, a, b, c, d)`.
void wrap_new4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
               std::uint32_t wrap) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5], b = ctx.gpr[6], c = ctx.gpr[7], d = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object, a, b, c, d});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, wrap, {self, frame.at(0u)});
}

} // namespace

// func_08B10204(out, x, flag) -> out: the 60-byte result func_08B100D0(&r, x, {0, 0}, flag) builds.
void func_08B10204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    rt.memory().store32(frame.at(0u), 0u);
    rt.memory().store32(frame.at(4u), 0u);
    (void)call_guest(rt, ctx, 0x08B100D0u, {frame.at(16u), ctx.gpr[5], frame.at(0u), ctx.gpr[6] & 0xFFu});
    copy60(rt, out, frame.at(16u));
    ctx.gpr[2] = out;
}

// func_08AE34A8(voice): frees a voice — deferred (+0x55 = 1) while the system at 0x08D40930 is busy (+0x44);
// otherwise its handles (+0x1C, +0x1A, +0x18) are released (func_08ADA528, func_08AE6B34, func_08ADC230),
// +0xC cleared, and the node moved from its list to the free list at 0x08D4095C.
void func_08AE34A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t voice = ctx.gpr[4];
    constexpr std::uint32_t kSystem = 0x08D40930u;
    if (word(rt, kSystem + 68u) != 0u) {
        rt.memory().store8(voice + 85u, 1u);
        return;
    }
    auto handle = [&](std::uint32_t at) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(rt.memory().load16(voice + at)))); };
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int32_t>(handle(28u)) >= 0) (void)call_guest(rt, ctx, 0x08ADA528u, {handle(28u)});
        if (static_cast<std::int32_t>(handle(26u)) >= 0) (void)call_guest(rt, ctx, 0x08AE6B34u, {handle(26u)});
        if (static_cast<std::int32_t>(handle(24u)) >= 0) (void)call_guest(rt, ctx, 0x08ADC230u, {handle(24u)});
    }
    const std::uint32_t next = word(rt, voice);
    rt.memory().store32(voice + 12u, 0u);
    if (next != voice) {
        rt.memory().store32(next + 4u, word(rt, voice + 4u));
        const std::uint32_t previous = word(rt, voice + 4u);
        rt.memory().store32(voice + 4u, voice);
        rt.memory().store32(previous, next);
        rt.memory().store32(voice, voice);
    }
    const std::uint32_t head = kSystem + 44u;
    const std::uint32_t first = word(rt, head);
    rt.memory().store32(voice + 4u, head);
    rt.memory().store32(first + 4u, voice);
    const std::uint32_t back = word(rt, voice + 4u);
    rt.memory().store32(voice, first);
    rt.memory().store32(back, voice);
}

// func_08B0EC60(out, x) -> out: under a guard (func_08B0E0CC / func_08B0DDF0) the request func_08B0EA48
// finds for x is marked done (+0x7C = 4, func_08B0DE3C), its 60-byte result (+0xA8) copied to out and the
// request released (func_08B0EA58); func_08B0CE58 first.
void func_08B0EC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x110u);
    (void)call_guest(rt, ctx, 0x08B0CE58u, {out, x});
    (void)call_guest(rt, ctx, 0x08B0E0CCu, {frame.at(0u)});
    if (const std::uint32_t request = call_guest(rt, ctx, 0x08B0EA48u, {frame.at(0u), x}); request != 0u) {
        rt.memory().store32(request + 124u, 4u);
        (void)call_guest(rt, ctx, 0x08B0DE3Cu, {request});
        copy60(rt, out, request + 168u);
        (void)call_guest(rt, ctx, 0x08B0EA58u, {request});
    }
    (void)call_guest(rt, ctx, 0x08B0DDF0u, {frame.at(0u)});
    ctx.gpr[2] = out;
}

} // namespace gt::game

// func_08B10204 reaches kernel imports the isolated run can't replay (not comparable in all 24 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10204u, gt::game::func_08B10204, gt::ReturnKind::Word);
GT_DECOMP(0x08AE34A8u, gt::game::func_08AE34A8, gt::ReturnKind::Void);
// func_08B0EC60 reaches kernel imports the isolated run can't replay (not comparable in all 21 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0EC60u, gt::game::func_08B0EC60, gt::ReturnKind::Word);

// --- batch 46 ---

namespace gt::game {
namespace {

// Reads a float[4] property (descriptor vtable 0x08CCDA20) into a zeroed local, then `apply(this, &v)`.
void read_vec4_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t visitor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t value = frame.at(4u), descriptor = frame.at(20u);
    rt.memory().store32(descriptor + 0x4u, kEmptyString);
    rt.memory().store32(descriptor + 0x8u, 0xFFFFFFFFu);
    rt.memory().store32(descriptor, 0x08CCDA20u);
    for (std::uint32_t at = 0; at < 16u; at += 4u) rt.memory().store32(value + at, 0u);
    rt.memory().store32(descriptor + 0xCu, value);
    ctx.gpr[3] = word(rt, visitor);  // `lw v1, 0(a1); lw v0, 8(v1); jalr v0`
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, visitor) + 0x8u), {visitor, descriptor});
    rt.memory().store32(descriptor, kPropertyBase);
    release_string(rt, ctx, word(rt, descriptor + 0x4u));
    ctx.gpr[2] = call_guest(rt, ctx, apply, {self, value});
}

// The 8-byte record `key` (the 64-bit id at this + `key_at`) names in the store func_089363FC gives: false
// when func_089368DC does not know it, else func_08936584 copies it to `out`.
bool fetch_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key_at, std::uint32_t out) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t low = word(rt, self + key_at), high = word(rt, self + key_at + 4u);
    const std::uint32_t store = call_guest(rt, ctx, 0x089363FCu, {self});
    if (call_guest(rt, ctx, 0x089368DCu, {store, 0u, low, high}) == 0u) return false;
    (void)call_guest(rt, ctx, 0x08936584u, {call_guest(rt, ctx, 0x089363FCu, {self}), 0u, low, high, out});
    return true;
}

// out = {0, 0, w, h} for the size func_0896A35C reports, or with a transform (+0xD0) and a positive size its
// four factors at `offset` applied (w, h, w, h).
void scaled_size(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x0896A35Cu, {x, 0u, 0u, frame.at(0u), frame.at(4u)});
    const float w = float_at(rt, frame.at(0u)), h = float_at(rt, frame.at(4u));
    rt.memory().store32(out + 0x0u, 0u);
    rt.memory().store32(out + 0x4u, 0u);
    rt.memory().store32(out + 0x8u, std::bit_cast<std::uint32_t>(w));
    rt.memory().store32(out + 0xCu, std::bit_cast<std::uint32_t>(h));
    ctx.gpr[2] = out;
    if (word(rt, x + 0xD0u) == 0u || (!(0.0f < w) && !(0.0f < h))) return;
    auto factor = [&](std::uint32_t i) { return float_at(rt, word(rt, x + 0xD0u) + offset + 4u * i); };
    rt.memory().store32(out + 0x0u, std::bit_cast<std::uint32_t>(psp_mul(w, factor(0u))));
    rt.memory().store32(out + 0x4u, std::bit_cast<std::uint32_t>(psp_mul(factor(1u), h)));
    rt.memory().store32(out + 0x8u, std::bit_cast<std::uint32_t>(psp_mul(factor(2u), w)));
    rt.memory().store32(out + 0xCu, std::bit_cast<std::uint32_t>(psp_mul(factor(3u), h)));
}

} // namespace

// func_08AEC61C() -> the system's +0x4BC: under its lock (func_08C7AA20 / func_08C7AA08 on +0x49C), each
// voice (108-byte entries at +0x4B0, count +0x4B4) with pending parameters (mask +0x4) commits them (fields
// 1..12 of +0x4.. into +0x38..) and or-s the mask into +0x38.
void func_08AEC61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kSystem = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08C7AA20u, {word(rt, kSystem + 1180u), 1u, 0u});
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(word(rt, kSystem + 1204u)); ++i) {
        const std::uint32_t voice = word(rt, kSystem + 1200u) + static_cast<std::uint32_t>(i) * 108u;
        const std::uint32_t pending = voice + 4u, committed = voice + 56u;
        const std::uint32_t mask = word(rt, pending);
        if (mask == 0u) continue;
        for (std::uint32_t bit = 1u; bit < 13u; ++bit)
            if (((static_cast<std::int32_t>(mask) >> bit) & 1) != 0) rt.memory().store32(committed + 4u * bit, word(rt, pending + 4u * bit));
        rt.memory().store32(committed, word(rt, committed) | mask);
        rt.memory().store32(pending, 0u);
    }
    const std::uint32_t result = word(rt, kSystem + 1212u);
    (void)call_guest(rt, ctx, 0x08C7AA08u, {word(rt, kSystem + 1180u), 1u});
    ctx.gpr[2] = result;
}

// func_088F927C(this, x): virtual +0x48(x) of both objects (+0x4, +0x8 of each 8-byte pair) of the four
// entries whose bit in the mask at +0x2C is clear.
void func_088F927C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    for (std::uint32_t i = 0; i < 4u; ++i) {
        if (((word(rt, self + 44u + ((i >> 5) << 2)) >> (i & 31u)) & 1u) != 0u) continue;
        for (std::uint32_t k = 0; k < 2u; ++k)
            if (const std::uint32_t object = word(rt, self + 8u * i + 4u + 4u * k); object != 0u)
                ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, object) + 0x48u), {object, x});
    }
}

// func_08AD5B80(this): constructor — base func_08AD7CC0, vtable 0x08CD6EA0, the member at +0x48
// (func_08C3E0BC), two empty id pairs (+0x54..+0x60) linked from +0x4 / +0x14, 32 cleared slots (bytes
// +0x64.., words +0x84.. = -1), scale +0x104 = 1.
void func_08AD5B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08AD7CC0u, {self});
        rt.memory().store32(self, 0x08CD6EA0u);
        (void)call_guest(rt, ctx, 0x08C3E0BCu, {self + 72u, self});
    }
    rt.memory().store8(self + 268u, 0u);
    for (std::uint32_t k = 0; k < 2u; ++k) {
        rt.memory().store32(self + 84u + 8u * k, 0xFFFFFFFFu);
        rt.memory().store32(self + 88u + 8u * k, 0xFFFFFFFFu);
        rt.memory().store32(self + 16u * k + 4u, self + 84u + 8u * k);
    }
    for (std::uint32_t j = 0; j < 32u; ++j) {
        rt.memory().store8(self + 100u + j, 0u);
        rt.memory().store32(self + 132u + 4u * j, 0xFFFFFFFFu);
    }
    rt.memory().store32(self + 260u, std::bit_cast<std::uint32_t>(1.0f));
    rt.memory().store32(self + 264u, 0u);
}

// func_08AAD7A0(table): resets the 2048 16-byte entries — two words cleared, the key +0x8 = the shared value
// at 0x08CF6FDC (kKeyCopy), the value +0xC = a fresh func_08A5D414(kLookupTable).
void func_08AAD7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t table = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    for (std::uint32_t i = 0; i < 2048u; ++i) {
        const std::uint32_t entry = table + 16u * i;
        rt.memory().store32(entry, 0u);
        rt.memory().store32(entry + 4u, 0u);
        (void)call_guest(rt, ctx, kKeyCopy, {entry + 8u, 0x08CF6FDCu});
        (void)call_guest(rt, ctx, 0x08A5D414u, {frame.at(0u), kLookupTable});
        if (entry + 12u != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {entry + 12u, word(rt, frame.at(0u))});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    }
}

} // namespace gt::game

// func_08AEC61C reaches kernel imports the isolated run can't replay (not comparable in all 55 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AEC61Cu, gt::game::func_08AEC61C, gt::ReturnKind::Word);
GT_DECOMP(0x088F927Cu, gt::game::func_088F927C, gt::ReturnKind::Void);
GT_DECOMP(0x08AD5B80u, gt::game::func_08AD5B80, gt::ReturnKind::Void);
GT_DECOMP(0x08AAD7A0u, gt::game::func_08AAD7A0, gt::ReturnKind::Void);

// --- batch 47 ---

namespace gt::game {
namespace {

// func_08889D90 and its twins: the binding of this's +0x0 object's member at `member` to the target's
// virtual +0x74 index (func_08BAA3A8, its result into out +0x25), then the transform func_08BAA444 builds
// with the 8-byte constant at `constant` handed to func_08BAA778.
void bind_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t member, std::uint32_t constant) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t target = ctx.gpr[6];
    GuestFrame frame(ctx, 0x80u);
    const std::uint32_t object = word(rt, self) + member;
    const std::uint32_t index = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, target) + 0x74u), {target});
    rt.memory().store8(out + 37u, static_cast<std::uint8_t>(call_guest(rt, ctx, 0x08BAA3A8u, {object, index})));
    const std::uint32_t base = word(rt, self);
    rt.memory().store32(frame.at(20u), 0u);
    rt.memory().store32(frame.at(16u), word(rt, base));
    rt.memory().store32(frame.at(0u), word(rt, constant));
    rt.memory().store32(frame.at(12u), word(rt, base + 4u));
    rt.memory().store32(frame.at(4u), word(rt, constant + 4u));
    rt.memory().store32(frame.at(8u), 0u);
    (void)call_guest(rt, ctx, 0x08BAA444u, {frame.at(64u), out, target, frame.at(0u)});
    for (std::uint32_t i = 0; i < 16u; i += 4u) rt.memory().store32(frame.at(24u + i), word(rt, frame.at(64u + i)));
    ctx.gpr[2] = call_guest(rt, ctx, 0x08BAA778u, {frame.at(80u), frame.at(16u), frame.at(8u), frame.at(24u)});
}

// A colour property (descriptor vtable 0x08CCE190: a float[4] defaulting to 1 and a word to -1) read into the
// colour at this + `offset` (kVec4Assign, then +0x10).
void read_color_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t visitor = ctx.gpr[5];
    const std::uint32_t colour = self + offset;
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t value = frame.at(32u), descriptor = frame.at(4u);
    const std::uint32_t one = std::bit_cast<std::uint32_t>(1.0f);
    rt.memory().store32(descriptor + 0x4u, kEmptyString);
    rt.memory().store32(value, one);
    rt.memory().store32(descriptor + 0x8u, 0xFFFFFFFFu);
    rt.memory().store32(descriptor, 0x08CCE190u);
    for (const std::uint32_t at : {12u, 8u, 4u}) rt.memory().store32(value + at, one);
    rt.memory().store32(value + 16u, 0xFFFFFFFFu);
    rt.memory().store32(descriptor + 0xCu, value);
    ctx.gpr[3] = self;  // `move v1, a0; li a2, -1; lw a3, 0(a1); lw v0, 8(a3); jalr v0`
    ctx.gpr[6] = 0xFFFFFFFFu;
    ctx.gpr[7] = word(rt, visitor);
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, visitor) + 0x8u), {visitor, descriptor});
    rt.memory().store32(descriptor, kPropertyBase);
    release_string(rt, ctx, word(rt, descriptor + 0x4u));
    if (colour == value) return;
    ctx.gpr[2] = call_guest(rt, ctx, kVec4Assign, {colour, value});
    rt.memory().store32(colour + 16u, word(rt, value + 16u));
}

// `virtual at slot`(owner, payload) for a two-word message {vtable, kind} with a flag byte, sent to the
// +0x0 object through its virtual +0x30.
void send_message(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t kind) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store8(frame.at(8u), static_cast<std::uint8_t>(ctx.gpr[5]));
    rt.memory().store32(frame.at(4u), kind);
    rt.memory().store32(frame.at(0u), vtable);
    const std::uint32_t target = word(rt, self);
    ctx.gpr[2] = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, target) + 0x30u), {target, word(rt, self + 0x4u), frame.at(0u)});
}

} // namespace

// func_088F9190(this, _, _, _, a, b): virtual +0x44(i, k, a, b) of both objects k of the four entries i whose bit
// in the mask at +0x2C is clear.
void func_088F9190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[8], b = ctx.gpr[9];
    GuestFrame frame(ctx, 0x30u);
    for (std::uint32_t i = 0; i < 4u; ++i) {
        ctx.gpr[2] = self + 44u + ((i >> 5) << 2);  // the mask word's address, left in v0 by the bit test
        if (((word(rt, ctx.gpr[2]) >> (i & 31u)) & 1u) != 0u) continue;
        for (std::uint32_t k = 0; k < 2u; ++k) {
            const std::uint32_t object = word(rt, self + 8u * i + 4u + 4u * k);
            ctx.gpr[2] = object;  // v0 holds the object (0 skips the call), then the call's result
            if (object != 0u) ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, object) + 0x44u), {object, i, k, a, b});
        }
    }
}

// func_08AC03E0(this, a, b, open) -> whether the handle +0x1C (func_08B1554C(device, a, b) when opening, else
// func_08B0C650(device, {a, b})) is valid; the device is the +0x8 object's +0x54.
void func_08AC03E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5], b = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t device = word(rt, word(rt, self + 8u) + 84u);
    if ((ctx.gpr[7] & 0xFFu) != 0u) {
        rt.memory().store32(self + 28u, call_guest(rt, ctx, 0x08B1554Cu, {device, a, b}));
    } else {
        rt.memory().store32(frame.at(0u), a);
        rt.memory().store32(frame.at(4u), b);
        rt.memory().store32(self + 28u, call_guest(rt, ctx, 0x08B0C650u, {device, frame.at(0u)}));
    }
    ctx.gpr[2] = (~word(rt, self + 28u)) >> 31;
}

// func_0893A9CC(this, const setup *s): suspension terms from the setup bytes — +0x78 = byte +0x20 / 100,
// +0x7C = byte +0x21 x 0.278 / 50, +0x80 = byte +0x22 / 100 x 50 / (27.78 - byte +0x21 x 0.278).
void func_0893A9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t setup = ctx.gpr[5];
    const float hundredth = std::bit_cast<float>(0x3C23D70Au), fifty = std::bit_cast<float>(0x42480001u);
    auto byte_at = [&](std::uint32_t at) { return static_cast<float>(static_cast<std::int32_t>(rt.memory().load8(setup + at))); };
    rt.memory().store32(self + 120u, std::bit_cast<std::uint32_t>(psp_mul(byte_at(32u), hundredth)));
    const float b = psp_mul(byte_at(33u), std::bit_cast<float>(0x3E8E38E4u));
    rt.memory().store32(self + 124u, std::bit_cast<std::uint32_t>(b / fifty));
    const float rest = std::bit_cast<float>(0x41DE38E4u) - b;
    rt.memory().store32(self + 128u, std::bit_cast<std::uint32_t>(psp_mul(psp_mul(byte_at(34u), hundredth), fifty) / rest));
}

} // namespace gt::game

GT_DECOMP(0x088F9190u, gt::game::func_088F9190, gt::ReturnKind::Word);
// func_08AC03E0 reaches kernel imports the isolated run can't replay (not comparable in all 14 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC03E0u, gt::game::func_08AC03E0, gt::ReturnKind::Word);
GT_DECOMP(0x0893A9CCu, gt::game::func_0893A9CC, gt::ReturnKind::Void);

// --- batch 48 ---

namespace gt::game {
namespace {

// Reads a string property into the local string at `text` (set empty first: the visitor assigns to it)
// through the stack descriptor {0x08CCD9D8, empty name, -1, &text} at `descriptor`, whose name is released.
void visit_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t text, std::uint32_t descriptor,
                  bool vtable_in_a3 = false) {
    const std::uint32_t visitor = ctx.gpr[5];
    rt.memory().store32(descriptor + 0x8u, 0xFFFFFFFFu);
    rt.memory().store32(descriptor + 0x4u, kEmptyString);
    rt.memory().store32(text, kEmptyString);
    rt.memory().store32(descriptor, 0x08CCD9D8u);
    rt.memory().store32(descriptor + 0xCu, text);
    if (vtable_in_a3) {  // func_089A5F94, func_089BE0AC: a2 = the empty string, `lw a3, 0(a1); lw v0, 8(a3); jalr v0`
        ctx.gpr[6] = kEmptyString;
        ctx.gpr[7] = word(rt, visitor);
    } else {
        ctx.gpr[3] = kEmptyString;  // `lw a2, 0(a1); lw v0, 8(a2); jalr v0`, v1 the empty string
        ctx.gpr[6] = word(rt, visitor);
    }
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, visitor) + 0x8u), {visitor, descriptor});
    rt.memory().store32(descriptor, kPropertyBase);
    release_string(rt, ctx, word(rt, descriptor + 0x4u));
}

// A string property (visit_string) handed to `apply(this, &string)`, then released.
void read_string_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply, bool vtable_in_a3 = false) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(4u), frame.at(8u), vtable_in_a3);
    ctx.gpr[2] = call_guest(rt, ctx, apply, {self, frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(4u)));
}

// out = a bool value comparing this's string (+0x14) with the one the held object's virtual +0xC gives — by
// memcmp (func_08B36170) over the shorter length, then by length: 'l' (mine < other), '=' or '!'.
void string_compare_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, char mode) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[7]);
    GuestFrame frame(ctx, 0x40u);
    null_check(rt, ctx, object, 0x08CB06B8u);
    (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    const std::uint32_t other = word(rt, frame.at(4u));
    const std::uint32_t mine = word(rt, self + 20u);
    // the not-equal variant compares the other way round; equality does not care
    const std::uint32_t first = mode == '!' ? other : mine, second = mode == '!' ? mine : other;
    const std::uint32_t first_length = word(rt, first - 12u), second_length = word(rt, second - 12u);
    rt.memory().store32(frame.at(12u), first_length);
    rt.memory().store32(frame.at(16u), second_length);
    std::uint32_t order = first_length - second_length;
    const std::uint32_t shorter = second_length < first_length ? second_length : first_length;
    if (const std::uint32_t compared = call_guest(rt, ctx, 0x08B36170u, {first, second, shorter}); compared != 0u) order = compared;
    const std::uint32_t flag = mode == 'l' ? order >> 31 : mode == '=' ? (order == 0u ? 1u : 0u) : (order != 0u ? 1u : 0u);
    (void)call_guest(rt, ctx, 0x08A97A6Cu, {frame.at(8u), flag});
    if (out != frame.at(8u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(8u))});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(8u)});
    release_string(rt, ctx, word(rt, frame.at(4u)));
}

// out = func_08A76AB4 of a new `size`-byte object built by `construct(object, args...)`.
void holder_new(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct,
                std::initializer_list<std::uint32_t> args, std::uint32_t frame_size = 0x30u) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, frame_size);
    const std::uint32_t object = call_guest(rt, ctx, kAllocateAligned4, {size, 4u});
    psprecomp::AllegrexContext call = ctx;
    unsigned reg = 5u;
    for (const std::uint32_t value : args) call.gpr[reg++] = value;
    (void)call_guest(rt, call, construct, {object});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A76AB4u, {out, frame.at(0u)});
}

// The deleting destructor of a node owning a pair (+0x14 / +0x18, deleted with the owner's virtual +0x0):
// vtable `vtable`, base func_08A780B0, 28 bytes.
void delete_pair_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        if (const std::uint32_t owner = word(rt, self + 24u); owner != 0u) {
            (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, owner)), {owner, word(rt, self + 20u)});
            rt.memory().store32(self + 24u, 0u);
            rt.memory().store32(self + 20u, 0u);
        }
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, kFreeAligned, {self, 28u, 4u});
}

// The destructor of func_08A08C20's panel: its member +0x10C (func_089F9B74), the vectors +0x100
// (func_08C12060, freed whole), +0xF4 and +0xE8 (func_08BEEA84, storage freed), base func_0896BC0C; 432 bytes
// freed for `deleting`.
void destroy_panel(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool deleting) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, 0x08CBC288u);
    rt.memory().store32(self + 56u, 0x08CBC4C0u);
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x089F9B74u, {self + 268u});
    (void)call_guest(rt, ctx, 0x08C12060u, {word(rt, self + 256u), word(rt, self + 260u), frame.at(2u)});
    if (const std::uint32_t data = word(rt, self + 256u); data != 0u) (void)call_guest(rt, ctx, 0x08B35254u, {data});
    for (const auto [vector, scratch] : {std::pair{244u, 1u}, std::pair{232u, 0u}}) {
        (void)call_guest(rt, ctx, 0x08BEEA84u, {word(rt, self + vector), word(rt, self + vector + 4u), frame.at(scratch)});
        if (const std::uint32_t data = word(rt, self + vector); data != 0u)
            (void)call_guest(rt, ctx, kFreeAligned, {data, static_cast<std::uint32_t>((static_cast<std::int32_t>(word(rt, self + vector + 8u) - data) >> 2) << 2), 4u});
    }
    ctx.gpr[2] = call_guest(rt, ctx, 0x0896BC0Cu, {self});
    if (deleting) ctx.gpr[2] = call_guest(rt, ctx, kFreeAligned, {self, 432u, 4u});
}

// A big-endian word read as native.
std::uint32_t swap_bytes(std::uint32_t value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

// Copies bits 0..count-1 of source's word at `offset` into this's, one at a time (the source re-read for
// each).
void copy_flag_bits(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t source, std::uint32_t offset, unsigned count,
                    std::uint32_t flags) {
    for (unsigned bit = 0; bit < count; ++bit) {
        flags = (flags & ~(1u << bit)) | (((word(rt, source + offset) >> bit) & 1u) << bit);
        rt.memory().store32(self + offset, flags);
    }
}

} // namespace

// String properties (read_string_then) handed on: func_089BE0AC (this's virtual +0x108), func_089D80D8
// (func_089D7580), func_08A10D9C (func_08A0F938), func_08A10CA8 (func_08A0F800), func_089D81CC
// (func_089D7530), func_089E46C0 (func_089E008C), func_08A0AB1C (func_08A07468).
void func_089BE0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    read_string_then(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x108u), true);
}
void func_089D80D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089D7580u); }
void func_08A10D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x08A0F938u); }
void func_08A10CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x08A0F800u); }
void func_089D81CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089D7530u); }
void func_089E46C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089E008Cu); }
void func_08A0AB1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x08A07468u); }

// func_089859B8: a string property into the name +0x30, flag +0xC4 set.
void func_089859B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t text = frame.at(4u);
    visit_string(rt, ctx, text, frame.at(8u));
    (void)call_guest(rt, ctx, 0x08B855E0u, {self + 48u, text});
    rt.memory().store8(self + 196u, 1u);
    release_string(rt, ctx, word(rt, text));
}

// func_08A013D8(this, source): copy — base func_0896E9F4, then from a non-null source the flag bits 0..3
// (+0x110), the name +0x104, and its children re-added (func_089B8C6C on +0xE8, as func_08969244's wrapper
// of each child's func_08A77444 value; next func_08968E68).
void func_08A013D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x0896E9F4u, {self, source});
    if (source == 0u) return;
    rt.memory().store32(self + 272u, (word(rt, self + 272u) & ~1u) | (word(rt, source + 272u) & 1u));
    (void)call_guest(rt, ctx, 0x08B855E0u, {self + 260u, source + 260u});
    std::uint32_t flags = word(rt, self + 272u);
    for (unsigned bit = 1u; bit < 4u; ++bit) {
        flags = (flags & ~(1u << bit)) | (((word(rt, source + 272u) >> bit) & 1u) << bit);
        rt.memory().store32(self + 272u, flags);
    }
    ctx.gpr[2] = call_guest(rt, ctx, 0x089B8BA0u, {self + 232u});
    const std::uint32_t count = word(rt, self + 244u);
    for (std::uint32_t child = word(rt, source + 244u); child != 0u; child = ctx.gpr[2] = call_guest(rt, ctx, 0x08968E68u, {child})) {
        (void)call_guest(rt, ctx, 0x08A77444u, {frame.at(0u), child});
        (void)call_guest(rt, ctx, 0x08969244u, {frame.at(4u), frame.at(0u)});
        (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
        (void)call_guest(rt, ctx, 0x089B8C6Cu, {self + 232u, word(rt, frame.at(4u)), count});
        (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    }
}

void func_08A08B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_panel(rt, ctx, false); }

// func_08A56CD8(this, holder, x): this's method +0x88 of the held object's virtual +0x4C when the +0x14 object's
// virtual +0x160 holds; else this's virtual +0xA0(holder, x) when its virtual +0x164 does.
void func_08A56CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5], x = ctx.gpr[6];
    std::uint32_t target, first;
    {
        GuestFrame frame(ctx, 0x20u);
        std::uint32_t object = word(rt, self + 20u);
        const HeldValues held(ctx, {object, self, holder, x});
        null_check(rt, ctx, object, 0x08CAF798u);
        if (gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x160u), {object}) != 0u) {
            const std::uint32_t source = word(rt, holder);
            target = word(rt, word(rt, self) + 136u);
            ctx.gpr[16] = source;
            ctx.gpr[18] = target;
            null_check(rt, ctx, source, 0x08CAF778u);
            first = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, source) + 0x4Cu), {source});
        } else {
            object = word(rt, self + 20u);
            ctx.gpr[16] = object;
            null_check(rt, ctx, object, 0x08CAF798u);
            ctx.gpr[2] = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x164u), {object});
            if (ctx.gpr[2] == 0u) return;
            target = word(rt, word(rt, self) + 160u);
            first = holder;
        }
    }
    tail_call(ctx, target, {self, first, x});
}

// New holders (holder_new): func_08A5FA8C (24 bytes, func_08A5F3F8(x)), func_08A57B54 (32, func_08A57714(a, b,
// c)), func_08848DB8 (28, func_08848D00(x)).
void func_08A5FA8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_new(rt, ctx, 24u, 0x08A5F3F8u, {ctx.gpr[5]}, 0x20u); }
void func_08A57B54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    holder_new(rt, ctx, 32u, 0x08A57714u, {ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}
void func_08848DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_new(rt, ctx, 28u, 0x08848D00u, {ctx.gpr[5]}, 0x20u); }

// func_0891AA34(this): resets a camera — near 3, far 25, the smoothing 0.08, the vectors and the three
// filters (func_08926384 on +0x2C, +0x58, +0x84) cleared, the rotation +0xD4 identity-like, +0x28 = 1.
void func_0891AA34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self + 20u, std::bit_cast<std::uint32_t>(3.0f));
    rt.memory().store32(self + 24u, std::bit_cast<std::uint32_t>(25.0f));
    rt.memory().store32(self + 192u, 0x3DA3D70Au);
    for (const std::uint32_t at : {12u, 16u, 28u, 32u, 36u, 196u}) rt.memory().store32(self + at, 0u);
    rt.memory().store8(self + 41u, 0u);
    for (const std::uint32_t at : {208u, 200u, 204u, 212u, 216u, 220u}) rt.memory().store32(self + at, 0u);
    rt.memory().store32(self + 224u, std::bit_cast<std::uint32_t>(1.0f));
    for (const std::uint32_t at : {228u, 236u, 232u}) rt.memory().store32(self + at, 0u);
    {
        GuestFrame frame(ctx, 0x20u);
        for (const std::uint32_t at : {44u, 88u, 132u}) (void)call_guest(rt, ctx, 0x08926384u, {self + at}, {0.0f});
    }
    for (const std::uint32_t at : {176u, 188u, 180u, 184u}) rt.memory().store32(self + at, 0u);
    rt.memory().store8(self + 40u, 1u);
}

} // namespace gt::game

GT_DECOMP(0x089BE0ACu, gt::game::func_089BE0AC, gt::ReturnKind::Void);
GT_DECOMP(0x089D80D8u, gt::game::func_089D80D8, gt::ReturnKind::Void);
GT_DECOMP(0x08A10D9Cu, gt::game::func_08A10D9C, gt::ReturnKind::Void);
GT_DECOMP(0x08A10CA8u, gt::game::func_08A10CA8, gt::ReturnKind::Void);
GT_DECOMP(0x089D81CCu, gt::game::func_089D81CC, gt::ReturnKind::Void);
GT_DECOMP(0x089E46C0u, gt::game::func_089E46C0, gt::ReturnKind::Void);
GT_DECOMP(0x08A0AB1Cu, gt::game::func_08A0AB1C, gt::ReturnKind::Void);
GT_DECOMP(0x089859B8u, gt::game::func_089859B8, gt::ReturnKind::Void);
GT_DECOMP(0x08A013D8u, gt::game::func_08A013D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A08B2Cu, gt::game::func_08A08B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A56CD8u, gt::game::func_08A56CD8, gt::ReturnKind::Void);
GT_DECOMP(0x08A5FA8Cu, gt::game::func_08A5FA8C, gt::ReturnKind::Void);
GT_DECOMP(0x08A57B54u, gt::game::func_08A57B54, gt::ReturnKind::Void);
GT_DECOMP(0x08848DB8u, gt::game::func_08848DB8, gt::ReturnKind::Void);
GT_DECOMP(0x0891AA34u, gt::game::func_0891AA34, gt::ReturnKind::Void);

// --- batch 49 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kNullValue = 0x08CF6ED8u;       // the shared null value smart pointers reset to

std::uint8_t byte_of(std::uint32_t value) { return static_cast<std::uint8_t>(value); }
std::uint16_t half_of(std::uint32_t value) { return static_cast<std::uint16_t>(value); }
std::int32_t signed_half(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::int16_t>(rt.memory().load16(address));
}
void store_float(psprecomp::Runtime &rt, std::uint32_t address, float value) {
    rt.memory().store32(address, std::bit_cast<std::uint32_t>(value));
}

// A colour channel in 0..1 scaled to a byte: * 255, converted as an unsigned word (trunc.w.s, offset by
// 2^31 above it), 255 when it does not fit.
std::uint32_t channel_byte(float value) {
    const float scaled = psp_mul(value, 255.0f);
    auto converted = static_cast<std::uint32_t>(trunc_word(scaled));
    if (2147483648.0f <= scaled) converted = static_cast<std::uint32_t>(trunc_word(scaled - 2147483648.0f)) | 0x80000000u;
    return converted < 256u ? converted : 255u;
}

// Reads a string property (visit_string) and hands &string to `apply(member, &string)`, member = this's
// +0x1E0 (null-checked); the string is released afterwards.
void read_string_into_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(4u), frame.at(8u));
    const std::uint32_t member = word(rt, self + 480u);
    null_check(rt, ctx, member, 0x08CA39B4u);
    (void)call_guest(rt, ctx, apply, {member, frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(4u)));
}

// One destructor of a panel class (vtables 0x08CBC4E0 / 0x08CBC71C): its locals +0x20C..+0x220
// (func_08A5B9EC), its strings +0x1AC, +0x1A8, +0x1A4, base func_08A08B2C; 560 bytes freed for `deleting`.
void destroy_panel_e24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool deleting) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, 0x08CBC4E0u);
    rt.memory().store32(self + 56u, 0x08CBC71Cu);
    GuestFrame frame(ctx, 0x20u);
    for (const std::uint32_t member : {544u, 540u, 536u, 532u, 528u, 524u}) (void)call_guest(rt, ctx, kReleaseLocal, {self + member});
    for (const std::uint32_t member : {428u, 424u, 420u}) release_string(rt, ctx, word(rt, self + member));
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A08B2Cu, {self});
    if (deleting) ctx.gpr[2] = call_guest(rt, ctx, kFreeAligned, {self, 560u, 4u});
}

// Resets each smart pointer at this + offset to the shared null value through a temporary
// (func_08A76AAC, then the assignment and func_08A5B9EC) — the temporaries from the top of the frame down.
void reset_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self,
                   std::initializer_list<std::uint32_t> offsets, std::uint32_t frame_size = 0x40u) {
    GuestFrame frame(ctx, frame_size);
    std::uint32_t slot = static_cast<std::uint32_t>(offsets.size() - 1u) * 4u;
    for (const std::uint32_t offset : offsets) {
        const std::uint32_t temporary = frame.at(slot);
        (void)call_guest(rt, ctx, 0x08A76AACu, {temporary, kNullValue});
        if (self + offset != temporary) (void)call_guest(rt, ctx, kAssignSmart, {self + offset, word(rt, temporary)});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {temporary});
        slot -= 4u;
    }
}

// A diagnostic of the allocator func_08AD84B4 (func_08AD83B8 with its file name), when bit 0 of 0x08CDFB3C
// enables them.
void allocator_log(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t line, std::uint32_t message,
                   std::uint32_t value) {
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        (void)call_guest(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9085Cu, line, message, value});
}

// The colour bytes func_089324EC makes of three bytes of a local record, at `first`, first + 2, first + 1.
std::uint32_t colour_from(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t first) {
    return call_guest(rt, ctx, 0x089324ECu,
                      {self, rt.memory().load8(first), rt.memory().load8(first + 2u), rt.memory().load8(first + 1u)});
}

} // namespace

// func_0898CF64(this, visitor): a string property handed to func_089CBFDC (read_string_into_member).
void func_0898CF64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_into_member(rt, ctx, 0x089CBFDCu); }

// func_0898D21C(this, visitor): a string property handed to func_089CC2C4.
void func_0898D21C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_into_member(rt, ctx, 0x089CC2C4u); }

// func_0898D070(this, visitor): a string property handed to func_089CBFD4.
void func_0898D070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_into_member(rt, ctx, 0x089CBFD4u); }

// func_089A5F94(this, visitor): a string property looked up (func_08B20A54) in a table built from
// 0x08C8C55C (func_08B20920); the result goes to +0x120.
void func_089A5F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(4u), frame.at(16u), true);
    (void)call_guest(rt, ctx, 0x08B20920u, {frame.at(8u), 0x08C8C55Cu});
    const std::uint32_t found = call_guest(rt, ctx, 0x08B20A54u, {frame.at(8u), word(rt, frame.at(4u)), 0u});
    rt.memory().store32(self + 288u, found);
    release_string(rt, ctx, word(rt, frame.at(4u)));
}

// func_089E2430(this): destroy_panel_e24.
void func_089E2430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_panel_e24(rt, ctx, false); }

// func_08A105B8(this): clears bits 18-19 of +0x60, releases +0x74 (func_08A5B930) and resets the smart
// pointers +0x64..+0x70.
void func_08A105B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self + 96u, word(rt, self + 96u) & ~0x000C0000u);
    if (const std::uint32_t object = word(rt, self + 116u); object != 0u) {
        GuestFrame frame(ctx, 0x30u);
        (void)call_guest(rt, ctx, 0x08A5B930u, {object});
    }
    rt.memory().store32(self + 116u, 0u);
    reset_members(rt, ctx, self, {100u, 104u, 108u, 112u}, 0x30u);
}

} // namespace gt::game

GT_DECOMP(0x0898CF64u, gt::game::func_0898CF64, gt::ReturnKind::Void);
GT_DECOMP(0x0898D21Cu, gt::game::func_0898D21C, gt::ReturnKind::Void);
GT_DECOMP(0x0898D070u, gt::game::func_0898D070, gt::ReturnKind::Void);
GT_DECOMP(0x089A5F94u, gt::game::func_089A5F94, gt::ReturnKind::Void);
GT_DECOMP(0x089E2430u, gt::game::func_089E2430, gt::ReturnKind::Void);
GT_DECOMP(0x08A105B8u, gt::game::func_08A105B8, gt::ReturnKind::Word);

namespace gt::game {
namespace {

constexpr std::uint32_t kRegistryLock = 0x08CFF450u;  // the mutex func_08A7D5FC / func_08A7DE18 take
constexpr std::uint32_t kRegistry = 0x08CF705Cu;      // the registry they update (func_08AAD8BC, ...)

// The constructor tail of func_089BCCDC / func_08A02C2C: after `base(this)`, every name of the list
// `first(0)` gives (next at +0xC) is copied (func_08B85EB8 / func_08B88F44) and inserted with its node
// (func_08BE9D90).
void register_names(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t first) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    (void)call_guest(rt, ctx, base, {self});
    for (std::uint32_t node = call_guest(rt, ctx, first, {0u}); node != 0u; node = word(rt, node + 12u)) {
        (void)call_guest(rt, ctx, 0x08B85EB8u, {frame.at(4u), word(rt, node), frame.at(2u)});
        (void)call_guest(rt, ctx, 0x08B88F44u, {frame.at(16u), frame.at(4u)});
        rt.memory().store32(frame.at(20u), node);
        const GuestResult inserted = call_guest(rt, ctx, 0x08BE9D90u, {self, frame.at(16u)}, {});
        rt.memory().store32(frame.at(36u), inserted.v1);
        rt.memory().store32(frame.at(8u), inserted.v0);
        rt.memory().store8(frame.at(12u), rt.memory().load8(frame.at(36u)));
        rt.memory().store32(frame.at(32u), inserted.v0);
        release_string(rt, ctx, word(rt, frame.at(16u)));
        release_string(rt, ctx, word(rt, frame.at(4u)));
    }
}

// Copies the word vector at source + offset into this + offset (func_08C2AED8 into new storage of the
// same byte size, func_08A5BC20).
void copy_word_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t source,
                      std::uint32_t offset, std::uint32_t scratch) {
    const std::uint32_t to = self + offset, from = source + offset;
    const std::uint32_t bytes = (word(rt, from + 4u) - word(rt, from)) & ~3u;
    rt.memory().store32(to + 4u, 0u);
    rt.memory().store32(to, 0u);
    rt.memory().store32(to + 8u, 0u);
    const std::uint32_t storage = call_guest(rt, ctx, kAllocateAligned4, {bytes, 4u});
    rt.memory().store32(to, storage);
    rt.memory().store32(to + 4u, storage);
    rt.memory().store32(to + 8u, storage + bytes);
    rt.memory().store32(to + 4u, call_guest(rt, ctx, 0x08C2AED8u, {word(rt, from), word(rt, from + 4u), storage, scratch}));
}

} // namespace

// func_08AF7B0C(this, x): unless func_08AF6D14 takes over, the item pools (+0x1C, 32-byte entries by
// +0x16; +0x2C, 12-byte entries by +0x26) are swept with the functors 0x08AF72A4 / 0x08AF7398
// (func_08C3FF20 / func_08C3FFD4), each 152-byte part (+0x18, count +0x14) gets func_08AF6D2C(x), then
// func_08AF7030(this, -1) and the tag 'tXS3' at +0x0.
void func_08AF7B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (call_guest(rt, ctx, 0x08AF6D14u, {self, x}) != 0u) return;
    const std::uint32_t entries = word(rt, self + 28u);
    rt.memory().store32(frame.at(16u), 0x08AF72A4u);
    rt.memory().store32(frame.at(20u), 0u);
    GuestResult swept = call_guest(rt, ctx, 0x08C3FF20u,
                                   {entries, entries + (static_cast<std::uint32_t>(rt.memory().load16(self + 22u)) << 5), frame.at(16u)}, {});
    rt.memory().store32(frame.at(24u), swept.v0);
    rt.memory().store32(frame.at(28u), swept.v1);
    rt.memory().store32(frame.at(32u), swept.v0);
    rt.memory().store32(frame.at(36u), swept.v1);
    if (const std::uint32_t small = word(rt, self + 44u); small != 0u) {
        rt.memory().store32(frame.at(4u), 0u);
        rt.memory().store32(frame.at(0u), 0x08AF7398u);
        swept = call_guest(rt, ctx, 0x08C3FFD4u, {small, small + static_cast<std::uint32_t>(rt.memory().load16(self + 38u)) * 12u, frame.at(0u)}, {});
        rt.memory().store32(frame.at(8u), swept.v0);
        rt.memory().store32(frame.at(12u), swept.v1);
        rt.memory().store32(frame.at(32u), swept.v0);
        rt.memory().store32(frame.at(36u), swept.v1);
    }
    for (std::uint32_t i = 0u; i < rt.memory().load16(self + 20u); ++i)
        (void)call_guest(rt, ctx, 0x08AF6D2Cu, {self, word(rt, self + 24u) + i * 152u, x});
    (void)call_guest(rt, ctx, 0x08AF7030u, {self, 0xFFFFFFFFu});
    rt.memory().store32(self, 0x74585333u);
}

} // namespace gt::game

GT_DECOMP(0x08AF7B0Cu, gt::game::func_08AF7B0C, gt::ReturnKind::Void);
// --- batch 50 ---

namespace gt::game {
namespace {

// Drops a reference to a shared-pointer control block (use count +0x4, weak count +0x8): on the last use
// its virtual +0x8 (dispose), then on the last weak reference its virtual +0xC (destroy).
void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t control) {
    if (control == 0u) return;
    const std::uint32_t uses = word(rt, control + 4u);
    rt.memory().store32(control + 4u, uses - 1u);
    if (uses != 1u) return;
    (void)call_guest(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const std::uint32_t weak = word(rt, control + 8u);
    rt.memory().store32(control + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)call_guest(rt, ctx, word(rt, word(rt, control) + 12u), {control});
}

// As release_shared, leaving v0 as the original's inline code does: 1 after each count decrement, the dispose and destroy
// calls' results after those; a null control block changes nothing.
void release_shared_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t control) {
    if (control == 0u) return;
    const std::uint32_t uses = word(rt, control + 4u);
    rt.memory().store32(control + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const std::uint32_t weak = word(rt, control + 8u);
    rt.memory().store32(control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    ctx.gpr[2] = call_guest(rt, ctx, word(rt, word(rt, control) + 12u), {control});
}

// For each of this's items (count: virtual `count`, item i as a shared pointer: virtual `get`) the filter
// accepts (its virtual +0x1C(i) gives a value), the item's virtual `apply`(x, value); then the item's
// reference is dropped.
void apply_to_items(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t count, std::uint32_t get,
                    std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    const std::uint32_t filter = ctx.gpr[6];
    if (filter == 0u) return;
    GuestFrame frame(ctx, 0x30u);
    const auto n = static_cast<std::int32_t>(call_guest(rt, ctx, word(rt, word(rt, self) + count), {self, x, filter}));
    for (std::int32_t i = 0; i < n; ++i) {
        const auto index = static_cast<std::uint32_t>(i);
        (void)call_guest(rt, ctx, word(rt, word(rt, self) + get), {frame.at(0u), self, index});
        if (word(rt, frame.at(0u)) != 0u) {
            if (const std::uint32_t value = call_guest(rt, ctx, word(rt, word(rt, filter) + 28u), {filter, index}); value != 0u) {
                const std::uint32_t item = word(rt, frame.at(0u));
                (void)call_guest(rt, ctx, word(rt, word(rt, item) + apply), {item, x, value});
            }
        }
        release_shared(rt, ctx, word(rt, frame.at(4u)));
    }
}

// The queue (24 bytes from +0x80) of a sound bank picked by `index`: chunks of 128 bytes holding 8-byte
// shared pointers, the write chunk at +0x14 and cursor +0x18, the count +0x1C.
std::uint32_t sound_queue(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t index) { return self + 128u + index * 24u; }

// Attaches a new 52-byte component (func_08A90FE4 of source's +0x28) as the holder at this + `member`, lets it
// read the source (func_08A9109C), names it with the string at `name` (func_08B855E0 on its record's +0x2C)
// and gives the record this's +0x4 >> 8 at +0x30.
void attach_component(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t member, std::uint32_t name_holder,
                      bool own_name) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t kind = word(rt, source + 40u);
    const std::uint32_t component = call_guest(rt, ctx, kAllocateAligned4, {52u, 4u});
    (void)call_guest(rt, ctx, 0x08A90FE4u, {component, kind});
    rt.memory().store32(frame.at(0u), component);
    (void)call_guest(rt, ctx, 0x08A76AB4u, {frame.at(4u), frame.at(0u)});
    if (self + member != frame.at(4u)) (void)call_guest(rt, ctx, kAssignSmart, {self + member, word(rt, frame.at(4u))});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    std::uint32_t held = word(rt, self + member);
    null_check(rt, ctx, held, 0x08CB02F0u);
    (void)call_guest(rt, ctx, 0x08A9109Cu, {held, source});
    held = word(rt, self + member);
    null_check(rt, ctx, held, 0x08CB02F0u);
    const std::uint32_t name = own_name ? word(rt, self + 8u) + 4u : word(rt, name_holder) + 4u;
    std::uint32_t record = word(rt, held + 48u);
    null_check(rt, ctx, record, 0x08CB02A4u);
    (void)call_guest(rt, ctx, 0x08B855E0u, {record + 44u, name});
    held = word(rt, self + member);
    null_check(rt, ctx, held, 0x08CB02F0u);
    const std::uint32_t flags = word(rt, self + 4u);
    record = word(rt, held + 48u);
    null_check(rt, ctx, record, 0x08CB02A4u);
    rt.memory().store32(record + 48u, flags >> 8);
}

// Resizes the 8-byte-element vector at `vector` to n (func_08BF1080 erases the tail, func_08BF1768 appends
// copies of the frame's scratch element).
void resize_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vector, std::uint32_t n) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t begin = word(rt, vector), end = word(rt, vector + 4u);
    const auto size = static_cast<std::uint32_t>(static_cast<std::int32_t>(end - begin) >> 3);
    if (n < size) ctx.gpr[2] = call_guest(rt, ctx, 0x08BF1080u, {vector, begin + n * 8u, end, frame.at(0u)});
    else ctx.gpr[2] = call_guest(rt, ctx, 0x08BF1768u, {vector, end, n - size, frame.at(0u)});
}

// The steps of a settings object (func_089AA658 of this): `apply(settings, this)` once func_089A717C — and,
// when `ready`, func_089A7120 — allow it.
void settings_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool ready, std::uint32_t apply, bool clear_flag) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x089AA658u, {frame.at(0u), self});
    const auto settings = [&] {
        const std::uint32_t object = word(rt, frame.at(0u));
        null_check(rt, ctx, object, 0x08CA50ACu);
        return object;
    };
    bool allowed = call_guest(rt, ctx, 0x089A717Cu, {settings()}) != 0u;
    if (allowed && ready) allowed = call_guest(rt, ctx, 0x089A7120u, {settings()}) != 0u;
    if (allowed) {
        if (clear_flag) rt.memory().store8(self + 108u, 0u);
        (void)call_guest(rt, ctx, apply, {settings(), self});
    }
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// out = the value `make(local, args...)` builds, through a local holder.
void assign_made(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t out, std::uint32_t make,
                 std::uint32_t first, std::uint32_t second) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, make, {frame.at(0u), first, second});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

} // namespace

// func_0896D850(this, x): inherits the low flag bits from its owner (func_08965CE0) when bit 12 of +0xE0
// says so, clears bit 15 of +0xE0 and bits 6-7 of +0xE4; with x, a visible (func_08968C38) or flagged
// (bit 19) node updates its children (+0x84 list, func_08A0F514 under func_089B8980 / func_089B87B8) and
// its attachment +0xD0 (func_0896D72C); a visible or flagged node then gets its virtual +0x224(x).
void func_0896D850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    std::uint32_t visible;
    {
        GuestFrame frame(ctx, 0x20u);
        std::uint32_t flags = word(rt, self + 224u);
        if ((flags & 0x1000u) != 0u) {
            const std::uint32_t owner = call_guest(rt, ctx, 0x08965CE0u, {self, x});
            flags = (flags & ~0xFu) | (word(rt, owner + 224u) & 0xFu);
            rt.memory().store32(self + 224u, flags);
        }
        const std::uint32_t more = word(rt, self + 228u);
        flags &= ~0x8000u;
        rt.memory().store32(self + 224u, flags);
        rt.memory().store32(self + 228u, more & ~0xC0u);
        visible = call_guest(rt, ctx, 0x08968C38u, {self, x});
        if (x != 0u) {
            const std::uint32_t children = self + 132u;
            if ((visible != 0u || (flags & 0x80000u) != 0u) && word(rt, children + 8u) != 0u) {
                (void)call_guest(rt, ctx, 0x089B8980u, {children});
                for (std::uint32_t child = word(rt, children + 12u); child != 0u; child = word(rt, child + 84u))
                    (void)call_guest(rt, ctx, 0x08A0F514u, {child, x});
                (void)call_guest(rt, ctx, 0x089B87B8u, {children});
            }
            if (const std::uint32_t attachment = word(rt, self + 208u); attachment != 0u)
                (void)call_guest(rt, ctx, 0x0896D72Cu, {attachment, x, self});
        }
        if (visible == 0u && (word(rt, self + 224u) & 0x80000u) == 0u) return;
    }
    tail_call(ctx, word(rt, word(rt, self) + 548u), {self, x});
}

// func_0883B848(holder) -> a 64-bit id: of the held object's name (virtual +0xC, func_08930170) when the
// object is of the class func_08A6BF34 names (func_08A76F20), else its virtual +0x50.
void func_0883B848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const auto held = [&] {
        const std::uint32_t object = word(rt, holder);
        null_check(rt, ctx, object, 0x08C9BD48u);
        return object;
    };
    const std::uint32_t object = held();
    GuestResult id{};
    if (call_guest(rt, ctx, 0x08A76F20u, {object, call_guest(rt, ctx, 0x08A6BF34u, {holder})}) != 0u) {
        const std::uint32_t named = held();
        (void)gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, named) + 12u), {frame.at(4u), named});
        id = call_guest(rt, ctx, 0x08930170u, {word(rt, frame.at(4u))}, {});
        release_string(rt, ctx, word(rt, frame.at(4u)));
    } else {
        const std::uint32_t other = held();
        ctx.gpr[3] = word(rt, other);  // v1 = the vtable at the jalr: a slot that leaves v1 alone returns it
        id = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, other) + 80u), {other}, {});
    }
    ctx.gpr[2] = id.v0;
    ctx.gpr[3] = id.v1;
}

// func_08A950D0(holder *out, a, b, c): out = a new 36-byte func_08A94564(a, b, c) (holder_new).
void func_08A950D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    holder_new(rt, ctx, 36u, 0x08A94564u, {ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// func_088A8420(this): releases the loaded model — its buffers (+0x14..+0x1C, func_08BAC238, the block
// freed), its slot (+0xC, func_08B03A04 on +0x8, then -1) and +0x8 itself.
void func_088A8420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    if (word(rt, self + 8u) == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t first = word(rt, self + 20u), second = word(rt, self + 24u), third = word(rt, self + 28u);
    rt.memory().store32(self + 20u, 0u);
    rt.memory().store32(self + 24u, 0u);
    rt.memory().store32(self + 28u, 0u);
    rt.memory().store32(frame.at(4u), first);
    rt.memory().store32(frame.at(12u), third);
    rt.memory().store32(frame.at(8u), second);
    (void)call_guest(rt, ctx, 0x08BAC238u, {first, second, frame.at(0u), third});
    if (const std::uint32_t block = word(rt, frame.at(4u)); block != 0u) (void)call_guest(rt, ctx, 0x08B35254u, {block});
    if (const std::int32_t slot = signed_half(rt, self + 12u); slot >= 0) {
        (void)call_guest(rt, ctx, 0x08B03A04u, {word(rt, self + 8u), static_cast<std::uint32_t>(slot)});
        rt.memory().store16(self + 12u, 0xFFFFu);
    }
    rt.memory().store32(self + 8u, 0u);
}

// func_08B0C71C(this) -> when open (+0x16, cleared), the device's virtual +0x78(this); else -1.
void func_08B0C71C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (rt.memory().load8(self + 22u) == 0u) return;
    rt.memory().store8(self + 22u, 0u);
    std::uint32_t device;
    {
        GuestFrame frame(ctx, 0x10u);
        device = call_guest(rt, ctx, 0x08B0C43Cu, {self});
    }
    if (device == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    tail_call(ctx, word(rt, word(rt, device) + 120u), {device, self});
}

// func_08926C2C(this): resets a camera rig — the base +0x10 (func_08B4E648), three vectors cleared, fov 38,
// near 0.1, far 8000, the timings 50 / 1100 / 250, 5500 and 10, the vectors handed to func_08926008.
void func_08926C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08B4E648u, {self + 16u});
    for (std::uint32_t at = 80u; at <= 124u; at += 4u) rt.memory().store32(self + at, 0u);
    store_float(rt, self + 128u, 38.0f);
    rt.memory().store32(self + 132u, 0x3DCCCCCDu);
    store_float(rt, self + 136u, 8000.0f);
    rt.memory().store32(self + 140u, 50u);
    rt.memory().store32(self + 148u, 250u);
    rt.memory().store32(self + 144u, 1100u);
    store_float(rt, self + 156u, 5500.0f);
    store_float(rt, self + 168u, 10.0f);
    for (const std::uint32_t at : {152u, 160u, 164u, 172u, 176u, 188u, 180u, 184u}) rt.memory().store32(self + at, 0u);
    (void)call_guest(rt, ctx, 0x08926008u, {self + 16u, self + 112u, self + 176u});
    for (const std::uint32_t at : {484u, 496u, 488u, 492u, 500u}) rt.memory().store32(self + at, 0u);
}

// func_08B10170(out, a, b, c, flag) -> out: the 60-byte record func_08B100D0(a, {b, c}, flag) fills.
void func_08B10170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    rt.memory().store32(frame.at(0u), ctx.gpr[6]);
    rt.memory().store32(frame.at(4u), ctx.gpr[7]);
    (void)call_guest(rt, ctx, 0x08B100D0u, {frame.at(16u), ctx.gpr[5], frame.at(0u), ctx.gpr[8] & 0xFFu});
    for (std::uint32_t i = 0u; i < 60u; i += 4u) rt.memory().store32(out + i, word(rt, frame.at(16u) + i));
    ctx.gpr[2] = out;
}

// func_08AD35C8(bank): relocates a loaded sound bank to where it now lives: the base +0x4 becomes this, and
// the two tables (+0x10 count +0xC, +0x18 count +0x14) and their entries' non-null pointers (+0xC of each
// 16-byte entry) move by the same distance.
void func_08AD35C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t delta = self - word(rt, self + 4u);
    rt.memory().store32(self + 4u, self);
    if (delta == 0u) return;
    for (std::uint32_t table = self; table != self + 16u; table += 8u) {
        rt.memory().store32(table + 16u, delta + word(rt, table + 16u));
        const std::uint32_t count = word(rt, table + 12u);
        const std::uint32_t entries = word(rt, table + 16u);
        for (std::uint32_t i = 0u; i != count; ++i) {
            if (const std::uint32_t pointer = word(rt, entries + i * 16u + 12u); pointer != 0u)
                rt.memory().store32(entries + i * 16u + 12u, delta + pointer);
        }
    }
}

// func_08AC0290(_, file) -> the result of the device's close hook (+0x130 of the file's +0x8, with +0x134;
// -1 without one) when the file opens (func_08B0C880), the open result otherwise; the file is closed
// (func_08B0C71C) after the hook.
void func_08AC0290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t file = ctx.gpr[5];
    const std::uint32_t device = word(rt, file + 8u);
    GuestFrame frame(ctx, 0x10u);
    std::uint32_t result = call_guest(rt, ctx, 0x08B0C880u, {file});
    if (static_cast<std::int32_t>(result) >= 0) {
        result = 0xFFFFFFFFu;
        if (const std::uint32_t hook = word(rt, device + 304u); hook != 0u) result = call_guest(rt, ctx, hook, {word(rt, device + 308u)});
        (void)call_guest(rt, ctx, 0x08B0C71Cu, {file});
    }
    ctx.gpr[2] = result;
}

} // namespace gt::game

GT_DECOMP(0x0896D850u, gt::game::func_0896D850, gt::ReturnKind::Void);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_DECOMP(0x0883B848u, gt::game::func_0883B848, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A950D0u, gt::game::func_08A950D0, gt::ReturnKind::Void);
GT_DECOMP(0x088A8420u, gt::game::func_088A8420, gt::ReturnKind::Void);
// func_08B0C71C reaches kernel imports the isolated run can't replay (not comparable in all 30 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C71Cu, gt::game::func_08B0C71C, gt::ReturnKind::Word);
GT_DECOMP(0x08926C2Cu, gt::game::func_08926C2C, gt::ReturnKind::Void);
// func_08B10170 reaches kernel imports the isolated run can't replay (not comparable in all 13 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10170u, gt::game::func_08B10170, gt::ReturnKind::Word);
GT_DECOMP(0x08AD35C8u, gt::game::func_08AD35C8, gt::ReturnKind::Void);
// func_08AC0290 reaches kernel imports the isolated run can't replay (not comparable in all 11 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0290u, gt::game::func_08AC0290, gt::ReturnKind::Word);

// --- batch 51 ---

namespace gt::game {
namespace {

// The method at `offset` of an object's vtable.
std::uint32_t method_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) {
    return word(rt, word(rt, object) + offset);
}

// The draw-pass hooks of func_08A07B70 / func_08A07CE0: x's virtual `offset` when this's +0x1A0 has `flag`
// and x's alpha (func_089A8BF4) is not under 1.
void opaque_hook(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t x, std::uint32_t flag,
                 std::uint32_t offset) {
    if ((word(rt, self + 416u) & flag) == 0u) return;
    if (call_guest(rt, ctx, 0x089A8BF4u, {x}, {}).f0 < 1.0f) return;
    (void)call_guest(rt, ctx, method_of(rt, x, offset), {x});
}

} // namespace

// func_089699D8(this, x): with flag 0x10000 (+0xE0) and a visible, opaque, active x (+0x120, func_089AD60C,
// func_089A8BF4 > 0): mode 1 (func_089A91CC) hands x to this's virtual +0x210 when flag 0x8000 is set; mode
// 2 draws x — its virtuals +0x11C, then +0x128 / this's +0x218 / +0x12C or +0x130 / +0x214 / +0x134 by flag
// 0x2000, then +0x120.
void func_089699D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if ((word(rt, self + 224u) & 0x10000u) == 0u) return;
        if (rt.memory().load8(x + 288u) == 0u) return;
        if (call_guest(rt, ctx, 0x089AD60Cu, {x}) == 0u) return;
        if (call_guest(rt, ctx, 0x089A8BF4u, {x}, {}).f0 <= 0.0f) return;
        const std::uint32_t mode = call_guest(rt, ctx, 0x089A91CCu, {x});
        if (mode == 1u) {
            if ((word(rt, self + 224u) & 0x8000u) == 0u) return;
            tail_call(ctx, method_of(rt, self, 528u), {self, x});
        } else {
            if (mode != 2u) return;
            (void)call_guest(rt, ctx, method_of(rt, x, 284u), {x});
            const bool front = (word(rt, self + 224u) & 0x2000u) != 0u;
            (void)call_guest(rt, ctx, method_of(rt, x, front ? 296u : 304u), {x});
            (void)call_guest(rt, ctx, method_of(rt, self, front ? 536u : 532u), {self, x});
            (void)call_guest(rt, ctx, method_of(rt, x, front ? 300u : 308u), {x});
            tail_call(ctx, method_of(rt, x, 288u), {x});
        }
    }
}

// func_08A07B70(this, x): with flag 2 (+0x1A0), draws x's back pass: alpha squared (func_089A8BF4 /
// func_089A8C0C), the matrix offset by +0x150 / +0x154 (func_089C3DA8), the hooks, func_08A076B4 with the
// blocks +0x160 / +0x180 at +0x158, then everything undone.
void func_08A07B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    if ((word(rt, self + 416u) & 2u) == 0u) return;
    float alpha;
    {
        GuestFrame frame(ctx, 0x20u);
        alpha = call_guest(rt, ctx, 0x089A8BF4u, {x}, {}).f0;
        (void)call_guest(rt, ctx, 0x089A8C0Cu, {x}, {psp_mul(alpha, alpha)});
        (void)call_guest(rt, ctx, 0x089C3DA8u, {call_guest(rt, ctx, 0x089A8B20u, {x})},
                         {float_at(rt, self + 336u), float_at(rt, self + 340u)});
        opaque_hook(rt, ctx, self, x, 16u, 336u);
        (void)call_guest(rt, ctx, method_of(rt, x, 272u), {x, 0u});
        (void)call_guest(rt, ctx, 0x08A076B4u, {self, x, self + 352u, self + 384u}, {float_at(rt, self + 344u)});
        (void)call_guest(rt, ctx, method_of(rt, x, 276u), {x});
        opaque_hook(rt, ctx, self, x, 16u, 340u);
        (void)call_guest(rt, ctx, 0x089C3DA8u, {call_guest(rt, ctx, 0x089A8B20u, {x})},
                         {-float_at(rt, self + 336u), -float_at(rt, self + 340u)});
    }
    ctx.fpr[12] = alpha;
    tail_call(ctx, 0x089A8C0Cu, {x});
}

// func_08A07CE0(this, x): with flag 1 (+0x1A0), draws x's front pass: alpha squared, the hooks (flag 8),
// func_08A076B4 with the block +0x130 and a local made from it (func_0896418C) at +0x120, alpha restored.
void func_08A07CE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    const std::uint32_t block = self + 304u;
    if ((word(rt, self + 416u) & 1u) == 0u) return;
    GuestFrame frame(ctx, 0x40u);
    const float alpha = call_guest(rt, ctx, 0x089A8BF4u, {x}, {}).f0;
    (void)call_guest(rt, ctx, 0x089A8C0Cu, {x}, {psp_mul(alpha, alpha)});
    opaque_hook(rt, ctx, self, x, 8u, 336u);
    (void)call_guest(rt, ctx, method_of(rt, x, 272u), {x, 1u});
    (void)call_guest(rt, ctx, 0x0896418Cu, {frame.at(0u), block});
    rt.memory().store32(frame.at(16u), word(rt, block + 16u));
    rt.memory().store32(frame.at(12u), 0u);
    (void)call_guest(rt, ctx, 0x08A076B4u, {self, x, block, frame.at(0u)}, {float_at(rt, self + 288u)});
    (void)call_guest(rt, ctx, method_of(rt, x, 276u), {x});
    opaque_hook(rt, ctx, self, x, 8u, 340u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x089A8C0Cu, {x}, {alpha}).v0;
}

// func_089E0620(this, x): a pending refresh (+0x224 == 1, cleared) re-reads the three textures
// (func_089AB194 into +0x20C/+0x210, +0x214/+0x218, +0x21C/+0x220) under the lock 0x08CF55FC; then, with a
// ready texture (+0x210, virtual +0x28) and the resize flag +0x228, func_0896A9C4 gets its size (+0x14 /
// +0x12 as floats) and the flag is cleared.
void func_089E0620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (word(rt, self + 548u) == 1u) {
        rt.memory().store32(self + 548u, 0u);
        (void)call_guest(rt, ctx, kHeapLock, {0x08CF55FCu});
        for (const std::uint32_t at : {528u, 536u, 544u}) (void)call_guest(rt, ctx, 0x089AB194u, {x, self + at, self + at - 4u});
        (void)call_guest(rt, ctx, kHeapUnlock, {0x08CF55FCu});
    }
    const std::uint32_t texture = word(rt, self + 528u);
    if (texture == 0u) return;
    if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, texture, 40u), {texture}) == 0u) return;
    if (word(rt, self + 552u) == 0u) return;
    std::uint32_t current = word(rt, self + 528u);
    const std::uint32_t sized = current;
    null_check(rt, ctx, current, 0x08CA779Cu);
    if (current == 0u) current = word(rt, self + 528u);
    const float height = static_cast<float>(signed_half(rt, sized + 18u));
    null_check(rt, ctx, current, 0x08CA779Cu);
    const float width = static_cast<float>(signed_half(rt, current + 20u));
    store_float(rt, frame.at(4u), height);
    store_float(rt, frame.at(0u), width);
    (void)call_guest(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});
    rt.memory().store32(self + 552u, 0u);
    ctx.gpr[2] = 0u;
}

} // namespace gt::game

GT_DECOMP(0x089699D8u, gt::game::func_089699D8, gt::ReturnKind::Void);
GT_DECOMP(0x08A07B70u, gt::game::func_08A07B70, gt::ReturnKind::Void);
GT_DECOMP(0x08A07CE0u, gt::game::func_08A07CE0, gt::ReturnKind::Void);
GT_DECOMP(0x089E0620u, gt::game::func_089E0620, gt::ReturnKind::Void);

namespace gt::game {
namespace {

// Walks a command list: the list's virtual +0x10(i) gives each entry's kind (0xFFFF ends) and +0x18(i) the
// next index; `step(kind, i)` handles one entry.
// The shared tail of the list panels' destructors: the part +0xF0 (vtable 0x08CCE158; vectors +0x1D4 /
// +0x1BC via func_08BEEA84 with their storage freed, string +0x120, base func_0897D548), then base
// func_0896BC0C.
void list_panel_teardown(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t self) {
    rt.memory().store32(self + 240u, 0x08CCE158u);
    for (const auto [vector, scratch] : {std::pair{468u, 2u}, std::pair{444u, 1u}}) {
        (void)call_guest(rt, ctx, 0x08BEEA84u, {word(rt, self + vector), word(rt, self + vector + 4u), frame.at(scratch)});
        if (const std::uint32_t data = word(rt, self + vector); data != 0u)
            (void)call_guest(rt, ctx, kFreeAligned,
                             {data, static_cast<std::uint32_t>((static_cast<std::int32_t>(word(rt, self + vector + 8u) - data) >> 2) << 2), 4u});
    }
    release_string(rt, ctx, word(rt, self + 288u));
    (void)call_guest(rt, ctx, 0x0897D548u, {self + 240u});
    (void)call_guest(rt, ctx, 0x0896BC0Cu, {self});
}

// The parser step of a keyword property: when this's name (+0x4) is `keyword` (compared as strings), two
// tokens are read (func_08987A74) and, when the second is `token`, `apply(target +0xC, &text)` runs; the
// scope is closed either way (func_0898682C).
template <typename Apply>
void keyword_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t keyword, std::uint32_t token, Apply apply) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t parser = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    (void)call_guest(rt, ctx, 0x08B88F44u, {frame.at(8u), self + 4u});
    (void)call_guest(rt, ctx, 0x08B85EB8u, {frame.at(4u), keyword, frame.at(3u)});
    const std::uint32_t mine = word(rt, frame.at(8u)), theirs = word(rt, frame.at(4u));
    const std::uint32_t mine_length = word(rt, mine - 12u), their_length = word(rt, theirs - 12u);
    rt.memory().store32(frame.at(12u), mine_length);
    rt.memory().store32(frame.at(16u), their_length);
    const std::uint32_t shorter = their_length < mine_length ? their_length : mine_length;
    std::uint32_t order = mine_length - their_length;
    if (const std::uint32_t compared = call_guest(rt, ctx, 0x08B36170u, {mine, theirs, shorter}); compared != 0u) order = compared;
    release_string(rt, ctx, theirs);
    release_string(rt, ctx, word(rt, frame.at(8u)));
    if (order != 0u) return;
    const std::uint32_t text = frame.at(20u);
    rt.memory().store32(text, kEmptyString);
    (void)call_guest(rt, ctx, 0x08987A74u, {parser, text});
    if (call_guest(rt, ctx, 0x08987A74u, {parser, text}) == token) apply(word(rt, self + 12u), text);
    (void)call_guest(rt, ctx, 0x0898682Cu, {parser, 1u});
    release_string(rt, ctx, word(rt, text));
}

template <typename Step>
void walk_commands(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t list, Step step) {
    for (std::uint32_t i = 0u;;) {
        const std::uint32_t kind = call_guest(rt, ctx, method_of(rt, list, 16u), {list, i});
        if (kind == 0xFFFFu) return;
        step(kind, i);
        i = call_guest(rt, ctx, method_of(rt, list, 24u), {list, i});
    }
}

} // namespace

// func_08920A38(this, matrix): the replay camera's roll — func_089202A0 of the view's (func_089260EC) two
// values (virtuals +0x10 / +0x14) and a bank of pi/2, 0 or -pi/2 by its flags 8 / 16 — eased into +0xC
// (12 x 0x08CDDD68 per step, taken directly at 0 or past pi/2) and applied (func_08B4F3B0), mirrored when
// the car's +0x24C is set; a non-zero roll sets the car's +0x24D.
void func_08920A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t matrix = ctx.gpr[5];
    constexpr float kHalfPi = std::bit_cast<float>(0x3FC90FDBu);
    float roll;
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t view = call_guest(rt, ctx, 0x089260ECu, {word(rt, self + 8u)});
        float bank = kHalfPi;
        if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, view, 8u), {view, 8u}) == 0u) bank = 0.0f;
        if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, view, 8u), {view, 16u}) != 0u) bank = std::bit_cast<float>(0xBFC90FDBu);
        const float a = gt::game::hot::call_indirect(rt, ctx, method_of(rt, view, 16u), {view}, {}).f0;
        const float b = gt::game::hot::call_indirect(rt, ctx, method_of(rt, view, 20u), {view}, {}).f0;
        const float target = call_guest(rt, ctx, 0x089202A0u, {view}, {a, std::bit_cast<float>(0xBFC8EF16u), bank, b}).f0;
        if (target != 0.0f) rt.memory().store8(word(rt, self + 8u) + 589u, 1u);
        roll = target;
        if (kHalfPi <= std::fabs(target) || target == 0.0f) {
            store_float(rt, self + 12u, target);
        } else {
            const float current = float_at(rt, self + 12u);
            roll = current + psp_mul(target - current, psp_mul(float_at(rt, 0x08CDDD68u), 12.0f));
            store_float(rt, self + 12u, roll);
        }
        if (rt.memory().load8(word(rt, self + 8u) + 588u) != 0u) roll = -roll;
    }
    ctx.fpr[12] = roll;
    tail_call(ctx, 0x08B4F3B0u, {matrix});
}

// func_088F24E8(this, const settings *s): flips the double-buffered command list of the renderer (+0x8;
// 1032-byte lists at +0x30, current +0x2C, the old one's +0x434 cleared) under its lock (+0x4), then runs the
// new current list — kind 1 a value (func_088F1AC4), 0 an entry with s's +0x1C (func_088F20E4), 2 a flush
// (func_088F5BD8 on +0x844) — and ends with func_088F1AE8(s's +0x20).
void func_088F24E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t settings = ctx.gpr[5];
    const std::uint32_t renderer = self + 8u;
    {
        GuestFrame frame(ctx, 0x30u);
        const std::uint32_t lock = word(rt, renderer) + 4u;
        (void)call_guest(rt, ctx, kHeapLock, {lock});
        std::uint32_t owner = word(rt, renderer);
        rt.memory().store32(owner + word(rt, owner + 44u) * 1032u + 1076u, 0u);
        owner = word(rt, renderer);
        rt.memory().store32(owner + 44u, 1u - word(rt, owner + 44u));
        (void)call_guest(rt, ctx, kHeapUnlock, {lock});
        owner = word(rt, renderer);
        const std::uint32_t list = owner + word(rt, owner + 44u) * 1032u + 48u;
        walk_commands(rt, ctx, list, [&](std::uint32_t kind, std::uint32_t i) {
            if (kind == 1u) {
                const std::uint32_t entry = gt::game::hot::call_indirect(rt, ctx, method_of(rt, list, 20u), {list, i});
                (void)call_guest(rt, ctx, 0x088F1AC4u, {word(rt, renderer)}, {float_at(rt, entry)});
            } else if (kind == 0u) {
                const std::uint32_t entry = gt::game::hot::call_indirect(rt, ctx, method_of(rt, list, 20u), {list, i});
                (void)call_guest(rt, ctx, 0x088F20E4u, {word(rt, renderer), entry}, {float_at(rt, settings + 28u)});
            } else if (kind == 2u) {
                (void)call_guest(rt, ctx, 0x088F5BD8u, {word(rt, renderer) + 2116u});
            }
        });
    }
    ctx.fpr[12] = float_at(rt, settings + 32u);
    tail_call(ctx, 0x088F1AE8u, {word(rt, renderer)});
}

// func_088F2824(this, const settings *s, source): with a source ready (virtuals +0x68 / +0x6C), the
// renderer (+0x8) takes s's +0xC (func_088F469C) and the source's command list (virtual +0x30) — kind 0 an
// entry with its length (func_088F4160), 2 a break (func_088F2BE8) — then func_088F2D98 when s's +0x1C > 0.
void func_088F2824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t settings = ctx.gpr[5];
    const std::uint32_t source = ctx.gpr[6];
    const std::uint32_t renderer = self + 8u;
    if (source == 0u) return;
    {
        GuestFrame frame(ctx, 0x20u);
        if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, source, 104u), {source}) == 0u) return;
        if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, source, 108u), {source}) == 0u) return;
        (void)call_guest(rt, ctx, 0x088F469Cu, {word(rt, renderer), word(rt, settings + 12u)});
        if (gt::game::hot::call_indirect(rt, ctx, method_of(rt, source, 48u), {source}) != 0u) {
            const std::uint32_t list = gt::game::hot::call_indirect(rt, ctx, method_of(rt, source, 48u), {source});
            walk_commands(rt, ctx, list, [&](std::uint32_t kind, std::uint32_t i) {
                if (kind == 0u) {
                    const std::uint32_t entry = gt::game::hot::call_indirect(rt, ctx, method_of(rt, list, 20u), {list, i});
                    (void)call_guest(rt, ctx, 0x088F4160u, {word(rt, renderer), entry, rt.memory().load16(entry)});
                } else if (kind == 2u) {
                    (void)call_guest(rt, ctx, 0x088F2BE8u, {word(rt, renderer)});
                }
            });
        }
        if (!(0.0f < float_at(rt, settings + 28u))) return;
    }
    ctx.fpr[12] = float_at(rt, settings + 28u);
    tail_call(ctx, 0x088F2D98u, {word(rt, renderer)});
}

// func_08916EFC(this, a, b, list): func_08916A3C(this, a, b, list); then every (key, value) of every group
// of the list (virtuals +0x8 count, +0xC item; a group's +0xC key / +0x10 value) updates its cached node
// (func_08916C58, func_08916D48 with +0x19), the dirty flag +0x18 collecting the nodes' +0x15.
void func_08916EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t a = ctx.gpr[5], b = ctx.gpr[6], list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    rt.memory().store32(frame.at(4u), a);
    rt.memory().store32(frame.at(8u), b);
    (void)call_guest(rt, ctx, 0x08916A3Cu, {self, a, b, list});
    if (list == 0u) return;
    rt.memory().store8(self + 24u, 0u);
    const auto groups = static_cast<std::int32_t>(gt::game::hot::call_indirect(rt, ctx, method_of(rt, list, 8u), {list}));
    rt.memory().store32(frame.at(0u), static_cast<std::uint32_t>(groups));
    if (groups <= 0) return;
    for (std::uint32_t g = 0u; g != word(rt, frame.at(0u)); ++g) {
        const std::uint32_t group = gt::game::hot::call_indirect(rt, ctx, method_of(rt, list, 12u), {list, g, 0u});
        const auto count = static_cast<std::int32_t>(gt::game::hot::call_indirect(rt, ctx, method_of(rt, group, 8u), {group}));
        if (count <= 0) continue;
        for (std::int32_t i = 0; i != count; ++i) {
            const auto index = static_cast<std::uint32_t>(i);
            const std::uint32_t key = gt::game::hot::call_indirect(rt, ctx, method_of(rt, group, 12u), {group, index});
            const std::uint32_t value = gt::game::hot::call_indirect(rt, ctx, method_of(rt, group, 16u), {group, index});
            const std::uint32_t node = call_guest(rt, ctx, 0x08916C58u, {self, key});
            if (node == 0u) continue;
            (void)call_guest(rt, ctx, 0x08916D48u,
                             {node, word(rt, frame.at(4u)), word(rt, frame.at(8u)), key, value, rt.memory().load8(self + 25u)});
            rt.memory().store8(self + 24u, (rt.memory().load8(self + 24u) | rt.memory().load8(node + 21u)) != 0u ? 1u : 0u);
        }
    }
}

// func_08988D50(this, parser): keyword_property for the keyword 0x08CA3968: a string (258) becomes the
// target's (+0xC) text.
void func_08988D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    keyword_property(rt, ctx, 0x08CA3968u, 258u, [&](std::uint32_t target, std::uint32_t text) {
        (void)call_guest(rt, ctx, 0x08B855E0u, {target, text});
    });
}

} // namespace gt::game

GT_DECOMP(0x08920A38u, gt::game::func_08920A38, gt::ReturnKind::Void);
GT_DECOMP(0x088F24E8u, gt::game::func_088F24E8, gt::ReturnKind::Void);
GT_DECOMP(0x088F2824u, gt::game::func_088F2824, gt::ReturnKind::Void);
GT_DECOMP(0x08916EFCu, gt::game::func_08916EFC, gt::ReturnKind::Void);
GT_DECOMP(0x08988D50u, gt::game::func_08988D50, gt::ReturnKind::Void);

namespace gt::game {

// func_08988A28(this, parser): keyword_property for 0x08CA3960: a number (257) sets the target's flag byte
// (func_08B77BFC != 0).
void func_08988A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    keyword_property(rt, ctx, 0x08CA3960u, 257u, [&](std::uint32_t target, std::uint32_t text) {
        rt.memory().store8(target, call_guest(rt, ctx, 0x08B77BFCu, {word(rt, text)}) != 0u ? 1u : 0u);
    });
}

// func_089883F0(this, parser): keyword_property for 0x08CA3960: a number (257) becomes the target's word
// (func_08985DA4).
void func_089883F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    keyword_property(rt, ctx, 0x08CA3960u, 257u, [&](std::uint32_t target, std::uint32_t text) {
        rt.memory().store32(target, call_guest(rt, ctx, 0x08985DA4u, {word(rt, text)}));
    });
}

} // namespace gt::game

GT_DECOMP(0x08988A28u, gt::game::func_08988A28, gt::ReturnKind::Void);
GT_DECOMP(0x089883F0u, gt::game::func_089883F0, gt::ReturnKind::Void);

namespace gt::game {

// func_0883E7CC(holder *out, n, holder): for n > 0, out = the value func_08A5DEE8 makes of the held
// object's 64-bit id — of its name (virtual +0xC, func_08931014) when it is of the class func_08A6BF34
// names (func_08A76F20), else its virtual +0x50.
void func_0883E7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[6];
    if (static_cast<std::int32_t>(ctx.gpr[5]) <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    const auto held = [&] {
        const std::uint32_t object = word(rt, holder);
        null_check(rt, ctx, object, 0x08C9BD48u);
        return object;
    };
    const std::uint32_t object = held();
    const auto deliver = [&](GuestResult id, std::uint32_t slot) {
        (void)call_guest(rt, ctx, 0x08A5DEE8u, {frame.at(slot), 0u, id.v0, id.v1});
        if (out != frame.at(slot)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(slot))});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(slot)});
    };
    if (call_guest(rt, ctx, 0x08A76F20u, {object, call_guest(rt, ctx, 0x08A6BF34u, {holder})}) != 0u) {
        const std::uint32_t named = held();
        ctx.gpr[3] = word(rt, named);  // the vtable: v1 runs through both calls to the value's high word
        (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, named, 12u), {frame.at(12u), named});
        deliver(call_guest(rt, ctx, 0x08931014u, {word(rt, frame.at(12u))}, {}), 4u);
        release_string(rt, ctx, word(rt, frame.at(12u)));
    } else {
        const std::uint32_t other = held();
        ctx.gpr[3] = word(rt, other);  // the vtable: the high word of a method that returns none
        deliver(gt::game::hot::call_indirect(rt, ctx, method_of(rt, other, 80u), {other}, {}), 8u);
    }
}

// func_089F4E00(this, visitor): a string property (visit_string) made a path (func_089ECF44) and handed to
// func_089F2F68(this, &path).
void func_089F4E00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t visitor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(8u), frame.at(12u));
    (void)call_guest(rt, ctx, 0x089ECF44u, {frame.at(4u), visitor, frame.at(8u)});
    (void)call_guest(rt, ctx, 0x089F2F68u, {self, frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(4u)));
    release_string(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace gt::game

GT_DECOMP(0x0883E7CCu, gt::game::func_0883E7CC, gt::ReturnKind::Void);
GT_DECOMP(0x089F4E00u, gt::game::func_089F4E00, gt::ReturnKind::Void);

// --- batch 52 ---

namespace gt::game {
namespace {

// A string property (visit_string) made a path (func_089ECF44 with the visitor) and handed to `apply(&path)`;
// both strings released.
template <typename Apply>
void path_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, Apply apply) {
    const std::uint32_t visitor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(8u), frame.at(12u));
    (void)call_guest(rt, ctx, 0x089ECF44u, {frame.at(4u), visitor, frame.at(8u)});
    apply(frame.at(4u));
    release_string(rt, ctx, word(rt, frame.at(4u)));
    release_string(rt, ctx, word(rt, frame.at(8u)));
}

// Appends a copy of the value at `item` (func_08A76ABC) to the value vector at `vector`, growing it with
// func_08B8A03C when full.
void push_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vector, std::uint32_t item) {
    std::uint32_t end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        (void)call_guest(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        return;
    }
    if (end != 0u) {
        (void)call_guest(rt, ctx, 0x08A76ABCu, {end, item});
        end = word(rt, vector + 4u);
    }
    rt.memory().store32(vector + 4u, end + 4u);
}

// A float setting of the options object (func_0899DD60): mode 0 reads it (`get`) into out as a value
// (func_08A87EEC), mode 1 sets it (`set`) from the held object's virtual +0x54.
void float_setting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t get, std::uint32_t set) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t mode = ctx.gpr[6];
    const std::uint32_t holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        (void)call_guest(rt, ctx, 0x0899DD60u, {frame.at(4u), ctx.gpr[5], mode, holder});
        const std::uint32_t options = word(rt, frame.at(4u));
        null_check(rt, ctx, options, 0x08CA496Cu);
        (void)call_guest(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {call_guest(rt, ctx, get, {options}, {}).f0});
        if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
        (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    } else if (mode == 1u) {
        (void)call_guest(rt, ctx, 0x0899DD60u, {frame.at(4u), ctx.gpr[5], mode, holder});
        const std::uint32_t options = word(rt, frame.at(4u));
        null_check(rt, ctx, options, 0x08CA496Cu);
        const std::uint32_t held = word(rt, holder);
        null_check(rt, ctx, held, 0x08CA485Cu);
        (void)call_guest(rt, ctx, set, {options}, {call_guest(rt, ctx, method_of(rt, held, 84u), {held}, {}).f0});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    }
}

} // namespace

// func_089DF688(this, visitor): a path property (path_property) into the string +0x134.
void func_089DF688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    path_property(rt, ctx, [&](std::uint32_t path) { (void)call_guest(rt, ctx, 0x08B855E0u, {self + 308u, path}); });
}

// func_089E3D58(this, visitor): a path property into the string +0x1A4.
void func_089E3D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    path_property(rt, ctx, [&](std::uint32_t path) { (void)call_guest(rt, ctx, 0x08B855E0u, {self + 420u, path}); });
}

// func_089F4CB4(this, visitor): a path property handed to func_089F2F00.
void func_089F4CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    path_property(rt, ctx, [&](std::uint32_t path) { (void)call_guest(rt, ctx, 0x089F2F00u, {self, path}); });
}

// func_0898857C(this, parser): keyword_property for 0x08CA3960: a number (257) becomes the target's word
// (func_08985DB0).
void func_0898857C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    keyword_property(rt, ctx, 0x08CA3960u, 257u, [&](std::uint32_t target, std::uint32_t text) {
        rt.memory().store32(target, call_guest(rt, ctx, 0x08985DB0u, {word(rt, text)}));
    });
}

} // namespace gt::game

GT_DECOMP(0x089DF688u, gt::game::func_089DF688, gt::ReturnKind::Void);
GT_DECOMP(0x089E3D58u, gt::game::func_089E3D58, gt::ReturnKind::Void);
GT_DECOMP(0x089F4CB4u, gt::game::func_089F4CB4, gt::ReturnKind::Void);
GT_DECOMP(0x0898857Cu, gt::game::func_0898857C, gt::ReturnKind::Void);

namespace gt::game {
namespace {

// out = the value `make(local, x)` builds from the held object's (null-checked with `message`) value of its
// virtual `getter` combined with this's +0x14 by `combine`.
template <typename Combine>
void held_value_op(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t make, Combine combine) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t held = word(rt, ctx.gpr[7]);
    const std::uint32_t mine = word(rt, self + 20u);
    GuestFrame frame(ctx, 0x20u);
    null_check(rt, ctx, held, message);
    const std::uint32_t theirs = call_guest(rt, ctx, method_of(rt, held, 76u), {held});
    (void)call_guest(rt, ctx, make, {frame.at(0u), combine(mine, theirs)});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

} // namespace

// func_089880D8(this, parser): keyword_property for 0x08CA3960: a number (257) becomes the target's half
// (func_08985D5C).
void func_089880D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    keyword_property(rt, ctx, 0x08CA3960u, 257u, [&](std::uint32_t target, std::uint32_t text) {
        rt.memory().store16(target, half_of(call_guest(rt, ctx, 0x08985D5Cu, {word(rt, text)})));
    });
}

// func_08857EE4(holder *out, a, flag): out = a new 28-byte func_08857E1C(a, flag) (holder_new).
void func_08857EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    holder_new(rt, ctx, 28u, 0x08857E1Cu, {ctx.gpr[5], ctx.gpr[6] & 0xFFu});
}

// func_08A83160(holder *out, _, u64 x): out = a new 32-byte func_08A82AF0(x) (holder_new).
void func_08A83160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    holder_new(rt, ctx, 32u, 0x08A82AF0u, {0u, ctx.gpr[6], ctx.gpr[7]});
}

// func_08A867C8(this, holder *out, _, holder): out = an int value (func_08A85B1C) of this's +0x14 shifted
// left by the held object's virtual +0x4C.
void func_08A867C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    held_value_op(rt, ctx, 0x08CB181Cu, 0x08A85B1Cu, [](std::uint32_t a, std::uint32_t b) { return a << (b & 31u); });
}

// func_08A6061C(this, holder *out, _, holder): out = func_08A5FA8C of this's +0x14 and the held object's
// virtual +0x4C.
void func_08A6061C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    held_value_op(rt, ctx, 0x08CB00F8u, 0x08A5FA8Cu, [](std::uint32_t a, std::uint32_t b) { return a & b; });
}

} // namespace gt::game

GT_DECOMP(0x089880D8u, gt::game::func_089880D8, gt::ReturnKind::Void);
GT_DECOMP(0x08857EE4u, gt::game::func_08857EE4, gt::ReturnKind::Void);
GT_DECOMP(0x08A83160u, gt::game::func_08A83160, gt::ReturnKind::Void);
GT_DECOMP(0x08A867C8u, gt::game::func_08A867C8, gt::ReturnKind::Void);
GT_DECOMP(0x08A6061Cu, gt::game::func_08A6061C, gt::ReturnKind::Void);

namespace gt::game {

// func_08B100D0(out, a, b, flag) -> out: the 60-byte record func_08B0F4E0(a, b, a zeroed 16-byte key, flag)
// fills.
void func_08B100D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    for (std::uint32_t at = 0u; at < 16u; at += 4u) rt.memory().store32(frame.at(at), 0u);
    (void)call_guest(rt, ctx, 0x08B0F4E0u, {frame.at(16u), ctx.gpr[5], ctx.gpr[6], frame.at(0u), ctx.gpr[7] & 0xFFu});
    for (std::uint32_t i = 0u; i < 60u; i += 4u) rt.memory().store32(out + i, word(rt, frame.at(16u) + i));
    ctx.gpr[2] = out;
}

// func_089C5BB8(x, node): registers the node's handle (func_08A7BDBC in a holder) for x in the registry
// (func_08A9DD14 / func_08A9D890), then func_089C4EFC(node).
void func_089C5BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t x = ctx.gpr[4];
    const std::uint32_t node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    rt.memory().store32(frame.at(4u), call_guest(rt, ctx, 0x08A7BDBCu, {node}));
    (void)call_guest(rt, ctx, 0x08A7C0E0u, {frame.at(8u), frame.at(4u)});
    (void)call_guest(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
    const std::uint32_t registry = word(rt, frame.at(0u));
    null_check(rt, ctx, registry, 0x08CA6398u);
    (void)call_guest(rt, ctx, 0x08A9D890u, {registry, x, frame.at(8u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    (void)call_guest(rt, ctx, 0x089C4EFCu, {node});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(8u)});
}

// func_089BDF98(this, visitor): a string property made a value (func_08A69654) stored at +0x58
// (func_08A6A23C).
void func_089BDF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    visit_string(rt, ctx, frame.at(8u), frame.at(12u));
    (void)call_guest(rt, ctx, 0x08A69654u, {frame.at(4u), frame.at(8u)});
    (void)call_guest(rt, ctx, 0x08A6A23Cu, {self + 88u, frame.at(4u)});
    (void)call_guest(rt, ctx, 0x08A69D68u, {frame.at(4u)});
    release_string(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace gt::game

// func_08B100D0 reaches kernel imports the isolated run can't replay (not comparable in all 25 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B100D0u, gt::game::func_08B100D0, gt::ReturnKind::Word);
// func_089C5BB8 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5BB8u, gt::game::func_089C5BB8, gt::ReturnKind::Void);
GT_DECOMP(0x089BDF98u, gt::game::func_089BDF98, gt::ReturnKind::Void);

// --- batch 53 ---

namespace gt::game {
namespace {

// The gear-mode query of func_088C7734 / func_088C77B4: for kind `first`, 6 when allowed (virtual +0x18);
// for kinds `first` and 6, `second` when allowed; else -1.
void gear_mode(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t kind = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (kind != first && kind != 6u) return;
    GuestFrame frame(ctx, 0x10u);
    if (kind == first && call_guest(rt, ctx, method_of(rt, self, 24u), {self, 6u}) != 0u) {
        ctx.gpr[2] = 6u;
        return;
    }
    if (call_guest(rt, ctx, method_of(rt, self, 24u), {self, second}) != 0u) ctx.gpr[2] = second;
}

// The script-call pattern of func_08A3B540 / func_08A3B428: for n > 0, `apply` gets the object
// func_08A3A9D0 gives and the held object.
template <typename Apply>
void with_call_target(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, Apply apply) {
    const std::uint32_t holder = ctx.gpr[7];
    if (static_cast<std::int32_t>(ctx.gpr[6]) <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A3A9D0u, {frame.at(0u), ctx.gpr[5], ctx.gpr[6], holder});
    const std::uint32_t target = word(rt, frame.at(0u));
    null_check(rt, ctx, target, 0x08CAD544u);
    const std::uint32_t object = word(rt, holder);
    null_check(rt, ctx, object, 0x08CAD518u);
    apply(target, object);
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// The script setting of func_0884DF90 and its siblings: the target `make` gives (`convert` of it); with
// n > 0 `set`(target, the held object's virtual +0x3C, as a bool when `as_bool`), else out = func_08A85B1C
// of `get`(target). The made object sits at sp + `slot` (n > 0) or sp + 4.
struct TargetSetting {
    std::uint32_t make, convert, target_message, held_message, get, set;
    bool as_bool;
    std::uint32_t slot;
};

void target_setting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const TargetSetting &setting) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t n = ctx.gpr[6], holder = ctx.gpr[7];
    const bool assign = static_cast<std::int32_t>(n) > 0;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t made = frame.at(assign ? setting.slot : 4u);
    (void)call_guest(rt, ctx, setting.make, {made, ctx.gpr[5], n, holder});
    const std::uint32_t object = word(rt, made);
    null_check(rt, ctx, object, setting.target_message);
    const std::uint32_t target = call_guest(rt, ctx, setting.convert, {object});
    (void)call_guest(rt, ctx, kReleaseLocal, {made});
    if (assign) {
        const std::uint32_t held = word(rt, holder);
        null_check(rt, ctx, held, setting.held_message);
        const std::uint32_t value = call_guest(rt, ctx, method_of(rt, held, 60u), {held});
        ctx.gpr[2] = call_guest(rt, ctx, setting.set, {target, setting.as_bool ? (value != 0u ? 1u : 0u) : value});
        return;
    }
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(0u), call_guest(rt, ctx, setting.get, {target})});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// target_setting over the targets of func_0884D660 (func_0884D3D8).
void setting_of_0884D660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t get, std::uint32_t set, bool as_bool) {
    target_setting(rt, ctx, {0x0884D660u, 0x0884D3D8u, 0x08C9D198u, 0x08C9D158u, get, set, as_bool, 4u});
}

} // namespace

// func_08A3B540(_, a, n, holder): func_08A3A338(target, the held object's byte (virtual +0x30)) for n > 0
// (with_call_target).
void func_08A3B540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    with_call_target(rt, ctx, [&](std::uint32_t target, std::uint32_t object) {
        const std::uint32_t value = gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 48u), {object}) & 0xFFu;
        (void)call_guest(rt, ctx, 0x08A3A338u, {target, value});
    });
}

// func_08A3B428(_, a, n, holder): func_08A3A330(target, the held object's float (virtual +0x54)).
void func_08A3B428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    with_call_target(rt, ctx, [&](std::uint32_t target, std::uint32_t object) {
        const float value = gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 84u), {object}, {}).f0;
        (void)call_guest(rt, ctx, 0x08A3A330u, {target}, {value});
    });
}

// func_08B2EE2C(this): stops a voice — kind 1 (+0x0) closes its handle +0x10 (func_08C7A8D0, then
// func_08C7A8C8); kind 2 with the playing flag +0x4 stops +0xC (func_08C7B1E0) and clears the flag.
void func_08B2EE2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t kind = word(rt, self);
    if (kind == 1u) {
        const std::uint32_t handle = word(rt, self + 16u);
        if (handle == 0u) return;
        {
            GuestFrame frame(ctx, 0x10u);
            (void)call_guest(rt, ctx, 0x08C7A8D0u, {handle, 0u, 0u, 0u, 0u});
        }
        tail_call(ctx, 0x08C7A8C8u, {word(rt, self + 16u)});
        return;
    }
    if (kind != 2u) return;
    if (rt.memory().load8(self + 4u) != 0u) {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08C7B1E0u, {word(rt, self + 12u)});
    }
    rt.memory().store8(self + 4u, 0u);
}

// func_089B17B8(this): func_089B17AC, then the resets func_089B0044, func_089AB008, func_089B05F8,
// func_089B08E4, func_089AFF3C and func_089B0284, each with 0.
void func_089B17B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x089B17ACu, {self});
        for (const std::uint32_t reset : {0x089B0044u, 0x089AB008u, 0x089B05F8u, 0x089B08E4u, 0x089AFF3Cu})
            (void)call_guest(rt, ctx, reset, {self, 0u});
    }
    tail_call(ctx, 0x089B0284u, {self, 0u});
}

// func_08B0C5C0(a, b, long long c) -> the 64-bit answer of the object func_08B0C43C finds (virtual +0x88 with
// a, b, c); -1 without one.
void func_08B0C5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    const std::uint32_t low = ctx.gpr[6], high = ctx.gpr[7];
    std::uint32_t object;
    {
        GuestFrame frame(ctx, 0x20u);
        object = call_guest(rt, ctx, 0x08B0C43Cu, {a, b, low, high});
    }
    if (object == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        ctx.gpr[3] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = word(rt, object);  // v1 = the vtable at the jr
    tail_call(ctx, method_of(rt, object, 136u), {object, a, b, high, low, high});
}

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
GT_DECOMP(0x08A3B540u, gt::game::func_08A3B540, gt::ReturnKind::Void);
GT_DECOMP(0x08A3B428u, gt::game::func_08A3B428, gt::ReturnKind::Void);
// func_08B2EE2C reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2EE2Cu, gt::game::func_08B2EE2C, gt::ReturnKind::Void);
// func_08AEFC14 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// func_089B17B8 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089B17B8u, gt::game::func_089B17B8, gt::ReturnKind::Void);
GT_DECOMP(0x08B0C5C0u, gt::game::func_08B0C5C0, gt::ReturnKind::DoubleWord);
// --- batch 54 ---

namespace gt::game {

namespace {

// The script event of func_089BC2CC and its siblings: when this widget's script has a handler for the event
// `name` (func_08A7BFD0 finds it), it is called (virtual +0xCC) with x wrapped (`wrap`) as the first of
// `arguments` values (1 or 2, the rest empty).
void fire_script_event(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t name, std::uint32_t wrap, std::uint32_t arguments) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    const std::uint32_t handler = ctx.gpr[29] + 12u, key = ctx.gpr[29] + 8u;
    (void)call_guest(rt, ctx, 0x08A76AA0u, {handler});
    (void)call_guest(rt, ctx, 0x08A69B3Cu, {key, name});
    (void)call_guest(rt, ctx, 0x08A7BFD0u, {self, handler, key});
    (void)call_guest(rt, ctx, 0x08A69D68u, {key});
    if (word(rt, handler) != 0u) {
        const std::uint32_t result = ctx.gpr[29] + 16u, values = ctx.gpr[29] + 20u, made = ctx.gpr[29] + 4u;
        (void)call_guest(rt, ctx, 0x08A76AA0u, {result});
        for (std::uint32_t k = 0u; k < arguments; ++k) (void)call_guest(rt, ctx, 0x08A76AA0u, {values + 4u * k});
        rt.memory().store32(ctx.gpr[29], x);
        (void)call_guest(rt, ctx, wrap, {made, ctx.gpr[29]});
        (void)call_guest(rt, ctx, kAssignSmart, {values, word(rt, made)});
        (void)call_guest(rt, ctx, kReleaseLocal, {made});
        const std::uint32_t object = word(rt, handler);
        null_check(rt, ctx, object, 0x08CA5CA8u);
        (void)call_guest(rt, ctx, method_of(rt, object, 204u), {object, result, 1u, values});
        for (std::uint32_t k = arguments; k-- > 0u;) (void)call_guest(rt, ctx, kReleaseLocal, {values + 4u * k});
        (void)call_guest(rt, ctx, kReleaseLocal, {result});
    }
    (void)call_guest(rt, ctx, kReleaseLocal, {handler});
}

// Every item (+0x54 chain) of every group (+0x18 chain from +0x44, items from +0xC) gets its virtual `slot`(x).
void for_each_item(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t slot, std::uint32_t x) {
    for (std::uint32_t group = word(rt, self + 68u); group != 0u; group = word(rt, group + 24u))
        for (std::uint32_t item = word(rt, group + 12u); item != 0u; item = word(rt, item + 84u))
            (void)call_guest(rt, ctx, method_of(rt, item, slot), {item, x});
}

// The widget state change of func_089BC2CC and its siblings, on the flag `bit` of +0x60. Entering (when
// clear): set it, this's virtual `own`(x), the items' virtual `items`(x), then the script event when the
// script flag (0x4) is on. Leaving (when set): the script event first, the items, then clear it and `own`.
void widget_state(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned bit, bool entering, std::uint32_t own,
                  std::uint32_t items, std::uint32_t name, std::uint32_t wrap, std::uint32_t arguments, std::uint32_t frame_size) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, frame_size);
    const bool set = ((word(rt, self + 96u) >> bit) & 1u) != 0u;
    if (entering) {
        if (!set) {
            rt.memory().store32(self + 96u, word(rt, self + 96u) | (1u << bit));
            (void)call_guest(rt, ctx, method_of(rt, self, own), {self, x});
        }
        for_each_item(rt, ctx, self, items, x);
        if (!set && (word(rt, self + 96u) & 4u) != 0u) fire_script_event(rt, ctx, name, wrap, arguments);
        return;
    }
    if (set && (word(rt, self + 96u) & 4u) != 0u) fire_script_event(rt, ctx, name, wrap, arguments);
    for_each_item(rt, ctx, self, items, x);
    if (!set) return;
    rt.memory().store32(self + 96u, word(rt, self + 96u) & ~(1u << bit));
    (void)call_guest(rt, ctx, method_of(rt, self, own), {self, x});
}

// shared_ptr assignment: `to` takes `from`'s object (+0x0) and, when it differs, its control block (+0x4) —
// a use added to the new one, the old one's reference dropped (release_shared).
void assign_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t to, std::uint32_t from) {
    rt.memory().store32(to, word(rt, from));
    const std::uint32_t control = word(rt, from + 4u);
    if (control == word(rt, to + 4u)) return;
    if (control != 0u) rt.memory().store32(control + 4u, word(rt, control + 4u) + 1u);
    release_shared(rt, ctx, word(rt, to + 4u));
    rt.memory().store32(to + 4u, control);
}

} // namespace

// func_089BC2CC(this, x): the widget loads — flag 0x40, virtuals +0x140 / +0x158, the script event "onLoad"
// (0x08CA5D0C) with x wrapped by func_08977AE4.
void func_089BC2CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    widget_state(rt, ctx, 6u, true, 320u, 344u, 0x08CA5D0Cu, 0x08977AE4u, 1u, 0x40u);
}

// func_089BC460(this, x): the widget unloads — "onUnload" (0x08CA5D14, func_08977AE4), virtuals +0x15C /
// +0x144, flag 0x40.
void func_089BC460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    widget_state(rt, ctx, 6u, false, 324u, 348u, 0x08CA5D14u, 0x08977AE4u, 1u, 0x40u);
}

// func_089BC120(this, x): the widget is destroyed — "onDestroy" (0x08CA5D00, func_08A76AAC), virtuals
// +0x154 / +0x13C, flag 0x20.
void func_089BC120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    widget_state(rt, ctx, 5u, false, 316u, 340u, 0x08CA5D00u, 0x08A76AACu, 1u, 0x40u);
}

// func_089BC60C(this, x): the widget is finalized — "onFinalize" (0x08CA5D20, func_08A76AAC, two arguments),
// virtuals +0x164 / +0x14C, flag 0x80.
void func_089BC60C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    widget_state(rt, ctx, 7u, false, 332u, 356u, 0x08CA5D20u, 0x08A76AACu, 2u, 0x50u);
}

// func_089BD330(this, x): the widget initializes — the first time (flag 0x80 of +0x60) the cached object
// +0x40 is released (func_08A5B930) and cleared and this's virtual +0x148(x) runs; the items' virtual
// +0x160(x); then, the first time and with the script flag, the script event "onInitialize" (0x08CA5DAC)
// with x wrapped by func_08A76AAC.
void func_089BD330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const bool set = ((word(rt, self + 96u) >> 7) & 1u) != 0u;
    if (!set) {
        rt.memory().store32(self + 96u, word(rt, self + 96u) | 128u);
        const std::uint32_t cached = word(rt, self + 64u);
        if (cached != 0u) (void)call_guest(rt, ctx, 0x08A5B930u, {cached});
        rt.memory().store32(self + 64u, 0u);
        (void)call_guest(rt, ctx, method_of(rt, self, 328u), {self, x});
    }
    for_each_item(rt, ctx, self, 352u, x);
    if (!set && (word(rt, self + 96u) & 4u) != 0u) fire_script_event(rt, ctx, 0x08CA5DACu, 0x08A76AACu, 1u);
}

namespace {

// func_088965B8 / func_08896608: `first`(this, flag), then `second`(a copy of the 8 bytes +0x58, flag).
void pair_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, first, {self, flag});
    rt.memory().store32(frame.at(0u), word(rt, self + 88u));
    rt.memory().store32(frame.at(4u), word(rt, self + 92u));
    ctx.gpr[2] = call_guest(rt, ctx, second, {frame.at(0u), flag});
}

} // namespace

} // namespace gt::game

GT_DECOMP(0x089BC2CCu, gt::game::func_089BC2CC, gt::ReturnKind::Void);
GT_DECOMP(0x089BC460u, gt::game::func_089BC460, gt::ReturnKind::Void);
GT_DECOMP(0x089BC120u, gt::game::func_089BC120, gt::ReturnKind::Void);
GT_DECOMP(0x089BC60Cu, gt::game::func_089BC60C, gt::ReturnKind::Void);
GT_DECOMP(0x089BD330u, gt::game::func_089BD330, gt::ReturnKind::Void);

namespace gt::game {
namespace {

// A word setting of the object `make(&t, a, mode, holder)` gives (null-checked with `owner_message`), at
// `offset`: in get mode it goes into out as an int value (func_08A85B1C) or a float value (func_08A87EEC);
// in set mode it is replaced by the held object's (null-checked with `held_message`) virtual +0x3C, or
// +0x54 for a float.
void member_setting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool get, std::uint32_t make,
                    std::uint32_t owner_message, std::uint32_t held_message, std::uint32_t offset, bool is_float) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (get) {
        (void)call_guest(rt, ctx, make, {frame.at(4u), ctx.gpr[5], ctx.gpr[6], holder});
        const std::uint32_t owner = word(rt, frame.at(4u));
        null_check(rt, ctx, owner, owner_message);
        if (is_float)
            (void)call_guest(rt, ctx, 0x08A87EECu, {frame.at(8u)}, {float_at(rt, owner + offset)});
        else
            (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(8u), word(rt, owner + offset)});
        if (out != frame.at(8u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(8u))});
        (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(8u)});
        ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
        return;
    }
    (void)call_guest(rt, ctx, make, {frame.at(0u), ctx.gpr[5], ctx.gpr[6], holder});
    const std::uint32_t owner = word(rt, frame.at(0u));
    null_check(rt, ctx, owner, owner_message);
    const std::uint32_t held = word(rt, holder);
    null_check(rt, ctx, held, held_message);
    const GuestResult value = call_guest(rt, ctx, method_of(rt, held, is_float ? 84u : 60u), {held}, {});
    rt.memory().store32(owner + offset, is_float ? std::bit_cast<std::uint32_t>(value.f0) : value.v0);
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// func_089F30A0 and its siblings (this, const string *path): the path string at this + `offset` is assigned
// (func_08B855E0), the value at offset + 0x20 reset to the null value (reset_value_e4c14) and bit 7 of +0x60
// cleared.
void path_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t path = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08B855E0u, {self + offset, path});
    reset_value_e4c14(rt, ctx, self, offset + 32u, frame.at(0u));
    rt.memory().store32(self + 96u, word(rt, self + 96u) & ~0x80u);
}

// A path property (path_property) handed to `setter(this, &path)`.
void path_to_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t setter) {
    const std::uint32_t self = ctx.gpr[4];
    path_property(rt, ctx, [&](std::uint32_t path) { (void)call_guest(rt, ctx, setter, {self, path}); });
}

} // namespace

// Path properties handed to their setter (path_to_setter): func_089F46E4 (func_089F30A0), func_089F5098
// (func_089F3038), func_089F4F4C (func_089F2FD0), func_089F4B68 (func_089F2E98), func_089F4A1C
// (func_089F2E30), func_089F48D0 (func_089F2DC8).
void func_089F46E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F30A0u); }
void func_089F5098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F3038u); }
void func_089F4F4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F2FD0u); }
void func_089F4B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F2E98u); }
void func_089F4A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F2E30u); }
void func_089F48D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { path_to_setter(rt, ctx, 0x089F2DC8u); }

// func_08A6069C(this, holder *out, _, holder): out = func_08A5FA8C of this's +0x14 or'ed with the held
// object's virtual +0x4C.
void func_08A6069C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    held_value_op(rt, ctx, 0x08CB00F8u, 0x08A5FA8Cu, [](std::uint32_t a, std::uint32_t b) { return a | b; });
}

} // namespace gt::game

GT_DECOMP(0x089F46E4u, gt::game::func_089F46E4, gt::ReturnKind::Void);
GT_DECOMP(0x089F5098u, gt::game::func_089F5098, gt::ReturnKind::Void);
GT_DECOMP(0x089F4F4Cu, gt::game::func_089F4F4C, gt::ReturnKind::Void);
GT_DECOMP(0x089F4B68u, gt::game::func_089F4B68, gt::ReturnKind::Void);
GT_DECOMP(0x089F4A1Cu, gt::game::func_089F4A1C, gt::ReturnKind::Void);
GT_DECOMP(0x089F48D0u, gt::game::func_089F48D0, gt::ReturnKind::Void);
GT_DECOMP(0x08A6069Cu, gt::game::func_08A6069C, gt::ReturnKind::Void);
// func_08AEFC74 reaches kernel imports the isolated run can't replay (not comparable in all 8 cases),
// so the gate can't check it.
// --- batch 55 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kEventTable = 0x08CDD244u;  // 24-byte entries: +0x4 word, +0x8 kind, +0x10 flag

// Stores `value` as a byte at the object (+0x0)'s `offset`.
void object0_byte(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t offset, std::uint32_t value) {
    rt.memory().store8(word(rt, self) + offset, value);
}

} // namespace

} // namespace gt::game


namespace gt::game {

// func_0889D610(block): re-bases a block that moved — its self pointer (+0x4) becomes the block and the two
// inner pointers +0x10 / +0x14 (when set) move by the same delta; the first is fixed up further by
// func_0889D338(it, delta, 0).
void func_0889D610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t block = ctx.gpr[4];
    const std::uint32_t delta = block - word(rt, block + 4u);
    const std::uint32_t first = word(rt, block + 16u);
    rt.memory().store32(block + 4u, block);
    GuestFrame frame(ctx, 0x10u);
    if (first != 0u) {
        rt.memory().store32(block + 16u, first + delta);
        (void)call_guest(rt, ctx, 0x0889D338u, {first + delta, delta, 0u});
    }
    const std::uint32_t second = word(rt, block + 20u);
    if (second != 0u) rt.memory().store32(block + 20u, second + delta);
}

namespace {

// The holder pattern of func_08897B8C: out = a new object (operator new, built by `construct` on object +
// `construct_offset`) with a function-local static (guard, object, vtable) beside it (+0x4).
void make_with_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size,
                      std::uint32_t construct, std::uint32_t construct_offset, std::uint32_t guard,
                      std::uint32_t static_object, std::uint32_t vtable) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t object = call_guest(rt, ctx, 0x08B62344u, {size});
    (void)call_guest(rt, ctx, construct, {object + construct_offset});
    rt.memory().store32(out, object);
    if (rt.memory().load8(guard) == 0u && call_guest(rt, ctx, kGuardAcquire, {guard}) != 0u) {
        rt.memory().store32(static_object, vtable);
        (void)call_guest(rt, ctx, kGuardRelease, {guard});
    }
    rt.memory().store32(out + 4u, static_object);
}

} // namespace

} // namespace gt::game

GT_DECOMP(0x0889D610u, gt::game::func_0889D610, gt::ReturnKind::Void);

// --- batch 56 ---

namespace gt::game {
namespace {

// The words 0..n-1 (stride 4) of the object at `from` copied to `to`.
void copy_block(psprecomp::Runtime &rt, std::uint32_t to, std::uint32_t from, std::uint32_t bytes) {
    for (std::uint32_t offset = 0u; offset < bytes; offset += 4u) rt.memory().store32(to + offset, word(rt, from + offset));
}

// `target(object at +0x1E4 of this, other's +0x1E4 or 0)`: the three variants of func_088A4570.
std::uint32_t forward_pair_484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + 484u);
    if (object == 0u) return 0u;
    const std::uint32_t other = ctx.gpr[5] == 0u ? 0u : word(rt, ctx.gpr[5] + 484u);
    GuestFrame frame(ctx, 0x10u);
    return call_guest(rt, ctx, target, {object, other});
}

// Calls virtual +0x8 of every object in the chain of {next, object} nodes starting at the word `head`.
void walk_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t head) {
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t node = word(rt, head); node != 0u; node = word(rt, node)) {
        const std::uint32_t object = word(rt, node + 4u);
        (void)call_guest(rt, ctx, method_of(rt, object, 8u), {object});
    }
}

// A constructor whose base runs first: `base(this)`, then the vtable and the tail call (when given).
void base_then_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t vtable,
                      std::uint32_t tail) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, base, {self});
    }
    rt.memory().store32(self, vtable);
    if (tail != 0u) tail_call(ctx, tail, {self});
}

} // namespace

// func_089214F0(this, a, b, flag): base func_08925FE4(this, a), vtable 0x08CC6000, +0x8 = b, the members +0xC..+0x27
// and +0x1C..+0x2B cleared, byte +0x35 = flag, +0x2C = 5.0, +0x30 = 50.0, byte +0x34 = 0.
void func_089214F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], b = ctx.gpr[6], flag = ctx.gpr[7] & 255u;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08925FE4u, {self, ctx.gpr[5], b, ctx.gpr[7]});
    }
    rt.memory().store32(self, 0x08CC6000u);
    rt.memory().store32(self + 8u, b);
    for (const std::uint32_t offset : {12u, 24u, 16u, 20u, 28u, 40u, 32u, 36u}) rt.memory().store32(self + offset, 0u);
    rt.memory().store8(self + 53u, flag);
    rt.memory().store32(self + 44u, 0x40A00000u);
    rt.memory().store32(self + 48u, 0x42480000u);
    rt.memory().store8(self + 52u, 0u);
}

// func_088D09E8(this) -> whether +0x78 equals +0x7C and isn't 0x481907FF.
void func_088D09E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t low = word(rt, ctx.gpr[4] + 120u), high = word(rt, ctx.gpr[4] + 124u);
    ctx.gpr[2] = (low == high && low != 0x481907FFu) ? 1u : 0u;
}

// func_088D0674(this): func_088D04FC(this + 0x98, this + 0x88), then func_088D04F0(this + 0x88) (tail call).
void func_088D0674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x088D04FCu, {self + 152u, self + 136u});
    }
    tail_call(ctx, 0x088D04F0u, {self + 136u});
}


// func_08B2ECAC(a, b, c) -> the first word of func_08B2EBE4(0x08B2E930, &{_, a, b, c}) fills.
void func_08B2ECAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store32(frame.at(4u), ctx.gpr[4]);
    rt.memory().store32(frame.at(8u), ctx.gpr[5]);
    rt.memory().store32(frame.at(12u), ctx.gpr[6]);
    (void)call_guest(rt, ctx, 0x08B2EBE4u, {0x08B2E930u, frame.at(0u), ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = word(rt, frame.at(0u));
}

// func_08ACE9DC(this, i, v): record i (236 bytes): once (byte +0x41D), +0x3E0 = v, then func_08ACE96C(this,
// &record's +0x334) (tail call).
void func_08ACE9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t record = ctx.gpr[4] + ctx.gpr[5] * 236u;
    if (rt.memory().load8(record + 1053u) != 0u) return;
    rt.memory().store8(record + 1053u, 1u);
    rt.memory().store32(record + 992u, ctx.gpr[6]);
    tail_call(ctx, 0x08ACE96Cu, {ctx.gpr[4], record + 820u});
}

// func_08ACB500(this): func_08ACB4F8(this), then the virtual +0x0 of the object +0x4 (with the word +0x0) when
// set, and both members cleared. func_08894028(this): the same without the first call.
void func_08ACB500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08ACB4F8u, {self});
    const std::uint32_t object = word(rt, self + 4u);
    if (object == 0u) return;
    (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 0u), {object, word(rt, self)});
    rt.memory().store32(self, 0u);
    rt.memory().store32(self + 4u, 0u);
}
// func_08AC0194(this): vtable 0x08CD6450, func_08AC00D8(this), then func_08B28BE0(this + 4) (tail call).
void func_08AC0194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, 0x08CD6450u);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08AC00D8u, {self});
    }
    tail_call(ctx, 0x08B28BE0u, {self + 4u});
}

// func_08ABBAE0(holder) -> the virtual +0x18 of the object *holder, 0 for a null holder or object.
void func_08ABBAE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0u;
    if (ctx.gpr[4] == 0u) return;
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    if (object == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 24u), {object});
}

// func_088D43E4(this): func_088D43A8(this), +0x7C = -1, +0x84 = 0, bytes +0x80 = +0x81 = 0.
void func_088D43E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x088D43A8u, {self});
    }
    rt.memory().store32(self + 124u, 0xFFFFFFFFu);
    rt.memory().store32(self + 132u, 0u);
    rt.memory().store8(self + 128u, 0u);
    rt.memory().store8(self + 129u, 0u);
}

// func_0889406C(this): clears the 36 bytes of the object +0x0.
void func_0889406C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    rt.memory().store32(object + 32u, 0u);
    for (std::uint32_t offset = 0u; offset < 32u; offset += 4u) rt.memory().store32(object + offset, 0u);
}

// func_08B2E250(): the global 0x08D68D84 = func_08B1B96C(a local {vtable 0x08B2E230, 0}, 0, 1).
void func_08B2E250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store32(frame.at(0u), 0x08B2E230u);
    rt.memory().store32(frame.at(4u), 0u);
    rt.memory().store32(0x08D68D84u, call_guest(rt, ctx, 0x08B1B96Cu, {frame.at(0u), 0u, 1u}));
}

} // namespace gt::game

GT_DECOMP(0x089214F0u, gt::game::func_089214F0, gt::ReturnKind::Void);
// func_08927440 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// func_088D09E8 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D09E8u, gt::game::func_088D09E8, gt::ReturnKind::Word);
// func_088D0674 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D0674u, gt::game::func_088D0674, gt::ReturnKind::Void);
// func_08B2ECAC reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2ECACu, gt::game::func_08B2ECAC, gt::ReturnKind::Word);
// func_08ACE9DC reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACE9DCu, gt::game::func_08ACE9DC, gt::ReturnKind::Void);
// func_08ACB500 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACB500u, gt::game::func_08ACB500, gt::ReturnKind::Void);
// func_08AC0194 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08AC0194u, gt::game::func_08AC0194, gt::ReturnKind::Void);
// func_08ABBAE0 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ABBAE0u, gt::game::func_08ABBAE0, gt::ReturnKind::Word);
GT_DECOMP(0x088D43E4u, gt::game::func_088D43E4, gt::ReturnKind::Void);
GT_DECOMP(0x0889406Cu, gt::game::func_0889406C, gt::ReturnKind::Void);
// func_08B2E250 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2E250u, gt::game::func_08B2E250, gt::ReturnKind::Void);

// --- batch 57 ---

namespace gt::game {
namespace {

// Pushes the node at `node` of the object `self` on the intrusive list whose head is the word `head`: the node's
// +0x4 = self, its +0x0 = the old head, then head = node.
void push_list_node(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t node, std::uint32_t head) {
    const std::uint32_t old = word(rt, head);
    rt.memory().store32(node + 4u, self);
    rt.memory().store32(node, old);
    rt.memory().store32(head, node);
}

// A constructor that only takes the vtable and pushes its node (+0x4) on a global list.
void list_constructor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t head) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    push_list_node(rt, self, self + 4u, head);
}

// Function-local statics: `*slot` = func_08A9212C() (returned too).
void static_init_store(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A9212Cu, {});
    rt.memory().store32(slot, ctx.gpr[2]);
}

// `*slot` = func_08B1D7F0(a, b) the first time (while the word is 0).
void init_once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t a, std::uint32_t b) {
    ctx.gpr[2] = word(rt, slot);  // v0 ends as the word, or as the lookup's result
    if (ctx.gpr[2] != 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B1D7F0u, {a, b});
    rt.memory().store32(slot, ctx.gpr[2]);
}

// A virtual call (`method_of`) on every object of the chain {next, object} that starts at the word `head`.
void call_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t head, std::uint32_t slot, bool with_x) {
    const std::uint32_t x = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    for (std::uint32_t node = word(rt, head); node != 0u; node = word(rt, node)) {
        const std::uint32_t object = word(rt, node + 4u);
        if (with_x)
            (void)call_guest(rt, ctx, method_of(rt, object, slot), {object, x});
        else
            (void)call_guest(rt, ctx, method_of(rt, object, slot), {object});
    }
}

// A swap of a global with the argument: returns the old value.
void swap_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    ctx.gpr[2] = word(rt, slot);
    rt.memory().store32(slot, ctx.gpr[4]);
}

} // namespace

// func_08B2B918(this, x): +0x28 = 1; func_08B3A410(&{a, b}, x, 4) fills a pair; +0x38 = 0, +0x34 = b, +0x44 = a + b,
// +0x2C = a, +0x30 = b, +0x3C = a, +0x40 = +0x48 = +0x4C = 0.
void func_08B2B918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self + 40u, 1u);
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08B3A410u, {frame.at(0u), ctx.gpr[5], 4u});
    const std::uint32_t a = word(rt, frame.at(0u)), b = word(rt, frame.at(4u));
    rt.memory().store32(self + 56u, 0u);
    rt.memory().store32(self + 52u, b);
    rt.memory().store32(self + 68u, a + b);
    rt.memory().store32(self + 44u, a);
    rt.memory().store32(self + 48u, b);
    rt.memory().store32(self + 60u, a);
    rt.memory().store32(self + 64u, 0u);
    rt.memory().store32(self + 72u, 0u);
    rt.memory().store32(self + 76u, 0u);
}

// func_08B1C3E4(a, b): func_08B1C590(0x08D68A50, b, a, b) (tail call).
void func_08B1C3E4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    tail_call(ctx, 0x08B1C590u, {0x08D68A50u, b, a, b});
}

// func_08B1A8E4(this, a, b): the node this itself pushed on the list at 0x08D773DC, +0xC = b, +0x8 = a.
void func_08B1A8E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    push_list_node(rt, self, self, 0x08D773DCu);
    rt.memory().store32(self + 12u, ctx.gpr[6]);
    rt.memory().store32(self + 8u, ctx.gpr[5]);
}
// func_08B1A8E4 with other constants:
void func_08B2DC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    push_list_node(rt, self, self, 0x08D773F8u);
    rt.memory().store32(self + 12u, ctx.gpr[6]);
    rt.memory().store32(self + 8u, ctx.gpr[5]);
}

// func_08AF12D0(this, a, b, c): the bytes +0x311, +0x312, +0x313 of the object +0x4 = a, b, c.
void func_08AF12D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(word(rt, ctx.gpr[4] + 4u) + 785u, ctx.gpr[5] & 255u);
    rt.memory().store8(word(rt, ctx.gpr[4] + 4u) + 786u, ctx.gpr[6] & 255u);
    rt.memory().store8(word(rt, ctx.gpr[4] + 4u) + 787u, ctx.gpr[7] & 255u);
}

// func_08AD1D20(this, x) / func_08AB87F8 / func_08AB87E0: the float x stored in the object (+0x29C of this / +0x284 /
// +0x288 of the object +0x0).
void func_08AD1D20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(word(rt, ctx.gpr[4] + 668u), std::bit_cast<std::uint32_t>(ctx.fpr[12]));
}
void func_08AB87F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(word(rt, ctx.gpr[4]) + 644u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
}
void func_08AB87E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(word(rt, ctx.gpr[4]) + 648u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
}

// func_08AD0974(): func_08B2E98C() (tail call).
void func_08AD0974(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B2E98Cu, {}); }

// func_08AD08A4(): func_08B2F060(), then the virtual +0x20 of the object at 0x08CFFAAC (tail call).
void func_08AD08A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B2F060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    const std::uint32_t object = word(rt, 0x08CFFAACu);
    tail_call(ctx, method_of(rt, object, 32u), {object});
}

// func_08ACEFD4(this): func_08B5A344(0), func_08AF4EA8(this + 0xFC), then func_08B599E0(1) (tail call).
void func_08ACEFD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B5A344u, {0u});
        (void)call_guest(rt, ctx, 0x08AF4EA8u, {self + 252u});
    }
    tail_call(ctx, 0x08B599E0u, {1u});
}

// func_08ACAFDC / func_08ACAFCC(this): func_08ACAC58 / func_08ACA4F4(the word +0x0) (tail call).
void func_08ACAFDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08ACAC58u, {word(rt, ctx.gpr[4])}); }
void func_08ACAFCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08ACA4F4u, {word(rt, ctx.gpr[4])}); }

// func_08AC858C(this, v): func_08AB9BF4(this), +0x18 = v, vtable 0x08CD67A0.
void func_08AC858C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08AB9BF4u, {self, value, ctx.gpr[6], ctx.gpr[7]});
    }
    rt.memory().store32(self + 24u, value);
    rt.memory().store32(self, 0x08CD67A0u);
}

// func_08AC4398(): unless the global 0x08CFFCB0 is set, a new 8-byte object (func_08B62344), constructed
// (func_08AC42FC), becomes the global and func_08AC3308 runs on it (tail call).
void func_08AC4398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (word(rt, 0x08CFFCB0u) != 0u) return;
    std::uint32_t object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call_guest(rt, ctx, 0x08B62344u, {8u});
        (void)call_guest(rt, ctx, 0x08AC42FCu, {object});
        rt.memory().store32(0x08CFFCB0u, object);
    }
    tail_call(ctx, 0x08AC3308u, {object});
}

// func_08AC3308(this) -> func_08AC31B4(the word +0x0).
void func_08AC3308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08AC31B4u, {word(rt, ctx.gpr[4]), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// func_08AC0388(this): the virtuals +0xC(this) and +0x10(this, vtable), func_08B15B10(the object +0x8, this + 0x10, -1),
// then the virtual +0x8 of the object +0x8 (tail call).
void func_08AC0388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, method_of(rt, self, 12u), {self});
        (void)call_guest(rt, ctx, method_of(rt, self, 16u), {self, word(rt, self)});
        (void)call_guest(rt, ctx, 0x08B15B10u, {word(rt, self + 8u), self + 16u, 0xFFFFFFFFu});
    }
    const std::uint32_t object = word(rt, self + 8u);
    tail_call(ctx, method_of(rt, object, 8u), {object});
}

// func_08ABCC1C(holder): the virtual +0x28 of the object *holder (with the holder in a1) when both are set (tail call).
void func_08ABCC1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4];
    ctx.gpr[5] = holder;
    if (holder == 0u) return;
    const std::uint32_t object = word(rt, holder);
    if (object == 0u) return;
    tail_call(ctx, method_of(rt, object, 40u), {object});
}

// func_08A5176C(this): func_08B2E924(...), then func_08A5159C(this) (tail call).
void func_08A5176C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B2E924u, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, 0x08A5159Cu, {self});
}

// func_08A14FF0(): a holder made by func_08A14610 (func_08A5BB7C(message) when its object is null), func_08A14D94(object),
// the holder released (func_08A5B9EC).
void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A14610u, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CA9A6Cu});
    (void)call_guest(rt, ctx, 0x08A14D94u, {object});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace gt::game

GT_DECOMP(0x08B2B918u, gt::game::func_08B2B918, gt::ReturnKind::Void);
// func_08B1C3E4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B1C3E4u, gt::game::func_08B1C3E4, gt::ReturnKind::Void);
GT_DECOMP(0x08B1A8E4u, gt::game::func_08B1A8E4, gt::ReturnKind::Void);
GT_DECOMP(0x08B2DC78u, gt::game::func_08B2DC78, gt::ReturnKind::Void);
GT_DECOMP(0x08AF12D0u, gt::game::func_08AF12D0, gt::ReturnKind::Void);
GT_DECOMP(0x08AD1D20u, gt::game::func_08AD1D20, gt::ReturnKind::Void);
GT_DECOMP(0x08AB87F8u, gt::game::func_08AB87F8, gt::ReturnKind::Void);
GT_DECOMP(0x08AB87E0u, gt::game::func_08AB87E0, gt::ReturnKind::Void);
// func_08AD0974 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD0974u, gt::game::func_08AD0974, gt::ReturnKind::Void);
// func_08AD08A4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD08A4u, gt::game::func_08AD08A4, gt::ReturnKind::Void);
// func_08ACEFD4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEFD4u, gt::game::func_08ACEFD4, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceGeListEnQueue)
// func_08ACAFDC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFDCu, gt::game::func_08ACAFDC, gt::ReturnKind::Void);
// func_08ACAFCC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFCCu, gt::game::func_08ACAFCC, gt::ReturnKind::Void);
GT_DECOMP(0x08AC858Cu, gt::game::func_08AC858C, gt::ReturnKind::Void);
// func_08AC4398 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC4398u, gt::game::func_08AC4398, gt::ReturnKind::Void);
// func_08AC3308 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC3308u, gt::game::func_08AC3308, gt::ReturnKind::Word);
// func_08AC0388 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0388u, gt::game::func_08AC0388, gt::ReturnKind::Void);
// func_08ABCC1C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABCC1Cu, gt::game::func_08ABCC1C, gt::ReturnKind::Void);
// func_08A5176C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A5176Cu, gt::game::func_08A5176C, gt::ReturnKind::Void);
// func_08A14FF0 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A14FF0u, gt::game::func_08A14FF0, gt::ReturnKind::Void);

// --- batch 58 ---

namespace gt::game {
namespace {

// A base-then-vtable constructor body: `base(this)` (given arguments passed through), the vtable, nothing else.
void base_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base) {
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, base, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// The struct func_08936584 fills from the key {a, b} of the object func_089363FC() returns: `fill` runs the call
// with a local of `frame_bytes` at the stack top.
void query_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key_a, std::uint32_t key_b,
                  const GuestFrame &frame) {
    const std::uint32_t registry = call_guest(rt, ctx, 0x089363FCu, {});
    (void)call_guest(rt, ctx, 0x08936584u, {registry, ctx.gpr[5], key_a, key_b, frame.at(0u)});
}

// Stores the float argument ($f12) at `address`.
void store_float_arg(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    rt.memory().store32(address, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
}

std::uint32_t load_unaligned32(psprecomp::Runtime &rt, std::uint32_t address) {
    return rt.memory().load8(address) | (rt.memory().load8(address + 1u) << 8) | (rt.memory().load8(address + 2u) << 16) |
           (rt.memory().load8(address + 3u) << 24);
}
void store_unaligned32(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    for (std::uint32_t k = 0u; k < 4u; ++k) rt.memory().store8(address + k, (value >> (8u * k)) & 255u);
}

} // namespace

// func_089B8C18(this, x): func_089B8BB4(this, x, node) for each node of the chain (next at +0x54) from the pointer +0xC.
void func_089B8C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[5];
    std::uint32_t node = word(rt, self + 12u);
    GuestFrame frame(ctx, 0x10u);
    while (node != 0u) {
        const std::uint32_t next = word(rt, node + 84u);
        (void)call_guest(rt, ctx, 0x089B8BB4u, {self, x, node});
        node = next;
    }
}

// func_089378D4(this, _, x): func_08936944(this, func_0893641C()), then func_089377C4(this, x) (tail call).
void func_089378D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t value = call_guest(rt, ctx, 0x0893641Cu, {});
        (void)call_guest(rt, ctx, 0x08936944u, {self, value});
    }
    tail_call(ctx, 0x089377C4u, {self, x});
}

// func_0892C8B8(x): func_08B20968(0x08CF2958, x) (tail call).
void func_0892C8B8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B20968u, {0x08CF2958u, ctx.gpr[4]}); }

// func_08927550(this, a, b): unless the byte +0x1FCF is set: +0x1FB8 = a, func_08927148(this, a), the virtual +0x18 of
// the object +0x1FA4 with b, and the byte +0x1FC5 = 1.
void func_08927550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a = ctx.gpr[5], b = ctx.gpr[6];
    if (rt.memory().load8(self + 8143u) != 0u) return;
    rt.memory().store32(self + 8120u, a);
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08927148u, {self, a, b, ctx.gpr[7]});
    const std::uint32_t object = word(rt, self + 8100u);
    (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 24u), {object, b});
    rt.memory().store8(self + 8133u, 1u);
}

// func_089272EC(this, ...): func_08925B70(this + 0x1FD4, ...) (tail call).
void func_089272EC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08925B70u, {ctx.gpr[4] + 8148u}); }

// func_0891FEF0(this): func_08926C2C(this), +0x248 = -1.
void func_0891FEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    base_call(rt, ctx, 0x08926C2Cu);
    rt.memory().store32(ctx.gpr[4] + 584u, 0xFFFFFFFFu);
}

// func_0891C840(this): func_08926C2C(this), then the members +0x1F8..+0x23F set (+0x210 = 1.0, the rest 0).
void func_0891C840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    base_call(rt, ctx, 0x08926C2Cu);
    rt.memory().store32(self + 512u, 0u);
    rt.memory().store32(self + 508u, 0u);
    rt.memory().store32(self + 524u, 0u);
    rt.memory().store32(self + 520u, 0u);
    rt.memory().store32(self + 536u, 0x3F800000u);
    rt.memory().store32(self + 532u, 0u);
    for (const std::uint32_t offset : {504u, 516u, 572u, 528u, 568u}) rt.memory().store32(self + offset, 0u);
}

// func_0891C724(this): func_08926C2C(this), +0x224 = -1, byte +0x22C = 0, +0x218 = +0x21C = +0x228 = 0.
void func_0891C724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    base_call(rt, ctx, 0x08926C2Cu);
    rt.memory().store32(self + 548u, 0xFFFFFFFFu);
    rt.memory().store8(self + 556u, 0u);
    rt.memory().store32(self + 536u, 0u);
    rt.memory().store32(self + 540u, 0u);
    rt.memory().store32(self + 552u, 0u);
}

// func_0891A508(this): func_08926C2C(this), +0xA8 = 10.0.
void func_0891A508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    base_call(rt, ctx, 0x08926C2Cu);
    rt.memory().store32(ctx.gpr[4] + 168u, 0x41200000u);
}

// func_08917AB0 with other constants:
void func_0886AF54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(word(rt, ctx.gpr[4] + 4u) + 48u, 1u);
}

// func_08917918(this) -> the word +0x74 of func_08927E44(the object +0xC).
void func_08917918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = word(rt, call_guest(rt, ctx, 0x08927E44u, {word(rt, ctx.gpr[4] + 12u)}) + 116u);
}

// func_08906378(this): the byte +0x158 of the object +0x0 = 1.
void func_08906378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(word(rt, ctx.gpr[4]) + 344u, 1u);
}

} // namespace gt::game

// func_089B8C18 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089B8C18u, gt::game::func_089B8C18, gt::ReturnKind::Void);
// func_089378D4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089378D4u, gt::game::func_089378D4, gt::ReturnKind::Void);
// func_0892C8B8 is a tail call (v0 is the callee's) that no route calls on its own: compared 0 in every fast run, so its sabotage
// was not detected and it can't be verified; it runs as the recompiled original.
// GT_DECOMP(0x0892C8B8u, gt::game::func_0892C8B8, gt::ReturnKind::Word);
GT_DECOMP(0x08927550u, gt::game::func_08927550, gt::ReturnKind::Void);
// func_089272EC is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x089272ECu, gt::game::func_089272EC, gt::ReturnKind::Void);
// func_0891FEF0 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891FEF0u, gt::game::func_0891FEF0, gt::ReturnKind::Void);
// func_0891C840 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C840u, gt::game::func_0891C840, gt::ReturnKind::Void);
// func_0891C724 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C724u, gt::game::func_0891C724, gt::ReturnKind::Void);
// func_0891A508 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891A508u, gt::game::func_0891A508, gt::ReturnKind::Void);
GT_DECOMP(0x0886AF54u, gt::game::func_0886AF54, gt::ReturnKind::Void);
// func_08917918 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x08917918u, gt::game::func_08917918, gt::ReturnKind::Word);
GT_DECOMP(0x08906378u, gt::game::func_08906378, gt::ReturnKind::Void);

// --- batch 59 ---

namespace gt::game {
namespace {

// `getter(...)` (a guarded static's accessor, the caller's registers passed through), then `target(object)`.
void singleton_forward(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t getter, std::uint32_t target) {
    std::uint32_t object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call_guest(rt, ctx, getter, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, target, {object});
}

// `v` as an unsigned 32-bit integer converted to float.
float unsigned_to_float(std::uint32_t v) {
    if (static_cast<std::int32_t>(v) >= 0) return static_cast<float>(static_cast<std::int32_t>(v));
    const float half = static_cast<float>(static_cast<std::int32_t>((v & 1u) | (v >> 1)));
    return half + half;
}

// A holder made by `build` (this, local, ...) handed to func_08A5BAD8(this, the local's object) unless this is the local,
// then released (func_08A5B9EC).
void build_and_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t build,
                      std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    std::uint32_t list[8] = {frame.at(0u)};
    unsigned count = 1;
    for (const std::uint32_t argument : arguments) list[count++] = argument;
    switch (count) {
    case 2: (void)call_guest(rt, ctx, build, {list[0], list[1]}); break;
    case 3: (void)call_guest(rt, ctx, build, {list[0], list[1], list[2]}); break;
    case 4: (void)call_guest(rt, ctx, build, {list[0], list[1], list[2], list[3]}); break;
    default: (void)call_guest(rt, ctx, build, {list[0], list[1], list[2], list[3], list[4]}); break;
    }
    if (self != frame.at(0u)) (void)call_guest(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace

// func_088E43C0(this): the global 0x08CE9C54 = this + 8.
void func_088E43C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[4] += 8u;
    rt.memory().store32(0x08CE9C54u, ctx.gpr[4]);
}

void func_088C97A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store32(0x08CE6DE0u, ctx.gpr[6] & 255u); }
void func_0885E710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = word(rt, ctx.gpr[4]) + 1484u; }

// func_088940F4(this, v): the word *(object +0x0) = v.
void func_088940F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store32(word(rt, ctx.gpr[4]), ctx.gpr[5]); }

// func_08889BB4(this, v): the object's (+0x0) +0x10 = v.
void func_08889BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store32(word(rt, ctx.gpr[4]) + 16u, ctx.gpr[5]); }

// func_0885EF5C(this) -> func_0885E170(the object +0x0).
void func_0885EF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x0885E170u, {word(rt, ctx.gpr[4]), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}


void func_08809608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_assign(rt, ctx, 0x08808F2Cu, {ctx.gpr[5], ctx.gpr[6], 0u, 0u}); }
} // namespace gt::game

// func_088E43C0 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x088E43C0u, gt::game::func_088E43C0, gt::ReturnKind::Void);
GT_DECOMP(0x088C97A4u, gt::game::func_088C97A4, gt::ReturnKind::Void);
// func_0885E710 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885E710u, gt::game::func_0885E710, gt::ReturnKind::Word);
GT_DECOMP(0x088940F4u, gt::game::func_088940F4, gt::ReturnKind::Void);
GT_DECOMP(0x08889BB4u, gt::game::func_08889BB4, gt::ReturnKind::Void);
// func_0885EF5C is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885EF5Cu, gt::game::func_0885EF5C, gt::ReturnKind::Word);
// func_08809608 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08809608u, gt::game::func_08809608, gt::ReturnKind::Void);

// --- batch 60 ---

namespace gt::game {
namespace {

// func_08A5BB7C(message) when the object is null (the original goes on regardless).
void report_if_null(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {message});
}

// A destructor: vtable (and a second one at +0x38 when given), the member pair at `offset` released (the virtual +0x0 of the
// object +offset+4 with the word +offset, both cleared), `base(this)`, then func_08A5BC54(this, size, 4) (tail call).
void destructor_with_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t vtable2,
                          std::uint32_t offset, std::uint32_t base, std::uint32_t size) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store32(self, vtable);
    if (vtable2 != 0u) rt.memory().store32(self + 56u, vtable2);
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t object = word(rt, self + offset + 4u);
        if (object != 0u) {
            (void)call_guest(rt, ctx, method_of(rt, object, 0u), {object, word(rt, self + offset)});
            rt.memory().store32(self + offset + 4u, 0u);
            rt.memory().store32(self + offset, 0u);
        }
        (void)call_guest(rt, ctx, base, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, size, 4u});
}

// A smart-pointer assignment around a builder: `build(local, ...)` fills a local holder, `finish(out_holder, object member)` ...
// is written out per function; this only assigns `self` from `source` unless they are the same holder, then releases `source`.
void assign_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t source) {
    if (self != source) (void)call_guest(rt, ctx, 0x08A5BAD8u, {self, word(rt, source)});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {source});
}

} // namespace

// func_08A563E8 / func_08A56450(this, x) -> this: the virtual +0x14C / +0x16C of the object at x's +0x14 (func_08A5BB7C(message)
// when null) with (this, object, x) / (object, x) whose result goes to func_08A851CC(this, result) for the second.
void func_08A563E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[5];
    const std::uint32_t object = word(rt, x + 20u);
    GuestFrame frame(ctx, 0x10u);
    report_if_null(rt, ctx, object, 0x08CAF798u);
    (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 332u), {self, object, x});
    ctx.gpr[2] = self;
}
// func_088152F8(_, a, b): a holder made by func_0880F0C0 (func_08A5BB7C(message) when its object is null), func_08813284(the
// object's +0xE8, a, b); the holder released.
void func_088152F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[6], b = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x0880F0C0u, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    report_if_null(rt, ctx, object, 0x08C986F4u);
    (void)call_guest(rt, ctx, 0x08813284u, {word(rt, object + 232u), a, b});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// func_0885D010(this) -> func_0885BF5C(this) or func_0885CF00(this) by the byte +0x17 of the record +0x0, under the lock this + 8.
void func_0885D010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08B344E0u, {self + 8u});
    const bool flag = rt.memory().load8(word(rt, self) + 23u) != 0u;
    const std::uint32_t result = call_guest(rt, ctx, flag ? 0x0885BF5Cu : 0x0885CF00u, {self});
    (void)call_guest(rt, ctx, 0x08B3457Cu, {self + 8u});
    ctx.gpr[2] = result;
}

// func_0892EE54(x): func_08936DBC(), func_089378D4(func_089363FC(), the word 0x08D69524, x), and the words 0x08CF296C.. and
// 0x08CF297C.. (two each) cleared.
void func_0892EE54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t x = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08936DBCu, {});
        const std::uint32_t registry = call_guest(rt, ctx, 0x089363FCu, {});
        (void)call_guest(rt, ctx, 0x089378D4u, {registry, word(rt, 0x08D69524u), x});
    }
    for (std::uint32_t k = 0u; k < 2u; ++k) {
        rt.memory().store32(0x08CF297Cu + 4u * k, 0u);
        rt.memory().store32(0x08CF296Cu + 4u * k, 0u);
    }
}

void func_08A1D6B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destructor_with_pair(rt, ctx, 0x08CD0A28u, 0u, 20u, 0x08A780B0u, 28u); }
// func_089BFB70(this): func_089E0288(this); under the lock this + 0x2B0: the holder +0x264 (when empty) takes func_089C5680(&local, this
// + 0x22C); the lock released.
void func_089BFB70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x089E0288u, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    (void)call_guest(rt, ctx, 0x08B344E0u, {self + 688u});
    if (word(rt, self + 612u) == 0u) {
        (void)call_guest(rt, ctx, 0x089C5680u, {frame.at(0u), self + 556u});
        assign_and_release(rt, ctx, self + 612u, frame.at(0u));
    }
    (void)call_guest(rt, ctx, 0x08B3457Cu, {self + 688u});
}

// func_088F5BD8(this): +0x4 = +0x8 = 0, then func_088F5BB8(this, this + 8, record i of the 268-byte array +0xC) for i < +0x10.
void func_088F5BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::int32_t count = static_cast<std::int32_t>(word(rt, self + 16u));
    rt.memory().store32(self + 4u, 0u);
    rt.memory().store32(self + 8u, 0u);
    if (count <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    std::int32_t i = 0;
    do {
        (void)call_guest(rt, ctx, 0x088F5BB8u, {self, self + 8u, word(rt, self + 12u) + 268u * static_cast<std::uint32_t>(i)});
        ++i;
    } while (i < static_cast<std::int32_t>(word(rt, self + 16u)));
}

// func_089C5680(this, x) -> this: a holder made by func_08A12E38; the virtual +0x1C(object, x); func_089C160C(this, holder); released.
void func_089C5680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A12E38u, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    report_if_null(rt, ctx, object, 0x08CA636Cu);
    (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 28u), {object, x});
    (void)call_guest(rt, ctx, 0x089C160Cu, {self, frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = self;
}

// Float property setters (this, _, n, x): with n > 0 the float virtual +0x54 of the object *x goes to func_08910C0C / func_08910C24 /
// func_08910C54 / func_08910C3C; otherwise the getter's float (func_08910C18 / func_08910C30 / func_08910C48 / func_08910C60) goes to
// func_08A87EEC(&local) and the local is assigned to this and released.
void float_property_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t setter, std::uint32_t getter) {
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[6], x = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<std::int32_t>(n) > 0) {
        const std::uint32_t object = word(rt, x);
        report_if_null(rt, ctx, object, 0x08C9B798u);
        const float value = call_guest(rt, ctx, method_of(rt, object, 84u), {object}, {}).f0;
        (void)call_guest(rt, ctx, setter, {}, {value});
        return;
    }
    const float value = call_guest(rt, ctx, getter, {}, {}).f0;
    (void)call_guest(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
    assign_and_release(rt, ctx, self, frame.at(0u));
}
// func_08A79420(this, holder, a, b): the virtual +0xB0 of the object *holder (func_08A5BB7C(message) when null) with (&local, object,
// a, b); the local assigned to this and released.
void func_08A79420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a = ctx.gpr[6], b = ctx.gpr[7];
    const std::uint32_t object = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x30u);
    report_if_null(rt, ctx, object, 0x08CB0E38u);
    (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 176u), {frame.at(0u), object, a, b});
    assign_and_release(rt, ctx, self, frame.at(0u));
}

} // namespace gt::game

// func_08A563E8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A563E8u, gt::game::func_08A563E8, gt::ReturnKind::Word);
// func_088152F8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x088152F8u, gt::game::func_088152F8, gt::ReturnKind::Void);
// func_0885D010 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0885D010u, gt::game::func_0885D010, gt::ReturnKind::Word);
// func_0892EE54 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0892EE54u, gt::game::func_0892EE54, gt::ReturnKind::Void);
// func_08A1D6B8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1D6B8u, gt::game::func_08A1D6B8, gt::ReturnKind::Void);
// func_089BFB70 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089BFB70u, gt::game::func_089BFB70, gt::ReturnKind::Void);
GT_DECOMP(0x088F5BD8u, gt::game::func_088F5BD8, gt::ReturnKind::Void);
// func_089C5680 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5680u, gt::game::func_089C5680, gt::ReturnKind::Word);
// func_08A79420 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A79420u, gt::game::func_08A79420, gt::ReturnKind::Void);

// --- batch 61 ---

namespace gt::game {

// func_08893BAC(this, n): the buffer object (+0x0): its +0x8 block freed (func_08B35254) when set; its +0x0 = n; with n: +0x8 = a new
// 16-byte-aligned block of n * 32 bytes (func_08B2B4D8) cleared (func_08B36018); its +0x4 = 0.
void func_08893BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t old = word(rt, word(rt, self) + 8u);
    if (old != 0u) {
        (void)call_guest(rt, ctx, 0x08B35254u, {old});
        rt.memory().store32(word(rt, self) + 8u, 0u);
    }
    rt.memory().store32(word(rt, self), n);
    if (n != 0u) {
        const std::uint32_t object = word(rt, self);
        rt.memory().store32(object + 8u, call_guest(rt, ctx, 0x08B2B4D8u, {16u, n << 5}));
        (void)call_guest(rt, ctx, 0x08B36018u, {word(rt, word(rt, self) + 8u), 0u, n << 5});
    }
    rt.memory().store32(word(rt, self) + 4u, 0u);
}

// func_0890F878(this): the record takes its start values (flags, 1.0 floats, 0xDEADBEEF at +0x80 / +0x84, the rest cleared).
void func_0890F878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store8(self + 2u, 1u);
    rt.memory().store8(self + 41u, 0xFFu);
    rt.memory().store8(self + 1u, 1u);
    rt.memory().store8(self + 40u, 0xFFu);
    rt.memory().store8(self + 42u, 0u);
    rt.memory().store32(self + 44u, 0u);
    rt.memory().store32(self + 12u, 0u);
    rt.memory().store32(self + 36u, 0x3F800000u);
    rt.memory().store32(self + 8u, 0u);
    rt.memory().store32(self + 24u, 0u);
    rt.memory().store32(self + 28u, 0u);
    rt.memory().store32(self + 32u, 0x3F800000u);
    rt.memory().store32(self + 128u, 0xDEADBEEFu);
    rt.memory().store32(self + 132u, 0xDEADBEEFu);
    rt.memory().store32(self + 136u, 0u);
    for (const std::uint32_t offset : {164u, 140u, 144u, 148u, 152u, 156u, 160u}) rt.memory().store32(self + offset, 0u);
}

// func_08A1B720 / func_08A1B848(this): a holder made by func_08A1B570 (func_08A5BB7C(message) when null), v = func_08A1B3CC(object),
// released; func_08A1B388 / func_08A1B398(v) goes to func_08A85B1C(&local, .) whose local is assigned to this and released.
void func_08A1B720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A1B570u, {frame.at(4u)});
    const std::uint32_t object = word(rt, frame.at(4u));
    report_if_null(rt, ctx, object, 0x08CAA104u);
    const std::uint32_t value = call_guest(rt, ctx, 0x08A1B3CCu, {object});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const std::uint32_t result = call_guest(rt, ctx, 0x08A1B388u, {value});
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(0u), result});
    assign_and_release(rt, ctx, self, frame.at(0u));
}
void func_08A1B848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A1B570u, {frame.at(4u)});
    const std::uint32_t object = word(rt, frame.at(4u));
    report_if_null(rt, ctx, object, 0x08CAA104u);
    const std::uint32_t value = call_guest(rt, ctx, 0x08A1B3CCu, {object});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const std::uint32_t result = call_guest(rt, ctx, 0x08A1B398u, {value});
    (void)call_guest(rt, ctx, 0x08A85B1Cu, {frame.at(0u), result});
    assign_and_release(rt, ctx, self, frame.at(0u));
}

// func_0881BE7C(_, _, n, x) / func_0884DB04: with n > 0: v = f(the object of a holder made by g) with the holder released, then
// h(v, the virtual +0x4C / +0x3C of the object *x): func_0881BE7C (g = func_0881BD98, f = func_0881B068, h = func_0881A7AC),
// func_0884DB04 (g = func_0884D660, f = func_0884D3D8, h = CarDriverParameter::set_type).
void holder_then_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t make, std::uint32_t convert,
                         std::uint32_t apply, std::uint32_t message1, std::uint32_t message2, std::uint32_t slot) {
    const std::uint32_t n = ctx.gpr[6], x = ctx.gpr[7];
    if (static_cast<std::int32_t>(n) <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, make, {frame.at(0u)});
    const std::uint32_t holder_object = word(rt, frame.at(0u));
    report_if_null(rt, ctx, holder_object, message1);
    const std::uint32_t value = call_guest(rt, ctx, convert, {holder_object});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const std::uint32_t object = word(rt, x);
    report_if_null(rt, ctx, object, message2);
    const std::uint32_t result = call_guest(rt, ctx, method_of(rt, object, slot), {object});
    (void)call_guest(rt, ctx, apply, {value, result});
}
// func_08A26B98 / func_08AB69B0(this) -> this: a local made by func_08A69B3C(&local, string), a new 56-byte object (func_08A5BC20)
// constructed by func_08A7E914(object, &local) is handed in a holder to func_08A76AB4(this, &holder), the local released (func_08A69D68);
// then func_08B86FB0(the object *this, message string, constant) (func_08A5BB7C(message) when null).
void name_and_register(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t text, std::uint32_t message,
                       std::uint32_t second, std::uint32_t third) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A69B3Cu, {frame.at(0u), text});
    const std::uint32_t object = call_guest(rt, ctx, 0x08A5BC20u, {56u, 4u});
    (void)call_guest(rt, ctx, 0x08A7E914u, {object, frame.at(0u)});
    rt.memory().store32(frame.at(4u), object);
    (void)call_guest(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    (void)call_guest(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    const std::uint32_t target = word(rt, self);
    report_if_null(rt, ctx, target, message);
    (void)call_guest(rt, ctx, 0x08B86FB0u, {target, second, third});
    ctx.gpr[2] = self;
}
// func_08A7C194(this, x) -> func_08A9D890(the object of a holder made by func_08A9DD14, x, &local) with a local func_08A7C0E0(&local, &this)
// made; the locals released.
void func_08A7C194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, 0x08A9DD14u, {frame.at(4u)});
    rt.memory().store32(frame.at(0u), self);
    (void)call_guest(rt, ctx, 0x08A7C0E0u, {frame.at(8u), frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(4u));
    report_if_null(rt, ctx, object, 0x08CB1348u);
    const std::uint32_t result = call_guest(rt, ctx, 0x08A9D890u, {object, x, frame.at(8u)});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    ctx.gpr[2] = result;
}

// func_08ABA868(this): a buffer of func_08C1A1B8(0x08CFFA70) * 128 bytes (func_08B2B4D8(128, size)) registered with func_08B2B760(0x08CFFA54, ., size,
// 128), func_08AD3E70(), the byte +0x4C = 1, and +0x40 = func_08B1B96C(&{0x08ABAD68, this}, func_08B2E134(func_08B2E314(6, -64)), 0).
void func_08ABA868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t size = call_guest(rt, ctx, 0x08C1A1B8u, {0x08CFFA70u}) << 7;
    const std::uint32_t buffer = call_guest(rt, ctx, 0x08B2B4D8u, {128u, size});
    (void)call_guest(rt, ctx, 0x08B2B760u, {0x08CFFA54u, buffer, size, 128u});
    (void)call_guest(rt, ctx, 0x08AD3E70u, {});
    rt.memory().store8(self + 76u, 1u);
    rt.memory().store32(frame.at(4u), self);
    rt.memory().store32(frame.at(0u), 0x08ABAD68u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {6u, 0xFFFFFFC0u});
    const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
    rt.memory().store32(self + 64u, call_guest(rt, ctx, 0x08B1B96Cu, {frame.at(0u), value, 0u}));
}

} // namespace gt::game

namespace gt::game {
namespace {

// The function-local static of a singleton accessor: while the guard byte is 0 and func_08B6441C(guard) takes it, the static's vtable is
// stored and func_08B64494(guard) releases it. The static's address is returned.
void guarded_static_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                    std::uint32_t vtable) {
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<std::int8_t>(rt.memory().load8(guard)) != 0) return;
    if (call_guest(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    rt.memory().store32(object, vtable);
    (void)call_guest(rt, ctx, 0x08B64494u, {guard});
}

// `out` (a pair {object, static}) takes a new `size`-byte object (func_08B62344) built by `construct`, and the static singleton of guarded_static_object.
void make_pair_with_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t out, std::uint32_t size, std::uint32_t construct,
                      std::uint32_t guard, std::uint32_t object, std::uint32_t vtable) {
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t created = call_guest(rt, ctx, 0x08B62344u, {size});
        if (construct != 0u) (void)call_guest(rt, ctx, construct, {created});
        rt.memory().store32(out, created);
    }
    guarded_static_object(rt, ctx, guard, object, vtable);
    rt.memory().store32(out + 4u, object);
}

} // namespace

// func_08ACEB40(this, i, x): record i (240 bytes from +0x4F4... flag byte +0x4F5): once: flag = 1, +0x4C8 = x, func_08B24238(x), func_08ACEA1C(this,
// rec + 0x420) and func_08ACEA8C(this, rec + 0x420) (tail call).
void func_08ACEB40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], x = ctx.gpr[6];
    const std::uint32_t offset = ctx.gpr[5] * 240u;
    const std::uint32_t record = self + offset;
    if (rt.memory().load8(record + 1269u) != 0u) return;
    rt.memory().store8(record + 1269u, 1u);
    rt.memory().store32(record + 1224u, x);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B24238u, {x});
        (void)call_guest(rt, ctx, 0x08ACEA1Cu, {self, self + offset + 1056u});
    }
    tail_call(ctx, 0x08ACEA8Cu, {self, self + offset + 1056u});
}

// func_08B2E98C(): once (word 0x08D690F8 = 0): byte 0x08D690F4 = 1, func_08B1B96C(&{0x08B2EAC8, 0}, func_08B2E134(func_08B2E314(3, 0)), 0) goes
// to the word.
void func_08B2E98C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (word(rt, 0x08D690F8u) != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store8(0x08D690F4u, 1u);
    rt.memory().store32(frame.at(0u), 0x08B2EAC8u);
    rt.memory().store32(frame.at(4u), 0u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {3u, 0u});
    const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
    rt.memory().store32(0x08D690F8u, call_guest(rt, ctx, 0x08B1B96Cu, {frame.at(0u), value, 0u}));
}

// func_08B2F060(): once (byte 0x08D6915C = 0): byte = 1, func_08B1B92C(&{0x08B2EFF8,...}, &{0, 4096, ...}, func_08B2E134(func_08B2E314(0, 0)), 0)
// goes to the word 0x08D69158.
void func_08B2F060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (rt.memory().load8(0x08D6915Cu) != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store8(0x08D6915Cu, 1u);
    rt.memory().store32(frame.at(4u), 4096u);
    rt.memory().store32(frame.at(8u), 0x08B2EFF8u);
    rt.memory().store32(frame.at(12u), 0u);
    rt.memory().store32(frame.at(0u), 0u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {0u, 0u});
    const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
    rt.memory().store32(0x08D69158u, call_guest(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), value, 0u}));
}

// func_08B33218(): func_08C7ABE8(1), func_08C7ABF8(0); once (the word +0x8 of the record 0x08D691D8 = 0): its byte +0xC = 0, the word +0x8 =
// func_08B1BA54(&{0x08B33534, record}, func_08B2E134(func_08B2E314(3, 0))), then func_08B2E214 of that.
void func_08B33218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08C7ABE8u, {1u});
    (void)call_guest(rt, ctx, 0x08C7ABF8u, {0u});
    const std::uint32_t record = 0x08D691D8u;
    if (word(rt, record + 8u) != 0u) return;
    rt.memory().store32(frame.at(0u), 0x08B33534u);
    rt.memory().store8(record + 12u, 0u);
    rt.memory().store32(frame.at(4u), record);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {3u, 0u});
    const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
    const std::uint32_t created = call_guest(rt, ctx, 0x08B1BA54u, {frame.at(0u), value});
    rt.memory().store32(record + 8u, created);
    (void)call_guest(rt, ctx, 0x08B2E214u, {created});
}

} // namespace gt::game

GT_DECOMP(0x08893BACu, gt::game::func_08893BAC, gt::ReturnKind::Void);
GT_DECOMP(0x0890F878u, gt::game::func_0890F878, gt::ReturnKind::Void);
// func_08A1B720 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B720u, gt::game::func_08A1B720, gt::ReturnKind::Void);
// func_08A1B848 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B848u, gt::game::func_08A1B848, gt::ReturnKind::Void);
// func_08A7C194 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A7C194u, gt::game::func_08A7C194, gt::ReturnKind::Word);
// func_08ABA868 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABA868u, gt::game::func_08ABA868, gt::ReturnKind::Void);
// func_08ACEB40 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEB40u, gt::game::func_08ACEB40, gt::ReturnKind::Void);
// func_08B2E98C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E98Cu, gt::game::func_08B2E98C, gt::ReturnKind::Void);
// func_08B2F060 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2F060u, gt::game::func_08B2F060, gt::ReturnKind::Void);
// func_08B33218 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33218u, gt::game::func_08B33218, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceKernelStartThread: kernel isolation, start would preempt)

// --- batch 62 ---

namespace gt::game {

void func_08ACE760(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08ACE6E0u, {}); }
void func_08B2E224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C7A9D8u, {word(rt, ctx.gpr[4]), 0u}); }
// func_08B102D0(this): func_08B2E924(this), then the virtual +0x3C(this) (tail call).
void func_08B102D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B2E924u, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, method_of(rt, self, 60u), {self});
}

// func_08ABB298(): the virtual +0x64 of each object of the chain at 0x08D77184, then func_08ABA360 (tail call).
void func_08ABB298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        for (std::uint32_t node = word(rt, 0x08D77184u); node != 0u; node = word(rt, node)) {
            const std::uint32_t object = word(rt, node + 4u);
            (void)gt::game::hot::call_indirect(rt, ctx, method_of(rt, object, 100u), {object});
        }
    }
    tail_call(ctx, 0x08ABA360u, {});
}

// func_08B19F10(this): once (byte +0x60 = 0): byte = 1, +0x5C = func_08B1B92C(&{0x08B1A284, this}, ., ., 0).
void func_08B19F10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    if (rt.memory().load8(self + 96u) != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store8(self + 96u, 1u);
    rt.memory().store32(frame.at(0u), 0x08B1A284u);
    rt.memory().store32(frame.at(4u), self);
    rt.memory().store32(self + 92u, call_guest(rt, ctx, 0x08B1B92Cu, {frame.at(0u), ctx.gpr[5], ctx.gpr[6], 0u}));
}

// func_08AC0584(this, a, flag) -> whether +0x1C (func_08B1554C(the object's +0x0, a, the member) with flag, else func_08B0C650(., &{a, member})) isn't negative.
void func_08AC0584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a = ctx.gpr[5];
    const std::uint32_t flag = ctx.gpr[6] & 255u;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = word(rt, self + 24u);
    const std::uint32_t member = word(rt, word(rt, holder + 20u) + 12u);
    if (flag != 0u) {
        rt.memory().store32(self + 28u, call_guest(rt, ctx, 0x08B1554Cu, {word(rt, holder), a, member}));
    } else {
        rt.memory().store32(frame.at(0u), a);
        rt.memory().store32(frame.at(4u), member);
        rt.memory().store32(self + 28u, call_guest(rt, ctx, 0x08B0C650u, {word(rt, holder), frame.at(0u)}));
    }
    ctx.gpr[2] = (~word(rt, self + 28u)) >> 31;
}

// func_089D8D30(this): vtables +0x0 = 0x08CBCDE0, +0x38 = 0x08CBCFCC, the string +0x78 released, then func_08A101F8(this).
void func_089D8D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t text = word(rt, self + 120u);
    rt.memory().store32(self, 0x08CBCDE0u);
    rt.memory().store32(self + 56u, 0x08CBCFCCu);
    release_string(rt, ctx, text);
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A101F8u, {self});
}

// func_088C52A0(this, i) -> i, or the wrapped index before it, skipping records (func_088C50C4(this, i), signed byte +0x2) of -127 or below.
void func_088C52A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    auto marker = [&](std::uint32_t at) {
        const std::uint32_t record = call_guest(rt, ctx, 0x088C50C4u, {self, at});
        return static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(record + 2u)));
    };
    ctx.gpr[2] = index;
    if (!(marker(index) < -126)) return;
    --index;
    if (static_cast<std::int32_t>(index) < 0) index += word(rt, self);
    ctx.gpr[2] = index;
    if (marker(index) != -127) return;
    --index;
    if (static_cast<std::int32_t>(index) < 0) index += word(rt, self);
    ctx.gpr[2] = index;
}

} // namespace gt::game

// func_08ACE760 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACE760u, gt::game::func_08ACE760, gt::ReturnKind::Void);
// func_08B2E224 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E224u, gt::game::func_08B2E224, gt::ReturnKind::Void);
// func_08B102D0 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B102D0u, gt::game::func_08B102D0, gt::ReturnKind::Void);
// func_08ABB298 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABB298u, gt::game::func_08ABB298, gt::ReturnKind::Void);
// func_08B19F10 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B19F10u, gt::game::func_08B19F10, gt::ReturnKind::Void);
// func_08AC0584 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0584u, gt::game::func_08AC0584, gt::ReturnKind::Word);
GT_DECOMP(0x089D8D30u, gt::game::func_089D8D30, gt::ReturnKind::Void);
GT_DECOMP(0x088C52A0u, gt::game::func_088C52A0, gt::ReturnKind::Word);

// --- batch 63 ---

namespace gt::game {

// func_0894BFF4(this): v0 = the byte +0xDB, $f5 = 1.0, then func_0894C000 (tail call).
void func_0894BFF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 219u);
    ctx.fpr[5] = 1.0f;
    tail_call(ctx, 0x0894C000u, {});
}

} // namespace gt::game

GT_DECOMP(0x0894BFF4u, gt::game::func_0894BFF4, gt::ReturnKind::Void);

// --- batch 64 ---
// (Also re-registers 49 earlier functions the import record/replay harness can now compare.)

namespace gt::game {

// func_08B1B92C(a, b, c, flag) -> the thread record func_08B2E7DC(a, b, c) makes; its byte +0xC = flag, then func_08B2E214(it).
void func_08B1B92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t flag = ctx.gpr[7] & 255u;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t record = call_guest(rt, ctx, 0x08B2E7DCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    rt.memory().store8(record + 12u, flag);
    (void)call_guest(rt, ctx, 0x08B2E214u, {record});
    ctx.gpr[2] = record;
}

// func_08B33688(): once (the word 0x08D69208 not positive): 0x08D69204 = func_08C7B118(), 0x08D69208 = func_08B2ECAC(0x08CB54DC, 0x08B33624, 0),
// then func_08C7B130(it) (tail call).
void func_08B33688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (static_cast<std::int32_t>(word(rt, 0x08D69208u)) > 0) return;
    std::uint32_t handle;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t value = call_guest(rt, ctx, 0x08C7B118u, {});
        rt.memory().store32(0x08D69204u, value);
        handle = call_guest(rt, ctx, 0x08B2ECACu, {0x08CB54DCu, 0x08B33624u, 0u});
        rt.memory().store32(0x08D69208u, handle);
    }
    tail_call(ctx, 0x08C7B130u, {handle});
}

// func_08B2DD2C(): once (the word 0x08D68D64 not positive): 0x08D68D64 = func_08B2ECAC(0x08CB546C, 0x08B2DC98, 0), 0x08CE0C78 = func_08C7AF60(-1, it).
void func_08B2DD2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (static_cast<std::int32_t>(word(rt, 0x08D68D64u)) > 0) return;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2ECACu, {0x08CB546Cu, 0x08B2DC98u, 0u});
    rt.memory().store32(0x08D68D64u, handle);
    rt.memory().store32(0x08CE0C78u, call_guest(rt, ctx, 0x08C7AF60u, {0xFFFFFFFFu, handle}));
}

// func_08B17924(): the words 0x08D62B40 / 0x08D62B3C (when 0) = func_08B1B92C / func_08B1B96C(a descriptor, ., func_08B2E134(func_08B2E314(3, 2 / -1)),
// 0) with the descriptors {0x08B17444, 0x08D6112C, 0, 10240} / {0x08B174C8, 0x08D6112C}.
void func_08B17924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D62B40u) == 0u) {
        rt.memory().store32(frame.at(0u), 0x08B17444u);
        rt.memory().store32(frame.at(4u), 0x08D6112Cu);
        rt.memory().store32(frame.at(12u), 10240u);
        rt.memory().store32(frame.at(8u), 0u);
        const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {3u, 2u});
        const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
        rt.memory().store32(0x08D62B40u, call_guest(rt, ctx, 0x08B1B92Cu, {frame.at(0u), frame.at(8u), value, 0u}));
    }
    if (word(rt, 0x08D62B3Cu) == 0u) {
        rt.memory().store32(frame.at(12u), 0x08D6112Cu);
        rt.memory().store32(frame.at(8u), 0x08B174C8u);
        const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {3u, 0xFFFFFFFFu});
        const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
        rt.memory().store32(0x08D62B3Cu, call_guest(rt, ctx, 0x08B1B96Cu, {frame.at(8u), value, 0u}));
    }
}

// func_08AD0900(): func_08B1A8BC(0x08AD093C), then func_08C7A8C0(func_08B2ECAC(0x08CB4A18, 0x08AD08D8, 0)) (tail call).
void func_08AD0900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t handle;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B1A8BCu, {0x08AD093Cu});
        handle = call_guest(rt, ctx, 0x08B2ECACu, {0x08CB4A18u, 0x08AD08D8u, 0u});
    }
    tail_call(ctx, 0x08C7A8C0u, {handle});
}

// func_08B09448(x): the word 0x08D4744C = func_08B2E7DC(&{0x08B098A8, 8192-byte stack, 0}, ., func_08B2E134(func_08B2E314(3, -6))) with the
// local {0, 8192, 0x08B098A8, x}; returns func_08B2E214(it).
void func_08B09448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t x = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    rt.memory().store32(frame.at(12u), x);
    rt.memory().store32(frame.at(4u), 8192u);
    rt.memory().store32(frame.at(8u), 0x08B098A8u);
    rt.memory().store32(frame.at(0u), 0u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x08B2E314u, {3u, 0xFFFFFFFAu});
    const std::uint32_t value = call_guest(rt, ctx, 0x08B2E134u, {handle});
    const std::uint32_t record = call_guest(rt, ctx, 0x08B2E7DCu, {frame.at(8u), frame.at(0u), value});
    rt.memory().store32(0x08D4744Cu, record);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B2E214u, {record});
}

} // namespace gt::game

// func_08B1B92C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B1B92Cu, gt::game::func_08B1B92C, gt::ReturnKind::Word);  // batch 104: compared 5 times in one run but 0 in the next ones (kernel isolation, start would preempt in 30 of 35 cases): not stable enough to pin
// func_08B33688 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33688u, gt::game::func_08B33688, gt::ReturnKind::Void);  // batch 104: still not comparable (LwMutex contention in all 5 cases)
// func_08B2DD2C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2DD2Cu, gt::game::func_08B2DD2C, gt::ReturnKind::Void);
// func_08B17924 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17924u, gt::game::func_08B17924, gt::ReturnKind::Void);
// func_08AD0900 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD0900u, gt::game::func_08AD0900, gt::ReturnKind::Void);
// func_08B09448 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B09448u, gt::game::func_08B09448, gt::ReturnKind::Word);

// --- batch 65 ---

namespace gt::game {

// func_08A12E38(out) : a new 1984-byte object (func_08A5BC20(1984, 4)) constructed by func_08A12C54, handed in a local holder to func_089C15F4(out, &holder).
void func_08A12E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_guest(rt, ctx, 0x08A5BC20u, {1984u, 4u});
    (void)call_guest(rt, ctx, 0x08A12C54u, {object});
    rt.memory().store32(frame.at(0u), object);
    (void)call_guest(rt, ctx, 0x089C15F4u, {out, frame.at(0u)});
}

// func_08A641F4(this, holder, a, b): func_08A615D4(this, 1), func_08A61BC0(&local, .), the virtual +0xD0 of the object *holder (func_08A5BB7C(message) when
// null) with (object, &local, a, b), func_08A63F1C(this, 0); when the word +0x50 is 1: func_08A6158C(this), func_08A615D4(this, 0); the local released.
void func_08A641F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a = ctx.gpr[6], b = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, 0x08A615D4u, {self, 1u});
    rt.memory().store32(frame.at(0u), self);  // the source the handle at +4 is built from
    (void)call_guest(rt, ctx, 0x08A61BC0u, {frame.at(4u), frame.at(0u)});
    const std::uint32_t object = word(rt, ctx.gpr[5]);
    report_if_null(rt, ctx, object, 0x08CB0284u);
    (void)call_guest(rt, ctx, method_of(rt, object, 208u), {object, frame.at(4u), a, b});
    (void)call_guest(rt, ctx, 0x08A63F1Cu, {self, 0u});
    if (word(rt, self + 80u) == 1u) {
        (void)call_guest(rt, ctx, 0x08A6158Cu, {self});
        (void)call_guest(rt, ctx, 0x08A615D4u, {self, 0u});
    }
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

} // namespace gt::game

// func_08A12E38 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A12E38u, gt::game::func_08A12E38, gt::ReturnKind::Void);
// func_08A641F4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A641F4u, gt::game::func_08A641F4, gt::ReturnKind::Void);

// Batch 158: more members of the 0x08AA20F4 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 158: more members of the init_once family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 160: more members of the 0x08A64624 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
void func_08A66C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_object(rt, ctx, 20u, 0x08A66C34u); }
} // namespace gt::game
// GT_DECOMP(0x08A66C60u, gt::game::func_08A66C60, gt::ReturnKind::Word);  // no comparable synthetic case yet

// Batch 160: more members of the 0x089D80D8 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
void func_0897FCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x0897E6A4u); }
void func_089994E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089962B8u); }
void func_089D3DFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089CD344u); }
void func_089D9850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089D86E8u); }
void func_089E36F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089E04F8u); }
void func_089E37E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089E05C8u); }
void func_089E38D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089E04F8u); }
void func_089E39CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089E05C8u); }
void func_089FD498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_string_then(rt, ctx, 0x089FCA70u); }
} // namespace gt::game
GT_DECOMP(0x0897FCECu, gt::game::func_0897FCEC, gt::ReturnKind::Void);
GT_DECOMP(0x089994E0u, gt::game::func_089994E0, gt::ReturnKind::Void);
GT_DECOMP(0x089D3DFCu, gt::game::func_089D3DFC, gt::ReturnKind::Void);
// GT_DECOMP(0x089D9850u, gt::game::func_089D9850, gt::ReturnKind::Void);  // no comparable synthetic case yet
GT_DECOMP(0x089E36F0u, gt::game::func_089E36F0, gt::ReturnKind::Void);
GT_DECOMP(0x089E37E4u, gt::game::func_089E37E4, gt::ReturnKind::Void);
GT_DECOMP(0x089E38D8u, gt::game::func_089E38D8, gt::ReturnKind::Void);
GT_DECOMP(0x089E39CCu, gt::game::func_089E39CC, gt::ReturnKind::Void);
GT_DECOMP(0x089FD498u, gt::game::func_089FD498, gt::ReturnKind::Void);
