// gt_play's own host hooks: setting up lcs-recomp's real backends (MIT, compiled from the pinned
// checkout) in the order its LCSNative main uses, and the few parts of its host interface GT must not
// take from the LCS implementation. Design: docs/superpowers/specs/2026-10-10-playable-window-design.md.

#include "display_phase.hpp"
#include "frame_log.hpp"
#include "ge_trace.hpp"
#ifdef GT_MOD_DOWNLOADER
#include "mod_store.hpp"
#endif
#include "display_window.hpp"
#include "draw_composite.hpp"
#include "draw_log.hpp"
#include "frame_dump.hpp"
#include "frontend.hpp"
#include "ge_gpu_backend.hpp"
#include "lcs_audio_output.hpp"
#include "lcs_lang.hpp"
#include "lcs_render_config.hpp"
#include "lcs_display_menu.hpp"
#include "cheat_device/device.hpp"
#include "cheat_device/keyboard_sdl.hpp"
#include "host_hooks.hpp"
#include "mod_loader.hpp"
#include "mod_services.hpp"
#include "mod_menu.hpp"
#include "ui_view.hpp"
#include "ui/menus.hpp"
#include "pad_menu.hpp"
#include "pad_script.hpp"

#include <cstddef>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>
#include <filesystem>
#include <optional>
#include <span>
#include <cstdlib>
#include <thread>
#include <iostream>
#include <string>

namespace lcs {

// lcs_lang.cpp patches LCS's text tables in guest memory: never on GT.
void lcs_install_lang(psprecomp::Runtime &) {}

} // namespace lcs

namespace {

// The mod draw layer (API v8): the command list of each pass goes to lcs' worker (lcs patch 0071) and, for the frame dumps, is kept to be
// rasterized at the dump's size (the dump has no GPU present to composite it).
using DC = gt::mods::services::DrawCommand;
static_assert(sizeof(DC) == sizeof(lcs::HostDrawCmd) && offsetof(DC, kind) == offsetof(lcs::HostDrawCmd, kind) && offsetof(DC, a) == offsetof(lcs::HostDrawCmd, a) &&
              offsetof(DC, b) == offsetof(lcs::HostDrawCmd, b) && offsetof(DC, c) == offsetof(lcs::HostDrawCmd, c) && offsetof(DC, d) == offsetof(lcs::HostDrawCmd, d) &&
              offsetof(DC, e) == offsetof(lcs::HostDrawCmd, e) && offsetof(DC, rgba) == offsetof(lcs::HostDrawCmd, rgba) && offsetof(DC, text) == offsetof(lcs::HostDrawCmd, text) &&
              sizeof(DC::text) == sizeof(lcs::HostDrawCmd::text), "DrawCommand mirrors lcs::HostDrawCmd field by field (lcs patch 0071); the copy below is per field anyway");
std::mutex g_draw_mutex;
std::vector<lcs::HostDrawCmd> g_draw_last;

void draw_sink(const gt::mods::services::DrawCommand *commands, std::size_t count) {
#ifdef GT_DRAW_SABOTAGE_NO_FLUSH  // verification only: the list never reaches the window or the dumps
    (void)commands, (void)count;
    return;
#endif
    std::vector<lcs::HostDrawCmd> list(count);
    for (std::size_t i = 0; i < count; ++i) {
        lcs::HostDrawCmd &out = list[i];
        out.kind = static_cast<lcs::HostDrawKind>(commands[i].kind);
        out.a = commands[i].a, out.b = commands[i].b, out.c = commands[i].c, out.d = commands[i].d, out.e = commands[i].e;
        std::memcpy(out.rgba, commands[i].rgba, sizeof out.rgba);
        std::memcpy(out.text, commands[i].text, sizeof out.text);
    }
    lcs::host_draw_submit(list.data(), list.size());
    std::lock_guard<std::mutex> lock(g_draw_mutex);
    g_draw_last = std::move(list);
}

void grade_sink(const gt::mods::services::SceneGrade &grade) {
#ifdef GT_GRADE_SABOTAGE_IGNORE  // verification only: the grade is dropped
    (void)grade;
    return;
#endif
    lcs::host_scene_grade_set(lcs::HostSceneGrade{grade.r, grade.g, grade.b, grade.brightness, grade.saturation});
}

// The frame dumps show what the window shows: the game picture graded, the mods' layer over it (ungraded).
void frame_composer(std::vector<std::uint8_t> &rgb, std::uint32_t width, std::uint32_t height) {
    lcs::host_scene_grade_apply_rgb(lcs::host_scene_grade(), rgb.data(), static_cast<std::size_t>(width) * height);  // neutral: untouched
    std::vector<lcs::HostDrawCmd> list;
    {
        std::lock_guard<std::mutex> lock(g_draw_mutex);
        list = g_draw_last;
    }
    if (list.empty() || width == 0u || height == 0u) return;
    // The logical space is 480 x 272: a dump of another size scales it (as the window does with the game rectangle).
    std::vector<std::uint8_t> layer(static_cast<std::size_t>(width) * height * 4u);
    lcs::host_draw_rasterize(list.data(), list.size(), layer.data(), width, height);
    gt::blend_rgba_over_rgb(rgb, layer.data(), width, height);
}

} // namespace

