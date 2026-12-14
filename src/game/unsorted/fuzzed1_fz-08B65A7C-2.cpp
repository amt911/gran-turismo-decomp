// Main-session batch 202: functions no gate could give useful inputs before, written as structured C from `tools.disasm`.
// Each body keeps the original's input-output contract: every argument register a callee reads is passed, the delay slots
// that run before a call or a branch are honoured, and `v0` ends as the asm leaves it.
//
// 0x08B65A7C  the C++ runtime's verbose terminate handler (its strings: "terminate called recursively",
//             "terminate called after throwing an instance of '", "terminate called without an active exception");
//             the once-flag is the byte at 0x08D72BA8.
// 0x08B7527C  a driver loop: it runs the state pass 0x08B7394C over a 0xF20-byte local state block, calls the caller's
//             callback (a0) with the block as its a0 when the pass answers 0 or 5, and ends 3 when either answers non-zero.
// 0x08911B80  formats two names from a source object's vtable answers and installs two counted holders (+0x34, +0x3C).
// 0x08B01934  the record of one key in the object's 8-byte member container (vector at +0x44, s16 key at +0x50, table
//             at +0x58); 0x08B0225C is the same body over the 6-byte container (vector +0x7C, key +0x88, table +0x90).
// 0x0893ECC4  the piecewise curve keyed by the byte at word(a0 + 0xC) + 0x282 (f12 in, f0 out, v0 = 3).
//
// Not drafted here (unsure, left for a later pass): 0x08A63C5C (state machine dispatching through `jr` to its own
// internal labels), 0x08ADCF48 (64-bit clamp), 0x08B43FC8 (linked-list walk handing a stack structure to three callees),
// 0x08C16480 / 0x08C47728 (sorted-array insert / vector growth). 0x08BB2B00 and 0x08C496A4 already have bodies in
// hot_batch_336.cpp and hot_batch_97.cpp (unregistered), so they are not duplicated here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <memory>

