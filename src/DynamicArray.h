
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include "Aircraft.h"

class DynamicArray
{
private:
    Aircraft* arr;
    int capacity;
    int size;
  

    void resize();

public:
 
    DynamicArray();
    ~DynamicArray();
     long long getMemoryUsage();

    void insert(Aircraft aircraft);
    bool insertAt(int index, Aircraft aircraft);

    int search(int aircraftID);
    void deleteAircraft(int aircraftID);
    bool updateAircraft(int aircraftID, Aircraft updatedAircraft);

    void display();
    int getSize();
};

#endif
