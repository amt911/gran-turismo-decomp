// Turismo PC: the window of the home screen. `turismo-pc [FILE.iso]`: with a file, as if it had been chosen.
#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>
#include <nfd.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#include <stb_image.h>
#pragma GCC diagnostic pop

#include <atomic>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>

#include "app/process.hpp"
#include "app/tools.hpp"
#include "first_start.hpp"
#include "iso_disc.hpp"
#include "ui/home.hpp"
#include "ui/theme.hpp"
#ifdef GT_MOD_DOWNLOADER
#include "mod_store.hpp"
#endif

namespace {

namespace fs = std::filesystem;
using gt::MenuKey;

// The desktop's own dialog, in a thread: the window goes on meanwhile.
class FileDialog {
public:
    ~FileDialog() {
        if (thread_.joinable()) thread_.detach();  // still open: `state_` is the thread's too
    }
    void open() {
        if (state_ != nullptr) return;
        state_ = std::make_shared<State>();
        thread_ = std::thread([state = state_] {
            if (NFD_Init() != NFD_OKAY) {
                state->error = "This desktop has no dialog to choose a file: drop the ISO on this window.";
            } else {
                nfdu8char_t *path = nullptr;
                const nfdu8filteritem_t filter[] = {{"Disc image", "iso"}};
                const nfdresult_t result = NFD_OpenDialogU8(&path, filter, 1, nullptr);
                if (result == NFD_OKAY) state->path = path, NFD_FreePathU8(path);
                else if (result == NFD_ERROR) state->error = "The dialog to choose a file did not open: drop the ISO on this window.";
                NFD_Quit();
            }
            state->done = true;
        });
    }
    void tick(gt::app::Launcher &app) {
        if (state_ == nullptr || !state_->done) return;
        thread_.join();
        const auto state = std::move(state_);
        if (!state->error.empty()) app.tell(state->error);
        else if (!state->path.empty()) app.choose(state->path);
    }

private:
    struct State {
        std::atomic<bool> done{false};
        std::string path, error;
    };
    std::shared_ptr<State> state_;
    std::thread thread_;
};

// The picture that the disc itself brings for the console's menu.
struct Art {
    fs::path disc;
    SDL_Texture *texture = nullptr;
    ImVec2 size{};

    void of(SDL_Renderer *renderer, const fs::path &wanted) {
        if (wanted == disc) return;
        clear();
        disc = wanted;
        if (wanted.empty()) return;
        try {
            const gt::IsoDisc iso(wanted);
            const auto *entry = iso.find("PSP_GAME/PIC1.PNG");
            if (entry == nullptr || entry->bytes > (16u << 20u)) return;
            std::vector<unsigned char> file(entry->bytes);
            std::ifstream image(wanted, std::ios::binary);
            image.seekg(static_cast<std::streamoff>(entry->start));
            if (!image.read(reinterpret_cast<char *>(file.data()), static_cast<std::streamsize>(file.size()))) return;
            int width = 0, height = 0, parts = 0;
            const std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(stbi_load_from_memory(file.data(), static_cast<int>(file.size()), &width, &height, &parts, 4), stbi_image_free);
            if (pixels == nullptr) return;
            texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, width, height);
            if (texture == nullptr) return;
            SDL_SetTextureScaleMode(texture, SDL_ScaleModeLinear);
            SDL_UpdateTexture(texture, nullptr, pixels.get(), width * 4);
            size = {static_cast<float>(width), static_cast<float>(height)};
        } catch (const std::exception &error) {
            std::cerr << "[app] no picture of the disc: " << error.what() << "\n";
        }
    }
    void clear() {
        if (texture != nullptr) SDL_DestroyTexture(texture);
        texture = nullptr, size = {}, disc.clear();
    }
};

