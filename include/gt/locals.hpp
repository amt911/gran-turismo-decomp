// The local variables that a function gives an address to (docs/superpowers/specs/2026-12-28-native-memory-design.md, part 2).
//
//     GT_FRAME(0x20u);                      // the room of the original's stack frame, 0x20 bytes
//     GT_LOCAL(StringRef, text, 4u);        // a variable in it, where the original has it
//     construct_fixed_string(game, &text);           // `&text` is a Ptr<StringRef>; where a plain address is expected, `address_of(text)`
//     release_string(game, text.characters);
//
// `frame.at(offset)` is the address of a place that has no name yet.
//
// GT_SHARED_FRAME(0x40u) is the frame of a function that does not have it for itself: arguments that do not fit in the registers go at the start
// of the caller's frame, and the callee (a variadic function, or one with more than eight) finds them there by the stack pointer. It is in the
// emulated stack in both forms. So is one whose address answers "which thread am I" (08B2E13C). `tools.native_frames` says which ones.
//
// Checked form: the room is in the emulated stack, at the original's addresses. Plain form: it is an array of this function, so in this program's
// own stack, which host/platform/turns.hpp keeps where the game's addresses reach. The variables keep their places in it: some structs are longer than we
// know, and what goes past the known end of one must fall where it does in the original. A variable that is read before it is written holds
// whatever was there, as on the console, but not the same: a build with -DGT_FRAME_PATTERN=ON fills every frame first (host/frame_pattern.hpp).
#pragma once

#include "direct_call.hpp"
#include "gt/memory.hpp"

namespace gt {

#ifdef GT_PLAIN_MEMORY

template <u32 Bytes>
class LocalFrame {
public:
#ifdef GT_FRAME_PATTERN
    LocalFrame() { std::memset(room_, GT_FRAME_PATTERN, Bytes); }
#else
    LocalFrame() {}
#endif
    LocalFrame(const LocalFrame &) = delete;
    LocalFrame &operator=(const LocalFrame &) = delete;
    u32 at(u32 offset) const { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(room_) - detail::window) + offset; }
    void close() {}  // the emulated stack was not touched
    template <typename T>
    typename detail::Stored<T>::type &local(u32 offset) { return *reinterpret_cast<typename detail::Stored<T>::type *>(room_ + offset); }

private:
    alignas(16) u8 room_[Bytes];
};

class SharedFrame : public Frame {
public:
    using Frame::Frame;
    template <typename T>
    typename detail::Stored<T>::type &local(u32 offset) { return *reinterpret_cast<typename detail::Stored<T>::type *>(detail::window + at(offset)); }
};

#define GT_FRAME(bytes)                                                     \
    [[maybe_unused]] constexpr ::gt::u32 gt_frame_bytes = bytes;            \
    [[maybe_unused]] ::gt::LocalFrame<gt_frame_bytes> frame
#define GT_SHARED_FRAME(bytes)                                              \
    [[maybe_unused]] constexpr ::gt::u32 gt_frame_bytes = bytes;            \
    ::gt::SharedFrame frame(game, gt_frame_bytes)
#define GT_LOCAL_AT(T, name, offset) auto &name = frame.template local<T>(offset)

#else

#define GT_FRAME(bytes)                  \
    [[maybe_unused]] constexpr ::gt::u32 gt_frame_bytes = bytes; \
    ::gt::Frame frame(game, gt_frame_bytes)
#define GT_LOCAL_AT(T, name, offset) const auto name = *::gt::Ptr<T>(frame.at(offset))
#define GT_SHARED_FRAME(bytes) GT_FRAME(bytes)

#endif

#define GT_LOCAL(T, name, offset)                                                                                            \
    static_assert(::gt::detail::fits(offset, ::gt::bytes_of<T>, ::gt::detail::Shape<T>::alignment, gt_frame_bytes), \
                  "the variable " #name " is outside the frame or not aligned");                                               \
    GT_LOCAL_AT(T, name, offset)

}  // namespace gt
