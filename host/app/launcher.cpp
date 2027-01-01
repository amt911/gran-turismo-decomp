#include "app/launcher.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace gt::app {

namespace {
struct Stopped {};  // thrown from the check's own progress: it ends where it is
}  // namespace

Launcher::Launcher(Tools tools) : tools_(std::move(tools)) {
    try {
        settings_ = SettingsFile(tools_.read_settings());
        if (const auto last = tools_.last_disc(); !last.empty()) choose(last);
    } catch (const std::exception &error) {
        say(error.what(), true);
    }
}

Launcher::~Launcher() { stop_check(); }

void Launcher::stop_check() {
    stop_ = true;
    if (worker_.joinable()) worker_.join();
}

void Launcher::choose(const std::filesystem::path &disc) {
    stop_check();
    stop_ = false, finished_ = false, progress_ = 0.0f;
    failure_.clear();
    disc_ = disc;
    open(Page::Checking);
    worker_ = std::thread([this, disc] {
        try {
            tools_.check(disc, [this](std::uint64_t done, std::uint64_t all) {
                if (stop_) throw Stopped{};
                progress_ = all == 0 ? 0.0f : static_cast<float>(static_cast<double>(done) / static_cast<double>(all));
            });
        } catch (const Stopped &) {
        } catch (const std::exception &error) {
            failure_ = error.what();
        }
        finished_ = true;
    });
}

void Launcher::tick() {
    if (page_ != Page::Checking || !finished_) return;
    worker_.join();
    if (failure_.empty()) good_ = disc_;
    open(good_.empty() ? Page::AskDisc : Page::Home);
    if (!failure_.empty()) say(failure_, true);
}

void Launcher::open(Page page) {
    page_ = page, selected_ = 0;
    say({}, false);
}

void Launcher::say(std::string text, bool error) { message_ = std::move(text), message_is_error_ = error; }

const std::vector<Launcher::Choice> &Launcher::choices() const {
    static const std::vector<Choice> ask{{Does::Browse, "Choose the ISO file"}, {Does::About, "About"}, {Does::Quit, "Quit"}}, checking{{Does::Stop, "Stop"}},
        home{{Does::Play, "Play"}, {Does::Mods, "Mods"}, {Does::Settings, "Settings"}, {Does::Browse, "Change the ISO file"}, {Does::About, "About"}, {Does::Quit, "Quit"}},
        about{{Does::Home, "Back"}}, none;
    switch (page_) {
    case Page::AskDisc: return ask;
    case Page::Checking: return checking;
    case Page::Home: return home;
    case Page::About: return about;
    case Page::Mods:
    case Page::Settings: break;
    }
    return none;
}

std::vector<ui::Row> Launcher::rows() const {
    if (page_ == Page::Mods) return tools_.mods();
    std::vector<ui::Row> rows;
    if (page_ == Page::Settings)
        for (const Setting &setting : settings()) rows.push_back(ui::from_value(setting.label, setting.choices[chosen(settings_, setting)].second, true));
    for (const Choice &choice : choices()) rows.push_back(ui::Row{}), rows.back().label = choice.label;
    return rows;
}

View Launcher::view() const {
    View view{.page = page_, .title = {}, .text = {}, .message = message_, .message_is_error = message_is_error_, .progress = progress_, .selected = 0, .rows = rows()};
    view.selected = std::clamp(selected_, 0, std::max(static_cast<int>(view.rows.size()) - 1, 0));
    switch (page_) {
    case Page::AskDisc:
        view.title = "Turismo PC";
        view.text = "To play you need the ISO of your own disc of Gran Turismo for PSP: the European version 2.00 (UCES-01245). Choose the file, or drop it here.";
        break;
    case Page::Checking: view.title = "Checking the disc", view.text = disc_.filename().string(); break;
    case Page::Home: view.title = "Turismo PC"; break;
    case Page::Mods:
        view.title = "Mods";
        if (view.rows.empty()) view.text = "There are no mods yet.";
        break;
    case Page::Settings: view.title = "Settings"; break;
    case Page::About:
        view.title = tools_.version.empty() ? "About" : "Turismo PC " + tools_.version;
        view.text = "Turismo PC is Gran Turismo for PSP written again as a program for the computer. It brings nothing of the game: the cars, the circuits and the music are read from "
                    "your own disc. It is not a product of Sony or Polyphony Digital.";
        break;
    }
    return view;
}

void Launcher::press(int row, MenuKey key) {
    if (row < 0 || row >= static_cast<int>(rows().size())) return;
    selected_ = row;
    press(key);
}

void Launcher::press(MenuKey key) {
    say({}, false);
    if (key == MenuKey::Close || key == MenuKey::TogglePage) return back();
    const int count = static_cast<int>(rows().size());
    if (count == 0) return;
    selected_ = std::clamp(selected_, 0, count - 1);
    if (key == MenuKey::Up || key == MenuKey::Down) {
        selected_ = (selected_ + (key == MenuKey::Down ? 1 : count - 1)) % count;
        return;
    }
    const int direction = key == MenuKey::Left ? -1 : key == MenuKey::Right ? 1 : 0;
    try {
        if (page_ == Page::Mods) tools_.change_mod(static_cast<std::size_t>(selected_), direction);
        else if (page_ == Page::Settings) change_setting(direction);
        else if (direction == 0) act(choices()[static_cast<std::size_t>(selected_)].does);
    } catch (const std::exception &error) {
        say(error.what(), true);
    }
}

// Enter takes the next one and goes round, as a switch does; Left and Right stop at the ends.
void Launcher::change_setting(int direction) {
    const Setting &setting = settings()[static_cast<std::size_t>(selected_)];
    const int count = static_cast<int>(setting.choices.size()), now = static_cast<int>(chosen(settings_, setting));
    const bool falls = setting.key == "Volume";  // its list goes from the most to the least
    const int next = direction == 0 ? (now + 1) % count : std::clamp(now + (falls ? -direction : direction), 0, count - 1);
    SettingsFile changed = settings_;
    changed.set(setting.section, setting.key, setting.choices[static_cast<std::size_t>(next)].first);
    tools_.write_settings(changed.text());
    settings_ = std::move(changed);
}

void Launcher::act(Does does) {
    switch (does) {
    case Does::Browse: browse_ = true; break;
    case Does::Stop: back(); break;
    case Does::Play: start_ = true; break;
    case Does::Mods: open(Page::Mods); break;
    case Does::Settings: open(Page::Settings); break;
    case Does::About: open(Page::About); break;
    case Does::Home: back(); break;
    case Does::Quit: quit_ = true; break;
    }
}

void Launcher::back() {
    if (page_ == Page::AskDisc || page_ == Page::Home) return;
    const Does from = page_ == Page::Mods ? Does::Mods : page_ == Page::Settings ? Does::Settings : page_ == Page::About ? Does::About : Does::Browse;
    stop_check();
    open(good_.empty() ? Page::AskDisc : Page::Home);
    const auto &all = choices();
    const auto place = std::find_if(all.begin(), all.end(), [&](const Choice &choice) { return choice.does == from; });
    if (place != all.end()) selected_ = static_cast<int>(place - all.begin());
}

bool Launcher::take_browse() { return std::exchange(browse_, false); }

std::optional<std::filesystem::path> Launcher::take_start() {
    if (!std::exchange(start_, false)) return std::nullopt;
    return good_;
}

void Launcher::ended(int code) {
    if (code == 0) say({}, false);
    else say("The game stopped with an error (" + std::to_string(code) + ").", true);
}

}  // namespace gt::app
