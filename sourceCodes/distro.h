#pragma once
#include <string>

struct Distro {
    bool ok = false;
    std::string name;       
    std::string prettyName;  
    std::string version;     
    std::string id;          
    std::string idLike;      
};

Distro GetDistroInfo();