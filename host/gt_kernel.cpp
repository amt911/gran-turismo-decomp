// gt_kernel.cpp — PSP kernel/IO/media HLE for gt_native.
//
// Derived from lcs-recomp's lcs/host/lcs_profile.cpp at commit ab91e87fe38f3efc5e4443069e7ce6b5a43e615b
// (https://github.com/elmasas/lcs-recomp), MIT License, reproduced below as required. Changes for
// Gran Turismo are ours and listed in git history; the namespace stays `lcs` so the pinned
// lcs-recomp host headers keep matching.
//
// MIT License
// 
// Copyright (c) 2026 PSPRecomp contributors
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// LCS (GTA: Liberty City Stories) kernel HLE.

#include <sys/syscall.h>
#include <unistd.h>
#include "texture_dump.hpp"
#include "pad_record.hpp"
#include "scripted_run.hpp"
#include "audio_dump.hpp"
#include "frame_dump.hpp"
#include "frontend.hpp"
#include "frame_log.hpp"
#include "diff_harness.hpp"
#include "pad_script.hpp"
#include "host_hooks.hpp"
#include "vblank_pacer.hpp"
#include "lcs_profile.hpp"
#include "display_window.hpp"
#include "draw/direct.hpp"
#include "lcs_ge_exec.hpp"
#include "lcs_render_config.hpp"
#include "ge_renderer.hpp"
#include "ge_gpu_backend.hpp"
#include "lcs_audio_output.hpp"
#include "lcs_fps_overlay.hpp"
#include "lcs_frame_limit.hpp"
#include "lcs_lang.hpp"
#include "lcs_menu.hpp"
#include "absent_answers.hpp"
#include "platform/answers.hpp"
#include "platform/by_number.hpp"
#include "platform/console.hpp"
#include "platform/controls.hpp"
#include "platform/dialogs.hpp"
#include "platform/files.hpp"
#include "platform/saved_games.hpp"
#include "platform/films.hpp"
#include "platform/fonts.hpp"
#include "platform/screen.hpp"
#include "platform/sound.hpp"
#include "platform/threads.hpp"
#include "platform/user_memory.hpp"
#include "guest_call.hpp"
#include "platform/scheduler.hpp"
#include "kernel_isolation.hpp"
#include "kernel_replay_state.hpp"
#include "ge_trace.hpp"
#include "list_log.hpp"

#include "psprecomp/common.hpp"

#if defined(__linux__)
#include <pthread.h>  // pthread_setname_np (the GE thread's name)
#endif
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstdio>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <optional>
#include <thread>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <span>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace gt {
namespace {
std::atomic<PadFilterFn> g_pad_filter{nullptr};
std::atomic<VblankTickFn> g_vblank_tick{nullptr};
}  // namespace
void set_pad_filter(PadFilterFn filter) { g_pad_filter.store(filter, std::memory_order_release); }
PadFilterFn pad_filter() { return g_pad_filter.load(std::memory_order_acquire); }
void set_vblank_tick(VblankTickFn tick) { g_vblank_tick.store(tick, std::memory_order_release); }
VblankTickFn vblank_tick() { return g_vblank_tick.load(std::memory_order_acquire); }
}  // namespace gt

