// Unit tests for the console's own dialogs (host/utility_dialog.hpp): what the game sees from the start of one to its end,
// and what it reads as the answer. Plain executable, run by CTest.
#include "utility_dialog.hpp"

#include "psprecomp/runtime.hpp"

#include <cstdio>
#include <string_view>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr std::uint32_t kBlock = 0x08900000u;
constexpr std::uint32_t kText = 1u, kYesNo = 0x10u, kOk = 0x20u, kNoCancel = 0x80u, kDefaultNo = 0x100u;

// A message of the game: the console's common part, then result, type, error number, the text, options and the button.
void message(psprecomp::GuestMemory &memory, std::uint32_t size, std::uint32_t options, std::string_view text = "Delete it?") {
    memory.zero(kBlock, 0x300u);
    memory.store32(kBlock, size);
    memory.store32(kBlock + 0x30u, 0xAAAAAAAAu);
    memory.store32(kBlock + 0x34u, kText);
    for (std::uint32_t i = 0u; i < text.size(); ++i) memory.store8(kBlock + 0x3Cu + i, static_cast<std::uint8_t>(text[i]));
    if (size >= 580u) {
        memory.store32(kBlock + 0x23Cu, options);
        memory.store32(kBlock + 0x240u, 0xBBBBBBBBu);
    }
    memory.store32(kBlock + 0x244u, 0xCCCCCCCCu);  // after the block of the size with a button
}

} // namespace

