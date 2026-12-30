// Which Sony imports the diff harness may run inside a case, and how (gt::ImportStub, host/diff_harness.hpp,
// docs/superpowers/specs/2026-10-13-import-record-replay-design.md). Kept apart from main.cpp so a unit test
// (host/tests/import_lists_test.cpp) can check the invariants of the lists without booting the game.
#pragma once

#include <array>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>

namespace gt {

// NIDs whose HLE only touches guest RAM and the snapshotted kernel state (host/kernel_replay_state.hpp): they
// run in both runs of a harness case. Their HLE must write guest RAM through GuestMemory, never with a system
// call into it — a case write-protects RAM to see which pages change (host/dirty_pages.hpp), and a system call
// would fail on a protected page instead of faulting.
inline const std::unordered_set<std::uint32_t> &replay_safe_nids() {
    static const std::unordered_set<std::uint32_t> nids{
        0xBEA46419u, 0x1FC64E09u, 0x15B6446Bu, 0xDC692EE3u,  // Lock/LockCB/Unlock/TryLock LwMutex
        0x092968F4u, 0x5F10D406u,                            // CpuSuspendIntr / CpuResumeIntr
        0x79D1C3FAu, 0xB435DEC5u, 0x3EE30821u, 0x34B9FA9Eu, 0xBFA98062u,  // Dcache maintenance
        0x369ED59Du, 0x82BC5777u,  // GetSystemTimeLow / Wide: read the virtual clock only
        0x94AA61EEu,               // GetThreadCurrentPriority: read only
        0x71BC9871u,               // ChangeThreadPriority: priorities snapshotted, no switch in a case
        0x19CFF145u, 0x60107536u,  // Create / Delete LwMutex: work area in RAM, uid counter snapshotted
        0xB011B11Fu, 0x6B30100Fu,  // Lock / Unlock Mutex: owner and count snapshotted
        0xFE707FDFu, 0x50F61D8Au, 0xDB83A952u,  // Alloc/Free/GetAddr MemoryBlock: allocator snapshotted
        0xA5DA2406u, 0x34B78343u,  // sceUtilityGetSystemParamInt / String: constants written to guest RAM
        0x13A5ABEFu,               // sceKernelPrintf: the GT HLE returns 0 and prints nothing (gt_kernel.cpp)
        0x0C622081u,               // sceWlanGetEtherAddr(mac): a fixed MAC written to guest RAM through GuestMemory
        // Batch 104: HLEs that answer a constant and read no argument (gt_kernel.cpp / platform/fonts.cpp), so nothing but v0 changes.
        0x7E69EDA4u,               // sceHprmIsHeadphoneExist: set_success (0)
        0x02D7F94Bu,               // sceFont call that answers 0 (platform/fonts.cpp)
    };
    return nids;
}

// NIDs the harness records in the original's run and replays in the decompiled run: their HLE never switches PSP
// threads (or refuses to inside a case: break_kernel_isolation). Value: the argument registers the import reads
// (bit i = a0-a3, t0-t3; EABI puts a 64-bit argument in an even pair, leaving a padding register unread).
inline const std::unordered_map<std::uint32_t, std::uint8_t> &recordable_nids() {
    static const std::unordered_map<std::uint32_t, std::uint8_t> nids{
        {0x8EF08FCEu, 0x01u},  // sceUmdWaitDriveStat(stat): returns at once
        {0x446D8DE6u, 0x3Fu},  // sceKernelCreateThread(name, entry, prio, stack, attr, opt): no switch until Start
        {0x293B45B8u, 0x00u},  // sceKernelGetThreadId
        {0xEA748E31u, 0x03u},  // sceKernelChangeCurrentThreadAttr(clear, set)
        {0xFDB5BFE9u, 0x00u},  // scePowerGetCpuClockFrequencyInt: 333
        {0x090CCB3Fu, 0x01u},  // sceKernelPowerTick(type)
        {0xE175EF66u, 0x00u},  // sceSasGetOutputmode
        {0x099EF33Cu, 0x07u},  // sceFontFindOptimumFont(lib, style, error)
        {0xA1336091u, 0x01u},  // sceNpDrmSetLicenseeKey(key)
        {0x17C1684Eu, 0x03u},  // sceKernelReferThreadStatus(uid, info): writes the info struct
        {0xD59EAD2Fu, 0x01u},  // sceKernelWakeupThread(uid): refused in a case when it would preempt
        {0x9ACE131Eu, 0x00u},  // sceKernelSleepThread: only when a pending wakeup returns it at once,
        {0x82826F70u, 0x00u},  // sceKernelSleepThreadCB  otherwise refused in a case (gt_kernel.cpp)
        {0x109F50BCu, 0x07u},  // sceIoOpen(path, flags, mode): synchronous host open
        {0x27EB27B8u, 0x1Du},  // sceIoLseek(fd, -, offset lo, offset hi, whence): a1 is padding
        {0xF475845Du, 0x07u},  // sceKernelStartThread(uid, size, args): refused in a case when it would preempt
        {0xE7C27D1Bu, 0x01u},  // sceRtcGetCurrentClockLocalTime(time): a fixed start date plus the virtual time, written as a 16-byte date to guest RAM
        // Batch 103 (evidence: FINDINGS "Batch 103 unlocked ..."; every HLE below was read in host/gt_kernel.cpp or
        // lcs_sas.cpp: none switches threads, none blocks; the host-side tables they change are not in the
        // replay state, which is why they are recorded once instead of run twice).
        {0xA291F107u, 0x00u},  // sceKernelMaxFreeMemSize(): reads the partition and thread-stack cursors
        {0x237DBD4Fu, 0x0Au},  // sceKernelAllocPartitionMemory(-, name, -, size, -): bump allocation, zeroes the block
        {0x9D9A5BA1u, 0x01u},  // sceKernelGetBlockHeadAddr(uid): table lookup
        {0xB6D61D02u, 0x01u},  // sceKernelFreePartitionMemory(uid): table erase
        {0xD6DA4BA1u, 0x0Du},  // sceKernelCreateSema(name, -, initial, max): new table entry, no switch
        {0x55C20A00u, 0x07u},  // sceKernelCreateEventFlag(name, attr, pattern): new table entry, no switch
        // NOT sceKernelCreateMutex (0xB7D098C6): its table entry is part of the replay state (owner, count), so recording it made cxa_guard_acquire mismatch with "kernel state the import changes differs" (full gate f1).
        {0xCA04A2B9u, 0x0Fu},  // sceKernelRegisterSubIntrHandler(intr, sub, handler, arg): table insert, the handler is not called
        {0xFB8E22ECu, 0x03u},  // sceKernelEnableSubIntr(intr, sub): flag in the table
        {0xD61E6961u, 0x03u},  // sceKernelReleaseSubIntrHandler(intr, sub): table erase
        {0x9FA03CD3u, 0x01u},  // sceKernelDeleteThread(uid): only a Created / Completed thread, never switches
        {0x810C4BC3u, 0x01u},  // sceIoClose(fd): file table erase, synchronous
        {0x3F53E640u, 0x03u},  // sceKernelSignalSema(uid, n): refused in a case when it would wake a waiter or preempt
        {0x4E3A1105u, 0x03u},  // sceKernelWaitSema(uid, n): refused in a case unless the count satisfies it at once
        {0x6D212BACu, 0x03u},  // sceKernelWaitSemaCB(uid, n): same handler
        {0x1FB15A32u, 0x03u},  // sceKernelSetEventFlag(uid, bits): refused in a case when it would wake a waiter or preempt
        {0x812346E4u, 0x03u},  // sceKernelClearEventFlag(uid, bits): pattern update only
        {0x402FCF22u, 0x0Fu},  // sceKernelWaitEventFlag(uid, bits, mode, out): refused in a case unless the pattern satisfies it
        {0x328C546Au, 0x0Fu},  // sceKernelWaitEventFlagCB: same handler
        {0x30FD48F0u, 0x0Fu},  // sceKernelPollEventFlag(uid, bits, mode, out): never waits
        // sceSasCore (tools/src/lcs-recomp/lcs/host/lcs_sas.cpp): the voice table and the mixer live on the host; the
        // mix functions write the output buffer through GuestMemory. Nothing waits.
        {0x42778A9Fu, 0x1Fu},  // __sceSasInit(core, grain, voices, mode, rate)
        {0x99944089u, 0x1Fu},  // __sceSasSetVoice(core, voice, vag address, size, loop): all read by the HLE
        {0x019B25EBu, 0x7Fu},  // __sceSasSetADSR(core, voice, flags, a, d, s, r)
        {0x9EC3676Au, 0x7Fu},  // __sceSasSetADSRmode(core, voice, flags, a, d, s, r)
        {0x5F9529F6u, 0x07u},  // __sceSasSetSL(core, voice, level)
        {0xB7660A23u, 0x07u},  // __sceSasSetNoise(core, voice, frequency)
        {0xAD84D37Fu, 0x07u},  // __sceSasSetPitch(core, voice, pitch)
        {0x440CA7D8u, 0x3Fu},  // __sceSasSetVolume(core, voice, l, r, el, er)
        {0xCBCD4F79u, 0x0Fu},  // __sceSasSetSimpleADSR(core, voice, adsr1, adsr2)
        {0x76F01ACAu, 0x03u},  // __sceSasSetKeyOn(core, voice)
        {0xA0CF2FA4u, 0x03u},  // __sceSasSetKeyOff(core, voice)
        {0x787D04D5u, 0x07u},  // __sceSasSetPause(core, mask, pause)
        {0x2C8E6AB3u, 0x01u},  // __sceSasGetPauseFlag(core)
        {0x68A46B95u, 0x01u},  // __sceSasGetEndFlag(core)
        {0x74AE582Au, 0x03u},  // __sceSasGetEnvelopeHeight(core, voice)
        {0x33D4AB37u, 0x03u},  // __sceSasSetEffectType(core, type)
        {0x267A6DD2u, 0x07u},  // __sceSasSetEffectParam(core, delay, feedback)
        {0xD5A229C9u, 0x07u},  // __sceSasSetEffectVolume(core, l, r)
        {0xF983B186u, 0x07u},  // __sceSasSetEffect(core, dry, wet)
        {0xA3589D81u, 0x03u},  // __sceSasCoreWithMix(core, out): renders one grain into guest RAM
        {0x50A14DFCu, 0x0Fu},  // __sceSasCore(core, inout, l, r)
        // Batch 104 (host/gt_kernel.cpp: none waits or switches threads; the state they change is in host tables the replay
        // state does not hold, so they run once in the original's run and every argument their HLE reads is compared).
        {0x289D82FEu, 0x0Fu},  // sceDisplaySetFrameBuf(address, stride, format, sync): reads a0-a3, sets display_state, counts a flip; no wait
    };
    return nids;
}

// NIDs a synthetic case answers itself (docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md): their HLE blocks,
// switches threads or does I/O, so in a synthetic case (and only there) the harness records the call -- stub, the argument
// registers in `arg_mask`, the guest bytes the call reads -- in the original's run, answers it from this table (or a recipe's
// `reply:K=imm:V`) without running the HLE, and the decompiled run must make the same calls with the same registers and the same
// bytes behind its pointers. Disjoint from the two lists above. Register indices: 0-3 = a0-a3, 4-7 = t0-t3.
enum class ReadLength : std::uint8_t { Constant, Register, CString };
struct ScriptedRead {
    std::uint8_t pointer_reg{};   // the argument register holding the address
    ReadLength kind{ReadLength::Constant};
    std::uint8_t length_reg{};    // Register: the argument register holding the length
    std::uint32_t constant{};     // Constant: the length
};
enum class ScriptedReply : std::uint8_t { Fixed, ArgRegister, WrittenCount };
struct ScriptedWrite {            // zero-filled bytes the reply stores through a pointer argument
    bool present{false};
    std::uint8_t pointer_reg{};
    std::uint8_t length_reg{};
    std::uint32_t cap{};          // at most this many bytes
};
struct ScriptedImport {
    std::uint8_t arg_mask{};
    ScriptedReply reply_kind{ScriptedReply::Fixed};
    std::uint32_t default_reply{};  // Fixed: v0
    std::uint8_t reply_reg{};       // ArgRegister: v0 = that register
    std::array<ScriptedRead, 3> reads{};
    std::uint8_t read_count{};
    ScriptedWrite write{};
};
inline constexpr std::uint32_t kScriptedReadCap = 1u << 20;  // a longer read range is refused (the original "faults")
inline constexpr std::uint32_t kScriptedWriteCap = 4096u;
inline const std::unordered_map<std::uint32_t, ScriptedImport> &scripted_nids() {
    static const std::unordered_map<std::uint32_t, ScriptedImport> nids{
        {0xCEADEB47u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelDelayThread(us): blocks; virtual time does not advance
        {0x68DA9E36u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelDelayThreadCB(us)
        // sceIoWrite(fd, buf, size): reads size bytes at buf, answers size
        {0x42EC03ACu, {0x07u, ScriptedReply::ArgRegister, 0u, 2u, {{{1u, ReadLength::Register, 2u, 0u}}}, 1u, {}}},
        // sceIoRead(fd, buf, size): stores min(size, 4096) zero bytes at buf, answers that count
        {0x6A638D83u, {0x07u, ScriptedReply::WrittenCount, 0u, 0u, {}, 0u, {true, 1u, 2u, kScriptedWriteCap}}},
        // Wider table (2026-12-22): every other import a remaining function calls directly. The harness host does not implement most
        // of them, so the original stopped at the stub. Argument count and order: PPSSPP's public HLE tables (Core/HLE, commit
        // e49c0bd8). The reply is a constant and nothing is written: an output argument keeps its bytes, the same in both runs.
        // Handles, sizes and counts answer a plausible non-zero value so the code after the call runs; `reply:K=imm:V` changes it.
        // IoFileMgrForUser
        {0xACE946E8u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {{{0u, ReadLength::CString, 0u, 0u}}}, 1u, {}}},  // sceIoGetstat, 2 arguments
        {0xB29DDF9Cu, {0x01u, ScriptedReply::Fixed, 3u, 0u, {{{0u, ReadLength::CString, 0u, 0u}}}, 1u, {}}},  // sceIoDopen, 1 arguments
        {0xE3EB004Cu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceIoDread, 2 arguments
        {0xEB092469u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceIoDclose, 1 arguments
        // ModuleMgrForUser
        {0xF0A26395u, {0x00u, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // sceKernelGetModuleId, 0 arguments
        {0x644395E2u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelGetModuleIdList, 3 arguments
        {0x748CBED9u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelQueryModuleInfo, 2 arguments
        // ThreadManForUser
        {0xEF9E4C70u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelDeleteEventFlag, 1 arguments
        {0x28B6489Cu, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceKernelDeleteSema, 1 arguments
        {0x52089CA1u, {0x01u, ScriptedReply::Fixed, 0x1000u, 0u, {}, 0u, {}}},  // sceKernelGetThreadStackFreeSize, 1 arguments
        // sceAudio
        {0x01562BA3u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutput2Reserve, 1 arguments
        {0x136CAF51u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutputBlocking, 3 arguments
        {0x13F592BCu, {0x0Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutputPannedBlocking, 4 arguments
        {0x2D53F36Eu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutput2OutputBlocking, 2 arguments
        {0x43196845u, {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutput2Release, 0 arguments
        {0x5EC81C55u, {0x07u, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // sceAudioChReserve, 3 arguments
        {0x6FC46853u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioChRelease, 1 arguments
        {0x95FD0C2Du, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioChangeChannelConfig, 2 arguments
        {0xB011922Fu, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioGetChannelRestLength, 1 arguments
        {0xB7E1D8E7u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioChangeChannelVolume, 3 arguments
        {0xCB2E439Eu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioSetChannelDataLen, 2 arguments
        {0xE2D56B2Du, {0x0Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAudioOutputPanned, 4 arguments
        // sceAtrac3plus
        {0x61EB33F5u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracReleaseAtracID, 1 arguments
        {0x780F88D1u, {0x01u, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // sceAtracGetAtracID, 1 arguments
        {0x7A20E7AFu, {0x03u, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // sceAtracSetDataAndGetID, 2 arguments
        {0xA2BBA8BEu, {0x0Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracGetSoundSample, 4 arguments
        {0xD6A5F2F7u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracGetMaxSample, 2 arguments
        {0xECA32A99u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracIsSecondBufferNeeded, 1 arguments
        {0x0E2A73ABu, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracSetData, 3 arguments
        {0x132F1ECAu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracReinit, 2 arguments
        {0x36FAABFBu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracGetNextSample, 2 arguments
        {0x5D268707u, {0x0Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracGetStreamDataInfo, 4 arguments
        {0x6A8C3CD5u, {0x1Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracDecodeData, 5 arguments
        {0x7DB31251u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracAddStreamData, 2 arguments
        {0x868120B5u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracSetLoopNum, 2 arguments
        {0x9AE849A7u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceAtracGetRemainFrame, 2 arguments
        // sceImpose
        {0x36AA6E91u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceImposeSetLanguageMode, 2 arguments
        // sceLibFont
        {0x0DA7535Eu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceFontGetFontInfo, 2 arguments
        {0x57FCB733u, {0x0Fu, ScriptedReply::Fixed, 1u, 0u, {{{1u, ReadLength::CString, 0u, 0u}}}, 1u, {}}},  // sceFontOpenUserFile, 4 arguments
        {0xA834319Du, {0x0Fu, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // sceFontOpen, 4 arguments
        {0xCA1E6945u, {0x7Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceFontGetCharGlyphImage_Clip, 7 arguments
        {0xDCC80C2Fu, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceFontGetCharInfo, 3 arguments
        {0xEE232411u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceFontSetAltCharacterCode, 2 arguments
        // sceMpeg
        {0x167AFD9Eu, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegInitAu, 3 arguments
        {0x21FF80E4u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegQueryStreamOffset, 3 arguments
        {0x37295ED8u, {0x3Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegRingbufferConstruct, 6 arguments
        {0x42560F23u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegRegistStream, 3 arguments
        {0x611E9E11u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegQueryStreamSize, 2 arguments
        {0xA11C7026u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegAvcDecodeMode, 2 arguments
        {0xA780CF7Eu, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegMallocAvcEsBuf, 1 arguments
        {0xC02CF6B5u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegQueryPcmEsSize, 3 arguments
        {0xC132E22Fu, {0x00u, ScriptedReply::Fixed, 0x10000u, 0u, {}, 0u, {}}},  // sceMpegQueryMemSize, 0 arguments
        {0xD7A29F46u, {0x01u, ScriptedReply::Fixed, 0x6800u, 0u, {}, 0u, {}}},  // sceMpegRingbufferQueryMemSize, 1 arguments
        {0xD8C5F121u, {0x7Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegCreate, 7 arguments
        {0xF8DCB679u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceMpegQueryAtracEsSize, 3 arguments
        // sceNetAdhoc
        {0x8BEA2B3Eu, {0x1Fu, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // sceNetAdhocPtpRecv, 5 arguments
        // scePsmf
        {0x0BA514E5u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfGetVideoInfo, 2 arguments
        {0x2673646Bu, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfVerifyPsmf, 1 arguments
        {0x4BC9BDE0u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfSpecifyStream, 2 arguments
        {0x5B70FCC1u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfQueryStreamOffset, 2 arguments
        {0x68D42328u, {0x03u, ScriptedReply::Fixed, 1u, 0u, {}, 0u, {}}},  // scePsmfGetNumberOfSpecificStreams, 2 arguments
        {0x76D3AEBAu, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfGetPresentationStartTime, 2 arguments
        {0x9553CC91u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfQueryStreamSize, 2 arguments
        {0x971A3A90u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfCheckEPmap, 1 arguments
        {0xBD8AE0D8u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfGetPresentationEndTime, 2 arguments
        {0xC22C8327u, {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfSetPsmf, 2 arguments
        {0xC7DB3A5Bu, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfGetCurrentStreamType, 3 arguments
        {0xE1283895u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // scePsmfGetPsmfVersion, 1 arguments
        // scesupPreAcc (no public signature): the registers set before each call in Class_08CD7D60_write_save_to_storage
        {0x110E318Bu, {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // no argument set
        {0x2EC3F4D9u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // a0
        {0x7ADA3927u, {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // a0
        {0xA0EAF444u, {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // no argument set
        {0xAD639111u, {0x07u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // a0 = name, a1 = 0x40-byte buffer, a2 = 0x40
        {0xB03FF882u, {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}},  // no argument set
    };
    return nids;
}

// Recordable imports that a synthetic case scripts only when the kernel refuses them for blocking (`reason`, the text the kernel
// passes to break_kernel_isolation): an unblocked call stays a normal record, run by the HLE. Every NID here is recordable; the
// refusal happens before the HLE changed anything, so the call is answered as `import` says and the break forgotten.
struct ScriptedFallback {
    const char *reason;
    ScriptedImport import;
};
inline const std::unordered_map<std::uint32_t, ScriptedFallback> &scripted_fallback_nids() {
    static const std::unordered_map<std::uint32_t, ScriptedFallback> nids{
        {0x4E3A1105u, {"semaphore wait would block", {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelWaitSema(uid, n)
        {0x6D212BACu, {"semaphore wait would block", {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelWaitSemaCB
        {0x3F53E640u, {"semaphore signal would wake or preempt", {0x03u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelSignalSema(uid, n)
        {0x9ACE131Eu, {"sleep would block", {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelSleepThread: as if woken at once
        {0x82826F70u, {"sleep would block", {0x00u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelSleepThreadCB
        {0xD59EAD2Fu, {"wakeup would preempt", {0x01u, ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}}}},  // sceKernelWakeupThread(uid)
        // sceKernelStartThread(uid, size, args): the new thread outranks the caller. It never runs in the case, in either run.
        {0xF475845Du, {"start would preempt", {0x07u, ScriptedReply::Fixed, 0u, 0u, {{{2u, ReadLength::Register, 1u, 0u}}}, 1u, {}}}},
    };
    return nids;
}

}  // namespace gt