namespace lcs {
using namespace gt::threads;
namespace {

gt::host::Picture shown{.width = 512u};  // the last one that the game gave
std::uint64_t display_vblank_index{};
constexpr std::uint32_t kGameRenderWidthAddress = 0x08B5698Cu;

// GT_PERF_LOG: every 5 s of wall time, how many guest vblanks ran, how many were skipped to catch up
// with real time, how many frames were presented or dropped, and where the vblank thread waited.
struct PerfLog {
    std::chrono::steady_clock::time_point start{};
    std::uint64_t vblanks{}, skipped{}, dropped{}, virtual_start_us{};
    double pump_ms{}, sleep_ms{}, pump_max_ms{};
    // New images the game finished (sceDisplaySetFrameBuf flips) and how many vblanks each stayed on screen: the frame
    // rate a player sees. "presented" counts window presents, which repeat the last image when the game is late.
    std::uint64_t images{}, held[4]{};  // held[0]: 1 vblank (60 fps), [1]: 2 (30 fps), [2]: 3, [3]: 4 or more
};
// Presents run on the GE worker thread.
std::atomic<std::uint64_t> perf_presented{0u};
std::atomic<std::uint64_t> perf_present_us{0u};
std::uint64_t perf_audio_frames = 0u;  // sceAudioOutput2 frames submitted
// sceAudioOutput2 buffers submitted after the previous one had finished playing (in guest time): the host mixer then starts the buffer
// late and resets the channel when the gap passes 64 frames (~1.5 ms): an audible cut. Count, total gap and largest gap.
std::uint64_t perf_audio_late = 0u, perf_audio_gap_us = 0u, perf_audio_gap_max_us = 0u;
// Silent buffers the game itself mixed between sounding ones (all samples zero after a buffer with sound, until sound comes back):
// a cut inside the game's own mix (a voice or stream that was not ready), not the host's.
std::uint64_t perf_audio_silent = 0u, perf_audio_silent_runs = 0u;
bool perf_audio_was_sounding = false;
std::uint64_t perf_audio_pending_silent = 0u;
std::atomic<std::uint64_t> perf_ge_frames{0u};  // display lists that start a new frame
std::atomic<std::uint64_t> perf_frames_skipped{0u};  // of those, drawn with the frameskip on
std::atomic<std::uint64_t> perf_ge_wait_us{0u};  // guest thread blocked on the GE worker
// Where the guest thread waited for the GE worker: before queueing a list, in sceGeDrawSync, in sceGeListSync (the
// shutdown and the diff harness also wait, counted in the total only).
std::array<std::atomic<std::uint64_t>, 3> perf_ge_wait_site_us{};
std::atomic<std::uint64_t> perf_ge_list_us{0u};  // GE thread executing lists (decode, accumulate), presents excluded
PerfLog perf_log;
// The lag of the vblank waits that measure it (gt::VblankPacer: the first wait of each vblank), for the perf log.
struct VblankLagLog {
    std::uint64_t waits{}, over_1ms{}, over_4ms{}, over_8ms{};
    double max_ms{};
};
VblankLagLog perf_vblank_lag;
bool perf_log_enabled() {
    static const bool enabled = std::getenv("GT_PERF_LOG") != nullptr;
    return enabled;
}
double milliseconds_since(std::chrono::steady_clock::time_point since) {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - since).count();
}
void note_present(std::chrono::steady_clock::time_point begin) {
    perf_presented.fetch_add(1u);
    perf_present_us.fetch_add(static_cast<std::uint64_t>(milliseconds_since(begin) * 1000.0));
}
void perf_log_tick() {
    const auto now = std::chrono::steady_clock::now();
    if (perf_log.start == std::chrono::steady_clock::time_point{}) perf_log.start = now;
    const double seconds = std::chrono::duration<double>(now - perf_log.start).count();
    if (seconds < 5.0) return;
    const double presented = static_cast<double>(perf_presented.exchange(0u));
    const double present_us = static_cast<double>(perf_present_us.exchange(0u));
    std::fprintf(stderr,
                 "[perf] %.1f s: vblanks %.1f/s skipped %.1f/s presented %.1f/s dropped %.1f/s | "
                 "GE frames %.1f/s (frameskip %.1f/s), present %.2f ms avg, pump %.2f ms avg (max %.1f), vblank sleep %.1f%%, "
                 "GE wait %.1f%% (queue %.1f, drawsync %.1f, listsync %.1f) | audio %.0f Hz | guest time %.2fx | "
                 "images %.1f/s (held 1 vblank %llu, 2 %llu, 3 %llu, 4+ %llu)\n",
                 seconds, perf_log.vblanks / seconds, perf_log.skipped / seconds, presented / seconds,
                 perf_log.dropped / seconds, static_cast<double>(perf_ge_frames.exchange(0u)) / seconds,
                 static_cast<double>(perf_frames_skipped.exchange(0u)) / seconds,
                 presented ? present_us / 1000.0 / presented : 0.0,
                 perf_log.vblanks ? perf_log.pump_ms / perf_log.vblanks : 0.0, perf_log.pump_max_ms,
                 100.0 * perf_log.sleep_ms / (seconds * 1000.0),
                 100.0 * static_cast<double>(perf_ge_wait_us.exchange(0u)) / (seconds * 1e6),
                 100.0 * static_cast<double>(perf_ge_wait_site_us[0].exchange(0u)) / (seconds * 1e6),
                 100.0 * static_cast<double>(perf_ge_wait_site_us[1].exchange(0u)) / (seconds * 1e6),
                 100.0 * static_cast<double>(perf_ge_wait_site_us[2].exchange(0u)) / (seconds * 1e6),
                 perf_audio_frames / seconds,
                 static_cast<double>(virtual_time_us - perf_log.virtual_start_us) / (seconds * 1e6),
                 static_cast<double>(perf_log.images) / seconds, static_cast<unsigned long long>(perf_log.held[0]),
                 static_cast<unsigned long long>(perf_log.held[1]), static_cast<unsigned long long>(perf_log.held[2]),
                 static_cast<unsigned long long>(perf_log.held[3]));
    {   // GT patch 0049: the quad-strip fast path (GT_GE_FASTPATH_VERIFY=1 compares it with the general path)
        const auto fast = ge_renderer_fastpath_draws();
        const auto verified = ge_renderer_fastpath_verified();
        const auto mismatches = ge_renderer_fastpath_mismatches();
        if (fast != 0u || verified != 0u)
            std::fprintf(stderr, "[perf]   fast path: %.0f draws/s, verify: %llu draws, %llu mismatches\n",
                         static_cast<double>(fast) / seconds, static_cast<unsigned long long>(verified),
                         static_cast<unsigned long long>(mismatches));
    }
    if (perf_vblank_lag.waits != 0u)  // how late the guest thread reached each vblank (first waits only)
        std::fprintf(stderr, "[perf]   vblank lag: %llu first waits, late > 1 ms %llu, > 4 ms %llu, > 8 ms %llu, max %.1f ms\n",
                     static_cast<unsigned long long>(perf_vblank_lag.waits),
                     static_cast<unsigned long long>(perf_vblank_lag.over_1ms),
                     static_cast<unsigned long long>(perf_vblank_lag.over_4ms),
                     static_cast<unsigned long long>(perf_vblank_lag.over_8ms), perf_vblank_lag.max_ms);
    perf_vblank_lag = VblankLagLog{};
    static const bool revision_verify = std::getenv("GT_GE_REVISION_VERIFY") != nullptr;
    if (revision_verify)  // GT_GE_REVISION_VERIFY=1: the draw-state caches checked against a rebuild on every hit
        std::fprintf(stderr, "[perf]   revision verify: %llu mismatches\n",
                     static_cast<unsigned long long>(ge_renderer_revision_verify_mismatches()));
    if (ge_gpu_backend_active()) {  // GT patch 0028: what the GPU itself spent, from Vulkan timestamps
        const GeGpuPerf gpu = ge_gpu_backend_take_perf();
        const double frames = gpu.frames ? static_cast<double>(gpu.frames) : 1.0;
        std::fprintf(stderr,
                     "[perf]   GPU %.2f ms/frame over %.1f frames/s, GE thread blocked on the GPU %.1f%%, "
                     "%.1f render passes/frame, %.2f full target copies/frame, uploads %.2f MB/s, "
                     "%.0f primitives/frame, fragments %.2f x the frame's pixels\n",
                     gpu.gpu_ms / frames, static_cast<double>(gpu.frames) / seconds,
                     100.0 * gpu.fence_wait_ms / (seconds * 1000.0), static_cast<double>(gpu.passes) / frames,
                     static_cast<double>(gpu.target_copies) / frames,
                     static_cast<double>(gpu.upload_bytes) / (seconds * 1e6),
                     static_cast<double>(gpu.primitives) / frames,
                     gpu.target_pixels ? static_cast<double>(gpu.fragments) / frames / static_cast<double>(gpu.target_pixels)
                                       : 0.0);
        // GT patch 0038: the GE thread's time, split. "lists" decode and accumulate the draws; a finish records
        // the frame (uploads, commands, the present pass), submits it and presents it.
        const double finishes = gpu.finishes ? static_cast<double>(gpu.finishes) : 1.0;
        // The lists' cost per draw: A/B runs drift to different scenes (a faster GE changes the game's pacing), so
        // ms/s alone compares different workloads (docs/superpowers/plans/2026-10-16-ge-fast-path.md, Task 3).
        static std::uint64_t previous_draw_calls = 0u;
        const std::uint64_t draw_calls = ge_gpu_backend_report().game_draw_calls;
        const double draws = static_cast<double>(draw_calls - std::min(previous_draw_calls, draw_calls));
        previous_draw_calls = draw_calls;
        const double list_us = static_cast<double>(perf_ge_list_us.exchange(0u));
        std::fprintf(stderr,
                     "[perf]   GE thread: lists %.0f ms/s (%.0f ns per draw, %.0f draws/s), finishes %.0f ms/s "
                     "(%.2f ms each: record %.2f [uploads %.2f, draws %.2f, present pass %.2f], submit %.2f, present %.2f)\n",
                     list_us / 1000.0 / seconds, draws > 0.0 ? list_us * 1000.0 / draws : 0.0, draws / seconds,
                     gpu.finish_ms / seconds,
                     gpu.finish_ms / finishes, gpu.record_ms / finishes, gpu.uploads_ms / finishes,
                     gpu.draws_ms / finishes, gpu.present_pass_ms / finishes, gpu.submit_ms / finishes,
                     gpu.queue_present_ms / finishes);
    }
    {   // every way the output cuts the sound (GT patch 0065 for the host mixer's two): printed only when one happened
        std::uint64_t underruns = 0u, dropped = 0u;
        audio_output_take_cuts(underruns, dropped);
        if (perf_audio_late != 0u || underruns != 0u || dropped != 0u || perf_audio_silent_runs != 0u)
            std::fprintf(stderr, "[perf]   audio cuts: %llu late buffers (%.1f ms of gaps, largest %.1f ms), %llu output underruns, %llu blocks dropped "
                         "(guest timeline too far ahead), %llu silences in the game's own mix (%llu buffers)\n",
                         static_cast<unsigned long long>(perf_audio_late), perf_audio_gap_us / 1000.0, perf_audio_gap_max_us / 1000.0,
                         static_cast<unsigned long long>(underruns), static_cast<unsigned long long>(dropped),
                         static_cast<unsigned long long>(perf_audio_silent_runs), static_cast<unsigned long long>(perf_audio_silent));
    }
    perf_audio_silent = perf_audio_silent_runs = 0u;
    perf_audio_late = perf_audio_gap_us = perf_audio_gap_max_us = 0u;
    perf_audio_frames = 0u;
    perf_log = PerfLog{};
    perf_log.start = now;
    perf_log.virtual_start_us = virtual_time_us;
}

// Whether the last vblank that measured the lag found the host more than 4 ms late (gt::VblankPacer; read by the frameskip).
bool g_host_late = false;
// The lag the last vblank wait measured, for GT_FRAME_LOG (valid only on the first wait of each vblank).
std::int64_t g_vblank_lag_us = 0;
bool g_vblank_lag_valid = false;

// A scripted run (GT_PAD: a gate route) never fast-forwards guest time over vblanks the host was too slow for, unless
// GT_PAD_SKIP_VBLANKS is set. Guest time = vblanks waited, as when uncapped, so the script's times, the game's timers
// and its input handling stay in step however loaded the machine is (skipping let the timers outrun the waits: the
// presses of a route came at the wrong game state, docs/FINDINGS.md 2026-11-05). It still sleeps when the host is
// ahead, so a free machine keeps real-time pace.
bool scripted_run_keeps_logical_time() {
    // GT_PAD_FILE (how the gate passes routes since #1333) and GT_PAD_RECORD count too: with GT_PAD alone every gate route
    // skipped vblanks under load again and dealer timed out in most verdicts (docs/FINDINGS.md 2026-12-01).
    static const bool keep = gt::keeps_logical_time(std::getenv("GT_PAD"), std::getenv("GT_PAD_FILE"),
                                                    std::getenv("GT_PAD_RECORD"), std::getenv("GT_PAD_SKIP_VBLANKS"));
    return keep;
}

// Keeps guest time in step with the wall clock (gt::VblankPacer). Several threads wait on the same vblank (GT has two),
// so pacing each call by one period instead ran the game at half speed (docs/FINDINGS.md). Returns the vblanks to skip
// when the host has fallen behind, re-anchoring after a long stall.
std::uint32_t throttle_vblank_to_real_time() {
    static const bool uncapped = std::getenv("LCS_UNCAPPED") != nullptr;
    g_vblank_lag_valid = false;
    if (uncapped) return 0u;
    // Locked to the screen's refreshes when gt_play's presenter reports them (host/display_phase.hpp); GT_DISPLAY_LOCK=0
    // paces by the wall clock alone, GT_DISPLAY_OFFSET_US moves the vblanks within the refresh (default 1 ms after it).
    static const bool display_lock = [] {
        const char *value = std::getenv("GT_DISPLAY_LOCK");
        return value == nullptr || std::string_view(value) != "0";
    }();
    static gt::VblankPacer pacer(kVblankPeriodUs, [] {
        const char *value = std::getenv("GT_DISPLAY_OFFSET_US");
        return value != nullptr ? std::strtoll(value, nullptr, 10) : 1000;
    }());
    const std::uint64_t next_vblank_us = (virtual_time_us / kVblankPeriodUs + 1u) * kVblankPeriodUs;
    const gt::VblankPacer::Wait wait = pacer.on_wait(std::chrono::steady_clock::now(), next_vblank_us,
                                                     display_lock ? &gt::display_phase() : nullptr);
    g_host_late = pacer.host_late();
    if (wait.lag) {
        g_vblank_lag_valid = true;
        g_vblank_lag_us = wait.lag->count();
    }
    if (wait.lag && perf_log_enabled()) {
        const double ms = std::chrono::duration<double, std::milli>(*wait.lag).count();
        ++perf_vblank_lag.waits;
        perf_vblank_lag.over_1ms += ms > 1.0;
        perf_vblank_lag.over_4ms += ms > 4.0;
        perf_vblank_lag.over_8ms += ms > 8.0;
        perf_vblank_lag.max_ms = std::max(perf_vblank_lag.max_ms, ms);
    }
    if (wait.sleep_until) precise_sleep_until(*wait.sleep_until);
    return scripted_run_keeps_logical_time() ? 0u : wait.skipped_vblanks;
}

struct GeWorker {
    std::mutex mutex;
    std::condition_variable cv;
    std::thread thread;
    std::deque<std::function<void()>> tasks;
    bool busy{};
    bool stop{};
    bool started{};
    std::atomic<std::uint32_t> pending_presents{0u};
};
GeWorker ge_worker;

bool ge_async_enabled() {
    static const bool enabled = [] {
        const char *text = std::getenv("LCS_GE_ASYNC");
        return text == nullptr || *text == '\0' || std::strcmp(text, "0") != 0;
    }();
    return enabled;
}

void ge_worker_main() {
    // Named so tools.thread_cpu (and top -H) tell the GE thread from the game thread, which keeps the process name.
#if defined(__linux__)
    pthread_setname_np(pthread_self(), "gt-ge");
#endif
    for (;;) {
        std::function<void()> task;
        {
            std::unique_lock lock(ge_worker.mutex);
            ge_worker.cv.wait(lock, [] { return ge_worker.stop || !ge_worker.tasks.empty(); });
            if (ge_worker.tasks.empty()) break;
            task = std::move(ge_worker.tasks.front());
            ge_worker.tasks.pop_front();
            ge_worker.busy = true;
        }
        task();
        {
            std::lock_guard lock(ge_worker.mutex);
            ge_worker.busy = false;
        }
        ge_worker.cv.notify_all();
    }
}

void ge_worker_submit(std::function<void()> task) {
    if (!ge_async_enabled()) {
        task();
        return;
    }
    {
        std::lock_guard lock(ge_worker.mutex);
        if (!ge_worker.started) {
            ge_worker.started = true;
            ge_worker.stop = false;
            ge_worker.thread = std::thread(&ge_worker_main);
        }
        ge_worker.tasks.push_back(std::move(task));
    }
    ge_worker.cv.notify_all();
}

void ge_worker_wait_idle(int site = -1) {
    std::unique_lock lock(ge_worker.mutex);
    if (!ge_worker.started) return;
    if (ge_worker.tasks.empty() && !ge_worker.busy) return;
    const auto begin = std::chrono::steady_clock::now();
    const std::int64_t frame_log_begin_us = gt::frame_log() != nullptr ? gt::frame_log_now_us() : 0;
    ge_worker.cv.wait(lock, [] { return ge_worker.tasks.empty() && !ge_worker.busy; });
    if (gt::FrameLog *log = gt::frame_log())  // GT_FRAME_LOG: the game thread's wait, by site
        log->add_span({'W', frame_log_begin_us, gt::frame_log_now_us(), site});
    const auto waited = static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - begin).count());
    perf_ge_wait_us.fetch_add(waited);
    if (site >= 0) perf_ge_wait_site_us[static_cast<std::size_t>(site)].fetch_add(waited);
}

