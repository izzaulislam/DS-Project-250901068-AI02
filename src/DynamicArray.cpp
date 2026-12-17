
#include <iostream>
#include "DynamicArray.h"
using namespace std;

DynamicArray::DynamicArray()
{
    capacity = 10;
    size = 0;
    arr = new Aircraft[capacity];
}

DynamicArray::~DynamicArray()
{
    delete[] arr;
}

void DynamicArray::resize()
{
    capacity = capacity * 2;

    Aircraft* newArr = new Aircraft[capacity];

    for (int i = 0; i < size; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;
    arr = newArr;
}

void DynamicArray::insert(Aircraft aircraft)
{
    if (size == capacity)
    {
        resize();
    }

    arr[size] = aircraft;
    size++;
}

bool DynamicArray::insertAt(int index, Aircraft aircraft)
{
    if (index < 0 || index > size)
    {
        return false;
    }

    if (size == capacity)
    {
        resize();
    }

    for (int i = size; i > index; i--)
    {
        arr[i] = arr[i - 1];
    }

    arr[index] = aircraft;
    size++;

    return true;
}

int DynamicArray::search(int aircraftID)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i].aircraftID == aircraftID)
        {
            return i;
        }
    }

    return -1;
}

void DynamicArray::deleteAircraft(int aircraftID)
{
    int index = search(aircraftID);

    if (index == -1)
    {
        cout << "Aircraft not found!" << endl;
        return;
    }

    for (int i = index; i < size - 1; i++)
    {
        arr[i] = arr[i + 1];
    }

    size--;

    cout << "Aircraft deleted successfully!" << endl;
}

bool DynamicArray::updateAircraft(int aircraftID, Aircraft updatedAircraft)
{
    int index = search(aircraftID);

    if (index == -1)
    {
        return false;
    }

    updatedAircraft.aircraftID = aircraftID;
    arr[index] = updatedAircraft;

    return true;
}

void DynamicArray::display()
{
    if (size == 0)
    {
        cout << "No aircraft records available." << endl;
        return;
    }

    for (int i = 0; i < size; i++)
    {
        cout << "\nAircraft ID: " << arr[i].aircraftID;
        cout << "\nAirline: " << arr[i].airline;
        cout << "\nAircraft Type: " << arr[i].aircraftType;
        cout << "\nPriority: " << arr[i].priority;
        cout << "\nArrival Time: " << arr[i].arrivalTime;
        cout << "\nRunway: " << arr[i].runway;
        cout << "\nStatus: " << arr[i].status << endl;
    }
}

int DynamicArray::getSize()
{
    return size;
}
