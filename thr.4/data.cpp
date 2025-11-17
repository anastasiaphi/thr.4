#include "data.h"
#include <sstream>
#include <mutex>


Data::Data() {
    fields[0] = 0;
    fields[1] = 0;
}
int Data::read(int index) {   
   shared_lock<shared_mutex> lock(mtx[index]);
    return fields[index];
}
void Data::write(int index, int value) {
    unique_lock<shared_mutex> lock(mtx[index]);
    fields[index] = value;
}
Data::operator string() const {

    shared_lock<shared_mutex> lock0(mtx[0]);
   shared_lock<shared_mutex> lock1(mtx[1]);

   return "[" + to_string(fields[0]) + ", " + to_string(fields[1]) + "]";
    
}
