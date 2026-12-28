// The console's own dialogs, which cover the game while they are open: a message, and connecting to a network. This host
// does not draw them, so each one closes by itself, with the answer of a person who presses cancel. The saved games' own
// dialog is in gt_kernel.cpp.
#pragma once

#include "psprecomp/runtime.hpp"

#include <cstdint>

namespace gt::dialogs {

enum class Kind { Message, Network };

// What the game asks for in every frame (PPSSPP v1.20.4, Core/Dialog/PSPDialog.h:58).
enum Status : std::uint32_t { kNone = 0u, kStarting = 1u, kRunning = 2u, kFinished = 3u, kClosing = 4u };

inline constexpr std::uint32_t kInvalidStatus = 0x80110001u;  // Core/HLE/ErrorCodes.h:308-310
inline constexpr std::uint32_t kInvalidParameters = 0x80110004u;
inline constexpr std::uint32_t kWrongKind = 0x80110005u;

// There is one screen, so there is one dialog: a question about the other kind is an error (Core/HLE/sceUtility.cpp:699-830).
class Dialogs {
  public:
    std::uint32_t start(Kind kind, psprecomp::GuestMemory &memory, std::uint32_t parameters);
    std::uint32_t update(Kind kind, psprecomp::GuestMemory &memory);
    // Starting and closing last until somebody asks for them once.
    std::uint32_t status(Kind kind);
    std::uint32_t shut_down(Kind kind);
    // The dialog closes at its next update.
    std::uint32_t abort(Kind kind);

  private:
    bool started_{};  // no kind before the first dialog
    Kind kind_{};
    Status status_{kNone};
    std::uint32_t parameters_{};
};

// The nine functions of the system that the game uses for these two dialogs.
void install(psprecomp::Runtime &runtime);

} // namespace gt::dialogs
