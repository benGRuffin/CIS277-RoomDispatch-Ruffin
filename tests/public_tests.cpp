#include "RoomDispatch.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using Rooms = std::vector<RoomLoad>;

// An independent oracle sorts a COPY to determine the expected dispatch order.
bool earlier(const RoomLoad& a, const RoomLoad& b) {
    if (a.openRequests != b.openRequests) return a.openRequests > b.openRequests;
    if (a.room.location != b.room.location) return a.room.location < b.room.location;
    return a.room.id < b.room.id;
}

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

void checkState(const Rooms& heap, const Rooms& remaining) {
    require(heap.size() == remaining.size(), "unexpected number of rooms");
    for (std::size_t child = 1; child < heap.size(); ++child) {
        require(!earlier(heap[child], heap[(child - 1) / 2]),
                "a child outranks its parent at index " + std::to_string(child));
    }
    Rooms copy = heap;
    std::sort(copy.begin(), copy.end(), earlier);
    for (std::size_t i = 0; i < copy.size(); ++i) {
        require(!earlier(copy[i], remaining[i]) && !earlier(remaining[i], copy[i]),
                "room ID, location or request count changed");
    }
}

void runCase(Rooms input, std::size_t count) {
    Rooms expected = input;
    std::sort(expected.begin(), expected.end(), earlier);
    buildRoomHeap(input);
    checkState(input, expected);
    for (std::size_t i = 0; i < count && !expected.empty(); ++i) {
        auto room = takeBusiest(input);
        require(room.has_value(), "returned an empty result for a nonempty heap");
        require(!earlier(*room, expected.front()) && !earlier(expected.front(), *room),
                "dispatched the wrong room or returned a changed record");
        expected.erase(expected.begin());
        checkState(input, expected);
    }
    if (expected.empty()) {
        require(!takeBusiest(input).has_value() && input.empty(),
                "taking from an empty heap must return nullopt and leave it empty");
    }
}

int main() {
    const Rooms campus{
        {{24,"Computer Lab"},2}, {{31,"Library"},5}, {{17,"Tutoring"},3},
        {{10,"Library"},9}, {{11,"Cafeteria"},7}, {{52,"Media Center"},6},
        {{40,"Advising"},4}
    };
    const Rooms ties{
        {{31,"Library"},5}, {{10,"Library"},5}, {{24,"Computer Lab"},5},
        {{2,"Library"},5}, {{8,"library"},5}, {{0,""},0}
    };
    struct Case { const char* name; Rooms input; std::size_t count; };
    const std::vector<Case> cases{
        {"empty", {}, 1}, {"one room, zero requests", {{{0,""},0}}, 1},
        {"two rooms", {{{1,"A"},1},{{2,"B"},2}}, 2},
        {"lecture example, stop after three", campus, 3},
        {"lecture example, drain the heap", campus, 7},
        {"ties by location and numeric ID", ties, 6},
        {"left child only during repair", {{{1,"A"},8},{{2,"B"},7},{{3,"C"},6},{{4,"D"},1},{{5,"E"},0}}, 5},
        {"already heap ordered, build only", {{{3,"C"},9},{{2,"B"},7},{{1,"A"},4}}, 0},
        {"unsigned boundary values", {{{0,"West"},std::numeric_limits<unsigned>::max()},
            {{1,"East"},0},{{2,"East"},std::numeric_limits<unsigned>::max()}}, 3}
    };
    int failed = 0;
    for (const auto& test : cases) {
        try {
            runCase(test.input, test.count);
            std::cout << "PASS " << test.name << '\n';
        } catch (const std::exception& error) {
            ++failed;
            std::cerr << "FAIL " << test.name << " - " << error.what() << '\n';
        }
    }
    std::cout << cases.size() - failed << '/' << cases.size() << " checks passed\n";
    return failed == 0 ? 0 : 1;
}