// GT_DRAW_LOG: the record of what each picture gives to the graphics card (host/draw_log.hpp).
static void start_draw_log() {
    const char *path = std::getenv("GT_DRAW_LOG"), *full = std::getenv("GT_DRAW_WORDS");
    if (path == nullptr || *path == '\0') return;
    std::FILE *file = std::fopen(path, "w");
    if (file == nullptr) {
        std::cerr << "[ge] GT_DRAW_LOG: cannot write " << path << "\n";
        std::exit(2);  // a comparison without its record must not pass
    }
    static gt::DrawLog log(file, full != nullptr ? std::strtoll(full, nullptr, 0) : -1ll);
    lcs::ge_gpu_backend_set_picture_hook([](std::uint64_t vblank, std::span<const lcs::GeGpuBatch> draws, std::span<const lcs::GeGpuUploadVertex> vertices,
                                            std::span<const std::uint32_t> indices) { log.add(vblank, draws, vertices, indices); });
}

// Settings come from gt_play.ini next to the executable (config/gt_play.ini, copied by CMake;
// PSPRECOMP_CONFIG overrides; lcs-recomp's format).
void gt::frontend_init(const std::filesystem::path &executable_directory) {
    const std::string config = (executable_directory / "gt_play.ini").string();
    setenv("PSPRECOMP_CONFIG", config.c_str(), 0);
    const std::string saves = (executable_directory / "savedata").string();  // kept between sessions
    setenv("GT_SAVEDATA_DIR", saves.c_str(), 0);
    setenv("PSPRECOMP_WINDOW_TITLE", "Gran Turismo", 0);  // lcs-recomp's default names LCS (our patch 0016)
    setenv("GT_FRAMESKIP", "1", 0);  // keep the PSP's pace on slow CPUs (host/gt_kernel.cpp, frameskip_enabled)
    lcs::initialize_lcs_render_configuration(executable_directory);
    for (const std::string &warning : lcs::lcs_render_configuration().warnings)  // lcs-recomp keeps them silent
        std::cerr << "[config] " << warning << "\n";
    lcs::display_window_init();
    lcs::host_set_debug_key_handler(&gt::request_ge_trace);  // F8: trace the next frame's GE lists to a file (host/ge_trace.hpp)
    // The screen-side times (VK_KHR_present_wait, when the device has it): the vblank pacer locks to them
    // (host/display_phase.hpp), and GT_FRAME_LOG records them.
    start_draw_log();
    lcs::ge_gpu_backend_set_display_hook([](std::uint64_t present_id) {
        gt::display_phase().on_shown(std::chrono::steady_clock::now());
        if (gt::frame_log() != nullptr) gt::frame_log()->add_display(gt::frame_log_now_us(), present_id);
    });
}

