#include "disk.h"
#include <sys/statvfs.h>      // statvfs
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>

static const double GB = 1024.0 * 1024.0 * 1024.0;
static const double MB = 1024.0 * 1024.0;

// ---------- 1. Space via statvfs ----------
DiskSpace GetDiskSpace(const std::string& mountPoint) {
    DiskSpace d;
    struct statvfs vfs;
    if (statvfs(mountPoint.c_str(), &vfs) != 0)
        return d;                      // couldn't stat (bad mount point, etc.)

    // f_bsize = block size, f_blocks = total blocks, f_bfree = free blocks,
    // f_bavail = blocks available to non-root users.
    unsigned long long totalBytes = (unsigned long long)vfs.f_blocks * vfs.f_frsize;
    unsigned long long freeBytes  = (unsigned long long)vfs.f_bfree  * vfs.f_frsize;
    unsigned long long availBytes = (unsigned long long)vfs.f_bavail * vfs.f_frsize;
    unsigned long long usedBytes  = totalBytes - freeBytes;

    d.ok      = true;
    d.totalGB = totalBytes / GB;
    d.usedGB  = usedBytes  / GB;
    d.freeGB  = availBytes / GB;
    d.usedPercent = (totalBytes > 0)
                  ? (double)usedBytes / (double)totalBytes * 100.0
                  : 0.0;
    return d;
}

// ---------- 2. Activity via /proc/diskstats ----------
// Read total sectors read/written across physical disks.
// Sector size = 512 bytes (standard assumption for diskstats).
static bool ReadDiskStats(unsigned long long& sectorsRead,
                          unsigned long long& sectorsWritten) {
    std::ifstream file("/proc/diskstats");
    if (!file) return false;

    sectorsRead = sectorsWritten = 0;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        int major, minor;
        std::string name;
        unsigned long long readsCompleted, readsMerged, sectorsRd,
                           msReading, writesCompleted, writesMerged, sectorsWr;
        ss >> major >> minor >> name;
        ss >> readsCompleted >> readsMerged >> sectorsRd >> msReading;
        ss >> writesCompleted >> writesMerged >> sectorsWr;

        // Count only whole physical disks (sda, nvme0n1), skip partitions
        // (sda1, nvme0n1p1) and loop/ram devices.
        bool isPartition =
            (!name.empty() && isdigit(name.back())) ||
            name.rfind("loop", 0) == 0 ||
            name.rfind("ram",  0) == 0;
        if (isPartition) continue;

        sectorsRead    += sectorsRd;
        sectorsWritten += sectorsWr;
    }
    return true;
}

DiskIO GetDiskIO() {
    DiskIO io;
    unsigned long long r1, w1, r2, w2;
    if (!ReadDiskStats(r1, w1)) return io;

    std::this_thread::sleep_for(std::chrono::seconds(1));   // wait 1s

    if (!ReadDiskStats(r2, w2)) return io;

    // delta sectors -> bytes -> MB/s (over ~1 second)
    double readBytes  = (double)(r2 - r1) * 512.0;
    double writeBytes = (double)(w2 - w1) * 512.0;

    io.ok        = true;
    io.readMBps  = readBytes  / MB;
    io.writeMBps = writeBytes / MB;
    return io;
}