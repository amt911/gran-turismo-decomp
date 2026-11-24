// New batch 975 (main session): the functions earlier drafts of new_batch_22 got wrong, re-read from tools.disasm and fixed
// where the asm differs (a lost first answer, a keyboard-shaped stop offset, a scale constant, a store order, a vtable slot
// read after the call instead of before, an unconditional clear, and the v0 the original leaves on each exit path).
// Phase A: structured C, named locals, G[n] only at the call boundary. Not verified yet (draft).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_975 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0/v1, a1 (a callee's leftover one is read by later calls) and f0 as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
         std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `cvt.s.w` of the word at `address` (the original converts a fixed-point field read as a word).
float fixed_word(Runtime &rt, u32 address) { return static_cast<float>(std::bit_cast<s32>(float_at(rt, address))); }

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// A counted block whose base is pointer - 0xC (the shared empty block 0x08D74FD0 is skipped): a positive count from
// 0x08B60804 means it is still shared, else 0x08B8542C frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}
// The same for the shared empty string 0x08D75298, freed by 0x08B93554; the original leaves 0x08D75298 in v0 when it skips.
void release_list_block(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D75298u) {
        ctx.gpr[2] = 0x08D75298u;
        return;
    }
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {pointer - 0xCu, marker});
}
// The free-list head 0x08BB2340 uses: the pool's word +0x34 while its word +0x10 is `size`, else 0x08BB1D0C(pool + 0x24,
// pool + 0x28, &size, 0x08BB1B40) answers a node whose word +0 is the new head (also stored back into pool + 0x34).
u32 pool_free_head(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 size, u32 local) {
    put(rt, local, size);
    u32 head = word(rt, pool + 0x34u);
    if (head == 0u || word(rt, head + 0x10u) != size) {
        head = word(rt, call(rt, ctx, 0x08BB1D0Cu,
                                {word(rt, pool + 0x24u), word(rt, pool + 0x28u), local, 0x08BB1B40u}));
        put(rt, pool + 0x34u, head);
    }
    return head;
}

// 0x0885C3C8 (a0 = a pointer to the object pointer, a1 passed on): 0x08B344E0(a0 + 8, a1) runs first, then the object's
// fields +4, +8, +0xC (= 1), the bytes +0x14..+0x19 (= 0), +0x10 and +0x28/+0x2C (= -1) are set, the objects at +0x7C,
// +0x80, +0x84 and +0x88 are released (0x088D5AFC, 0x0889406C, 0x08893D08, 0x088D43E4), the helper at +0x78 is released
// through its first virtual (the word at its +4, with its word +0) and freed (0x08B64654), the four records of this->word
// (0x188 bytes apart) are reset (0x0885D5E0), the words +0x1C and +0x20 are set to -1, and 0x08B3457C(a0 + 8) finishes (a
// tail call). v0 is that tail call's.

// 0x088D57A0 (a0 = a pointer to the destination pointer, a1 = the source): copies 0x60 bytes from a1 to the block
// word(a0), 0x20 bytes from a1 + 0x60 to block + 0x60, then the two bytes a1 + 0x80; 0x088EF51C(block + 0x82) and
// 0x088D4800() finish. v0 = a1 + 0x90 (what 0x088D4800 answers past the source).
void func_088D57A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = source;  // s0
    u32 destination = word(rt, holder);
    for (u32 offset = 0u; offset != 0x60u; offset += 4u) {
        put(rt, destination + offset, word(rt, source + offset));
    }
    destination = word(rt, holder);
    for (u32 offset = 0u; offset != 0x80u - 0x60u; offset += 4u) {
        put(rt, destination + 0x60u + offset, word(rt, source + 0x60u + offset));
    }
    put_byte(rt, destination + 0x80u, byte_at(rt, source + 0x80u));
    put_byte(rt, destination + (0x80u + 1u), byte_at(rt, source + (0x80u + 1u)));
    call(rt, ctx, 0x088EF51Cu, {word(rt, holder) + 0x82u});
    const u32 length = call(rt, ctx, 0x088D4800u, {});
    ctx.gpr[2] = source + length;
}

