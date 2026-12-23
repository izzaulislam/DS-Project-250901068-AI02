
#include <iostream>
#include "src/DynamicArray.h"
#include "src/DoublyLinkedList.h"
#include "src/AircraftQueue.h"
using namespace std;

Aircraft createAircraft(int id)
{
    Aircraft a;

    a.aircraftID = id;
    a.airline = "PIA";
    a.aircraftType = "Boeing 777";
    a.priority = 1;
    a.arrivalTime = 1734500000;
    a.runway = 1;
    a.status = "Waiting";

    return a;
}

int main()
{
    DynamicArray array;
    DoublyLinkedList list;
    AircraftQueue queue;

    cout << "\n--- DYNAMIC ARRAY TEST ---\n";

    array.insert(createAircraft(101));
    array.insert(createAircraft(102));
    array.insert(createAircraft(103));

    array.insertAt(1, createAircraft(150));
    array.display();
    array.deleteAircraft(150);
    array.display();

    cout << "\n--- LINKED LIST TEST ---\n";

    list.insert(createAircraft(101));
    list.insert(createAircraft(102));
    list.insert(createAircraft(103));

    list.insertAt(1, createAircraft(150));
    list.displayForward();
    list.deleteAircraft(150);
    list.displayForward();

    cout << "\n--- SEARCH TEST ---\n";

    int arrayResult = array.search(102);

    if (arrayResult != -1)
    {
        cout << "Array: Aircraft 102 found at index "
             << arrayResult << endl;
    }
    else
    {
        cout << "Array: Aircraft not found!" << endl;
    }

    if (list.search(102) != NULL)
    {
        cout << "Linked List: Aircraft 102 found!" << endl;
    }
    else
    {
        cout << "Linked List: Aircraft not found!" << endl;
    }

    cout << "\n--- UPDATE TEST ---\n";

    Aircraft updated = createAircraft(102);
    updated.airline = "Emirates";
    updated.aircraftType = "Airbus A350";
    updated.status = "Delayed";

    if (array.updateAircraft(102, updated))
    {
        cout << "Array: Aircraft updated!" << endl;
    }

    if (list.updateAircraft(102, updated))
    {
        cout << "Linked List: Aircraft updated!" << endl;
    }

    cout << "\nUpdated Array Record:\n";
    array.display();

    cout << "\nUpdated Linked List Records:\n";
    list.displayForward();

    cout << "\n--- LINKED LIST BACKWARD TEST ---\n";

    list.displayBackward();

    cout << "\n--- HEAD AND TAIL DELETION TEST ---\n";

    DoublyLinkedList testList;

    testList.insert(createAircraft(401));
    testList.insert(createAircraft(402));
    testList.insert(createAircraft(403));

    testList.deleteAircraft(401);

    cout << "\nAfter deleting head:\n";
    testList.displayForward();

    cout << "\n--- EMPTY LIST DELETION TEST ---\n";

    testList.deleteAircraft(402);
    testList.deleteAircraft(402);
    testList.displayForward();

    testList.deleteAircraft(403);

    cout << "\nAfter deleting tail:\n";
    testList.displayForward();

    cout << "\n--- EMPTY QUEUE TEST ---\n";

    AircraftQueue emptyQueue;
    Aircraft emptyAircraft;

    emptyQueue.dequeue(emptyAircraft);
    emptyQueue.display();

    cout << "\n--- CIRCULAR QUEUE TEST ---\n";

    queue.enqueue(createAircraft(201));
    queue.enqueue(createAircraft(202));
    queue.enqueue(createAircraft(203));

    queue.display();

    Aircraft removed;

    if (queue.dequeue(removed))
    {
        cout << "\nProcessed Aircraft ID: "
             << removed.aircraftID << endl;
    }

    queue.display();

    cout << "\n--- CIRCULAR QUEUE WRAPAROUND TEST ---\n";

    AircraftQueue testQueue;

    for (int i = 301; i <= 310; i++)
    {
        testQueue.enqueue(createAircraft(i));
    }

    Aircraft removedAircraft;

    testQueue.dequeue(removedAircraft);
    testQueue.dequeue(removedAircraft);

    cout << "\nAdding aircraft after dequeue:\n";

    testQueue.enqueue(createAircraft(311));
    testQueue.enqueue(createAircraft(312));

    testQueue.display();

    cout << "\n--- VALIDATION TESTS ---\n";

    cout << "\nSearching for aircraft 999:\n";

    if (array.search(999) == -1)
    {
        cout << "Array: Missing aircraft handled correctly!" << endl;
    }

    if (list.search(999) == NULL)
    {
        cout << "Linked List: Missing aircraft handled correctly!" << endl;
    }

    cout << "\nUpdating missing aircraft:\n";

    if (!array.updateAircraft(999, createAircraft(999)))
    {
        cout << "Array: Missing aircraft update rejected!" << endl;
    }

    if (!list.updateAircraft(999, createAircraft(999)))
    {
        cout << "Linked List: Missing aircraft update rejected!" << endl;
    }

    cout << "\nDeleting missing aircraft:\n";

    array.deleteAircraft(999);
    list.deleteAircraft(999);

    cout << "\n--- QUEUE RESIZING TEST ---\n";

    AircraftQueue resizeQueue;

    for (int i = 501; i <= 510; i++)
    {
        resizeQueue.enqueue(createAircraft(i));
    }

    cout << "\nQueue size before resizing: "
         << resizeQueue.getSize() << endl;

    resizeQueue.enqueue(createAircraft(511));

    cout << "\nQueue size after resizing: "
         << resizeQueue.getSize() << endl;

    cout << "\nChecking FIFO order after resizing:\n";

    Aircraft firstAircraft;

    resizeQueue.dequeue(firstAircraft);

    if (firstAircraft.aircraftID == 501)
    {
        cout << "FIFO order maintained after resizing!" << endl;
    }

    cout << "\n--- QUEUE POSITIONAL OPERATIONS TEST ---\n";

    AircraftQueue positionQueue;

    positionQueue.enqueue(createAircraft(601));
    positionQueue.enqueue(createAircraft(602));
    positionQueue.enqueue(createAircraft(603));

    positionQueue.insertAt(1, createAircraft(650));

    cout << "\nQueue size after insertion: "
         << positionQueue.getSize() << endl;

    if (positionQueue.search(650) == 1)
    {
        cout << "Queue positional insertion successful!" << endl;
    }

    positionQueue.deleteAt(1);

    if (positionQueue.search(650) == -1)
    {
        cout << "Queue positional deletion successful!" << endl;
    }

    cout << "\nFinal queue size: "
         << positionQueue.getSize() << endl;

    cout << "\n--- DYNAMIC ARRAY BOUNDARY TEST ---\n";

    DynamicArray boundaryArray;

    if (boundaryArray.insertAt(0, createAircraft(701)))
    {
        cout << "Insertion at index 0 successful!" << endl;
    }

    if (!boundaryArray.insertAt(-1, createAircraft(702)))
    {
        cout << "Negative index rejected!" << endl;
    }

    if (!boundaryArray.insertAt(2, createAircraft(703)))
    {
        cout << "Index greater than size rejected!" << endl;
    }

    cout << "\nFinal array size: "
         << boundaryArray.getSize() << endl;
cout << "\n--- LINKED LIST BOUNDARY TEST ---\n";

DoublyLinkedList boundaryList;

if (boundaryList.insertAt(0, createAircraft(801)))
{
    cout << "Insertion at index 0 successful!" << endl;
}

if (!boundaryList.insertAt(-1, createAircraft(802)))
{
    cout << "Negative index rejected!" << endl;
}

if (!boundaryList.insertAt(2, createAircraft(803)))
{
    cout << "Index greater than size rejected!" << endl;
}

cout << "\nFinal linked list size: "
     << boundaryList.getSize() << endl;
    return 0;
}
