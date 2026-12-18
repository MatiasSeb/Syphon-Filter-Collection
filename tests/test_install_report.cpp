// Tests del reporte de instalación fallida (launcher/src/install_report): final del log,
// carpeta del usuario tapada y URL del formulario de issues con campos llenos.
#include "install_report.h"

#include <cstdio>
#include <string>

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static bool contains(const std::string& s, const std::string& part) { return s.find(part) != std::string::npos; }

int main() {
    // last_lines: últimas n líneas no vacías, con \r\n o \n.
    auto l = last_lines("a\r\nb\n\nc\r\nd\n", 2);
    CHECK(l.size() == 2 && l[0] == "c" && l[1] == "d");
    CHECK(last_lines("solo", 5).size() == 1);
    CHECK(last_lines("", 5).empty());
    CHECK(last_lines("x\ny\nz", 10).size() == 3);

    // hide_user_dir: sin mayúsculas, / o \, solo la carpeta completa.
    const std::string user = "C:\\Users\\Ana";
    CHECK(hide_user_dir("C:\\Users\\Ana\\Downloads\\SF", user) == "%USERPROFILE%\\Downloads\\SF");
    CHECK(hide_user_dir("generate --disc c:/users/ana/juegos/sf1.cue", user) ==
          "generate --disc %USERPROFILE%/juegos/sf1.cue");
    CHECK(hide_user_dir("C:\\Users\\Anabel\\x", user) == "C:\\Users\\Anabel\\x");
    CHECK(hide_user_dir("\"C:\\Users\\Ana\" y C:\\Users\\Ana", user) == "\"%USERPROFILE%\" y %USERPROFILE%");
    CHECK(hide_user_dir("C:\\Users\\Ana\\x", "C:\\Users\\Ana\\") == "%USERPROFILE%\\x");
    CHECK(hide_user_dir("C:\\x", "") == "C:\\x");
    CHECK(hide_user_dir("C:\\x", "C:\\") == "C:\\x");

    // url_encode
    CHECK(url_encode("a b/ñ") == "a%20b%2F%C3%B1");
    CHECK(url_encode("v0.3.0") == "v0.3.0");

    // Reporte de texto
    InstallReport r;
    r.version = "0.3.0";
    r.game = "Syphon Filter";
    r.step = "Generar desde tu disco";
    r.error = "Falló la generación (código 3)";
    r.detail = "disc digests not in prepare_disc.known_*";
    r.exit_code = 3;
    r.folder = "%USERPROFILE%\\SF\\games\\sf1";
    r.log_lines = {"[verify] Checking disc", "ERROR: disc digests not in prepare_disc.known_*"};
    const std::string t = r.text();
    CHECK(contains(t, "Versión: 0.3.0"));
    CHECK(contains(t, "Código: 3"));
    CHECK(contains(t, "Detalle: disc digests"));
    CHECK(contains(t, "Final de install.log:\n[verify] Checking disc\nERROR: disc digests"));

    // URL: campos del formulario por su id; el desplegable con el texto de la opción.
    const std::string url = bug_report_url(kInstallerGameOption, "v0.3.0", t);
    CHECK(contains(url, "issues/new?template=bug_report.yml&game=Launcher%20%2F%20instalaci%C3%B3n"));
    CHECK(contains(url, "&version=v0.3.0&report=Syphon%20Filter"));
    CHECK(contains(url, "ERROR%3A%20disc%20digests"));
    CHECK(!contains(url, " ") && !contains(url, "\n"));

    // Reporte que no cabe: se queda con el final, empezando en una línea entera.
    std::string big;
    for (int i = 0; i < 2000; ++i) big += "linea de relleno " + std::to_string(i) + "\n";
    big += "ERROR: lo importante\n";
    const std::string cut = bug_report_url(kInstallerGameOption, "v0.3.0", big, 3000);
    CHECK(cut.size() <= 3000);
    CHECK(contains(cut, "ERROR%3A%20lo%20importante"));
    CHECK(contains(cut, "&report=%5B...%5D%0Alinea"));
    CHECK(!contains(cut, "linea%20de%20relleno%200%0A"));

    // Sin reporte, o sin espacio para él: solo los campos cortos.
    CHECK(bug_report_url("", "", "") ==
          "https://github.com/MatiasSeb/Syphon-Filter-Collection/issues/new?template=bug_report.yml");
    CHECK(!contains(bug_report_url("", "v1", "x", 50), "report="));

    if (failures) { std::fprintf(stderr, "%d fallo(s)\n", failures); return 1; }
    std::puts("test_install_report: OK");
    return 0;
}
