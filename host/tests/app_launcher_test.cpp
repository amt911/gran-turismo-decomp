// The home screen's model (host/app/launcher.hpp), without window, disc or mods.
#include "app/launcher.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>

using gt::MenuKey;
using gt::app::Launcher;
using gt::app::Page;

namespace {

int failures = 0;
void check(bool good, const char *what, int line) {
    if (!good) ++failures, std::cerr << "line " << line << ": " << what << "\n";
}
#define CHECK(x) check((x), #x, __LINE__)

struct World {
    std::filesystem::path last;
    std::string settings = "; mine\n[Display]\nVSync=true\n", bad;
    std::atomic<bool> hold{false};
    std::atomic<int> checks{0};
    std::vector<gt::ui::Row> mods;
    std::vector<std::pair<std::size_t, int>> changed;
    bool cannot_write = false;

    gt::app::Tools tools() {
        return {[this] { return last; },
                [this](const std::filesystem::path &, const gt::app::Tools::Progress &progress) {
                    ++checks;
                    progress(1, 4);
                    while (hold) progress(2, 4), std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    if (!bad.empty()) throw std::runtime_error(bad);
                    progress(4, 4);
                },
                [this] { return mods; },
                [this](std::size_t row, int direction) { return changed.emplace_back(row, direction), true; },
                [this] { return settings; },
                [this](const std::string &text) {
                    if (cannot_write) throw std::runtime_error("cannot write");
                    settings = text;
                }};
    }
};

bool wait_for(Launcher &app, Page page) {
    for (int i = 0; i < 2000; ++i) {
        app.tick();
        if (app.view().page == page) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return false;
}

int row_of(const Launcher &app, const std::string &label) {
    const auto view = app.view();
    for (std::size_t i = 0; i < view.rows.size(); ++i)
        if (view.rows[i].label == label) return static_cast<int>(i);
    return -1;
}

void the_first_start() {
    World world;
    Launcher app(world.tools());
    CHECK(app.view().page == Page::AskDisc && app.view().message.empty());
    CHECK(row_of(app, "Play") == -1);
    app.press(MenuKey::Activate);
    CHECK(app.take_browse());
    CHECK(!app.take_browse());
    world.hold = true;
    app.choose("/discs/gt.iso");
    CHECK(app.view().page == Page::Checking);
    for (int i = 0; i < 2000 && app.view().progress < 0.5f; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(app.view().progress == 0.5f);
    CHECK(!app.take_start());
    world.hold = false;
    CHECK(wait_for(app, Page::Home));
    CHECK(app.view().selected == row_of(app, "Play"));
    app.press(MenuKey::Activate);
    const auto start = app.take_start();
    CHECK(start && *start == "/discs/gt.iso");
    CHECK(!app.take_start());
}

void a_wrong_disc() {
    World world;
    world.bad = "other.iso is not the game";
    Launcher app(world.tools());
    app.choose("/discs/other.iso");
    CHECK(wait_for(app, Page::AskDisc));
    CHECK(app.view().message == world.bad && app.view().message_is_error);
    CHECK(row_of(app, "Play") == -1);
    world.bad.clear();
    app.choose("/discs/gt.iso");
    CHECK(wait_for(app, Page::Home));
    CHECK(app.view().message.empty());
    // Another one that is wrong, with a good one behind: that one is still there.
    world.bad = "no";
    app.choose("/discs/other.iso");
    CHECK(wait_for(app, Page::Home));
    CHECK(app.view().message == "no");
    app.press(row_of(app, "Play"), MenuKey::Activate);
    CHECK(app.take_start().value_or("") == "/discs/gt.iso");
}

void the_disc_of_the_last_time() {
    World world;
    world.last = "/discs/gt.iso";
    Launcher app(world.tools());
    CHECK(wait_for(app, Page::Home));
    CHECK(world.checks == 1);
    World gone;
    gone.last = "/discs/gone.iso";
    gone.bad = "/discs/gone.iso: cannot be read";
    Launcher other(gone.tools());
    CHECK(wait_for(other, Page::AskDisc));
    CHECK(other.view().message.find("gone.iso") != std::string::npos);
}

void stopping_the_check() {
    World world;
    world.hold = true;
    const auto took = [](const auto &what) {
        const auto before = std::chrono::steady_clock::now();
        what();
        return std::chrono::steady_clock::now() - before;
    };
    {
        Launcher app(world.tools());
        app.choose("/discs/gt.iso");
        CHECK(took([&] { app.press(MenuKey::Close); }) < std::chrono::milliseconds(100));
        CHECK(app.view().page == Page::AskDisc && app.view().message.empty());
        app.choose("/discs/gt.iso");
        app.choose("/discs/again.iso");  // dropped while the other is checked
        CHECK(app.view().page == Page::Checking);
    }  // and the window is closed
    auto app = std::make_unique<Launcher>(world.tools());
    app->choose("/discs/gt.iso");
    CHECK(took([&] { app.reset(); }) < std::chrono::milliseconds(100));
}

void moving() {
    World world;
    world.last = "/discs/gt.iso";
    world.mods.resize(3);
    Launcher app(world.tools());
    CHECK(wait_for(app, Page::Home));
    const int rows = static_cast<int>(app.view().rows.size());
    app.press(MenuKey::Up);
    CHECK(app.view().selected == rows - 1);
    app.press(MenuKey::Down);
    CHECK(app.view().selected == 0);
    app.press(99, MenuKey::Activate);  // a click of a picture that is no longer there
    CHECK(app.view().page == Page::Home && !app.take_start());
    // (the version is in About: app_tools_test)
    for (const auto &[label, page] : {std::pair{"Mods", Page::Mods}, {"Settings", Page::Settings}, {"About", Page::About}}) {
        app.press(row_of(app, label), MenuKey::Activate);
        CHECK(app.view().page == page);
        app.press(MenuKey::Close);
        CHECK(app.view().page == Page::Home && app.view().rows.at(static_cast<std::size_t>(app.view().selected)).label == label);
    }
    app.press(MenuKey::Close);  // Back at home does not close the program by accident
    CHECK(!app.quit() && app.view().page == Page::Home);
    app.press(row_of(app, "Mods"), MenuKey::Activate);
    app.press(2, MenuKey::Right);
    CHECK(world.changed.size() == 1 && world.changed[0] == std::pair(std::size_t{2}, 1));
    world.mods.resize(1);
    CHECK(app.view().selected == 0);
    world.mods.clear();
    CHECK(app.view().selected == 0 && !app.view().text.empty());
    app.press(MenuKey::Activate), app.press(MenuKey::Down);
    CHECK(world.changed.size() == 1);
    app.press(MenuKey::Close);
    app.press(row_of(app, "Quit"), MenuKey::Activate);
    CHECK(app.quit());
}

void the_settings() {
    World world;
    world.last = "/discs/gt.iso";
    Launcher app(world.tools());
    CHECK(wait_for(app, Page::Home));
    app.press(row_of(app, "Settings"), MenuKey::Activate);
    const int vsync = row_of(app, "Vertical sync"), volume = row_of(app, "Volume");
    CHECK(app.view().rows.at(static_cast<std::size_t>(vsync)).on);
    app.press(vsync, MenuKey::Activate);
    CHECK(!app.view().rows.at(static_cast<std::size_t>(vsync)).on);
    CHECK(world.settings == "; mine\n[Display]\nVSync=false\n");
    CHECK(app.view().rows.at(static_cast<std::size_t>(volume)).percent == 100);
    app.press(volume, MenuKey::Left);
    CHECK(app.view().rows.at(static_cast<std::size_t>(volume)).percent == 90);
    app.press(volume, MenuKey::Right), app.press(volume, MenuKey::Right);  // no more than all of it
    CHECK(app.view().rows.at(static_cast<std::size_t>(volume)).percent == 100);
    world.cannot_write = true;
    app.press(vsync, MenuKey::Activate);
    CHECK(app.view().message == "cannot write" && app.view().message_is_error);
    CHECK(!app.view().rows.at(static_cast<std::size_t>(vsync)).on);  // as the file has it
}

void the_end_of_the_game() {
    World world;
    world.last = "/discs/gt.iso";
    Launcher app(world.tools());
    CHECK(wait_for(app, Page::Home));
    app.ended(0);
    CHECK(app.view().message.empty());
    app.ended(134);
    CHECK(app.view().message_is_error && app.view().message.find("134") != std::string::npos);
    app.press(MenuKey::Down);
    CHECK(app.view().message.empty());
}

}  // namespace

int main() {
    the_first_start();
    a_wrong_disc();
    the_disc_of_the_last_time();
    stopping_the_check();
    moving();
    the_settings();
    the_end_of_the_game();
    std::cout << (failures == 0 ? "app_launcher tests passed\n" : "app_launcher tests FAILED\n");
    return failures == 0 ? 0 : 1;
}
