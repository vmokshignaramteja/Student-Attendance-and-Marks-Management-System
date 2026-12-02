#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

#define DATA_FILE "data/students.csv"

static void trimNewline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
}

static int readInt(const char *prompt, int min, int max) {
    char line[80], *end;
    long value;
    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("Please enter a valid value between %d and %d.\n", min, max);
    }
}

static float readFloat(const char *prompt, float min, float max) {
    char line[80], *end;
    float value;
    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtof(line, &end);
        if (end != line && *end == '\0' && value >= min && value <= max)
            return value;
        printf("Please enter a value between %.1f and %.1f.\n", min, max);
    }
}

static int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        ++a; ++b;
    }
    return *a == '\0' && *b == '\0';
}

void loadStudents(Student students[], int *count) {
    FILE *fp = fopen(DATA_FILE, "r");
    char line[256], name[NAME_LEN];
    int roll, total, present;
    float marks;

    *count = 0;
    if (!fp) return;

    while (*count < MAX_STUDENTS && fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%59[^,],%d,%d,%f", &roll, name, &total, &present, &marks) == 5) {
            students[*count].roll = roll;
            strncpy(students[*count].name, name, NAME_LEN - 1);
            students[*count].name[NAME_LEN - 1] = '\0';
            students[*count].total_classes = total;
            students[*count].present = present;
            students[*count].marks = marks;
            (*count)++;
        }
    }
    fclose(fp);
}

void saveStudents(const Student students[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (!fp) {
        printf("Unable to save data. Make sure the data folder exists.\n");
        return;
    }
    for (i = 0; i < count; ++i)
        fprintf(fp, "%d,%s,%d,%d,%.2f\n", students[i].roll, students[i].name,
                students[i].total_classes, students[i].present, students[i].marks);
    fclose(fp);
}

void printStudent(const Student *s) {
    float percentage = s->total_classes ? (100.0f * s->present / s->total_classes) : 0.0f;
    printf("%-8d %-25s %-12d %-12d %-11.2f %-9.1f%%\n",
           s->roll, s->name, s->total_classes, s->present, s->marks, percentage);
}

void addStudent(Student students[], int *count) {
    int i;
    Student s;
    if (*count >= MAX_STUDENTS) {
        printf("Student capacity reached.\n");
        return;
    }
    s.roll = readInt("Enter class roll number: ", 1, 999999);
    for (i = 0; i < *count; ++i) {
        if (students[i].roll == s.roll) {
            printf("This roll number already exists.\n");
            return;
        }
    }
    readLine("Enter student name: ", s.name, sizeof(s.name));
    if (s.name[0] == '\0' || strchr(s.name, ',')) {
        printf("Name cannot be empty or contain a comma.\n");
        return;
    }
    s.total_classes = 0;
    s.present = 0;
    s.marks = 0.0f;
    students[(*count)++] = s;
    printf("Student added successfully.\n");
    saveStudents(students, *count);
}

void displayStudents(const Student students[], int count) {
    int i;
    if (!count) { printf("No student records found. Add a student first.\n"); return; }
    printf("\n%-8s %-25s %-12s %-12s %-11s %-9s\n",
           "ROLL", "NAME", "CLASSES", "PRESENT", "MARKS", "ATTEND.");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < count; ++i) printStudent(&students[i]);
}

void searchByName(const Student students[], int count) {
    char name[NAME_LEN];
    int i, found = 0;
    readLine("Enter exact student name: ", name, sizeof(name));
    for (i = 0; i < count; ++i) {
        if (equalsIgnoreCase(students[i].name, name)) {
            printf("\nStudent found:\n");
            printf("%-8s %-25s %-12s %-12s %-11s %-9s\n",
                   "ROLL", "NAME", "CLASSES", "PRESENT", "MARKS", "ATTEND.");
            printStudent(&students[i]);
            found = 1;
        }
    }
    if (!found) printf("Student not found.\n");
    printf("Algorithm: Linear Search | Time Complexity: O(n)\n");
}

static void runMergeSort(Student students[], int count, int byName);

void sortByRoll(Student students[], int count) {
    runMergeSort(students, count, 0);
}

