# University Cafeteria Management System

A C++ console application that manages food orders in a university cafe. Students can place dine-in or takeaway orders, VIP orders are served first, and the system keeps records, loyalty points and a map of the cafe floor.

Built for the **CS2003 Data Structures & Business Applications** semester project.

---

## 1. Project Details

| Item | Details |
|------|---------|
| Course | CS2003 Data Structures & Business Applications |
| Project Title | University Cafeteria Management System |
| Business Domain | Food service / cafe order management |
| Language | C++ |
| Libraries Used | `<iostream>` and `<string>` only |
| Application Type | Console (menu-driven) |

---

## 2. Group Members

| Name | Roll No. |
|------|----------|
|Muhammad | 24I-5007 |
|Abdullah Bin Aamir | 24I-4153 |
|Muhammad Ali | 24I-5019 |


---

## 3. Problem Statement

A busy university cafe has long queues. Normal orders must be served in the order they arrive, but urgent (VIP) orders must jump ahead. The cafe also wants to reward regular students, find the quickest walking route between its stations, and look at its menu and sales quickly. This project solves these problems using core data structures and algorithms.

---

## 4. System Architecture Overview

```
                +---------------------------+
                |   Student places order    |
                +-------------+-------------+
                              |
              +---------------+---------------+
              |                               |
        Normal order                      VIP order
              |                               |
   Singly Linked List Queue              Max-Heap
        (FIFO)                       (highest priority first)
              |                               |
              +---------------+---------------+
                              |
                     "Serve Next Order"
                    (VIP first, then normal)
                              |
                       History Stack
                    (served list + undo)

   Every order is also saved in:
     - Doubly Linked List  -> full log, forward and backward
     - BST                 -> loyalty points, sorted by roll number
     - AVL Tree            -> balanced index of order IDs
```

**How it works**

1. The student enters roll number, name, item, table number (or 0 for takeaway) and order type.
2. A normal order joins the FIFO queue. A VIP order gets a priority from 2 to 10, receives a Rs.20 discount and goes into the max-heap.
3. When the cafe serves an order, the VIP heap is checked first. If it is empty, the normal queue is served.
4. Each served order is pushed on a stack, so the last served order can be undone and returned to its waiting list.
5. Every order is also stored in the order log, the loyalty BST and the AVL index.

---

## 5. Features and Data Structures Used

### Module 1: Linear Structures and Process Queues

| Feature | Data Structure | Why it was chosen |
|---------|----------------|-------------------|
| Cafe menu (10 items) | Dynamic array | The menu size is fixed and items are accessed by position |
| Normal order queue | Singly linked list (FIFO queue) | Orders are added at the rear and served from the front |
| Complete order log | Doubly linked list | Can be shown oldest to newest and newest to oldest |
| Served history and undo | Stack | The last served order is the first one to be undone (LIFO) |

### Module 2: Hierarchical Structures

| Feature | Data Structure | Why it was chosen |
|---------|----------------|-------------------|
| VIP priority orders | Max-Heap (priority queue) | The highest priority order is always at the top |
| Student loyalty points | Binary Search Tree | Students are stored and shown sorted by roll number |
| Order ID index | AVL Tree | Stays balanced, so search stays fast as orders grow |

### Module 3: Network Analysis and Graph Algorithms

The cafe floor is a graph with 5 stations: **Entrance, Order Counter, Kitchen, Pickup Desk, Dining Hall**. It is stored as an **adjacency matrix** with distances in feet.

| Feature | Algorithm |
|---------|-----------|
| Scan all stations | BFS (Breadth First Search) |
| Check cafe flow | DFS (Depth First Search) |
| Fastest path from the entrance to any station | Dijkstra's algorithm |
| Minimum POS / Wi-Fi wiring length | Prim's Minimum Spanning Tree |

### Module 4: Data Processing and Efficiency Benchmarking

| Feature | Algorithm |
|---------|-----------|
| Find a menu item by ID | Linear search and binary search |
| Sort menu by price | Quick sort |
| Benchmark | Bubble sort vs quick sort on 100 items, measured by number of comparisons |
| Total revenue of served orders | Recursion |

Recursion is also used in BST insertion, AVL insertion and quick sort.

---

## 6. Design Decisions (Included and Excluded Topics)

**Included:** at least one topic from each of the four modules was implemented, and most topics were covered.

**Excluded topics and reasons**

| Topic | Reason for exclusion |
|-------|----------------------|
| Bellman-Ford | It is made for graphs with negative distances. Cafe walking distances are always positive, so Dijkstra's algorithm is simpler and faster. |
| Kruskal's algorithm | Our graph is small and dense (every station connects to almost every other one). Prim's algorithm suits this better. |
| B-Tree | B-Trees are designed for data stored on disk. Our data is small and kept in memory, so an AVL tree is enough. |

**Other choices**

- **Floor graph as an adjacency matrix:** with only 5 stations, a matrix is simple and gives instant lookup of any distance.
- **Benchmark by counting comparisons:** this gives the same result on every computer, unlike timing, which changes from machine to machine.

---

## 7. How to Compile and Run

**Requirements:** any C++ compiler (for example g++).

```
g++ main.cpp -o cafe
```

Run on Linux / Mac:

```
./cafe
```

Run on Windows:

```
cafe.exe
```

---

## 8. Main Menu

```
1. View 10-Item Cafe Menu
2. Place New Order (Dine-In / Takeaway)
3. Serve Next Order (VIP First)
4. Waiting Queue, Served History & Undo
5. Student Loyalty (BST) & Order Index (AVL)
6. Cafe Floor Layout & Shortest Path (Graph)
7. Menu Search, Price Sort & Revenue Report
0. Exit
```

---

## 9. Sample Walkthrough

1. Choose **2** and place a normal order for a student.
2. Choose **2** again and place a VIP order with priority 8.
3. Choose **3**. The VIP order is served first, then the normal order.
4. Choose **4**, then **2** to see the served history, or **3** to undo the last served order.
5. Choose **5** to see loyalty points (BST) and the order index (AVL).
6. Choose **6** to see the shortest path, BFS, DFS and the MST.
7. Choose **7** to search the menu, see the sorted menu, the sort benchmark and the revenue.

---

## 10. Repository Contents

```
main.cpp     Complete source code
README.md    Project documentation
```

---

## 11. Credits

Developed by the group members listed in Section 2 as part of the CS2003 course project.