int main() {
    using namespace gt::dialogs;
    psprecomp::Runtime rt;
    auto &memory = rt.memory();

    {  // The whole life of a message, asked as the game does (0x08ACC504): the status, then what it calls for.
        Dialogs dialogs;
        check(dialogs.status(Kind::Message) == kWrongKind, "before the first one there is no dialog of any kind");
        check(dialogs.update(Kind::Message, memory) == kWrongKind && dialogs.shut_down(Kind::Message) == kWrongKind, "nor anything to update or to close");
        message(memory, 580u, kYesNo);
        check(dialogs.start(Kind::Message, memory, kBlock) == 0u, "a message starts");
        check(dialogs.start(Kind::Message, memory, kBlock) == kInvalidStatus, "not twice");
        check(dialogs.update(Kind::Message, memory) == kInvalidStatus, "no update before it runs");
        check(dialogs.status(Kind::Message) == kStarting && dialogs.status(Kind::Message) == kRunning, "it starts, then runs");
        check(memory.load32(kBlock + 0x240u) == 0xBBBBBBBBu, "no answer before the update");
        check(dialogs.shut_down(Kind::Message) == kInvalidStatus, "it is not closed while it runs");
        check(dialogs.update(Kind::Message, memory) == 0u && dialogs.status(Kind::Message) == kFinished, "one update ends it");
        check(memory.load32(kBlock + 0x30u) == 0u, "it went well");
        check(memory.load32(kBlock + 0x240u) == 3u, "yes or no: the answer is cancel, which does nothing");
        check(memory.load32(kBlock + 0x244u) == 0xCCCCCCCCu, "nothing is written after the block");
        check(dialogs.shut_down(Kind::Message) == 0u, "the game closes it");
        check(dialogs.status(Kind::Message) == kClosing && dialogs.status(Kind::Message) == kNone, "it closes, then there is none");
        check(dialogs.status(Kind::Message) == kNone, "and there is still none");
        check(dialogs.start(Kind::Message, memory, kBlock) == 0u, "another one can start");
    }

    const auto button = [&](std::uint32_t size, std::uint32_t options) {
        Dialogs dialogs;
        message(memory, size, options);
        dialogs.start(Kind::Message, memory, kBlock);
        dialogs.status(Kind::Message);
        dialogs.update(Kind::Message, memory);
        return memory.load32(kBlock + 0x240u);
    };
    check(button(580u, 0u) == 0u, "a message with nothing to choose has no button");
    check(button(708u, kOk) == 3u, "the newest form always says which button: cancel");
    check(button(708u, kYesNo | kNoCancel) == 2u, "where there is no cancel, the answer is no");
    check(button(708u, kYesNo | kNoCancel | kDefaultNo) == 2u, "whichever was lit first");
    check(button(708u, kOk | kNoCancel) == 1u, "where there is only OK, OK");
    message(memory, 572u, 0u);
    memory.store32(kBlock + 0x240u, 0xDDDDDDDDu);
    {
        Dialogs dialogs;
        dialogs.start(Kind::Message, memory, kBlock);
        dialogs.status(Kind::Message);
        dialogs.update(Kind::Message, memory);
        check(memory.load32(kBlock + 0x240u) == 0xDDDDDDDDu, "the oldest form has no room for a button");
    }

    {  // The game takes a message away before it ends.
        Dialogs dialogs;
        message(memory, 580u, kYesNo);
        dialogs.start(Kind::Message, memory, kBlock);
        check(dialogs.abort(Kind::Message) == kInvalidStatus, "not before it runs");
        dialogs.status(Kind::Message);
        check(dialogs.abort(Kind::Message) == 0u && dialogs.status(Kind::Message) == kRunning, "it runs until the next update");
        check(dialogs.update(Kind::Message, memory) == 0u && dialogs.status(Kind::Message) == kFinished, "which ends it");
    }

    {  // Connecting to a network.
        Dialogs dialogs;
        memory.zero(kBlock, 0x60u);
        memory.store32(kBlock, 0x44u);
        check(dialogs.start(Kind::Network, memory, kBlock) == 0u && dialogs.status(Kind::Network) == kStarting, "it starts");
        check(dialogs.status(Kind::Message) == kWrongKind, "a question about a message is an error now");
        check(dialogs.start(Kind::Message, memory, kBlock) == kWrongKind, "and a message cannot start on top");
        check(dialogs.update(Kind::Network, memory) == 0u && dialogs.status(Kind::Network) == kFinished, "one update ends it");
        check(memory.load32(kBlock + 0x1Cu) == 2u, "nobody connected: it was taken away");
        dialogs.shut_down(Kind::Network);
        dialogs.status(Kind::Network);
        message(memory, 580u, 0u);
        check(dialogs.start(Kind::Message, memory, kBlock) == 0u, "with that one closed, a message can start");
    }

    {
        Dialogs dialogs;
        check(dialogs.start(Kind::Message, memory, 0u) == kInvalidParameters, "no block");
        memory.store32(kBlock, 0x20u);
        check(dialogs.start(Kind::Message, memory, kBlock) == kInvalidParameters, "a block too short for a message");
        check(dialogs.status(Kind::Message) == kWrongKind, "nothing started");
    }

    {  // As the game calls them.
        install(rt);
        const auto call = [&](std::uint32_t number, std::uint32_t argument = 1u) {
            auto ctx = rt.cpu();
            ctx.set_gpr(4, argument);
            rt.invoke_import("sceUtility", number, ctx);
            check(!rt.stopped(), "the host answers");
            return ctx.gpr[2];
        };
        message(memory, 580u, kYesNo);
        check(call(0x2AD8E239u, kBlock) == 0u, "sceUtilityMsgDialogInitStart");
        check(call(0x9A1C91D7u) == kStarting && call(0x9A1C91D7u) == kRunning, "sceUtilityMsgDialogGetStatus");
        check(call(0x4928BD96u) == 0u, "sceUtilityMsgDialogAbort");
        check(call(0x95FC253Bu) == 0u && call(0x9A1C91D7u) == kFinished && memory.load32(kBlock + 0x240u) == 3u, "sceUtilityMsgDialogUpdate");
        check(call(0x67AF3428u) == 0u && call(0x9A1C91D7u) == kClosing, "sceUtilityMsgDialogShutdownStart");
        memory.zero(kBlock, 0x60u);
        memory.store32(kBlock, 0x44u);
        check(call(0x4DB1E739u, kBlock) == 0u && call(0x6332AA39u) == kStarting, "sceUtilityNetconfInitStart, sceUtilityNetconfGetStatus");
        check(call(0x91E70E35u) == 0u && call(0x6332AA39u) == kFinished && memory.load32(kBlock + 0x1Cu) == 2u, "sceUtilityNetconfUpdate");
        check(call(0xF88155F6u) == 0u && call(0x6332AA39u) == kClosing, "sceUtilityNetconfShutdownStart");
    }

    if (failures == 0) std::puts("utility_dialog: ok");
    return failures == 0 ? 0 : 1;
}