void ge_worker_stop() {
    std::thread worker;
    {
        std::lock_guard lock(ge_worker.mutex);
        if (!ge_worker.started) return;
        ge_worker.stop = true;
        worker = std::move(ge_worker.thread);
    }
    ge_worker.cv.notify_all();
    if (worker.joinable()) worker.join();
    std::lock_guard lock(ge_worker.mutex);
    ge_worker.started = false;
    ge_worker.stop = false;
    ge_worker.tasks.clear();
    ge_worker.pending_presents.store(0u);
}

struct GeWorkerLifetime {
    ~GeWorkerLifetime() { ge_worker_stop(); }
};
GeWorkerLifetime ge_worker_lifetime;

struct PresentRequest {
    std::uint64_t vblank{};
    std::uint32_t display_buffer{};
    std::uint32_t display_stride{};
    std::uint32_t pixel_format{};
    std::uint32_t display_width{};
    std::uint32_t display_height{};
    std::uint32_t game_width{};
    std::uint32_t game_height{};
    // The game's flip count when the vblank was reached: the frames this present may show. The GE worker runs the
    // present later (behind the lists queued before it), and the game may flip again meanwhile; reading the live count
    // there let a present take a flip from after its vblank, and the next present then found nothing new (a lost frame).
    std::uint64_t flips{};
};

