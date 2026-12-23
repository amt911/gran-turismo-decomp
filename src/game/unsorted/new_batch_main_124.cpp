// New batch main-124: eleven mid-size functions (210-223 instructions each), written by hand from `tools.disasm`, DRAFT (unverified).
// Every step is the original's, in the original's order: a delay slot runs before its branch / call (a branch-likely delay slot only
// when the branch is taken), `lui [HI]` immediates are the relocated address printed as `[LO]`, callee-saved registers are put back at
// the end, and v0 ends as the asm leaves it on every exit path. No names: none has evidence.
// Not done (unsure): 0x08B7394C (a parser whose error path reads a0 after a call that clobbers it) and 0x08B6E920 (an expm1f-like libm
// routine on bit patterns, its float temporaries are part of the end state).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_124 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0
// holds the result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
s32 signed16(u32 value) { return static_cast<s16>(static_cast<u16>(value)); }

// s0-s7 and fp are callee-saved: the body sets them where the original sets them and the caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// f20-f26 are callee-saved too (the originals spill the ones they use).
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 7u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 7u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[7];
};

constexpr u32 kPanic = 0x08A5BB7Cu;       // called with a message when a pointer that must not be null is
constexpr u32 kRelease = 0x08A5B9ECu;     // releases a temporary string object
constexpr u32 kAssign = 0x08A5BAD8u;      // assigns a string object
constexpr u32 kMakeString = 0x08A85B1Cu;  // builds a string object from a value

