// Pestaña Mouse: la aceleración para trackpad se guarda en [controller.mouse_camera]
// acceleration (game.toml del proyecto y del build) y se vuelve a leer igual.
#include "game_settings.h"
#include "toml_lite.h"

#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static bool near(float a, float b) { return std::fabs(a - b) < 0.006f; }

int main() {
    const fs::path root = fs::temp_directory_path() / "sfc_test_mouse_settings";
    fs::remove_all(root);
    GameEntry g;
    g.project = root;
    g.build_dir = root / "build-release";
    fs::create_directories(g.build_dir);
    std::ofstream(g.build_dir / "psxrecomp_exe_name-psx-runtime.txt") << "x";   // marca de build
    const char* toml = "[controller.mouse_camera]\nenabled = true\nchase_yaw_sensitivity = 0.75\n";
    std::ofstream(root / "game.toml") << toml;
    std::ofstream(g.build_dir / "game.toml") << toml;

    // Sin la clave: apagada (los game.toml de antes siguen 1:1).
    GameSettings s = load_game_settings(g);
    CHECK(s.mouse.available);
    CHECK(s.mouse.accel == 0.0f);

    std::string err;
    s.mouse.accel = 0.5f;
    CHECK(save_mouse(g, s.mouse, err));
    CHECK(near(load_game_settings(g).mouse.accel, 0.5f));
    CHECK(near(tl::get_float(tl::read_toml(g.build_dir / "game.toml"), "controller.mouse_camera",
                             "acceleration", -1.0f), 0.5f));
    // Las demás claves no se pierden.
    CHECK(near(load_game_settings(g).mouse.turn, 0.75f));

    // Fuera de rango: se guarda dentro de 0..1 (el runtime rechaza otros valores).
    s.mouse.accel = 3.0f;
    CHECK(save_mouse(g, s.mouse, err));
    CHECK(near(load_game_settings(g).mouse.accel, 1.0f));
    s.mouse.accel = -1.0f;
    CHECK(save_mouse(g, s.mouse, err));
    CHECK(load_game_settings(g).mouse.accel == 0.0f);

    fs::remove_all(root);
    if (failures) return 1;
    std::puts("test_mouse_settings OK");
    return 0;
}
