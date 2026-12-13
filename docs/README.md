# 🚆 Railway Reservation System (Data Structures Project)

> **A complete C++ console-based Railway Reservation System built using manual data structures without STL containers.**

---

## 📌 Quick Access Dashboard

| Item | Direct Link (Open in Browser) | Description |
| :--- | :--- | :--- |
| 📊 **Presentation** | [Open Presentation (PDF)](./docs/Railway_Reservation_Presentation.pdf) | Full 15-slide presentation & architecture |
| 📄 **Project Report** | [Open Final Report (PDF)](./docs/Project_Report.pdf) | Complete documentation, Big-O & test screenshots |
| 🎥 **Demo Video** | [Watch 4-Min Live Demo](#demo-video) | End-to-end execution walkthrough |
| 💻 **Source Code** | [`src/`](./src) & [`include/`](./include) | Modular C++ implementation (4 Modules) |
| 🧪 **Unit Tests** | [`tests/`](./tests) | Automated verification tests for each module |

---

## 🎥 Demo Video
<!-- اسحب ملف الـ MP4 هنا مباشرة ليظهر كفيديو مدمج -->

---

## 🏗️ System Architecture & Modules
- **Module 1 (Passengers & Tickets):** Singly Linked List (`PassengerList`) & Hash Table with Chaining (`TicketHashTable`)
- **Module 2 (Schedules & Stops):** Doubly Linked List (`TrainScheduleList`) & Circular Linked List (`StationLoop`)
- **Module 3 (Booking & Waiting):** FIFO Queue (`TicketQueue`), LIFO Stack (`BookingHistoryStack`) & `BookingController`
- **Module 4 (Indexing):** Self-Balancing AVL Tree (`TrainAVLIndex`)

## ⚙️ How to Compile & Run
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o railway_app
./railway_app
