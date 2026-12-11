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