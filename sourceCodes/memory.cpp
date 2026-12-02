#include "memory.h"
#include <fstream>
#include <string>

using namespace std;

MEMORY GetMemoryInfo() {
    MEMORY MemoryInfo;
    MemoryInfo.free = 0 ;
    MemoryInfo.total = 0 ;
    MemoryInfo.used = 0 ;
    std::fstream file ;
    std::string line ;

    file.open("/proc/meminfo", ios::in);

    while(getline(file, line)){
        if(line.find("MemTotal") == 0){
            size_t pos = line.find(':');
            MemoryInfo.total = stod(line.substr(pos+4)); } 
        
        if(line.find("MemFree") == 0){
            size_t pos = line.find(':');
            MemoryInfo.free = std::stod(line.substr(pos+2)); }

        if(line.find("MemAvailable") == 0){
            size_t pos = line.find(':');
            MemoryInfo.available = stod(line.substr(pos+2));} }
        
        file.close();
        MemoryInfo.used = MemoryInfo.total - MemoryInfo.available ;

    return MemoryInfo ;
}