// --- 0x088951FC (a0 = this, a1 = a destination): takes one 0x20-byte record from the queue at this+0x1C into the destination --------
// A byte table drives which fields of the record are refreshed: bit tests on the answer of 0x08894C6C(this) - 1, in the original's order.
struct FieldStep {
    u32 mask;
    u32 function;
    u32 offset;
};
constexpr FieldStep kFieldSteps[] = {
    {0x800u, 0x08BABCBCu, 0x00u}, {0x1000u, 0x08BABCBCu, 0x01u}, {0x8u, 0x08BABCF4u, 0x02u},   {0x2u, 0x08BABD2Cu, 0x04u},
    {0x10u, 0x08BABCF4u, 0x06u},  {0x20u, 0x08BABCBCu, 0x07u},   {0x1u, 0x08BABD2Cu, 0x08u},   {0x4u, 0x08BABD2Cu, 0x0Au},
    {0x80u, 0x08BABD2Cu, 0x0Cu},  {0x40u, 0x08BABD2Cu, 0x0Eu},   {0x2000u, 0x08BABCBCu, 0x14u}, {0x100u, 0x08BABD2Cu, 0x10u},
    {0x200u, 0x08BABCF4u, 0x12u}, {0x400u, 0x08BABCF4u, 0x13u},
};
// --- 0x08892C28 (a0 = this, a1 = rows, a2 = columns): fills three tables of 0x20-byte cells ---------------------------------------
void func_08892C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 rows = static_cast<s32>(ctx.gpr[5]);
    const u32 columns = ctx.gpr[6];
    constexpr u32 kFill = 0x481907FFu;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[21] = self;  // s5
    put(rt, frame.at(4u), static_cast<u32>(rows));
    put(rt, frame.at(8u), columns);

    u32 half4 = half_at(rt, self + 4u);  // v1
    if (signed16(half4) > 0) {
        s32 index = 0;               // s2
        u32 low = self + 0x988u;     // s0
        u32 high = self + 0xA08u;    // s1
        do {
            call_set(rt, ctx, 0x08ABE178u, {kFill, low, 0x20u});
            call_set(rt, ctx, 0x08ABE178u, {kFill, high, 0x20u});
            half4 = half_at(rt, self + 4u);
            ++index;
            low += 0x20u;
            high += 0x20u;
        } while (index < signed16(half4));
    }
    if (signed_half_at(rt, self + 6u) > 0) {
        const u32 first_slot = static_cast<u32>(signed_half_at(rt, self + 0x560u));
        const u32 base = word(rt, self + (first_slot << 2) + 0x28u);  // s2, loaded in the call's delay slot
        ctx.gpr[18] = base;
        call_set(rt, ctx, 0x08ABE178u, {kFill, (first_slot << 5) + self + 0xA08u, 0x20u});
        if (signed_half_at(rt, self + 6u) >= 2) {
            s32 index = 1;  // s1
            u32 cursor = self;  // s0
            do {
                const u32 slot = static_cast<u32>(signed_half_at(rt, cursor + 0x562u));
                u32 value = word(rt, self + (slot << 2) + 0x28u);
                if (value != kFill) value -= base;
                call_set(rt, ctx, 0x08ABE178u, {value, (slot << 5) + self + 0xA08u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < signed_half_at(rt, self + 6u));
        }
        half4 = half_at(rt, self + 4u);
    }
    if (signed16(half4) > 0) {
        const u32 first_slot = static_cast<u32>(signed_half_at(rt, self + 0x558u));
        const u32 base = word(rt, self + (first_slot << 2) + 0x18u);  // s2
        ctx.gpr[18] = base;
        call_set(rt, ctx, 0x08ABE178u, {kFill, (first_slot << 5) + self + 0x988u, 0x20u});
        if (signed_half_at(rt, self + 4u) >= 2) {
            s32 index = 1;
            u32 cursor = self;
            do {
                const u32 slot = static_cast<u32>(signed_half_at(rt, cursor + 0x55Au));
                u32 value = word(rt, self + (slot << 2) + 0x18u);
                if (value != kFill) value -= base;
                call_set(rt, ctx, 0x08ABE178u, {value, (slot << 5) + self + 0x988u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < signed_half_at(rt, self + 4u));
        }
    }
    if (rows > 0) {
        s32 row = 0;
        do {
            const u32 u = static_cast<u32>(row);
            const u32 row_word = self + 4u * u;      // s6
            const u32 block = self + 0x200u * u;      // fp / sp+0x10 / sp+0x14
            const u32 cell = u << 5;                  // s0
            const u32 head = word(rt, row_word + 0x18u);
            if (head == kFill) {
                put8(rt, self + 0x20u * u + 0x788u, 0u);
            } else {
                call_set(rt, ctx, 0x08ABE090u, {head, cell + self + 0x788u, 0x20u});
            }
            call_set(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x28u), cell + self + 0x808u, 0x20u});
            call_set(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x38u), cell + self + 0x888u, 0x20u});
            call_set(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x48u), cell + self + 0x908u, 0x20u});
            if (static_cast<s32>(columns) > 0) {
                u32 source = self + 0x50u + 0x40u * u + 8u;  // s0
                u32 first = block + 0x1288u;                  // s1
                u32 second = block + 0x1A88u;                 // s2
                u32 third = block + 0xA88u;                   // s3
                u32 column = 0u;                              // s4
                do {
                    call_set(rt, ctx, 0x08ABE090u, {word(rt, source), first, 0x20u});
                    call_set(rt, ctx, 0x08ABE090u, {word(rt, source + 0x200u), second, 0x20u});
                    call_set(rt, ctx, 0x08ABE090u, {word(rt, source + 0x100u), third, 0x20u});
                    ++column;
                    first += 0x20u;
                    second += 0x20u;
                    third += 0x20u;
                    source += 4u;
                } while (column != columns);
            }
            ++row;
        } while (row != rows);
    }
    ctx.gpr[2] = static_cast<u32>(rows);
}

// --- 0x0896AD58 (a0 = this): applies translation / rotation / scale members of this to the object at this+0xA0 -----------------------
// --- 0x08AFFECC (a0 = this): when bit 0 of the half at +0xE2 is set, composes a quaternion (this+0..0xC) from the parameter block at
// this+0xB0 and the answer of 0x08BAC248, then moves the float at +0x24 -----------------------------------------------------------------