void cap_frame_rate(std::uint32_t list_address) {
    static const std::uint32_t fps = [] {
        const char *text = std::getenv("LCS_FPS_CAP");
        if (text == nullptr || *text == '\0') return 0u;
        return static_cast<std::uint32_t>(std::strtoul(text, nullptr, 10));
    }();
    if (fps == 0u) return;
    static std::uint32_t last_address = 0u;
    static std::chrono::steady_clock::time_point deadline{};
    if (list_address == last_address) return;
    last_address = list_address;
    const auto period = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
        std::chrono::duration<double>(1.0 / static_cast<double>(fps)));
    const auto now = std::chrono::steady_clock::now();
    if (deadline == std::chrono::steady_clock::time_point{} || now > deadline + period * 4) {
        deadline = now + period;
        return;
    }
    if (now < deadline) precise_sleep_until(deadline);
    deadline += period;
}

bool g_ge_list_since_finish = false;

// sceDisplaySetFrameBuf calls so far. The PSP shows a new picture only when the game flips its framebuffer;
// GT has two threads waiting for vblank, and closing the GPU frame on every wait presented half-drawn frames
// (16 % of frames less than 15 ms of guest time apart — judder on every platform).
std::atomic<std::uint64_t> g_display_flips{0u};
std::uint32_t g_ge_last_list_address = 0u;

// GT_FRAMESKIP=1 (gt_play's default): when the host is late, a frame's draws into the screen
// framebuffers are not rasterized (render-to-texture draws are), so the game and its sound keep the
// PSP's pace on a slow CPU; the window keeps showing the last complete image. At most
// kMaxSkippedFrames in a row. GT_FRAMESKIP=every:N leaves out one of each N, late or not, so that two runs can be compared. Off in gt_native, whose frame dumps must show every frame.
bool frameskip_enabled() {
    static const bool enabled = [] {
        const char *text = std::getenv("GT_FRAMESKIP");
        return text != nullptr && *text != '\0' && std::strcmp(text, "0") != 0;
    }();
    return enabled;
}
std::array<std::uint32_t, 2> g_screen_buffers{};  // the last two framebuffers shown (& 0x1FFFF0)
std::array<std::atomic<bool>, 2> g_screen_stale{};  // drawn by a skipped frame: don't present

void note_screen_buffer(std::uint32_t address) {
    const std::uint32_t key = address & 0x001FFFF0u;
    if (key == g_screen_buffers[0] || key == g_screen_buffers[1]) return;
    g_screen_buffers[1] = g_screen_buffers[0];
    g_screen_buffers[0] = key;
    g_screen_stale[0] = false;
    g_screen_stale[1] = false;
}

// The picture that the next vblank shows, counted as a flip for present_frame.
void show(const gt::host::Picture &picture) {
    g_display_flips.fetch_add(1u, std::memory_order_release);  // a finished frame: present_frame
    if (gt::FrameLog *log = gt::frame_log()) {  // GT_FRAME_LOG: when the flip took effect, by the thread that made it
        const std::int64_t now_us = gt::frame_log_now_us();
        log->add_span({'F', now_us, now_us, thread_table.current_uid});
    }
    if (picture.at != 0u) note_screen_buffer(picture.at);
    shown = picture;
}

std::atomic<bool> *screen_staleness(std::uint32_t address) {
    const std::uint32_t key = address & 0x001FFFF0u;
    for (std::size_t i = 0; i < g_screen_buffers.size(); ++i)
        if (g_screen_buffers[i] != 0u && g_screen_buffers[i] == key) return &g_screen_stale[i];
    return nullptr;
}
bool g_skip_frame = false;  // decided at each vblank wait, used by the lists enqueued after it
bool skip_next_frame() {
    constexpr unsigned kMaxSkippedFrames = 4u;  // vblank waits: GT makes two per refresh
    static unsigned in_a_row = 0u;
    static const unsigned long every = [] {
        const char *text = std::getenv("GT_FRAMESKIP");
        return text != nullptr && std::strncmp(text, "every:", 6u) == 0 ? std::strtoul(text + 6, nullptr, 10) : 0ul;
    }();
    if (every != 0ul) {
        static unsigned long asked = 0ul;
        return ++asked % every == 0ul;
    }
    if (!frameskip_enabled() || !g_host_late || in_a_row >= kMaxSkippedFrames) {
        in_a_row = 0u;
        return false;
    }
    ++in_a_row;
    return true;
}

// `picture`: what the library wrote for that list, when it draws without lists.
void execute_ge_list_frame(psprecomp::Runtime &rt, std::uint32_t list_address, std::uint64_t vblank,
                           const gt::render::Picture *picture = nullptr, bool skip_screen_draws = false) {
    if (perf_log_enabled() && list_address != g_ge_last_list_address) {
        perf_ge_frames.fetch_add(1u);
        if (skip_screen_draws) perf_frames_skipped.fetch_add(1u);
    }
    if (g_ge_list_since_finish && list_address != g_ge_last_list_address) {
        // Not the image the window keeps.
        ge_finish_shows_this_frame() = false;
        (void)ge_gpu_backend_finish_color_frame(vblank);
        ge_finish_shows_this_frame() = true;
    }
    ge_set_frameskip(skip_screen_draws, g_screen_buffers[0], g_screen_buffers[1]);
    const auto list_begin = std::chrono::steady_clock::now();
    const std::int64_t frame_log_list_us = gt::frame_log() != nullptr ? gt::frame_log_now_us() : 0;
    if (picture != nullptr) execute_picture_rendered(rt.memory(), *picture);
    else execute_ge_list_rendered(rt.memory(), list_address);
    if (gt::FrameLog *log = gt::frame_log())  // GT_FRAME_LOG: the GE worker's time on this list
        log->add_span({'L', frame_log_list_us, gt::frame_log_now_us(), 0});
    if (perf_log_enabled())
        perf_ge_list_us.fetch_add(static_cast<std::uint64_t>(milliseconds_since(list_begin) * 1000.0));
    ge_set_frameskip(false, 0u, 0u);
    if (std::atomic<bool> *stale = screen_staleness(rendered_render_target())) *stale = skip_screen_draws;
    g_ge_list_since_finish = true;
    g_ge_last_list_address = list_address;
}

