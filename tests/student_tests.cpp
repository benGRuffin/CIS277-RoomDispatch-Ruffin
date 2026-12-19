#include "RoomDispatch.h"

#include <cstddef>
#include <iostream>
#include <optional>
#include <vector>

// True if a must be dispatched before b.
bool hasPriority(const RoomLoad& a, const RoomLoad& b)
{
    if (a.openRequests != b.openRequests)
    {
        return a.openRequests > b.openRequests;
    }
    if (a.room.location != b.room.location)
    {
        return a.room.location < b.room.location;
    }
    return a.room.id < b.room.id;
}

// True if no child goes before its parent.
bool isValidHeap(const std::vector<RoomLoad>& heap)
{
    for (std::size_t child = 1; child < heap.size(); ++child)
    {
        if (hasPriority(heap[child], heap[(child - 1) / 2]))
        {
            return false;
        }
    }
    return true;
}

bool sameRoom(const RoomLoad& a, const RoomLoad& b)
{
    return a.room.id == b.room.id && a.room.location == b.room.location
        && a.openRequests == b.openRequests;
}

void printRoom(const RoomLoad& load)
{
    std::cout << load.room.id << " | \"" << load.room.location << "\" | "
              << load.openRequests;
}

int main()
{
    std::vector<RoomLoad> heap =
    {
        {{30, "Gym"}, 4},
        {{12, "Library"}, 4},
        {{3, "Theater"}, 0},
        {{9, "gym"}, 4},
        {{0, ""}, 4},
        {{5, "Library"}, 4},
        {{21, "Bookstore"}, 8}
    };

    // Count first, then location, then room ID.
    const std::vector<RoomLoad> expected =
    {
        {{21, "Bookstore"}, 8},
        {{0, ""}, 4},
        {{30, "Gym"}, 4},
        {{5, "Library"}, 4},
        {{12, "Library"}, 4},
        {{9, "gym"}, 4},
        {{3, "Theater"}, 0}
    };

    int failed = 0;

    buildRoomHeap(heap);
    if (heap.size() != expected.size() || !isValidHeap(heap))
    {
        std::cout << "FAIL  build did not produce a valid heap\n";
        ++failed;
    }

    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        const std::optional<RoomLoad> taken = takeBusiest(heap);
        const bool passed = taken.has_value()
            && sameRoom(*taken, expected[i])
            && heap.size() == expected.size() - i - 1
            && isValidHeap(heap);

        std::cout << (passed ? "PASS  " : "FAIL  ") << "expected ";
        printRoom(expected[i]);
        std::cout << "   actual ";
        if (taken.has_value())
        {
            printRoom(*taken);
        }
        else
        {
            std::cout << "(nothing)";
        }
        std::cout << '\n';

        if (!passed)
        {
            ++failed;
        }
    }

    const bool emptyPassed = !takeBusiest(heap).has_value() && heap.empty();
    std::cout << (emptyPassed ? "PASS  " : "FAIL  ")
              << "taking from an empty heap returns nothing\n";
    if (!emptyPassed)
    {
        ++failed;
    }

    std::cout << (failed == 0 ? "\nAll checks passed.\n" : "\nSome checks failed.\n");
    return failed == 0 ? 0 : 1;
}