// --- 0x08AD90AC (a0 = a host object): the one-time set-up of a subsystem whose state block is at 0x08D405D0 ----------------------------
void func_08AD90AC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D405D0u;
    constexpr u32 kFlags = 0x08CDFB3Cu;
    constexpr u32 kLog = 0x08CDFB40u;
    const u32 host = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = host;
    ctx.gpr[16] = kState;
    auto log_failure = [&](u32 line, u32 text) { call_set(rt, ctx, 0x08AD83B8u, {word(rt, kLog), 0x08C9085Cu, line, text}); };
    // The undo path shared by every failure: the module teardowns, then the three allocations.
    auto tear_down = [&]() {
        call_set(rt, ctx, 0x08AEA0A4u, {});
        call_set(rt, ctx, 0x08ADDF3Cu, {});
        call_set(rt, ctx, 0x08AE2EB4u, {});
        call_set(rt, ctx, 0x08AE687Cu, {});
        call_set(rt, ctx, 0x08ADB4BCu, {});
        call_set(rt, ctx, 0x08AD9FF0u, {});
        call_set(rt, ctx, 0x08AEB3BCu, {});
        const u32 last = word(rt, kState + 0x28u);
        if (last != 0u) call_set(rt, ctx, 0x08AEB8C8u, {last});
        const u32 middle = word(rt, kState + 0x24u);
        if (middle != 0u) call_set(rt, ctx, 0x08AEB8C8u, {middle});
        const u32 block = word(rt, kState + 0x18u);
        if (block != 0u) call_set(rt, ctx, 0x08AD85C8u, {block});
        ctx.gpr[2] = 0u;
    };

    if (word(rt, kState) != 0u) {
        if ((word(rt, kFlags) & 1u) != 0u) log_failure(0x266u, 0x08C908BCu);
        ctx.gpr[2] = 0u;
        return;
    }
    if ((word(rt, kFlags) & 4u) != 0u) {
        call_set(rt, ctx, 0x08AD8464u, {0x08C908D8u});
    }
    put(rt, kState + 4u, 0u);
    for (u32 offset = 8u; offset <= 0x28u; offset += 4u) put(rt, kState + offset, 0u);
    put(rt, kState, 0u);
    const u32 first = call_set(rt, ctx, 0x08AEB850u, {0x08C908FCu});
    put(rt, kState + 0x24u, first);
    u32 second = 0u;
    if (first != 0u) {
        second = call_set(rt, ctx, 0x08AEB850u, {0x08C9090Cu});
        put(rt, kState + 0x28u, second);
    }
    if (second == 0u) {
        if ((word(rt, kFlags) & 1u) != 0u) log_failure(0x273u, 0x08C9091Cu);
        tear_down();
        return;
    }
    put(rt, kState + 8u, call_set(rt, ctx, 0x08AEB954u, {}));
    put(rt, kState + 0x20u, 0x2000u);
    put(rt, kState + 0x14u, 0xFFFFFFFFu);
    call_set(rt, ctx, 0x08AD8960u, {host, 0x08C90934u, kState + 0xCu, 0u});
    call_set(rt, ctx, 0x08AD8960u, {host, 0x08C90944u, kState + 0x1Cu, 0x20u});
    const u32 block = call_set(rt, ctx, 0x08AD84B4u, {(word(rt, kState + 0x1Cu) << 5) + 0x20u, 1u});
    if (block == 0u) {
        if ((word(rt, kFlags) & 1u) != 0u) log_failure(0x284u, 0x08C9098Cu);
        tear_down();
        return;
    }
    put(rt, kState + 0x18u, block);
    u32 cursor = block + 0x20u;  // a1
    for (u32 k = 0u; k < 2u; ++k) {
        const u32 entry = word(rt, kState + 0x18u) + (k << 4);
        put(rt, entry, cursor);
        put(rt, entry + 0xCu, 0u);
        const u32 advance = word(rt, kState + 0x1Cu) << 4;
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
        cursor += advance;
    }
    constexpr u32 kSteps[] = {0x08AEAD38u, 0x08AD9F10u, 0x08ADB3E8u, 0x08AE6620u, 0x08AE2D38u, 0x08ADDE30u, 0x08AE9F98u};
    for (const u32 step : kSteps) {
        if (call_set(rt, ctx, step, {host}) == 0u) {
            tear_down();
            return;
        }
    }
    call_set(rt, ctx, 0x08AD97D8u, {1u});
    const u32 flags = word(rt, kFlags);
    put(rt, kState, 1u);
    if ((flags & 4u) != 0u) {
        call_set(rt, ctx, 0x08AD8464u, {0x08C90978u, word(rt, kState + 0x10u)});
        if ((word(rt, kFlags) & 4u) != 0u) call_set(rt, ctx, 0x08AD8464u, {0x08C90954u});
    }
    ctx.gpr[2] = 1u;
}