// GT_PRESENT_TRACE=1: histogram (printed at exit) of the time between consecutive new frames handed to the
// window — the frame pacing a player sees. A smooth 30 fps game shows one tall bar near 33 ms.
void note_present_interval(bool new_frame) {
    static const bool enabled = std::getenv("GT_PRESENT_TRACE") != nullptr;
    if (!enabled || !new_frame) return;
    struct Histogram {
        const char *name;
        std::array<std::uint64_t, 12> buckets{};  // <8, <12, <15, <18, <22, <30, <36, <45, <60, <90, <150, more ms
        ~Histogram() {
            static constexpr const char *labels[] = {"<8", "8-12", "12-15", "15-18", "18-22", "22-30", "30-36",
                                                     "36-45", "45-60", "60-90", "90-150", ">=150"};
            std::fprintf(stderr, "[present] %s intervals between new frames (ms):", name);
            for (std::size_t i = 0; i < buckets.size(); ++i) std::fprintf(stderr, " %s:%llu", labels[i],
                                                                          static_cast<unsigned long long>(buckets[i]));
            std::fprintf(stderr, "\n");
        }
    };
    static Histogram histogram{"host"};
    static Histogram guest_histogram{"guest"};  // the same intervals in guest (PSP) time: the game's own pacing
    static std::chrono::steady_clock::time_point last{};
    static std::uint64_t last_guest_us = 0u;
    const auto now = std::chrono::steady_clock::now();
    static constexpr double edges[] = {8, 12, 15, 18, 22, 30, 36, 45, 60, 90, 150};
    const auto add = [](Histogram &h, double ms) {
        std::size_t bucket = 0;
        while (bucket < 11 && ms >= edges[bucket]) ++bucket;
        ++h.buckets[bucket];
    };
    if (last != std::chrono::steady_clock::time_point{}) {
        add(histogram, std::chrono::duration<double, std::milli>(now - last).count());
        add(guest_histogram, static_cast<double>(virtual_time_us - last_guest_us) / 1000.0);
    }
    last = now;
    last_guest_us = virtual_time_us;
}

void present_frame(psprecomp::Runtime &rt, const PresentRequest &request) {
    const std::int64_t frame_log_begin_us = gt::frame_log() != nullptr ? gt::frame_log_now_us() : 0;
    std::uint32_t present_buffer = request.display_buffer;
    std::uint32_t present_stride = request.display_stride;
    const std::uint32_t render_target = rendered_render_target();
    const std::uint32_t render_stride = rendered_render_stride();
    if (render_target != 0u && render_stride != 0u &&
        render_target != request.display_buffer) {
        present_buffer = render_target;
        present_stride = render_stride;
    }
    std::uint32_t present_width = request.display_width;
    std::uint32_t present_height = request.display_height;
    if (present_buffer != request.display_buffer &&
        request.game_width >= 240u && request.game_width <= present_stride &&
        request.game_height >= 136u && request.game_height <= 512u) {
        present_width = request.game_width;
        present_height = request.game_height;
    }
    ge_gpu_backend_set_display_framebuffer(present_buffer, present_width, present_height);
    fps_overlay_render_frame(present_buffer, present_width, present_height);
    // With the GPU drawing, a frame is closed and presented only once the game has flipped since the last
    // one (see g_display_flips); until then the window keeps the last complete frame.
    static std::uint64_t finished_flips = 0u;
    const std::uint64_t flips = request.flips;
    const bool flipped = flips != finished_flips;
    const bool gpu_active = ge_gpu_backend_active();
    const bool gpu_frame_ready = (!gpu_active || flipped) && ge_gpu_backend_finish_color_frame(request.vblank);
    if (flipped) finished_flips = flips;
    if (gpu_active && !flipped) g_ge_list_since_finish = true;  // the open frame keeps its draws
    else g_ge_list_since_finish = false;
    static std::uint64_t vblanks_since_gpu_frame = 0u;
    static bool holding_gpu_frame = false;
    // Hold the last GPU frame while the game draws the next one (GT draws at 30 fps in places: up to ~4
    // vblank waits between flips); only a long stall (loading, ~1 s) falls back to the guest framebuffer.
    if (gpu_frame_ready) {
        holding_gpu_frame = true;
        vblanks_since_gpu_frame = 0u;
    } else if (holding_gpu_frame && ++vblanks_since_gpu_frame > 120u) {
        holding_gpu_frame = false;
    }

    bool presented_gpu_frame = false;
    note_present_interval(gpu_frame_ready);  // GT_PRESENT_TRACE=1: frame pacing histogram
    if (ge_gpu_backend_presents_directly()) {
        const bool show_guest = !gpu_frame_ready && !holding_gpu_frame &&
                                ge_gpu_backend_guest_present_available();
        if (!show_guest) {
            ge_gpu_backend_mark_window_presented();
            presented_gpu_frame = true;
        }
    } else if ((gpu_frame_ready || holding_gpu_frame) && ge_gpu_backend_active()) {
        const GeGpuBackendReport gpu = ge_gpu_backend_report();
        const std::span<const std::byte> rgba = ge_gpu_backend_game_frame_rgba();
        if (!rgba.empty()) {
            display_window_present_rgba(rgba, gpu.offscreen_width, gpu.offscreen_height);
            ge_gpu_backend_mark_window_presented();
            presented_gpu_frame = true;
        }
    }
    const std::atomic<bool> *stale = screen_staleness(present_buffer);
    if (ge_gpu_backend_active() && !ge_gpu_backend_presents_directly()) {  // the GPU gate (GT_GPU_DUMP)
        const GeGpuBackendReport gpu = ge_gpu_backend_report();
        gt::gpu_frame_dump(rt, gpu_frame_ready ? ge_gpu_backend_game_frame_rgba() : std::span<const std::byte>{},
                           gpu.offscreen_width, gpu.offscreen_height, present_buffer, present_stride,
                           request.pixel_format, present_width, present_height, gpu_frame_ready,
                           request.vblank, gpu.game_frame_rgba_vblank);
    }
    if (!presented_gpu_frame && (stale == nullptr || !stale->load())) {
        gt::frame_dump(rt, present_buffer, present_stride, request.pixel_format, present_width, present_height, request.vblank);
        display_window_present(rt, present_buffer, present_stride, request.pixel_format,
                               present_width, present_height);
    }
    if (gt::FrameLog *log = gt::frame_log()) {  // GT_FRAME_LOG: one row per present, stamped when it returned
        const std::int64_t end_us = gt::frame_log_now_us();
        log->add_present({end_us, request.vblank, virtual_time_us, flipped, gpu_frame_ready,
                          stale != nullptr && stale->load(), end_us - frame_log_begin_us});
    }
}

}