// One element of the 0xC-byte ranges below: `release(word, word + 4, marker)` and then 0x08B35254 for the element's
// first word when it is not null.
void destroy_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 marker, u32 release) {
    call(rt, ctx, release, {word(rt, element), word(rt, element + 4u), marker});
    const u32 held = word(rt, element);
    if (held != 0u) call(rt, ctx, 0x08B35254u, {held});
}

// 0x089DBCE8 and 0x089DBE58 (a0 = this, identical bodies): the vtable words 0x08CBC738 (at +0) and 0x08CBC970 (at +0x38)
// are stored, this + 0x13C and +0x138 are released (0x08A5B9EC), the counted block at this + 0x134 is freed, and three
// ranges of two 0xC-byte elements each — [this + 0x11C, this + 0x134) through 0x08C06684, [this + 0x104, this + 0x11C) and
// [this + 0xEC, this + 0x104) through 0x08BF0BF0 — are destroyed from their last element down; 0x0896BC0C(this) finishes.
void destroy_similar_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;  // s3
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x13Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x138u});
    release_counted(rt, ctx, word(rt, self + 0x134u), frame.at(3u));
    for (u32 element = self + 0x128u;;) {
        destroy_element(rt, ctx, element, frame.at(2u), 0x08C06684u);
        if (element == self + 0x11Cu) break;
        element -= 0xCu;
    }
    for (u32 element = self + 0x110u;;) {
        destroy_element(rt, ctx, element, frame.at(1u), 0x08BF0BF0u);
        if (element == self + 0x104u) break;
        element -= 0xCu;
    }
    for (u32 element = self + 0xF8u;;) {
        destroy_element(rt, ctx, element, frame.at(0u), 0x08BF0BF0u);
        if (element == self + 0xECu) break;
        element -= 0xCu;
    }
    call(rt, ctx, 0x0896BC0Cu, {self});
}

// 0x08BB2340 (a0 = begin, a1 = end, an array of object pointers): for every non-null object the reference count at +0x10
// is decremented and, when it reaches zero, the object's word +0xC goes into the first pool (0x08BB1F48, its head at
// +0x34 sized 4), the object's word +0xC is cleared and 0x08BB1FF0(object) runs, then the object itself is linked into
// the second pool (sized 0x14). v0 is the original's leftover: the last count it decremented or the depth it stored.
void func_08BB2340(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    if (begin == end) return;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = begin;  // s2
    ctx.gpr[20] = end;    // s4
    u32 cursor = begin;
    do {
        const u32 object = word(rt, cursor);
        ctx.gpr[16] = object;  // s0
        cursor += 4u;
        ctx.gpr[18] = cursor;
        if (object != 0u) {
            const u32 count = word(rt, object + 0x10u) - 1u;
            ctx.gpr[2] = count;
            put(rt, object + 0x10u, count);
            if (count == 0u) {
                const u32 first = word(rt, object + 0xCu);  // s3
                ctx.gpr[19] = first;
                const u32 pool = call(rt, ctx, 0x08BB1F48u, {});
                ctx.gpr[17] = pool;  // s1
                const u32 head = pool_free_head(rt, ctx, pool, 4u, frame.at(0u));
                if (first != 0u) {
                    const u32 next = word(rt, head + 0xCu);
                    const u32 depth = word(rt, head + 0x1Cu) - 1u;
                    ctx.gpr[2] = depth;
                    put(rt, head + 0x1Cu, depth);
                    put(rt, first, next);
                    put(rt, head + 0xCu, first);
                }
                put(rt, object + 0xCu, 0u);
                call(rt, ctx, 0x08BB1FF0u, {object});
                const u32 second_pool = call(rt, ctx, 0x08BB1F48u, {});
                ctx.gpr[17] = second_pool;
                const u32 second_head = pool_free_head(rt, ctx, second_pool, 0x14u, frame.at(0u));
                const u32 next = word(rt, second_head + 0xCu);
                const u32 depth = word(rt, second_head + 0x1Cu) - 1u;
                ctx.gpr[2] = depth;
                put(rt, second_head + 0x1Cu, depth);
                put(rt, object, next);
                put(rt, second_head + 0xCu, object);
            }
        }
    } while (cursor != end);
}