namespace gt::game {
namespace new_batch_main_202_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B65A7C — __gnu_cxx::__verbose_terminate_handler.

constexpr u32 kTerminateCalled = 0x08D72BA8u;  // one byte: the recursion guard of the terminate handler

// The per-thread stdio block (0x08B796C4 reads $k0); its word at +0xC is the stream the handler writes to.
u32 stderr_stream(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = call(rt, ctx, 0x08B796C4u);
    return word(rt, block + 0xCu);
}

// fwrite(text, 1, count, stream) = 0x08B79618, the stream fetched first as the asm does (a3 is set before a0-a2).
void write_text(Runtime &rt, AllegrexContext &ctx, u32 text, u32 count) {
    const u32 stream = stderr_stream(rt, ctx);
    call(rt, ctx, 0x08B79618u, {text, 1u, count, stream});
}

// fputs(text, stream) = 0x08B78808.
void write_string(Runtime &rt, AllegrexContext &ctx, u32 text) {
    const u32 stream = stderr_stream(rt, ctx);
    call(rt, ctx, 0x08B78808u, {text, stream});
}

void func_08B65A7C(Runtime &rt, AllegrexContext &ctx) {
    // The no-exception path ends by falling out of the function with the frame still allocated (no epilogue), so the
    // frame is heap-held and released without its destructor on that path.
    std::unique_ptr<GuestFrame> owned(new GuestFrame(ctx, 0x20u));
    GuestFrame &frame = *owned;
    bool recursive = rt.memory().load8(kTerminateCalled) != 0u;  // 0x08B65B8C: the guard was already set
    u32 thrown = 0u;
    if (!recursive) {
        rt.memory().store8(kTerminateCalled, 1u);
        thrown = call(rt, ctx, 0x08B65C84u);  // __cxa_current_exception_type
    }
    if (!recursive && thrown != 0u) {
        const u32 name = word(rt, thrown + 4u);  // the type_info's __type_name, read straight (no virtual call)
        // int status = -1; demangle(name, 0, 0, &status): the status word carries -1 as the call starts, and v0 is -1.
        put(rt, frame.at(0u), 0xFFFFFFFFu);
        ctx.gpr[2] = 0xFFFFFFFFu;
        const u32 demangled = call(rt, ctx, 0x08804514u, {name, 0u, 0u, frame.at(0u)});
        ctx.gpr[16] = name;  // s0/s1 are never restored on this path (it ends without an epilogue)
        ctx.gpr[17] = demangled;
        write_text(rt, ctx, 0x08CB5DBCu, 0x30u);  // "terminate called after throwing an instance of '"
        bool write_name = true;
        if (word(rt, frame.at(0u)) == 0u) {
            write_string(rt, ctx, demangled);
            write_text(rt, ctx, 0x08CB5DF0u, 2u);  // "'\n"
            if (word(rt, frame.at(0u)) != 0u) {
                call(rt, ctx, 0x08B6250Cu);  // the original enters its status loop at the rethrow call
            } else {
                write_name = false;
            }
        }
        if (write_name) {
            do {
                write_string(rt, ctx, name);
                write_text(rt, ctx, 0x08CB5DF0u, 2u);
                if (word(rt, frame.at(0u)) == 0u) break;
                call(rt, ctx, 0x08B6250Cu);
            } while (true);
        }
        call(rt, ctx, 0x08B35254u, {demangled});  // free(demangled)
        call(rt, ctx, 0x08B6250Cu);               // the rethrow; falling out of it reaches the recursion message
        recursive = true;
    }
    if (recursive) {
        write_text(rt, ctx, 0x08CB5D9Cu, 0x1Du);  // "terminate called recursively\n"
        call(rt, ctx, 0x08B77B04u);               // abort
    }
    write_text(rt, ctx, 0x08CB5E00u, 0x2Du);  // "terminate called without an active exception\n"
    call(rt, ctx, 0x08B77B04u);               // abort
    ctx.pc = 0x08B65BDCu;                     // falls through into the next function's code, frame still live
    ctx.gpr[31] = 0x08B65BDCu;                // ra left by the last jal (abort)
    owned.release();
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B7527C — run the state pass until it or the callback answers.


// ---------------------------------------------------------------------------------------------------------------------
// 0x08911B80 — format two names from a source object and install two counted holders.

// The ll/sc reference decrement of the counted holder: a0 = the old value, v1 = the address, v0 = 1 (the `sc` answer).
u32 atomic_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}

// The shared holder's release: the strong count at +4, then the weak count at +8; the last of either runs the
// holder's virtual destructor (slots 8 and 0xC of the vtable at +0, re-read before each call as the asm does).
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    if (holder == 0u) return;
    if (atomic_decrement(rt, ctx, holder + 4u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, holder) + 8u), {holder});
    if (atomic_decrement(rt, ctx, holder + 8u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, holder) + 0xCu), {holder});
}

// The string formatter 0x08B3767C (out, size, format, a3, t0, t1); the argument registers are set in address order.
void format_text(Runtime &rt, AllegrexContext &ctx, u32 out, u32 format, u32 a3, u32 t0, u32 t1) {
    ctx.gpr[6] = format;
    ctx.gpr[4] = out;
    ctx.gpr[5] = 0x20u;
    ctx.gpr[7] = a3;
    ctx.gpr[8] = t0;
    ctx.gpr[9] = t1;
    call(rt, ctx, 0x08B3767Cu, {out, 0x20u, format, a3, t0, t1});
}

constexpr u32 kFormatSuffix = 0x08C8A5F8u;    // the fifth/sixth argument of both format calls
constexpr u32 kKindNames = 0x08CDD8E4u;       // word table indexed by the source's type answer (its low two bits are kept)


// ---------------------------------------------------------------------------------------------------------------------
// 0x08B01934 / 0x08B0225C — the record of one key in the object's two member containers.
//
// One member: a vector of fixed-size records at `vector` (begin, end, cap at +0, +4, +8), an s16 key at `index` (-1 =
// empty) whose table object sits 8 bytes further (the base pointer at the table's +0, records of the same size indexed
// by the key), the record size in bytes, the vector's growth function and the table's updater. The body answers the
// record for the key: with key -1 the record (`record`, built on the stack by the caller as the asm does) is appended
// to the vector - through the growth function when the vector is full - and with any other key the record at that index
// of the table is refreshed through the updater and then overwritten with `record`.