void set_wall_clock_limit(double seconds) { stop_after(seconds); }

void ge_worker_shutdown() {
    ge_worker_stop();
}

// ---------------------------------------------------------------------------------------------
// Gran Turismo additions (ours). Imports GT calls during boot that lcs-recomp's LCS profile never
// needed. Return values follow what PPSSPP 1.20.4 returns for the same calls on the original game
// (recomp/analysis/ppsspp.log; numbers in docs/FACTS.md). Not ported from PPSSPP's source.
// ---------------------------------------------------------------------------------------------
namespace {

void install_gt_additions(psprecomp::Runtime &runtime) {
    gt::absent::install(runtime);
    gt::host::register_by_number(runtime);
}

// Draws a list of the game: here, or in the GE thread when there is one. A list of the vblank's own handler is only read.
gt::host::Drawn draw(std::uint32_t list) {
    auto &rt = gt::host::console();
    const auto picture = gt::draw::picture_of(list);
    static bool said = false;
    if (picture != nullptr && !std::exchange(said, true)) std::fprintf(stderr, "[ge] the first picture without a list of commands\n");  // tools/gpu_gate.sh looks for it
    if (picture == nullptr) {
        gt::trace_ge_list(rt.memory(), list, display_vblank_index);
        gt::log_list(rt.memory(), list, display_vblank_index);
    }
    const auto read = [&]() -> gt::host::Drawn {
        if (picture != nullptr) return {true, 0u};  // `end_list` always writes its end, with the number 0
        const GeListPrescan scan = prescan_ge_list(rt.memory(), list);
        return {scan.finished, scan.finish_argument};
    };
    if (in_vblank_handler()) return read();
    cap_frame_rate(list);
    ge_worker_wait_idle(0);
    lcs_menu_enqueue();
    // One decision per frame (from one flip to the next): a frame whose lists straddle a vblank
    // wait is either drawn whole or skipped whole, never shown half drawn.
    static std::uint64_t decided_flips = ~std::uint64_t{0};
    static bool skip = false;
    if (const std::uint64_t flips = g_display_flips.load(std::memory_order_acquire); flips != decided_flips) {
        decided_flips = flips;
        skip = g_skip_frame;
    }
    if (!ge_async_enabled()) {
        execute_ge_list_frame(rt, list, display_vblank_index, picture.get(), skip);
        return {rendered_list_finished(), rendered_finish_argument()};
    }
    const gt::host::Drawn drawn = read();
    ge_worker_submit([&rt, list, picture, vblank = display_vblank_index, skipped = skip] { execute_ge_list_frame(rt, list, vblank, picture.get(), skipped); });
    return drawn;
}

void wait_for_vblank() {
    auto &rt = gt::host::console();
    ++display_vblank_index;
    check_time_limit(0x40u);
    PresentRequest request{};
    request.vblank = display_vblank_index;
    request.flips = g_display_flips.load(std::memory_order_acquire);
    request.display_buffer = shown.at;
    request.display_stride = shown.width;
    request.pixel_format = shown.format;
    request.display_width = gt::host::screen_size().width;
    request.display_height = gt::host::screen_size().height;
    if (rt.memory().contains(kGameRenderWidthAddress, 8u)) {
        request.game_width = rt.memory().load32(kGameRenderWidthAddress);
        request.game_height = rt.memory().load32(kGameRenderWidthAddress + 4u);
    }
    const bool perf = perf_log_enabled();
    if (perf) ++perf_log.vblanks;
    // GT waits for vblank from two threads, so this runs twice per vblank. The PSP latches the frame
    // buffer once per vblank: present only on the first wait of each guest vblank period, or a flip
    // between the two waits reaches the window a few ms after the previous frame (uneven pacing).
    static std::uint64_t presented_period = ~std::uint64_t{0};
    const std::uint64_t period = virtual_time_us / kVblankPeriodUs;
    const bool new_period = period != presented_period;
    if (perf && new_period) {  // a new image since the last vblank: how long the previous one stayed
        static std::uint64_t last_flips = 0u, last_change = 0u;
        if (const std::uint64_t flips = g_display_flips.load(std::memory_order_acquire); flips != last_flips) {
            if (last_change != 0u) {
                const std::uint64_t held = period - last_change;
                ++perf_log.held[held >= 4u ? 3u : (held == 0u ? 0u : held - 1u)];
            }
            ++perf_log.images;
            last_flips = flips;
            last_change = period;
        }
    }
    presented_period = period;
    if (gt::FrameLog *log = gt::frame_log()) {  // GT_FRAME_LOG: every vblank wait, tag 1 = the period's first
        const std::int64_t now_us = gt::frame_log_now_us();
        log->add_span({'B', now_us, now_us, thread_table.current_uid * 2 + (new_period ? 1 : 0)});
    }
    // Wait for the vblank in real time first, then present: the window gets frames at the vblank
    // instant, not whenever the game thread got here (which varies with the frame's CPU work).
    audio_output_advance(virtual_time_us);
    const auto sleep_begin = std::chrono::steady_clock::now();
    const std::uint32_t skipped = throttle_vblank_to_real_time();
    g_skip_frame = skip_next_frame();
    if (gt::FrameLog *log = gt::frame_log(); log != nullptr && g_vblank_lag_valid)  // GT_FRAME_LOG: the first wait of each vblank
        log->add_vblank({gt::frame_log_now_us(), display_vblank_index, virtual_time_us, g_vblank_lag_us,
                         static_cast<std::int64_t>(milliseconds_since(sleep_begin) * 1000.0), skipped, g_skip_frame});
    if (g_vblank_lag_valid) {  // GT_FRAME_LOG: the first wait of each vblank, which measures the lag
        if (gt::FrameLog *log = gt::frame_log()) {
            const std::int64_t now_us = gt::frame_log_now_us();
            log->add_vblank({now_us, display_vblank_index, virtual_time_us, g_vblank_lag_us,
                             static_cast<std::int64_t>(milliseconds_since(sleep_begin) * 1000.0), skipped, g_host_late});
        }
    }
    if (perf) {
        perf_log.sleep_ms += milliseconds_since(sleep_begin);
        perf_log.skipped += skipped;
        perf_log_tick();
    }
    if (skipped != 0u) {
        virtual_time_us += static_cast<std::uint64_t>(skipped) * kVblankPeriodUs;
        display_vblank_index += skipped;
    }
    if (!new_period) {
        // same vblank as the previous wait: the window already shows what this vblank latched
    } else if (!ge_async_enabled()) {
        const auto begin = std::chrono::steady_clock::now();
        present_frame(rt, request);
        if (perf) note_present(begin);
    } else if (ge_worker.pending_presents.load() == 0u || gt::frame_dump_wanted()) {  // a late drawing thread leaves pictures out, but not one that is to be written
        ge_worker.pending_presents.fetch_add(1u);
        ge_worker_submit([&rt, request, perf] {
            const auto begin = std::chrono::steady_clock::now();
            present_frame(rt, request);
            if (perf) note_present(begin);
            ge_worker.pending_presents.fetch_sub(1u);
        });
    } else if (perf) {
        ++perf_log.dropped;
    }

    const auto pump_begin = std::chrono::steady_clock::now();
    if (static bool once = false; !once && std::getenv("GT_LOG_PUMP_THREAD") != nullptr) {  // which thread pumps SDL events (docs/FACTS.md)
        once = true;
        std::fprintf(stderr, "[pump] display_window_pump runs on tid %ld\n", static_cast<long>(::syscall(SYS_gettid)));
    }
    display_window_pump();
    gt::frontend_menus_tick();
    if (perf) {
        const double pump = milliseconds_since(pump_begin);
        perf_log.pump_ms += pump;
        perf_log.pump_max_ms = std::max(perf_log.pump_max_ms, pump);
    }
    gt::pad_script_note_virtual_time(virtual_time_us);
    gt::pad_script_tick(rt);
    if (const gt::VblankTickFn tick = gt::vblank_tick()) {  // once per game vblank (two threads wait for each): the mod API v2 tick
        static std::uint64_t ticked_vblank = ~std::uint64_t{0};
        if (display_vblank_index != ticked_vblank) {
            ticked_vblank = display_vblank_index;
            tick(rt, *gt::call_place.registers, display_vblank_index);
        }
    }
    if (display_window_closed()) {
        ge_worker_wait_idle();
        rt.stop("Display window closed");
        return;
    }
    const std::uint32_t vblank_delay = static_cast<std::uint32_t>(
        (virtual_time_us / kVblankPeriodUs + 1u) * kVblankPeriodUs - virtual_time_us);
    pause_and_hear(vblank_delay);
}

} // namespace

