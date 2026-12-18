#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <chrono>
#include <vector>
#include <iomanip>
#include <windows.h>
#include <psapi.h>

#include "Aircraft.h"
#include "DynamicArray.h"
#include "DoublyLinkedList.h"
#include "AircraftQueue.h"

using namespace std;
using namespace chrono;

long long getPeakRAM()
{
    PROCESS_MEMORY_COUNTERS memoryInfo;

    if (GetProcessMemoryInfo(GetCurrentProcess(),
                             &memoryInfo,
                             sizeof(memoryInfo)))
    {
        return memoryInfo.PeakWorkingSetSize / (1024 * 1024);
    }

    return -1;
}
void printAircraft(Aircraft aircraft)
{
    cout << "\nAircraft ID: " << aircraft.aircraftID;
    cout << "\nAirline: " << aircraft.airline;
    cout << "\nAircraft Type: " << aircraft.aircraftType;
    cout << "\nPriority: " << aircraft.priority;
    cout << "\nArrival Time: " << aircraft.arrivalTime;
    cout << "\nRunway: " << aircraft.runway;
    cout << "\nStatus: " << aircraft.status << endl;
}


Aircraft readAircraft(int id = 0)
{
    Aircraft aircraft;

    if (id == 0)
    {
        cout << "\nEnter Aircraft ID: ";
        cin >> aircraft.aircraftID;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return aircraft;
        }
    }
    else
    {
        aircraft.aircraftID = id;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Airline: ";
    getline(cin, aircraft.airline);

    cout << "Enter Aircraft Type: ";
    getline(cin, aircraft.aircraftType);

    cout << "Enter Priority (1-5): ";
    cin >> aircraft.priority;

    cout << "Enter Arrival Time: ";
    cin >> aircraft.arrivalTime;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Runway: ";
   cin >> aircraft.runway;
    cout << "Enter Status (Waiting/Delayed/Processed): ";
    cin >> aircraft.status;

    return aircraft;
}

bool loadDataset(string filename,
                 DynamicArray& aircraftArray,
                 DoublyLinkedList& aircraftList,
                 AircraftQueue& circularQueue)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "\nCould not open dataset file!\n";
        return false;
    }

    string line;
    getline(file, line);

    int count = 0;

    while (getline(file, line))
    {
        stringstream ss(line);
        string value;
        Aircraft aircraft;

        try
        {
            getline(ss, value, ',');
            aircraft.aircraftID = stoi(value);

            getline(ss, aircraft.airline, ',');
            getline(ss, aircraft.aircraftType, ',');

            getline(ss, value, ',');
            aircraft.priority = stoi(value);

            getline(ss, value, ',');
            aircraft.arrivalTime = stoll(value);

            getline(ss, value, ',');
            aircraft.runway = stoi(value);

            getline(ss, aircraft.status, ',');

            aircraftArray.insert(aircraft);
            aircraftList.insert(aircraft);
            circularQueue.enqueue(aircraft);

            count++;
        }
        catch (...)
        {
            cout << "Skipping an invalid dataset row.\n";
        }
    }

    file.close();

    cout << "\n" << count << " aircraft records loaded successfully!\n";
    cout << "Same initial records loaded into all three structures.\n";

    return true;
}

bool loadBenchmarkRecords(string filename, vector<Aircraft>& records)
{
    ifstream file(filename);

    if (!file.is_open())
        return false;

    string line;
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string value;
        Aircraft aircraft;

        try
        {
            getline(ss, value, ',');
            aircraft.aircraftID = stoi(value);

            getline(ss, aircraft.airline, ',');
            getline(ss, aircraft.aircraftType, ',');

            getline(ss, value, ',');
            aircraft.priority = stoi(value);

            getline(ss, value, ',');
            aircraft.arrivalTime = stoll(value);

            getline(ss, value, ',');
            aircraft.runway = stoi(value);

            getline(ss, aircraft.status, ',');

            records.push_back(aircraft);
        }
        catch (...)
        {
            continue;
        }
    }

    file.close();

    return !records.empty();
}

struct BenchmarkResult
{
    double insertTime = 0;
    double searchTime = 0;
    double updateTime = 0;
    double deleteTime = 0;
    double totalTime = 0;
    long long memory = 0;
};

