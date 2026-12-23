# AATCS
## Aircraft Allocation and Tracking Control System

### 1. Project Overview

AATCS is a C++17-based aircraft management system developed to manage aircraft records and compare the performance of different data structures.

The project focuses on efficient insertion, searching, updating, deletion, retrieval, and FIFO aircraft processing.

### 2. Problem Statement

Managing large numbers of aircraft records requires efficient data storage and retrieval. Different data structures have different advantages and limitations.

This project implements and compares three data structures using identical aircraft datasets and operations to evaluate their performance and scalability.

### 3. Data Structures Implemented

**1. Dynamic Array**
- Stores aircraft records in a dynamically allocated array.
- Supports insertion, searching, updating, and deletion.
- Uses shifting for positional insertion and deletion.

**2. Doubly Linked List**
- Stores aircraft records in connected nodes.
- Supports forward and backward traversal.
- Supports insertion, searching, updating, and deletion.

**3. Circular Array Queue**
- Uses front and rear positions with circular indexing.
- Supports FIFO aircraft processing.
- Reuses available array positions through circular movement.

### 4. Main Features

- Insert aircraft at a specified position.
- Search aircraft by ID.
- Update existing aircraft records.
- Delete aircraft records.
- Display aircraft records.
- Traverse the doubly linked list in both directions.
- Process aircraft using FIFO queue operations.
- Load aircraft datasets from CSV files.
- Compare data structure performance.

### 5. Datasets

The project includes four datasets:

- 10,000 aircraft records
- 25,000 aircraft records
- 50,000 aircraft records
- 100,000 aircraft records

Datasets are stored in the `data/` directory.

### 6. Benchmarking

The project evaluates:

- Insertion time
- Searching time
- Updating time
- Deletion time
- Total execution time
- Estimated memory usage

Benchmark results are stored in `benchmarks/benchmark_results.csv`.

Performance analysis and graphs are available in the `report/` directory.

### 7. Technologies Used

- C++17
- GNU G++ compiler (MSYS2 UCRT64)
- Git and GitHub
- CSV datasets
- Python for dataset generation and graphs

### 8. Project Structure

```text
AATCS/
├── src/
├── data/
├── data_scripts/
├── benchmarks/
├── report/
│   └── graphs/
├── test_structures.cpp
├── README.md
└── .gitignore
```

### 9. Build and Execution

Open PowerShell in the project directory.

Compile the project:

```powershell
g++ -std=c++17 -Wall -Wextra src/main.cpp src/DynamicArray.cpp src/DoublyLinkedList.cpp src/AircraftQueue.cpp -o AATCS.exe
```

Run the program:

```powershell
.\AATCS.exe
```

### 10. Testing

The project includes a separate test program to validate the implemented data structures.

The tests cover:

- Dynamic Array insertion, deletion, searching, and updating.
- Dynamic Array boundary conditions and invalid indexes.
- Doubly Linked List forward and backward traversal.
- Linked List head, tail, and empty-list operations.
- Circular Queue FIFO processing and wraparound.
- Circular Queue dynamic resizing.
- Positional insertion and deletion.
- Handling of missing aircraft records.

Compile the test program:

```powershell
g++ -std=c++17 test_structures.cpp src/DynamicArray.cpp src/DoublyLinkedList.cpp src/AircraftQueue.cpp -o test_structures.exe
```

Run the tests:

```powershell
.\test_structures.exe
```

### 11. Author

DSA Semester Project