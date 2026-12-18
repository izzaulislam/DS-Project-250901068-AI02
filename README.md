# AATCS
## Aircraft Allocation and Tracking Control System

### Project Overview
AATCS is a C++17-based Aircraft Management System developed to manage aircraft records and compare the performance of different data structures.

The project focuses on efficient insertion, searching, updating, deletion, and retrieval of aircraft records.

### Data Structures
This project implements and compares:

1. Dynamic Array
2. Doubly Linked List
3. Circular Array Queue

### Main Features
- Insert aircraft at a specified position
- Search aircraft by ID
- Update aircraft records
- Delete aircraft records
- Display aircraft records
- Forward and backward traversal in the Doubly Linked List
- Remove front aircraft using queue dequeue
- Load aircraft datasets from CSV files
- Compare data structure performance

### Dataset Sizes
The project includes four datasets:

- 10,000 records
- 25,000 records
- 50,000 records
- 100,000 records

### Benchmarking
The system compares:

- Insertion time
- Search time
- Update time
- Deletion time
- Total execution time
- Estimated memory usage

Benchmark results are saved in:

`benchmarks/benchmark_results.csv`

Performance graphs and analysis are stored in the `report/` folder.

### Technologies
- C++17
- GNU G++ Compiler
- Git and GitHub
- CSV datasets

### Project Structure
- `src/` – Source code and header files
- `data/` – Aircraft datasets
- `data_scripts/` – Dataset generator
- `benchmarks/` – Benchmark results
- `report/` – Performance analysis and graphs

### Build and Execution

Compile the project from the main project directory:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp src/DynamicArray.cpp src/DoublyLinkedList.cpp src/AircraftQueue.cpp -o AATCS.exe
```

Run on Windows PowerShell:

```powershell
.\AATCS.exe
```

### Author
DSA Semester Project