void install_profile(psprecomp::Runtime &runtime, std::uint32_t user_arena_start) {
    start_threads();
    const char *reads_lists = gt::draw::who_reads_lists();
    if (reads_lists != nullptr && rendering_direct()) std::fprintf(stderr, "[ge] %s reads the lists of commands: the game draws with them (Direct=false)\n", reads_lists);
    gt::draw::use_direct(rendering_direct() && reads_lists == nullptr);
    lcs_menu_init(runtime);

    ThreadRecord module_thread{};
    module_thread.name = "module_start";
    module_thread.priority = 32u;
    module_thread.stack_size = 0x10000u;
    module_thread.stack_top = 0x08000000u + static_cast<std::uint32_t>(runtime.memory().bytes().size());  // 0x0A000000 on the PSP (--memory)
    module_thread.stack_bottom = module_thread.stack_top - module_thread.stack_size;
    module_thread.kernel_context = module_thread.stack_top - 0x100u;
    gt::host::start_console(runtime);
    gt::host::start_user_memory(user_arena_start, module_thread.stack_bottom);
    module_thread.state = ThreadState::Running;
    if (!runtime.memory().contains(module_thread.stack_bottom, module_thread.stack_size))
        throw psprecomp::Error("LCS module_start stack falls outside PSP user RAM");
    lay_stack(module_thread, 0);
    runtime.cpu().set_gpr(26, module_thread.kernel_context);
    runtime.cpu().set_gpr(29, module_thread.kernel_context);
    thread_table.threads.emplace(0, std::move(module_thread));

    gt::host::start_saved_games();
    gt::host::start_dialogs();
    gt::host::start_sound();
    gt::host::start_files(disc_ready);
    ge_worker_stop();
    gt::host::start_films();
    gt::host::start_fonts();
    shown = {.width = 512u};
    gt::host::start_screen();
    display_vblank_index = 0u;
    virtual_time_us = 0u;
    lcs_install_lang(runtime);

    {
        const char *interval_text = std::getenv("PSPRECOMP_TIME_TICK_DISPATCHES");
        std::uint64_t interval = 256u;
        if (interval_text != nullptr && *interval_text != '\0') {
            interval = std::strtoull(interval_text, nullptr, 0);
        }
        set_tick(interval);
    }
    install_gt_additions(runtime);  // GT imports the LCS profile lacks (see block above install_profile)

}

}