// The pad's buttons and its left stick, as keys of the menu; one that is held goes on.
class Pad {
public:
    ~Pad() {
        if (pad_ != nullptr) SDL_GameControllerClose(pad_);
    }
    void look() {
        if (pad_ != nullptr && SDL_GameControllerGetAttached(pad_) == SDL_FALSE) SDL_GameControllerClose(pad_), pad_ = nullptr;
        for (int i = 0; pad_ == nullptr && i < SDL_NumJoysticks(); ++i)
            if (SDL_IsGameController(i) == SDL_TRUE) pad_ = SDL_GameControllerOpen(i);
    }
    [[nodiscard]] bool there() const { return pad_ != nullptr; }
    // True if it did something.
    bool tick(gt::app::Launcher &app) {
        if (pad_ == nullptr) return false;
        bool pressed = false;
        const auto button = [&](SDL_GameControllerButton which) { return SDL_GameControllerGetButton(pad_, which) != 0; };
        const int x = SDL_GameControllerGetAxis(pad_, SDL_CONTROLLER_AXIS_LEFTX), y = SDL_GameControllerGetAxis(pad_, SDL_CONTROLLER_AXIS_LEFTY);
        constexpr int kFar = 18000;
        const std::pair<bool, MenuKey> keys[] = {{button(SDL_CONTROLLER_BUTTON_DPAD_UP) || y < -kFar, MenuKey::Up},       {button(SDL_CONTROLLER_BUTTON_DPAD_DOWN) || y > kFar, MenuKey::Down},
                                                 {button(SDL_CONTROLLER_BUTTON_DPAD_LEFT) || x < -kFar, MenuKey::Left},   {button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || x > kFar, MenuKey::Right},
                                                 {button(SDL_CONTROLLER_BUTTON_A), MenuKey::Activate},                    {button(SDL_CONTROLLER_BUTTON_B), MenuKey::Close}};
        const Uint64 now = SDL_GetTicks64();
        for (std::size_t i = 0; i < std::size(keys); ++i) {
            const bool repeats = i < 4;
            if (!keys[i].first) next_[i] = 0;
            else if (next_[i] == 0) app.press(keys[i].second), next_[i] = now + 400u, pressed = true;
            else if (repeats && now >= next_[i]) app.press(keys[i].second), next_[i] = now + 90u, pressed = true;
        }
        return pressed;
    }
    // What is held when the game ends was for the game.
    void forget() {
        for (Uint64 &next : next_) next = ~Uint64{0};
    }

private:
    SDL_GameController *pad_ = nullptr;
    Uint64 next_[6]{};
};

std::optional<MenuKey> key_of(SDL_Keycode key) {
    switch (key) {
    case SDLK_UP: return MenuKey::Up;
    case SDLK_DOWN: return MenuKey::Down;
    case SDLK_LEFT: return MenuKey::Left;
    case SDLK_RIGHT: return MenuKey::Right;
    case SDLK_RETURN:
    case SDLK_KP_ENTER:
    case SDLK_SPACE: return MenuKey::Activate;
    case SDLK_ESCAPE:
    case SDLK_BACKSPACE: return MenuKey::Close;
    default: return std::nullopt;
    }
}

[[noreturn]] void no_window(const char *what) { throw std::runtime_error(std::string(what) + ": " + SDL_GetError()); }

