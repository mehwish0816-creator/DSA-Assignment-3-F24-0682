# DSA Assignment 3 — Service Management System

**Student Name:** Mehwish
**Roll Number:** F24-0682
**Assigned System:** University Laboratory Printer Queue

## Personalized Parameters

- RR = 82 (last two digits of F24-0682)
- T = 8 (tens digit of RR)
- U = 2 (units digit of RR)
- N = 8 + (82 mod 5) = 10 records
- Priority = ((k x (U + 2) + T) mod 3) + 1

## Assignment Parts

1. **Part 1 — Queue:** singly linked-list queue with enqueue, dequeue, front, isEmpty, and display operations.
2. **Part 2 — Priority Queue:** sorted linked-list priority queue that serves lower priority numbers first, with FIFO order for equal priorities.
3. **Part 3 — Deque:** doubly linked-list deque with insert and delete at both front and rear.
4. **Part 4 — Searching:** linear search and binary search on record IDs, each reporting the number of comparisons.
5. **Part 5 — Diagram:** the diagram and screenshots reside in `Screenshots/`.

## How to Build and Run

```
g++ Assignment3.cpp -o Assignment3
./Assignment3        (Linux/macOS)   or   Assignment3.exe   (Windows)
```

Run the commands from the `Source_Code/` folder.

## Repository Structure

- `Source_Code/` — assignment source code (`Assignment3.cpp`)
- `Screenshots/` — screenshots of the program output (including the diagram)
- `Report/` — assignment report (`Assignment3_Report.pdf`)
- `README.md` — this file
