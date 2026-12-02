# C Console Application

This is the main DSA implementation for the Student Attendance & Marks Management System.

## Compile (GCC / MinGW)

Run these commands from this folder:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/student.c -o StudentManagement.exe
.\StudentManagement.exe
```

## Menu options

1. Add student
2. Display students
3. Search by name using Linear Search
4. Search by roll number using Binary Search
5. Sort by roll number using Merge Sort
6. Sort by name using Merge Sort
7. Mark attendance
8. Enter or update marks
9. View attendance and marks report
10. Display DSA concepts
0. Save and exit

Records are saved to `data/students.csv`. Keep the data folder beside the executable when running the program.

## DSA details

- Array of structures: at most 200 student records.
- Linear Search: O(n).
- Binary Search: O(log n) after sorting by roll number.
- Merge Sort: O(n log n) time and O(n) temporary space.
