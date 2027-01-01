// prepare_play en una instalación nueva: pone la configuración recomendada sin pisar lo
// que RecompLauncher ya haya escrito en settings.toml (recomplauncher.json, "settings").
#include "installer.h"
#include "toml_lite.h"

#include <cstdio>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

int main() {
    const fs::path root = fs::temp_directory_path() / "sfc_test_prepare_play";
    fs::remove_all(root);
    GameEntry g;
    g.project = root;
    g.build_dir = root / "build-release";
    g.saves_dir = root / "saves";
    g.discs.resize(1);
    g.discs[0].path = "C:\\discos\\juego.cue";
    fs::create_directories(g.build_dir);
    const fs::path st = g.build_dir / "settings.toml";

    // Sin archivo: todo lo recomendado.
    CHECK(prepare_play(g));
    tl::Toml t = tl::read_toml(st);
    CHECK(tl::get_str(t, "video", "renderer", "") == "opengl");
    CHECK(tl::get_int(t, "video", "supersampling", 0) == 4);
    CHECK(tl::get_bool(t, "video", "antialiasing", false));

    // Con lo elegido en RecompLauncher: se respeta y se completa el resto.
    std::ofstream(st, std::ios::trunc) << "[video]\nsupersampling = 2\nantialiasing = false\n";
    CHECK(prepare_play(g));
    t = tl::read_toml(st);
    CHECK(tl::get_int(t, "video", "supersampling", 0) == 2);
    CHECK(!tl::get_bool(t, "video", "antialiasing", true));
    CHECK(tl::get_str(t, "video", "renderer", "") == "opengl");
    CHECK(tl::get_str(t, "video", "texture_filtering", "") == "bilinear");

    fs::remove_all(root);
    if (failures) return 1;
    std::puts("prepare_play: OK");
    return 0;
}
