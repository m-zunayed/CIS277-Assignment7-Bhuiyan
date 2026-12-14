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

## How to Compile

Compile the campus directory demonstration program:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
```

Compile the student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

## How to Run

Run the campus directory demonstration program:

```bash
./directory_demo
```

Run the student tests:

```bash
./student_tests
```

Run the supplied public validator with:

```bash
python3 validate.py
```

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

### Public Validator

I ran the supplied public validator with:

`python3 validate.py`

Result:

```
PASS  empty
PASS  singleton
PASS  two out of order
PASS  campus directory
PASS  same location, numeric IDs
PASS  case, prefixes, and an empty location
PASS  already sorted
PASS  reverse sorted
```

All 8 public checks passed.

## Analysis Questions

### 1. Trace one step. For merge sort, show two sorted runs from your example, each choice between their front records, and the merged run. Explain why your pictured step preserves the algorithm's ordering rule.

The left run comes from sorting the first two records, and the right run comes from sorting the last three records.

Before the final merge, the two sorted runs are:

```
Left:  (24, Computer Lab), (31, Library)
Right: (11, Cafeteria), (10, Library), (17, Tutoring)
```

| Step | Left Front | Right Front | Record Selected | Reason |
|---|---|---|---|---|
| 1 | (24, Computer Lab) | (11, Cafeteria) | (11, Cafeteria) | Cafeteria comes before Computer Lab |
| 2 | (24, Computer Lab) | (10, Library) | (24, Computer Lab) | Computer Lab comes before Library |
| 3 | (31, Library) | (10, Library) | (10, Library) | Same location, smaller ID |
| 4 | (31, Library) | (17, Tutoring) | (31, Library) | Library comes before Tutoring |
| 5 | No records left | (17, Tutoring) | (17, Tutoring) | Copy the remaining record |

The merged run is:

```
(11, Cafeteria)
(24, Computer Lab)
(10, Library)
(31, Library)
(17, Tutoring)
```

Both runs are already sorted, so choosing the smaller front record at each step keeps the merged run in order. When the left run becomes empty, the remaining record from the right run is copied into the buffer. The merged records are then copied back into the original vector.

### 2. Explain the tie. Suppose the visitor asks for ordering by location only, and the two Library records arrive as ID 31 followed by ID 10. What would a stable sort guarantee here? Does your chosen algorithm guarantee that behavior with a location-only comparison? Explain why the two-key specification for your submitted program places ID 10 first.

A stable sort preserves the original relative order of records with equal comparison keys. If the comparison used only the location name, ID 31 would remain before ID 10 because both records have the location name Library.

My merge sort would guarantee this behavior with a location-only comparison as long as the left record is selected when the names are equal. Records in the left run came earlier in the original vector, so taking the left record first preserves their original order.

However, the submitted program compares both location names and numeric IDs. The two Library records are no longer tied because their IDs are different. ID 10 is placed first because of the numeric ID tie-break, not because of stability.

### 3. Account for the cost. For n records, explain the worst-case number of record comparisons and the extra storage used by your implementation, including any recursive stack. Count a record comparison as one operation. Point to the loops or calls that produce those bounds.

The worst-case number of record comparisons is O(n log n). In `mergeRange()`, the two recursive calls divide the range into smaller ranges, giving O(log n) levels of recursion.

At each level, the main merge loop compares the front records of the sorted runs. Each call to `comesBeforeOrEqual()` counts as one record comparison, even when it needs to compare both the location and ID. Merging a total of n records at one level requires at most O(n) record comparisons. Across all levels, this gives O(n log n) comparisons in the worst case.

The two remaining-record loops copy any records that are left without making additional record comparisons. The final for loop copies the merged records back into the original vector.

In `sortRooms()`, one buffer containing n records is created and reused throughout the sorting process. This requires O(n) extra record storage. The recursive calls also require O(log n) stack space. Together, the overall extra space is O(n), counting storage in terms of records.

### 4. Connect to Assignment 6. Why is a lookup by room ID useful at a front desk, while a directory printed in hash-bucket order could be awkward for a visitor browsing by location?

In Assignment 6, the dictionary was useful for finding a location when someone already knew the room ID. The hash function selected the home bucket, so the program only needed to search that bucket instead of going through the entire directory.

However, the bucket positions were based on room IDs, not location names. For example, Library and Computer Lab were stored in the same bucket because IDs 10 and 24 both had home bucket 3. A directory printed in bucket order would not follow any alphabetical order.

A visitor who does not know the room ID would find an alphabetically sorted directory easier to browse. Hashing is useful for looking up a specific room ID, while sorting is useful for displaying the directory in a meaningful order.

## AI Use

I used ChatGPT after completing and saving my initial design plan. I mainly used it to review my work and double-check the assignment requirements.

I wrote `CampusSort.cpp`, `main.cpp`, and `tests/student_tests.cpp` myself and used ChatGPT to review the code, check the sorting logic, and verify the expected record order and test results.

For merge sort, I reused the recursive merge sort structure from the example provided in the assignment. I adapted the logic to work with `RoomRecord` objects instead of numbers and added the comparison by location name and numeric room ID. I also kept the reusable buffer and the loops for copying the remaining records.

One design choice I made was to use a separate `comesBeforeOrEqual()` helper to compare two room records. This keeps the comparison rules separate from the merging logic and makes it easier to follow both comparison keys.

One test that helped check this decision was sorting four records with the same location name, Lab, and IDs 20, 3, 11, and 2. The result was 2, 3, 11, 20, which matched the expected order. This confirmed that the program sorted the IDs as numbers, not as strings.

I verified the project by compiling with the required warning flags, running the demonstration, running my student tests, and running the supplied public validator. The demonstration matched my initial prediction, and all 8 student tests and 8 public checks passed.

This assignment helped me better understand how merge sort divides records into smaller runs and merges them back together. I also learned the difference between stability and a tie-break rule. For example, sorting by location only would keep Library ID 31 before ID 10 in a stable sort, but my two-key comparison places ID 10 first.