#pragma once

#include "CampusSort.h"
#include <optional>
#include <vector>

struct RoomLoad {
    RoomRecord room;
    unsigned openRequests;
};

void buildRoomHeap(std::vector<RoomLoad>& rooms);
std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap);
