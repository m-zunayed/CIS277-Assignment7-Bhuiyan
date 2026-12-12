#include "CampusSort.h"
#include <cstddef>

namespace
{
    // Compare location names first, then room IDs.
    bool comesBeforeOrEqual(const RoomRecord& left, const RoomRecord& right)
    {
        if (left.location != right.location)
        {
            return left.location < right.location;
        }

        return left.id <= right.id;
    }

    void mergeRange(std::vector<RoomRecord>& rooms,
                    std::vector<RoomRecord>& buffer,
                    std::size_t first, std::size_t last)
    {
        if (last - first < 2)
        {
            return;
        }

        const std::size_t mid = first + (last - first) / 2;

        mergeRange(rooms, buffer, first, mid);
        mergeRange(rooms, buffer, mid, last);

        std::size_t left = first;
        std::size_t right = mid;
        std::size_t out = first;

        while (left < mid && right < last)
        {
            if (comesBeforeOrEqual(rooms[left], rooms[right]))
            {
                buffer[out++] = rooms[left++];
            }
            else
            {
                buffer[out++] = rooms[right++];
            }
        }

        // Copy any records remaining in either run.
        while (left < mid)
        {
            buffer[out++] = rooms[left++];
        }

        while (right < last)
        {
            buffer[out++] = rooms[right++];
        }

        // Copy the merged records back into the original vector.
        for (std::size_t i = first; i < last; ++i)
        {
            rooms[i] = buffer[i];
        }
    }
}

void sortRooms(std::vector<RoomRecord>& rooms)
{
    std::vector<RoomRecord> buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}