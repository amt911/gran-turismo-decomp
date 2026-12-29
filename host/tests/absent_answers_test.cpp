// Unit tests for the answers about what this host does not have (host/absent_answers.hpp). They call each one as the game
// does, through the runtime. Plain executable, run by CTest.
#include "absent_answers.hpp"

#include <cstdio>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

namespace {

int failures = 0;

void check(bool condition, const std::string &what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

} // namespace

int main() {
    psprecomp::Runtime rt;
    gt::absent::install(rt);
    std::ostringstream said;
    std::streambuf *const screen = std::cerr.rdbuf(said.rdbuf());

    const auto call = [&](std::string_view name) {
        for (const auto &answer : gt::absent::answers()) {
            if (name != answer.name) continue;
            auto ctx = rt.cpu();
            ctx.set_gpr(2, 0x12345678u);
            ctx.set_gpr(4, 0x08900000u);
            rt.invoke_import(answer.library, answer.number, ctx);
            check(!rt.stopped(), std::string(name) + " does not stop the program");
            return ctx.gpr[2];
        }
        check(false, std::string(name) + " has an answer");
        return 0u;
    };
    const auto refused = [&](std::string_view name) { return static_cast<std::int32_t>(call(name)) < 0; };

    // The order in which the game starts each thing: something on the way has to say no, or it goes on without it.
    check(call("sceNetAdhocInit") == 0u && call("sceNetAdhocctlInit") == 0x80410B03u, "the ad hoc network: the wireless switch is off");
    check(call("sceNetInetInit") == 0u && call("sceNetApctlInit") == 0x80410A06u, "the internet: the wireless switch is off");
    check(call("sceNetAdhocMatchingInit") == 0u && refused("sceNetAdhocMatchingCreate"), "a group cannot be made");
    check(refused("sceNetAdhocPdpCreate") && refused("sceNetAdhocPtpOpen") && refused("sceNetAdhocPtpListen"), "no socket can be opened");
    check(call("sceNetAdhocctlGetState") == 0x80410B08u, "the state that the game tells apart (0x08B319FC): not started");
    check(refused("sceUsbStart"), "no USB");
    check(call("sceMp3ReserveMp3Handle") == 0x80671201u, "no MP3 player is free: the music thread ends by itself (0x08AC524C)");

    // What the game does on the way out never fails.
    for (const char *name : {"sceNetTerm", "sceNetAdhocTerm", "sceNetAdhocctlTerm", "sceNetAdhocMatchingStop", "sceNetAdhocMatchingDelete",
                             "sceNetAdhocMatchingTerm", "sceNetApctlTerm", "sceNetInetTerm", "sceMp3ReleaseMp3Handle", "sceMp3TermResource"})
        check(call(name) == 0u, std::string(name) + ": there is nothing to end");

    // The list itself.
    std::set<std::pair<std::string, std::uint32_t>> seen;
    for (const auto &answer : gt::absent::answers()) {
        check(seen.emplace(answer.library, answer.number).second, std::string(answer.name) + " is on the list once");
        check(answer.evidence[0] != '\0', std::string(answer.name) + " says where its answer comes from");
        check(answer.value == 0u || static_cast<std::int32_t>(answer.value) < 0, std::string(answer.name) + " gives an error or nothing");
    }

    said.str("");
    call("sceUsbStop");
    call("sceUsbStop");
    check(said.str() == "[absent] sceUsbStop: this host does not have it, the answer is 0x80243007\n", "a function says its name once: " + said.str());

    std::cerr.rdbuf(screen);
    if (failures == 0) std::puts("absent_answers: ok");
    return failures == 0 ? 0 : 1;
}
