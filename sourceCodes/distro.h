#pragma once
#include <string>

struct Distro {
    bool ok = false;
    std::string name;        // "Ubuntu"
    std::string prettyName;  // "Ubuntu 22.04.4 LTS"
    std::string version;     // "22.04"
    std::string id;          // "ubuntu"
    std::string idLike;      // "debian"  (what it's based on)
};

Distro GetDistroInfo();