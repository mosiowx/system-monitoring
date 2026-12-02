#pragma once
#include <string>

struct DiskSpace {
    bool   ok = false;
    double totalGB = 0;
    double usedGB  = 0;
    double freeGB  = 0;
    double usedPercent = 0;   // 0-100
};

struct DiskIO {
    bool   ok = false;
    double readMBps  = 0;     // measured over ~1 second
    double writeMBps = 0;
};

DiskSpace GetDiskSpace(const std::string& mountPoint = "/");
DiskIO    GetDiskIO();