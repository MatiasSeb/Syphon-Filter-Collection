#include "disc_probe.h"
#include "i18n.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

namespace fs = std::filesystem;

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

fs::path utf8_path(const std::string& s) {
    return fs::path(std::u8string(s.begin(), s.end()));
}

struct Track {
    fs::path bin;
    int sector_size = 2352;   // bytes por sector en el .bin
    int data_offset = 24;     // MODE2/2352 (form 1): 12 sync + 4 header + 8 subheader
};

bool parse_cue(const fs::path& cue, Track& out, std::string& err) {
    std::ifstream in(cue);
    if (!in) { err = T("no se puede abrir el .cue"); return false; }
    std::string line, bin_name;
    bool have_track = false;
    while (std::getline(in, line)) {
        std::string up = line;
        std::transform(up.begin(), up.end(), up.begin(),
                       [](unsigned char c) { return (char)std::toupper(c); });
        const auto first = up.find_first_not_of(" \t");
        if (first == std::string::npos) continue;
        if (up.compare(first, 5, "FILE ") == 0 && bin_name.empty()) {
            const auto q1 = line.find('"');
            const auto q2 = line.rfind('"');
            if (q1 != std::string::npos && q2 > q1)
                bin_name = line.substr(q1 + 1, q2 - q1 - 1);
        } else if (up.compare(first, 6, "TRACK ") == 0 && !have_track) {
            have_track = true;
            if (up.find("MODE1/2048") != std::string::npos) {
                out.sector_size = 2048; out.data_offset = 0;
            } else if (up.find("MODE1/2352") != std::string::npos) {
                out.sector_size = 2352; out.data_offset = 16;
            } else {
                out.sector_size = 2352; out.data_offset = 24;
            }
        }
    }
    if (bin_name.empty()) { err = T("el .cue no nombra un .bin"); return false; }
    out.bin = cue.parent_path() / utf8_path(bin_name);
    return true;
}

// Lector de sectores de 2048 bytes (datos de modo 1/2) de cualquier formato de disco.
struct Reader {
    virtual ~Reader() = default;
    virtual bool read(uint32_t lba, std::vector<uint8_t>& out) = 0;
};

// .bin/.img crudos (2352 bytes por sector) o .iso cocido (2048).
struct FileReader : Reader {
    std::ifstream f;
    Track t;
    bool read(uint32_t lba, std::vector<uint8_t>& out) override {
        out.assign(2048, 0);
        f.clear();
        f.seekg((std::streamoff)lba * t.sector_size + t.data_offset);
        f.read(reinterpret_cast<char*>(out.data()), 2048);
        return (size_t)f.gcount() == 2048;
    }
};

// Imagen sin .cue: 2352 si el tamaño calza y el sector 16 tiene sync de CD; si no, 2048.
void guess_raw_layout(std::ifstream& f, std::uintmax_t size, Track& t) {
    t.sector_size = 2048;
    t.data_offset = 0;
    if (size % 2352 != 0) return;
    uint8_t h[16] = {};
    f.seekg(16 * 2352);
    f.read(reinterpret_cast<char*>(h), 16);
    static const uint8_t sync[12] = {0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0};
    if (f.gcount() != 16 || std::memcmp(h, sync, 12) != 0) return;
    t.sector_size = 2352;
    t.data_offset = h[15] == 1 ? 16 : 24;   // byte 15 = modo del sector
}

#ifdef _WIN32
// .chd con la libchdr.dll de psxrecomp (la misma que usa psxrecomp_cli para verificarlo).
// Se carga en tiempo de ejecución: sin la DLL, el .chd se informa como no legible.
struct ChdApi {
    using open_fn = int (*)(FILE*, int, void*, void**);
    using close_fn = void (*)(void*);
    using header_fn = const void* (*)(void*);
    using read_fn = int (*)(void*, uint32_t, void*);
    open_fn open = nullptr;
    close_fn close = nullptr;
    header_fn header = nullptr;
    read_fn read = nullptr;
    bool ok() const { return open && close && header && read; }
};

const ChdApi& chd_api() {
    static ChdApi api = [] {
        ChdApi a;
        wchar_t buf[MAX_PATH * 2];
        const DWORD n = GetModuleFileNameW(nullptr, buf, (DWORD)std::size(buf));
        const fs::path exe_dir = fs::path(std::wstring(buf, n)).parent_path();
        // Release: psxrecomp/recompiler/build junto al exe. Desarrollo: launcher/build -> raíz.
        for (const fs::path& d : {exe_dir / "psxrecomp" / "recompiler" / "build", exe_dir,
                                  exe_dir / ".." / ".." / "build-recompiler",
                                  exe_dir / ".." / ".." / "psxrecomp" / "recompiler" / "build"}) {
            HMODULE m = LoadLibraryW((d / "libchdr.dll").wstring().c_str());
            if (!m) continue;
            a.open = (ChdApi::open_fn)(void*)GetProcAddress(m, "chd_open_file");
            a.close = (ChdApi::close_fn)(void*)GetProcAddress(m, "chd_close");
            a.header = (ChdApi::header_fn)(void*)GetProcAddress(m, "chd_get_header");
            a.read = (ChdApi::read_fn)(void*)GetProcAddress(m, "chd_read");
            if (a.ok()) break;
            a = ChdApi{};
        }
        return a;
    }();
    return api;
}

