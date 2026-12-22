// Invariants of the harness's import lists (host/import_lists.hpp): a replay-safe import is never also recorded, the
// imports that block or always switch threads are on neither list, and the ones batch 103 added are where their
// evidence put them. Plain executable, run by CTest.
#include <string_view>
#include "import_lists.hpp"

#include <array>
#include <cstdio>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

}  // namespace

int main() {
    const auto &safe = gt::replay_safe_nids();
    const auto &recordable = gt::recordable_nids();

    for (const auto nid : safe) check(!recordable.contains(nid), "an import is replay-safe or recordable, not both");
    for (const auto &[nid, mask] : recordable) {
        (void)nid;
        check(mask <= 0x7Fu, "argument masks name at most a0-a3 and t0-t2 here");
    }

    // A recordable import's mask must name every argument its HLE reads: an argument left out is not compared, and an
    // effect on host-side state (the Sas voice table) is invisible to the RAM diff. __sceSasSetVoice reads core, voice,
    // the VAG address, its size and the loop flag (lcs_sas.cpp), a0-a3 and t0 (review of #251).
    if (const auto it = recordable.find(0x99944089u); it != recordable.end())
        check(it->second == 0x1Fu, "__sceSasSetVoice compares all five arguments (mask 0x1F)");

    // Batch 104: the display call is compared on every argument its HLE reads (a missing bit would leave an
    // argument unchecked while the effect lives in host state). sceDisplaySetFrameBuf(address, stride, format, sync) reads a0-a3
    // (gt_kernel.cpp).
    check(recordable.contains(0x289D82FEu) && recordable.at(0x289D82FEu) == 0x0Fu, "sceDisplaySetFrameBuf compares a0-a3 (mask 0x0F)");
    for (const auto nid : {0x7E69EDA4u, 0x02D7F94Bu}) check(safe.contains(nid), "a constant answer that reads nothing is replay-safe");
    // The waits stay out: the display waits and the GE sync block on the host.
    check(!safe.contains(0x289D82FEu), "SetFrameBuf changes host state: recorded, never run twice");

    // Imports that block, wait on a device or switch threads on every call: never allowed inside a case.
    const std::array<std::uint32_t, 13> never{
        0xCEADEB47u,  // sceKernelDelayThread
        0x68DA9E36u,  // sceKernelDelayThreadCB
        0x278C0DF5u,  // sceKernelWaitThreadEnd
        0x36CDFADEu, 0x984C27E7u, 0x46F186C3u,  // sceDisplayWaitVblankStart*
        0xB287BD61u,  // sceGeDrawSync
        0xEBD177D6u,  // scePowerSetClockFrequency: delays the caller 150 ms
        0x2A2B3DE0u,  // sceUtilityLoadModule: delays the caller
        0x6A638D83u,  // sceIoRead: writes the buffer with a system call and defers the thread
        0x2D53F36Eu,  // sceAudioOutput2OutputBlocking
        0x28B6489Cu,  // sceKernelDeleteSema: wakes the waiters and may preempt
        0xEF9E4C70u,  // sceKernelDeleteEventFlag: same
    };
    for (const auto nid : never) {
        check(!safe.contains(nid), "a blocking import is not replay-safe");
        check(!recordable.contains(nid), "a blocking import is not recordable");
    }

    // The semaphore pair is recordable only because the kernel refuses a blocking wait / a waking signal in a case.
    check(recordable.contains(0x4E3A1105u) && recordable.contains(0x6D212BACu) && recordable.contains(0x3F53E640u),
          "sceKernelWaitSema(CB) and sceKernelSignalSema are recordable");
    check(!safe.contains(0x4E3A1105u) && !safe.contains(0x3F53E640u), "semaphores are host state: recorded, never run twice");
    check(recordable.contains(0x402FCF22u) && recordable.contains(0x1FB15A32u) && !safe.contains(0x402FCF22u),
          "event flag wait / set are recordable (refused in a case when they would block or wake)");
    check(safe.contains(0x13A5ABEFu), "sceKernelPrintf is replay-safe");

    // Scripted imports (spec 2026-12-21-synth-blocking-imports-design.md): disjoint from both real lists, every register they
    // read, write or answer from is in their argument mask.
    const auto &scripted = gt::scripted_nids();
    check(scripted.size() >= 4u, "the scripted table holds DelayThread(CB), IoWrite and IoRead");
    for (const auto &[nid, import] : scripted) {
        check(!safe.contains(nid) && !recordable.contains(nid), "a scripted import is on neither real list");
        const auto in_mask = [&](unsigned reg) { return (import.arg_mask >> reg & 1u) != 0u; };
        for (unsigned i = 0; i < import.read_count; ++i) {
            check(in_mask(import.reads[i].pointer_reg), "a read pointer register is in the mask");
            if (import.reads[i].kind == gt::ReadLength::Register) check(in_mask(import.reads[i].length_reg), "a read length register is in the mask");
        }
        if (import.write.present) check(in_mask(import.write.pointer_reg) && in_mask(import.write.length_reg), "the write registers are in the mask");
        if (import.reply_kind == gt::ScriptedReply::ArgRegister) check(in_mask(import.reply_reg), "the reply register is in the mask");
        check(import.arg_mask != 0u || (import.read_count == 0u && !import.write.present), "no reads without arguments");
    }
    check(scripted.contains(0xCEADEB47u) && scripted.contains(0x68DA9E36u), "DelayThread and DelayThreadCB are scripted");
    check(scripted.at(0xCEADEB47u).arg_mask == 0x01u, "DelayThread compares its delay (a0)");
    check(scripted.at(0x42EC03ACu).read_count == 1u && scripted.at(0x42EC03ACu).reads[0].pointer_reg == 1u, "sceIoWrite reads the buffer in a1");
    check(scripted.at(0x6A638D83u).write.present, "sceIoRead writes the buffer in a1");
    // The wider table (2026-12-22): the argument registers each import reads, from its public signature.
    check(scripted.contains(0x36AA6E91u) && scripted.at(0x36AA6E91u).arg_mask == 0x03u, "sceImposeSetLanguageMode compares language and button");
    check(scripted.contains(0x8BEA2B3Eu) && scripted.at(0x8BEA2B3Eu).arg_mask == 0x1Fu, "sceNetAdhocPtpRecv compares its five arguments");
    check(scripted.contains(0xD8C5F121u) && scripted.at(0xD8C5F121u).arg_mask == 0x7Fu, "sceMpegCreate compares its seven arguments");
    check(scripted.contains(0xB29DDF9Cu) && scripted.at(0xB29DDF9Cu).read_count == 1u &&
              scripted.at(0xB29DDF9Cu).reads[0].kind == gt::ReadLength::CString, "sceIoDopen compares the path's bytes");
    check(scripted.contains(0x5EC81C55u) && scripted.at(0x5EC81C55u).arg_mask == 0x07u, "sceAudioChReserve compares its three arguments");
    check(scripted.contains(0xA2BBA8BEu) && scripted.at(0xA2BBA8BEu).arg_mask == 0x0Fu, "sceAtracGetSoundSample compares its four arguments");
    check(!scripted.contains(0x05572A5Fu) && !scripted.contains(0x809CE29Bu), "an import that never returns is not scripted");
    // A NID on a second list is the failure the disjointness check above must catch: prove the check can see it.
    check(recordable.contains(0x4E3A1105u) && !scripted.contains(0x4E3A1105u), "WaitSema stays recordable, not scripted");

    for (const auto &[nid, fallback] : gt::scripted_fallback_nids()) {
        check(recordable.contains(nid) && !scripted.contains(nid), "a scripted fallback is a recordable import, not a scripted one");
        check(fallback.reason != nullptr && fallback.import.arg_mask == recordable.at(nid), "the fallback compares the arguments the record does");
    }
    check(gt::scripted_fallback_nids().contains(0x3F53E640u), "sceKernelSignalSema scripts itself when it would wake or preempt");
    check(gt::scripted_fallback_nids().contains(0xF475845Du), "sceKernelStartThread scripts itself when it would preempt");
    if (const auto it = gt::scripted_fallback_nids().find(0xF475845Du); it != gt::scripted_fallback_nids().end()) {
        check(std::string_view(it->second.reason) == "start would preempt", "the reason is the kernel's text for a refused start");
        check(it->second.import.arg_mask == 0x07u && it->second.import.read_count == 1u &&
                  it->second.import.reads[0].pointer_reg == 2u && it->second.import.reads[0].length_reg == 1u,
              "a refused start compares uid, size and pointer, and the argument block's bytes");
    }
    for (const std::uint32_t sleep : {0x9ACE131Eu, 0x82826F70u})
        check(gt::scripted_fallback_nids().contains(sleep), "sceKernelSleepThread(CB) scripts itself when nobody has woken the thread");
    check(gt::scripted_fallback_nids().contains(0xD59EAD2Fu), "sceKernelWakeupThread scripts itself when it would preempt");
    check(gt::scripted_fallback_nids().contains(0x4E3A1105u), "sceKernelWaitSema scripts itself when it would block");

    if (failures != 0) return 1;
    std::puts("import_lists: ok");
    return 0;
}