// 0x0887A28C (a0 = this, a1 = passed on): 0x08AB85F0(&local, a1) then 0x08AB856C(&local) twice — the first answer is the
// length 0x0887C798 gets, the second the one 0x0887FFBC gets — and with the local's word +0x10 positive, 0x08B62344(0x7C)
// answers a block that 0x0887FFBC gets with the second count and this's word, 0x0886A9A0(block, 3) answers a record whose
// word +0xC becomes 0x24 and whose word +0x10 gets bits 0-1 set and bit 2 cleared, 0x0886C798(&described, this's word, the
// first count) and 0x0887F7C8(block, described) connect them, 0x0886ADEC(block, 1) and 0x0886B2E8(this's word, block)
// finish, and the described block is released; the local is released too.
void func_0887A28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = self;          // s3
    ctx.gpr[16] = frame.at(8u);  // s0, the local
    call(rt, ctx, 0x08AB85F0u, {frame.at(8u), ctx.gpr[5]});
    const u32 first_count = call(rt, ctx, 0x08AB856Cu, {frame.at(8u)});
    const u32 second_count = call(rt, ctx, 0x08AB856Cu, {frame.at(8u)});
    ctx.gpr[20] = first_count;   // s4
    ctx.gpr[18] = second_count;  // s2
    if (static_cast<s32>(word(rt, frame.at(0x10u))) > 0) {
        const u32 owner = word(rt, self);
        ctx.gpr[16] = owner;
        const u32 block = call(rt, ctx, 0x08B62344u, {0x7Cu});
        ctx.gpr[17] = block;  // s1
        call(rt, ctx, 0x0887FFBCu, {block, second_count, owner});
        const u32 record = call(rt, ctx, 0x0886A9A0u, {block, 3u});
        if (record != 0u) {
            const u32 flags = word(rt, record + 0x10u);
            put(rt, record + 0xCu, 0x24u);
            put(rt, record + 0x10u, (flags | 3u) & ~4u);
        }
        call(rt, ctx, 0x0886C798u, {frame.at(4u), word(rt, self), first_count});
        call(rt, ctx, 0x0887F7C8u, {block, word(rt, frame.at(4u))});
        call(rt, ctx, 0x0886ADECu, {block, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, self), block});
        release_list_block(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
    }
    release_list_block(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
}

// 0x088D0DC4 (a0 = this, a2 = a source, a3 = a holder whose byte +0 says whether to look at all, t0 = an object): with
// the byte set, this + 0x1C (a fixed-point word) times 0x088FB028(t0) plus this + 0x20 is compared with this + 0x18
// (likewise) times 0x088FB028(t0) plus this + 0; while the second is not below the first, each of the four slots
// (0x088D6218(source + 4, index) read as a fixed-point word) that is not negative gets 0x088FB0C8 then
// 0x088FB144(t0, that, this + 4, this + 0) and, when that answers positively and the slot's word +0x184 of this is
// 0x481907FF, 0x088FB17C(t0, ...) with this's byte +0x5A set and 0x088D0C80(this, a3), whose answer becomes that word.
void func_088D0DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 object = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[16] = self;      // s0
    ctx.gpr[18] = object;    // s2
    ctx.gpr[21] = holder;    // s5
    ctx.gpr[17] = source;    // s1
    if (byte_at(rt, holder) == 0u) return;
    const float low = fixed_word(rt, self + 0x1Cu);
    call(rt, ctx, 0x088FB028u, {object});
    const float limit = psp_mul(low, ctx.fpr[0]) + float_at(rt, self + 0x20u);
    const float high = fixed_word(rt, self + 0x18u);
    call(rt, ctx, 0x088FB028u, {object});
    const float measured = psp_mul(high, ctx.fpr[0]) + float_at(rt, self);
    if (measured < limit) return;
    ctx.gpr[20] = source + 4u;  // s4
    for (u32 index = 0u; index != 4u; ++index) {
        ctx.gpr[19] = index;              // s3
        ctx.gpr[17] = self + index * 4u;  // s1
        const u32 raw = call(rt, ctx, 0x088D6218u, {source + 4u, index});
        const float value = static_cast<float>(std::bit_cast<s32>(raw));
        if (value < 0.0f) continue;
        call(rt, ctx, 0x088FB0C8u, {}, {value});
        const float converted = ctx.fpr[0];
        const s32 answer = static_cast<s32>(call(rt, ctx, 0x088FB144u, {object},
                                                 {converted, float_at(rt, self + 4u), float_at(rt, self)}));
        if (answer <= 0) continue;
        if (word(rt, self + index * 4u + 0x184u) != ((0x4819u << 16) | 0x7FFu)) continue;
        call(rt, ctx, 0x088FB17Cu, {object},
             {static_cast<float>(answer), float_at(rt, self + 4u), float_at(rt, self)});
        const float scaled = ctx.fpr[0];
        put_byte(rt, self + 0x5Au, 1u);
        const u32 next = call(rt, ctx, 0x088D0C80u, {self, holder}, {scaled});
        put(rt, self + index * 4u + 0x184u, next);
    }
}

