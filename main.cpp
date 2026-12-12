#include "CampusSort.h"
#include <iostream>

static void printRooms(const std::vector<RoomRecord>& rooms)
{
    for (const auto& room : rooms)
    {
        std::cout << room.id << " - " << room.location << '\n';
    }
}

int main()
{
    std::vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}
    };

    std::cout << "Before sorting:\n";
    printRooms(rooms);

    sortRooms(rooms);

    std::cout << "\nAfter sorting:\n";
    printRooms(rooms);

    return 0;
}