namespace gt {
using namespace lcs;
using namespace threads;

// It waits as long as the sound lasts.
s32 host::audio_output2_output_blocking(u32 volume, u32 buffer) {
    // GT's whole mix (SAS) goes out here: 16-bit stereo at 44.1 kHz. Sent to the host's
    // output as channel 7 (GT reserves no normal channels), queued back to back in guest time.
    constexpr std::uint32_t kOutput2Channel = 7u;
    static std::uint64_t next_start_us = 0u;
    const std::uint32_t reserved = gt::host::main_output_samples();
    const std::uint32_t samples = reserved != 0u ? reserved : 0x200u;
    const std::uint64_t duration_us = static_cast<std::uint64_t>(samples) * 1'000'000u / 44'100u;
    const std::uint64_t start_us = std::max(next_start_us, virtual_time_us);
    if (next_start_us != 0u && virtual_time_us > next_start_us + 1'450u) {  // > 64 frames: the mixer resets the channel
        const std::uint64_t gap = virtual_time_us - next_start_us;
        ++perf_audio_late;
        perf_audio_gap_us += gap;
        perf_audio_gap_max_us = std::max(perf_audio_gap_max_us, gap);
    }
    next_start_us = start_us + duration_us;
    const std::size_t count = static_cast<std::size_t>(samples) * 2u;
    if (buffer != 0u && memory().contains(buffer, count * sizeof(std::int16_t))) {
        std::vector<std::int16_t> pcm(count);
        for (std::size_t index = 0; index < count; ++index)
            pcm[index] = static_cast<std::int16_t>(memory().load16(buffer + static_cast<std::uint32_t>(index * 2u)));
        gt::audio_dump(kOutput2Channel, pcm, true, 44'100u);
        perf_audio_frames += samples;
        const bool sounding = std::any_of(pcm.begin(), pcm.end(), [](std::int16_t s) { return s != 0; });
        if (!sounding && perf_audio_was_sounding) ++perf_audio_pending_silent;  // a silence that started after sound
        else if (!sounding && perf_audio_pending_silent != 0u) ++perf_audio_pending_silent;
        if (sounding && perf_audio_pending_silent != 0u && perf_audio_pending_silent <= 40u) {  // sound came back within ~0.5 s: a cut
            perf_audio_silent += perf_audio_pending_silent;
            ++perf_audio_silent_runs;
        }
        if (sounding) perf_audio_pending_silent = 0u;
        perf_audio_was_sounding = sounding;
        audio_output_submit(pcm, samples, true, volume, volume, 44'100u, kOutput2Channel, start_us,
                            virtual_time_us);
    }
    return static_cast<s32>(pause(static_cast<u32>(duration_us), samples));
}

s32 host::ctrl_read_buffer_positive(u32 data, u32 count) {
    auto &rt = console();
    // GT_SYNTH: GT_SYNTH_AFTER vblanks (default 300) after the pad script is done, this thread's pad read runs the
    // synthetic cases on a copy of its context, then the run ends (diff_harness.hpp).
    if (gt::synthetic_mode()) {
        static const std::uint64_t after = [] {
            const char *text = std::getenv("GT_SYNTH_AFTER");
            return text != nullptr ? std::strtoull(text, nullptr, 10) : 300ull;
        }();
        const std::uint64_t done = gt::pad_script_done_vblank();
        if (done != 0u && gt::pad_script_vblanks() >= done + after && !rt.stopped()) {
            const char *seed = std::getenv("GT_SYNTH_SEED");
            run_synthetic_cases(rt, *call_place.registers, seed != nullptr ? std::strtoull(seed, nullptr, 10) : 1ull);
            rt.stop("Synthetic cases done");
            return 0;
        }
    }
    const HostInputState host = display_window_input();
    std::uint32_t buttons = host.buttons | gt::scripted_buttons();  // + GT_PAD
    std::uint8_t analog_x = host.analog_x, analog_y = host.analog_y;
    if (std::uint8_t sx = 0u, sy = 0u; gt::scripted_analog(sx, sy)) {  // a GT_PAD ANALOG item wins while held
        analog_x = sx;
        analog_y = sy;
    }
    if (const gt::PadFilterFn filter = gt::pad_filter()) filter(display_vblank_index, buttons, analog_x, analog_y);  // gt_play: the pad menu
    gt::pad_record_pad(gt::pad_script_vblanks(), buttons, analog_x, analog_y);  // GT_PAD_RECORD: what the game reads
    const std::int32_t written = write_buttons(data, count, {buttons, analog_x, analog_y});
    if (written <= 0) return written;
    // GT: the pad is sampled once per vblank; a second read by the same thread inside one
    // sample period blocks until the next sample (PPSSPP: "ctrl buffer waited"). Without this
    // a GT thread polls in a tight loop and starves every other thread. The period must be the
    // kernel's vblank period (59.94 Hz), not 1/60 s, or samples arrive before the vblank.
    constexpr std::uint64_t kSamplePeriodUs = kVblankPeriodUs;
    static std::unordered_map<std::int32_t, std::uint64_t> last_period;
    const std::uint64_t period = virtual_time_us / kSamplePeriodUs;
    auto [seen, fresh] = last_period.try_emplace(thread_table.current_uid, period);
    if (!fresh && seen->second >= period) {
        seen->second = period + 1u;
        // +1 us: the sample is delivered right after the vblank, so threads waiting on the
        // vblank itself resume first (PPSSPP: "entered vblank" before "ctrl buffers updated").
        const auto wait_us = static_cast<std::uint32_t>((period + 1u) * kSamplePeriodUs - virtual_time_us + 1u);
        return static_cast<s32>(pause(wait_us, static_cast<u32>(written)));
    }
    seen->second = period;
    return written;
}

s32 host::display_wait_vblank() {
    wait_for_vblank();
    return 0;
}
s32 host::display_wait_vblank_start_cb() { return display_wait_vblank(); }

KernelReplayState save_kernel_replay_state() {
    KernelReplayState state;
    const host::UserMemory &memory = host::user_memory();
    for (const auto &[number, block] : memory.blocks) state.blocks.push_back({number, {block.address, block.bytes}});
    for (const auto &hole : memory.holes) state.free_ranges.push_back({hole.address, hole.bytes});
    state.next_address = memory.low;
    state.next_uid = memory.next_number;
    state.next_stack_top = memory.high;
    for (const auto &[uid, thread] : threads::thread_table.threads) state.thread_priorities.push_back({uid, thread.priority});
    std::sort(state.thread_priorities.begin(), state.thread_priorities.end());
    state.next_lwmutex_uid = threads::next_light_mutex;
    for (const auto &[uid, mutex] : threads::mutexes) state.mutexes.push_back({uid, {mutex.owner, mutex.count}});
    std::sort(state.mutexes.begin(), state.mutexes.end());
    return state;
}

void restore_kernel_replay_state(const KernelReplayState &state) {
    host::UserMemory &memory = host::user_memory();
    memory.blocks.clear();
    for (const auto &[number, block] : state.blocks) memory.blocks.emplace(number, host::Piece{block.first, block.second});
    memory.holes.clear();
    for (const auto &[address, bytes] : state.free_ranges) memory.holes.push_back({address, bytes});
    memory.low = state.next_address;
    memory.next_number = state.next_uid;
    memory.high = state.next_stack_top;
    for (const auto &[uid, priority] : state.thread_priorities) {
        const auto thread = threads::thread_table.threads.find(uid);
        if (thread != threads::thread_table.threads.end()) thread->second.priority = priority;
    }
    threads::next_light_mutex = state.next_lwmutex_uid;
    for (const auto &[uid, held] : state.mutexes) {
        const auto mutex = threads::mutexes.find(uid);
        if (mutex != threads::mutexes.end()) {
            mutex->second.owner = held.first;
            mutex->second.count = held.second;
        }
    }
}

} // namespace gt

namespace gt {
void wait_for_ge_idle() { lcs::ge_worker_wait_idle(); }
std::uint64_t host::microseconds() { return threads::virtual_time_us; }
void host::show(const Picture &picture) { lcs::show(picture); }
host::Drawn host::draw(u32 list) { return lcs::draw(list); }
void host::wait_until_drawn(int why) { lcs::ge_worker_wait_idle(why); }
void host::call_when_drawn(s32, u32 function, u32 number, u32 argument) { threads::call_after_drawing(function, number, argument); }

std::vector<std::pair<std::uint32_t, std::uint32_t>> kernel_thread_stacks() {
    std::vector<std::pair<std::uint32_t, std::uint32_t>> stacks;
    for (const auto &[uid, thread] : threads::thread_table.threads)
        if (thread.stack_bottom != 0u) stacks.emplace_back(thread.stack_bottom, thread.stack_top);
    for (const auto &block : threads::thread_table.free_stacks) stacks.emplace_back(block.bottom, block.top);
    // The last stacks to be given back are free memory again: nobody owns it, and it holds what those threads left.
    const std::uint32_t free_from = std::max(gt::host::user_memory().low, threads::thread_table.lowest_stack);
    if (free_from < gt::host::user_memory().high) stacks.emplace_back(free_from, gt::host::user_memory().high);
    return stacks;
}

// The PSP threads and where each one stands, for a run that stalls (a pad WAIT that timed out): a deadlocked game
// still counts vblanks on another thread, so the stall shows here and not in the [pad] line.
void kernel_thread_report() {
    static const char *const kStates[] = {"created", "ready", "running", "sleeping", "delayed", "completed", "io-deferred"};
    const auto &table = threads::thread_table;
    std::fprintf(stderr, "[threads] current %d, virtual time %llu us\n", table.current_uid,
                 static_cast<unsigned long long>(threads::virtual_time_us));
    for (const auto &[uid, thread] : table.threads) {
        std::fprintf(stderr, "[threads]   %d %-24s %-11s waits for %-20s wakeups %u delay_until %llu%s\n", uid,
                     thread.name.c_str(), kStates[static_cast<int>(thread.state)], thread.waits_for.c_str(),
                     thread.wakeup_count, static_cast<unsigned long long>(thread.delay_until_us),
                     thread.externally_suspended ? " suspended" : "");
    }
}
} // namespace gt