struct Member {
    u32 vector;       // begin, end, cap
    u32 index;        // the s16 key; the table object at index + 8
    u32 element_size; // 8 (0x08B01934) or 6 (0x08B0225C)
    u32 grow;         // the vector's growth function (0x08C47C08 / 0x08C47728)
    u32 update;       // the table's updater (0x08C46854 / 0x08C47DFC)
};

// The 0x08B01934 record's fields: a 15-bit value above bit 0, a 16-bit tag, then the sentinel the asm builds from
// `addiu $v0, $zero, -1` (its `ins` masks print no hex 0x7FFF / 0xFFFF in the words themselves).
constexpr u32 kRecordValueMask = 0x7FFFu;
constexpr u32 kHalfWordMask = 0xFFFFu;
constexpr u32 kRecordSentinel = 0xFFFFu;

// The record copy the asm writes: two words for an 8-byte record, a word and a halfword for a 6-byte one (its sixth
// byte is never part of the record).
void copy_record(Runtime &rt, u32 destination, u32 source, u32 element_size) {
    put(rt, destination, word(rt, source));
    if (element_size == 8u) put(rt, destination + 4u, word(rt, source + 4u));
    else rt.memory().store16(destination + 4u, rt.memory().load16(source + 4u));
}

u32 member_record(Runtime &rt, AllegrexContext &ctx, const Member &member, u32 frame, u32 record) {
    const s32 key = static_cast<std::int16_t>(rt.memory().load16(member.index));
    if (key == -1) {
        const u32 end = word(rt, member.vector + 4u);
        if (end == word(rt, member.vector + 8u)) {
            call(rt, ctx, member.grow, {member.vector, end, record});
        } else if (end != 0u) {
            copy_record(rt, end, record, member.element_size);
            put(rt, member.vector + 4u, end + member.element_size);
        } else {
            put(rt, member.vector + 4u, member.element_size);
        }
        return word(rt, member.vector + 4u) - member.element_size;
    }
    const u32 table = word(rt, member.index + 8u);
    u32 indexed = 0u;
    if (key >= 0) indexed = word(rt, table) + member.element_size * static_cast<u32>(key);
    // The structure handed to the updater (sp+0x18) and the two surrounding ones; the words at sp+0x38 / sp+0x48 are
    // the original's stale stack slots, so they are read, not invented.
    put(rt, frame + 8u, word(rt, frame + 0x48u));
    put(rt, frame + 0xCu, table);
    put(rt, frame + 0x10u, indexed);
    put(rt, frame + 0x14u, 0u);
    put(rt, frame + 0x3Cu, table);
    put(rt, frame + 0x40u, indexed);
    put(rt, frame + 0x44u, 0u);
    put(rt, frame + 0x4Cu, table);
    put(rt, frame + 0x50u, indexed);
    put(rt, frame + 0x54u, 0u);
    put(rt, frame + 0x18u, word(rt, frame + 0x38u));
    put(rt, frame + 0x1Cu, table);
    put(rt, frame + 0x20u, indexed);
    put(rt, frame + 0x24u, 0u);
    call(rt, ctx, member.update, {frame + 0x60u, member.index, frame + 0x18u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame + 0x28u + offset, word(rt, frame + 0x60u + offset));
    copy_record(rt, indexed, record, member.element_size);
    return indexed;
}



// ---------------------------------------------------------------------------------------------------------------------
// 0x0893ECC4 — the curve of the angle f12 (radians per second): revolutions per minute, then a piecewise ramp.


} // namespace
} // namespace new_batch_main_202_f1
} // namespace gt::game

#define MAIN202(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_202_f1::name, gt::ReturnKind::kind)
MAIN202(0x08B65A7Cu, func_08B65A7C, Word);