void gt::frontend_attach() {
    std::string error;
    if (!lcs::initialize_ge_gpu_backend(error)) std::cerr << "[ge] GPU backend unavailable: " << error << "\n";
    lcs::display_window_attach_gpu_backend();
    // When the window is not Vulkan's (NativeGE=false, or no such card), SDL draws the rasterized picture of the menus.
    if (lcs::ge_gpu_backend_guest_present_available()) ui::start_menus(std::getenv("GT_UI_FONT_DIR") != nullptr ? std::getenv("GT_UI_FONT_DIR") : GT_UI_FONT_DIR);
}

void gt::frontend_shutdown() { lcs::audio_output_shutdown(); }

namespace {

// The cheat device (host/cheat_device/device.hpp, spec 2026-11-11-cheat-device-design.md) is the host panel (lcs patch 0068) whose
// keys and view are the device's. Its Mods category is the F9 MODS list (host/mod_menu.hpp).
namespace device_ns = gt::cheat_device;
device_ns::Device &device() {
    static device_ns::Device d(device_ns::ModRows{&gt::mods::menu::count, &gt::mods::menu::row, &gt::mods::menu::adjust});
    return d;
}
std::uint64_t device_now() { return gt::pad_script_vblanks(); }
gt::MenuKey menu_key(lcs::HostSettingsKey key) {
    switch (key) {
    case lcs::HostSettingsKey::Up: return gt::MenuKey::Up;
    case lcs::HostSettingsKey::Down: return gt::MenuKey::Down;
    case lcs::HostSettingsKey::Left: return gt::MenuKey::Left;
    case lcs::HostSettingsKey::Right: return gt::MenuKey::Right;
    case lcs::HostSettingsKey::Activate: return gt::MenuKey::Activate;
    default: return gt::MenuKey::Close;
    }
}
bool device_page_key(lcs::HostSettingsKey key) { return device().handle_key(menu_key(key), device_now()); }
void device_page_view(lcs::HostSettingsView &view) {
    gt::ui::fill_view(view, device().view(static_cast<std::size_t>(lcs::kViewRows), device_now()));
}
// The cheat device is the host panel (lcs patch 0068, spec 2026-11-13-cheat-device-panel-design.md): its own overlay, opened by
// the action `device.open` (SELECT+START / F7), drawn apart from F9 / F10. Unlike the settings overlay it leaves the pad alone, so a
// real controller reaches this filter (lcs zeroes the pad while F9 / F10 is open: phase 1's page could not be closed from a pad).
bool device_panel_key(lcs::HostSettingsKey key) { return device_page_key(key); }
const lcs::HostPanel kDevicePanel{&device_page_view, &device_panel_key};
// F9 is the MODS page again: the mods list, their switches and the update / download rows (host/mod_menu.hpp).
void mods_page_row(std::size_t index, char *out, std::size_t capacity) {
    std::snprintf(out, capacity, "%s", gt::mods::menu::row(index).c_str());
}
void mods_page_item(std::size_t index, lcs::HostViewRow &out) { gt::ui::fill_item(out, gt::mods::menu::item(index)); }
const lcs::HostExtraPage kModsPage{"MODS", &gt::mods::menu::count, &mods_page_row, &gt::mods::menu::toggle, &gt::mods::menu::adjust,
                                   nullptr, nullptr, false, &mods_page_item};
#ifdef GT_PANEL_SABOTAGE_USE_OVERLAY  // verification only (mod_cheats_check.sh --sabotage-overlay must FAIL): phase 1's overlay page
const lcs::HostExtraPage kDevicePage{"CHEATS", nullptr, nullptr, nullptr, nullptr, &device_page_key, &device_page_view, true};
#endif

// Open: the panel (or, with neither overlay up, nothing). The pad filter hides the pad from the game while either is open.
bool device_open() { return lcs::host_panel_open(); }
bool any_overlay_open() { return lcs::host_panel_open() || lcs::host_settings_open(); }

void toggle_device() {
#ifdef GT_PANEL_SABOTAGE_USE_OVERLAY
    if (!lcs::host_settings_open()) device().open();
    lcs::host_settings_set_extra_page(&kDevicePage);
    lcs::host_settings_handle(lcs::HostSettingsKey::TogglePage);
    return;
#endif
    if (device_open()) {
        lcs::host_panel_set_open(false);
        return;
    }
    device().open();
    lcs::host_panel_set_open(true);
}

// Actions fired by a hotkey or from the menu run on the next vblank tick (mod API v4, host/mod_services.hpp).
void fire_action(const std::string &id) {
    std::cerr << "[device] action " << id << " at vblank " << device_now() << "\n";
    gt::mods::services::queue_action(id);
}

// The mods' v4 entries, then their actions (a category lists its rows first, its actions after), go into the device; a default hotkey that does not parse, or that another action holds,
// leaves the action without it (logged, never "last one wins").
void declare_mod_actions() {
    namespace services = gt::mods::services;
    const auto &entries = services::entries();
    for (std::size_t i = 0; i < entries.size(); ++i)
        device().add_entry(entries[i].category,
                           device_ns::Entry{entries[i].mod->id + "." + entries[i].id, device_ns::EntryKind::Row, "",
                                            [i] {
                                                char text[device_ns::kWidth + 1];
                                                return services::entry_text(i, text, sizeof text) ? std::string(text) : std::string();
                                            },
                                            [i](int direction) { services::entry_activate(i, direction); },
                                            {}});
    for (const services::ActionDecl &a : services::actions()) {
        std::string error;
        const auto key = device_ns::parse_key(a.key, error);
        if (!key) std::cerr << "[device] " << a.id << ": default key '" << a.key << "' ignored: " << error << "\n";
        error.clear();
        const auto pad = device_ns::parse_pad(a.pad, error);
        if (!pad) std::cerr << "[device] " << a.id << ": default pad '" << a.pad << "' ignored: " << error << "\n";
        error.clear();
        if (!device().add_action(a.id, a.label, a.category, key.value_or(device_ns::KeyBinding{}), pad.value_or(device_ns::PadBinding{}),
                                 false, error) ||
            !error.empty())
            std::cerr << "[device] " << a.id << ": " << error << "\n";
    }
}

// The keyboard hotkeys and the key capture of the Controls page, once per vblank.
void poll_device_keyboard(std::uint64_t vblank) {
    for (const device_ns::KeyBinding &key : device_ns::keys_pressed_since_last_poll()) {
        if (device().capturing()) {
            // Return / Escape drive the menu itself (Return started the capture, Escape cancels it): never captured.
            if (key.key == "Return" || key.key == "Escape" || key.key == "Keypad Enter") continue;
            if (device().capture_key(key, vblank)) continue;
        }
        const std::optional<std::string> id = device().action_for_key(key);
        if (!id) continue;
        if (*id == device_ns::kOpenAction) toggle_device();
        else if (!any_overlay_open()) fire_action(*id);  // the panel's keys are its own (the window hands it the arrows, Enter, Escape)
    }
}

// The pad's way into the page (host/pad_menu.hpp): runs inside the game's pad read, once per vblank for the edges.
lcs::HostSettingsKey overlay_key(gt::MenuKey key) {
    switch (key) {
    case gt::MenuKey::TogglePage: return lcs::HostSettingsKey::TogglePage;
    case gt::MenuKey::Up: return lcs::HostSettingsKey::Up;
    case gt::MenuKey::Down: return lcs::HostSettingsKey::Down;
    case gt::MenuKey::Left: return lcs::HostSettingsKey::Left;
    case gt::MenuKey::Right: return lcs::HostSettingsKey::Right;
    case gt::MenuKey::Activate: return lcs::HostSettingsKey::Activate;
    case gt::MenuKey::Close: return lcs::HostSettingsKey::Close;
    }
    return lcs::HostSettingsKey::Close;
}
const char *key_name(gt::MenuKey key) {
    static const char *const names[] = {"chord", "up", "down", "left", "right", "activate", "close"};
    return names[static_cast<int>(key)];
}

// GT_PAD_MENU_CHORD (default SELECT+START, names as GT_PAD uses them) changes the chord; a bad value is reported and ignored.
gt::PadMenuConfig pad_menu_config() {
    gt::PadMenuConfig config;
    if (const char *text = std::getenv("GT_PAD_MENU_CHORD"); text != nullptr && *text != '\0') {
        std::string error;
        if (const std::uint32_t mask = gt::parse_pad_chord(text, error); mask != 0) config.chord = mask;
        else std::cerr << "[mods] GT_PAD_MENU_CHORD ignored: " << error << "\n";
    }
    // GT_PAD_MENU_HOLD_BACK=<vblanks> (default 8; 0 = off) is for the identity checks: a run with the pad menu installed must be compared with a run without it,
    // and the hold-back delays a lone Select/Start by design (docs/MODS.md); everything else in those runs is the mod's own effect.
    if (const char *text = std::getenv("GT_PAD_MENU_HOLD_BACK"); text != nullptr && *text != '\0') config.hold_back = static_cast<unsigned>(std::strtoul(text, nullptr, 10));
#ifdef GT_PAD_MENU_SABOTAGE_IGNORE_CHORD  // verification only (tools/mod_cheats_check.sh --sabotage-chord must FAIL)
    config.ignore_chord = true;
#endif
#ifdef GT_PAD_MENU_SABOTAGE_NO_REPLAY  // verification only (tools/mod_reset_check.sh --tap --sabotage-notap with an API-4 mod must FAIL)
    config.no_replay = true;
#endif
    return config;
}

// GT_PAD_LOG=1: one line per press and release of Select, the camera button that reset-to-track's hold binding shares ("PADSEL down
// step=<vblank>", "PADSEL up step=<vblank> tap=<0|1>": tap = the game saw the press at all, late or not). tools/mod_reset_check.py reads
// them: a held Select that fired the reset must be hidden (tap=0), a short press must reach the game (tap=1).
void log_select_press(const gt::PadMenuFilter &filter, std::uint32_t raw, std::uint64_t vblank) {
    static const bool log = std::getenv("GT_PAD_LOG") != nullptr;
    static bool down = false, seen = false;
    if (!log) return;
    const bool now = (raw & gt::kPadSelect) != 0;
    if (now && !down) {
        seen = false;
        std::cerr << "[padmenu] PADSEL down step=" << vblank << "\n";
    }
    seen = seen || (filter.visible(raw, any_overlay_open()) & gt::kPadSelect) != 0;  // the release poll carries the late tap
    if (!now && down) std::cerr << "[padmenu] PADSEL up step=" << vblank << " tap=" << (seen ? 1 : 0) << "\n";
    down = now;
}

// Plain statics: guest threads are scheduled cooperatively on one OS thread, so the pad reads never overlap.
void pad_menu_filter(std::uint64_t vblank, std::uint32_t &buttons, std::uint8_t &analog_x, std::uint8_t &analog_y) {
    static gt::PadMenuFilter filter(pad_menu_config());
    static std::uint64_t polled = ~std::uint64_t{0};
    if (vblank != polled) {  // the pad is read by several threads per vblank: the edges count once
        polled = vblank;
        if (std::getenv("GT_PAD_MENU_CHORD") == nullptr) filter.set_chord(device().pad_binding(device_ns::kOpenAction).buttons);
        static std::vector<gt::PadHotkeyMask> hotkeys;  // the other bindings' buttons are held back like the chord's
        // Only in a race: in the menus the hotkeys' buttons go to the game as they are (Up/Down bound to cheats made the menus slow, user 2026-11-16).
        const bool racing = gt::mods::services::racing();
        if (std::vector<gt::PadHotkeyMask> now = racing ? device().pad_hotkeys() : std::vector<gt::PadHotkeyMask>{}; now != hotkeys) {
            hotkeys = now;
            filter.set_hotkeys(std::move(now));
        }
        const bool was_open = any_overlay_open();
        const gt::PadMenuKeys keys = filter.poll(buttons, was_open);
        if (device().capturing()) {
            device().poll_pad(buttons, vblank);  // the Controls page captures a combination: the buttons are not menu keys
        } else {
            for (std::size_t i = 0; i < keys.count; ++i) {
                std::cerr << "[padmenu] " << key_name(keys.keys[i]) << " at vblank " << vblank << "\n";
                if (keys.keys[i] == gt::MenuKey::TogglePage) toggle_device();
                else if (lcs::host_panel_open()) lcs::host_panel_handle(overlay_key(keys.keys[i]));
                else lcs::host_settings_handle(overlay_key(keys.keys[i]));
            }
        }
        poll_device_keyboard(vblank);
        if (!any_overlay_open())
            for (const std::string &id : racing ? device().poll_pad_hotkeys(buttons) : std::vector<std::string>{})
                if (id != device_ns::kOpenAction) fire_action(id);  // the chord above opens the device
        if (const bool open = any_overlay_open(); open != was_open)
            std::cerr << "[padmenu] menu " << (open ? "opened" : "closed") << " at vblank " << vblank
                      << (open ? (lcs::host_panel_open() ? " panel" : " overlay") : "") << "\n";
        device().set_pad_sample(racing && !any_overlay_open() ? buttons : 0u);  // v6 action_held
        log_select_press(filter, buttons, vblank);
    }
    const bool open = any_overlay_open();
#ifdef GT_PAD_MENU_SABOTAGE_NO_HIDE  // verification only (tools/mod_cheats_check.sh --sabotage-hide must FAIL): the game keeps seeing the pad
    return;
#endif
    buttons = filter.visible(buttons, open);
    if (open) analog_x = analog_y = 128u;  // centred stick: the game sees nothing
}

// What is open, as the menus' drawing gets it (host/ui/screen.hpp): each page with all its rows.
gt::ui::Screen open_screen() {
    using gt::ui::Screen;
    Screen screen;
    if (lcs::host_settings_open()) {
        const lcs::HostSettingsView view = lcs::host_settings_view();
        if (view.tab == 1) {
            screen.page = Screen::Page::Mods, screen.title = "Mods", screen.binding = "F9";
            screen.count = static_cast<int>(gt::mods::menu::count()), screen.selected = lcs::host_settings_extra_selected();
            for (int i = 0; i < screen.count; ++i) screen.rows.push_back(gt::mods::menu::item(static_cast<std::size_t>(i)));
        } else {
            screen.page = Screen::Page::Settings, screen.title = "Settings", screen.binding = "F10";
            screen.count = view.row_count, screen.selected = view.selected;
            for (int i = 0; i < view.row_count; ++i) screen.rows.push_back(gt::ui::from_text(view.rows[i], true));
            if (view.resolution_pending) screen.message = "The new resolution comes with the next start";
        }
        screen.position = screen.selected + 1;
    } else if (lcs::host_panel_open()) {
        device_ns::View view = device().view(1000u, device_now());
        screen.page = Screen::Page::Device, screen.title = "Cheats", screen.crumb = view.crumb, screen.binding = view.binding;
        screen.rows = std::move(view.items), screen.selected = view.selected, screen.position = view.position, screen.count = view.count;
        screen.capturing = view.capturing, screen.message_is_error = view.message_is_error;
        // A save that failed already says what it is.
        screen.message = (view.message_is_error && view.message.rfind("NOT SAVED", 0) != 0 ? "Refused: " : "") + view.message;
    }
    return screen;
}

void menu_press(gt::MenuKey key) {
    if (lcs::host_settings_open()) lcs::host_settings_handle(overlay_key(key));
    else if (lcs::host_panel_open()) lcs::host_panel_handle(overlay_key(key));
}

void mods_vblank_tick(psprecomp::Runtime &runtime, psprecomp::AllegrexContext &ctx, std::uint64_t vblank) {
    gt::mods::services::run_vblank_tick(runtime, ctx, vblank);
}
bool overlay_open() { return any_overlay_open(); }
} // namespace

