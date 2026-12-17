
#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include "Aircraft.h"

struct DLLNode
{
    Aircraft aircraft;
    DLLNode* next;
    DLLNode* prev;
};

class DoublyLinkedList
{
private:
    DLLNode* head;
    DLLNode* tail;
    int size;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void insert(Aircraft aircraft);
    bool insertAt(int index, Aircraft aircraft);

    DLLNode* search(int aircraftID);
    void deleteAircraft(int aircraftID);
    bool updateAircraft(int aircraftID, Aircraft updatedAircraft);

    void displayForward();
    void displayBackward();

    int getSize();
    long long getMemoryUsage();
};

#endif
