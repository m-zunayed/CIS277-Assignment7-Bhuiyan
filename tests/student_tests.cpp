#include "CampusSort.h"
#include <cstddef>
#include <iostream>

static int failures = 0;

static void check(const char* name,
                  std::vector<RoomRecord> rooms,
                  const std::vector<RoomRecord>& expected)
{
    sortRooms(rooms);

    bool passed = rooms.size() == expected.size();

    if (passed)
    {
        for (std::size_t i = 0; i < rooms.size(); ++i)
        {
            if (rooms[i].id != expected[i].id ||
                rooms[i].location != expected[i].location)
            {
                passed = false;
                break;
            }
        }
    }

    if (passed)
    {
        std::cout << "PASS: " << name << '\n';
    }
    else
    {
        std::cout << "FAIL: " << name << '\n';
        ++failures;
    }
}

int main()
{
    check("Campus directory example",
          {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
           {10, "Library"}, {11, "Cafeteria"}},
          {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
           {31, "Library"}, {17, "Tutoring"}});

    check("Empty vector", {}, {});

    check("One room",
          {{15, "Office"}},
          {{15, "Office"}});

    check("Already sorted",
          {{8, "Advising"}, {3, "Library"}, {6, "Library"}, {2, "Office"}},
          {{8, "Advising"}, {3, "Library"}, {6, "Library"}, {2, "Office"}});

    check("Reverse sorted",
          {{2, "Office"}, {6, "Library"}, {3, "Library"}, {8, "Advising"}},
          {{8, "Advising"}, {3, "Library"}, {6, "Library"}, {2, "Office"}});

    // Changed-input case with an empty location and ID zero.
    check("Empty location and ID zero",
          {{7, "Library"}, {4, ""}, {0, "Entrance"}, {2, ""}},
          {{2, ""}, {4, ""}, {0, "Entrance"}, {7, "Library"}});

    check("Same location, different IDs",
          {{20, "Lab"}, {3, "Lab"}, {11, "Lab"}, {2, "Lab"}},
          {{2, "Lab"}, {3, "Lab"}, {11, "Lab"}, {20, "Lab"}});

    check("Case-sensitive names and prefixes",
          {{5, "lab"}, {9, "Lab West"}, {4, "Lab"}, {8, "LAB"}},
          {{8, "LAB"}, {4, "Lab"}, {9, "Lab West"}, {5, "lab"}});

    return failures == 0 ? 0 : 1;
}