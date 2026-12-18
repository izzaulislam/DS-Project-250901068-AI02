
#include <iostream>
#include "AircraftQueue.h"

using namespace std;

AircraftQueue::AircraftQueue()
{
    capacity = 10;
    front = 0;
    rear = -1;
    size = 0;

    arr = new Aircraft[capacity];
}

AircraftQueue::~AircraftQueue()
{
    delete[] arr;
}

bool AircraftQueue::isEmpty()
{
    return size == 0;
}

bool AircraftQueue::isFull()
{
    return size == capacity;
}

void AircraftQueue::resize()
{
    int newCapacity = capacity * 2;
    Aircraft* newArr = new Aircraft[newCapacity];

    for (int i = 0; i < size; i++)
    {
        newArr[i] = arr[(front + i) % capacity];
    }

    delete[] arr;

    arr = newArr;
    capacity = newCapacity;

    front = 0;
    rear = size - 1;
}

void AircraftQueue::enqueue(Aircraft aircraft)
{
    if (isFull())
    {
        resize();
    }

    rear = (front + size) % capacity;
    arr[rear] = aircraft;
    size++;
}

bool AircraftQueue::dequeue(Aircraft& removedAircraft)
{
    if (isEmpty())
    {
        return false;
    }

    removedAircraft = arr[front];

    size--;

    if (size == 0)
    {
        front = 0;
        rear = -1;
    }
    else
    {
        front = (front + 1) % capacity;
    }

    return true;
}

bool AircraftQueue::insertAt(int index, Aircraft aircraft)
{
    if (index < 0 || index > size)
    {
        return false;
    }

    if (isFull())
    {
        resize();
    }

    for (int i = size; i > index; i--)
    {
        arr[(front + i) % capacity] =
            arr[(front + i - 1) % capacity];
    }

    arr[(front + index) % capacity] = aircraft;

    rear = (front + size) % capacity;
    size++;

    return true;
}

bool AircraftQueue::deleteAt(int index)
{
    if (index < 0 || index >= size)
    {
        return false;
    }

    for (int i = index; i < size - 1; i++)
    {
        arr[(front + i) % capacity] =
            arr[(front + i + 1) % capacity];
    }

    size--;

    if (size == 0)
    {
        front = 0;
        rear = -1;
    }
    else
    {
        rear = (front + size - 1) % capacity;
    }

    return true;
}

int AircraftQueue::search(int aircraftID)
{
    for (int i = 0; i < size; i++)
    {
        int index = (front + i) % capacity;

        if (arr[index].aircraftID == aircraftID)
        {
            return i;
        }
    }

    return -1;
}

bool AircraftQueue::removeByID(int aircraftID)
{
    int index = search(aircraftID);

    if (index == -1)
    {
        return false;
    }

    return deleteAt(index);
}

bool AircraftQueue::updateAircraft(Aircraft updatedAircraft)
{
    int index = search(updatedAircraft.aircraftID);

    if (index == -1)
    {
        return false;
    }

    int actualIndex = (front + index) % capacity;
    arr[actualIndex] = updatedAircraft;

    return true;
}

void AircraftQueue::display()
{
    if (isEmpty())
    {
        cout << "\nNo aircraft waiting in the queue.\n";
        return;
    }

    cout << "\nAircraft Waiting in Queue:\n";

    for (int i = 0; i < size; i++)
    {
        int index = (front + i) % capacity;

        cout << "\nAircraft ID: " << arr[index].aircraftID;
        cout << "\nAirline: " << arr[index].airline;
        cout << "\nAircraft Type: " << arr[index].aircraftType;
        cout << "\nPriority: " << arr[index].priority;
        cout << "\nStatus: " << arr[index].status << endl;
    }
}

int AircraftQueue::getSize()
{
    return size;
}

long long AircraftQueue::getMemoryUsage()
{
    return sizeof(Aircraft) * capacity;
}
