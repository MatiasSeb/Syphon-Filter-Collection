#include "install_report.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace {

const char* kBugReportBase =
    "https://github.com/MatiasSeb/Syphon-Filter-Collection/issues/new?template=bug_report.yml";

char fold(char c) {
    if (c == '\\') return '/';
    return (char)std::tolower((unsigned char)c);
}

}  // namespace

std::string InstallReport::text() const {
    std::ostringstream o;
    o << "Syphon Filter Collection - falló la instalación\n";
    if (!version.empty()) o << "Versión: " << version << "\n";
    if (!game.empty()) o << "Juego: " << game << "\n";
    if (!step.empty()) o << "Paso: " << step << "\n";
    if (exit_code != 0) o << "Código: " << exit_code << "\n";
    if (!error.empty()) o << "Error: " << error << "\n";
    if (!detail.empty() && detail != error) o << "Detalle: " << detail << "\n";
    if (!folder.empty()) o << "Carpeta: " << folder << "\n";
    if (!log_lines.empty()) {
        o << "\nFinal de install.log:\n";
        for (const auto& l : log_lines) o << l << "\n";
    }
    return o.str();
}

std::vector<std::string> last_lines(const std::string& content, size_t n) {
    std::vector<std::string> all;
    std::string cur;
    auto flush = [&] {
        if (!cur.empty() && cur.back() == '\r') cur.pop_back();
        if (!cur.empty()) all.push_back(cur);
        cur.clear();
    };
    for (char c : content) {
        if (c == '\n')
            flush();
        else
            cur += c;
    }
    flush();
    if (all.size() > n) all.erase(all.begin(), all.end() - (std::ptrdiff_t)n);
    return all;
}

std::string hide_user_dir(const std::string& text, const std::string& user_dir) {
    std::string dir = user_dir;
    while (!dir.empty() && (dir.back() == '\\' || dir.back() == '/')) dir.pop_back();
    if (dir.size() < 4) return text;   // "C:\" o vacío: no tapar nada
    std::string out;
    size_t i = 0;
    while (i < text.size()) {
        bool match = i + dir.size() <= text.size();
        for (size_t k = 0; match && k < dir.size(); ++k)
            match = fold(text[i + k]) == fold(dir[k]);
        // Solo la carpeta completa: C:\Users\ana no debe tapar C:\Users\anabel.
        if (match && i + dir.size() < text.size()) {
            const char next = text[i + dir.size()];
            match = next == '\\' || next == '/' || next == '"' || next == '\'' || next == ' ' ||
                    next == ';' || next == ')';
        }
        if (match) {
            out += "%USERPROFILE%";
            i += dir.size();
        } else {
            out += text[i++];
        }
    }
    return out;
}

std::string url_encode(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    out.reserve(s.size() * 3);
    for (unsigned char c : s) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (char)c;
        } else {
            out += '%';
            out += hex[c >> 4];
            out += hex[c & 15];
        }
    }
    return out;
}

std::string bug_report_url(const std::string& game, const std::string& version,
                           const std::string& report, size_t max_len) {
    std::string url = kBugReportBase;
    if (!game.empty()) url += "&game=" + url_encode(game);
    if (!version.empty()) url += "&version=" + url_encode(version);
    if (report.empty() || url.size() + 8 >= max_len) return url;
    url += "&report=";
    const std::string full = url_encode(report);
    if (url.size() + full.size() <= max_len) return url + full;
    // No cabe: quedarse con el final del reporte (ahí está el error), cortando en un
    // salto de línea para no partir un carácter UTF-8 ni una línea.
    const std::string mark = "[...]\n";
    const size_t room = max_len - url.size() - url_encode(mark).size();
    size_t start = report.size();
    size_t enc = 0;
    while (start > 0) {
        const size_t add = url_encode(std::string(1, report[start - 1])).size();
        if (enc + add > room) break;
        enc += add;
        --start;
    }
    const size_t nl = report.find('\n', start);
    start = nl == std::string::npos ? report.size() : nl + 1;
    return url + url_encode(mark + report.substr(start));
}