// 0x088F9F00 (a0 = this): the object at this's word 0 holds two vectors of 4-byte elements: the first (words +0x10/+0x14)
// has each element's word released through 0x08B03A40(object + 0x1C, element) and the second (words +4/+8) each element's
// signed halfword through 0x08B03A04; 0x08BBB908(object + 0x10, begin, end) and 0x08BBB6F8(object + 4, begin, end) destroy
// the ranges, then both vectors' begin/end/capacity words are moved to the stack and cleared, and each old begin is freed
// (0x08B35254) after the range destructor ran.

// 0x088B0AA0 (a0 = a string object, a1 = a source that may be null): the object's word 0 becomes the shared empty
// string's body 0x08D752A4 (and nothing else runs when the source is null); otherwise 0x088B04F4(&local, source) and
// 0x08B957D8(object, &local) build the string and the local's block is released. Then, refreshing the object's word after
// every 0x08BAFF30(object) call (the sign of the word before it says one is needed), a leading '/' skips the '~' check
// that would else run 0x08BAFD74(object, 0, 0x08CA0A24, 10); while the last character (0x08B99E48(object, length - 1, 0)
// shortens the string) is '/' or ' ' the object is trimmed, and any other character answers the object itself.
void func_088B0AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;         // s1
    ctx.gpr[18] = 0x08D75298u;  // s2
    put(rt, self, 0x08D75298u + 0xCu);
    if (source == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    call(rt, ctx, 0x088B04F4u, {frame.at(4u), source});
    call(rt, ctx, 0x08B957D8u, {self, frame.at(4u)});
    release_list_block(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    u32 text = word(rt, self);
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    if (signed_byte_at(rt, text) != '/') {
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
        if (signed_byte_at(rt, text) != '~') {
            call(rt, ctx, 0x08BAFD74u, {self, 0u, 0x08CA0A24u, 0xAu});
            text = word(rt, self);
        }
    }
    u32 last = word(rt, text - 0xCu) - 1u;  // s0
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    for (;;) {
        const s32 character = signed_byte_at(rt, text + last);
        if (character != '/') {
            if (character != ' ') {
                ctx.gpr[2] = self;
                return;
            }
        }
        call(rt, ctx, 0x08B99E48u, {self, word(rt, text - 0xCu) - 1u, 0u});
        text = word(rt, self);
        last = word(rt, text - 0xCu) - 1u;
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
    }
}

// 0x08B8D5D8 (a0 = first, a1 = last, a2 = a needle, a3 = the needle's end, t0 = a predicate(position, needle)): the first
// position in [first, last) where the needle matches under the predicate (non-zero on a match). A one-character needle is
// a plain scan; a longer one scans for the first character and, when the rest fails, retries from the position after that
// match. v0 = the position found, or last.

// 0x08C4B5C8 (a0 = this, a1 = a 3-float vector, a2 = a 3x3 matrix): the matrix times the vector, row after row
// (`v0 * m[r0] + v1 * m[r1] + v2 * m[r2]`, the first product added to zero), stored into this. The original has two copies
// because this may be the matrix itself: when it is, every element is read before the stores and v0/v1 end as the first
// and third results; otherwise each row is stored before the next row is read and v0/v1 keep the entry values.
void func_08C4B5C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 matrix = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 4u);
    const float z = float_at(rt, vector + 8u);
    if (self == matrix) {
        float elements[9];
        for (unsigned index = 0u; index < 9u; ++index) elements[index] = float_at(rt, matrix + index * 4u);
        float result[3];
        for (unsigned row = 0u; row < 3u; ++row) {
            float value = psp_mul(x, elements[row * 3u]) + 0.0f;
            value = value + psp_mul(y, elements[row * 3u + 1u]);
            result[row] = value + psp_mul(z, elements[row * 3u + 2u]);
        }
        put_float(rt, self, result[0]);
        put_float(rt, self + 4u, result[1]);
        put_float(rt, self + 8u, result[2]);
        ctx.gpr[2] = std::bit_cast<u32>(result[0]);
        ctx.gpr[3] = std::bit_cast<u32>(result[2]);
        return;
    }
    for (unsigned row = 0u; row < 3u; ++row) {
        const float a = float_at(rt, matrix + row * 0xCu);
        const float b = float_at(rt, matrix + row * 0xCu + 4u);
        const float c = float_at(rt, matrix + row * 0xCu + 8u);
        const float px = float_at(rt, vector);
        const float py = float_at(rt, vector + 4u);
        const float pz = float_at(rt, vector + 8u);
        float value = psp_mul(px, a) + 0.0f;
        value = value + psp_mul(py, b);
        value = value + psp_mul(pz, c);
        put_float(rt, self + row * 4u, value);
    }
}

