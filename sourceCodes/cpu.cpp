#include "cpu.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>
using namespace std;

CPU GetCpuInfo() {
    CPU cpuInfo;
    cpuInfo.cores = 0;
    cpuInfo.Mhz   = 0.0;

    ifstream file("/proc/cpuinfo");
    string line;

    while (getline(file, line)) {
        if (line.find("processor") == 0) {
            cpuInfo.cores++;
        }
        else if (line.find("model name") == 0 && cpuInfo.model.empty()) {
            size_t pos = line.find(':');
            if (pos != string::npos)
                cpuInfo.model = line.substr(pos + 2);
        }
        else if (line.find("cpu MHz") == 0 && cpuInfo.Mhz == 0.0) {
            size_t pos = line.find(':');
            if (pos != string::npos)
                cpuInfo.Mhz = stod(line.substr(pos + 2));
        }
    }
    return cpuInfo;
}

// Read all "cpuN ..." lines from /proc/stat into a vector.
// Index 0 = cpu0, etc. Returns false if the file can't be opened.
static bool ReadStat(vector<CoreTimes>& out) {
    ifstream file("/proc/stat");
    if (!file) return false;

    out.clear();
    string line;
    while (getline(file, line)) {
        if (line.rfind("cpu", 0) != 0) continue; // must start with "cpu"
        if (line.size() > 3 && isdigit(line[3])) {
            // "cpu0", "cpu1", ... (skip the aggregate "cpu " line)
            istringstream ss(line);
            string name;
            ss >> name;                       // "cpu0"
            int coreId = stoi(name.substr(3)); // 0
            if (coreId >= (int)out.size()) out.resize(coreId + 1);

            // fields after name: user nice system idle iowait irq softirq steal ...
            long long user, nice, system, idle, iowait, irq, softirq, steal;
            ss >> user >> nice >> system >> idle
               >> iowait >> irq >> softirq >> steal;

            CoreTimes ct;
            ct.idle  = idle + iowait;                      // idle includes iowait
            ct.total = user + nice + system + idle + iowait
                     + irq + softirq + steal;
            out[coreId] = ct;
        }
    }
    return true;
}

CpuUsage GetCpuUsage() {
    CpuUsage result;

    vector<CoreTimes> first, second;
    if (!ReadStat(first)) return result;

    this_thread::sleep_for(chrono::seconds(1));  // the "one sec wait"

    if (!ReadStat(second)) return result;

    result.coreCount = (int)min(first.size(), second.size());
    result.perCore.resize(result.coreCount);

    long long sumTotal1 = 0, sumTotal2 = 0;
    long long sumIdle1  = 0, sumIdle2  = 0;

    for (int i = 0; i < result.coreCount; ++i) {
        long long totalDelta = second[i].total - first[i].total;
        long long idleDelta  = second[i].idle  - first[i].idle;

        double usage = 0.0;
        if (totalDelta > 0)
            usage = 100.0 * (double)(totalDelta - idleDelta) / (double)totalDelta;

        result.perCore[i] = usage;

        sumTotal1 += first[i].total;
        sumTotal2 += second[i].total;
        sumIdle1  += first[i].idle;
        sumIdle2  += second[i].idle;
    }

    long long totalDelta = sumTotal2 - sumTotal1;
    long long idleDelta  = sumIdle2  - sumIdle1;
    if (totalDelta > 0)
        result.overallPercent =
            100.0 * (double)(totalDelta - idleDelta) / (double)totalDelta;

    return result;
}