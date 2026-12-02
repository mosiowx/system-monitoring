#pragma once
#include <string>

struct DiskSpace {
    bool   ok = false;
    double totalGB = 0;
    double usedGB  = 0;
    double freeGB  = 0;
    double usedPercent = 0;  
};

struct DiskIO {
    bool   ok = false;
    double readMBps  = 0;    
    double writeMBps = 0;
};

DiskSpace GetDiskSpace(const std::string& mountPoint = "/");
DiskIO    GetDiskIO();