# Student Attendance & Marks Management System Using C

**Subject:** Data Structures and Algorithms using C  
**Project group:** BATCH-16  
**Institution:** Uttaranchal Institute of Technology, Uttaranchal University, Dehradun

This repository contains the C console application (the main DSA implementation) and its companion browser website.

## Run the website
Open `index.html` in Chrome or Edge, or use VS Code Live Server.

## Compile and run the C project
Open a terminal in `c-source`:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/student.c -o StudentManagement.exe
.\\StudentManagement.exe
```

The application stores records in `data/students.csv`. Keep the `data` folder beside the executable.

## DSA concepts
- Array of structures for student records
- Linear Search by student name
- Binary Search by roll number (after sorting)
- Merge Sort by roll number or name
- CSV file handling

## Website features
- Student directory with add, edit, delete, search and sort
- Date-wise attendance and percentage calculations
- Marks entry and grade calculation
- Academic reports and CSV export
- JSON backup and restore
- Interactive Linear Search, Binary Search and Merge Sort demonstrations

## Notes
The C console app and browser website maintain separate data stores and do not synchronize automatically. Use sample data for public demonstrations.
