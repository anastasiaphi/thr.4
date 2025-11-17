#pragma once

#include <shared_mutex>
#include <string>
using namespace std;
class Data {
private:
    static const int FIELD_COUNT = 2;  
    int fields[FIELD_COUNT];
    mutable shared_mutex mtx[FIELD_COUNT]; 

public:
    Data();    
    int read(int index);
    void write(int index, int value);
    operator string() const;
};