Aircraft makeExtraAircraft(int id)
{
    Aircraft aircraft;

    aircraft.aircraftID = id;
    aircraft.airline = "BenchmarkAir";
    aircraft.aircraftType = "TestAircraft";
    aircraft.priority = 3;
    aircraft.arrivalTime = 100000;
    aircraft.runway = 1;
    aircraft.status = "Waiting";

    return aircraft;
}

void runBenchmarkForDataset(const string& filename, ofstream& csv)
{
    vector<Aircraft> records;

    cout << "\nLoading: " << filename << endl;

    if (!loadBenchmarkRecords(filename, records))
    {
        cout << "Dataset could not be loaded.\n";
        return;
    }

    int total = static_cast<int>(records.size());

    if (total < 100)
    {
        cout << "Dataset is too small for this benchmark.\n";
        return;
    }

    const int trials = 5;
    

    BenchmarkResult arrayResult;
    BenchmarkResult listResult;
    BenchmarkResult queueResult;

    cout << "Records: " << total << endl;

    for (int trial = 0; trial < trials; trial++)
    {
        DynamicArray array;
        DoublyLinkedList list;
        AircraftQueue queue;

        for (int i = 0; i < total; i++)
        {
            array.insert(records[i]);
            list.insert(records[i]);
            queue.enqueue(records[i]);
        }

        int middle = total / 2;

        vector<int> searchIDs;
        vector<int> deleteIDs;

        for (int i = 0; i < 2500; i++)
        {
            searchIDs.push_back(records[i % total].aircraftID);
            deleteIDs.push_back(records[(total - 1 - i) % total].aircraftID);
        }

        double arrayInsert = 0;
        double listInsert = 0;
        double queueInsert = 0;

        double arraySearch = 0;
        double listSearch = 0;
        double queueSearch = 0;

        double arrayUpdate = 0;
        double listUpdate = 0;
        double queueUpdate = 0;

        double arrayDelete = 0;
        double listDelete = 0;
        double queueDelete = 0;

        for (int i = 0; i < 2500; i++)
        {
            Aircraft extra = makeExtraAircraft(
                1000000 + trial * 10000 + i
            );

            auto start = high_resolution_clock::now();
            array.insertAt(middle, extra);
            auto stop = high_resolution_clock::now();
            arrayInsert += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            list.insertAt(middle, extra);
            stop = high_resolution_clock::now();
            listInsert += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            queue.insertAt(middle, extra);
            stop = high_resolution_clock::now();
            queueInsert += duration<double, milli>(stop - start).count();
        }

        for (int i = 0; i < 2500; i++)
        {
            int id = searchIDs[i];

            auto start = high_resolution_clock::now();
            array.search(id);
            auto stop = high_resolution_clock::now();
            arraySearch += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            list.search(id);
            stop = high_resolution_clock::now();
            listSearch += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            queue.search(id);
            stop = high_resolution_clock::now();
            queueSearch += duration<double, milli>(stop - start).count();
        }

        for (int i = 0; i < 2500; i++)
        {
            int id = records[i % total].aircraftID;

            Aircraft updated = records[i % total];
            updated.priority = (updated.priority % 5) + 1;

            auto start = high_resolution_clock::now();
            array.updateAircraft(id, updated);
            auto stop = high_resolution_clock::now();
            arrayUpdate += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            list.updateAircraft(id, updated);
            stop = high_resolution_clock::now();
            listUpdate += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            queue.updateAircraft(updated);
            stop = high_resolution_clock::now();
            queueUpdate += duration<double, milli>(stop - start).count();
        }

        for (int i = 0; i < 2500; i++)
        {
            int id = deleteIDs[i];

            auto start = high_resolution_clock::now();
            array.deleteAircraft(id);
            auto stop = high_resolution_clock::now();
            arrayDelete += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            list.deleteAircraft(id);
            stop = high_resolution_clock::now();
            listDelete += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            queue.removeByID(id);
            stop = high_resolution_clock::now();
            queueDelete += duration<double, milli>(stop - start).count();
        }

        arrayResult.insertTime += arrayInsert;
        listResult.insertTime += listInsert;
        queueResult.insertTime += queueInsert;

        arrayResult.searchTime += arraySearch;
        listResult.searchTime += listSearch;
        queueResult.searchTime += queueSearch;

        arrayResult.updateTime += arrayUpdate;
        listResult.updateTime += listUpdate;
        queueResult.updateTime += queueUpdate;

        arrayResult.deleteTime += arrayDelete;
        listResult.deleteTime += listDelete;
        queueResult.deleteTime += queueDelete;

        if (trial == trials - 1)
        {
            arrayResult.memory = array.getMemoryUsage();
            listResult.memory = list.getMemoryUsage();
            queueResult.memory = queue.getMemoryUsage();
        }

        cout << "Completed trial " << trial + 1 << " of " << trials << endl;
    }

    arrayResult.insertTime /= trials;
    listResult.insertTime /= trials;
    queueResult.insertTime /= trials;

    arrayResult.searchTime /= trials;
    listResult.searchTime /= trials;
    queueResult.searchTime /= trials;

    arrayResult.updateTime /= trials;
    listResult.updateTime /= trials;
    queueResult.updateTime /= trials;

    arrayResult.deleteTime /= trials;
    listResult.deleteTime /= trials;
    queueResult.deleteTime /= trials;

    arrayResult.totalTime = arrayResult.insertTime +
                            arrayResult.searchTime +
                            arrayResult.updateTime +
                            arrayResult.deleteTime;

    listResult.totalTime = listResult.insertTime +
                           listResult.searchTime +
                           listResult.updateTime +
                           listResult.deleteTime;

    queueResult.totalTime = queueResult.insertTime +
                            queueResult.searchTime +
                            queueResult.updateTime +
                            queueResult.deleteTime;

    cout << fixed << setprecision(4);

    cout << "\n--- AVERAGE BENCHMARK RESULTS ---\n";
    cout << "\nDynamic Array: " << arrayResult.totalTime << " ms";
    cout << "\nDoubly Linked List: " << listResult.totalTime << " ms";
    cout << "\nCircular Queue: " << queueResult.totalTime << " ms\n";

    cout << "\nEstimated allocated storage (bytes):\n";
    cout << "Dynamic Array: " << arrayResult.memory;
    cout << "\nDoubly Linked List: " << listResult.memory;
    cout << "\nCircular Queue: " << queueResult.memory << endl;

    csv << total << ",Dynamic Array,"
        << arrayResult.insertTime << ","
        << arrayResult.searchTime << ","
        << arrayResult.updateTime << ","
        << arrayResult.deleteTime << ","
        << arrayResult.totalTime << ","
        << arrayResult.memory << "\n";

    csv << total << ",Doubly Linked List,"
        << listResult.insertTime << ","
        << listResult.searchTime << ","
        << listResult.updateTime << ","
        << listResult.deleteTime << ","
        << listResult.totalTime << ","
        << listResult.memory << "\n";

    csv << total << ",Circular Queue,"
        << queueResult.insertTime << ","
        << queueResult.searchTime << ","
        << queueResult.updateTime << ","
        << queueResult.deleteTime << ","
        << queueResult.totalTime << ","
        << queueResult.memory << "\n";

    cout << "\nBenchmark results saved for this dataset.\n";
}

