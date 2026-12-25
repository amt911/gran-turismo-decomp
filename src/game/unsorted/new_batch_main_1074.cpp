// Main-session batch 1074 (draft, UNVERIFIED): one large function, written from `tools.disasm` as structured C.
//
// 0x08C684A4 is libstdc++ 4.0's num_get<char, istreambuf_iterator<char>>::_M_extract_float, inlined down to its
// streambuf operations (the observations are the asm's; the names of the std pieces are the shapes they have):
//   func_08C684A4(a0 unused, a1 = &beg {streambuf, cached char}, a2 = &end {streambuf, cached char}, a3 = ios_base,
//                 t0 = &iostate, t1 = &string) -> v0:v1 = the advanced beg {streambuf, cached char}.
// The numpunct cache is facet slot `func_08B5C2B0(0x08D77484)` of the locale (built with func_08B62344(0x68) and
// func_08C661C4 / func_08B5C2F8 when the slot is empty). Its bytes: +0x10 use_grouping, +0x24 decimal point, +0x25
// thousands separator, +8/+0xC the grouping string and its size, +0x4A the literal table (lit[0] minus, lit[1] plus,
// lit[4] zero, lit[0x12] 'e', lit[0x18] 'E'). The digits are looked up with func_08B79998 (memchr over lit + 4, 10
// bytes) and translated through the pointer at 0x08CE0E14. The extracted text is appended to the string at t1 with
// the inlined push_back (func_08C75840 reserves when the capacity is short or the string is shared); a second
// stack string collects the digit group sizes and func_08B60568 verifies them against the grouping.
// A streambuf is {vtable +0, get area: gptr +8, egptr +0xC}; reading a character is `gptr < egptr ? *gptr :
// vtable[0x24](sbuf)`, bumping is `gptr < egptr ? ++gptr : vtable[0x28](sbuf)`. Every `++beg` is a bump followed by
// the read; the end iterator is read again after each (a null streambuf, or a read of -1, is "at the end").
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1074 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in order).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call: v1 = vtable (object[0]), v0 = the slot's function, then `jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
s32 sext8(u32 value) { return static_cast<s32>(static_cast<s8>(value)); }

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

constexpr u32 kEof = 0xFFFFFFFFu;
constexpr u32 kEmptyRep = 0x08D77498u;      // the shared empty string representation; its data starts 0xC later
constexpr u32 kEmptyData = kEmptyRep + 0xCu;
constexpr u32 kTerminator = 0x08CDBE28u;    // the byte written after the last character of a string

// gptr < egptr ? *gptr : underflow(sbuf)
u32 stream_peek(Runtime &rt, AllegrexContext &ctx, u32 sbuf) {
    const u32 gptr = word(rt, sbuf + 8u);
    const u32 egptr = word(rt, sbuf + 0xCu);
    if (gptr < egptr) return byte_u(rt, gptr);
    return call_virtual(rt, ctx, sbuf, 0x24u, {sbuf}).v0;
}
// ++beg's streambuf work: bump (gptr < egptr ? ++gptr : uflow(sbuf), the result unused), then the peek of the next character.
// The end of the get area is read once on the fast path and again after a uflow call.
u32 stream_bump_and_peek(Runtime &rt, AllegrexContext &ctx, u32 sbuf) {
    const u32 gptr = word(rt, sbuf + 8u);
    u32 egptr = word(rt, sbuf + 0xCu);
    if (gptr < egptr) {
        put(rt, sbuf + 8u, gptr + 1u);
    } else {
        call_virtual(rt, ctx, sbuf, 0x28u, {sbuf});
        egptr = word(rt, sbuf + 0xCu);
    }
    const u32 next = word(rt, sbuf + 8u);
    if (next < egptr) return byte_u(rt, next);
    return call_virtual(rt, ctx, sbuf, 0x24u, {sbuf}).v0;
}

// string::push_back through the string object at `slot` (its word is the data pointer; the representation sits 0xC
// before it: length +0, capacity +4, reference count +8): grow when length + 1 passes the capacity or the count is
// positive, store the byte, then count 0, the new length and the terminator.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    u32 data = word(rt, slot);
    const u32 wanted = word(rt, data - 0xCu) + 1u;
    bool grow = word(rt, data - 8u) < wanted;
    if (!grow) grow = static_cast<s32>(word(rt, data - 4u)) > 0;
    if (grow) {
        call(rt, ctx, 0x08C75840u, {slot, wanted});
        data = word(rt, slot);
    }
    put8(rt, data + word(rt, data - 0xCu), value);
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, wanted);
    put8(rt, data + wanted, byte_u(rt, kTerminator));
}

void or_into(Runtime &rt, u32 address, u32 bits) { put(rt, address, word(rt, address) | bits); }

} // namespace
} // namespace new_batch_main_1074
} // namespace gt::game

#define MAIN1074(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1074::name, gt::ReturnKind::kind)
