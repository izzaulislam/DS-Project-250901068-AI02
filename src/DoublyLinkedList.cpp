
#include <iostream>
#include "DoublyLinkedList.h"
using namespace std;

DoublyLinkedList::DoublyLinkedList()
{
    head = NULL;
    tail = NULL;
    size = 0;
}

DoublyLinkedList::~DoublyLinkedList()
{
    DLLNode* current = head;

    while (current != NULL)
    {
        DLLNode* temp = current;
        current = current->next;
        delete temp;
    }
}

void DoublyLinkedList::insert(Aircraft aircraft)
{
    DLLNode* newNode = new DLLNode;

    newNode->aircraft = aircraft;
    newNode->next = NULL;
    newNode->prev = tail;

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }

    size++;
}

bool DoublyLinkedList::insertAt(int index, Aircraft aircraft)
{
    if (index < 0 || index > size)
    {
        return false;
    }

    DLLNode* newNode = new DLLNode;
    newNode->aircraft = aircraft;

    if (index == 0)
    {
        newNode->prev = NULL;
        newNode->next = head;

        if (head != NULL)
        {
            head->prev = newNode;
        }
        else
        {
            tail = newNode;
        }

        head = newNode;
    }
    else if (index == size)
    {
        newNode->next = NULL;
        newNode->prev = tail;

        tail->next = newNode;
        tail = newNode;
    }
    else
    {
        DLLNode* current = head;

        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        newNode->next = current;
        newNode->prev = current->prev;

        current->prev->next = newNode;
        current->prev = newNode;
    }

    size++;

    return true;
}

DLLNode* DoublyLinkedList::search(int aircraftID)
{
    DLLNode* current = head;

    while (current != NULL)
    {
        if (current->aircraft.aircraftID == aircraftID)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

void DoublyLinkedList::deleteAircraft(int aircraftID)
{
    DLLNode* current = search(aircraftID);

    if (current == NULL)
    {
        return;
    }

    if (current == head)
    {
        head = current->next;
    }
    else
    {
        current->prev->next = current->next;
    }

    if (current == tail)
    {
        tail = current->prev;
    }
    else
    {
        current->next->prev = current->prev;
    }

    delete current;
    size--;
}
bool DoublyLinkedList::updateAircraft(int aircraftID, Aircraft updatedAircraft)
{
    DLLNode* current = search(aircraftID);

    if (current == NULL)
    {
        return false;
    }

    updatedAircraft.aircraftID = aircraftID;
    current->aircraft = updatedAircraft;

    return true;
}

void DoublyLinkedList::displayForward()
{
    if (head == NULL)
    {
        cout << "No aircraft records available." << endl;
        return;
    }

    DLLNode* current = head;

    while (current != NULL)
    {
        cout << "\nAircraft ID: " << current->aircraft.aircraftID;
        cout << "\nAirline: " << current->aircraft.airline;
        cout << "\nAircraft Type: " << current->aircraft.aircraftType;
        cout << "\nPriority: " << current->aircraft.priority;
        cout << "\nArrival Time: " << current->aircraft.arrivalTime;
        cout << "\nRunway: " << current->aircraft.runway;
        cout << "\nStatus: " << current->aircraft.status << endl;

        current = current->next;
    }
}

void DoublyLinkedList::displayBackward()
{
    if (tail == NULL)
    {
        cout << "No aircraft records available." << endl;
        return;
    }

    DLLNode* current = tail;

    while (current != NULL)
    {
        cout << "\nAircraft ID: " << current->aircraft.aircraftID;
        cout << "\nAirline: " << current->aircraft.airline;
        cout << "\nAircraft Type: " << current->aircraft.aircraftType;
        cout << "\nPriority: " << current->aircraft.priority;
        cout << "\nArrival Time: " << current->aircraft.arrivalTime;
        cout << "\nRunway: " << current->aircraft.runway;
        cout << "\nStatus: " << current->aircraft.status << endl;

        current = current->prev;
    }
}

int DoublyLinkedList::getSize()
{
    return size;
}
long long DoublyLinkedList::getMemoryUsage()
{
    return size * sizeof(DLLNode);
}