struct ChdReader : Reader {
    static constexpr uint32_t kFrame = 2352 + 96;   // CD_FRAME_SIZE: sector + subcanal
    FILE* f = nullptr;
    void* chd = nullptr;
    uint32_t hunkbytes = 0;
    uint32_t cached = UINT32_MAX;
    std::vector<uint8_t> hunk;
    ~ChdReader() override {
        if (chd) chd_api().close(chd);
        if (f) std::fclose(f);   // chd_open_file no es dueño del FILE
    }
    bool open(const fs::path& p) {
        if (!chd_api().ok()) return false;
        f = _wfopen(p.wstring().c_str(), L"rb");
        if (!f || chd_api().open(f, 1 /* CHD_OPEN_READ */, nullptr, &chd) != 0) return false;
        // chd_header: length, version, flags, compression[4], hunkbytes (offset 28).
        std::memcpy(&hunkbytes, (const uint8_t*)chd_api().header(chd) + 28, 4);
        if (hunkbytes < kFrame || hunkbytes % kFrame != 0) return false;
        hunk.resize(hunkbytes);
        return true;
    }
    bool read(uint32_t lba, std::vector<uint8_t>& out) override {
        // Primera pista de datos desde el cuadro 0 (los juegos de PS1 empiezan así).
        const uint64_t byte = (uint64_t)lba * kFrame;
        const uint32_t h = (uint32_t)(byte / hunkbytes);
        if (h != cached) {
            if (chd_api().read(chd, h, hunk.data()) != 0) return false;
            cached = h;
        }
        const uint8_t* sec = hunk.data() + (byte % hunkbytes);
        const int off = sec[15] == 1 ? 16 : 24;
        out.assign(sec + off, sec + off + 2048);
        return true;
    }
};
#endif

uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

// "cdrom:\SCUS_942.40;1" -> "SCUS-94240"
std::string serial_from_boot(const std::string& cnf) {
    std::istringstream ss(cnf);
    std::string line;
    while (std::getline(ss, line)) {
        std::string up = line;
        std::transform(up.begin(), up.end(), up.begin(),
                       [](unsigned char c) { return (char)std::toupper(c); });
        if (up.rfind("BOOT", 0) != 0) continue;
        auto start = up.find_last_of("\\:/");
        if (start == std::string::npos) continue;
        std::string name = up.substr(start + 1);
        name = name.substr(0, name.find_first_of(";\r\n \t"));
        std::string serial;
        for (char c : name) {
            if (c == '_') serial += '-';
            else if (c != '.') serial += c;
        }
        return serial;
    }
    return {};
}

}  // namespace

DiscProbe probe_disc(const std::string& path_utf8) {
    DiscProbe r;
    if (path_utf8.empty()) { r.error = T("sin ruta de disco"); return r; }
    const fs::path path = utf8_path(path_utf8);
    std::error_code ec;
    if (!fs::exists(path, ec)) { r.error = T("no se encuentra el archivo del disco"); return r; }
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return (char)std::tolower(c); });

    std::unique_ptr<Reader> rd;
    if (ext == ".chd") {
#ifdef _WIN32
        auto c = std::make_unique<ChdReader>();
        if (!c->open(path)) {
            r.error = chd_api().ok() ? T("no se puede leer el .chd") : T("falta libchdr.dll para leer .chd");
            return r;
        }
        rd = std::move(c);
#else
        r.error = T("no se puede leer el .chd");
        return r;
#endif
    } else {
        auto fr = std::make_unique<FileReader>();
        fs::path image = path;
        if (ext == ".cue") {
            if (!parse_cue(path, fr->t, r.error)) return r;
            image = fr->t.bin;
            if (!fs::exists(image, ec)) { r.error = T("no se encuentra el .bin"); return r; }
        }
        fr->f.open(image, std::ios::binary);
        if (!fr->f) { r.error = T("no se puede abrir el archivo del disco"); return r; }
        if (ext != ".cue") guess_raw_layout(fr->f, fs::file_size(image, ec), fr->t);
        rd = std::move(fr);
    }
    r.file_found = true;

    std::vector<uint8_t> s;
    if (!rd->read(16, s) || std::string((char*)&s[1], 5) != "CD001") {
        r.error = T("no es un disco ISO9660 de PS1"); return r;
    }
    const uint32_t root_lba = le32(&s[156 + 2]);
    const uint32_t root_size = le32(&s[156 + 10]);

    std::string cnf;
    const uint32_t sectors = std::min<uint32_t>((root_size + 2047) / 2048, 16);
    for (uint32_t i = 0; i < sectors && cnf.empty(); ++i) {
        std::vector<uint8_t> dir;
        if (!rd->read(root_lba + i, dir)) break;
        size_t off = 0;
        while (off < 2048) {
            const uint8_t len = dir[off];
            if (len == 0) break;  // resto del sector vacío
            if (off + len > 2048) break;
            const uint8_t name_len = dir[off + 32];
            std::string name((char*)&dir[off + 33], name_len);
            std::transform(name.begin(), name.end(), name.begin(),
                           [](unsigned char c) { return (char)std::toupper(c); });
            if (name.rfind("SYSTEM.CNF", 0) == 0) {
                const uint32_t lba = le32(&dir[off + 2]);
                const uint32_t size = std::min<uint32_t>(le32(&dir[off + 10]), 2048);
                std::vector<uint8_t> f;
                if (rd->read(lba, f))
                    cnf.assign((char*)f.data(), size);
                break;
            }
            off += len;
        }
    }
    if (cnf.empty()) { r.error = T("el disco no tiene SYSTEM.CNF"); return r; }
    r.serial = serial_from_boot(cnf);
    r.readable = !r.serial.empty();
    if (!r.readable) r.error = T("SYSTEM.CNF sin línea BOOT");
    return r;
}
