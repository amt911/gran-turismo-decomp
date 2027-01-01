// The home screen with a player's folder (host/app/tools.hpp): nothing of the game is needed.
#include "app/process.hpp"
#include "app/tools.hpp"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <thread>

namespace {

namespace fs = std::filesystem;
int failures = 0;
void check(bool good, const char *what, int line) {
    if (!good) ++failures, std::cerr << "line " << line << ": " << what << "\n";
}
#define CHECK(x) check(static_cast<bool>(x), #x, __LINE__)

std::string inside(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}
void put(const fs::path &path, const std::string &text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary) << text;
}

}  // namespace

int main() {
    std::string name = (fs::temp_directory_path() / "gt-app-XXXXXX").string();
    if (mkdtemp(name.data()) == nullptr) return 2;
    const gt::app::Places places{fs::path(name) / "program", fs::path(name) / "a player's/data"};
    put(places.program / "gt_play.ini", "; ours\n[Display]\nShowFPS=true\n[Rendering]\nNativeGE=false\n[Controls]\nUp=Up\n");
    const gt::app::Tools tools = gt::app::tools_for(places);

    // A new player: with the graphics card, and the rest as it comes.
    CHECK(tools.last_disc().empty());
    CHECK(tools.read_settings() == "; ours\n[Display]\nShowFPS=false\n[Rendering]\nNativeGE=true\n[Controls]\nUp=Up\n");
    CHECK(inside(places.program / "gt_play.ini").find("NativeGE=false") != std::string::npos);
    tools.write_settings("[Display]\nVSync=false\n");
    CHECK(tools.read_settings() == "[Display]\nVSync=false\n");

    // The mods, without loading them.
    CHECK(tools.mods().empty() && !tools.change_mod(0, 0));
    put(places.mods() / "b-mod/mod.toml", "id = \"b-mod\"\nname = \"Beautiful\"\nversion = \"1.0.0\"\napi = 2\nlibrary = \"b.so\"\nenabled = false  # mine\n");
    put(places.mods() / "a-mod/mod.toml", "nonsense");
    put(places.mods() / ".staging/mod.toml", "id = \"no\"\n");
    put(places.mods() / "readme.txt", "no mod");
    auto rows = tools.mods();
    CHECK(rows.size() == 2 && rows[0].label == "a-mod" && rows[0].value == "ERROR" && !rows[0].hint.empty());
    CHECK(rows.size() == 2 && rows[1].label == "Beautiful" && !rows[1].on);
    CHECK(tools.change_mod(1, 0) && tools.mods().at(1).on);
    CHECK(inside(places.mods() / "b-mod/mod.toml").find("enabled = true  # mine") != std::string::npos);
    CHECK(!tools.change_mod(0, 0));

    // A disc of the last time that is no longer there, and a file that is no disc: each text names its file.
    put(places.data / "disc.txt", "c84473375e3cd000d8f14c5905e6514389fd6a40 5 5\n/gone/my game.iso\n");
    CHECK(tools.last_disc() == "/gone/my game.iso");
    put(fs::path(name) / "photo.jpg", "a photo");
    for (const fs::path &file : {fs::path("/gone/my game.iso"), fs::path(name) / "photo.jpg"}) {
        try {
            tools.check(file, {});
            CHECK(false);
        } catch (const std::runtime_error &error) {
            CHECK(std::string(error.what()).find(file.string()) != std::string::npos);
        }
    }

    const auto variables = places.variables();
    CHECK(variables.size() == 3 && variables[1] == std::pair(std::string("GT_SAVEDATA_DIR"), (places.data / "savedata").string()));
    fs::create_directories(places.program / "fonts");
    CHECK(places.variables().size() == 4);
    fs::create_directories(places.program / "psp-fonts");
    CHECK(places.variables().back() == std::pair(std::string("GT_FONT_DIR"), (places.program / "psp-fonts").string()));

    // One at a time for each folder, and the game keeps its place when the home screen is closed.
    {
        const auto first = gt::app::only_one(places.data);
        CHECK(first && !gt::app::only_one(places.data));
        CHECK(gt::app::only_one(fs::path(name) / "another"));
    }
    CHECK(gt::app::only_one(places.data));
    {
        gt::app::Process game;
        {
            const auto first = gt::app::only_one(places.data);
            game.start("/bin/sleep", {"0.3"}, {});
        }
        CHECK(!gt::app::only_one(places.data));
        while (!game.ended()) std::this_thread::sleep_for(std::chrono::milliseconds(5));
        CHECK(gt::app::only_one(places.data));
    }

    gt::app::Tools with = gt::app::tools_for(places);
    with.version = "1.2.3";
    gt::app::Launcher app(std::move(with));
    app.choose(fs::path(name) / "photo.jpg");
    while (app.view().page == gt::app::Page::Checking) app.tick();
    app.press(1, gt::MenuKey::Activate);
    CHECK(app.view().page == gt::app::Page::About && app.view().title.find("1.2.3") != std::string::npos);
    fs::remove_all(name);
    std::cout << (failures == 0 ? "app_tools tests passed\n" : "app_tools tests FAILED\n");
    return failures == 0 ? 0 : 1;
}
