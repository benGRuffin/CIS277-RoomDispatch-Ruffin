#include "RoomDispatch.h"

#include <cstddef>
#include <utility>

namespace
{
    // True if a must be dispatched before b: more open requests first, then
    // the earlier location, then the smaller room ID.
    bool goesFirst(const RoomLoad& a, const RoomLoad& b)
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

    // Moves the record at parent down until neither child goes before it.
    // The subtrees below parent must already be valid heaps.
    void siftDown(std::vector<RoomLoad>& heap, std::size_t parent)
    {
        while (2 * parent + 1 < heap.size())
        {
            const std::size_t left = 2 * parent + 1;
            const std::size_t right = left + 1;

            // Pick the higher-priority child. The last parent may have
            // only a left child.
            std::size_t child = left;
            if (right < heap.size() && goesFirst(heap[right], heap[left]))
            {
                child = right;
            }

            if (!goesFirst(heap[child], heap[parent]))
            {
                return;
            }

            std::swap(heap[parent], heap[child]);
            parent = child;
        }
    }
}

void buildRoomHeap(std::vector<RoomLoad>& rooms)
{
    // Leaves are already valid heaps, so start at the last parent
    // (index size / 2 - 1) and work back to the root.
    for (std::size_t i = rooms.size() / 2; i > 0; --i)
    {
        siftDown(rooms, i - 1);
    }
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap)
{
    if (heap.empty())
    {
        return std::nullopt;
    }

    RoomLoad busiest = std::move(heap.front());

    // With one room left, the root is also the last record, so there is
    // nothing to promote.
    if (heap.size() > 1)
    {
        heap.front() = std::move(heap.back());
    }
    heap.pop_back();
    siftDown(heap, 0);

    return busiest;
}
