// Instalación de un juego en la PC del jugador, con el modelo "setup-host" de PSXRecomp
// (psxrecomp/docs/GAME_PROJECT_SETUP.md, "Setup-host releases"): el release no trae código
// del juego; aquí se genera desde el disco del jugador y se compila.
//
//   1. Toolchain portable cmake-clang-v1 (Python + CMake + Clang) de
//      RetroPortingToolKit/RetroPorting-Toolchains, en %LOCALAPPDATA%\retcomm\toolchains
//      (la misma caché que usan Retro Launcher y el setup host). Se baja una sola vez.
//   2. psxrecomp_cli.py generate  (disco -> generated/)
//   3. psxrecomp_cli.py rebuild   (generated/ -> build-release/<juego>.exe)
//
// Corre en un hilo aparte; la UI lee el estado con snapshot().
#pragma once

#include "collection.h"

#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class Installer {
public:
    enum Step { kToolchain, kGenerate, kBuild, kStepCount };
    struct State {
        bool running = false;
        bool done = false;
        bool ok = false;
        int game = -1;               // índice del juego en la colección
        int step = kToolchain;
        float pct = 0;               // 0..1 total
        std::string message;         // fase actual, legible
        std::string error;
        std::string detail;          // último error que informó psxrecomp_cli (o el sistema)
        int exit_code = 0;           // código del paso que falló
        std::vector<std::string> log_tail;
        std::string log_file;
    };

    ~Installer();
    bool start(const Collection& c, int game_index);
    void cancel();
    State snapshot();
    void clear();                    // olvidar un trabajo terminado

private:
    void run(Collection c, int game_index);
    void set_phase(int step, float step_pct, const std::string& msg);
    void log(const std::string& line);
    int run_process(const std::wstring& cmd, const std::wstring& cwd, int step);
    bool ensure_toolchain();
    bool link_framework(const Collection& c, const GameEntry& g);
    void note_failure(int rc);
    void log_environment(const Collection& c, const GameEntry& g, const std::vector<std::string>& discs);
    std::string detail_suffix();

    // psxrecomp_cli.py: EXIT_VERIFY, el disco no calza con prepare_disc.known_* de game.toml.
    static constexpr int kExitVerify = 3;

    std::mutex m_;
    State s_;
    std::thread th_;
    std::atomic<bool> cancel_{false};
    void* child_ = nullptr;          // HANDLE del proceso hijo en curso
    std::wstring path_prefix_;       // bin del toolchain + python, para los hijos
    std::wstring python_;
    std::wstring tc_root_;
    std::string last_error_;         // mensaje del último evento "error" del CLI
};

// Escribe en [game] de game.toml los discos del jugador (disc = "..." o discs = [...]).
bool write_game_discs(const std::filesystem::path& game_toml, const std::vector<std::string>& discs);
// Antes de jugar: [disc] y [memcard] del settings.toml del build apuntan a lo del jugador.
bool prepare_play(const GameEntry& g);
