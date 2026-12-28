#include "absent_answers.hpp"

#include "psprecomp/common.hpp"

#include <iostream>

namespace gt::absent {
namespace {

constexpr Answer kAnswers[] = {
    {"sceNet", 0x281928A9u, "sceNetTerm", 0u, "sceNet.cpp:944"},
    // The ad hoc network. The library starts, as on a PSP with the wireless switch off; no socket can be opened.
    {"sceNetAdhoc", 0xE1D621D7u, "sceNetAdhocInit", 0u, "sceNetAdhoc.cpp:1939"},
    {"sceNetAdhoc", 0xA62C6F57u, "sceNetAdhocTerm", 0u, "sceNetAdhoc.cpp:3892"},
    {"sceNetAdhoc", 0x6F92741Bu, "sceNetAdhocPdpCreate", 0x8041070Fu, "ErrorCodes.h:590, no socket is free"},
    {"sceNetAdhoc", 0x877F6D66u, "sceNetAdhocPtpOpen", 0x8041070Fu, "ErrorCodes.h:590, no socket is free"},
    {"sceNetAdhoc", 0xE08BDAC1u, "sceNetAdhocPtpListen", 0x8041070Fu, "ErrorCodes.h:590, no socket is free"},
    {"sceNetAdhoc", 0x7F27BB5Eu, "sceNetAdhocPdpDelete", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0xABED3790u, "sceNetAdhocPdpSend", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0xDFE53E03u, "sceNetAdhocPdpRecv", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0x157E6225u, "sceNetAdhocPtpClose", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0x4DA4C788u, "sceNetAdhocPtpSend", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0x8BEA2B3Eu, "sceNetAdhocPtpRecv", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0x9DF81198u, "sceNetAdhocPtpAccept", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0xFC6FC07Bu, "sceNetAdhocPtpConnect", 0x80410701u, "ErrorCodes.h:576, there is no such socket"},
    {"sceNetAdhoc", 0x7A662D6Bu, "sceNetAdhocPollSocket", 0x80410701u, "sceNetAdhoc.cpp:2963"},
    // Groups of players.
    {"sceNetAdhocMatching", 0x2A2A1E07u, "sceNetAdhocMatchingInit", 0u, "sceNetAdhocMatching.cpp:1693"},
    {"sceNetAdhocMatching", 0x7945ECDAu, "sceNetAdhocMatchingTerm", 0u, "sceNetAdhocMatching.cpp:1729"},
    {"sceNetAdhocMatching", 0xCA5EDA6Fu, "sceNetAdhocMatchingCreate", 0x80410808u, "ErrorCodes.h:613, no group is free"},
    {"sceNetAdhocMatching", 0x32B156B3u, "sceNetAdhocMatchingStop", 0u, "sceNetAdhocMatching.cpp:1613"},
    {"sceNetAdhocMatching", 0xF16EAF4Fu, "sceNetAdhocMatchingDelete", 0u, "sceNetAdhocMatching.cpp:1681"},
    {"sceNetAdhocMatching", 0x93EF3843u, "sceNetAdhocMatchingStart", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    {"sceNetAdhocMatching", 0x5E3D4B79u, "sceNetAdhocMatchingSelectTarget", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    {"sceNetAdhocMatching", 0xEA3C6108u, "sceNetAdhocMatchingCancelTarget", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    {"sceNetAdhocMatching", 0x8F58BEDFu, "sceNetAdhocMatchingCancelTargetWithOpt", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    {"sceNetAdhocMatching", 0xC58BCD9Eu, "sceNetAdhocMatchingGetMembers", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    {"sceNetAdhocMatching", 0xF79472D7u, "sceNetAdhocMatchingSendData", 0x80410807u, "ErrorCodes.h:612, there is no such group"},
    // Who is near. This is where the game hears that there is no network, whatever way it came: sceWlanGetSwitchState already
    // says that the switch is off.
    {"sceNetAdhocctl", 0xE26F226Eu, "sceNetAdhocctlInit", 0x80410B03u, "ErrorCodes.h:634, the switch is off: it is said here, the first place where the game can hear it"},
    {"sceNetAdhocctl", 0x9D689E13u, "sceNetAdhocctlTerm", 0u, "sceNetAdhoc.cpp:3463"},
    {"sceNetAdhocctl", 0x20B317A0u, "sceNetAdhocctlAddHandler", 0x80410B08u, "ErrorCodes.h:639, it did not start"},
    {"sceNetAdhocctl", 0x6402490Bu, "sceNetAdhocctlDelHandler", 0x80410B08u, "sceNetAdhoc.cpp:3401"},
    {"sceNetAdhocctl", 0x75ECD386u, "sceNetAdhocctlGetState", 0x80410B08u, "sceNetAdhoc.cpp:2036"},
    {"sceNetAdhocctl", 0x08FFF7A0u, "sceNetAdhocctlScan", 0x80410B08u, "sceNetAdhoc.cpp:3113"},
    {"sceNetAdhocctl", 0x5E7F79C9u, "sceNetAdhocctlJoin", 0x80410B08u, "sceNetAdhoc.cpp:3707"},
    {"sceNetAdhocctl", 0x34401D65u, "sceNetAdhocctlDisconnect", 0x80410B08u, "sceNetAdhoc.cpp:3308"},
    {"sceNetAdhocctl", 0x81AEE1BEu, "sceNetAdhocctlGetScanInfo", 0x80410B08u, "sceNetAdhoc.cpp:3166"},
    {"sceNetAdhocctl", 0x8916C003u, "sceNetAdhocctlGetNameByAddr", 0x80410B08u, "sceNetAdhoc.cpp:3473"},
    {"sceNetAdhocctl", 0xDED9D28Eu, "sceNetAdhocctlGetParameter", 0x80410B08u, "sceNetAdhoc.cpp:2270"},
    // Access points and the internet.
    {"sceNetApctl", 0xE2F91F9Bu, "sceNetApctlInit", 0x80410A06u, "ErrorCodes.h:565, the switch is off: it is said here, the first place where the game can hear it"},
    {"sceNetApctl", 0xB3EDD0ECu, "sceNetApctlTerm", 0u, "sceNet.cpp:1270"},
    {"sceNetApctl", 0x2BEFDF23u, "sceNetApctlGetInfo", 0x80410A05u, "ErrorCodes.h:564, not connected to an access point"},
    {"sceNetApctl", 0x5DEAC81Bu, "sceNetApctlGetState", 0x80410A05u, "ErrorCodes.h:564, not connected to an access point"},
    {"sceNetApctl", 0x8ABADD51u, "sceNetApctlAddHandler", 0x80410A06u, "ErrorCodes.h:565, the switch is off"},
    {"sceNetApctl", 0x5963991Bu, "sceNetApctlDelHandler", 0x80410A09u, "ErrorCodes.h:568, there is no such handler"},
    {"sceNetInet", 0x17943399u, "sceNetInetInit", 0u, "sceNetInet.cpp:71"},
    {"sceNetInet", 0xA9ED66B9u, "sceNetInetTerm", 0u, "sceNetInet.cpp:79"},
    // The cable to a computer or a PlayStation 3.
    {"sceUsb", 0xAE5DE6AFu, "sceUsbStart", 0x80243007u, "sceUsb.cpp:164, the state of USB before it starts"},
    {"sceUsb", 0xC2464FA0u, "sceUsbStop", 0x80243007u, "sceUsb.cpp:164, the state of USB before it starts"},
    {"sceUsb", 0x586DB82Cu, "sceUsbActivate", 0x80243007u, "sceUsb.cpp:164, the state of USB before it starts"},
    {"sceUsb", 0xC572A9C8u, "sceUsbDeactivate", 0x80243007u, "sceUsb.cpp:164, the state of USB before it starts"},
    // MP3. The music of the menus and of the races is not: the routes hear it, and none of them ever asked for this.
    {"sceMp3", 0x07EC321Au, "sceMp3ReserveMp3Handle", 0x80671201u, "sceMp3.cpp:257, no player is free"},
    {"sceMp3", 0xF5478233u, "sceMp3ReleaseMp3Handle", 0u, "sceMp3.cpp:635"},
    {"sceMp3", 0x3C2FA058u, "sceMp3TermResource", 0u, "sceMp3.cpp:317"},
    {"sceMp3", 0x44E07129u, "sceMp3Init", 0x80671102u, "sceMp3.cpp:430"},
    {"sceMp3", 0x3CEF484Fu, "sceMp3SetLoopNum", 0x80671102u, "sceMp3.cpp:541"},
    {"sceMp3", 0xD0A56296u, "sceMp3CheckStreamDataNeeded", 0x80671102u, "sceMp3.cpp:244"},
    {"sceMp3", 0xA703FE0Fu, "sceMp3GetInfoToAddStreamData", 0x80671102u, "sceMp3.cpp:603"},
    {"sceMp3", 0x0DB149F4u, "sceMp3NotifyAddStreamData", 0x80671102u, "sceMp3.cpp:616"},
    {"sceMp3", 0x87C263D1u, "sceMp3GetMaxOutputSample", 0x80671103u, "sceMp3.cpp:513"},
    {"sceMp3", 0x8F450998u, "sceMp3GetSamplingRate", 0x80671103u, "sceMp3.cpp:588"},
    {"sceMp3", 0xD021C0FBu, "sceMp3Decode", 0x80671103u, "sceMp3.cpp:210"},
    // The console's voices: the rest of this library is in lcs-recomp's lcs_sas.cpp.
    {"sceSasCore", 0xBD11B7C2u, "__sceSasGetGrain", 0x80420100u, "ErrorCodes.h:499; no function of the game calls it"},
    {"sceSasCore", 0xD1E0A01Eu, "__sceSasSetGrain", 0x80420001u, "ErrorCodes.h:476; no function of the game calls it"},
    {"sceSasCore", 0xE855BF76u, "__sceSasSetOutputmode", 0x80420003u, "ErrorCodes.h:478; no function of the game calls it"},
    {"sceSasCore", 0xE1CD9561u, "__sceSasSetVoicePCM", 0x8042001Au, "ErrorCodes.h:490; no function of the game calls it"},
    {"sceSasCore", 0x07F58C24u, "__sceSasGetAllEnvelopeHeights", 0x80420014u, "ErrorCodes.h:485; no function of the game calls it"},
    // The key of a protected file, of a game bought and installed from the shop.
    {"scePspNpDrm_user", 0x08D98894u, "sceNpDrmEdataSetupKey", 0xFFFFFFFFu, "scePspNpDrm_user.cpp:87, the protected file cannot be read"},
    // Installing the game's data on the memory stick, from a module of Sony that we do not load. Nobody published the names.
    {"scesupPreAcc", 0x049D3ECEu, "scesupPreAcc_049D3ECE", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0x110E318Bu, "scesupPreAcc_110E318B", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0x2EC3F4D9u, "scesupPreAcc_2EC3F4D9", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0x7ADA3927u, "scesupPreAcc_7ADA3927", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0x86DEBD66u, "scesupPreAcc_86DEBD66", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0xA0EAF444u, "scesupPreAcc_A0EAF444", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0xAD639111u, "scesupPreAcc_AD639111", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
    {"scesupPreAcc", 0xB03FF882u, "scesupPreAcc_B03FF882", 0x8002013Au, "ErrorCodes.h:143, the library was never loaded"},
};

} // namespace

std::span<const Answer> answers() { return kAnswers; }

void install(psprecomp::Runtime &runtime) {
    for (const Answer &answer : kAnswers) {
        runtime.register_hle(answer.library, answer.number,
            [&answer, said = false](psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) mutable {
                if (!said) {
                    std::cerr << "[absent] " << answer.name << ": this host does not have it, the answer is " << psprecomp::hex32(answer.value) << "\n";
                    said = true;
                }
                ctx.set_gpr(2, answer.value);
            });
    }
}

} // namespace gt::absent
