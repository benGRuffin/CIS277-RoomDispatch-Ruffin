# CIS-277 Lab: Dispatch the Three Busiest Rooms

## Student

Benjamin Ruffin

## Description

`RoomDispatch.cpp` keeps the help desk's rooms in a hand-written
max-heap stored in a vector:

- `goesFirst` compares two rooms: more open requests first, then the
  earlier location, then the smaller room ID.
- `siftDown` moves a record down until neither child goes before it.
- `buildRoomHeap` sifts down from the last parent back to the root.
- `takeBusiest` removes and returns the root, then repairs the heap.

## How to Compile and Run

Run these from the repository root with a C++23-capable `g++`.

Demo:

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o dispatch
./dispatch
```

My test:

```
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDispatch.cpp -o student_tests
./student_tests
```

Public validator:

```
python validate.py
```

In PowerShell, run the programs as `.\dispatch.exe` and
`.\student_tests.exe`. `CMakeLists.txt` is included so the project also
opens in CLion.

**Demo output:**

```
10 | Library | 9
11 | Cafeteria | 7
52 | Media Center | 6
```

## Trace of the First Dispatch

**The built heap**

```
                        9 Library (10)
                 /                          \
       7 Cafeteria (11)              6 Media Center (52)
         /          \                   /           \
5 Library (31)  2 Computer Lab (24)  3 Tutoring (17)  4 Advising (40)
```

As a vector, the request counts are 9, 7, 6, 5, 2, 3, 4.

**Removing the first room**

| Step | Request counts |
|------|----------------|
| Built heap | 9, 7, 6, 5, 2, 3, 4 |
| Remove 9 and promote the last record (4) | 4, 7, 6, 5, 2, 3 |
| Swap 4 with its higher-priority child, 7 | 7, 4, 6, 5, 2, 3 |
| Swap 4 with its higher-priority child, 5 | 7, 5, 6, 4, 2, 3 |

The 4 is now a leaf, so the repair is finished.

**Which room does the new root represent?** Cafeteria, room 11, with 7
open requests.

**What happened to the removed record?** `takeBusiest` first saved the
whole Library 10 record in a local variable. It then moved the last
record, Advising 40, into the root position and called `pop_back`, which
shrank the vector from seven records to six. Library 10 no longer appears
because its position was filled by Advising and the leftover last position
was removed. The saved record was returned to the caller, so the desk
still has its ID, location, and request count.

## My Test (`tests/student_tests.cpp`)

Five rooms tied at 4 requests, plus one busier room and one idle room.

**Expected dispatch order, written before running the test:**

| Order | ID | Location | Requests | Reason |
|-------|----|----------|----------|--------|
| 1 | 21 | Bookstore | 8 | Highest count |
| 2 | 0 | (empty) | 4 | Tied at 4, and an empty name sorts first |
| 3 | 30 | Gym | 4 | `G` comes before `L` |
| 4 | 5 | Library | 4 | Same name as 12, smaller ID |
| 5 | 12 | Library | 4 | Same name as 5, larger ID |
| 6 | 9 | gym | 4 | Lowercase sorts after every capital letter |
| 7 | 3 | Theater | 0 | Lowest count |

The test also checks that the heap is still valid and one record smaller
after every dispatch, and that taking from the empty heap returns
`std::nullopt`.

**Actual result:** all seven rooms came out in the expected order, the heap was
valid after every dispatch, and the empty heap returned `std::nullopt`.

## Validator Result

9 of 9 public checks passed (GCC 13.1.0 on Windows 11, no warnings).

```
PASS empty
PASS one room, zero requests
PASS two rooms
PASS lecture example, stop after three
PASS lecture example, drain the heap
PASS ties by location and numeric ID
PASS left child only during repair
PASS already heap ordered, build only
PASS unsigned boundary values
9/9 checks passed
```

## Why Serving Three Rooms Can Use Fewer Operations

Building the heap takes O(n) comparisons and each of the three dispatches
takes only O(log n), so for a large directory the total stays O(n), while
sorting puts every room in order and takes O(n log n) comparisons in the
worst case.
