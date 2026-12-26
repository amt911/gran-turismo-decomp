// The printf family of the C library statically linked into GT. It is not newlib's: formatting goes
// through C++ "sink" objects (vtable at +0; the formatter at 0x08B36358 calls the sink's write for
// every run of output). Two sinks matter here:
//   string sink   +0x20 write pointer                    (sprintf: unbounded)
//   bounded sink  +0x20 write pointer, +0x24 room left   (snprintf: -1 when the output didn't fit)
// The variadic front ends spill their register arguments to the stack and pass that as the va_list.
//
// Name evidence: snprintf from its call sites ("%s/%s/rtext.rt2" into a 0x80 buffer, the catalogue
// texts "%d kg"); the others are its siblings by shape (the unbounded twin, their v- cores, the
// sinks those build on the stack).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The printf family of the C library statically linked into GT. It is not newlib's: formatting goes
// through C++ "sink" objects (vtable at +0; the formatter at 0x08B36358 calls the sink's write for
// every run of output). Two sinks matter here:
//   string sink   +0x20 write pointer                    (sprintf: unbounded)
//   bounded sink  +0x20 write pointer, +0x24 room left   (snprintf: -1 when the output didn't fit)
constexpr std::uint32_t kSinkVtable = 0x08CDA878u;
constexpr std::uint32_t kStringSinkVtable = 0x08CDA898u;
constexpr std::uint32_t kBoundedSinkVtable = 0x08CDA8B8u;
constexpr std::uint32_t kWritePointer = 0x20u;
constexpr std::uint32_t kRoomLeft = 0x24u;

} // namespace

// sink_init(sink): the base sink — its vtable, +0x1C cleared.
GT_FUNCTION(0x08B36290u, gt_libc_sink_init, Void, (Game &game, u32 sink)) {
    put(game, sink, kSinkVtable);
    put(game, sink + 0x1Cu, 0u);
}

// sink_destroy(sink): the base destructor only resets the vtable, leaving it in v0.
GT_FUNCTION(0x08B362B8u, gt_libc_sink_destroy, Word, (Game &game, u32 sink)) {
    put(game, sink, kSinkVtable);
    return kSinkVtable;
}

// string_sink_init(sink, buffer): base constructor, then the write pointer and the string vtable.
GT_FUNCTION(0x08B37314u, gt_libc_string_sink_init, Void, (Game &game, u32 sink, u32 buffer)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, sink);
    put(game, sink + kWritePointer, buffer);
    put(game, sink, kStringSinkVtable);
}

// bounded_sink_init(sink, buffer, size): base constructor, then room, vtable and write pointer.
GT_FUNCTION(0x08B3749Cu, gt_libc_bounded_sink_init, Void, (Game &game, u32 sink, u32 buffer, u32 size)) {
    Frame frame(game, 0x10u);
    gt_libc_sink_init(game, sink);
    put(game, sink + kRoomLeft, size);
    put(game, sink, kBoundedSinkVtable);
    put(game, sink + kWritePointer, buffer);
}

// string_sink_write(sink, data, length) -> length: appends without a bound.
GT_FUNCTION(0x08B373A8u, gt_libc_string_sink_write, Word, (Game &game, u32 sink, u32 data, u32 length)) {
    Frame frame(game, 0x10u);
    gt_libc_memcpy(game, word(game, sink + kWritePointer), data, length);
    put(game, sink + kWritePointer, word(game, sink + kWritePointer) + length);
    return length;
}

// bounded_sink_write(sink, data, length) -> length when it fits; otherwise copies what fits and
// returns -1 (also with no room at all).
GT_FUNCTION(0x08B37540u, gt_libc_bounded_sink_write, Word, (Game &game, u32 sink, u32 data, u32 length_word)) {
    const s32 length = static_cast<s32>(length_word);
    const s32 room = static_cast<s32>(word(game, sink + kRoomLeft));
    Frame frame(game, 0x10u);
    if (length < room) {
        gt_libc_memcpy(game, word(game, sink + kWritePointer), data, length_word);
        put(game, sink + kWritePointer, word(game, sink + kWritePointer) + length_word);
        put(game, sink + kRoomLeft, word(game, sink + kRoomLeft) - length_word);
        return length_word;
    }
    if (room != 0) {
        gt_libc_memcpy(game, word(game, sink + kWritePointer), data, static_cast<u32>(room));
        const u32 left = word(game, sink + kRoomLeft);
        put(game, sink + kRoomLeft, 0u);
        put(game, sink + kWritePointer, word(game, sink + kWritePointer) + left);
    }
    return 0xFFFFFFFFu;
}

// vsprintf(buffer, fmt, va) -> characters written; the output is NUL-terminated.
GT_FUNCTION(0x08B373ECu, gt_libc_vsprintf, Word, (Game &game, u32 buffer, u32 fmt, u32 va)) {
    Frame frame(game, 0x40u);
    const u32 sink = frame.at(0u);
    gt_libc_string_sink_init(game, sink, buffer);
    const u32 count = func_08B36358(game, sink, fmt, va);
    put8(game, word(game, sink + kWritePointer), 0u);
    func_08B37364(game, sink);
    return count;
}

// vsnprintf(buffer, size, fmt, va) -> characters written, or -1 when the output (with its NUL)
// didn't fit — then the buffer is left unterminated.
GT_FUNCTION(0x08B375C8u, gt_libc_vsnprintf, Word, (Game &game, u32 buffer, u32 size, u32 fmt, u32 va)) {
    Frame frame(game, 0x40u);
    const u32 sink = frame.at(0u);
    gt_libc_bounded_sink_init(game, sink, buffer, size);
    u32 count = func_08B36358(game, sink, fmt, va);
    if (word(game, sink + kRoomLeft) == 0u) {
        count = 0xFFFFFFFFu;
    } else {
        put8(game, word(game, sink + kWritePointer), 0u);
    }
    func_08B374FC(game, sink);
    return count;
}

// parse_decimal(const char **cursor) -> the decimal number at *cursor (0 if none); *cursor is left
// after its last digit. The formatter's width/precision reader.
GT_FUNCTION(0x08B362F0u, gt_libc_parse_decimal, Word, (Game &game, u32 cursor)) {
    u32 p = word(game, cursor);
    u32 value = 0u;
    u32 digit = static_cast<u32>(static_cast<u8>(s8_at(game, p) - '0'));
    while (digit < 10u) {
        ++p;
        value = digit + value * 10u;
        digit = static_cast<u32>(static_cast<u8>(s8_at(game, p) - '0'));
    }
    put(game, cursor, p);
    return value;
}

// func_08B36264(a, b): stores its two arguments in two globals.
GT_FUNCTION(0x08B36264u, func_08B36264, Void, (Game &game, u32 first, u32 second)) {
    put(game, 0x08D694CCu, first);
    put(game, 0x08D694C8u, second);
}

} // namespace gt::game
