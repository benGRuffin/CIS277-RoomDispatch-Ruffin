#include "RoomDispatch.h"
#include <iostream>

int main() {
    std::vector<RoomLoad> rooms{
        {{24, "Computer Lab"}, 2}, {{31, "Library"}, 5},
        {{17, "Tutoring"}, 3},     {{10, "Library"}, 9},
        {{11, "Cafeteria"}, 7},    {{52, "Media Center"}, 6},
        {{40, "Advising"}, 4}
    };
    buildRoomHeap(rooms);
    for (int dispatch = 0; dispatch < 3; ++dispatch) {
        const auto next = takeBusiest(rooms);
        if (!next) {
            std::cerr << "Expected another room for dispatch\n";
            return 1;
        }
        std::cout << next->room.id << " | " << next->room.location
                  << " | " << next->openRequests << '\n';
    }
}
