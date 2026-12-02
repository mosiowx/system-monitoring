#include "cpu.h"
#include "memory.h"
#include "disk.h"
#include "distro.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
using namespace std;

void ShowBar(double percentage) {
    const int width = 25;
    int filled = static_cast<int>(percentage / 100.0 * width);

    std::cout << " [";

    for (int i = 0; i < width; i++) {
        if (i < filled)
            std::cout << '#';
        else
            std::cout << '-'; }

cout << "] " << percentage << "%\n";
}

int main(){
    while (true) {
        CPU c = GetCpuInfo();
        MEMORY m = GetMemoryInfo();
        CpuUsage u = GetCpuUsage();
        DiskSpace ds = GetDiskSpace("/");
        DiskIO dio = GetDiskIO(); 
        Distro distro = GetDistroInfo();

        double Ghz = c.Mhz / 1000.0 ;
        double usedMemory = (static_cast<double>(m.used) / m.total * 100.0);
        double AvailableMemory = (static_cast<double>(m.available) / m.total * 100);

        cout << "\033[2J\033[H";
        cout << " ==================== CPU ==================== \n" << endl;
        cout << "CPU Model : " << c.model << endl ;
        cout << "CPU Cores : " << c.cores << endl ;
        cout << "CPU Ghz : "  << Ghz << endl ;
        cout << "overall Cpu Usage (all cores) : ";
        ShowBar(u.overallPercent);
        cout << "\n";
        cout << "----------------------------------------------------\n" ;
        cout << " ==================== MEMORY ==================== \n" << endl;
        cout << "Total memory : " <<m.total/1048576.0 << " GB  " << fixed << setprecision(2);
        ShowBar(100);
        cout << "Availabe memory : " << m.available/1048576.0 << " GB  " << fixed << setprecision(2);
        ShowBar(AvailableMemory);
        cout << "used memory : " << m.used/1048576.0 << " GB  " << fixed << setprecision(2);
        ShowBar(usedMemory);

        cout << "\n ==================== DISK ====================\n\n";
        if (ds.ok) {
            cout << "Mount /   : " << fixed << setprecision(1)
            << ds.usedGB << " / " << ds.totalGB << " GB used  ";
            ShowBar(ds.usedPercent); }
        else {
            cout << "Disk space: unavailable\n";}

        if (dio.ok){
            cout << "Read      : " << fixed << setprecision(1)
            << dio.readMBps << " MB/s\n";
            cout << "Write     : " << fixed << setprecision(1)
            << dio.writeMBps << " MB/s\n"; }

        cout << "\n ==================== SYSTEM ====================\n\n";
        if (distro.ok) {
            cout << "Distro    : " << distro.prettyName << "\n";
        if (!distro.idLike.empty())
            cout << "Based on  : " << distro.idLike << "\n";} 
        else {
            cout << "Distro    : unknown\n";}
    
        this_thread::sleep_for(chrono::seconds(1));
    }
    return 0 ;
}