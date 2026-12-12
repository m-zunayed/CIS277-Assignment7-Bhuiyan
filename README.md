# CIS-277 Assignment 7: Campus Directory Sorting

## Student

Md Zunayed Bhuiyan

## Design

I will use merge sort to sort a vector of room records. Each record contains an unsigned room ID and a location name.

I will use the divide-and-conquer approach shown in the merge sort lecture and the assignment example. I will divide the vector into smaller runs until each run contains zero or one record, then merge the sorted runs back together.

I will compare two records by their location names first using the normal case-sensitive ordering of `std::string`. If the location names are equal, I will compare their numeric room IDs and place the smaller ID first. If both comparison keys are equal, I will take the record from the left run first.

I will use one reusable scratch vector to hold records during merging. When one run has no records left, the remaining records from the other run will be copied into the scratch vector. The merged records will then be copied back into the original vector.

The records should only change their positions. No records should be lost, and each room ID should stay with its original location name. An empty vector or a vector containing one record should return safely. ID zero and an empty location name should also be handled correctly.

### Initial Predictions

The original directory is:

| Room ID | Location |
|---|---|
| 24 | Computer Lab |
| 31 | Library |
| 17 | Tutoring |
| 10 | Library |
| 11 | Cafeteria |

I expect the directory to be sorted in the following order:

| Room ID | Location |
|---|---|
| 11 | Cafeteria |
| 24 | Computer Lab |
| 10 | Library |
| 31 | Library |
| 17 | Tutoring |

Predicted room ID order:

```
11, 24, 10, 31, 17
```

Cafeteria should come first and Tutoring should come last. Since both IDs 31 and 10 have the location name Library, ID 10 should appear before ID 31.

For n room records, I expect merge sort to use O(n log n) record comparisons in the worst case. The scratch vector will require O(n) extra record storage, and the recursive calls will use O(log n) stack space.

## Tests and Results

I compiled both the demonstration program and the student tests using C++23 with `-Wall -Wextra -pedantic`. Both compiled without errors or warnings.

### Campus Directory Demonstration

I ran the five-record example from the assignment.

The original room ID order was 24, 31, 17, 10, 11.

| Position | Expected Record | Actual Record | Result |
|---|---|---|---|
| 1 | (11, Cafeteria) | (11, Cafeteria) | PASS |
| 2 | (24, Computer Lab) | (24, Computer Lab) | PASS |
| 3 | (10, Library) | (10, Library) | PASS |
| 4 | (31, Library) | (31, Library) | PASS |
| 5 | (17, Tutoring) | (17, Tutoring) | PASS |

The actual output matched my initial prediction. All five records were preserved, and ID 10 appeared before ID 31 because both records have the location name Library.

### Student Tests

Each student test checks the number of records and compares both the room ID and location name of every record with the expected result.

| Test Case | Input | Expected Result | Actual Result | Result |
|---|---|---|---|---|
| Campus directory example | (24, Computer Lab), (31, Library), (17, Tutoring), (10, Library), (11, Cafeteria) | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | PASS |
| Empty vector | Empty | Empty | Empty | PASS |
| One room | (15, Office) | (15, Office) | (15, Office) | PASS |
| Already sorted | (8, Advising), (3, Library), (6, Library), (2, Office) | (8, Advising), (3, Library), (6, Library), (2, Office) | (8, Advising), (3, Library), (6, Library), (2, Office) | PASS |
| Reverse sorted | (2, Office), (6, Library), (3, Library), (8, Advising) | (8, Advising), (3, Library), (6, Library), (2, Office) | (8, Advising), (3, Library), (6, Library), (2, Office) | PASS |
| Empty location and ID zero | (7, Library), (4, ""), (0, Entrance), (2, "") | (2, ""), (4, ""), (0, Entrance), (7, Library) | (2, ""), (4, ""), (0, Entrance), (7, Library) | PASS |
| Same location, different IDs | (20, Lab), (3, Lab), (11, Lab), (2, Lab) | (2, Lab), (3, Lab), (11, Lab), (20, Lab) | (2, Lab), (3, Lab), (11, Lab), (20, Lab) | PASS |
| Case-sensitive names and prefixes | (5, lab), (9, Lab West), (4, Lab), (8, LAB) | (8, LAB), (4, Lab), (9, Lab West), (5, lab) | (8, LAB), (4, Lab), (9, Lab West), (5, lab) | PASS |

All 8 student tests passed.

For my changed-input case, I used two records with empty location names and a record with ID zero and the location name Entrance. I expected the empty names to come first, with ID 2 before ID 4. I also expected ID 0 to come after them because location is compared before room ID.

The expected order was 2, 4, 0, 7, and the actual result matched it. This showed that the empty names and ID zero were handled correctly without losing or changing any records.