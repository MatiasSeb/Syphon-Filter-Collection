#pragma once
// Reporte de una instalación que falló: lo que el jugador copia y pega en un issue.
// Funciones puras (sin Windows ni ImGui) para poder probarlas en Linux.
#include <cstddef>
#include <string>
#include <vector>

struct InstallReport {
    std::string version;                  // del archivo VERSION
    std::string game;                     // título del juego
    std::string step;                     // paso que falló, legible
    std::string error;                    // el mensaje que vio el jugador
    std::string detail;                   // último error que dio psxrecomp_cli
    int exit_code = 0;                    // código de salida del paso
    std::string folder;                   // carpeta del juego (con el usuario tapado)
    std::vector<std::string> log_lines;   // final de install.log

    std::string text() const;             // texto para copiar y pegar
};

// Las últimas n líneas no vacías de un texto (acepta \n y \r\n).
std::vector<std::string> last_lines(const std::string& content, size_t n);

// Cambia la carpeta del usuario (C:\Users\nombre) por %USERPROFILE% en una ruta o línea de
// log, sin distinguir mayúsculas ni / de \. Así el reporte no publica el nombre de la cuenta.
std::string hide_user_dir(const std::string& text, const std::string& user_dir);

// Codifica para una URL (RFC 3986: letras, dígitos y -._~ quedan igual).
std::string url_encode(const std::string& s);

// URL del formulario "Reportar un problema" con campos ya llenos. GitHub llena los campos
// de un formulario de issue con ?<id del campo>=valor. `game` debe ser una de las opciones
// del desplegable (o vacío). Si el reporte no cabe en max_len, se queda con su final, que es
// donde está el error.
std::string bug_report_url(const std::string& game, const std::string& version,
                           const std::string& report, size_t max_len = 7000);

// Opción del desplegable "Juego / Game" para fallas de instalación.
inline constexpr const char* kInstallerGameOption = "Launcher / instalación (installer)";
