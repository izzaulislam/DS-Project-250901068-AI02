
#ifndef AIRCRAFTQUEUE_H
#define AIRCRAFTQUEUE_H

#include "Aircraft.h"

class AircraftQueue
{
private:
    Aircraft* arr;
    int capacity;
    int front;
    int rear;
    int size;

    void resize();

public:
    AircraftQueue();
    ~AircraftQueue();

    bool isEmpty();
    bool isFull();

    void enqueue(Aircraft aircraft);
    bool dequeue(Aircraft& removedAircraft);

    bool insertAt(int index, Aircraft aircraft);
    bool deleteAt(int index);

    int search(int aircraftID);
    bool removeByID(int aircraftID);
    bool updateAircraft(Aircraft updatedAircraft);

    void display();
    int getSize();
    long long getMemoryUsage();
};

#endif
