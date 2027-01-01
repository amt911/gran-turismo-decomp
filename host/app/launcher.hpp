// The home screen of Turismo PC without its window: which page is open, what can be chosen in it and what each thing does. The disc, the
// mods and the settings' file are given to it as functions, so that its tests need none of them. One thread uses it; the check of the
// disc, which reads a gigabyte, has another one of its own.
#pragma once

#include "app/settings.hpp"
#include "pad_menu.hpp"
#include "ui_row.hpp"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace gt::app {

enum class Page { AskDisc, Checking, Home, Mods, Settings, About };

struct View {
    Page page = Page::AskDisc;
    std::string title, text;  // `text`: what this page says to the player, above its rows
    std::string message;      // what just happened
    bool message_is_error = false;
    float progress = 0.0f;    // of the check, 0 to 1
    int selected = 0;
    std::vector<ui::Row> rows;
};

struct Tools {
    using Progress = std::function<void(std::uint64_t done, std::uint64_t all)>;
    std::function<std::filesystem::path()> last_disc;  // of the last good start; empty if there was none
    std::function<void(const std::filesystem::path &disc, const Progress &)> check;  // throws a std::runtime_error with a text for the player
    std::function<std::vector<ui::Row>()> mods;
    std::function<bool(std::size_t row, int direction)> change_mod;  // -1 Left, 0 Enter, 1 Right
    std::function<std::string()> read_settings;
    std::function<void(const std::string &)> write_settings;
    std::string version{};  // of this program, for the player; empty if it has none
};

class Launcher {
public:
    explicit Launcher(Tools tools);
    ~Launcher();
    Launcher(const Launcher &) = delete;
    Launcher &operator=(const Launcher &) = delete;

    [[nodiscard]] View view() const;
    void press(MenuKey key);
    void press(int row, MenuKey key);  // with the cursor on that row first: the mouse
    void choose(const std::filesystem::path &disc);  // from the file dialog, or dropped on the window
    void tick();                       // once per picture: has the check ended?

    // What the window does for it. Each one is given once.
    [[nodiscard]] bool take_browse();  // open the dialog that asks for a file
    [[nodiscard]] std::optional<std::filesystem::path> take_start();  // play this disc
    [[nodiscard]] bool quit() const noexcept { return quit_; }
    void ended(int code);              // the game: 0 is a good end
    void tell(std::string text) { say(std::move(text), true); }  // the window could not do something
    [[nodiscard]] const std::filesystem::path &disc() const noexcept { return good_; }  // that can be played; empty if there is none

private:
    enum class Does { Browse, Stop, Play, Mods, Settings, About, Home, Quit };
    struct Choice {
        Does does;
        const char *label;
    };
    [[nodiscard]] const std::vector<Choice> &choices() const;
    [[nodiscard]] std::vector<ui::Row> rows() const;
    void open(Page page);
    void back();
    void act(Does does);
    void change_setting(int direction);
    void say(std::string text, bool error);
    void stop_check();

    Tools tools_;
    Page page_ = Page::AskDisc;
    int selected_ = 0;
    std::filesystem::path disc_;  // checked, or being checked
    std::string message_;
    bool message_is_error_ = false, browse_ = false, start_ = false, quit_ = false;
    std::filesystem::path good_;  // the last one that passed the check
    SettingsFile settings_;

    std::thread worker_;
    std::atomic<bool> stop_{false}, finished_{false};
    std::atomic<float> progress_{0.0f};
    std::string failure_;  // of the worker, until `finished_`
};

}  // namespace gt::app
