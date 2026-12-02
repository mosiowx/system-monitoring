#pragma once 
#include <string>
#include <vector>

struct CPU{
    std::string model ;
    int cores ;
    double Mhz ;
};

struct CoreTimes {
    long long total = 0;
    long long idle  = 0;
};

struct CpuUsage {
    int  coreCount = 0;
    double overallPercent = 0.0;      // all cores combined
    std::vector<double> perCore;      // one entry per core
};

CPU GetCpuInfo() ;
CpuUsage GetCpuUsage();