// --- 0x08806C44 (a0 = a string out, a1 = a key, a2 = a kind, a3 = a holder of seven objects): inserts a record into a sorted table of
// ten 0x18-byte entries -------------------------------------------------------------------------------------------------------------
void func_08806C44(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const s32 kind = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[30] = key;     // fp
    ctx.gpr[17] = holder;  // s1
    put(rt, frame.at(0x20u), output);
    if (kind >= 7) {
        // A member of the holder: a null one is reported, then used anyway, as the original does.
        auto member = [&](u32 offset) {
            const u32 object = word(rt, holder + offset);
            ctx.gpr[16] = object;
            if (object == 0u) call_set(rt, ctx, kPanic, {0x08C97DA8u});
            return object;
        };
        auto ask = [&](u32 object, u32 slot) { return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object}); };
        const u32 s5 = ask(member(0u), 0x3Cu);
        ctx.gpr[21] = s5;
        const u32 s2 = ask(member(4u), 0x50u);
        const u32 s3 = ctx.gpr[3];
        ctx.gpr[18] = s2;
        ctx.gpr[19] = s3;
        put(rt, frame.at(0x1Cu), ask(member(8u), 0x3Cu));
        put(rt, frame.at(0x18u), ask(member(0xCu), 0x3Cu));
        put(rt, frame.at(0x14u), ask(member(0x10u), 0x3Cu));
        put(rt, frame.at(0x10u), ask(member(0x14u), 0x3Cu));
        const u32 s6 = ask(member(0x18u), 0x40u);
        const u32 s7 = ctx.gpr[3];
        ctx.gpr[22] = s6;
        ctx.gpr[23] = s7;
        call_set(rt, ctx, 0x08A57854u, {frame.at(4u), key});

        u32 object = word(rt, frame.at(4u));
        ctx.gpr[16] = object;
        if (object == 0u) call_set(rt, ctx, kPanic, {0x08C97DD8u});
        u32 table = word(rt, object + 0x1Cu);
        if (table == 0u) {
            object = word(rt, object + 0x18u);
            ctx.gpr[16] = object;
            if (object == 0u) call_set(rt, ctx, kPanic, {0x08C97DBCu});
            table = word(rt, object + 0xCu);
        }
        ctx.gpr[17] = table;
        call_set(rt, ctx, kRelease, {frame.at(4u)});

        // The last entry equal to (s2, s3) and the first one whose word +8 is above s5.
        s32 match = 9;     // a3
        s32 position = 10;  // t6
        for (s32 i = 0; i != 10; ++i) {
            const u32 entry = table + 0x18u * static_cast<u32>(i);
            const bool earlier = i < position;
            if (word(rt, entry) == s2 && word(rt, entry + 4u) == s3) match = i;
            if (earlier && static_cast<s32>(s5) < static_cast<s32>(word(rt, entry + 8u))) position = i;
        }
        s32 shown = -1;  // a1 of the string builder
        if (!(match < position)) {
            if (position < match) {
                s32 at = match;  // t7
                do {
                    const u32 from = table + 0x18u * static_cast<u32>(at - 1);
                    const u32 to = table + 0x18u * static_cast<u32>(at);
                    const u32 w0 = word(rt, from);
                    const u32 w1 = word(rt, from + 4u);
                    const u32 w4 = word(rt, from + 0x10u);
                    const u32 w5 = word(rt, from + 0x14u);
                    const u32 w2 = word(rt, from + 8u);
                    const u32 b0 = byte_at(rt, from + 0xCu);
                    const u32 b1 = byte_at(rt, from + 0xDu);
                    const u32 b2 = byte_at(rt, from + 0xEu);
                    const u32 b3 = byte_at(rt, from + 0xFu);
                    --at;
                    put(rt, to + 8u, w2);
                    put(rt, to, w0);
                    put(rt, to + 4u, w1);
                    put8(rt, to + 0xCu, b0);
                    put8(rt, to + 0xDu, b1);
                    put8(rt, to + 0xEu, b2);
                    put8(rt, to + 0xFu, b3);
                    put(rt, to + 0x10u, w4);
                    put(rt, to + 0x14u, w5);
                } while (position < at);
            }
            const u32 entry = table + 0x18u * static_cast<u32>(position);
            put(rt, entry + 0x10u, s6);
            put(rt, entry + 0x14u, s7);
            put(rt, entry + 8u, s5);
            put(rt, entry, s2);
            put(rt, entry + 4u, s3);
            put8(rt, entry + 0xCu, word(rt, frame.at(0x1Cu)));
            put8(rt, entry + 0xDu, word(rt, frame.at(0x18u)));
            put8(rt, entry + 0xEu, word(rt, frame.at(0x14u)));
            put8(rt, entry + 0xFu, word(rt, frame.at(0x10u)));
            shown = position;
        }
        call_set(rt, ctx, kMakeString, {frame.at(0u), static_cast<u32>(shown)});
        const u32 target = word(rt, frame.at(0x20u));
        const u32 text = word(rt, frame.at(0u));
        if (target != frame.at(0u)) call_set(rt, ctx, kAssign, {target, text});
        call_set(rt, ctx, kRelease, {frame.at(0u)});
    }
}