int run(int argc, char **argv) {
    std::error_code error;
    fs::path self = fs::read_symlink("/proc/self/exe", error);
    if (error) self = fs::absolute(argv[0]);
    const gt::app::Places places{self.parent_path(), gt::first_start::data_folder()};
    fs::create_directories(places.mods());
    const auto turn = gt::app::only_one(places.data);
    if (turn == nullptr) throw std::runtime_error("Turismo PC is already open.");
    gt::app::Tools tools = gt::app::tools_for(places);
    tools.version = GT_APP_VERSION;
#ifdef GT_MOD_DOWNLOADER
    gt::mods::store::configure(places.mods());
    {  // under the mods that are installed, the ones that can be
        const auto installed = tools.mods;
        const auto change = tools.change_mod;
        tools.mods = [installed] {
            auto rows = installed();
            for (std::size_t i = 0; i < gt::mods::store::count(); ++i) rows.push_back(gt::ui::from_text(gt::mods::store::row(i, 80), false));
            return rows;
        };
        tools.change_mod = [installed, change](std::size_t row, int direction) {
            const std::size_t mine = installed().size();
            return row < mine ? change(row, direction) : direction == 0 && gt::mods::store::activate(row - mine);
        };
    }
#endif
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) no_window("No window can be opened");
    SDL_Window *window = SDL_CreateWindow("Turismo PC", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (window == nullptr) no_window("No window can be opened");
    SDL_SetWindowMinimumSize(window, 480, 272);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (renderer == nullptr) no_window("Nothing can be drawn");
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    const fs::path fonts = fs::is_directory(places.program / "fonts", error) ? places.program / "fonts" : fs::path(GT_UI_FONT_DIR);
    if (!gt::ui::load_fonts(fonts)) std::cerr << "[app] no Barlow in " << fonts.string() << ": the library's font is used\n";
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    {
        gt::app::Launcher app(std::move(tools));
        gt::app::Process game;
        FileDialog dialog;
        Art art;
        Pad pad;
        gt::ui::Exchange clicks;
        if (argc > 1) app.choose(fs::absolute(argv[1]));
        bool closed = false;
        Uint64 awake = 0, drawn = 0;  // until `awake` every picture is drawn; later, two in a second are enough
        while (!closed && !app.quit()) {
            const Uint64 now = SDL_GetTicks64();
            if (now >= awake || game.running()) SDL_WaitEventTimeout(nullptr, pad.there() && !game.running() ? 16 : 100);
            bool dropped = false;
            SDL_Event event;
            while (SDL_PollEvent(&event) == 1) {
                awake = SDL_GetTicks64() + 300u;
                if (event.type == SDL_QUIT) closed = true;
                if (event.type == SDL_DROPFILE) {  // of several, the first one
                    if (!dropped && !game.running()) app.choose(event.drop.file);
                    dropped = true;
                    SDL_free(event.drop.file);
                }
                if (game.running()) continue;
                ImGui_ImplSDL2_ProcessEvent(&event);
                if (event.type == SDL_KEYDOWN)
                    if (const auto key = key_of(event.key.keysym.sym)) app.press(*key);
            }
            if (game.running()) {
                const auto ended = game.ended();
                if (!ended) continue;
                app.ended(*ended);
                pad.forget();
                SDL_ShowWindow(window), SDL_RaiseWindow(window);
                awake = SDL_GetTicks64() + 300u;
            }
            pad.look();
            if (pad.tick(app)) awake = SDL_GetTicks64() + 300u;
            dialog.tick(app);
            app.tick();
            if (app.take_browse()) dialog.open();
            if (const auto disc = app.take_start()) {
                try {
                    game.start(places.program / "gt_play", {"--game", disc->string()}, places.variables());
                    SDL_HideWindow(window);
                    continue;
                } catch (const std::runtime_error &failed) {
                    app.tell(failed.what());
                }
            }
            art.of(renderer, app.disc());
            if (const Uint64 time = SDL_GetTicks64(); time >= awake && time < drawn + 500u) continue;
            drawn = SDL_GetTicks64();

            ImGui_ImplSDLRenderer2_NewFrame();
            ImGui_ImplSDL2_NewFrame();
            ImGui::NewFrame();
            const gt::app::View view = app.view();
            if (view.page == gt::app::Page::Checking) awake = SDL_GetTicks64() + 300u;
            gt::ui::paint_home(view, clicks, ImGui::GetIO().DisplaySize, reinterpret_cast<ImTextureID>(art.texture), art.size);
            ImGui::Render();
            for (const gt::ui::Act &act : clicks.take()) app.press(act.row, act.key);
            SDL_RenderSetScale(renderer, ImGui::GetIO().DisplayFramebufferScale.x, ImGui::GetIO().DisplayFramebufferScale.y);
            SDL_RenderClear(renderer);
            ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
            SDL_RenderPresent(renderer);
        }
        art.clear();
    }
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

}  // namespace

int main(int argc, char **argv) {
    try {
        return run(argc, argv);
    } catch (const std::exception &error) {
        std::cerr << "turismo-pc: " << error.what() << "\n";
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Turismo PC", error.what(), nullptr);
        return 1;
    }
}