void gt::frontend_menus_tick() {
    if (lcs::host_present_painter() == nullptr) return;
    for (const ui::Act &act : ui::menus().take()) {
        const ui::Screen screen = open_screen();  // after each one: it may have opened another page
        if (screen.page == ui::Screen::Page::None || device().capturing()) break;
        for (const MenuKey step : ui::steps_to(screen.selected, act.row, static_cast<int>(screen.rows.size()))) menu_press(step);
        // The settings have no Enter: a click takes the next value.
        menu_press(screen.page == ui::Screen::Page::Settings && act.key == MenuKey::Activate ? MenuKey::Right : act.key);
    }
    if (any_overlay_open() || ui::menus().open()) ui::menus().show(open_screen());
}

void gt::frontend_load_mods(psprecomp::Runtime &runtime, const char *argv0, bool allowed) {
    if (!allowed) {
        std::cerr << "[mods] not loaded: --decomp diff and synthetic cases run the unmodded game\n";
        return;
    }
    const auto report = gt::mods::load_mods(runtime, gt::mods::mods_dir(argv0));
    gt::mods::menu::set_entries(report.entries);
    {
        declare_mod_actions();
        const std::filesystem::path bindings = gt::mods::mods_dir(argv0).parent_path() / "bindings.toml";
        for (const std::string &warning : device().use_bindings_file(bindings)) std::cerr << "[device] " << warning << "\n";
        device().set_fire(&fire_action);
        device().set_log([](const std::string &line) { std::cerr << "[device] " << line << " at vblank " << device_now() << "\n"; });
        lcs::host_settings_set_extra_page(&kModsPage);
        if (gt::mods::services::any_registered()) lcs::host_panel_set(&kDevicePanel);  // the pad filter (below) is its way in
    }
#ifdef GT_MOD_DOWNLOADER
    // GET MODS rows on the same page (host/mod_store.hpp). GT_MODS_GET_TEST=<id> (verification only): a detached thread
    // checks the index and installs that mod as Enter would, logging `[mods] get <id>: <row>`.
    gt::mods::store::configure(gt::mods::mods_dir(argv0));
    if (const char *id = std::getenv("GT_MODS_GET_TEST"); id != nullptr && *id != '\0') {
        std::thread([wanted = std::string(id)] {
            namespace store = gt::mods::store;
            store::activate(0);
            store::wait_idle();
            std::cerr << "[mods] get index: " << store::row(0, 60) << "\n";
            const std::size_t row = store::row_of(wanted);
            if (row != 0) {
                store::activate(row);
                store::wait_idle();
            }
            std::cerr << "[mods] get " << wanted << ": " << (row != 0 ? store::row(row, 200) : "not in the index") << "\n";
        }).detach();
    }
#endif
    gt::mods::services::set_menu_open_query(&overlay_open);
    gt::mods::services::set_draw_sink(&draw_sink);
    gt::mods::services::set_grade_sink(&grade_sink);
    gt::set_frame_composer(&frame_composer);
    gt::mods::services::set_action_held_query([](const std::string &id) {
        return device().pad_held(id) || (!any_overlay_open() && device_ns::key_held(device().key_binding(id)));
    });
    // Only when a loaded mod registered menu rows or a tick (API v2; a switched-off one counts: the pad chord is how it is switched on):
    // with no such mod (none installed, GT_NO_MODS, only API-1 mods) the pad and the vblank are the game's, untouched.
    if (gt::mods::services::any_registered()) {
        gt::set_pad_filter(&pad_menu_filter);
        gt::set_vblank_tick(&mods_vblank_tick);
    }
    gt::mods::menu::start_test_toggle_from_env(&gt::pad_script_vblanks);
    if (report.loaded.empty() && report.skipped.empty()) return;  // no mods directory, or nothing in it: say nothing
    std::cerr << "[mods] loaded:";
    for (const auto &id : report.loaded) std::cerr << ' ' << id;
    std::cerr << " skipped:";
    for (const auto &why : report.skipped) std::cerr << " [" << why << ']';
    std::cerr << "\n";
}
