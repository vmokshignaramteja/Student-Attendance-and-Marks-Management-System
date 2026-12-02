# Project Report: Student Attendance & Marks Management System Using C

## Abstract
A menu-driven C application to maintain student roll numbers, names, attendance and marks. It demonstrates an array of structures, Linear Search, Binary Search, Merge Sort and CSV file handling.

## Problem statement
Manual student record lookup and sorting can be time-consuming. This program offers a small classroom example for adding, searching, sorting and reporting student academic data.

## Objectives
- Store records using an array of structures.
- Search names using Linear Search.
- Search roll numbers using Binary Search after sorting.
- Sort records by roll number and name using Merge Sort.
- Record attendance and marks, calculate grades and persist records to CSV.

## Data structure
`Student` contains roll number, name, total classes, present count and marks. The array capacity is 200 records.

## Algorithms
| Algorithm | Purpose | Time complexity |
|---|---|---|
| Linear Search | Find a student by exact name | O(n) |
| Binary Search | Find a student by roll number in sorted order | O(log n) |
| Merge Sort | Sort records by roll number or name | O(n log n) |

Merge Sort uses O(n) temporary storage.

## Modules
- `src/main.c`: menu and control loop.
- `src/student.c`: record handling, searching, sorting, attendance, marks and reports.
- `include/student.h`: structure, constants and function declarations.
- `data/students.csv`: saved student records.

## Limitations and future scope
The console program is local, has a fixed capacity of 200 records, and does not include authentication or multi-user access. Future work could add subject-wise marks, date-wise attendance, database storage and role-based access.

## Conclusion
The project applies fundamental C data structures and algorithms to a practical student-record example. The companion website is a separate visual interface and does not synchronize its local browser storage with the C CSV file.