// 0x088726B8 (a0 = this, a1 = a position, a2 = three floats, f12 = an angle that is negated first): a 4x4 matrix at sp
// (the negated angle at +8, ones at +0xC and +0x14) is built with 0x08B4E648(matrix, a1) and a second at sp + 0x60 (ones
// on its diagonal, the three floats in its last column) with 0x08B4E9D4(matrix, &second); the three rotations
// 0x08B4F3B0(matrix, a2 + 4), 0x08B4F2E4(matrix, a2), 0x08B4F47C(matrix, a2 + 8) and 0x08B4A774(&first, matrix, &first)
// compose them, then the same rotations and 0x08B4A774(&second, matrix, &second) do it again; 0x08AF43B4(this + 0xC, a1),
// 0x08AF43D0(this + 0xC, &first) and 0x08AF43EC(this + 0xC, &second) finish.

// 0x0890FC28 (a0 = a destination, a1 = an object, a2 unused, a3 = a source whose word 0 is a vtable, f12 = a scale): the
// source's virtual +0xC(source, 0, 0) answers a node that, when its +8 virtual answers a positive count, is replaced by
// the answer of its +0xC virtual; 0x0890FAD0(a0, a1, node, scale) runs, then the node's +0x60 virtual decides
// 0x08AB8774(a1, 2 or 0); the destination's signed byte +0x28 is read, the node's +0x74 virtual answers another node
// whose +0x18 virtual (scale 2.0, 10.0) or, failing, whose +0x1C (1.5 when set) or +0x20 (1.0 and 30.0 when clear, else
// 1.5 and 10.0) settle the scales; 0x08AB8970(a1, byte, that scale) runs and 0x08AB8768(a1) finishes (a tail call).

// 0x089B8F38 (a0 = this, a1 = a list node, a2 = a holder): 0x08A5BA28(node, node) runs and the node's word +0x48, when
// set, goes through 0x089B8BAC(node + 0x48, node); this's word +4 gets its virtual +0x18C(node, holder) while
// 0x08B344EC(0x08CF4C2C) holds a lock, the node is spliced between the holder's neighbours (word +0x50 and +0x54: the two
// ends are rewired, this's words +0xC and +0x10 take the node when they are missing, and the node's +0x50/+0x54 take the
// holder's) with 0x089BA6CC(node, this) and 0x089BA6CC(holder, 0) on either side; 0x08B34584(0x08CF4C2C) releases the lock,
// 0x08A7DE18(this's word +4, 0x08A7BCC0(holder)) registers, 0x08A5B970(holder) and 0x08A7BDB0(node) run, a local
// description (0x08B85EB8(&local, 0x08A7BDB0(node), &marker)) is handed to the node's vtable word +0x108, the local's
// block is released and this's word +4 gets virtual +0x188(node).