void runBenchmark()
{
    ofstream csv("benchmarks/benchmark_results.csv");

    if (!csv.is_open())
    {
        cout << "\nCould not create benchmark CSV file.\n";
        cout << "Check that the benchmarks folder exists.\n";
        return;
    }

    csv << "Records,DataStructure,Insertion_ms,Search_ms,"
        << "Update_ms,Deletion_ms,Total_ms,EstimatedMemory_bytes\n";

    cout << "\n====== PERFORMANCE BENCHMARK ======\n";
    cout << "Each dataset will run 10,000 operations per trial.\n";
    cout << "Five trials will be averaged.\n";

    runBenchmarkForDataset("data/aircraft_10000.csv", csv);
    runBenchmarkForDataset("data/aircraft_25000.csv", csv);
    runBenchmarkForDataset("data/aircraft_50000.csv", csv);
    runBenchmarkForDataset("data/aircraft_100000.csv", csv);
cout << "\nPeak RAM used by AATCS process: "
     << getPeakRAM() << " MB\n";
    csv.close();

    cout << "\n====================================\n";
    cout << "All available benchmark datasets processed.\n";
    cout << "CSV: benchmarks/benchmark_results.csv\n";
    cout << "====================================\n";
}

// DYNAMIC ARRAY MENU

void dynamicArrayMenu(DynamicArray& aircraftArray)
{
    int choice;

    do
    {
        cout << "\n====== DYNAMIC ARRAY ======\n";
        cout << "1. Display Aircraft\n";
        cout << "2. Insert Aircraft\n";
        cout << "3. Search Aircraft\n";
        cout << "4. Update Aircraft\n";
        cout << "5. Delete Aircraft\n";
        cout << "6. Return\n";

       cout << "\nEnter choice: ";
cin >> choice;

if (cin.fail())
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input! Returning to main menu.\n";
    return;
}
        switch (choice)
        {
            case 1:
                aircraftArray.display();
                break;

            case 2:
            {
                int index;
                cout << "Enter insertion index: ";
                cin >> index;

                Aircraft aircraft = readAircraft();

                if (aircraftArray.search(aircraft.aircraftID) != -1)
                {
                    cout << "Duplicate Aircraft ID!\n";
                    break;
                }

                if (aircraftArray.insertAt(index, aircraft))
                    cout << "Aircraft inserted successfully!\n";
                else
                    cout << "Invalid index!\n";

                break;
            }

            case 3:
            {
                int id;
                cout << "Enter Aircraft ID: ";
                cin >> id;

                int index = aircraftArray.search(id);

                if (index != -1)
                    cout << "Aircraft found at index " << index << endl;
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 4:
            {
                int id;
                cout << "Enter Aircraft ID to update: ";
                cin >> id;

                if (aircraftArray.search(id) == -1)
                {
                    cout << "Aircraft not found!\n";
                    break;
                }

                Aircraft updated = readAircraft(id);
                aircraftArray.updateAircraft(id, updated);

                cout << "Aircraft updated successfully!\n";
                break;
            }

            case 5:
            {
                int id;
                cout << "Enter Aircraft ID to delete: ";
                cin >> id;

                if (aircraftArray.search(id) != -1)
                {
                    aircraftArray.deleteAircraft(id);
                    cout << "Aircraft deleted successfully!\n";
                }
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 6:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);
}

// DOUBLY LINKED LIST MENU

void linkedListMenu(DoublyLinkedList& aircraftList)
{
    int choice;

    do
    {
        cout << "\n====== DOUBLY LINKED LIST ======\n";
        cout << "1. Display Forward\n";
        cout << "2. Display Backward\n";
        cout << "3. Insert Aircraft\n";
        cout << "4. Search Aircraft\n";
        cout << "5. Update Aircraft\n";
        cout << "6. Delete Aircraft\n";
        cout << "7. Return\n";

       cout << "\nEnter choice: ";
cin >> choice;

if (cin.fail())
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input! Returning to main menu.\n";
    return;
}

        switch (choice)
        {
            case 1:
                aircraftList.displayForward();
                break;

            case 2:
                aircraftList.displayBackward();
                break;

            case 3:
            {
                int index;
                cout << "Enter insertion index: ";
                cin >> index;

                Aircraft aircraft = readAircraft();

                if (aircraftList.search(aircraft.aircraftID) != NULL)
                {
                    cout << "Duplicate Aircraft ID!\n";
                    break;
                }

                if (aircraftList.insertAt(index, aircraft))
                    cout << "Aircraft inserted successfully!\n";
                else
                    cout << "Invalid index!\n";

                break;
            }

            case 4:
            {
                int id;
                cout << "Enter Aircraft ID: ";
                cin >> id;

                DLLNode* result = aircraftList.search(id);

                if (result != NULL)
                    printAircraft(result->aircraft);
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 5:
            {
                int id;
                cout << "Enter Aircraft ID to update: ";
                cin >> id;

                if (aircraftList.search(id) == NULL)
                {
                    cout << "Aircraft not found!\n";
                    break;
                }

                Aircraft updated = readAircraft(id);
                aircraftList.updateAircraft(id, updated);

                cout << "Aircraft updated successfully!\n";
                break;
            }

            case 6:
            {
                int id;
                cout << "Enter Aircraft ID to delete: ";
                cin >> id;

                if (aircraftList.search(id) != NULL)
                {
                    aircraftList.deleteAircraft(id);
                    cout << "Aircraft deleted successfully!\n";
                }
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 7:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 7);
}

// CIRCULAR ARRAY / QUEUE MENU


void circularQueueMenu(AircraftQueue& circularQueue)
{
    int choice;

    do
    {
        cout << "\n====== CIRCULAR ARRAY / QUEUE ======\n";
        cout << "1. Display Aircraft\n";
        cout << "2. Insert Aircraft at Position\n";
        cout << "3. Search Aircraft\n";
        cout << "4. Update Aircraft\n";
        cout << "5. Delete Aircraft by ID\n";
        cout << "6. Remove Front Aircraft (Dequeue)\n";
        cout << "7. Return\n";

       cout << "\nEnter choice: ";
cin >> choice;

if (cin.fail())
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input! Returning to main menu.\n";
    return;
}
        switch (choice)
        {
            case 1:
                circularQueue.display();
                break;

            case 2:
            {
                int index;
                cout << "Enter insertion index: ";
                cin >> index;

                if (index < 0 || index > circularQueue.getSize())
                {
                    cout << "Invalid index!\n";
                    break;
                }

                Aircraft aircraft = readAircraft();

                if (circularQueue.search(aircraft.aircraftID) != -1)
                {
                    cout << "Duplicate Aircraft ID!\n";
                    break;
                }

                if (circularQueue.insertAt(index, aircraft))
                    cout << "Aircraft inserted successfully!\n";
                else
                    cout << "Insertion failed!\n";

                break;
            }

            case 3:
            {
                int id;
                cout << "Enter Aircraft ID: ";
                cin >> id;

                int index = circularQueue.search(id);

                if (index != -1)
                    cout << "Aircraft found at position " << index << endl;
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 4:
            {
                int id;
                cout << "Enter Aircraft ID to update: ";
                cin >> id;

                int index = circularQueue.search(id);

                if (index == -1)
                {
                    cout << "Aircraft not found!\n";
                    break;
                }

                Aircraft updated = readAircraft(id);
                circularQueue.updateAircraft(updated);

                cout << "Aircraft updated successfully!\n";
                break;
            }

            case 5:
            {
                int id;
                cout << "Enter Aircraft ID to delete: ";
                cin >> id;

                if (circularQueue.removeByID(id))
                    cout << "Aircraft deleted successfully!\n";
                else
                    cout << "Aircraft not found!\n";

                break;
            }

            case 6:
            {
                Aircraft removed;

                if (circularQueue.dequeue(removed))
                {
                    cout << "\nRemoved front aircraft:\n";
                    printAircraft(removed);
                }
                else
                    cout << "\nCircular queue is empty!\n";

                break;
            }

            case 7:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 7);
}

// MAIN PROGRAM

int main()
{
    DynamicArray aircraftArray;
    DoublyLinkedList aircraftList;
    AircraftQueue circularQueue;

    bool datasetLoaded = false;
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       AATCS MANAGEMENT SYSTEM       \n";
        cout << "====================================\n";

        cout << "\n1. Dynamic Array Implementation";
        cout << "\n2. Doubly Linked List Implementation";
        cout << "\n3. Circular Array / Queue Implementation";
        cout << "\n4. Load Aircraft Dataset";
        cout << "\n5. Performance Comparison";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                dynamicArrayMenu(aircraftArray);
                break;

            case 2:
                linkedListMenu(aircraftList);
                break;

            case 3:
                circularQueueMenu(circularQueue);
                break;

            case 4:
            {
                if (datasetLoaded)
                {
                    cout << "Dataset has already been loaded!\n";
                    break;
                }

                string filename;
                cout << "\nEnter dataset filename: ";
                cin >> filename;

                if (loadDataset(filename, aircraftArray,
                                aircraftList, circularQueue))
                    datasetLoaded = true;

                break;
            }

            case 5:
                runBenchmark();
                break;

            case 6:
                cout << "\nExiting AATCS. Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}