// --- 0x088175B8 (a0 = a host object): builds the table of 17 subsystem handles at 0x08CE2A38 once, registers each with the host and
// runs the host's per-subsystem set-up calls ---------------------------------------------------------------------------------------------
void func_088175B8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kGuard = 0x08CE2A30u;
    constexpr u32 kTable = 0x08CE2A38u;
    constexpr u32 kBuilders[] = {0x0884D394u, 0x088586B4u, 0x08854634u, 0x0884C458u, 0x088292D0u, 0x0882462Cu,
                                 0x088350A0u, 0x08846E0Cu, 0x08845754u, 0x088445F0u, 0x088433C0u, 0x08841738u,
                                 0x08835934u, 0x088373F4u, 0x08838D64u, 0x0881A768u, 0x08817918u};
    constexpr u32 kSetups[] = {
        0x0882222Cu, 0x08822920u, 0x08823BBCu, 0x088541F0u, 0x08828D74u, 0x08834670u, 0x08834A8Cu, 0x0885B4CCu, 0x0885B5F8u, 0x0885B724u,
        0x0885B850u, 0x0885B3A0u, 0x088592D0u, 0x088593FCu, 0x088591A4u, 0x0885A7E8u, 0x0885A914u, 0x0885AA40u, 0x0885AB6Cu, 0x0885AC98u,
        0x0885ADC4u, 0x0885B01Cu, 0x0885B274u, 0x0885B148u, 0x0885A590u, 0x0885A464u, 0x0885A338u, 0x08859D5Cu, 0x08859E88u, 0x0885A20Cu,
        0x08859FB4u, 0x0885A0E0u, 0x08859C30u, 0x088598ACu, 0x088599D8u, 0x08859B04u, 0x08859780u, 0x08859654u, 0x08859528u, 0x08859078u,
        0x08858F4Cu, 0x08858E20u};
    constexpr u32 kHostMessage = 0x08C98C78u;
    const u32 host = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = host;
    ctx.gpr[18] = kGuard;
    ctx.gpr[17] = kTable;
    if (signed_byte_at(rt, kGuard) == 0) {
        if (call_set(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
            ctx.gpr[16] = kTable;
            u32 slot = kTable;
            for (const u32 builder : kBuilders) {
                put(rt, slot, call_set(rt, ctx, builder, {}));
                slot += 4u;
            }
            call_set(rt, ctx, 0x08B64494u, {kGuard});
        }
    }
    if (word(rt, kTable) != 0u) {
        u32 cursor = kTable;  // s1
        u32 previous;         // s2
        do {
            const u32 object = word(rt, host);
            ctx.gpr[16] = object;
            previous = cursor;
            ctx.gpr[18] = previous;
            if (object == 0u) call_set(rt, ctx, kPanic, {kHostMessage});
            call_set(rt, ctx, 0x08A7CC30u, {object, word(rt, cursor)});
            cursor += 4u;
            ctx.gpr[17] = cursor;
        } while (word(rt, previous + 4u) != 0u);
    }
    u32 object = word(rt, host);
    ctx.gpr[17] = object;
    ctx.gpr[16] = frame.at(8u);
    if (object == 0u) call_set(rt, ctx, kPanic, {kHostMessage});
    call_set(rt, ctx, 0x0883A4D8u, {frame.at(8u)});
    call_set(rt, ctx, 0x08A7CE50u, {object, frame.at(8u)});
    call_set(rt, ctx, kRelease, {frame.at(8u)});
    for (const u32 setup : kSetups) call_set(rt, ctx, setup, {host});

    object = word(rt, host);
    ctx.gpr[17] = object;
    ctx.gpr[16] = frame.at(4u);
    if (object == 0u) call_set(rt, ctx, kPanic, {kHostMessage});
    call_set(rt, ctx, kMakeString, {frame.at(4u), 4u});
    call_set(rt, ctx, 0x08B86E98u, {object, 0x08C98C80u, frame.at(4u)});
    call_set(rt, ctx, kRelease, {frame.at(4u)});
    object = word(rt, host);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, kPanic, {kHostMessage});
    call_set(rt, ctx, kMakeString, {frame.at(0u), 2u});
    call_set(rt, ctx, 0x08B86E98u, {object, 0x08C98C8Cu, frame.at(0u)});
    call_set(rt, ctx, kRelease, {frame.at(0u)});
    call_set(rt, ctx, 0x088213BCu, {host});
    call_set(rt, ctx, 0x0881FDECu, {host});
    call_set(rt, ctx, 0x08820C98u, {host});
}

// --- 0x08A4AFB4 (a0 = a string out, a1 = a count, a2 = a smart pointer): when the count is positive, asks the pointed object (virtual +0xC)
// --- 0x088C2724 (a0 = this): sets up the record at this+0x24 from the three members at this+4.. and steers a follower object -----------
// --- 0x089F2028 (a0 = a model, a1 = a sink object, a2 = a pair of floats at +0x18 / +0x1C, a3 / t0 = two weight tables): builds eight
// --- 0x08904A8C (a0 = an output vector, a1 = a track object, a2 = a vector): finds the segment of the track the float at a2+4 falls in
} // namespace
} // namespace new_batch_main_124
} // namespace gt::game

#define NEWMAIN124(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_124::name, gt::ReturnKind::kind)

NEWMAIN124(0x08892C28u, func_08892C28, Word);
NEWMAIN124(0x08AD90ACu, func_08AD90AC, Word);
NEWMAIN124(0x08806C44u, func_08806C44, Void);
NEWMAIN124(0x088175B8u, func_088175B8, Word);