// 0x08ABEF54 and 0x08ABF0D0 (a0 = this, identical bodies): the vtable word 0x08CD6390 is stored, 0x08ABF6C0(this + 0x144)
// and 0x08B28DC4(this + 0x11C) run, and for each of the 16 entries this + 0x110 / +0x114 / +0x118 (0x10 bytes apart,
// downwards from the highest) the +0x110 word is cleared and, when the +0x118 word is set, the array of 0x20-byte elements
// at +0x114 (their count in its word -4) is released through its first virtual from the last element down and its storage
// freed (0x08B61FC0), the +0x118 block too, and both words cleared. The vtable word 0x08CD63D8 is stored last (v0 = it).
void destroy_entry_array(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    put(rt, self, 0x08CD6390u);
    call(rt, ctx, 0x08ABF6C0u, {self + 0x144u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x11Cu});
    for (u32 index = 0u; index != 16u; ++index) {
        const u32 third = self + 0x110u - index * 0x10u;
        const u32 second = self + 0x114u - index * 0x10u;
        const u32 first = self + 0x118u - index * 0x10u;
        const u32 block = word(rt, first);  // read before the delay slot's store
        put(rt, third, 0u);
        if (block == 0u) continue;
        const u32 elements = word(rt, second);
        u32 begin = elements;
        if (elements != 0u) {
            const u32 end = elements + (word(rt, elements - 4u) << 5);
            if (elements != end) {
                u32 element = end - 0x20u;
                for (;;) {
                    const u32 destroyed = element;
                    call_indirect(rt, ctx, word(rt, word(rt, element)), {element});
                    begin = word(rt, second);
                    if (begin == destroyed) break;
                    element -= 0x20u;
                }
            }
            call(rt, ctx, 0x08B61FC0u, {begin - 4u});
        }
        if (word(rt, first) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, first)});
        put(rt, second, 0u);
        put(rt, first, 0u);
    }
    put(rt, self, 0x08CD63D8u);
    ctx.gpr[2] = 0x08CD63D8u;
}
void func_08ABEF54(Runtime &rt, AllegrexContext &ctx) { destroy_entry_array(rt, ctx); }

// 0x08865FF4 (a0 = this): nothing when this's word +8 or its byte +0x18 is clear; with the byte +0x19 set,
// 0x0892BB10() answers a state whose words +0x20 and +0x28 are taken, and bit 7 of (the state's +0x20 except this's
// +0x1C) selects whether 0x088DE9CC(this's word +8) and 0x088D9CCC answer a positive flag (else the byte +0x24); without
// it the same two calls answer that flag and this's +0x1C/+0x20 are cleared. The flag then runs 0x088DA0BC(this's word +8)
// and, when that answers non-zero, 0x08865F7C(this, the other flag) or 0x088D7744(this's word +8, flag) and, when this's
// word +0x10 is set, 0x088936A4(word, &record of the flag and the 0x088DE9CC answer). v0 follows the asm on every exit.

} // namespace
} // namespace new_batch_main_975
} // namespace gt::game

#define NEW975(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_975::name, gt::ReturnKind::kind)
NEW975(0x0887A28Cu, func_0887A28C, Word);
NEW975(0x088B0AA0u, func_088B0AA0, Word);
NEW975(0x088D0DC4u, func_088D0DC4, Word);
NEW975(0x088D57A0u, func_088D57A0, Word);
NEW975(0x08ABEF54u, func_08ABEF54, Word);
NEW975(0x08BB2340u, func_08BB2340, Word);
NEW975(0x08C4B5C8u, func_08C4B5C8, Word);