void searchByRoll(Student students[], int count) {
    int target, low, high, mid, comparisons = 0;
    if (!count) { printf("No student records found.\n"); return; }
    target = readInt("Enter roll number to search: ", 1, 999999);
    sortByRoll(students, count);
    low = 0; high = count - 1;
    while (low <= high) {
        mid = low + (high - low) / 2;
        comparisons++;
        if (students[mid].roll == target) {
            printf("\nStudent found:\n");
            printf("%-8s %-25s %-12s %-12s %-11s %-9s\n",
                   "ROLL", "NAME", "CLASSES", "PRESENT", "MARKS", "ATTEND.");
            printStudent(&students[mid]);
            printf("Binary Search comparisons: %d\n", comparisons);
            return;
        }
        if (students[mid].roll < target) low = mid + 1;
        else high = mid - 1;
    }
    printf("Student not found. Binary Search comparisons: %d\n", comparisons);
}

static void merge(Student a[], Student temp[], int left, int mid, int right, int byName) {
    int i = left, j = mid + 1, k = left, cmp;
    while (i <= mid && j <= right) {
        cmp = byName ? strcmp(a[i].name, a[j].name) : (a[i].roll - a[j].roll);
        if (cmp <= 0) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; ++i) a[i] = temp[i];
}

static void mergeSortRec(Student a[], Student temp[], int left, int right, int byName) {
    int mid;
    if (left >= right) return;
    mid = left + (right - left) / 2;
    mergeSortRec(a, temp, left, mid, byName);
    mergeSortRec(a, temp, mid + 1, right, byName);
    merge(a, temp, left, mid, right, byName);
}

static void runMergeSort(Student students[], int count, int byName) {
    Student *temp;
    if (count < 2) return;
    temp = (Student *)malloc((size_t)count * sizeof(Student));
    if (!temp) { printf("Memory allocation failed.\n"); return; }
    mergeSortRec(students, temp, 0, count - 1, byName);
    free(temp);
}

void sortByName(Student students[], int count) {
    runMergeSort(students, count, 1);
}

void markAttendance(Student students[], int count) {
    int roll, i, present;
    if (!count) { printf("No student records found.\n"); return; }
    roll = readInt("Enter student roll number: ", 1, 999999);
    for (i = 0; i < count; ++i) {
        if (students[i].roll == roll) {
            present = readInt("Enter 1 for Present, 0 for Absent: ", 0, 1);
            students[i].total_classes++;
            if (present) students[i].present++;
            saveStudents(students, count);
            printf("Attendance updated successfully.\n");
            return;
        }
    }
    printf("Student not found.\n");
}

void enterMarks(Student students[], int count) {
    int roll, i;
    if (!count) { printf("No student records found.\n"); return; }
    roll = readInt("Enter student roll number: ", 1, 999999);
    for (i = 0; i < count; ++i) {
        if (students[i].roll == roll) {
            students[i].marks = readFloat("Enter marks out of 100: ", 0.0f, 100.0f);
            saveStudents(students, count);
            printf("Marks updated successfully.\n");
            return;
        }
    }
    printf("Student not found.\n");
}

static const char *grade(float marks) {
    if (marks >= 90) return "A+";
    if (marks >= 80) return "A";
    if (marks >= 70) return "B";
    if (marks >= 60) return "C";
    if (marks >= 50) return "D";
    return "F";
}

void showReports(const Student students[], int count) {
    int i;
    if (!count) { printf("No student records found.\n"); return; }
    printf("\nACADEMIC REPORT\n");
    printf("%-8s %-25s %-12s %-12s %-9s %-8s\n",
           "ROLL", "NAME", "CLASSES", "PRESENT", "ATTEND.", "GRADE");
    for (i = 0; i < count; ++i) {
        float pct = students[i].total_classes
            ? 100.0f * students[i].present / students[i].total_classes : 0.0f;
        printf("%-8d %-25s %-12d %-12d %-8.1f%% %-8s\n",
               students[i].roll, students[i].name, students[i].total_classes,
               students[i].present, pct, grade(students[i].marks));
    }
}

void showDSADemonstration(void) {
    printf("\nDSA CONCEPTS USED IN THIS PROJECT\n");
    printf("1. Array: stores a collection of Student structures.\n");
    printf("2. Linear Search: checks names one by one. Time: O(n).\n");
    printf("3. Binary Search: searches a sorted roll-number array. Time: O(log n).\n");
    printf("4. Merge Sort: divides, sorts and merges records. Time: O(n log n).\n");
    printf("5. Structure: groups roll, name, attendance and marks in one record.\n");
}
