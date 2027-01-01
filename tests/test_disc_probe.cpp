// Tests de la lectura del serial (launcher/src/disc_probe) en cada formato de disco, con
// imágenes sintéticas de 20 sectores: PVD en el 16, directorio raíz en el 18, SYSTEM.CNF en el 19.
// El .chd no se prueba aquí: necesita libchdr.dll y una imagen hecha con chdman.
#include "disc_probe.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static void le32(uint8_t* p, uint32_t v) { for (int i = 0; i < 4; ++i) p[i] = (uint8_t)(v >> (8 * i)); }

// Los 2048 bytes de datos de cada sector lógico.
static std::vector<std::vector<uint8_t>> iso_sectors() {
    std::vector<std::vector<uint8_t>> s(20, std::vector<uint8_t>(2048, 0));
    const char cnf[] = "BOOT = cdrom:\\SCUS_942.40;1\r\nTCB = 4\r\n";
    s[16][0] = 1;
    std::memcpy(&s[16][1], "CD001", 5);
    uint8_t* root = &s[16][156];            // registro del directorio raíz en el PVD
    le32(root + 2, 18);
    le32(root + 10, 2048);
    uint8_t* rec = &s[18][0];               // entrada SYSTEM.CNF;1 en el directorio raíz
    const char name[] = "SYSTEM.CNF;1";
    rec[0] = (uint8_t)(33 + sizeof name - 1);
    le32(rec + 2, 19);
    le32(rec + 10, (uint32_t)(sizeof cnf - 1));
    rec[32] = (uint8_t)(sizeof name - 1);
    std::memcpy(rec + 33, name, sizeof name - 1);
    std::memcpy(&s[19][0], cnf, sizeof cnf - 1);
    return s;
}

// Imagen cruda de 2352 bytes por sector, modo 2 forma 1 (como los .bin de Redump).
static void write_raw(const fs::path& p) {
    std::ofstream f(p, std::ios::binary);
    for (const auto& d : iso_sectors()) {
        uint8_t sec[2352] = {};
        std::memset(sec + 1, 0xFF, 10);
        sec[15] = 2;
        std::memcpy(sec + 24, d.data(), 2048);
        f.write((const char*)sec, sizeof sec);
    }
}

static void write_iso(const fs::path& p) {
    std::ofstream f(p, std::ios::binary);
    for (const auto& d : iso_sectors()) f.write((const char*)d.data(), 2048);
}

static std::string u8(const fs::path& p) {
    const auto s = p.u8string();
    return std::string(s.begin(), s.end());
}

int main() {
    const fs::path dir = fs::temp_directory_path() / "sfc_test_disc_probe";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);

    write_raw(dir / "juego.bin");
    std::ofstream(dir / "juego.cue") << "FILE \"juego.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n";
    write_raw(dir / "suelto.img");
    write_iso(dir / "cocido.iso");

    for (const char* f : {"juego.cue", "juego.bin", "suelto.img", "cocido.iso"}) {
        const DiscProbe r = probe_disc(u8(dir / f));
        if (r.serial != "SCUS-94240") std::fprintf(stderr, "%s: serial '%s', error '%s'\n", f, r.serial.c_str(), r.error.c_str());
        CHECK(r.readable);
        CHECK(r.serial == "SCUS-94240");
    }

    const DiscProbe missing = probe_disc(u8(dir / "no-existe.chd"));
    CHECK(!missing.readable && !missing.error.empty());
    std::ofstream(dir / "basura.bin") << "no es un disco";
    CHECK(!probe_disc(u8(dir / "basura.bin")).readable);

    fs::remove_all(dir, ec);
    if (failures) std::fprintf(stderr, "%d fallo(s)\n", failures);
    return failures ? 1 : 0;
}
