#include "utility_dialog.hpp"

#include "psprecomp/common.hpp"

#include <iostream>
#include <string>

namespace gt::dialogs {
namespace {

// The block of a message (PPSSPP v1.20.4, Core/Dialog/PSPMsgDialog.h:37). It grew with the console's software: the oldest
// form ends at the options, the next one after the button, and the newest has the texts of the buttons after it.
constexpr std::uint32_t kCommonResult = 0x1Cu;
constexpr std::uint32_t kCommonBytes = 0x30u;
constexpr std::uint32_t kResult = 0x30u;
constexpr std::uint32_t kType = 0x34u;
constexpr std::uint32_t kErrorNumber = 0x38u;
constexpr std::uint32_t kText = 0x3Cu;
constexpr std::uint32_t kTextBytes = 0x200u;
constexpr std::uint32_t kOptions = 0x23Cu;
constexpr std::uint32_t kButton = 0x240u;
constexpr std::uint32_t kOldestBytes = 572u;
constexpr std::uint32_t kButtonBytes = 580u;
constexpr std::uint32_t kNewestBytes = 708u;

constexpr std::uint32_t kYesNo = 0x10u;
constexpr std::uint32_t kNoCancel = 0x80u;

constexpr std::uint32_t kTakenAway = 2u;  // Core/Dialog/PSPDialog.h:30

// Which button closed the message (PSPMsgDialog.cpp:313-332): 0 none, 1 yes or OK, 2 no, 3 cancel. Cancel, because this
// host does not show the question and a yes could delete something; without a cancel, the choice that does the least.
std::uint32_t button_of(std::uint32_t bytes, std::uint32_t options) {
    const bool newest = bytes >= kNewestBytes;
    if (newest && (options & kNoCancel) != 0u) return (options & kYesNo) != 0u ? 2u : 1u;
    return newest || (options & kYesNo) != 0u ? 3u : 0u;
}

void close_message(psprecomp::GuestMemory &memory, std::uint32_t parameters) {
    const std::uint32_t bytes = memory.load32(parameters);
    memory.store32(parameters + kResult, 0u);
    std::uint32_t button = 0u;
    if (bytes >= kButtonBytes) {
        button = button_of(bytes, memory.load32(parameters + kOptions));
        memory.store32(parameters + kButton, button);
    }
    constexpr const char *kNames[] = {"closed", "answered OK", "answered no", "cancelled"};
    std::cerr << "[dialog] a message of the game, " << kNames[button] << " by this host, which does not draw it: ";
    if (memory.load32(parameters + kType) == 0u) {
        std::cerr << "error " << psprecomp::hex32(memory.load32(parameters + kErrorNumber)) << "\n";
    } else {
        std::cerr << memory.read_c_string(parameters + kText, kTextBytes) << "\n";
    }
}

} // namespace

std::uint32_t Dialogs::start(Kind kind, psprecomp::GuestMemory &memory, std::uint32_t parameters) {
    const bool open = started_ && status_ != kNone;
    if (open && kind != kind_ && status_ != kClosing) return kWrongKind;
    if (open && kind == kind_) return kInvalidStatus;
    const std::uint32_t least = kind == Kind::Message ? kOldestBytes : kCommonBytes;
    if (parameters == 0u || !memory.contains(parameters, 4u)) return kInvalidParameters;
    const std::uint32_t bytes = memory.load32(parameters);
    if (bytes < least || !memory.contains(parameters, bytes)) return kInvalidParameters;
    started_ = true;
    kind_ = kind;
    status_ = kStarting;
    parameters_ = parameters;
    return 0u;
}

std::uint32_t Dialogs::update(Kind kind, psprecomp::GuestMemory &memory) {
    if (!started_ || kind != kind_) return kWrongKind;
    if (status_ != kRunning) return kInvalidStatus;
    if (kind == Kind::Message) {
        close_message(memory, parameters_);
    } else {
        memory.store32(parameters_ + kCommonResult, kTakenAway);
        std::cerr << "[dialog] the game asked to connect to a network; this host has none\n";
    }
    status_ = kFinished;
    return 0u;
}

std::uint32_t Dialogs::status(Kind kind) {
    if (!started_ || kind != kind_) return kWrongKind;
    const Status said = status_;
    if (said == kStarting) status_ = kRunning;
    if (said == kClosing) status_ = kNone;
    return said;
}

std::uint32_t Dialogs::shut_down(Kind kind) {
    if (!started_ || kind != kind_) return kWrongKind;
    if (status_ != kFinished) return kInvalidStatus;
    status_ = kClosing;
    return 0u;
}

std::uint32_t Dialogs::abort(Kind kind) {
    if (!started_ || kind != kind_) return kWrongKind;
    return status_ == kRunning ? 0u : kInvalidStatus;  // the next update ends it in any case
}

void install(psprecomp::Runtime &runtime) {
    static Dialogs dialogs;
    using psprecomp::AllegrexContext;
    using psprecomp::Runtime;
    // sceUtilityMsgDialog: InitStart(parameters), GetStatus(), Update(frames), ShutdownStart(), Abort()
    runtime.register_hle("sceUtility", 0x2AD8E239u, [](Runtime &rt, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.start(Kind::Message, rt.memory(), ctx.gpr[4])); });
    runtime.register_hle("sceUtility", 0x9A1C91D7u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.status(Kind::Message)); });
    runtime.register_hle("sceUtility", 0x95FC253Bu, [](Runtime &rt, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.update(Kind::Message, rt.memory())); });
    runtime.register_hle("sceUtility", 0x67AF3428u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.shut_down(Kind::Message)); });
    runtime.register_hle("sceUtility", 0x4928BD96u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.abort(Kind::Message)); });
    // sceUtilityNetconf: InitStart(parameters), GetStatus(), Update(frames), ShutdownStart()
    runtime.register_hle("sceUtility", 0x4DB1E739u, [](Runtime &rt, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.start(Kind::Network, rt.memory(), ctx.gpr[4])); });
    runtime.register_hle("sceUtility", 0x6332AA39u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.status(Kind::Network)); });
    runtime.register_hle("sceUtility", 0x91E70E35u, [](Runtime &rt, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.update(Kind::Network, rt.memory())); });
    runtime.register_hle("sceUtility", 0xF88155F6u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, dialogs.shut_down(Kind::Network)); });
}

} // namespace gt::dialogs
