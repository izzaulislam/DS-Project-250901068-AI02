
#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <string>
using namespace std;

struct Aircraft
{
    int aircraftID;
    string airline;
    string aircraftType;
    int priority;
    long long arrivalTime;
    int runway;
    string status;
};

#endif
