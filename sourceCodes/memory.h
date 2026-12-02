#pragma once 

struct MEMORY {
    int total ;
    int used ; 
    int free ;
    int available ;
};

MEMORY GetMemoryInfo () ;
