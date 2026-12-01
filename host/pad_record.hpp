// GT_PAD_RECORD=<file>: record what the game reads from the pad and the disc pages it loads, for tools/pad_record.py to
// turn into a pad route (spec docs/superpowers/specs/2026-11-30-pad-route-recorder-design.md § 1). Lines:
//   # gt-pad-record 1 <header>             once, first
//   P <vblank> <buttons, 8 hex digits> <x> <y>   whenever any of the three changed
//   S <vblank> 0x<offset>                  every absolute seek the game makes (the WAIT:seek signal)
// <vblank> is gt::pad_script_vblanks(), the clock pad routes count in. Every line is flushed (a crash keeps the session).
#pragma once

#include <cstdint>
#include <ostream>
#include <string>

namespace gt {

class PadRecorder {
public:
    PadRecorder(std::ostream &out, const std::string &header);
    void pad(std::uint64_t vblank, std::uint32_t buttons, std::uint8_t x, std::uint8_t y);
    void seek(std::uint64_t vblank, std::uint64_t offset);

private:
    std::ostream &out_;
    bool any_{};
    std::uint32_t buttons_{};
    std::uint8_t x_{}, y_{};
};

// Opens GT_PAD_RECORD and writes the header (decomp = the run's --decomp mode); false when the variable is not set.
// Exits 2 with a message when it is set but the file cannot be written.
bool pad_record_start(const std::string &decomp);
void pad_record_pad(std::uint64_t vblank, std::uint32_t buttons, std::uint8_t x, std::uint8_t y);  // no-op unless started
void pad_record_seek(std::uint64_t vblank, std::uint64_t offset);                                 // no-op unless started

}  // namespace gt
