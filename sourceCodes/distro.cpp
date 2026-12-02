#include "distro.h"
#include <fstream>
#include <sstream>
#include <string>

static std::string Unquote(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
        return s.substr(1, s.size() - 2);
    return s;
}

Distro GetDistroInfo() {
    Distro d;

    std::ifstream file("/etc/os-release");
    if (!file) {

        file.open("/etc/lsb-release");
        if (!file) return d;   
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;   

        std::string key   = line.substr(0, eq);
        std::string value = Unquote(line.substr(eq + 1));

        if      (key == "NAME")            d.name       = value;
        else if (key == "PRETTY_NAME")     d.prettyName = value;
        else if (key == "VERSION_ID")      d.version    = value;
        else if (key == "ID")              d.id         = value;
        else if (key == "ID_LIKE")         d.idLike     = value;

        else if (key == "DISTRIB_ID")      d.id         = value;
        else if (key == "DISTRIB_RELEASE") d.version    = value;
        else if (key == "DISTRIB_DESCRIPTION") d.prettyName = value;
    }

    d.ok = !d.name.empty() || !d.prettyName.empty();
    return d;
}