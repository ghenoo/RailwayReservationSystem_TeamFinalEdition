# 🚆 Railway Reservation System (Data Structures Project)

> **A complete C++ console-based Railway Reservation System built using manual data structures without STL containers.**

## Project Structure

```text
.
├── include/
│   ├── common.h                  # Shared structs (Passenger, Train, Ticket, BookingLog, HistoryNode) & enums
│   ├── InputUtils.h              # Safe console input validation helpers
│   ├── PassengerList.h           # 1. Singly Linked List (+ nested per-passenger history)
│   ├── TicketHashTable.h         # 2. Hash Table with Separate Chaining (ticket ID lookup)
│   ├── TrainScheduleList.h       # 3. Doubly Linked List (train schedules & relinking Insertion Sort)
│   ├── StationLoop.h             # 4. Circular Linked List (cyclic stops per train)
│   ├── TicketQueue.h             # 5. FIFO Linked Queue (waiting list & same-train promotion)
│   ├── BookingHistoryStack.h     # 6. LIFO Linked Stack (recent operations & undo)
│   ├── BookingController.h       # Transaction coordinator (reserve, cancel, auto-promote, undo)
│   ├── TrainAVLIndex.h           # 7. Self-Balancing AVL Tree (train number index, LL/RR/LR/RL rotations)
│   └── RailwayReservationSystem.h # Menu-driven CLI & system orchestrator
├── src/
│   ├── main.cpp                  # Entry point
│   ├── InputUtils.cpp
│   ├── PassengerList.cpp
│   ├── TicketHashTable.cpp
│   ├── TrainScheduleList.cpp
│   ├── StationLoop.cpp
│   ├── TicketQueue.cpp
│   ├── BookingHistoryStack.cpp
│   ├── BookingController.cpp
│   ├── TrainAVLIndex.cpp
│   └── RailwayReservationSystem.cpp
├── tests/
│   ├── test_module1.cpp          # Unit tests for PassengerList & TicketHashTable
│   ├── test_module2.cpp          # Unit tests for TrainScheduleList & StationLoop
│   ├── test_module3.cpp          # Unit tests for TicketQueue, BookingHistoryStack & BookingController
│   └── test_module4.cpp          # Unit tests for TrainAVLIndex
├── docs/
│   ├── Railway_Reservation_Presentation.pdf  # Project presentation slides
│   └── Project_Report.pdf        # Data structure rationale, complexity analysis & test results
├── build.ps1                     # Build script
├── test.ps1                      # Module test runner script
└── README.md
```
---


---


## 📌 Quick Access Dashboard

| Item | Direct Link (Open in Browser) | Description |
| :--- | :--- | :--- |
| 📊 **Presentation** | [Open Presentation (PDF)](docs/Railway_Reservation_System.pdf) | Full 15-slide presentation & architecture |
| 📄 **Project Report** | [Open Final Report (PDF)](docs/Railway_Reservation_System_Project_Report.pdf) | Complete documentation, Big-O & test screenshots |
| 🎥 **Demo Video** | [Watch 4-Min Live Demo]([#demo-video](https://drive.google.com/file/d/1q58vpE1_kveCx0UCXqxu7d9c2fRNTPup/view?usp=sharing)) | End-to-end execution walkthrough |
| 💻 **Source Code** | [`src/`](src) & [`include/`](include) | Modular C++ implementation (4 Modules) |
| 🧪 **Unit Tests** | [`tests/`](tests) | Automated verification tests for each module |

---


## 🏗️ System Architecture & Modules
- **Module 1 (Passengers & Tickets):** Singly Linked List (`PassengerList`) & Hash Table with Chaining (`TicketHashTable`)
- **Module 2 (Schedules & Stops):** Doubly Linked List (`TrainScheduleList`) & Circular Linked List (`StationLoop`)
- **Module 3 (Booking & Waiting):** FIFO Queue (`TicketQueue`), LIFO Stack (`BookingHistoryStack`) & `BookingController`
- **Module 4 (Indexing):** Self-Balancing AVL Tree (`TrainAVLIndex`)

---

## 2. Time Complexity (n = number of items)

| # | Operation | Structure | Complexity | Explanation |
|---|---|---|---|---|
| 1 | Search train by number | AVL | O(log n) | Height is at most ~1.44 log2(n). |
| 2 | Insert train | AVL | O(log n) | Descend O(log n); at most 2 rotations, each O(1). |
| 3 | Lookup ticket | Hash Table | O(1) average, O(n) worst | Worst case: all keys in one chain. |
| 4 | Enqueue / dequeue | Queue | O(1) | Front and rear pointers. |
| 5 | Push / pop / peek | Stack | O(1) | Only the top node is touched. |
| 6 | Find passenger by ID | Singly LL | O(n) | Linear scan. |
| 7 | Insert into sorted schedule | Doubly LL | O(n) | Find position by scanning. |
| 8 | Binary search by time | Sorted array | O(log n) | Building the array first costs O(n). |
| 9 | Fewest-stops route | BFS | O(V + E) | Each vertex/edge visited once. |
| 10 | Promote waiting ticket of a train | Queue | O(n) | Scan for first ticket of that train.|
| 11 |  Circular traversal of k stops | Circular LL | O(k) | Wraps around without special cases.|


---
## ⚙️ How to Compile & Run
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o railway_app
./railway_app
