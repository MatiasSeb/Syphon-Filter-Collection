#include "bindings.h"

#include <cctype>

namespace {

bool unbound(const std::string& s) { return s.empty() || same_binding(s, "None"); }

}  // namespace

bool same_binding(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i])) return false;
    return true;
}

std::vector<int> binding_conflicts(const std::vector<std::string>& binds) {
    std::vector<int> out(binds.size(), -1);
    for (size_t i = 0; i < binds.size(); ++i) {
        if (unbound(binds[i])) continue;
        for (size_t j = 0; j < binds.size(); ++j)
            if (j != i && same_binding(binds[i], binds[j])) { out[i] = (int)j; break; }
    }
    return out;
}
